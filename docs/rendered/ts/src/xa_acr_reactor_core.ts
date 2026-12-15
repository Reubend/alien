// [Alien pure view (ts) | 22 fns, 0 structs | 0 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const sym = (s: string): symbol => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name

/** Emit the monotonic clock, shard and per-fd record lookups, home locking and re-homing. */
// local
function xaAcrReactorCoreShardRoutines(): unknown {
  return [[
    sym("routine"),
    "rt_acr_monotonic_ns",
    [[sym("unused"), sym("val")]],
    sym("->"),
    [sym("val")],
    [sym("call-void"), "rt_w1s_chk_cap", 1n],
    [
      sym("let"),
      [[sym("now"), sym("i64"), [sym("call"), "rt_acr_now_ns"]]],
      [
        sym("if"),
        [
          sym("and"),
          [sym(">="), sym("now"), 0n],
          [sym("=="), [sym("sar"), [sym("shl"), sym("now"), 3n], 3n], sym("now")]
        ],
        [sym("ret"), [sym("fix-word"), [sym("shl"), sym("now"), 3n]]]
      ],
      [
        sym("ret"),
        [sym("call-rt"), "rt_u64_to_val", [sym("if"), [sym("<"), sym("now"), 0n], 0n, sym("now")]]
      ]
    ]
  ], [
    sym("routine"),
    "rt_acr_reactor_shard_ptr",
    [[sym("fd"), sym("i64")]],
    sym("->"),
    [sym("i64")],
    [sym("attrs"), sym("noguard")],
    [
      sym("let"),
      [[sym("hp"), sym("i64"), [sym("call"), "rt_acr_reactor_fdsh_ptr", sym("fd")]]],
      [
        sym("if"),
        [sym("!="), sym("hp"), 0n],
        [
          sym("let"),
          [
            [
              sym("h"),
              sym("i64"),
              [sym("and"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("hp")], 0n], 65535n]
            ]
          ],
          [
            sym("if"),
            [sym(">"), sym("h"), 0n],
            [
              sym("ret"),
              [
                sym("+"),
                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_wshards"]], 0n],
                [sym("shl"), [sym("-"), sym("h"), 1n], 7n]
              ]
            ]
          ]
        ]
      ]
    ],
    [sym("tailcall"), "rt_acr_reactor_default_shard", sym("fd")]
  ], [
    sym("routine"),
    "rt_acr_reactor_default_shard",
    [[sym("fd"), sym("i64")]],
    sym("->"),
    [sym("i64")],
    [sym("attrs"), sym("noguard")],
    [
      sym("let*"),
      [
        [
          sym("ns"),
          sym("i64"),
          [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_nshards"]], 0n]
        ],
        [
          sym("base"),
          sym("i64"),
          [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_shard_base"]], 0n]
        ]
      ],
      [sym("if"), [sym("or"), [sym("<="), sym("ns"), 0n], [sym("=="), sym("base"), 0n]], [sym("ret"), 0n]],
      [
        sym("let*"),
        [
          [sym("mask"), sym("i64"), [sym("-"), sym("ns"), 1n]],
          [sym("nfd"), sym("i64"), [sym("if"), [sym("<"), sym("fd"), 0n], 0n, sym("fd")]],
          [
            sym("idx"),
            sym("i64"),
            [
              sym("if"),
              [sym("=="), [sym("and"), sym("ns"), sym("mask")], 0n],
              [sym("and"), sym("nfd"), sym("mask")],
              [sym("urem"), sym("nfd"), sym("ns")]
            ]
          ]
        ],
        [sym("ret"), [sym("+"), sym("base"), [sym("shl"), sym("idx"), 7n]]]
      ]
    ]
  ], [
    sym("routine"),
    "rt_acr_reactor_fdsh_ptr",
    [[sym("fd"), sym("i64")]],
    sym("->"),
    [sym("i64")],
    [sym("attrs"), sym("noguard")],
    [
      sym("if"),
      [sym("or"), [sym("<"), sym("fd"), 0n], [sym(">="), sym("fd"), 1048576n]],
      [sym("ret"), 0n]
    ],
    [
      sym("let"),
      [
        [
          sym("tbl"),
          sym("i64"),
          [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_fdst"]], 0n]
        ]
      ],
      [sym("if"), [sym("=="), sym("tbl"), 0n], [sym("ret"), 0n]],
      [sym("ret"), [sym("+"), [sym("+"), sym("tbl"), 16n], [sym("shl"), sym("fd"), 6n]]]
    ]
  ], [
    sym("routine"),
    "rt_acr_reactor_lock_home",
    [[sym("fd"), sym("i64")]],
    sym("->"),
    [sym("i64")],
    [sym("attrs"), sym("noguard")],
    [
      sym("let"),
      [[sym("hp"), sym("i64"), [sym("call"), "rt_acr_reactor_fdsh_ptr", sym("fd")]]],
      [
        sym("while"),
        [sym("=="), 1n, 1n],
        [
          sym("let"),
          [[sym("sp"), sym("i64"), [sym("call"), "rt_acr_reactor_shard_ptr", sym("fd")]]],
          [sym("call-void"), "rt_spin_lock", sym("sp")],
          [
            sym("if"),
            [
              sym("and"),
              [sym("=="), [sym("call"), "rt_acr_reactor_shard_ptr", sym("fd")], sym("sp")],
              [
                sym("or"),
                [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sp")], 64n], 0n],
                [sym("!="), [sym("call"), "rt_acr_reactor_claim_fallback", sym("hp")], 0n]
              ]
            ],
            [sym("ret"), sym("sp")]
          ],
          [sym("call-void"), "rt_spin_unlock", sym("sp")]
        ]
      ]
    ],
    [sym("ret"), 0n]
  ], [
    sym("routine"),
    "rt_acr_reactor_claim_fallback",
    [[sym("hp"), sym("i64")]],
    sym("->"),
    [sym("i64")],
    [sym("attrs"), sym("noguard")],
    [sym("if"), [sym("=="), sym("hp"), 0n], [sym("ret"), 1n]],
    [
      sym("let"),
      [[sym("cell"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("hp")], 0n]]],
      [
        sym("if"),
        [sym("!="), sym("cell"), 0n],
        [sym("ret"), [sym("if"), [sym("=="), [sym("and"), sym("cell"), 65535n], 0n], 1n, 0n]]
      ]
    ],
    [
      sym("let-mv"),
      [[sym("_seen"), sym("i64")], [sym("ok"), sym("b1")]],
      [sym("cas"), sym("i64"), [sym("i64->ptr"), sym("hp")], 0n, 0n, 16777216n],
      [sym("ret"), [sym("if"), sym("ok"), 1n, 0n]]
    ]
  ], [sym("routine"), "rt_acr_reactor_rehome", [
    [sym("sp"), sym("i64")],
    [sym("fd"), sym("i64")],
    [sym("hp"), sym("i64")],
    [sym("cell"), sym("i64")],
    [sym("want"), sym("i64")],
    [sym("local_p"), sym("i64")]
  ], sym("->"), [sym("i64")], [sym("attrs"), sym("noguard")], [
    sym("let"),
    [
      [
        sym("base"),
        sym("i64"),
        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_wshards"]], 0n]
      ]
    ],
    [
      sym("if"),
      [
        sym("or"),
        [sym("=="), sym("base"), 0n],
        [
          sym(">"),
          sym("want"),
          [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_nwshards"]], 0n]
        ]
      ],
      [sym("ret"), 0n]
    ],
    [
      sym("if"),
      [
        sym("and"),
        [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sp")], 64n], 0n],
        [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sp")], 40n], 0n]
      ],
      [sym("ret"), 0n]
    ],
    [
      sym("if"),
      [
        sym("!="),
        [
          sym("load"),
          sym("i64"),
          [sym("i64->ptr"), [sym("call"), "rt_acr_reactor_fdwt_ptr", sym("fd")]],
          0n
        ],
        0n
      ],
      [sym("ret"), 0n]
    ],
    [
      sym("if"),
      [sym("!="), [sym("call"), "rt_acr_uring_handoff_locked", sym("sp")], 0n],
      [sym("ret"), 0n]
    ],
    [
      sym("if"),
      [sym("!="), [sym("call"), "rt_acr_upb_pinned", sym("sp"), sym("fd")], 0n],
      [sym("ret"), 0n]
    ],
    [
      sym("let*"),
      [
        [sym("stp"), sym("i64"), [sym("call"), "rt_acr_reactor_fdst_ptr", sym("fd")]],
        [sym("wt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("stp")], 24n]],
        [
          sym("st"),
          sym("i64"),
          [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("stp")], 0n]]
        ],
        [
          sym("r"),
          sym("i64"),
          [
            sym("if"),
            [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sp")], 64n], 0n],
            0n,
            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sp")], 48n]
          ]
        ],
        [
          sym("nsb"),
          sym("i64"),
          [
            sym("if"),
            [sym("=="), sym("want"), 0n],
            [sym("call"), "rt_acr_reactor_default_shard", sym("fd")],
            [sym("+"), sym("base"), [sym("shl"), [sym("-"), sym("want"), 1n], 7n]]
          ]
        ]
      ],
      [
        sym("if"),
        [sym("and"), [sym("!="), sym("wt"), 0n], [sym("!="), sym("want"), 0n]],
        [
          sym("progn"),
          [
            sym("if"),
            [sym("=="), [sym("and"), sym("cell"), 16711680n], 0n],
            [
              sym("progn"),
              [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("hp")], 0n, [sym("+"), sym("cell"), 65536n]],
              [sym("ret"), 0n]
            ]
          ],
          [
            sym("if"),
            [
              sym("and"),
              [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sp")], 64n], 0n],
              [
                sym(">"),
                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("nsb")], 32n],
                [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sp")], 32n], 1n]
              ]
            ],
            [sym("ret"), 0n]
          ]
        ]
      ],
      [
        sym("if"),
        [
          sym("and"),
          [sym("!="), sym("wt"), 0n],
          [sym("!="), [sym("call"), "rt_acr_uring_forget_locked", sym("sp"), sym("fd")], 0n]
        ],
        [sym("ret"), 3n]
      ],
      [
        sym("if"),
        [
          sym("or"),
          [sym("!="), sym("wt"), 0n],
          [sym("and"), [sym("!="), sym("r"), 0n], [sym("=="), [sym("and"), sym("st"), 128n], 0n]]
        ],
        [
          sym("progn"),
          [
            sym("store"),
            sym("i32"),
            [sym("i64->ptr"), sym("stp")],
            0n,
            [
              sym("trunc"),
              sym("i32"),
              [
                sym("or"),
                [sym("and"), sym("st"), -224n],
                [
                  sym("if"),
                  [
                    sym("and"),
                    [sym("!="), sym("r"), 0n],
                    [
                      sym("!="),
                      [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 296n],
                      [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 288n]
                    ]
                  ],
                  32n,
                  0n
                ]
              ]
            ]
          ],
          [
            sym("store-rel"),
            sym("i32"),
            [sym("i64->ptr"), sym("stp")],
            4n,
            [
              sym("trunc"),
              sym("i32"),
              [
                sym("+"),
                [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("stp")], 4n]],
                1n
              ]
            ]
          ]
        ]
      ],
      [
        sym("if"),
        [sym("!="), sym("wt"), 0n],
        [
          sym("progn"),
          [
            sym("store-rel"),
            sym("i64"),
            [sym("i64->ptr"), sym("hp")],
            0n,
            [sym("if"), [sym("=="), sym("want"), 0n], 16777216n, sym("want")]
          ],
          [sym("ret"), 1n]
        ]
      ],
      [
        sym("if"),
        [sym("=="), [sym("and"), sym("st"), 128n], 0n],
        [
          sym("let"),
          [
            [
              sym("nws"),
              sym("i64"),
              [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_nwshards"]], 0n]
            ]
          ],
          [
            sym("if"),
            [
              sym("or"),
              [sym("=="), sym("want"), 0n],
              [sym("<="), sym("nws"), 1n],
              [sym("!="), sym("local_p"), 0n]
            ],
            [
              sym("progn"),
              [
                sym("store-rel"),
                sym("i64"),
                [sym("i64->ptr"), sym("hp")],
                0n,
                [sym("if"), [sym("=="), sym("want"), 0n], 16777216n, sym("want")]
              ],
              [sym("ret"), 1n]
            ]
          ],
          [
            sym("if"),
            [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sp")], 64n], 0n],
            [sym("ret"), 0n]
          ],
          [
            sym("store-rel"),
            sym("i64"),
            [sym("i64->ptr"), sym("hp")],
            0n,
            [
              sym("+"),
              [
                sym("urem"),
                [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_home_rr"]], 0n, 1n],
                sym("nws")
              ],
              1n
            ]
          ],
          [sym("ret"), 2n]
        ]
      ],
      [
        sym("if"),
        [sym("!="), sym("want"), 0n],
        [
          sym("progn"),
          [
            sym("if"),
            [sym("<"), [sym("and"), sym("cell"), 16711680n], 196608n],
            [
              sym("progn"),
              [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("hp")], 0n, [sym("+"), sym("cell"), 65536n]],
              [sym("ret"), 0n]
            ]
          ],
          [
            sym("if"),
            [
              sym("and"),
              [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sp")], 64n], 0n],
              [
                sym(">"),
                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("nsb")], 32n],
                [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sp")], 32n], 1n]
              ]
            ],
            [sym("ret"), 0n]
          ]
        ]
      ],
      [
        sym("let"),
        [[sym("held"), sym("i64"), 0n]],
        [
          sym("if"),
          [sym("=="), sym("want"), 0n],
          [sym("progn"), [sym("call-void"), "rt_spin_lock", sym("nsb")], [sym("set!"), sym("held"), 1n]],
          [
            sym("let-mv"),
            [[sym("_seen"), sym("i64")], [sym("ok"), sym("b1")]],
            [sym("cas"), sym("i64"), [sym("i64->ptr"), sym("nsb")], 0n, 0n, 1n],
            [sym("if"), sym("ok"), [sym("set!"), sym("held"), 1n]]
          ]
        ],
        [sym("if"), [sym("=="), sym("held"), 0n], [sym("ret"), 0n]],
        [
          sym("let*"),
          [
            [sym("ev"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 16n]]],
            [sym("g1"), sym("i64"), [sym("and"), [sym("+"), [sym("shr"), sym("st"), 8n], 1n], 16777215n]],
            [sym("gen"), sym("i64"), [sym("if"), [sym("=="), sym("g1"), 0n], 1n, sym("g1")]],
            [sym("epfd"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("nsb")], 8n]]
          ],
          [
            sym("call-void"),
            "rt_acr_reactor_pack_ev",
            sym("ev"),
            2147491847n,
            [sym("or"), [sym("shl"), sym("gen"), 32n], [sym("+"), sym("fd"), 1n]]
          ],
          [
            sym("let"),
            [
              [
                sym("rc"),
                sym("i64"),
                [sym("call"), "rt_acr_sys_epoll_ctl", sym("epfd"), 1n, sym("fd"), sym("ev")]
              ]
            ],
            [
              sym("if"),
              [sym("=="), sym("rc"), -17n],
              [
                sym("set!"),
                sym("rc"),
                [sym("call"), "rt_acr_sys_epoll_ctl", sym("epfd"), 3n, sym("fd"), sym("ev")]
              ]
            ],
            [
              sym("if"),
              [sym("<"), sym("rc"), 0n],
              [sym("progn"), [sym("call-void"), "rt_spin_unlock", sym("nsb")], [sym("ret"), 0n]]
            ]
          ],
          [
            sym("call"),
            "rt_acr_sys_epoll_ctl",
            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sp")], 8n],
            2n,
            sym("fd"),
            0n
          ],
          [
            sym("store"),
            sym("i32"),
            [sym("i64->ptr"), sym("stp")],
            0n,
            [sym("trunc"), sym("i32"), [sym("or"), [sym("shl"), sym("gen"), 8n], [sym("and"), sym("st"), 255n]]]
          ]
        ],
        [
          sym("store-rel"),
          sym("i64"),
          [sym("i64->ptr"), sym("hp")],
          0n,
          [sym("if"), [sym("=="), sym("want"), 0n], 16777216n, sym("want")]
        ],
        [sym("call-void"), "rt_spin_unlock", sym("nsb")],
        [sym("ret"), 1n]
      ]
    ]
  ]]];
}

/** Emit route locking for shard selection and re-homing. */
// local
function xaAcrReactorCoreRouteRoutines(): unknown {
  return [[sym("routine"), "rt_acr_reactor_lock_route", [[sym("fd"), sym("i64")], [sym("persist"), sym("i64")]], sym("->"), [sym("i64")], [sym("attrs"), sym("noguard")], [
    sym("let*"),
    [
      [
        sym("fdst"),
        sym("i64"),
        [
          sym("if"),
          [sym("u<"), sym("fd"), 1048576n],
          [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_fdst"]], 0n],
          0n
        ]
      ],
      [
        sym("hp"),
        sym("i64"),
        [
          sym("if"),
          [sym("!="), sym("fdst"), 0n],
          [sym("+"), [sym("+"), sym("fdst"), 16n], [sym("shl"), sym("fd"), 6n]],
          0n
        ]
      ],
      [
        sym("cw"),
        sym("i64"),
        [
          sym("if"),
          [sym("!="), sym("persist"), 0n],
          [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 122896n]], 0n],
          0n
        ]
      ],
      [sym("moves"), sym("i64"), 0n]
    ],
    [
      sym("if"),
      [sym("and"), [sym("!="), sym("cw"), 0n], [sym("!="), sym("hp"), 0n]],
      [
        sym("let*"),
        [
          [sym("cell0"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("hp")], 0n]],
          [
            sym("want0"),
            sym("i64"),
            [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cw")], 72n], 1n]
          ],
          [
            sym("shs0"),
            sym("i64"),
            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_wshards"]], 0n]
          ]
        ],
        [
          sym("if"),
          [sym("and"), [sym("=="), sym("cell0"), sym("want0")], [sym("!="), sym("shs0"), 0n]],
          [
            sym("let"),
            [[sym("sp0"), sym("i64"), [sym("+"), sym("shs0"), [sym("shl"), [sym("-"), sym("want0"), 1n], 7n]]]],
            [
              sym("if"),
              [sym("!="), [sym("xchg"), sym("i64"), [sym("i64->ptr"), sym("sp0")], 0n, 1n], 0n],
              [sym("call-void"), "rt_spin_lock", sym("sp0")]
            ],
            [
              sym("if"),
              [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("hp")], 0n], sym("want0")],
              [sym("ret"), sym("sp0")]
            ],
            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("sp0")], 0n, 0n]
          ]
        ],
        [
          sym("if"),
          [sym("=="), sym("cell0"), 0n],
          [
            sym("let*"),
            [
              [
                sym("nws"),
                sym("i64"),
                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_nwshards"]], 0n]
              ],
              [
                sym("want"),
                sym("i64"),
                [
                  sym("if"),
                  [sym("and"), [sym(">"), sym("nws"), 1n], [sym("!="), sym("persist"), 2n]],
                  [
                    sym("+"),
                    [
                      sym("urem"),
                      [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_home_rr"]], 0n, 1n],
                      sym("nws")
                    ],
                    1n
                  ],
                  sym("want0")
                ]
              ]
            ],
            [
              sym("if"),
              [sym("and"), [sym("!="), sym("shs0"), 0n], [sym("<="), sym("want"), sym("nws")]],
              [
                sym("let"),
                [[sym("sp"), sym("i64"), [sym("+"), sym("shs0"), [sym("shl"), [sym("-"), sym("want"), 1n], 7n]]]],
                [
                  sym("if"),
                  [sym("!="), [sym("xchg"), sym("i64"), [sym("i64->ptr"), sym("sp")], 0n, 1n], 0n],
                  [sym("call-void"), "rt_spin_lock", sym("sp")]
                ],
                [
                  sym("let-mv"),
                  [[sym("_seen"), sym("i64")], [sym("ok"), sym("b1")]],
                  [sym("cas"), sym("i64"), [sym("i64->ptr"), sym("hp")], 0n, 0n, sym("want")],
                  [sym("if"), sym("ok"), [sym("ret"), sym("sp")]]
                ],
                [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("sp")], 0n, 0n]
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
        sym("let*"),
        [
          [
            sym("tag"),
            sym("i64"),
            [
              sym("if"),
              [sym("=="), sym("hp"), 0n],
              0n,
              [sym("and"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("hp")], 0n], 65535n]
            ]
          ],
          [
            sym("shs"),
            sym("i64"),
            [
              sym("if"),
              [sym("=="), sym("tag"), 0n],
              0n,
              [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_wshards"]], 0n]
            ]
          ],
          [
            sym("sp"),
            sym("i64"),
            [
              sym("if"),
              [sym("=="), sym("tag"), 0n],
              [sym("call"), "rt_acr_reactor_default_shard", sym("fd")],
              [sym("+"), sym("shs"), [sym("shl"), [sym("-"), sym("tag"), 1n], 7n]]
            ]
          ]
        ],
        [
          sym("if"),
          [sym("!="), [sym("xchg"), sym("i64"), [sym("i64->ptr"), sym("sp")], 0n, 1n], 0n],
          [sym("call-void"), "rt_spin_lock", sym("sp")]
        ],
        [
          sym("if"),
          [
            sym("and"),
            [sym("=="), sym("tag"), 0n],
            [sym("=="), [sym("call"), "rt_acr_reactor_claim_fallback", sym("hp")], 0n]
          ],
          [sym("progn"), [sym("call-void"), "rt_spin_unlock", sym("sp")], [sym("continue")]]
        ],
        [
          sym("let"),
          [
            [
              sym("cell"),
              sym("i64"),
              [
                sym("if"),
                [sym("=="), sym("hp"), 0n],
                0n,
                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("hp")], 0n]
              ]
            ]
          ],
          [
            sym("if"),
            [
              sym("and"),
              [sym("=="), [sym("and"), sym("cell"), 65535n], sym("tag")],
              [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sp")], 64n], sym("tag")]
            ],
            [
              sym("progn"),
              [
                sym("if"),
                [
                  sym("or"),
                  [sym("=="), sym("hp"), 0n],
                  [sym(">="), sym("moves"), 2n],
                  [sym("=="), sym("persist"), 0n]
                ],
                [sym("ret"), sym("sp")]
              ],
              [
                sym("if"),
                [sym("=="), sym("cw"), 0n],
                [
                  sym("let"),
                  [
                    [
                      sym("workers"),
                      sym("i64"),
                      [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_workers_ptr"]], 0n]
                    ]
                  ],
                  [
                    sym("if"),
                    [
                      sym("and"),
                      [sym("=="), sym("tag"), 1n],
                      [sym("!="), sym("workers"), 0n],
                      [
                        sym("=="),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_nworkers"]], 0n],
                        1n
                      ],
                      [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("workers")], 176n], 0n]
                    ],
                    [
                      sym("let"),
                      [
                        [
                          sym("rh"),
                          sym("i64"),
                          [sym("call"), "rt_acr_reactor_rehome", sym("sp"), sym("fd"), sym("hp"), sym("cell"), 0n, 0n]
                        ]
                      ],
                      [
                        sym("if"),
                        [sym("!="), sym("rh"), 0n],
                        [
                          sym("progn"),
                          [sym("call-void"), "rt_spin_unlock", sym("sp")],
                          [
                            sym("if"),
                            [sym("=="), sym("rh"), 3n],
                            [sym("call-void"), "rt_acr_uring_retire", sym("sp")],
                            [sym("set!"), sym("moves"), [sym("+"), sym("moves"), 1n]]
                          ],
                          [sym("continue")]
                        ]
                      ]
                    ]
                  ],
                  [sym("ret"), sym("sp")]
                ]
              ],
              [
                sym("let"),
                [
                  [
                    sym("want"),
                    sym("i64"),
                    [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cw")], 72n], 1n]
                  ]
                ],
                [
                  sym("if"),
                  [sym("=="), sym("want"), sym("tag")],
                  [
                    sym("progn"),
                    [
                      sym("if"),
                      [sym("!="), sym("cell"), sym("tag")],
                      [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("hp")], 0n, sym("tag")]
                    ],
                    [sym("ret"), sym("sp")]
                  ]
                ],
                [
                  sym("let"),
                  [
                    [
                      sym("rh"),
                      sym("i64"),
                      [
                        sym("call"),
                        "rt_acr_reactor_rehome",
                        sym("sp"),
                        sym("fd"),
                        sym("hp"),
                        sym("cell"),
                        sym("want"),
                        [sym("if"), [sym("=="), sym("persist"), 2n], 1n, 0n]
                      ]
                    ]
                  ],
                  [sym("if"), [sym("=="), sym("rh"), 0n], [sym("ret"), sym("sp")]],
                  [
                    sym("if"),
                    [sym("=="), sym("rh"), 3n],
                    [
                      sym("progn"),
                      [sym("call-void"), "rt_spin_unlock", sym("sp")],
                      [sym("call-void"), "rt_acr_uring_retire", sym("sp")],
                      [sym("continue")]
                    ]
                  ],
                  [
                    sym("set!"),
                    sym("moves"),
                    [sym("if"), [sym("=="), sym("rh"), 2n], 2n, [sym("+"), sym("moves"), 1n]]
                  ]
                ]
              ]
            ]
          ]
        ],
        [sym("call-void"), "rt_spin_unlock", sym("sp")]
      ]
    ]
  ], [sym("ret"), 0n]]];
}

/** Emit epoll event packing and the indexed deadline min-heap. */
// local
function xaAcrReactorCoreHeapRoutines(): unknown {
  return [
    [
      sym("routine"),
      "rt_acr_reactor_pack_ev",
      [[sym("ev_ptr"), sym("i64")], [sym("ev_mask"), sym("i64")], [sym("data_val"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("store"),
        sym("i32"),
        [sym("i64->ptr"), sym("ev_ptr")],
        0n,
        [sym("trunc"), sym("i32"), sym("ev_mask")]
      ],
      [
        sym("if"),
        [sym("=="), [sym("arch-id")], 0n],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ev_ptr")], 4n, sym("data_val")],
        [
          sym("progn"),
          [sym("store"), sym("i32"), [sym("i64->ptr"), sym("ev_ptr")], 4n, [sym("trunc"), sym("i32"), 0n]],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ev_ptr")], 8n, sym("data_val")]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_reactor_fdwt_ptr",
      [[sym("fd"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [sym("or"), [sym("<"), sym("fd"), 0n], [sym(">="), sym("fd"), 1048576n]],
        [sym("ret"), 0n]
      ],
      [
        sym("let"),
        [
          [
            sym("tbl"),
            sym("i64"),
            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_fdst"]], 0n]
          ]
        ],
        [sym("if"), [sym("=="), sym("tbl"), 0n], [sym("ret"), 0n]],
        [sym("ret"), [sym("+"), [sym("+"), sym("tbl"), 8n], [sym("shl"), sym("fd"), 6n]]]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_reactor_heap_place",
      [[sym("hp"), sym("i64")], [sym("i"), sym("i64")], [sym("dl"), sym("i64")], [sym("w"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("e"), sym("i64"), [sym("+"), sym("hp"), [sym("shl"), sym("i"), 4n]]]],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("e")], 0n, sym("dl")],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("e")], 8n, sym("w")],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 88n, [sym("+"), sym("i"), 1n]]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_reactor_heap_up",
      [[sym("hp"), sym("i64")], [sym("i0"), sym("i64")], [sym("dl"), sym("i64")], [sym("w"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("i"), sym("i64"), sym("i0")]],
        [
          sym("while"),
          [sym(">"), sym("i"), 0n],
          [
            sym("let*"),
            [
              [sym("p"), sym("i64"), [sym("shr"), [sym("-"), sym("i"), 1n], 1n]],
              [sym("pe"), sym("i64"), [sym("+"), sym("hp"), [sym("shl"), sym("p"), 4n]]],
              [sym("pdl"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pe")], 0n]]
            ],
            [sym("if"), [sym("<="), sym("pdl"), sym("dl")], [sym("break")]],
            [
              sym("call-void"),
              "rt_acr_reactor_heap_place",
              sym("hp"),
              sym("i"),
              sym("pdl"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pe")], 8n]
            ],
            [sym("set!"), sym("i"), sym("p")]
          ]
        ],
        [sym("call-void"), "rt_acr_reactor_heap_place", sym("hp"), sym("i"), sym("dl"), sym("w")]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_reactor_heap_down",
      [
        [sym("hp"), sym("i64")],
        [sym("n"), sym("i64")],
        [sym("i0"), sym("i64")],
        [sym("dl"), sym("i64")],
        [sym("w"), sym("i64")]
      ],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("i"), sym("i64"), sym("i0")]],
        [
          sym("while"),
          [sym("=="), 1n, 1n],
          [
            sym("let"),
            [[sym("c"), sym("i64"), [sym("+"), [sym("shl"), sym("i"), 1n], 1n]]],
            [sym("if"), [sym(">="), sym("c"), sym("n")], [sym("break")]],
            [
              sym("let"),
              [
                [
                  sym("cdl"),
                  sym("i64"),
                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("hp"), [sym("shl"), sym("c"), 4n]]], 0n]
                ]
              ],
              [
                sym("if"),
                [sym("<"), [sym("+"), sym("c"), 1n], sym("n")],
                [
                  sym("let"),
                  [
                    [
                      sym("rdl"),
                      sym("i64"),
                      [
                        sym("load"),
                        sym("i64"),
                        [sym("i64->ptr"), [sym("+"), sym("hp"), [sym("shl"), [sym("+"), sym("c"), 1n], 4n]]],
                        0n
                      ]
                    ]
                  ],
                  [
                    sym("if"),
                    [sym("<"), sym("rdl"), sym("cdl")],
                    [
                      sym("progn"),
                      [sym("set!"), sym("c"), [sym("+"), sym("c"), 1n]],
                      [sym("set!"), sym("cdl"), sym("rdl")]
                    ]
                  ]
                ]
              ],
              [sym("if"), [sym("<="), sym("dl"), sym("cdl")], [sym("break")]],
              [
                sym("call-void"),
                "rt_acr_reactor_heap_place",
                sym("hp"),
                sym("i"),
                sym("cdl"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("hp"), [sym("shl"), sym("c"), 4n]]], 8n]
              ],
              [sym("set!"), sym("i"), sym("c")]
            ]
          ]
        ],
        [sym("call-void"), "rt_acr_reactor_heap_place", sym("hp"), sym("i"), sym("dl"), sym("w")]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_reactor_heap_push",
      [[sym("sb"), sym("i64")], [sym("w"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 104n]],
          [sym("cap"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 112n]],
          [sym("hp"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 96n]]
        ],
        [
          sym("if"),
          [sym(">="), sym("n"), sym("cap")],
          [
            sym("let"),
            [
              [
                sym("ncap"),
                sym("i64"),
                [sym("if"), [sym("=="), sym("cap"), 0n], 256n, [sym("shl"), sym("cap"), 1n]]
              ]
            ],
            [sym("if"), [sym(">"), sym("ncap"), 268435456n], [sym("ret"), -12n]],
            [
              sym("let"),
              [
                [
                  sym("nb"),
                  sym("i64"),
                  [sym("sys"), sym("mmap"), 0n, [sym("shl"), sym("ncap"), 4n], 3n, 34n, -1n, 0n]
                ]
              ],
              [
                sym("if"),
                [sym("or"), [sym("<="), sym("nb"), 0n], [sym("u>"), sym("nb"), -4096n]],
                [sym("ret"), -12n]
              ],
              [
                sym("if"),
                [sym(">"), sym("n"), 0n],
                [
                  sym("memcpy"),
                  [sym("i64->ptr"), sym("nb")],
                  [sym("i64->ptr"), sym("hp")],
                  [sym("shl"), sym("n"), 4n]
                ]
              ],
              [
                sym("if"),
                [sym("!="), sym("hp"), 0n],
                [sym("sys-void"), sym("munmap"), sym("hp"), [sym("shl"), sym("cap"), 4n]]
              ],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sb")], 96n, sym("nb")],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sb")], 112n, sym("ncap")],
              [sym("set!"), sym("hp"), sym("nb")]
            ]
          ]
        ],
        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("sb")], 104n, [sym("+"), sym("n"), 1n]],
        [
          sym("call-void"),
          "rt_acr_reactor_heap_up",
          sym("hp"),
          sym("n"),
          [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 32n],
          sym("w")
        ],
        [sym("ret"), 0n]
      ]
    ]
  ];
}

/** Emit heap removal, waiter link/unlink and one-shot rearm or delete. */
// local
function xaAcrReactorCoreLinkRoutines(): unknown {
  return [
    [
      sym("routine"),
      "rt_acr_reactor_heap_remove",
      [[sym("sb"), sym("i64")], [sym("w"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("hi"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 88n]],
          [sym("cnt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 104n]],
          [sym("hp"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 96n]]
        ],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 88n, 0n],
        [
          sym("if"),
          [sym("or"), [sym("<="), sym("hi"), 0n], [sym(">"), sym("hi"), sym("cnt")]],
          [sym("ret")]
        ],
        [
          sym("if"),
          [
            sym("!="),
            [
              sym("load"),
              sym("i64"),
              [sym("i64->ptr"), [sym("+"), sym("hp"), [sym("shl"), [sym("-"), sym("hi"), 1n], 4n]]],
              8n
            ],
            sym("w")
          ],
          [sym("ret")]
        ],
        [
          sym("let"),
          [
            [sym("i"), sym("i64"), [sym("-"), sym("hi"), 1n]],
            [sym("n"), sym("i64"), [sym("-"), sym("cnt"), 1n]]
          ],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sb")], 104n, sym("n")],
          [
            sym("if"),
            [sym("=="), sym("n"), 0n],
            [
              sym("let"),
              [
                [
                  sym("hint"),
                  sym("i64"),
                  [sym("if"), [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 64n], 0n], 32n, 40n]
                ]
              ],
              [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("sb"), sym("hint")]], 0n, 0n]
            ]
          ],
          [sym("if"), [sym("=="), sym("i"), sym("n")], [sym("ret")]],
          [
            sym("let*"),
            [
              [sym("le"), sym("i64"), [sym("+"), sym("hp"), [sym("shl"), sym("n"), 4n]]],
              [sym("ldl"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("le")], 0n]],
              [sym("lw"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("le")], 8n]]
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
                    sym("load"),
                    sym("i64"),
                    [
                      sym("i64->ptr"),
                      [sym("+"), sym("hp"), [sym("shl"), [sym("shr"), [sym("-"), sym("i"), 1n], 1n], 4n]]
                    ],
                    0n
                  ]
                ]
              ],
              [sym("call-void"), "rt_acr_reactor_heap_up", sym("hp"), sym("i"), sym("ldl"), sym("lw")],
              [sym("call-void"), "rt_acr_reactor_heap_down", sym("hp"), sym("n"), sym("i"), sym("ldl"), sym("lw")]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_reactor_link_locked",
      [[sym("whd"), sym("i64")], [sym("w"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("old_hd"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("whd")], 0n]]],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 0n, sym("old_hd")],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 8n, 0n],
        [
          sym("if"),
          [sym("!="), sym("old_hd"), 0n],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("old_hd")], 8n, sym("w")]
        ],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("whd")], 0n, sym("w")],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 120n, 0n],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 128n, 0n],
        [
          sym("let*"),
          [
            [sym("wfd"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 16n]],
            [
              sym("fdst"),
              sym("i64"),
              [
                sym("if"),
                [sym("u<"), sym("wfd"), 1048576n],
                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_fdst"]], 0n],
                0n
              ]
            ],
            [
              sym("wp"),
              sym("i64"),
              [
                sym("if"),
                [sym("!="), sym("fdst"), 0n],
                [sym("+"), [sym("+"), sym("fdst"), 8n], [sym("shl"), sym("wfd"), 6n]],
                0n
              ]
            ]
          ],
          [
            sym("if"),
            [sym("!="), sym("wp"), 0n],
            [
              sym("let"),
              [[sym("fh"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wp")], 0n]]],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 120n, sym("fh")],
              [
                sym("if"),
                [sym("!="), sym("fh"), 0n],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("fh")], 128n, sym("w")]
              ],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("wp")], 0n, sym("w")]
            ]
          ]
        ]
      ],
      [
        sym("let*"),
        [
          [sym("sb"), sym("i64"), [sym("-"), sym("whd"), 24n]],
          [sym("owner"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 64n]]
        ],
        [
          sym("if"),
          [sym("!="), sym("owner"), 0n],
          [
            sym("let"),
            [
              [
                sym("cw"),
                sym("i64"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 122896n]], 0n]
              ]
            ],
            [
              sym("if"),
              [
                sym("and"),
                [sym("!="), sym("cw"), 0n],
                [
                  sym("=="),
                  [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cw")], 72n], 1n],
                  sym("owner")
                ]
              ],
              [
                sym("store-rel"),
                sym("i64"),
                [sym("i64->ptr"), sym("sb")],
                32n,
                [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 32n], 1n]
              ],
              [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("sb")], 32n, 1n]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_reactor_unlink_locked",
      [[sym("whd"), sym("i64")], [sym("w"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 88n], 0n],
        [sym("call-void"), "rt_acr_reactor_heap_remove", [sym("-"), sym("whd"), 24n], sym("w")]
      ],
      [
        sym("let*"),
        [
          [sym("nxt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 0n]],
          [sym("prv"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 8n]],
          [sym("wfd"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 16n]],
          [
            sym("fdst"),
            sym("i64"),
            [
              sym("if"),
              [sym("u<"), sym("wfd"), 1048576n],
              [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_fdst"]], 0n],
              0n
            ]
          ],
          [
            sym("wp"),
            sym("i64"),
            [
              sym("if"),
              [sym("!="), sym("fdst"), 0n],
              [sym("+"), [sym("+"), sym("fdst"), 8n], [sym("shl"), sym("wfd"), 6n]],
              0n
            ]
          ]
        ],
        [
          sym("if"),
          [sym("!="), sym("prv"), 0n],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("prv")], 0n, sym("nxt")],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("whd")], 0n, sym("nxt")]
        ],
        [
          sym("if"),
          [sym("!="), sym("nxt"), 0n],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("nxt")], 8n, sym("prv")]
        ],
        [
          sym("if"),
          [sym("!="), sym("wp"), 0n],
          [
            sym("let"),
            [
              [sym("fn"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 120n]],
              [sym("fp"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 128n]]
            ],
            [
              sym("if"),
              [sym("!="), sym("fp"), 0n],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("fp")], 120n, sym("fn")],
              [
                sym("if"),
                [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wp")], 0n], sym("w")],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("wp")], 0n, sym("fn")]
              ]
            ],
            [
              sym("if"),
              [sym("!="), sym("fn"), 0n],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("fn")], 128n, sym("fp")]
            ]
          ]
        ],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 0n, 0n],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 8n, 0n],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 120n, 0n],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 128n, 0n],
        [
          sym("let"),
          [[sym("sb"), sym("i64"), [sym("-"), sym("whd"), 24n]]],
          [
            sym("if"),
            [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 64n], 0n],
            [
              sym("let"),
              [
                [sym("ring"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 48n]],
                [
                  sym("remaining"),
                  sym("i64"),
                  [sym("-"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 32n], 1n]
                ]
              ],
              [
                sym("if"),
                [sym("!="), sym("ring"), 0n],
                [
                  sym("progn"),
                  [
                    sym("if"),
                    [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ring")], 280n], sym("w")],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ring")], 280n, sym("nxt")]
                  ],
                  [
                    sym("if"),
                    [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 112n], 6n],
                    [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("ring")], 4200n, 1n]
                  ]
                ]
              ],
              [
                sym("if"),
                [sym("=="), sym("remaining"), 0n],
                [
                  sym("progn"),
                  [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("sb")], 80n, 0n],
                  [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("sb")], 40n, 0n]
                ]
              ],
              [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("sb")], 32n, sym("remaining")]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_reactor_fd_iter",
      [[sym("whd"), sym("i64")], [sym("fd"), sym("i64")]],
      sym("->"),
      [sym("i64"), sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("wp"), sym("i64"), [sym("call"), "rt_acr_reactor_fdwt_ptr", sym("fd")]]],
        [
          sym("if"),
          [sym("=="), sym("wp"), 0n],
          [sym("ret"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("whd")], 0n], 0n]
        ],
        [sym("ret"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wp")], 0n], 120n]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_reactor_rearm_or_del_locked",
      [[sym("whd"), sym("i64")], [sym("epfd"), sym("i64")], [sym("fd"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [sym("if"), [sym("<"), sym("fd"), 0n], [sym("ret")]],
      [
        sym("let-mv"),
        [[sym("c0"), sym("i64")], [sym("noff"), sym("i64")]],
        [sym("call"), "rt_acr_reactor_fd_iter", sym("whd"), sym("fd")],
        [
          sym("let"),
          [[sym("cur"), sym("i64"), sym("c0")], [sym("mask"), sym("i64"), 0n], [sym("rep"), sym("i64"), 0n]],
          [
            sym("while"),
            [sym("!="), sym("cur"), 0n],
            [
              sym("if"),
              [
                sym("and"),
                [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 16n], sym("fd")],
                [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 112n], 0n]
              ],
              [
                sym("progn"),
                [
                  sym("set!"),
                  sym("mask"),
                  [sym("or"), sym("mask"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 24n]]
                ],
                [sym("if"), [sym("=="), sym("rep"), 0n], [sym("set!"), sym("rep"), sym("cur")]]
              ]
            ],
            [
              sym("set!"),
              sym("cur"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cur"), sym("noff")]], 0n]
            ]
          ],
          [
            sym("if"),
            [sym("=="), sym("rep"), 0n],
            [sym("call"), "rt_acr_sys_epoll_ctl", sym("epfd"), 2n, sym("fd"), 0n],
            [
              sym("let"),
              [[sym("ev_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 16n]]]],
              [
                sym("call-void"),
                "rt_acr_reactor_pack_ev",
                sym("ev_i"),
                [sym("or"), sym("mask"), 1073741824n],
                [
                  sym("or"),
                  [sym("shl"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rep")], 136n], 32n],
                  [sym("+"), sym("fd"), 1n]
                ]
              ],
              [
                sym("let"),
                [
                  [
                    sym("rc"),
                    sym("i64"),
                    [sym("call"), "rt_acr_sys_epoll_ctl", sym("epfd"), 3n, sym("fd"), sym("ev_i")]
                  ]
                ],
                [
                  sym("if"),
                  [sym("=="), sym("rc"), -2n],
                  [sym("call"), "rt_acr_sys_epoll_ctl", sym("epfd"), 1n, sym("fd"), sym("ev_i")]
                ]
              ]
            ]
          ]
        ]
      ]
    ]
  ];
}

/** Emit fd state/epoch pointers, edge-trigger checks, wake lists and the timed epoll wait. */
// local
function xaAcrReactorCoreFdstRoutines(): unknown {
  return [
    [
      sym("routine"),
      "rt_acr_reactor_fdst_ptr",
      [[sym("fd"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [sym("or"), [sym("<"), sym("fd"), 0n], [sym(">="), sym("fd"), 1048576n]],
        [sym("ret"), 0n]
      ],
      [
        sym("let"),
        [
          [
            sym("tbl"),
            sym("i64"),
            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_fdst"]], 0n]
          ]
        ],
        [sym("if"), [sym("=="), sym("tbl"), 0n], [sym("ret"), 0n]],
        [sym("ret"), [sym("+"), sym("tbl"), [sym("shl"), sym("fd"), 6n]]]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_reactor_fdep_ptr",
      [[sym("fd"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [sym("or"), [sym("<"), sym("fd"), 0n], [sym(">="), sym("fd"), 1048576n]],
        [sym("ret"), 0n]
      ],
      [
        sym("let"),
        [
          [
            sym("tbl"),
            sym("i64"),
            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_fdst"]], 0n]
          ]
        ],
        [sym("if"), [sym("=="), sym("tbl"), 0n], [sym("ret"), 0n]],
        [sym("ret"), [sym("+"), [sym("+"), sym("tbl"), 4n], [sym("shl"), sym("fd"), 6n]]]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_reactor_fd_et_locked",
      [[sym("fd"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("sp"), sym("i64"), [sym("call"), "rt_acr_reactor_fdst_ptr", sym("fd")]]],
        [sym("if"), [sym("=="), sym("sp"), 0n], [sym("ret"), 0n]],
        [
          sym("ret"),
          [
            sym("if"),
            [
              sym("!="),
              [
                sym("and"),
                [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("sp")], 0n]],
                128n
              ],
              0n
            ],
            1n,
            0n
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_reactor_wake_list",
      [[sym("wake_head"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("cur"), sym("i64"), sym("wake_head")]],
        [
          sym("while"),
          [sym("!="), sym("cur"), 0n],
          [
            sym("let"),
            [
              [sym("nxt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0n]],
              [sym("act"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 40n]]
            ],
            [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("act")], 208n, 1n],
            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("cur")], 56n, 1n],
            [sym("call-void"), "rt_acr_wake_from_io", sym("act")],
            [sym("call-void"), "rt_acr_desc_release", sym("act")],
            [sym("set!"), sym("cur"), sym("nxt")]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_reactor_timeout_ns",
      [[sym("dl"), sym("i64")], [sym("now"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("if"), [sym("=="), sym("dl"), 0n], [sym("ret"), -1n]],
      [
        sym("if"),
        [sym("or"), [sym("<"), sym("now"), 0n], [sym("<="), sym("dl"), sym("now")]],
        [sym("ret"), 0n]
      ],
      [
        sym("let"),
        [[sym("d"), sym("i64"), [sym("-"), sym("dl"), sym("now")]]],
        [sym("ret"), [sym("if"), [sym(">="), sym("d"), 1000000000n], 1000000000n, sym("d")]]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_reactor_epoll_wait",
      [
        [sym("epfd"), sym("i64")],
        [sym("buf"), sym("i64")],
        [sym("ns"), sym("i64")],
        [sym("ts"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [
          sym("android"),
          [
            sym("if"),
            [sym("<="), sym("ns"), 0n],
            [sym("tailcall"), "rt_acr_sys_epoll_pwait", sym("epfd"), sym("buf"), 64n, sym("ns"), 0n, 8n]
          ],
          [
            sym("tailcall"),
            "rt_acr_sys_epoll_pwait",
            sym("epfd"),
            sym("buf"),
            64n,
            [sym("sdiv"), [sym("+"), sym("ns"), 999999n], 1000000n],
            0n,
            8n
          ]
        ],
        [
          sym("portable"),
          [
            sym("if"),
            [sym("<="), sym("ns"), 0n],
            [sym("tailcall"), "rt_acr_sys_epoll_pwait", sym("epfd"), sym("buf"), 64n, sym("ns"), 0n, 8n]
          ],
          [
            sym("if"),
            [sym(">="), sym("ns"), 10000000n],
            [
              sym("tailcall"),
              "rt_acr_sys_epoll_pwait",
              sym("epfd"),
              sym("buf"),
              64n,
              [sym("sdiv"), [sym("+"), sym("ns"), 999999n], 1000000n],
              0n,
              8n
            ]
          ],
          [
            sym("let"),
            [[sym("disabled"), sym("i64"), [sym("sym-addr"), "acr_reactor_no_pwait2"]]],
            [
              sym("if"),
              [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("disabled")], 0n], 0n],
              [
                sym("let"),
                [[sym("sec"), sym("i64"), [sym("if"), [sym(">="), sym("ns"), 1000000000n], 1n, 0n]]],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ts")], 0n, sym("sec")],
                [
                  sym("store"),
                  sym("i64"),
                  [sym("i64->ptr"), sym("ts")],
                  8n,
                  [sym("-"), sym("ns"), [sym("*"), sym("sec"), 1000000000n]]
                ],
                [
                  sym("let"),
                  [
                    [
                      sym("rc"),
                      sym("i64"),
                      [sym("call"), "rt_acr_sys_epoll_pwait2", sym("epfd"), sym("buf"), 64n, sym("ts"), 0n, 8n]
                    ]
                  ],
                  [
                    sym("if"),
                    [
                      sym("and"),
                      [sym("!="), sym("rc"), -38n],
                      [sym("!="), sym("rc"), -1n],
                      [sym("!="), sym("rc"), -13n]
                    ],
                    [sym("ret"), sym("rc")]
                  ],
                  [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("disabled")], 0n, 1n]
                ]
              ]
            ]
          ],
          [
            sym("tailcall"),
            "rt_acr_sys_epoll_pwait",
            sym("epfd"),
            sym("buf"),
            64n,
            [sym("sdiv"), [sym("+"), sym("ns"), 999999n], 1000000n],
            0n,
            8n
          ]
        ]
      ]
    ]
  ];
}

/** Emit bounded hit-adaptive active-worker epoll micro-recheck before OS sleep. */
// local
function xaAcrReactorCoreRepollRoutines(): unknown {
  return [
    [
      sym("routine"),
      "rt_acr_reactor_epoll_repoll",
      [
        [sym("w"), sym("i64")],
        [sym("epfd"), sym("i64")],
        [sym("ev_buf"), sym("i64")],
        [sym("self_act"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("stc"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 48n]],
          [
            sym("bud"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc"), 128088n]], 0n]
          ]
        ],
        [
          sym("if"),
          [sym("<="), sym("bud"), 0n],
          [
            sym("let"),
            [
              [
                sym("pc"),
                sym("i64"),
                [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc"), 128096n]], 0n], 1n]
              ]
            ],
            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc"), 128096n]], 0n, sym("pc")],
            [sym("if"), [sym("!="), [sym("and"), sym("pc"), 15n], 0n], [sym("ret"), 0n]],
            [sym("set!"), sym("bud"), 1n]
          ]
        ],
        [
          sym("let"),
          [[sym("r"), sym("i64"), 0n]],
          [
            sym("while"),
            [sym("<"), sym("r"), sym("bud")],
            [
              sym("impl"),
              [
                sym("acr-lib"),
                [
                  sym("if"),
                  [
                    sym("!="),
                    [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_lib_stopping"]], 0n],
                    0n
                  ],
                  [sym("ret"), 0n]
                ]
              ]
            ],
            [
              sym("let"),
              [[sym("s"), sym("i64"), 0n]],
              [
                sym("while"),
                [sym("<"), sym("s"), 24n],
                [
                  sym("if"),
                  [
                    sym("or"),
                    [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("w")], 8n], 0n],
                    [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("w")], 80n], 0n],
                    [
                      sym("!="),
                      [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc"), 130304n]], 0n],
                      0n
                    ],
                    [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("self_act")], 216n], 0n],
                    [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("self_act")], 192n], 2n]
                  ],
                  [sym("ret"), 0n]
                ],
                [sym("spin-hint")],
                [sym("spin-hint")],
                [sym("spin-hint")],
                [sym("spin-hint")],
                [sym("set!"), sym("s"), [sym("+"), sym("s"), 4n]]
              ]
            ],
            [
              sym("let"),
              [
                [
                  sym("n"),
                  sym("i64"),
                  [sym("call"), "rt_acr_sys_epoll_pwait", sym("epfd"), sym("ev_buf"), 64n, 0n, 0n, 8n]
                ]
              ],
              [
                sym("if"),
                [sym(">"), sym("n"), 0n],
                [
                  sym("progn"),
                  [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), [sym("+"), sym("stc"), 128088n]],
                    0n,
                    [sym("if"), [sym("<"), sym("bud"), 3n], [sym("+"), sym("bud"), 1n], 3n]
                  ],
                  [sym("ret"), sym("n")]
                ]
              ],
              [sym("if"), [sym("<"), sym("n"), 0n], [sym("ret"), sym("n")]]
            ],
            [sym("set!"), sym("r"), [sym("+"), sym("r"), 1n]]
          ]
        ],
        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc"), 128088n]], 0n, 0n],
        [sym("ret"), 0n]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_reactor_arm_rel_idle",
      [
        [sym("w"), sym("i64")],
        [sym("sh"), sym("i64")],
        [sym("stc"), sym("i64")],
        [sym("is_own"), sym("i64")],
        [sym("take_first"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("now2"), sym("i64"), [sym("call"), "rt_acr_now_ns"]]],
        [
          sym("if"),
          [
            sym("and"),
            [sym("!="), sym("is_own"), 0n],
            [sym(">"), sym("now2"), 0n],
            [
              sym(">"),
              sym("now2"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc"), 126464n]], 0n]
            ]
          ],
          [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc"), 126464n]], 0n, sym("now2")]
        ],
        [sym("call-void"), "rt_spin_lock", sym("sh")],
        [
          sym("let-mv"),
          [[sym("_nx"), sym("i64")], [sym("wake"), sym("i64")]],
          [
            sym("call"),
            "rt_acr_reactor_expire_locked",
            sym("sh"),
            [sym("if"), [sym("<"), sym("now2"), 0n], 9223372036854775807n, sym("now2")],
            0n
          ],
          [sym("call-void"), "rt_spin_unlock", sym("sh")],
          [
            sym("if"),
            [sym("!="), sym("is_own"), 0n],
            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc"), 127512n]], 0n, 0n]
          ],
          [
            sym("if"),
            [sym("!="), sym("wake"), 0n],
            [sym("ret"), [sym("call"), "rt_acr_wake_batch_on_worker", sym("w"), sym("wake"), sym("take_first")]]
          ],
          [sym("ret"), 0n]
        ]
      ]
    ]
  ];
}

/** Emit shard polling and the stalled-peer probe. */
// local
function xaAcrReactorCorePollRoutines(): unknown {
  return [[sym("routine"), "rt_acr_reactor_poll_shard_ex", [
    [sym("w"), sym("i64")],
    [sym("sid"), sym("i64")],
    [sym("blocking"), sym("i64")],
    [sym("timer_dl"), sym("i64")],
    [sym("take_first"), sym("i64")],
    [sym("out_act"), sym("i64")]
  ], sym("->"), null, [sym("attrs"), sym("noguard")], [sym("let"), [
    [
      sym("shs"),
      sym("i64"),
      [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_wshards"]], 0n]
    ]
  ], [sym("if"), [sym("=="), sym("shs"), 0n], [sym("ret")]], [sym("let"), [
    [
      sym("nsh"),
      sym("i64"),
      [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_nwshards"]], 0n]
    ]
  ], [
    sym("if"),
    [sym("or"), [sym("<"), sym("sid"), 0n], [sym(">="), sym("sid"), sym("nsh")]],
    [sym("ret")]
  ], [sym("let"), [[sym("sh"), sym("i64"), [sym("+"), sym("shs"), [sym("shl"), sym("sid"), 7n]]]], [
    sym("if"),
    [
      sym("and"),
      [sym("<="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("sh")], 32n], 0n],
      [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("sh")], 48n], 0n]
    ],
    [sym("ret")]
  ], [
    sym("let"),
    [[sym("held"), sym("i64"), 0n]],
    [
      sym("while"),
      [sym("=="), sym("held"), 0n],
      [
        sym("let-mv"),
        [[sym("_old"), sym("i64")], [sym("ok"), sym("b1")]],
        [sym("cas"), sym("i64"), [sym("i64->ptr"), sym("sh")], 88n, 0n, 1n],
        [
          sym("if"),
          sym("ok"),
          [sym("set!"), sym("held"), 1n],
          [sym("if"), [sym("=="), sym("blocking"), 0n], [sym("ret")], [sym("spin-hint")]]
        ]
      ]
    ]
  ], [
    sym("let*"),
    [
      [sym("first_act"), sym("i64"), 0n],
      [sym("ndl"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("sh")], 40n]],
      [
        sym("is_own"),
        sym("i64"),
        [
          sym("if"),
          [sym("=="), sym("sid"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 72n]],
          1n,
          0n
        ]
      ],
      [sym("stc"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 48n]],
      [
        sym("def_rel"),
        sym("i64"),
        [
          sym("if"),
          [sym("!="), [sym("and"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("sh")], 80n], 2n], 0n],
          1n,
          0n
        ]
      ],
      [
        sym("need_clk"),
        sym("i64"),
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), sym("ndl"), 0n],
            [
              sym("and"),
              [sym("!="), sym("blocking"), 0n],
              [sym("or"), [sym(">"), sym("timer_dl"), 0n], [sym("!="), sym("def_rel"), 0n]]
            ],
            [sym("and"), [sym("!="), sym("def_rel"), 0n], [sym("=="), sym("is_own"), 0n]]
          ],
          1n,
          0n
        ]
      ],
      [sym("now"), sym("i64"), 0n],
      [sym("arm_now"), sym("i64"), 0n],
      [sym("ns"), sym("i64"), 0n],
      [sym("do_wait"), sym("i64"), 1n]
    ],
    [
      sym("if"),
      [
        sym("and"),
        [sym("=="), sym("need_clk"), 0n],
        [sym("!="), sym("def_rel"), 0n],
        [sym("!="), sym("is_own"), 0n]
      ],
      [
        sym("let"),
        [
          [
            sym("pc_d"),
            sym("i64"),
            [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc"), 128104n]], 0n], 1n]
          ]
        ],
        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc"), 128104n]], 0n, sym("pc_d")],
        [
          sym("if"),
          [
            sym("or"),
            [sym("=="), [sym("and"), sym("pc_d"), 3n], 0n],
            [sym("<="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc"), 127512n]], 0n], 1n]
          ],
          [sym("set!"), sym("need_clk"), 1n]
        ]
      ]
    ],
    [
      sym("if"),
      [sym("!="), sym("need_clk"), 0n],
      [sym("set!"), sym("now"), [sym("call"), "rt_acr_now_ns"]]
    ],
    [
      sym("if"),
      [sym("!="), sym("is_own"), 0n],
      [
        sym("progn"),
        [
          sym("if"),
          [
            sym("and"),
            [sym(">"), sym("now"), 0n],
            [
              sym(">"),
              sym("now"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc"), 126464n]], 0n]
            ]
          ],
          [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc"), 126464n]], 0n, sym("now")]
        ],
        [
          sym("if"),
          [sym("=="), sym("def_rel"), 0n],
          [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc"), 127512n]], 0n, 0n],
          [
            sym("if"),
            [sym("!="), sym("need_clk"), 0n],
            [
              sym("let"),
              [
                [
                  sym("t0"),
                  sym("i64"),
                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc"), 127512n]], 0n]
                ]
              ],
              [
                sym("if"),
                [sym("<="), sym("t0"), 1n],
                [
                  sym("if"),
                  [sym(">"), sym("now"), 0n],
                  [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc"), 127512n]], 0n, sym("now")]
                ],
                [
                  sym("if"),
                  [
                    sym("or"),
                    [sym("<"), sym("now"), sym("t0")],
                    [sym(">="), [sym("-"), sym("now"), sym("t0")], 12000000n]
                  ],
                  [sym("set!"), sym("arm_now"), 1n]
                ]
              ]
            ]
          ]
        ]
      ],
      [
        sym("if"),
        [sym("and"), [sym("!="), sym("def_rel"), 0n], [sym("=="), sym("blocking"), 0n]],
        [sym("set!"), sym("arm_now"), 1n]
      ]
    ],
    [
      sym("while"),
      [
        sym("or"),
        [sym("!="), sym("arm_now"), 0n],
        [
          sym("and"),
          [sym("!="), sym("ndl"), 0n],
          [sym("or"), [sym("<"), sym("now"), 0n], [sym(">="), sym("now"), sym("ndl")]]
        ]
      ],
      [sym("set!"), sym("arm_now"), 0n],
      [sym("call-void"), "rt_spin_lock", sym("sh")],
      [
        sym("let-mv"),
        [[sym("next"), sym("i64")], [sym("wake"), sym("i64")]],
        [
          sym("call"),
          "rt_acr_reactor_expire_locked",
          sym("sh"),
          [sym("if"), [sym("<"), sym("now"), 0n], 9223372036854775807n, sym("now")],
          0n
        ],
        [sym("call-void"), "rt_spin_unlock", sym("sh")],
        [sym("set!"), sym("ndl"), sym("next")],
        [sym("set!"), sym("def_rel"), 0n],
        [
          sym("if"),
          [sym("!="), sym("is_own"), 0n],
          [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc"), 127512n]], 0n, 0n]
        ],
        [
          sym("if"),
          [sym("!="), sym("wake"), 0n],
          [
            sym("let"),
            [
              [
                sym("first"),
                sym("i64"),
                [
                  sym("call"),
                  "rt_acr_wake_batch_on_worker",
                  sym("w"),
                  sym("wake"),
                  [sym("if"), [sym("=="), sym("first_act"), 0n], sym("take_first"), 0n]
                ]
              ]
            ],
            [sym("if"), [sym("!="), sym("first"), 0n], [sym("set!"), sym("first_act"), sym("first")]]
          ]
        ]
      ]
    ],
    [
      sym("if"),
      [
        sym("and"),
        [sym("=="), sym("first_act"), 0n],
        [sym("!="), sym("do_wait"), 0n],
        [sym("!="), sym("blocking"), 0n]
      ],
      [
        sym("let*"),
        [
          [
            sym("cap_rel"),
            sym("i64"),
            [
              sym("if"),
              [sym("and"), [sym("!="), sym("def_rel"), 0n], [sym(">"), sym("now"), 0n]],
              [sym("+"), sym("now"), 2000000n],
              0n
            ]
          ],
          [
            sym("eff_ndl"),
            sym("i64"),
            [
              sym("if"),
              [
                sym("and"),
                [sym("!="), sym("cap_rel"), 0n],
                [sym("or"), [sym("=="), sym("ndl"), 0n], [sym("<"), sym("cap_rel"), sym("ndl")]]
              ],
              sym("cap_rel"),
              sym("ndl")
            ]
          ],
          [
            sym("early"),
            sym("i64"),
            [
              sym("if"),
              [
                sym("and"),
                [sym(">"), sym("timer_dl"), 0n],
                [sym("or"), [sym("=="), sym("eff_ndl"), 0n], [sym("<"), sym("timer_dl"), sym("eff_ndl")]]
              ],
              sym("timer_dl"),
              sym("eff_ndl")
            ]
          ]
        ],
        [sym("set!"), sym("ns"), [sym("call"), "rt_acr_reactor_timeout_ns", sym("early"), sym("now")]],
        [
          sym("xchg"),
          sym("i64"),
          [sym("i64->ptr"), sym("sh")],
          72n,
          [
            sym("if"),
            [sym("<"), sym("ns"), 0n],
            0n,
            [
              sym("+"),
              sym("now"),
              [sym("*"), [sym("sdiv"), [sym("+"), sym("ns"), 999999n], 1000000n], 1000000n]
            ]
          ]
        ],
        [
          sym("let"),
          [[sym("ndl2"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("sh")], 40n]]],
          [
            sym("if"),
            [
              sym("and"),
              [sym("!="), sym("ndl2"), 0n],
              [sym("or"), [sym("=="), sym("early"), 0n], [sym("<"), sym("ndl2"), sym("early")]]
            ],
            [
              sym("progn"),
              [sym("if"), [sym("=="), sym("now"), 0n], [sym("set!"), sym("now"), [sym("call"), "rt_acr_now_ns"]]],
              [sym("set!"), sym("ns"), [sym("call"), "rt_acr_reactor_timeout_ns", sym("ndl2"), sym("now")]],
              [
                sym("xchg"),
                sym("i64"),
                [sym("i64->ptr"), sym("sh")],
                72n,
                [
                  sym("+"),
                  sym("now"),
                  [sym("*"), [sym("sdiv"), [sym("+"), sym("ns"), 999999n], 1000000n], 1000000n]
                ]
              ]
            ]
          ]
        ],
        [
          sym("if"),
          [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("w")], 176n], 2n],
          [sym("set!"), sym("do_wait"), 0n]
        ]
      ]
    ],
    [
      sym("let"),
      [[sym("ring"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sh")], 48n]]],
      [
        sym("if"),
        [
          sym("and"),
          [sym("!="), sym("ring"), 0n],
          [sym("=="), sym("first_act"), 0n],
          [sym("!="), sym("do_wait"), 0n]
        ],
        [
          sym("let*"),
          [
            [
              sym("own"),
              sym("i64"),
              [
                sym("if"),
                [sym("=="), sym("sid"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 72n]],
                1n,
                0n
              ]
            ],
            [
              sym("wake"),
              sym("i64"),
              [sym("call"), "rt_acr_uring_inline_poll", sym("sh"), sym("ring"), sym("ns"), sym("own")]
            ]
          ],
          [
            sym("if"),
            [
              sym("and"),
              [sym("=="), sym("wake"), 0n],
              [sym("=="), sym("blocking"), 0n],
              [sym("!="), sym("take_first"), 0n],
              [sym("!="), sym("own"), 0n],
              [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("sh")], 48n], sym("ring")],
              [sym("or"), [sym("=="), sym("ndl"), 0n], [sym(">"), [sym("-"), sym("ndl"), sym("now")], 1000000n]],
              [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("ring")], 232n], 0n],
              [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("ring")], 216n], 0n],
              [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ring")], 176n], 1n],
              [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("ring")], 392n], 0n]
            ],
            [
              sym("let"),
              [
                [
                  sym("sa"),
                  sym("i64"),
                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 122888n]], 0n]
                ]
              ],
              [
                sym("if"),
                [
                  sym("and"),
                  [sym("!="), sym("sa"), 0n],
                  [sym("!="), [sym("call"), "rt_acr_uring_repoll", sym("w"), sym("ring"), sym("sa")], 0n]
                ],
                [
                  sym("set!"),
                  sym("wake"),
                  [sym("call"), "rt_acr_uring_inline_poll", sym("sh"), sym("ring"), 0n, sym("own")]
                ]
              ]
            ]
          ],
          [
            sym("if"),
            [sym("!="), sym("wake"), 0n],
            [
              sym("progn"),
              [
                sym("if"),
                [
                  sym("and"),
                  [sym("!="), sym("blocking"), 0n],
                  [sym("!="), sym("own"), 0n],
                  [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc"), 128088n]], 0n], 0n]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc"), 128088n]], 0n, 2n]
              ],
              [
                sym("set!"),
                sym("first_act"),
                [sym("call"), "rt_acr_wake_batch_on_worker", sym("w"), sym("wake"), sym("take_first")]
              ]
            ],
            [
              sym("if"),
              [sym("and"), [sym("!="), sym("blocking"), 0n], [sym("!="), sym("def_rel"), 0n]],
              [
                sym("set!"),
                sym("first_act"),
                [
                  sym("call"),
                  "rt_acr_reactor_arm_rel_idle",
                  sym("w"),
                  sym("sh"),
                  sym("stc"),
                  sym("is_own"),
                  sym("take_first")
                ]
              ]
            ]
          ],
          [sym("set!"), sym("do_wait"), 0n]
        ]
      ]
    ],
    [
      sym("if"),
      [sym("and"), [sym("=="), sym("first_act"), 0n], [sym("!="), sym("do_wait"), 0n]],
      [
        sym("let*"),
        [
          [sym("epfd_w"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sh")], 8n]],
          [sym("ev_buf"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 1024n]]],
          [sym("ts"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 16n]]],
          [
            sym("n"),
            sym("i64"),
            [
              sym("if"),
              [sym("=="), sym("blocking"), 0n],
              [sym("call"), "rt_acr_sys_epoll_pwait", sym("epfd_w"), sym("ev_buf"), 64n, 0n, 0n, 8n],
              [sym("call"), "rt_acr_reactor_epoll_wait", sym("epfd_w"), sym("ev_buf"), sym("ns"), sym("ts")]
            ]
          ]
        ],
        [
          sym("if"),
          [
            sym("and"),
            [sym("=="), sym("n"), 0n],
            [sym("=="), sym("blocking"), 0n],
            [sym("!="), sym("take_first"), 0n],
            [sym("!="), sym("is_own"), 0n],
            [sym("or"), [sym("=="), sym("ndl"), 0n], [sym(">"), [sym("-"), sym("ndl"), sym("now")], 1000000n]]
          ],
          [
            sym("let"),
            [
              [
                sym("sa"),
                sym("i64"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 122888n]], 0n]
              ]
            ],
            [
              sym("if"),
              [sym("!="), sym("sa"), 0n],
              [
                sym("set!"),
                sym("n"),
                [sym("call"), "rt_acr_reactor_epoll_repoll", sym("w"), sym("epfd_w"), sym("ev_buf"), sym("sa")]
              ]
            ]
          ]
        ],
        [
          sym("if"),
          [sym(">"), sym("n"), 0n],
          [
            sym("progn"),
            [
              sym("if"),
              [
                sym("and"),
                [sym("!="), sym("blocking"), 0n],
                [sym("!="), sym("is_own"), 0n],
                [sym(">="), sym("n"), 2n]
              ],
              [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc"), 128088n]], 0n, 1n]
            ],
            [
              sym("if"),
              [sym("!="), [sym("xchg"), sym("i64"), [sym("i64->ptr"), sym("sh")], 0n, 1n], 0n],
              [sym("call-void"), "rt_spin_lock", sym("sh")]
            ],
            [
              sym("let-mv"),
              [[sym("wake"), sym("i64")], [sym("info"), sym("i64")]],
              [sym("call"), "rt_acr_reactor_dispatch_locked", sym("sh"), sym("ev_buf"), sym("n"), 0n],
              [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("sh")], 0n, 0n],
              [
                sym("if"),
                [
                  sym("and"),
                  [sym("!="), [sym("and"), sym("info"), 1n], 0n],
                  [sym("=="), sym("sid"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 72n]]
                ],
                [sym("call-void"), "rt_acr_reactor_evfd_drain", sym("sh")]
              ],
              [
                sym("if"),
                [sym("!="), sym("wake"), 0n],
                [
                  sym("set!"),
                  sym("first_act"),
                  [sym("call"), "rt_acr_wake_batch_on_worker", sym("w"), sym("wake"), sym("take_first")]
                ]
              ]
            ]
          ],
          [
            sym("if"),
            [
              sym("and"),
              [sym("=="), sym("n"), 0n],
              [sym("!="), sym("blocking"), 0n],
              [sym("!="), sym("def_rel"), 0n]
            ],
            [
              sym("set!"),
              sym("first_act"),
              [
                sym("call"),
                "rt_acr_reactor_arm_rel_idle",
                sym("w"),
                sym("sh"),
                sym("stc"),
                sym("is_own"),
                sym("take_first")
              ]
            ]
          ]
        ]
      ]
    ],
    [
      sym("if"),
      [sym("!="), sym("blocking"), 0n],
      [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("sh")], 72n, 0n]
    ],
    [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("sh")], 88n, 0n],
    [
      sym("if"),
      [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("sh")], 56n], 0n],
      [sym("call-void"), "rt_acr_upb_accept_release", sym("sh")]
    ],
    [
      sym("if"),
      [sym("!="), sym("out_act"), 0n],
      [sym("store"), sym("i64"), [sym("i64->ptr"), sym("out_act")], 0n, sym("first_act")]
    ]
  ]]]]], [
    sym("routine"),
    "rt_acr_reactor_poll_shard",
    [
      [sym("w"), sym("i64")],
      [sym("blocking"), sym("i64")],
      [sym("timer_dl"), sym("i64")],
      [sym("take_first"), sym("i64")],
      [sym("out_act"), sym("i64")]
    ],
    sym("->"),
    null,
    [sym("attrs"), sym("noguard")],
    [
      sym("tailcall"),
      "rt_acr_reactor_poll_shard_ex",
      sym("w"),
      [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 72n],
      sym("blocking"),
      sym("timer_dl"),
      sym("take_first"),
      sym("out_act")
    ]
  ]];
}

/** Emit the stalled-peer progress detector used by steal-polling. */
// local
function xaAcrReactorCoreStalledRoutines(): unknown {
  return [
    [
      sym("routine"),
      "rt_acr_reactor_peer_stalled",
      [[sym("w"), sym("i64")], [sym("sid"), sym("i64")], [sym("own"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [
            sym("snap"),
            sym("i64"),
            [
              sym("+"),
              [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 48n], 118784n],
              [sym("shl"), [sym("and"), sym("sid"), 255n], 4n]
            ]
          ],
          [
            sym("tk"),
            sym("i64"),
            [
              sym("+"),
              [sym("shl"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("own")], 144n], 7n],
              [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("own")], 120n]
            ]
          ]
        ],
        [
          sym("if"),
          [sym("!="), sym("tk"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("snap")], 0n]],
          [
            sym("progn"),
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("snap")], 0n, sym("tk")],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("snap")], 8n, 0n],
            [sym("ret"), 0n]
          ]
        ],
        [
          sym("let"),
          [
            [sym("now"), sym("i64"), [sym("call"), "rt_acr_now_ns"]],
            [sym("t0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("snap")], 8n]]
          ],
          [
            sym("if"),
            [sym("=="), sym("t0"), 0n],
            [
              sym("progn"),
              [
                sym("store"),
                sym("i64"),
                [sym("i64->ptr"), sym("snap")],
                8n,
                [sym("if"), [sym("<="), sym("now"), 0n], 1n, sym("now")]
              ],
              [sym("ret"), 0n]
            ]
          ],
          [
            sym("ret"),
            [
              sym("if"),
              [
                sym("or"),
                [sym("<"), sym("now"), sym("t0")],
                [sym(">="), [sym("-"), sym("now"), sym("t0")], 200000n]
              ],
              1n,
              0n
            ]
          ]
        ]
      ]
    ]
  ];
}

/** Emit peer-shard poll stealing and final-close fd deregistration. */
// local
function xaAcrReactorCoreStealRoutines(): unknown {
  return [
    [
      sym("routine"),
      "rt_acr_reactor_steal_poll_peers",
      [
        [sym("w"), sym("i64")],
        [sym("take_first"), sym("i64")],
        [sym("out_act"), sym("i64")],
        [sym("out_dl"), sym("i64")]
      ],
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
          ],
          [
            sym("nsh"),
            sym("i64"),
            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_nwshards"]], 0n]
          ],
          [
            sym("warr"),
            sym("i64"),
            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_workers_ptr"]], 0n]
          ],
          [
            sym("nw"),
            sym("i64"),
            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_nworkers"]], 0n]
          ]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("=="), sym("shs"), 0n],
            [sym("<="), sym("nsh"), 1n],
            [sym("=="), sym("warr"), 0n],
            [sym("<="), sym("nw"), 1n]
          ],
          [sym("ret")]
        ],
        [
          sym("let"),
          [
            [sym("wid"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 72n]],
            [sym("lim"), sym("i64"), [sym("if"), [sym("<"), sym("nsh"), sym("nw")], sym("nsh"), sym("nw")]],
            [sym("now_p"), sym("i64"), 0n],
            [sym("sid"), sym("i64"), 0n]
          ],
          [
            sym("while"),
            [sym("<"), sym("sid"), sym("lim")],
            [
              sym("if"),
              [sym("!="), sym("sid"), sym("wid")],
              [
                sym("let"),
                [
                  [sym("sh"), sym("i64"), [sym("+"), sym("shs"), [sym("shl"), sym("sid"), 7n]]],
                  [sym("own"), sym("i64"), [sym("+"), sym("warr"), [sym("*"), sym("sid"), 192n]]]
                ],
                [
                  sym("let"),
                  [
                    [sym("omode"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("own")], 176n]],
                    [
                      sym("fw"),
                      sym("i64"),
                      [sym("and"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("sh")], 80n], 1n]
                    ],
                    [sym("stalled"), sym("i64"), 0n]
                  ],
                  [
                    sym("if"),
                    [sym("or"), [sym("=="), sym("omode"), 0n], [sym("!="), sym("fw"), 0n]],
                    [
                      sym("progn"),
                      [
                        sym("if"),
                        [
                          sym("and"),
                          [sym("!="), sym("omode"), 2n],
                          [sym("!="), [sym("call"), "rt_acr_reactor_peer_stalled", sym("w"), sym("sid"), sym("own")], 0n]
                        ],
                        [
                          sym("progn"),
                          [sym("set!"), sym("stalled"), 1n],
                          [
                            sym("if"),
                            [sym(">"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("sh")], 32n], 0n],
                            [
                              sym("progn"),
                              [
                                sym("call-void"),
                                "rt_acr_reactor_poll_shard_ex",
                                sym("w"),
                                sym("sid"),
                                0n,
                                0n,
                                sym("take_first"),
                                sym("out_act")
                              ],
                              [
                                sym("if"),
                                [
                                  sym("and"),
                                  [sym("!="), sym("out_act"), 0n],
                                  [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("out_act")], 0n], 0n]
                                ],
                                [sym("ret")]
                              ]
                            ]
                          ]
                        ]
                      ],
                      [
                        sym("if"),
                        [sym("!="), sym("out_dl"), 0n],
                        [
                          sym("if"),
                          [sym("or"), [sym("!="), sym("stalled"), 0n], [sym("!="), sym("fw"), 0n]],
                          [
                            sym("if"),
                            [sym(">"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("sh")], 32n], 0n],
                            [
                              sym("progn"),
                              [
                                sym("if"),
                                [sym("=="), sym("now_p"), 0n],
                                [sym("set!"), sym("now_p"), [sym("call"), "rt_acr_now_ns"]]
                              ],
                              [
                                sym("if"),
                                [sym(">"), sym("now_p"), 0n],
                                [
                                  sym("let*"),
                                  [[sym("sdl"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("sh")], 40n]], [sym("cap_dl"), sym("i64"), [sym("+"), sym("now_p"), 2000000n]], [sym("want"), sym("i64"), [sym("if"), [sym("and"), [sym(">"), sym("sdl"), sym("now_p")], [sym("<"), sym("sdl"), sym("cap_dl")]], sym("sdl"), sym("cap_dl")]], [sym("cur_d"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("out_dl")], 0n]]],
                                  [sym("if"), [sym("or"), [sym("=="), sym("cur_d"), 0n], [sym("<"), sym("want"), sym("cur_d")]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("out_dl")], 0n, sym("want")]]
                                ]
                              ]
                            ]
                          ],
                          [
                            sym("progn"),
                            [
                              sym("if"),
                              [sym("=="), sym("now_p"), 0n],
                              [sym("set!"), sym("now_p"), [sym("call"), "rt_acr_now_ns"]]
                            ],
                            [
                              sym("if"),
                              [sym(">"), sym("now_p"), 0n],
                              [
                                sym("let"),
                                [
                                  [sym("want"), sym("i64"), [sym("+"), sym("now_p"), 2000000n]],
                                  [sym("cur_d"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("out_dl")], 0n]]
                                ],
                                [
                                  sym("if"),
                                  [sym("or"), [sym("=="), sym("cur_d"), 0n], [sym("<"), sym("want"), sym("cur_d")]],
                                  [sym("store"), sym("i64"), [sym("i64->ptr"), sym("out_dl")], 0n, sym("want")]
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
            [sym("set!"), sym("sid"), [sym("+"), sym("sid"), 1n]]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_reactor_lock_delete",
      [[sym("fd"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("while"),
        [sym("=="), 1n, 1n],
        [
          sym("let"),
          [[sym("sb"), sym("i64"), [sym("call"), "rt_acr_reactor_lock_home", sym("fd")]]],
          [
            sym("if"),
            [sym("=="), [sym("call"), "rt_acr_uring_handoff_locked", sym("sb")], 0n],
            [sym("ret"), sym("sb")]
          ],
          [sym("call-void"), "rt_acr_uring_kick", sym("sb")],
          [sym("call-void"), "rt_spin_unlock", sym("sb")],
          [
            sym("while"),
            [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("sb")], 88n], 0n],
            [sym("spin-hint")]
          ]
        ]
      ],
      [sym("ret"), 0n]
    ],
    [
      sym("routine"),
      "rt_acr_reactor_del_fd",
      [[sym("fd"), sym("i64")], [sym("sync"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [
          sym("=="),
          [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_inited"]], 0n],
          0n
        ],
        [sym("ret")]
      ],
      [
        sym("let*"),
        [
          [sym("sp"), sym("i64"), [sym("call"), "rt_acr_reactor_lock_delete", sym("fd")]],
          [sym("epfd"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("sp")], 8n]]
        ],
        [
          sym("let"),
          [
            [sym("whd"), sym("i64"), [sym("+"), sym("sp"), 24n]],
            [sym("wake_head"), sym("i64"), 0n],
            [sym("moved"), sym("i64"), 0n],
            [
              sym("ring"),
              sym("i64"),
              [
                sym("if"),
                [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sp")], 64n], 0n],
                0n,
                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sp")], 48n]
              ]
            ],
            [
              sym("retire"),
              sym("i64"),
              [
                sym("if"),
                [
                  sym("and"),
                  [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sp")], 64n], 0n],
                  [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sp")], 48n], 0n]
                ],
                [sym("call"), "rt_acr_uring_forget_locked", sym("sp"), sym("fd")],
                0n
              ]
            ]
          ],
          [
            sym("if"),
            [
              sym("and"),
              [sym("=="), sym("retire"), 0n],
              [sym("!="), sym("ring"), 0n],
              [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("ring")], 392n], 0n],
              [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ring")], 232n], 0n],
              [sym("!="), [sym("call"), "rt_acr_uring_local_p", sym("sp")], 0n]
            ],
            [
              sym("if"),
              [sym("=="), [sym("call"), "rt_acr_uring_submit_locked", sym("sp"), sym("ring")], 0n],
              [sym("set!"), sym("retire"), 1n]
            ]
          ],
          [sym("call"), "rt_acr_sys_epoll_ctl", sym("epfd"), 2n, sym("fd"), 0n],
          [
            sym("let*"),
            [
              [sym("stp"), sym("i64"), [sym("call"), "rt_acr_reactor_fdst_ptr", sym("fd")]],
              [
                sym("st"),
                sym("i64"),
                [
                  sym("if"),
                  [sym("=="), sym("stp"), 0n],
                  0n,
                  [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("stp")], 0n]]
                ]
              ]
            ],
            [sym("set!"), sym("moved"), [sym("and"), sym("st"), 32n]],
            [
              sym("if"),
              [sym("!="), sym("stp"), 0n],
              [
                sym("store"),
                sym("i32"),
                [sym("i64->ptr"), sym("stp")],
                0n,
                [sym("trunc"), sym("i32"), [sym("and"), sym("st"), -256n]]
              ]
            ]
          ],
          [
            sym("let-mv"),
            [[sym("c0"), sym("i64")], [sym("noff"), sym("i64")]],
            [sym("call"), "rt_acr_reactor_fd_iter", sym("whd"), sym("fd")],
            [
              sym("let"),
              [[sym("cur"), sym("i64"), sym("c0")]],
              [
                sym("while"),
                [sym("!="), sym("cur"), 0n],
                [
                  sym("let"),
                  [
                    [
                      sym("nxt"),
                      sym("i64"),
                      [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cur"), sym("noff")]], 0n]
                    ]
                  ],
                  [
                    sym("if"),
                    [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 16n], sym("fd")],
                    [
                      sym("progn"),
                      [sym("call-void"), "rt_acr_reactor_unlink_locked", sym("whd"), sym("cur")],
                      [
                        sym("if"),
                        [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 112n], 1n], 0n],
                        [sym("call-void"), "rt_acr_uring_cancel_locked", sym("sp"), sym("cur"), -9n],
                        [
                          sym("progn"),
                          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cur")], 48n, -9n],
                          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0n, sym("wake_head")],
                          [sym("set!"), sym("wake_head"), sym("cur")]
                        ]
                      ]
                    ]
                  ],
                  [sym("set!"), sym("cur"), sym("nxt")]
                ]
              ]
            ]
          ],
          [
            sym("let"),
            [[sym("hp"), sym("i64"), [sym("call"), "rt_acr_reactor_fdsh_ptr", sym("fd")]]],
            [
              sym("if"),
              [sym("!="), sym("hp"), 0n],
              [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("hp")], 0n, 0n]
            ]
          ],
          [sym("call-void"), "rt_spin_unlock", sym("sp")],
          [sym("if"), [sym("!="), sym("retire"), 0n], [sym("call-void"), "rt_acr_uring_retire", sym("sp")]],
          [
            sym("if"),
            [sym("!="), sym("wake_head"), 0n],
            [sym("call-void"), "rt_acr_reactor_wake_list", sym("wake_head")]
          ],
          [
            sym("if"),
            [
              sym("and"),
              [sym("!="), sym("sync"), 0n],
              [sym("or"), [sym("!="), sym("ring"), 0n], [sym("!="), sym("moved"), 0n]]
            ],
            [sym("call-void"), "rt_acr_uring_close_sync", sym("sp"), sym("moved"), 1n]
          ]
        ]
      ]
    ]
  ];
}

/** Emit waiter cancellation by predicate, close key and close key plus fd. */
// local
function xaAcrReactorCoreCancelRoutines(): unknown {
  return [[
    sym("routine"),
    "rt_acr_reactor_cancel_where",
    [[sym("off"), sym("i64")], [sym("key"), sym("i64")], [sym("res"), sym("i64")]],
    sym("->"),
    null,
    [sym("attrs"), sym("noguard")],
    [
      sym("if"),
      [
        sym("=="),
        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_inited"]], 0n],
        0n
      ],
      [sym("ret")]
    ],
    [
      sym("let"),
      [
        [
          sym("ns"),
          sym("i64"),
          [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_nshards"]], 0n]
        ],
        [
          sym("base"),
          sym("i64"),
          [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_shard_base"]], 0n]
        ],
        [sym("si"), sym("i64"), 0n]
      ],
      [
        sym("if"),
        [sym("and"), [sym(">"), sym("ns"), 0n], [sym("!="), sym("base"), 0n]],
        [
          sym("while"),
          [sym("<"), sym("si"), sym("ns")],
          [
            sym("let*"),
            [
              [sym("sb"), sym("i64"), [sym("+"), sym("base"), [sym("shl"), sym("si"), 7n]]],
              [sym("rlk"), sym("i64"), sym("sb")],
              [sym("epfd"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("sb")], 8n]],
              [sym("whd"), sym("i64"), [sym("+"), sym("sb"), 24n]],
              [sym("wake_head"), sym("i64"), 0n]
            ],
            [sym("call-void"), "rt_spin_lock", sym("rlk")],
            [
              sym("let"),
              [[sym("cur"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("whd")], 0n]]],
              [
                sym("while"),
                [sym("!="), sym("cur"), 0n],
                [
                  sym("let"),
                  [[sym("nxt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0n]]],
                  [
                    sym("if"),
                    [
                      sym("or"),
                      [
                        sym("=="),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cur"), sym("off")]], 0n],
                        sym("key")
                      ],
                      [
                        sym("and"),
                        [sym("=="), sym("off"), 64n],
                        [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 80n], sym("key")]
                      ]
                    ],
                    [
                      sym("let"),
                      [[sym("wfd"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 16n]]],
                      [sym("call-void"), "rt_acr_reactor_unlink_locked", sym("whd"), sym("cur")],
                      [
                        sym("if"),
                        [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 112n], 0n],
                        [sym("call-void"), "rt_acr_uring_cancel_locked", sym("sb"), sym("cur"), sym("res")],
                        [
                          sym("progn"),
                          [
                            sym("if"),
                            [sym("=="), [sym("call"), "rt_acr_reactor_fd_et_locked", sym("wfd")], 0n],
                            [sym("call-void"), "rt_acr_reactor_rearm_or_del_locked", sym("whd"), sym("epfd"), sym("wfd")]
                          ],
                          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cur")], 48n, sym("res")],
                          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0n, sym("wake_head")],
                          [sym("set!"), sym("wake_head"), sym("cur")]
                        ]
                      ]
                    ]
                  ],
                  [sym("set!"), sym("cur"), sym("nxt")]
                ]
              ]
            ],
            [sym("call-void"), "rt_spin_unlock", sym("rlk")],
            [
              sym("if"),
              [sym("!="), sym("wake_head"), 0n],
              [sym("call-void"), "rt_acr_reactor_wake_list", sym("wake_head")]
            ]
          ],
          [sym("set!"), sym("si"), [sym("+"), sym("si"), 1n]]
        ]
      ]
    ],
    [
      sym("let"),
      [
        [
          sym("wshs"),
          sym("i64"),
          [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_wshards"]], 0n]
        ],
        [
          sym("nwsh"),
          sym("i64"),
          [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_nwshards"]], 0n]
        ]
      ],
      [
        sym("if"),
        [sym("and"), [sym("!="), sym("wshs"), 0n], [sym(">"), sym("nwsh"), 0n]],
        [
          sym("let"),
          [[sym("ws"), sym("i64"), 0n]],
          [
            sym("while"),
            [sym("<"), sym("ws"), sym("nwsh")],
            [
              sym("let"),
              [
                [sym("sh"), sym("i64"), [sym("+"), sym("wshs"), [sym("shl"), sym("ws"), 7n]]],
                [sym("wh2"), sym("i64"), 0n],
                [sym("retire"), sym("i64"), 0n]
              ],
              [sym("call-void"), "rt_spin_lock", sym("sh")],
              [
                sym("let*"),
                [
                  [sym("swhd"), sym("i64"), [sym("+"), sym("sh"), 24n]],
                  [sym("cur"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("swhd")], 0n]]
                ],
                [
                  sym("while"),
                  [sym("!="), sym("cur"), 0n],
                  [
                    sym("let"),
                    [[sym("nxt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0n]]],
                    [
                      sym("if"),
                      [
                        sym("or"),
                        [
                          sym("=="),
                          [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cur"), sym("off")]], 0n],
                          sym("key")
                        ],
                        [
                          sym("and"),
                          [sym("=="), sym("off"), 64n],
                          [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 80n], sym("key")]
                        ]
                      ],
                      [
                        sym("progn"),
                        [sym("call-void"), "rt_acr_reactor_unlink_locked", sym("swhd"), sym("cur")],
                        [
                          sym("if"),
                          [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 112n], 2n],
                          [
                            sym("let*"),
                            [
                              [sym("fd"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 16n]],
                              [sym("sp"), sym("i64"), [sym("call"), "rt_acr_reactor_fdst_ptr", sym("fd")]]
                            ],
                            [
                              sym("if"),
                              [
                                sym("and"),
                                [sym("=="), sym("off"), 40n],
                                [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sp")], 8n], 0n],
                                [sym("=="), [sym("call"), "rt_acr_upb_pinned", sym("sh"), sym("fd")], 0n]
                              ],
                              [
                                sym("set!"),
                                sym("retire"),
                                [sym("or"), sym("retire"), [sym("call"), "rt_acr_uring_forget_locked", sym("sh"), sym("fd")]]
                              ],
                              [sym("call-void"), "rt_acr_uring_writer_left_locked", sym("sh"), sym("cur")]
                            ]
                          ]
                        ],
                        [
                          sym("if"),
                          [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 112n], 8n],
                          [
                            sym("call-void"),
                            "rt_acr_udp_wait_cancelled",
                            sym("sh"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 16n]
                          ]
                        ],
                        [
                          sym("if"),
                          [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 112n], 3n],
                          [sym("call-void"), "rt_acr_upb_cancel_locked", sym("sh"), sym("cur"), sym("res")],
                          [
                            sym("progn"),
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cur")], 48n, sym("res")],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0n, sym("wh2")],
                            [sym("set!"), sym("wh2"), sym("cur")]
                          ]
                        ]
                      ]
                    ],
                    [sym("set!"), sym("cur"), sym("nxt")]
                  ]
                ]
              ],
              [sym("call-void"), "rt_spin_unlock", sym("sh")],
              [sym("if"), [sym("!="), sym("retire"), 0n], [sym("call-void"), "rt_acr_uring_retire", sym("sh")]],
              [sym("if"), [sym("!="), sym("wh2"), 0n], [sym("call-void"), "rt_acr_reactor_wake_list", sym("wh2")]]
            ],
            [sym("set!"), sym("ws"), [sym("+"), sym("ws"), 1n]]
          ]
        ]
      ]
    ]
  ], [
    sym("routine"),
    "rt_acr_reactor_cancel_key",
    [[sym("close_key"), sym("i64")]],
    sym("->"),
    null,
    [sym("attrs"), sym("noguard")],
    [
      sym("if"),
      [sym("!="), sym("close_key"), 0n],
      [sym("call-void"), "rt_acr_reactor_cancel_where", 64n, sym("close_key"), -9n]
    ]
  ], [
    sym("routine"),
    "rt_acr_reactor_cancel_key_fd",
    [[sym("close_key"), sym("i64")], [sym("fd"), sym("i64")]],
    sym("->"),
    null,
    [sym("attrs"), sym("noguard")],
    [sym("if"), [sym("=="), sym("close_key"), 0n], [sym("ret")]],
    [
      sym("if"),
      [
        sym("=="),
        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_inited"]], 0n],
        0n
      ],
      [sym("ret")]
    ],
    [
      sym("let"),
      [[sym("wp"), sym("i64"), [sym("call"), "rt_acr_reactor_fdwt_ptr", sym("fd")]]],
      [
        sym("if"),
        [sym("=="), sym("wp"), 0n],
        [
          sym("progn"),
          [sym("call-void"), "rt_acr_reactor_cancel_where", 64n, sym("close_key"), -9n],
          [sym("ret")]
        ]
      ],
      [
        sym("let*"),
        [
          [sym("sp"), sym("i64"), [sym("call"), "rt_acr_reactor_lock_home", sym("fd")]],
          [sym("rlk"), sym("i64"), sym("sp")],
          [sym("epfd"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("sp")], 8n]],
          [sym("whd"), sym("i64"), [sym("+"), sym("sp"), 24n]],
          [sym("wake_head"), sym("i64"), 0n],
          [sym("hit"), sym("i64"), 0n],
          [sym("cur"), sym("i64"), 0n]
        ],
        [sym("set!"), sym("cur"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wp")], 0n]],
        [
          sym("while"),
          [sym("!="), sym("cur"), 0n],
          [
            sym("let"),
            [[sym("nxt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 120n]]],
            [
              sym("if"),
              [
                sym("or"),
                [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 64n], sym("close_key")],
                [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 80n], sym("close_key")]
              ],
              [
                sym("progn"),
                [sym("call-void"), "rt_acr_reactor_unlink_locked", sym("whd"), sym("cur")],
                [
                  sym("if"),
                  [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 112n], 2n],
                  [sym("call-void"), "rt_acr_uring_writer_left_locked", sym("sp"), sym("cur")]
                ],
                [
                  sym("if"),
                  [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 112n], 1n], 0n],
                  [sym("call-void"), "rt_acr_uring_cancel_locked", sym("sp"), sym("cur"), -9n],
                  [
                    sym("progn"),
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cur")], 48n, -9n],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0n, sym("wake_head")],
                    [sym("set!"), sym("wake_head"), sym("cur")],
                    [
                      sym("if"),
                      [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 112n], 0n],
                      [sym("set!"), sym("hit"), 1n]
                    ]
                  ]
                ]
              ]
            ],
            [sym("set!"), sym("cur"), sym("nxt")]
          ]
        ],
        [
          sym("if"),
          [
            sym("and"),
            [sym("!="), sym("hit"), 0n],
            [sym("=="), [sym("call"), "rt_acr_reactor_fd_et_locked", sym("fd")], 0n]
          ],
          [sym("call-void"), "rt_acr_reactor_rearm_or_del_locked", sym("whd"), sym("epfd"), sym("fd")]
        ],
        [sym("call-void"), "rt_spin_unlock", sym("rlk")],
        [
          sym("if"),
          [sym("!="), sym("wake_head"), 0n],
          [sym("call-void"), "rt_acr_reactor_wake_list", sym("wake_head")]
        ],
        [sym("fence")],
        [
          sym("if"),
          [
            sym("!="),
            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_k2n"]], 0n],
            0n
          ],
          [sym("call-void"), "rt_acr_reactor_cancel_where", 64n, sym("close_key"), -9n]
        ]
      ]
    ]
  ]];
}

/** Emit actor cancellation, deadline expiry, edge caching and event dispatch. */
// local
function xaAcrReactorCoreDispatchRoutines(): unknown {
  return [[
    sym("routine"),
    "rt_acr_reactor_cancel_actor",
    [[sym("act"), sym("i64")]],
    sym("->"),
    null,
    [sym("attrs"), sym("noguard")],
    [
      sym("if"),
      [sym("!="), sym("act"), 0n],
      [sym("call-void"), "rt_acr_reactor_cancel_where", 40n, sym("act"), -4n]
    ]
  ], [
    sym("routine"),
    "rt_acr_reactor_expire",
    [[sym("sb"), sym("i64")], [sym("now"), sym("i64")]],
    sym("->"),
    [sym("i64")],
    [sym("attrs"), sym("noguard")],
    [
      sym("while"),
      [sym("=="), 1n, 1n],
      [sym("call-void"), "rt_spin_lock", sym("sb")],
      [
        sym("let-mv"),
        [[sym("next"), sym("i64")], [sym("wake"), sym("i64")]],
        [sym("call"), "rt_acr_reactor_expire_locked", sym("sb"), sym("now"), 0n],
        [sym("call-void"), "rt_spin_unlock", sym("sb")],
        [
          sym("if"),
          [sym("!="), sym("wake"), 0n],
          [sym("call-void"), "rt_acr_reactor_wake_list", sym("wake")]
        ],
        [
          sym("if"),
          [sym("or"), [sym("=="), sym("next"), 0n], [sym(">"), sym("next"), sym("now")]],
          [sym("ret"), sym("next")]
        ]
      ]
    ],
    [sym("ret"), 0n]
  ], [
    sym("routine"),
    "rt_acr_reactor_cache_edge_locked",
    [[sym("sp"), sym("i64")], [sym("rev"), sym("i64")], [sym("taken"), sym("i64")]],
    sym("->"),
    null,
    [sym("attrs"), sym("noguard")],
    [
      sym("if"),
      [sym("!="), [sym("and"), sym("rev"), 8219n], 0n],
      [
        sym("let"),
        [
          [
            sym("e1"),
            sym("i64"),
            [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("sp")], 4n]]
          ]
        ],
        [
          sym("store-rel"),
          sym("i32"),
          [sym("i64->ptr"), sym("sp")],
          4n,
          [
            sym("trunc"),
            sym("i32"),
            [
              sym("or"),
              [
                sym("or"),
                [sym("and"), [sym("+"), sym("e1"), 1n], 2147483647n],
                [sym("and"), sym("e1"), 2147483648n]
              ],
              [sym("if"), [sym("!="), [sym("and"), sym("rev"), 8218n], 0n], 2147483648n, 0n]
            ]
          ]
        ]
      ]
    ],
    [
      sym("store"),
      sym("i32"),
      [sym("i64->ptr"), sym("sp")],
      0n,
      [
        sym("trunc"),
        sym("i32"),
        [
          sym("or"),
          [
            sym("or"),
            [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("sp")], 0n]],
            [sym("if"), [sym("=="), sym("taken"), 0n], [sym("and"), sym("rev"), 24n], 0n]
          ],
          [sym("and"), [sym("and"), sym("rev"), 5n], [sym("xor"), sym("taken"), -1n]]
        ]
      ]
    ]
  ], [sym("routine"), "rt_acr_reactor_dispatch_locked", [
    [sym("sb"), sym("i64")],
    [sym("ev_buf"), sym("i64")],
    [sym("n"), sym("i64")],
    [sym("wake0"), sym("i64")]
  ], sym("->"), [sym("i64"), sym("i64")], [sym("attrs"), sym("noguard")], [sym("let*"), [
    [sym("epfd"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 8n]],
    [sym("whd"), sym("i64"), [sym("+"), sym("sb"), 24n]],
    [
      sym("tbl"),
      sym("i64"),
      [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_fdst"]], 0n]
    ],
    [sym("owner"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 64n]],
    [
      sym("fast_sh"),
      sym("i64"),
      [
        sym("if"),
        [
          sym("and"),
          [sym("!="), sym("owner"), 0n],
          [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 48n], 0n]
        ],
        1n,
        0n
      ]
    ]
  ], [sym("let"), [
    [sym("w_ready"), sym("i64"), sym("wake0")],
    [sym("drain"), sym("i64"), 0n],
    [sym("ep"), sym("i64"), sym("ev_buf")],
    [sym("i"), sym("i64"), 0n]
  ], [
    sym("while"),
    [sym("<"), sym("i"), sym("n")],
    [
      sym("let*"),
      [
        [
          sym("rev"),
          sym("i64"),
          [
            sym("and"),
            [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("ep")], 0n]],
            4294967295n
          ]
        ],
        [
          sym("dat"),
          sym("i64"),
          [
            sym("load"),
            sym("i64"),
            [sym("i64->ptr"), sym("ep")],
            [sym("if"), [sym("=="), [sym("arch-id")], 0n], 4n, 8n]
          ]
        ]
      ],
      [
        sym("if"),
        [sym("=="), sym("dat"), 0n],
        [sym("set!"), sym("drain"), 1n],
        [
          sym("let*"),
          [
            [sym("wfd"), sym("i64"), [sym("-"), [sym("and"), sym("dat"), 4294967295n], 1n]],
            [
              sym("slot"),
              sym("i64"),
              [
                sym("if"),
                [sym("u<"), sym("wfd"), 1048576n],
                [sym("+"), sym("tbl"), [sym("shl"), sym("wfd"), 6n]],
                0n
              ]
            ],
            [
              sym("tag"),
              sym("i64"),
              [
                sym("if"),
                [sym("=="), sym("slot"), 0n],
                0n,
                [sym("and"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("slot")], 16n], 65535n]
              ]
            ]
          ],
          [
            sym("if"),
            [
              sym("and"),
              [sym(">"), sym("dat"), 0n],
              [sym(">="), sym("wfd"), 0n],
              [sym("=="), sym("tag"), sym("owner")]
            ],
            [
              sym("let*"),
              [
                [sym("egen"), sym("i64"), [sym("shr"), sym("dat"), 32n]],
                [sym("sp"), sym("i64"), sym("slot")],
                [
                  sym("st"),
                  sym("i64"),
                  [
                    sym("if"),
                    [sym("=="), sym("sp"), 0n],
                    0n,
                    [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("sp")], 0n]]
                  ]
                ],
                [sym("et"), sym("i64"), [sym("and"), sym("st"), 128n]],
                [sym("taken"), sym("i64"), 0n]
              ],
              [
                sym("if"),
                [
                  sym("if"),
                  [sym("!="), sym("et"), 0n],
                  [sym("=="), sym("egen"), [sym("shr"), sym("st"), 8n]],
                  [sym(">="), sym("egen"), 1073741824n]
                ],
                [
                  sym("let"),
                  [
                    [
                      sym("c2"),
                      sym("i64"),
                      [
                        sym("if"),
                        [sym("=="), sym("slot"), 0n],
                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("whd")], 0n],
                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("slot")], 8n]
                      ]
                    ],
                    [sym("noff"), sym("i64"), [sym("if"), [sym("=="), sym("slot"), 0n], 0n, 120n]]
                  ],
                  [
                    sym("let"),
                    [[sym("matched"), sym("i64"), 0n]],
                    [
                      sym("while"),
                      [sym("!="), sym("c2"), 0n],
                      [
                        sym("let"),
                        [[sym("n2"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("c2"), sym("noff")]], 0n]]],
                        [
                          sym("if"),
                          [sym("and"), [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("c2")], 16n], sym("wfd")], [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("c2")], 112n], 0n], [sym("or"), [sym("!="), sym("et"), 0n], [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("c2")], 136n], sym("egen")]]],
                          [sym("let"), [[sym("em"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("c2")], 24n]]], [sym("set!"), sym("matched"), 1n], [sym("if"), [sym("or"), [sym("!="), [sym("and"), sym("em"), sym("rev")], 0n], [sym("!="), [sym("and"), sym("rev"), 24n], 0n], [sym("and"), [sym("!="), [sym("and"), sym("em"), 1n], 0n], [sym("!="), [sym("and"), sym("rev"), 8192n], 0n]]], [sym("progn"), [sym("set!"), sym("taken"), [sym("or"), sym("taken"), sym("em")]], [sym("if"), [sym("and"), [sym("!="), sym("slot"), 0n], [sym("!="), sym("et"), 0n], [sym("!="), sym("fast_sh"), 0n], [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("c2")], 88n], 0n]], [sym("let*"), [[sym("nxt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("c2")], 0n]], [sym("prv"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("c2")], 8n]], [sym("fn"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("c2")], 120n]], [sym("fp"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("c2")], 128n]], [sym("rem"), sym("i64"), [sym("-"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 32n], 1n]]], [sym("if"), [sym("!="), sym("prv"), 0n], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("prv")], 0n, sym("nxt")], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("whd")], 0n, sym("nxt")]], [sym("if"), [sym("!="), sym("nxt"), 0n], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("nxt")], 8n, sym("prv")]], [sym("if"), [sym("!="), sym("fp"), 0n], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("fp")], 120n, sym("fn")], [sym("if"), [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("slot")], 8n], sym("c2")], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("slot")], 8n, sym("fn")]]], [sym("if"), [sym("!="), sym("fn"), 0n], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("fn")], 128n, sym("fp")]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("c2")], 8n, 0n], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("c2")], 120n, 0n], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("c2")], 128n, 0n], [sym("if"), [sym("=="), sym("rem"), 0n], [sym("progn"), [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("sb")], 80n, 0n], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("sb")], 40n, 0n]]], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("sb")], 32n, sym("rem")]], [sym("call-void"), "rt_acr_reactor_unlink_locked", sym("whd"), sym("c2")]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("c2")], 48n, sym("rev")], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("c2")], 0n, sym("w_ready")], [sym("set!"), sym("w_ready"), sym("c2")]]]]
                        ],
                        [sym("set!"), sym("c2"), sym("n2")]
                      ]
                    ],
                    [
                      sym("if"),
                      [sym("and"), [sym("!="), sym("et"), 0n], [sym("!="), [sym("and"), sym("rev"), 8219n], 0n]],
                      [
                        sym("let*"),
                        [
                          [sym("epp"), sym("i64"), [sym("+"), sym("slot"), 4n]],
                          [sym("e1"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("epp")], 0n]]]
                        ],
                        [
                          sym("store-rel"),
                          sym("i32"),
                          [sym("i64->ptr"), sym("epp")],
                          0n,
                          [sym("trunc"), sym("i32"), [sym("or"), [sym("or"), [sym("and"), [sym("+"), sym("e1"), 1n], 2147483647n], [sym("and"), sym("e1"), 2147483648n]], [sym("if"), [sym("!="), [sym("and"), sym("rev"), 8218n], 0n], 2147483648n, 0n]]]
                        ]
                      ]
                    ],
                    [
                      sym("if"),
                      [sym("!="), sym("et"), 0n],
                      [
                        sym("store"),
                        sym("i32"),
                        [sym("i64->ptr"), sym("sp")],
                        0n,
                        [
                          sym("trunc"),
                          sym("i32"),
                          [sym("or"), [sym("or"), sym("st"), [sym("if"), [sym("=="), sym("taken"), 0n], [sym("and"), sym("rev"), 24n], 0n]], [sym("and"), [sym("and"), sym("rev"), 5n], [sym("xor"), sym("taken"), -1n]]]
                        ]
                      ],
                      [
                        sym("if"),
                        [sym("!="), sym("matched"), 0n],
                        [sym("call-void"), "rt_acr_reactor_rearm_or_del_locked", sym("whd"), sym("epfd"), sym("wfd")]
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
    [
      sym("set!"),
      sym("ep"),
      [sym("+"), sym("ep"), [sym("if"), [sym("=="), [sym("arch-id")], 0n], 12n, 16n]]
    ],
    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
  ], [sym("ret"), sym("w_ready"), sym("drain")]]]], [
    sym("routine"),
    "rt_acr_reactor_dispatch",
    [[sym("sb"), sym("i64")], [sym("ev_buf"), sym("i64")], [sym("n"), sym("i64")]],
    sym("->"),
    [sym("i64")],
    [sym("attrs"), sym("noguard")],
    [sym("call-void"), "rt_spin_lock", sym("sb")],
    [
      sym("let-mv"),
      [[sym("wake"), sym("i64")], [sym("info"), sym("i64")]],
      [sym("call"), "rt_acr_reactor_dispatch_locked", sym("sb"), sym("ev_buf"), sym("n"), 0n],
      [sym("call-void"), "rt_spin_unlock", sym("sb")],
      [
        sym("if"),
        [sym("!="), sym("wake"), 0n],
        [sym("call-void"), "rt_acr_reactor_wake_list", sym("wake")]
      ],
      [sym("ret"), sym("info")]
    ]
  ]];
}

/** Emit the ensure step that allocates worker-integrated shards and their optional inline rings. */
// local
function xaAcrReactorEnsureWorkerForms(): unknown {
  return [
    [
      sym("impl"),
      [sym("apple"), [sym("progn")]],
      [
        sym("portable"),
        [
          sym("if"),
          [
            sym("and"),
            [sym("=="), sym("sim_on"), 0n],
            [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("shards")], 40n], 0n]
          ],
          [
            sym("let*"),
            [
              [
                sym("nw0"),
                sym("i64"),
                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_nworkers"]], 0n]
              ],
              [
                sym("ncpu_r"),
                sym("i64"),
                [sym("if"), [sym(">"), sym("nw0"), 0n], sym("nw0"), [sym("call"), "rt_w2p_count_online_cpus"]]
              ],
              [
                sym("def_wr"),
                sym("i64"),
                [
                  sym("if"),
                  [sym("<="), sym("ncpu_r"), 0n],
                  1n,
                  [sym("if"), [sym(">"), sym("ncpu_r"), 4n], 4n, sym("ncpu_r")]
                ]
              ],
              [
                sym("nw_sh"),
                sym("i64"),
                [
                  sym("if"),
                  [sym(">"), sym("nw0"), 0n],
                  sym("nw0"),
                  [
                    sym("call"),
                    "rt_acr_parse_env_u64",
                    [sym("val->i64"), [sym("data"), "acr_d_r_env_workers"]],
                    18n,
                    sym("def_wr"),
                    1n,
                    256n
                  ]
                ]
              ],
              [sym("wbytes"), sym("i64"), [sym("and"), [sym("+"), [sym("shl"), sym("nw_sh"), 7n], 4095n], -4096n]],
              [sym("wshs"), sym("i64"), [sym("sys"), sym("mmap"), 0n, sym("wbytes"), 3n, 34n, -1n, 0n]]
            ],
            [
              sym("if"),
              [sym("and"), [sym(">"), sym("wshs"), 0n], [sym("u<="), sym("wshs"), -4096n]],
              [
                sym("let"),
                [[sym("wi"), sym("i64"), 0n], [sym("ok_w"), sym("i64"), 1n]],
                [
                  sym("while"),
                  [sym("<"), sym("wi"), sym("nw_sh")],
                  [
                    sym("let*"),
                    [
                      [sym("wsh"), sym("i64"), [sym("+"), sym("wshs"), [sym("shl"), sym("wi"), 7n]]],
                      [sym("wep"), sym("i64"), [sym("call"), "rt_acr_sys_epoll_create1", 524288n]],
                      [
                        sym("wev"),
                        sym("i64"),
                        [sym("if"), [sym(">="), sym("wep"), 0n], [sym("call"), "rt_acr_sys_eventfd2", 0n, 526336n], -1n]
                      ]
                    ],
                    [
                      sym("if"),
                      [sym("or"), [sym("<"), sym("wep"), 0n], [sym("<"), sym("wev"), 0n]],
                      [
                        sym("progn"),
                        [sym("if"), [sym(">="), sym("wep"), 0n], [sym("sys-void"), sym("close"), sym("wep")]],
                        [sym("set!"), sym("ok_w"), 0n],
                        [sym("break")]
                      ]
                    ],
                    [sym("call-void"), "rt_acr_reactor_pack_ev", sym("ev_i"), 1n, 0n],
                    [
                      sym("if"),
                      [sym("<"), [sym("call"), "rt_acr_sys_epoll_ctl", sym("wep"), 1n, sym("wev"), sym("ev_i")], 0n],
                      [
                        sym("progn"),
                        [sym("sys-void"), sym("close"), sym("wev")],
                        [sym("sys-void"), sym("close"), sym("wep")],
                        [sym("set!"), sym("ok_w"), 0n],
                        [sym("break")]
                      ]
                    ],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("wsh")], 8n, sym("wep")],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("wsh")], 16n, sym("wev")],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("wsh")], 64n, [sym("+"), sym("wi"), 1n]]
                  ],
                  [sym("set!"), sym("wi"), [sym("+"), sym("wi"), 1n]]
                ],
                [
                  sym("if"),
                  [sym("!="), sym("ok_w"), 0n],
                  [
                    sym("progn"),
                    [
                      sym("if"),
                      [sym("!="), sym("inline_ring"), 0n],
                      [
                        sym("let"),
                        [[sym("ri"), sym("i64"), 0n]],
                        [
                          sym("while"),
                          [sym("<"), sym("ri"), sym("nw_sh")],
                          [
                            sym("let"),
                            [
                              [
                                sym("ring"),
                                sym("i64"),
                                [sym("call"), "rt_acr_uring_open", 1n, [sym("-"), sym("inline_ring"), 1n]]
                              ]
                            ],
                            [
                              sym("store"),
                              sym("i64"),
                              [sym("i64->ptr"), [sym("+"), sym("wshs"), [sym("shl"), sym("ri"), 7n]]],
                              48n,
                              sym("ring")
                            ]
                          ],
                          [sym("set!"), sym("ri"), [sym("+"), sym("ri"), 1n]]
                        ]
                      ]
                    ],
                    [
                      sym("store-rel"),
                      sym("i64"),
                      [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_nwshards"]],
                      0n,
                      sym("nw_sh")
                    ],
                    [
                      sym("store-rel"),
                      sym("i64"),
                      [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_wshards"]],
                      0n,
                      sym("wshs")
                    ]
                  ],
                  [
                    sym("let"),
                    [[sym("ci"), sym("i64"), 0n]],
                    [
                      sym("while"),
                      [sym("<"), sym("ci"), sym("wi")],
                      [
                        sym("let"),
                        [[sym("wsh"), sym("i64"), [sym("+"), sym("wshs"), [sym("shl"), sym("ci"), 7n]]]],
                        [sym("sys-void"), sym("close"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wsh")], 16n]],
                        [sym("sys-void"), sym("close"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wsh")], 8n]]
                      ],
                      [sym("set!"), sym("ci"), [sym("+"), sym("ci"), 1n]]
                    ],
                    [sym("sys-void"), sym("munmap"), sym("wshs"), sym("wbytes")]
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

/** Emit the ensure steps that create each fallback shard's epoll and eventfd, then spawn its reactor thread. */
// local
function xaAcrReactorEnsureThreadForms(): unknown {
  return [
    [
      sym("while"),
      [sym("<"), sym("si"), sym("nshards")],
      [
        sym("impl"),
        [
          sym("apple"),
          [
            sym("let*"),
            [
              [sym("sb"), sym("i64"), [sym("+"), sym("shards"), [sym("shl"), sym("si"), 7n]]],
              [sym("epfd"), sym("i64"), [sym("call"), "rt_acr_sys_epoll_create1", 524288n]]
            ],
            [
              sym("if"),
              [sym("<"), sym("epfd"), 0n],
              [
                sym("progn"),
                [sym("call-void"), "rt_spin_unlock", sym("lk")],
                [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_msg_reactor_init_err"]],
                [sym("ret")]
              ]
            ],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sb")], 8n, sym("epfd")],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sb")], 16n, -1n]
          ]
        ],
        [
          sym("portable"),
          [
            sym("let*"),
            [
              [sym("sb"), sym("i64"), [sym("+"), sym("shards"), [sym("shl"), sym("si"), 7n]]],
              [sym("epfd"), sym("i64"), [sym("call"), "rt_acr_sys_epoll_create1", 524288n]]
            ],
            [
              sym("if"),
              [sym("<"), sym("epfd"), 0n],
              [
                sym("progn"),
                [sym("call-void"), "rt_spin_unlock", sym("lk")],
                [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_msg_reactor_init_err"]],
                [sym("ret")]
              ]
            ],
            [
              sym("let"),
              [[sym("evfd"), sym("i64"), [sym("call"), "rt_acr_sys_eventfd2", 0n, 526336n]]],
              [
                sym("if"),
                [sym("<"), sym("evfd"), 0n],
                [
                  sym("progn"),
                  [sym("sys-void"), sym("close"), sym("epfd")],
                  [sym("call-void"), "rt_spin_unlock", sym("lk")],
                  [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_msg_reactor_init_err"]],
                  [sym("ret")]
                ]
              ],
              [sym("call-void"), "rt_acr_reactor_pack_ev", sym("ev_i"), 1n, 0n],
              [
                sym("if"),
                [sym("<"), [sym("call"), "rt_acr_sys_epoll_ctl", sym("epfd"), 1n, sym("evfd"), sym("ev_i")], 0n],
                [
                  sym("progn"),
                  [sym("sys-void"), sym("close"), sym("evfd")],
                  [sym("sys-void"), sym("close"), sym("epfd")],
                  [sym("call-void"), "rt_spin_unlock", sym("lk")],
                  [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_msg_reactor_init_err"]],
                  [sym("ret")]
                ]
              ],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sb")], 8n, sym("epfd")],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sb")], 16n, sym("evfd")]
            ]
          ]
        ]
      ],
      [sym("set!"), sym("si"), [sym("+"), sym("si"), 1n]]
    ],
    [
      sym("impl"),
      [sym("apple"), [sym("progn")]],
      [sym("android"), [sym("progn")]],
      [
        sym("portable"),
        [
          sym("if"),
          [sym("and"), [sym("!="), sym("uring_req"), 0n], [sym("=="), sym("inline_ring"), 0n]],
          [sym("call-void"), "rt_acr_uring_init_shards", sym("shards"), sym("nshards")]
        ]
      ]
    ],
    [sym("set!"), sym("si"), 0n],
    [
      sym("while"),
      [sym("<"), sym("si"), sym("nshards")],
      [
        sym("impl"),
        [
          sym("apple"),
          [
            sym("let"),
            [
              [sym("sb"), sym("i64"), [sym("+"), sym("shards"), [sym("shl"), sym("si"), 7n]]],
              [sym("tc"), sym("i64"), [sym("call"), "rt_w2p_alloc_thread_tc", 0n, 3n, 0n, 0n, 0n, 0n, 0n]],
              [sym("tid_out"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8n]]]
            ],
            [
              sym("if"),
              [sym("=="), sym("tc"), 0n],
              [
                sym("progn"),
                [sym("call-void"), "rt_spin_unlock", sym("lk")],
                [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_msg_reactor_init_err"]],
                [sym("ret")]
              ]
            ],
            [
              sym("if"),
              [
                sym("<"),
                [
                  sym("call"),
                  "rt_pal_thread_spawn_tc",
                  [sym("sym-addr"), "rt_acr_reactor_entry"],
                  sym("sb"),
                  sym("tc"),
                  sym("tid_out")
                ],
                0n
              ],
              [
                sym("progn"),
                [sym("sys-void"), sym("munmap"), sym("tc"), 131072n],
                [sym("call-void"), "rt_spin_unlock", sym("lk")],
                [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_msg_reactor_init_err"]],
                [sym("ret")]
              ]
            ]
          ]
        ],
        [
          sym("android"),
          [
            sym("let"),
            [
              [sym("sb"), sym("i64"), [sym("+"), sym("shards"), [sym("shl"), sym("si"), 7n]]],
              [sym("tc"), sym("i64"), [sym("call"), "rt_w2p_alloc_thread_tc", 0n, 3n, 0n, 0n, 0n, 0n, 0n]],
              [sym("tid_out"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8n]]]
            ],
            [
              sym("if"),
              [sym("=="), sym("tc"), 0n],
              [
                sym("progn"),
                [sym("call-void"), "rt_spin_unlock", sym("lk")],
                [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_msg_reactor_init_err"]],
                [sym("ret")]
              ]
            ],
            [
              sym("if"),
              [
                sym("<"),
                [
                  sym("call"),
                  "rt_pal_thread_spawn_tc",
                  [sym("sym-addr"), "rt_acr_reactor_entry"],
                  sym("sb"),
                  sym("tc"),
                  sym("tid_out")
                ],
                0n
              ],
              [
                sym("progn"),
                [sym("sys-void"), sym("munmap"), sym("tc"), 131072n],
                [sym("call-void"), "rt_spin_unlock", sym("lk")],
                [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_msg_reactor_init_err"]],
                [sym("ret")]
              ]
            ]
          ]
        ],
        [
          sym("portable"),
          [
            sym("let"),
            [
              [sym("sb"), sym("i64"), [sym("+"), sym("shards"), [sym("shl"), sym("si"), 7n]]],
              [sym("stk"), sym("i64"), [sym("sys"), sym("mmap"), 0n, 524288n, 3n, 34n, -1n, 0n]]
            ],
            [
              sym("if"),
              [sym("or"), [sym("<="), sym("stk"), 0n], [sym("u>"), sym("stk"), -4096n]],
              [
                sym("progn"),
                [sym("call-void"), "rt_spin_unlock", sym("lk")],
                [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_msg_reactor_init_err"]],
                [sym("ret")]
              ]
            ],
            [
              sym("if"),
              [sym("<"), [sym("sys"), sym("mprotect"), sym("stk"), 4096n, 0n], 0n],
              [
                sym("progn"),
                [sym("sys-void"), sym("munmap"), sym("stk"), 524288n],
                [sym("call-void"), "rt_spin_unlock", sym("lk")],
                [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_msg_reactor_init_err"]],
                [sym("ret")]
              ]
            ],
            [
              sym("let"),
              [
                [
                  sym("tc"),
                  sym("i64"),
                  [sym("call"), "rt_w2p_alloc_thread_tc", 0n, 3n, 0n, [sym("+"), sym("stk"), 65536n], 0n, 0n, 0n]
                ]
              ],
              [
                sym("if"),
                [sym("=="), sym("tc"), 0n],
                [
                  sym("progn"),
                  [sym("sys-void"), sym("munmap"), sym("stk"), 524288n],
                  [sym("call-void"), "rt_spin_unlock", sym("lk")],
                  [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_msg_reactor_init_err"]],
                  [sym("ret")]
                ]
              ],
              [
                sym("let*"),
                [
                  [sym("ring"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 40n]],
                  [
                    sym("entry"),
                    sym("i64"),
                    [
                      sym("if"),
                      [sym("=="), sym("ring"), 0n],
                      [sym("sym-addr"), "rt_acr_reactor_entry"],
                      [sym("sym-addr"), "rt_acr_uring_entry"]
                    ]
                  ],
                  [
                    sym("tid"),
                    sym("i64"),
                    [
                      sym("call"),
                      "rt_clone_thread",
                      sym("entry"),
                      sym("sb"),
                      [sym("+"), sym("stk"), 524272n],
                      sym("tc")
                    ]
                  ]
                ],
                [
                  sym("if"),
                  [sym("<"), sym("tid"), 0n],
                  [
                    sym("progn"),
                    [sym("if"), [sym("!="), sym("ring"), 0n], [sym("call-void"), "rt_acr_uring_dispose", sym("ring")]],
                    [sym("sys-void"), sym("munmap"), sym("tc"), 131072n],
                    [sym("sys-void"), sym("munmap"), sym("stk"), 524288n],
                    [sym("call-void"), "rt_spin_unlock", sym("lk")],
                    [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_msg_reactor_init_err"]],
                    [sym("ret")]
                  ]
                ]
              ]
            ]
          ]
        ]
      ],
      [sym("set!"), sym("si"), [sym("+"), sym("si"), 1n]]
    ]
  ];
}

/** Emit the dedicated reactor thread loop and lazy reactor initialization. */
// local
function xaAcrReactorCoreEnsureRoutines(): unknown {
  return [[sym("routine"), "rt_acr_reactor_entry", [[sym("sb"), sym("i64")]], sym("->"), null, [sym("attrs"), sym("noguard")], [sym("let"), [[sym("epfd"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 8n]], [sym("ev_buf"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 1024n]]], [sym("ts"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 16n]]], [sym("need_drain"), sym("i64"), 0n], [sym("spin"), sym("i64"), 0n], [sym("rspin"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_rspin"]], 0n]]], [sym("while"), [sym("=="), 1n, 1n], [sym("impl"), [sym("acr-lib"), [sym("if"), [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_lib_stopping"]], 0n], 0n], [sym("break")]]]], [sym("if"), [sym("!="), sym("need_drain"), 0n], [sym("progn"), [sym("call-void"), "rt_acr_reactor_evfd_drain", sym("sb")], [sym("set!"), sym("need_drain"), 0n]]], [sym("let*"), [[sym("next"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("sb")], 32n]], [sym("now"), sym("i64"), [sym("if"), [sym("=="), sym("next"), 0n], 0n, [sym("call"), "rt_acr_now_ns"]]]], [sym("if"), [sym("and"), [sym("!="), sym("next"), 0n], [sym("or"), [sym("<"), sym("now"), 0n], [sym("<="), sym("next"), sym("now")]]], [sym("set!"), sym("next"), [sym("call"), "rt_acr_reactor_expire", sym("sb"), [sym("if"), [sym("<"), sym("now"), 0n], 9223372036854775807n, sym("now")]]]], [sym("let*"), [[sym("ns"), sym("i64"), [sym("if"), [sym(">"), sym("spin"), 0n], 0n, [sym("call"), "rt_acr_reactor_timeout_ns", sym("next"), sym("now")]]], [sym("n"), sym("i64"), [sym("call"), "rt_acr_reactor_epoll_wait", sym("epfd"), sym("ev_buf"), sym("ns"), sym("ts")]]], [sym("if"), [sym("and"), [sym("<"), sym("n"), 0n], [sym("!="), sym("n"), -4n]], [sym("progn"), [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ts")], 0n, 0n], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ts")], 8n, 1000000n], [sym("sys-void"), sym("nanosleep"), sym("ts"), 0n]]], [sym("if"), [sym(">"), sym("n"), 0n], [sym("progn"), [sym("set!"), sym("need_drain"), [sym("and"), [sym("call"), "rt_acr_reactor_dispatch", sym("sb"), sym("ev_buf"), sym("n")], 1n]], [sym("set!"), sym("spin"), sym("rspin")]], [sym("if"), [sym(">"), sym("spin"), 0n], [sym("set!"), sym("spin"), [sym("-"), sym("spin"), 1n]]]]]]]]], [sym("routine"), "rt_acr_reactor_ensure", null, sym("->"), null, [sym("attrs"), sym("noguard")], [sym("if"), [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_inited"]], 0n], 0n], [sym("ret")]], [sym("call-void"), "rt_w2p_enter_multicore"], [sym("let"), [[sym("lk"), sym("i64"), [sym("sym-addr"), "acr_reactor_init_lock"]]], [sym("call-void"), "rt_spin_lock", sym("lk")], [sym("if"), [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_inited"]], 0n], 0n], [sym("progn"), [sym("call-void"), "rt_spin_unlock", sym("lk")], [sym("ret")]]], [sym("let*"), [[sym("uring_req"), sym("i64"), [sym("call"), "rt_acr_parse_env_u64", [sym("val->i64"), [sym("data"), "acr_d_env_uring"]], 19n, 0n, 0n, 1n]], [sym("explicit_n"), sym("i64"), [sym("call"), "rt_acr_parse_env_u64", [sym("val->i64"), [sym("data"), "acr_d_env_reactors"]], 19n, 0n, 1n, 16n]], [sym("sim_on"), sym("i64"), [sym("if"), [sym("or"), [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_sim_seed"]], 0n], 0n], [sym("!="), [sym("call"), "rt_acr_parse_sim_seed"], 0n]], 1n, 0n]], [sym("inline_ring"), sym("i64"), [sym("if"), [sym("and"), [sym("!="), sym("uring_req"), 0n], [sym("=="), sym("explicit_n"), 0n], [sym("=="), sym("sim_on"), 0n]], [sym("call"), "rt_acr_uring_choose_mode"], 0n]], [sym("nshards"), sym("i64"), [sym("if"), [sym("!="), sym("explicit_n"), 0n], sym("explicit_n"), [sym("if"), [sym("and"), [sym("!="), sym("uring_req"), 0n], [sym("=="), sym("inline_ring"), 0n]], 4n, 1n]]]], [sym("if"), [sym("=="), sym("inline_ring"), 12801n], [sym("call"), "rt_acr_upb_choose"]], [sym("let"), [[sym("shards"), sym("i64"), [sym("sys"), sym("mmap"), 0n, 4096n, 3n, 34n, -1n, 0n]]], [sym("if"), [sym("or"), [sym("<="), sym("shards"), 0n], [sym("u>"), sym("shards"), -4096n]], [sym("progn"), [sym("call-void"), "rt_spin_unlock", sym("lk")], [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_msg_reactor_init_err"]], [sym("ret")]]], [sym("let"), [[sym("fst"), sym("i64"), [sym("sys"), sym("mmap"), 0n, 67108864n, 3n, 16418n, -1n, 0n]]], [sym("if"), [sym("or"), [sym("<="), sym("fst"), 0n], [sym("u>"), sym("fst"), -4096n]], [sym("progn"), [sym("sys-void"), sym("munmap"), sym("shards"), 4096n], [sym("call-void"), "rt_spin_unlock", sym("lk")], [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_msg_reactor_init_err"]], [sym("ret")]]], [sym("impl"), [sym("linux-kernel"), [sym("call"), "rt_acr_madvise", sym("fst"), 67108864n, 15n]], [sym("portable"), [sym("progn")]]], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_fdst"]], 0n, sym("fst")], [sym("let"), [[sym("rspin_n"), sym("i64"), [sym("call"), "rt_acr_parse_env_u64", [sym("val->i64"), [sym("data"), "acr_d_env_rspin"]], 23n, 0n, 0n, 4096n]]], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_rspin"]], 0n, sym("rspin_n")]], [sym("let"), [[sym("si"), sym("i64"), 0n], [sym("ev_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 16n]]]], ...xaAcrReactorEnsureThreadForms(), ...xaAcrReactorEnsureWorkerForms(), [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_nshards"]], 0n, sym("nshards")], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_shard_base"]], 0n, sym("shards")], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_inited"]], 0n, 1n], [sym("call-void"), "rt_spin_unlock", sym("lk")]]]]]]]];
}

/** Emit ring test counters, shard selection and the wait-fd entry points. */
// local
function xaAcrReactorCoreWaitFdRoutines(): unknown {
  return [
    [
      sym("routine"),
      "rt_acr_uring_test_stat",
      [[sym("which"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("if"), [sym("=="), sym("which"), 5n], [sym("tailcall"), "rt_acr_uring_probe_multi"]],
      [
        sym("if"),
        [sym("=="), sym("which"), 8n],
        [
          sym("ret"),
          [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_uring_eexist"]], 0n]
        ]
      ],
      [
        sym("if"),
        [
          sym("or"),
          [sym("u>"), sym("which"), 13n],
          [
            sym("=="),
            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_inited"]], 0n],
            0n
          ]
        ],
        [sym("ret"), 0n]
      ],
      [
        sym("let"),
        [
          [
            sym("ws"),
            sym("i64"),
            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_wshards"]], 0n]
          ],
          [
            sym("nw"),
            sym("i64"),
            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_nwshards"]], 0n]
          ],
          [sym("i"), sym("i64"), 0n],
          [sym("n"), sym("i64"), 0n]
        ],
        [
          sym("while"),
          [sym("and"), [sym("!="), sym("ws"), 0n], [sym("<"), sym("i"), sym("nw")]],
          [
            sym("let"),
            [[sym("sb"), sym("i64"), [sym("+"), sym("ws"), [sym("shl"), sym("i"), 7n]]]],
            [sym("call-void"), "rt_spin_lock", sym("sb")],
            [
              sym("let"),
              [[sym("r"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 48n]]],
              [
                sym("if"),
                [sym("!="), sym("r"), 0n],
                [
                  sym("if"),
                  [sym("or"), [sym("=="), sym("which"), 7n], [sym("=="), sym("which"), 11n]],
                  [
                    sym("if"),
                    [
                      sym("and"),
                      [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 240n], 8192n], 0n],
                      [
                        sym("or"),
                        [sym("=="), sym("which"), 7n],
                        [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 232n], 0n]
                      ]
                    ],
                    [sym("set!"), sym("n"), [sym("+"), sym("n"), 1n]]
                  ],
                  [
                    sym("if"),
                    [sym(">="), sym("which"), 9n],
                    [
                      sym("set!"),
                      sym("n"),
                      [
                        sym("+"),
                        sym("n"),
                        [
                          sym("load"),
                          sym("i64"),
                          [sym("i64->ptr"), sym("r")],
                          [
                            sym("if"),
                            [sym("=="), sym("which"), 12n],
                            264n,
                            [
                              sym("if"),
                              [sym("=="), sym("which"), 13n],
                              312n,
                              [sym("+"), 248n, [sym("shl"), [sym("-"), sym("which"), 9n], 3n]]
                            ]
                          ]
                        ]
                      ]
                    ],
                    [
                      sym("if"),
                      [sym(">="), sym("which"), 4n],
                      [
                        sym("let"),
                        [[sym("sp"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 184n]]],
                        [
                          sym("while"),
                          [sym("!="), sym("sp"), 0n],
                          [
                            sym("if"),
                            [
                              sym("or"),
                              [sym("=="), sym("which"), 4n],
                              [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sp")], 56n], 0n]
                            ],
                            [sym("set!"), sym("n"), [sym("+"), sym("n"), 1n]]
                          ],
                          [sym("set!"), sym("sp"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sp")], 40n]]
                        ]
                      ],
                      [
                        sym("set!"),
                        sym("n"),
                        [
                          sym("+"),
                          sym("n"),
                          [
                            sym("if"),
                            [sym("=="), sym("which"), 0n],
                            1n,
                            [
                              sym("load"),
                              sym("i64"),
                              [sym("i64->ptr"), sym("r")],
                              [sym("+"), 184n, [sym("shl"), sym("which"), 3n]]
                            ]
                          ]
                        ]
                      ]
                    ]
                  ]
                ]
              ]
            ],
            [sym("call-void"), "rt_spin_unlock", sym("sb")]
          ],
          [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
        ],
        [sym("ret"), sym("n")]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_uring_shards",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [
          sym("=="),
          [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_inited"]], 0n],
          0n
        ],
        [sym("ret"), 0n]
      ],
      [
        sym("let"),
        [
          [
            sym("base"),
            sym("i64"),
            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_shard_base"]], 0n]
          ],
          [
            sym("ns"),
            sym("i64"),
            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_nshards"]], 0n]
          ],
          [sym("i"), sym("i64"), 0n],
          [sym("n"), sym("i64"), 0n]
        ],
        [
          sym("while"),
          [sym("<"), sym("i"), sym("ns")],
          [
            sym("if"),
            [
              sym("!="),
              [
                sym("load-acq"),
                sym("i64"),
                [sym("i64->ptr"), [sym("+"), sym("base"), [sym("shl"), sym("i"), 7n]]],
                40n
              ],
              0n
            ],
            [sym("set!"), sym("n"), [sym("+"), sym("n"), 1n]]
          ],
          [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
        ],
        [
          sym("let"),
          [
            [
              sym("ws"),
              sym("i64"),
              [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_wshards"]], 0n]
            ],
            [
              sym("nw"),
              sym("i64"),
              [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_nwshards"]], 0n]
            ]
          ],
          [sym("set!"), sym("i"), 0n],
          [
            sym("while"),
            [sym("and"), [sym("!="), sym("ws"), 0n], [sym("<"), sym("i"), sym("nw")]],
            [
              sym("if"),
              [
                sym("!="),
                [
                  sym("load-acq"),
                  sym("i64"),
                  [sym("i64->ptr"), [sym("+"), sym("ws"), [sym("shl"), sym("i"), 7n]]],
                  48n
                ],
                0n
              ],
              [sym("set!"), sym("n"), [sym("+"), sym("n"), 1n]]
            ],
            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
          ]
        ],
        [sym("ret"), sym("n")]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_reactor_wait_fd_key",
      [
        [sym("fd"), sym("i64")],
        [sym("events_mask"), sym("i64")],
        [sym("timeout_ms"), sym("i64")],
        [sym("close_key"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("if"), [sym("<"), sym("fd"), 0n], [sym("ret"), -9n]],
      [
        sym("if"),
        [sym("=="), sym("timeout_ms"), 0n],
        [
          sym("let"),
          [[sym("pfd"), sym("ptr"), [sym("alloca"), 8n]], [sym("ts"), sym("ptr"), [sym("alloca"), 16n]]],
          [sym("store"), sym("i32"), sym("pfd"), 0n, [sym("trunc"), sym("i32"), sym("fd")]],
          [sym("store"), sym("i16"), sym("pfd"), 4n, [sym("trunc"), sym("i16"), sym("events_mask")]],
          [sym("store"), sym("i16"), sym("pfd"), 6n, [sym("trunc"), sym("i16"), 0n]],
          [sym("store"), sym("i64"), sym("ts"), 0n, 0n],
          [sym("store"), sym("i64"), sym("ts"), 8n, 0n],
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
              [sym(">"), sym("prc"), 0n],
              [
                sym("ret"),
                [sym("and"), [sym("zext"), sym("i64"), [sym("load"), sym("i16"), sym("pfd"), 6n]], 65535n]
              ],
              [sym("ret"), sym("prc")]
            ]
          ]
        ]
      ],
      [
        sym("let"),
        [[sym("dl"), sym("i64"), 0n]],
        [
          sym("if"),
          [sym(">"), sym("timeout_ms"), 0n],
          [
            sym("let"),
            [[sym("now"), sym("i64"), [sym("call"), "rt_acr_now_ns"]]],
            [sym("if"), [sym("<"), sym("now"), 0n], [sym("ret"), sym("now")]],
            [
              sym("let"),
              [
                [
                  sym("tc"),
                  sym("i64"),
                  [sym("if"), [sym(">"), sym("timeout_ms"), 86400000n], 86400000n, sym("timeout_ms")]
                ]
              ],
              [sym("set!"), sym("dl"), [sym("+"), sym("now"), [sym("*"), sym("tc"), 1000000n]]]
            ]
          ]
        ],
        [
          sym("tailcall"),
          "rt_acr_reactor_wait_impl",
          sym("fd"),
          sym("events_mask"),
          sym("dl"),
          sym("close_key"),
          0n,
          0n
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_reactor_wait_fd_dl",
      [
        [sym("fd"), sym("i64")],
        [sym("events_mask"), sym("i64")],
        [sym("dl_ns"), sym("i64")],
        [sym("close_key"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("if"), [sym("<"), sym("fd"), 0n], [sym("ret"), -9n]],
      [
        sym("tailcall"),
        "rt_acr_reactor_wait_impl",
        sym("fd"),
        sym("events_mask"),
        [sym("if"), [sym("<"), sym("dl_ns"), 0n], 0n, sym("dl_ns")],
        sym("close_key"),
        0n,
        1n
      ]
    ],
    [
      sym("routine"),
      "rt_acr_reactor_wait_fd_tok",
      [
        [sym("fd"), sym("i64")],
        [sym("events_mask"), sym("i64")],
        [sym("dl_ns"), sym("i64")],
        [sym("close_key"), sym("i64")],
        [sym("dtok"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("if"), [sym("<"), sym("fd"), 0n], [sym("ret"), -9n]],
      [
        sym("tailcall"),
        "rt_acr_reactor_wait_impl",
        sym("fd"),
        sym("events_mask"),
        [sym("if"), [sym("<"), sym("dl_ns"), 0n], 0n, sym("dl_ns")],
        sym("close_key"),
        0n,
        [sym("or"), 1n, [sym("shl"), sym("dtok"), 1n]]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_reactor_wait_fd_rel",
      [
        [sym("fd"), sym("i64")],
        [sym("events_mask"), sym("i64")],
        [sym("rel_p"), sym("i64")],
        [sym("close_key"), sym("i64")],
        [sym("dtok"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("if"), [sym("<"), sym("fd"), 0n], [sym("ret"), -9n]],
      [
        sym("tailcall"),
        "rt_acr_reactor_wait_impl",
        sym("fd"),
        sym("events_mask"),
        [sym("-"), 0n, sym("rel_p")],
        sym("close_key"),
        0n,
        [sym("or"), 1n, [sym("shl"), sym("dtok"), 1n]]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_reactor_wait_op",
      [
        [sym("fd"), sym("i64")],
        [sym("events_mask"), sym("i64")],
        [sym("deadline"), sym("i64")],
        [sym("tmo_ms"), sym("i64")],
        [sym("close_key"), sym("i64")],
        [sym("key2"), sym("i64")]
      ],
      sym("->"),
      [sym("i64"), sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("if"), [sym("<"), sym("fd"), 0n], [sym("ret"), -9n, sym("deadline")]],
      [
        sym("if"),
        [sym("<"), sym("tmo_ms"), 0n],
        [
          sym("let"),
          [
            [
              sym("r0"),
              sym("i64"),
              [
                sym("call"),
                "rt_acr_reactor_wait_impl",
                sym("fd"),
                sym("events_mask"),
                0n,
                sym("close_key"),
                sym("key2"),
                1n
              ]
            ]
          ],
          [sym("ret"), sym("r0"), sym("deadline")]
        ]
      ],
      [
        sym("let-mv"),
        [[sym("d2"), sym("i64")], [sym("w2"), sym("i64")]],
        [sym("call"), "rt_acr_net_wait_dl", sym("deadline"), sym("tmo_ms")],
        [sym("if"), [sym("<"), sym("w2"), 0n], [sym("ret"), 0n, sym("deadline")]],
        [
          sym("let"),
          [
            [
              sym("r2"),
              sym("i64"),
              [
                sym("call"),
                "rt_acr_reactor_wait_impl",
                sym("fd"),
                sym("events_mask"),
                sym("w2"),
                sym("close_key"),
                sym("key2"),
                1n
              ]
            ]
          ],
          [sym("ret"), sym("r2"), sym("d2")]
        ]
      ]
    ]
  ];
}

/** Emit epoll waiter linking, the wait core and waiter publication. */
// local
function xaAcrReactorCorePublishRoutines(): unknown {
  return [[sym("routine"), "rt_acr_reactor_epoll_link_locked", [[sym("sb"), sym("i64")], [sym("w"), sym("i64")], [sym("persist"), sym("i64")]], sym("->"), [sym("i64")], [sym("attrs"), sym("noguard")], [
    sym("if"),
    [sym("<"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 16n], 0n],
    [
      sym("progn"),
      [sym("call-void"), "rt_acr_reactor_link_locked", [sym("+"), sym("sb"), 24n], sym("w")],
      [sym("ret"), 0n]
    ]
  ], [
    sym("let*"),
    [
      [sym("epfd"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 8n]],
      [sym("whd"), sym("i64"), [sym("+"), sym("sb"), 24n]],
      [sym("fd"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 16n]],
      [sym("events"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 24n]],
      [sym("ev"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 16n]]]
    ],
    [
      sym("if"),
      [
        sym("or"),
        [sym("!="), sym("persist"), 0n],
        [sym("!="), [sym("call"), "rt_acr_reactor_fd_et_locked", sym("fd")], 0n]
      ],
      [
        sym("let*"),
        [
          [
            sym("fdst"),
            sym("i64"),
            [
              sym("if"),
              [sym("u<"), sym("fd"), 1048576n],
              [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_fdst"]], 0n],
              0n
            ]
          ],
          [
            sym("sp"),
            sym("i64"),
            [sym("if"), [sym("!="), sym("fdst"), 0n], [sym("+"), sym("fdst"), [sym("shl"), sym("fd"), 6n]], 0n]
          ],
          [
            sym("st"),
            sym("i64"),
            [
              sym("if"),
              [sym("=="), sym("sp"), 0n],
              0n,
              [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("sp")], 0n]]
            ]
          ]
        ],
        [sym("if"), [sym("=="), sym("sp"), 0n], [sym("ret"), -9n]],
        [
          sym("if"),
          [sym("=="), [sym("and"), sym("st"), 128n], 0n],
          [
            sym("let*"),
            [
              [sym("g1"), sym("i64"), [sym("and"), [sym("+"), [sym("shr"), sym("st"), 8n], 1n], 16777215n]],
              [sym("gen"), sym("i64"), [sym("if"), [sym("=="), sym("g1"), 0n], 1n, sym("g1")]]
            ],
            [
              sym("call-void"),
              "rt_acr_reactor_pack_ev",
              sym("ev"),
              2147491847n,
              [sym("or"), [sym("shl"), sym("gen"), 32n], [sym("+"), sym("fd"), 1n]]
            ],
            [
              sym("let"),
              [
                [
                  sym("rc"),
                  sym("i64"),
                  [sym("call"), "rt_acr_sys_epoll_ctl", sym("epfd"), 1n, sym("fd"), sym("ev")]
                ]
              ],
              [
                sym("if"),
                [sym("=="), sym("rc"), -17n],
                [
                  sym("set!"),
                  sym("rc"),
                  [sym("call"), "rt_acr_sys_epoll_ctl", sym("epfd"), 3n, sym("fd"), sym("ev")]
                ]
              ],
              [sym("if"), [sym("<"), sym("rc"), 0n], [sym("ret"), sym("rc")]]
            ],
            [
              sym("store-rel"),
              sym("i32"),
              [sym("i64->ptr"), sym("sp")],
              4n,
              [
                sym("trunc"),
                sym("i32"),
                [
                  sym("and"),
                  [
                    sym("+"),
                    [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("sp")], 4n]],
                    1n
                  ],
                  2147483647n
                ]
              ]
            ],
            [
              sym("set!"),
              sym("st"),
              [sym("or"), [sym("shl"), sym("gen"), 8n], [sym("or"), 128n, [sym("and"), sym("st"), 32n]]]
            ],
            [sym("store"), sym("i32"), [sym("i64->ptr"), sym("sp")], 0n, [sym("trunc"), sym("i32"), sym("st")]]
          ]
        ],
        [
          sym("let*"),
          [
            [sym("mask"), sym("i64"), [sym("or"), [sym("and"), sym("events"), 5n], 24n]],
            [sym("ready"), sym("i64"), [sym("and"), sym("st"), sym("mask")]]
          ],
          [
            sym("if"),
            [sym("!="), sym("ready"), 0n],
            [
              sym("progn"),
              [
                sym("store"),
                sym("i32"),
                [sym("i64->ptr"), sym("sp")],
                0n,
                [sym("trunc"), sym("i32"), [sym("and"), sym("st"), [sym("xor"), sym("mask"), -1n]]]
              ],
              [sym("ret"), sym("ready")]
            ]
          ]
        ],
        [
          sym("let"),
          [
            [sym("old_hd"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("whd")], 0n]],
            [sym("fh"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sp")], 8n]],
            [sym("owner"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 64n]]
          ],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 0n, sym("old_hd")],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 8n, 0n],
          [
            sym("if"),
            [sym("!="), sym("old_hd"), 0n],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("old_hd")], 8n, sym("w")]
          ],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("whd")], 0n, sym("w")],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 120n, sym("fh")],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 128n, 0n],
          [
            sym("if"),
            [sym("!="), sym("fh"), 0n],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("fh")], 128n, sym("w")]
          ],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sp")], 8n, sym("w")],
          [
            sym("if"),
            [sym("!="), sym("owner"), 0n],
            [
              sym("let"),
              [
                [
                  sym("cw"),
                  sym("i64"),
                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 122896n]], 0n]
                ]
              ],
              [
                sym("if"),
                [
                  sym("and"),
                  [sym("!="), sym("cw"), 0n],
                  [
                    sym("=="),
                    [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cw")], 72n], 1n],
                    sym("owner")
                  ]
                ],
                [
                  sym("store-rel"),
                  sym("i64"),
                  [sym("i64->ptr"), sym("sb")],
                  32n,
                  [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 32n], 1n]
                ],
                [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("sb")], 32n, 1n]
              ]
            ]
          ]
        ]
      ],
      [
        sym("let"),
        [[sym("comb"), sym("i64"), sym("events")], [sym("gen"), sym("i64"), 0n]],
        [
          sym("let-mv"),
          [[sym("s0"), sym("i64")], [sym("noff"), sym("i64")]],
          [sym("call"), "rt_acr_reactor_fd_iter", sym("whd"), sym("fd")],
          [
            sym("let"),
            [[sym("scan"), sym("i64"), sym("s0")]],
            [
              sym("while"),
              [sym("!="), sym("scan"), 0n],
              [
                sym("if"),
                [
                  sym("and"),
                  [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("scan")], 16n], sym("fd")],
                  [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("scan")], 112n], 0n]
                ],
                [
                  sym("progn"),
                  [
                    sym("set!"),
                    sym("comb"),
                    [sym("or"), sym("comb"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("scan")], 24n]]
                  ],
                  [sym("set!"), sym("gen"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("scan")], 136n]]
                ]
              ],
              [
                sym("set!"),
                sym("scan"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("scan"), sym("noff")]], 0n]
              ]
            ]
          ]
        ],
        [
          sym("if"),
          [sym("=="), sym("gen"), 0n],
          [
            sym("progn"),
            [
              sym("set!"),
              sym("gen"),
              [
                sym("or"),
                [
                  sym("and"),
                  [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 120n], 1n],
                  1073741823n
                ],
                1073741824n
              ]
            ],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sb")], 120n, sym("gen")]
          ]
        ],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 136n, sym("gen")],
        [
          sym("call-void"),
          "rt_acr_reactor_pack_ev",
          sym("ev"),
          [sym("or"), sym("comb"), 1073741824n],
          [sym("or"), [sym("shl"), sym("gen"), 32n], [sym("+"), sym("fd"), 1n]]
        ],
        [
          sym("let"),
          [
            [
              sym("rc"),
              sym("i64"),
              [sym("call"), "rt_acr_sys_epoll_ctl", sym("epfd"), 1n, sym("fd"), sym("ev")]
            ]
          ],
          [
            sym("if"),
            [sym("=="), sym("rc"), -17n],
            [
              sym("set!"),
              sym("rc"),
              [sym("call"), "rt_acr_sys_epoll_ctl", sym("epfd"), 3n, sym("fd"), sym("ev")]
            ]
          ],
          [sym("if"), [sym("<"), sym("rc"), 0n], [sym("ret"), sym("rc")]]
        ],
        [sym("call-void"), "rt_acr_reactor_link_locked", sym("whd"), sym("w")]
      ]
    ],
    [sym("ret"), 0n]
  ]], [
    sym("routine"),
    "rt_acr_reactor_wait_impl",
    [
      [sym("fd"), sym("i64")],
      [sym("events_mask"), sym("i64")],
      [sym("dl0"), sym("i64")],
      [sym("close_key"), sym("i64")],
      [sym("key2"), sym("i64")],
      [sym("persist"), sym("i64")]
    ],
    sym("->"),
    [sym("i64")],
    [sym("attrs"), sym("noguard")],
    [
      sym("if"),
      [sym("=="), sym("key2"), 0n],
      [
        sym("tailcall"),
        "rt_acr_reactor_wait_park",
        sym("fd"),
        sym("events_mask"),
        sym("dl0"),
        sym("close_key"),
        0n,
        sym("persist")
      ]
    ],
    [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_k2n"]], 0n, 1n],
    [sym("fence")],
    [
      sym("let"),
      [
        [
          sym("r"),
          sym("i64"),
          [
            sym("call"),
            "rt_acr_reactor_wait_park",
            sym("fd"),
            sym("events_mask"),
            sym("dl0"),
            sym("close_key"),
            sym("key2"),
            sym("persist")
          ]
        ]
      ],
      [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_k2n"]], 0n, -1n],
      [sym("ret"), sym("r")]
    ]
  ], [
    sym("routine"),
    "rt_acr_reactor_publish_wait",
    [
      [sym("sb"), sym("i64")],
      [sym("owner"), sym("i64")],
      [sym("dl"), sym("i64")],
      [sym("on_ring"), sym("i64")]
    ],
    sym("->"),
    null,
    [sym("attrs"), sym("noguard")],
    [
      sym("let"),
      [
        [sym("earlier"), sym("i64"), 0n],
        [sym("kick"), sym("i64"), 0n],
        [sym("target"), sym("i64"), 0n],
        [sym("mode"), sym("i64"), 0n],
        [sym("wake_peer"), sym("i64"), 0n]
      ],
      [
        sym("let*"),
        [
          [
            sym("cw"),
            sym("i64"),
            [
              sym("if"),
              [sym("=="), sym("owner"), 0n],
              0n,
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 122896n]], 0n]
            ]
          ],
          [
            sym("local"),
            sym("i64"),
            [
              sym("if"),
              [
                sym("and"),
                [sym("!="), sym("cw"), 0n],
                [
                  sym("=="),
                  [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cw")], 72n], 1n],
                  sym("owner")
                ]
              ],
              1n,
              0n
            ]
          ]
        ],
        [
          sym("if"),
          [sym("!="), sym("dl"), 0n],
          [
            sym("let*"),
            [
              [
                sym("hint"),
                sym("ptr"),
                [sym("i64->ptr"), [sym("+"), sym("sb"), [sym("if"), [sym("=="), sym("owner"), 0n], 32n, 40n]]]
              ],
              [sym("old"), sym("i64"), [sym("load"), sym("i64"), sym("hint"), 0n]]
            ],
            [
              sym("if"),
              [sym("or"), [sym("=="), sym("old"), 0n], [sym("<"), sym("dl"), sym("old")]],
              [
                sym("progn"),
                [sym("set!"), sym("earlier"), 1n],
                [
                  sym("if"),
                  [sym("or"), [sym("=="), sym("owner"), 0n], [sym("!="), sym("local"), 0n]],
                  [sym("store-rel"), sym("i64"), sym("hint"), 0n, sym("dl")],
                  [sym("xchg"), sym("i64"), sym("hint"), 0n, sym("dl")]
                ]
              ]
            ]
          ]
        ],
        [
          sym("if"),
          [sym("=="), sym("owner"), 0n],
          [sym("set!"), sym("kick"), [sym("if"), [sym("=="), sym("on_ring"), 0n], sym("earlier"), 0n]],
          [
            sym("if"),
            [sym("=="), sym("local"), 0n],
            [
              sym("let"),
              [
                [
                  sym("warr"),
                  sym("i64"),
                  [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_workers_ptr"]], 0n]
                ]
              ],
              [
                sym("if"),
                [sym("!="), sym("warr"), 0n],
                [
                  sym("progn"),
                  [
                    sym("set!"),
                    sym("target"),
                    [sym("+"), sym("warr"), [sym("*"), [sym("-"), sym("owner"), 1n], 192n]]
                  ],
                  [
                    sym("store-rel"),
                    sym("i64"),
                    [sym("i64->ptr"), sym("sb")],
                    80n,
                    [sym("or"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 80n], 1n]
                  ],
                  [sym("set!"), sym("wake_peer"), 1n],
                  [
                    sym("let"),
                    [
                      [
                        sym("sleep_mode"),
                        sym("i64"),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("target")], 176n]
                      ]
                    ],
                    [
                      sym("if"),
                      [sym("=="), sym("sleep_mode"), 1n],
                      [sym("set!"), sym("mode"), [sym("call"), "rt_acr_claim_worker_wake_ex", sym("target")]],
                      [
                        sym("if"),
                        [sym("=="), sym("sleep_mode"), 2n],
                        [
                          sym("set!"),
                          sym("kick"),
                          [sym("or"), sym("earlier"), [sym("if"), [sym("=="), sym("on_ring"), 3n], 1n, 0n]]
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
      [sym("call-void"), "rt_spin_unlock", sym("sb")],
      [
        sym("if"),
        [sym("!="), sym("mode"), 0n],
        [sym("call-void"), "rt_acr_signal_worker", sym("target"), sym("mode")]
      ],
      [
        sym("if"),
        [sym("!="), sym("wake_peer"), 0n],
        [
          sym("progn"),
          [sym("fence")],
          [
            sym("if"),
            [
              sym("or"),
              [
                sym("=="),
                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_steal_enabled"]], 0n],
                0n
              ],
              [
                sym("!="),
                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_idle_sleepers"]], 0n],
                0n
              ]
            ],
            [sym("call-void"), "rt_acr_signal_sleeping_peer", sym("target")]
          ]
        ]
      ],
      [
        sym("impl"),
        [
          sym("apple"),
          [
            sym("if"),
            [sym("!="), sym("kick"), 0n],
            [
              sym("call-void"),
              "rt_acr_kqueue_wake",
              [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 8n]
            ]
          ]
        ],
        [
          sym("portable"),
          [sym("if"), [sym("!="), sym("kick"), 0n], [sym("call-void"), "rt_acr_uring_kick", sym("sb")]]
        ]
      ]
    ]
  ]];
}

/** Return Alien-S v2 routines shared by the sharded reactor threads. */
export function xaAcrReactorCoreRoutines(): unknown {
  return xaAcrReactorConcat(
    [
      xaAcrReactorCoreShardRoutines(),
      xaAcrReactorCoreRouteRoutines(),
      xaAcrReactorCoreHeapRoutines(),
      xaAcrReactorCoreLinkRoutines(),
      xaAcrReactorCoreFdstRoutines(),
      xaAcrReactorCoreRepollRoutines(),
      xaAcrReactorCorePollRoutines(),
      xaAcrReactorCoreStalledRoutines(),
      xaAcrReactorCoreStealRoutines(),
      xaAcrReactorCoreCancelRoutines(),
      xaAcrReactorCoreDispatchRoutines(),
      xaAcrReactorCoreEnsureRoutines(),
      xaAcrReactorCoreWaitFdRoutines(),
      xaAcrReactorCorePublishRoutines()
    ]
  );
}

/** Return the stack-pinned reactor wait_park routine (kept under the 150 LOC function cap). */
// local
function xaAcrReactorWaitParkRoutines(): unknown {
  return [[sym("routine"), "rt_acr_reactor_wait_park", [
    [sym("fd"), sym("i64")],
    [sym("events_mask"), sym("i64")],
    [sym("dl0"), sym("i64")],
    [sym("close_key"), sym("i64")],
    [sym("key2"), sym("i64")],
    [sym("persist0"), sym("i64")]
  ], sym("->"), [sym("i64")], [sym("attrs"), sym("noguard")], [
    sym("if"),
    [
      sym("=="),
      [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_inited"]], 0n],
      0n
    ],
    [sym("call-void"), "rt_acr_reactor_ensure"]
  ], [sym("let*"), [
    [sym("persist"), sym("i64"), [sym("and"), sym("persist0"), 1n]],
    [sym("dtok"), sym("i64"), [sym("shr"), sym("persist0"), 1n]],
    [sym("rel_p"), sym("i64"), [sym("if"), [sym("<"), sym("dl0"), 0n], [sym("-"), 0n, sym("dl0")], 0n]],
    [
      sym("tns"),
      sym("i64"),
      [
        sym("if"),
        [sym("!="), sym("rel_p"), 0n],
        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rel_p")], 0n],
        0n
      ]
    ],
    [
      sym("act0"),
      sym("i64"),
      [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 122888n]], 0n]
    ],
    [
      sym("act"),
      sym("i64"),
      [sym("if"), [sym("!="), sym("act0"), 0n], sym("act0"), [sym("call"), "rt_acr_current_actor"]]
    ],
    [sym("dl"), sym("i64"), [sym("if"), [sym("<="), sym("dl0"), 0n], 0n, sym("dl0")]],
    [sym("sb"), sym("i64"), [sym("call"), "rt_acr_reactor_lock_route", sym("fd"), sym("persist")]],
    [sym("owner"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 64n]],
    [sym("whd"), sym("i64"), [sym("+"), sym("sb"), 24n]],
    [sym("w"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 152n]]]
  ], [
    sym("if"),
    [sym("!="), sym("rel_p"), 0n],
    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("rel_p")], 0n, 0n]
  ], [
    sym("if"),
    [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("act")], 192n], 2n],
    [
      sym("progn"),
      [sym("call-void"), "rt_spin_unlock", sym("sb")],
      [sym("call-void"), "rt_acr_tcp_fd_unpin_cur"],
      [sym("ret"), -4n]
    ]
  ], [
    sym("if"),
    [sym("!="), sym("close_key"), 0n],
    [
      sym("let"),
      [[sym("ux_bit"), sym("i64"), [sym("shl"), 1n, 62n]]],
      [
        sym("if"),
        [sym("=="), [sym("and"), sym("close_key"), sym("ux_bit")], 0n],
        [
          sym("if"),
          [
            sym("or"),
            [sym("<"), sym("close_key"), 1048577n],
            [sym("u>"), sym("close_key"), 1152921504606846976n],
            [sym("=="), [sym("call"), "rt_acr_tcp_fd_live_p", [sym("-"), sym("close_key"), 1n]], 0n]
          ],
          [
            sym("progn"),
            [sym("call-void"), "rt_spin_unlock", sym("sb")],
            [sym("call-void"), "rt_acr_tcp_fd_unpin_cur"],
            [sym("ret"), -9n]
          ]
        ],
        [
          sym("let"),
          [
            [
              sym("uh"),
              sym("i64"),
              [sym("-"), [sym("and"), sym("close_key"), [sym("-"), sym("ux_bit"), 1n]], 1n]
            ]
          ],
          [
            sym("if"),
            [
              sym("or"),
              [sym("<"), sym("uh"), 4096n],
              [
                sym("!="),
                [
                  sym("load-acq"),
                  sym("i64"),
                  [
                    sym("i64->ptr"),
                    [sym("+"), [sym("sym-addr"), "rt_unix_fd_tab"], [sym("shl"), [sym("and"), sym("uh"), 4095n], 3n]]
                  ],
                  0n
                ],
                sym("uh")
              ]
            ],
            [
              sym("progn"),
              [sym("call-void"), "rt_spin_unlock", sym("sb")],
              [sym("call-void"), "rt_acr_tcp_fd_unpin_cur"],
              [sym("ret"), -9n]
            ]
          ]
        ]
      ]
    ]
  ], [
    sym("if"),
    [
      sym("and"),
      [sym("!="), sym("key2"), 0n],
      [
        sym("or"),
        [sym("<"), sym("key2"), 1048577n],
        [sym("u>"), sym("key2"), 1152921504606846976n],
        [sym("=="), [sym("call"), "rt_acr_tcp_fd_live_p", [sym("-"), sym("key2"), 1n]], 0n]
      ]
    ],
    [
      sym("progn"),
      [sym("call-void"), "rt_spin_unlock", sym("sb")],
      [sym("call-void"), "rt_acr_tcp_fd_unpin_cur"],
      [sym("ret"), -9n]
    ]
  ], [
    sym("if"),
    [sym("!="), sym("dtok"), 0n],
    [
      sym("let*"),
      [
        [
          sym("fdst_d"),
          sym("i64"),
          [
            sym("if"),
            [sym("u<"), sym("fd"), 1048576n],
            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_fdst"]], 0n],
            0n
          ]
        ],
        [
          sym("epp"),
          sym("i64"),
          [
            sym("if"),
            [sym("!="), sym("fdst_d"), 0n],
            [sym("+"), [sym("+"), sym("fdst_d"), 4n], [sym("shl"), sym("fd"), 6n]],
            0n
          ]
        ]
      ],
      [
        sym("if"),
        [
          sym("or"),
          [sym("=="), sym("epp"), 0n],
          [
            sym("!="),
            [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("epp")], 0n]],
            [sym("-"), sym("dtok"), 1n]
          ]
        ],
        [
          sym("progn"),
          [sym("call-void"), "rt_spin_unlock", sym("sb")],
          [sym("call-void"), "rt_acr_tcp_fd_unpin_cur"],
          [sym("ret"), 1n]
        ]
      ]
    ]
  ], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 144n, 0n], [
    sym("let"),
    [[sym("defer_rel"), sym("i64"), 0n]],
    [
      sym("if"),
      [sym("!="), sym("rel_p"), 0n],
      [
        sym("let"),
        [
          [
            sym("cw"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 122896n]], 0n]
          ]
        ],
        [
          sym("if"),
          [
            sym("and"),
            [sym("!="), sym("owner"), 0n],
            [sym("!="), sym("cw"), 0n],
            [
              sym("=="),
              [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cw")], 72n], 1n],
              sym("owner")
            ]
          ],
          [
            sym("progn"),
            [sym("set!"), sym("dl"), 1n],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 144n, sym("tns")],
            [
              sym("if"),
              [
                sym("and"),
                [
                  sym("or"),
                  [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 48n], 0n],
                  [sym("=="), sym("events_mask"), 1n]
                ],
                [sym(">="), sym("tns"), 50000000n]
              ],
              [
                sym("let"),
                [[sym("stc"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cw")], 48n]]],
                [sym("set!"), sym("defer_rel"), 1n],
                [
                  sym("if"),
                  [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc"), 127512n]], 0n], 0n],
                  [
                    sym("let"),
                    [
                      [
                        sym("ln"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc"), 126464n]], 0n]
                      ]
                    ],
                    [
                      sym("store"),
                      sym("i64"),
                      [sym("i64->ptr"), [sym("+"), sym("stc"), 127512n]],
                      0n,
                      [sym("if"), [sym(">"), sym("ln"), 0n], sym("ln"), 1n]
                    ]
                  ]
                ]
              ]
            ]
          ],
          [
            sym("let"),
            [[sym("now"), sym("i64"), [sym("call"), "rt_acr_now_ns"]]],
            [
              sym("if"),
              [sym("<"), sym("now"), 0n],
              [
                sym("progn"),
                [sym("call-void"), "rt_spin_unlock", sym("sb")],
                [sym("call-void"), "rt_acr_tcp_fd_unpin_cur"],
                [sym("ret"), 0n]
              ]
            ],
            [sym("set!"), sym("dl"), [sym("+"), sym("now"), sym("tns")]]
          ]
        ]
      ]
    ],
    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 16n, sym("fd")],
    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 24n, sym("events_mask")],
    [
      sym("store"),
      sym("i64"),
      [sym("i64->ptr"), sym("w")],
      32n,
      [sym("if"), [sym("!="), sym("defer_rel"), 0n], 0n, sym("dl")]
    ],
    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 40n, sym("act")],
    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 48n, 0n],
    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 56n, 0n],
    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 64n, sym("close_key")],
    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 72n, 0n],
    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 80n, sym("key2")],
    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 88n, 0n],
    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 104n, 0n],
    [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("act")], 216n, 0n],
    [
      sym("if"),
      [
        sym("and"),
        [sym("!="), sym("dl"), 0n],
        [sym("=="), sym("defer_rel"), 0n],
        [sym("<"), [sym("call"), "rt_acr_reactor_heap_push", sym("sb"), sym("w")], 0n]
      ],
      [
        sym("progn"),
        [sym("call-void"), "rt_spin_unlock", sym("sb")],
        [sym("call-void"), "rt_acr_tcp_fd_unpin_cur"],
        [sym("ret"), -12n]
      ]
    ],
    [
      sym("let*"),
      [
        [
          sym("ring"),
          sym("i64"),
          [
            sym("if"),
            [sym("and"), [sym("!="), sym("owner"), 0n], [sym("!="), sym("persist"), 0n]],
            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 48n],
            0n
          ]
        ],
        [
          sym("sp"),
          sym("i64"),
          [
            sym("if"),
            [sym("and"), [sym("!="), sym("ring"), 0n], [sym("u<"), sym("fd"), 65536n]],
            [sym("call"), "rt_acr_reactor_fdst_ptr", sym("fd")],
            0n
          ]
        ],
        [
          sym("on_ring"),
          sym("i64"),
          [
            sym("if"),
            [
              sym("and"),
              [sym("=="), sym("owner"), 0n],
              [sym("!="), sym("persist"), 0n],
              [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 40n], 0n]
            ],
            1n,
            0n
          ]
        ]
      ],
      [
        sym("if"),
        [sym("!="), sym("sp"), 0n],
        [
          sym("let*"),
          [
            [
              sym("st"),
              sym("i64"),
              [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("sp")], 0n]]
            ],
            [sym("mask"), sym("i64"), [sym("or"), [sym("and"), sym("events_mask"), 5n], 24n]],
            [sym("ready"), sym("i64"), [sym("and"), sym("st"), sym("mask")]]
          ],
          [
            sym("if"),
            [sym("=="), [sym("and"), sym("st"), 128n], 0n],
            [
              sym("progn"),
              [
                sym("if"),
                [sym("!="), sym("ready"), 0n],
                [
                  sym("progn"),
                  [
                    sym("store"),
                    sym("i32"),
                    [sym("i64->ptr"), sym("sp")],
                    0n,
                    [sym("trunc"), sym("i32"), [sym("and"), sym("st"), [sym("xor"), sym("mask"), -1n]]]
                  ],
                  [sym("call-void"), "rt_acr_reactor_heap_remove", sym("sb"), sym("w")],
                  [sym("call-void"), "rt_spin_unlock", sym("sb")],
                  [sym("call-void"), "rt_acr_tcp_fd_unpin_cur"],
                  [sym("ret"), sym("ready")]
                ]
              ],
              [
                sym("let"),
                [[sym("out"), sym("i64"), [sym("and"), sym("events_mask"), 4n]]],
                [
                  sym("if"),
                  [
                    sym("and"),
                    [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sp")], 24n], 0n],
                    [
                      sym("or"),
                      [sym("=="), sym("out"), 0n],
                      [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sp")], 56n], 0n]
                    ]
                  ],
                  [sym("set!"), sym("on_ring"), 2n],
                  [
                    sym("progn"),
                    [sym("call"), "rt_acr_uring_watch_locked", sym("ring"), sym("sp"), sym("fd"), sym("out")],
                    [sym("set!"), sym("on_ring"), 3n]
                  ]
                ]
              ]
            ]
          ]
        ]
      ],
      [
        sym("store"),
        sym("i64"),
        [sym("i64->ptr"), sym("w")],
        112n,
        [sym("if"), [sym("=="), sym("on_ring"), 3n], 2n, sym("on_ring")]
      ],
      [
        sym("if"),
        [sym("!="), sym("on_ring"), 0n],
        [
          sym("progn"),
          [sym("call-void"), "rt_acr_reactor_link_locked", sym("whd"), sym("w")],
          [
            sym("if"),
            [sym("=="), sym("on_ring"), 1n],
            [sym("call-void"), "rt_acr_uring_queue_locked", sym("sb"), sym("w")]
          ]
        ],
        [
          sym("let"),
          [
            [
              sym("rc"),
              sym("i64"),
              [sym("call"), "rt_acr_reactor_epoll_link_locked", sym("sb"), sym("w"), sym("persist")]
            ]
          ],
          [
            sym("if"),
            [sym("!="), sym("rc"), 0n],
            [
              sym("progn"),
              [
                sym("if"),
                [sym("=="), sym("defer_rel"), 0n],
                [sym("call-void"), "rt_acr_reactor_heap_remove", sym("sb"), sym("w")]
              ],
              [sym("call-void"), "rt_spin_unlock", sym("sb")],
              [sym("call-void"), "rt_acr_tcp_fd_unpin_cur"],
              [sym("ret"), sym("rc")]
            ]
          ]
        ]
      ],
      [
        sym("if"),
        [sym("!="), sym("defer_rel"), 0n],
        [
          sym("progn"),
          [
            sym("if"),
            [sym("=="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 80n], 2n], 0n],
            [
              sym("store-rel"),
              sym("i64"),
              [sym("i64->ptr"), sym("sb")],
              80n,
              [sym("or"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 80n], 2n]
            ]
          ],
          [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("sb")], 0n, 0n]
        ],
        [
          sym("call-void"),
          "rt_acr_reactor_publish_wait",
          sym("sb"),
          sym("owner"),
          sym("dl"),
          sym("on_ring")
        ]
      ]
    ],
    [
      sym("let"),
      [
        [
          sym("pins_u"),
          sym("i64"),
          [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tcp_fd_pins_raw"]], 0n]
        ]
      ],
      [
        sym("if"),
        [sym("!="), sym("pins_u"), 0n],
        [
          sym("let"),
          [
            [
              sym("cw_u"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 122896n]], 0n]
            ]
          ],
          [
            sym("if"),
            [sym("!="), sym("cw_u"), 0n],
            [
              sym("store-rel"),
              sym("i64"),
              [
                sym("i64->ptr"),
                [
                  sym("+"),
                  sym("pins_u"),
                  [sym("shl"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cw_u")], 72n], 6n]
                ]
              ],
              0n,
              0n
            ]
          ]
        ]
      ]
    ],
    [sym("call-void"), "rt_acr_park_wait_io", sym("act")],
    [
      sym("while"),
      [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("w")], 56n], 0n],
      [sym("call-void"), "rt_acr_park_wait_io", sym("act")]
    ],
    [
      sym("if"),
      [sym("!="), sym("rel_p"), 0n],
      [
        sym("store"),
        sym("i64"),
        [sym("i64->ptr"), sym("rel_p")],
        0n,
        [
          sym("if"),
          [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 144n], 0n],
          [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 32n],
          0n
        ]
      ]
    ],
    [sym("ret"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 48n]]
  ]]]];
}

/** Return the dedicated worker-local ET deferred EPOLLIN fast path for rt_acr_tcp_read_pinned. */
// local
function xaAcrReactorWaitParkFastRoutines(): unknown {
  return [[sym("routine"), "rt_acr_reactor_wait_park_fast", [[sym("fd"), sym("i64")], [sym("th"), sym("i64")], [sym("tslot"), sym("i64")], [sym("relp"), sym("i64")], [sym("cw"), sym("i64")], [sym("dtok"), sym("i64")]], sym("->"), [sym("i64")], [sym("attrs"), sym("noguard")], [sym("let*"), [[sym("fdst"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_fdst"]], 0n]], [sym("shs"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_wshards"]], 0n]], [sym("wid"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cw")], 72n]], [sym("want"), sym("i64"), [sym("+"), sym("wid"), 1n]], [sym("sp"), sym("i64"), [sym("if"), [sym("!="), sym("fdst"), 0n], [sym("+"), sym("fdst"), [sym("shl"), sym("fd"), 6n]], 0n]]], [sym("if"), [sym("or"), [sym("=="), sym("sp"), 0n], [sym("=="), sym("shs"), 0n], [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("sp")], 16n], sym("want")]], [sym("tailcall"), "rt_acr_reactor_wait_park", sym("fd"), 1n, [sym("-"), 0n, sym("relp")], [sym("+"), sym("th"), 1n], 0n, [sym("or"), 1n, [sym("shl"), sym("dtok"), 1n]]]], [sym("let"), [[sym("sb"), sym("i64"), [sym("+"), sym("shs"), [sym("shl"), sym("wid"), 7n]]], [sym("w"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 152n]]], [sym("tns"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("relp")], 0n]], [sym("act"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 122888n]], 0n]], [sym("pins_u"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tcp_fd_pins_raw"]], 0n]]], [sym("let"), [[sym("wp0"), sym("ptr"), [sym("i64->ptr"), sym("w")]]], [sym("store"), sym("i64"), sym("wp0"), 8n, 0n], [sym("store"), sym("i64"), sym("wp0"), 16n, sym("fd")], [sym("store"), sym("i64"), sym("wp0"), 24n, 1n], [sym("store"), sym("i64"), sym("wp0"), 32n, 0n], [sym("store"), sym("i64"), sym("wp0"), 40n, sym("act")], [sym("store"), sym("i64"), sym("wp0"), 48n, 0n], [sym("store"), sym("i64"), sym("wp0"), 56n, 0n], [sym("store"), sym("i64"), sym("wp0"), 64n, [sym("+"), sym("th"), 1n]], [sym("store"), sym("i64"), sym("wp0"), 72n, 0n], [sym("store"), sym("i64"), sym("wp0"), 80n, 0n], [sym("store"), sym("i64"), sym("wp0"), 88n, 0n], [sym("store"), sym("i64"), sym("wp0"), 104n, 0n], [sym("store"), sym("i64"), sym("wp0"), 112n, 0n], [sym("store"), sym("i64"), sym("wp0"), 128n, 0n], [sym("store"), sym("i64"), sym("wp0"), 144n, sym("tns")]], [sym("if"), [sym("!="), [sym("xchg"), sym("i64"), [sym("i64->ptr"), sym("sb")], 0n, 1n], 0n], [sym("call-void"), "rt_spin_lock", sym("sb")]], [sym("let"), [[sym("st"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("sp")], 0n]]]], [sym("if"), [sym("or"), [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("sp")], 16n], sym("want")], [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 48n], 0n], [sym("=="), [sym("and"), sym("st"), 128n], 0n]], [sym("progn"), [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("sb")], 0n, 0n], [sym("tailcall"), "rt_acr_reactor_wait_park", sym("fd"), 1n, [sym("-"), 0n, sym("relp")], [sym("+"), sym("th"), 1n], 0n, [sym("or"), 1n, [sym("shl"), sym("dtok"), 1n]]]]], [sym("let"), [[sym("ps_u"), sym("i64"), [sym("if"), [sym("!="), sym("pins_u"), 0n], [sym("+"), sym("pins_u"), [sym("shl"), sym("wid"), 6n]], 0n]]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("relp")], 0n, 0n], [sym("if"), [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("act")], 192n], 2n], [sym("progn"), [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("sb")], 0n, 0n], [sym("if"), [sym("!="), sym("ps_u"), 0n], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("ps_u")], 0n, 0n]], [sym("ret"), -4n]]], [sym("let"), [[sym("sth"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("tslot")], 8n]], [sym("genh"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("tslot")], 0n]]], [sym("if"), [sym("or"), [sym("=="), [sym("and"), sym("sth"), 2097151n], 0n], [sym("!="), [sym("and"), sym("sth"), 2097152n], 0n], [sym("!="), sym("genh"), [sym("shr"), sym("th"), 20n]]], [sym("progn"), [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("sb")], 0n, 0n], [sym("if"), [sym("!="), sym("ps_u"), 0n], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("ps_u")], 0n, 0n]], [sym("ret"), -9n]]]], [sym("if"), [sym("and"), [sym("!="), sym("dtok"), 0n], [sym("!="), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("sp")], 4n]], [sym("-"), sym("dtok"), 1n]]], [sym("progn"), [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("sb")], 0n, 0n], [sym("if"), [sym("!="), sym("ps_u"), 0n], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("ps_u")], 0n, 0n]], [sym("ret"), 1n]]], [sym("let"), [[sym("ready"), sym("i64"), [sym("and"), sym("st"), 25n]]], [sym("if"), [sym("!="), sym("ready"), 0n], [sym("progn"), [sym("store"), sym("i32"), [sym("i64->ptr"), sym("sp")], 0n, [sym("trunc"), sym("i32"), [sym("and"), sym("st"), -26n]]], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("sb")], 0n, 0n], [sym("if"), [sym("!="), sym("ps_u"), 0n], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("ps_u")], 0n, 0n]], [sym("ret"), sym("ready")]]]], [sym("let"), [[sym("wp"), sym("ptr"), [sym("i64->ptr"), sym("w")]], [sym("old_hd"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 24n]], [sym("fh"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sp")], 8n]]], [sym("store"), sym("i64"), sym("wp"), 0n, sym("old_hd")], [sym("store"), sym("i64"), sym("wp"), 120n, sym("fh")], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("act")], 216n, 0n], [sym("if"), [sym("!="), sym("old_hd"), 0n], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("old_hd")], 8n, sym("w")]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sb")], 24n, sym("w")], [sym("if"), [sym("!="), sym("fh"), 0n], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("fh")], 128n, sym("w")]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sp")], 8n, sym("w")], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("sb")], 32n, [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 32n], 1n]]], [sym("let"), [[sym("sbf"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 80n]]], [sym("if"), [sym("=="), [sym("and"), sym("sbf"), 2n], 0n], [sym("let"), [[sym("stc"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cw")], 48n]]], [sym("if"), [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc"), 127512n]], 0n], 0n], [sym("let"), [[sym("ln"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc"), 126464n]], 0n]]], [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc"), 127512n]], 0n, [sym("if"), [sym(">"), sym("ln"), 0n], sym("ln"), 1n]]]], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("sb")], 80n, [sym("or"), sym("sbf"), 2n]]]]], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("sb")], 0n, 0n], [sym("if"), [sym("!="), sym("ps_u"), 0n], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("ps_u")], 0n, 0n]], xaAcrLinksIoFastHandoffForm(127n), [sym("while"), [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("w")], 56n], 0n], [sym("call-void"), "rt_acr_park_wait_io", sym("act")]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("relp")], 0n, [sym("if"), [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 144n], 0n], [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 32n], 0n]], [sym("ret"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 48n]]]]]]]];
}

/** Return the public wait-fd wrapper routines (placed right after rt_acr_reactor_wait_park in forms order). */
// local
function xaAcrReactorWaitEntryRoutines(): unknown {
  return [
    [
      sym("routine"),
      "rt_acr_reactor_wait_fd",
      [[sym("fd"), sym("i64")], [sym("events_mask"), sym("i64")], [sym("timeout_ms"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("tailcall"),
        "rt_acr_reactor_wait_fd_key",
        sym("fd"),
        sym("events_mask"),
        sym("timeout_ms"),
        0n
      ]
    ],
    [
      sym("routine"),
      "rt_acr_epoll_wait_fd",
      [[sym("fd"), sym("i64")], [sym("events"), sym("i64")], [sym("timeout_ms"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("tailcall"), "rt_acr_reactor_wait_fd", sym("fd"), sym("events"), sym("timeout_ms")]
    ]
  ];
}

/** Return the reactor park and wait-fd routines in exact signature order. */
export function xaAcrReactorWaitRoutines(): unknown {
  return xaAcrReactorConcat(
    [
      xaAcrReactorWaitParkRoutines(),
      xaAcrReactorWaitParkFastRoutines(),
      xaAcrReactorWaitEntryRoutines()
    ]
  );
}

/** Install opt-in shutdown signal handlers and consume their bits from a cooperative timer wait. */
export function xaAcrReactorSignalRoutines(): unknown {
  return [
    [
      sym("routine"),
      "rt_acr_signal_record",
      [[sym("raw_sig"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("let*"),
        [
          [sym("sig"), sym("i64"), [sym("zext"), sym("i64"), [sym("trunc"), sym("i32"), sym("raw_sig")]]],
          [sym("p"), sym("ptr"), [sym("i64->ptr"), [sym("sym-addr"), "acr_shutdown_pending"]]],
          [sym("bit"), sym("i64"), [sym("if"), [sym("=="), sym("sig"), 2n], 1n, 2n]]
        ],
        [sym("if"), [sym("and"), [sym("!="), sym("sig"), 2n], [sym("!="), sym("sig"), 15n]], [sym("ret")]],
        [
          sym("while"),
          [sym("=="), 1n, 1n],
          [
            sym("let"),
            [[sym("old"), sym("i64"), [sym("load-acq"), sym("i64"), sym("p"), 0n]]],
            [
              sym("let-mv"),
              [[sym("_seen"), sym("i64")], [sym("ok"), sym("b1")]],
              [sym("cas"), sym("i64"), sym("p"), 0n, sym("old"), [sym("or"), sym("old"), sym("bit")]],
              [sym("if"), sym("ok"), [sym("ret")]]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_signal_arm",
      null,
      sym("->"),
      [sym("val")],
      [sym("call-void"), "rt_w1s_chk_cap", 1n],
      [sym("impl"), [sym("acr-lib"), [sym("ret"), [null]]], [sym("portable"), [sym("progn")]]],
      [
        sym("let*"),
        [
          [sym("lk"), sym("i64"), [sym("sym-addr"), "acr_shutdown_lock"]],
          [sym("armed"), sym("i64"), [sym("sym-addr"), "acr_shutdown_armed"]]
        ],
        [
          sym("if"),
          [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("armed")], 0n], 0n],
          [sym("ret"), [sym("true")]]
        ],
        [sym("call-void"), "rt_spin_lock", sym("lk")],
        [
          sym("if"),
          [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("armed")], 0n], 0n],
          [
            sym("let"),
            [[sym("sa"), sym("ptr"), [sym("alloca"), 32n]], [sym("old"), sym("ptr"), [sym("alloca"), 32n]]],
            [sym("store"), sym("i64"), sym("sa"), 0n, [sym("sym-addr"), "rt_acr_signal_record"]],
            [sym("store"), sym("i64"), sym("sa"), 8n, 268435456n],
            [sym("store"), sym("i64"), sym("sa"), 16n, 0n],
            [sym("store"), sym("i64"), sym("sa"), 24n, 16386n],
            [
              sym("impl"),
              [sym("apple"), [sym("progn")]],
              [
                sym("x86-64"),
                [sym("store"), sym("i64"), sym("sa"), 8n, 335544320n],
                [sym("store"), sym("i64"), sym("sa"), 16n, [sym("sym-addr"), "rt_acr_signal_return"]]
              ],
              [sym("portable"), [sym("progn")]]
            ],
            [
              sym("if"),
              [
                sym(">="),
                [
                  sym("sys"),
                  sym("rt_sigaction"),
                  15n,
                  [sym("ptr->i64"), sym("sa")],
                  [sym("ptr->i64"), sym("old")],
                  8n
                ],
                0n
              ],
              [
                sym("if"),
                [sym(">="), [sym("sys"), sym("rt_sigaction"), 2n, [sym("ptr->i64"), sym("sa")], 0n, 8n], 0n],
                [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("armed")], 0n, 1n],
                [sym("sys-void"), sym("rt_sigaction"), 15n, [sym("ptr->i64"), sym("old")], 0n, 8n]
              ]
            ]
          ]
        ],
        [sym("call-void"), "rt_spin_unlock", sym("lk")],
        [
          sym("ret"),
          [
            sym("if"),
            [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("armed")], 0n], 0n],
            [sym("true")],
            [null]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_signal_take",
      null,
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("p"), sym("ptr"), [sym("i64->ptr"), [sym("sym-addr"), "acr_shutdown_pending"]]]],
        [
          sym("while"),
          [sym("=="), 1n, 1n],
          [
            sym("let*"),
            [
              [sym("old"), sym("i64"), [sym("load-acq"), sym("i64"), sym("p"), 0n]],
              [sym("bit"), sym("i64"), [sym("if"), [sym("!="), [sym("and"), sym("old"), 1n], 0n], 1n, 2n]]
            ],
            [sym("if"), [sym("=="), sym("old"), 0n], [sym("ret"), [null]]],
            [
              sym("let-mv"),
              [[sym("_seen"), sym("i64")], [sym("ok"), sym("b1")]],
              [sym("cas"), sym("i64"), sym("p"), 0n, sym("old"), [sym("xor"), sym("old"), sym("bit")]],
              [
                sym("if"),
                sym("ok"),
                [sym("ret"), [sym("fix-word"), [sym("if"), [sym("=="), sym("bit"), 1n], 16n, 120n]]]
              ]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_signal_wait",
      [[sym("ms"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [[sym("timeout"), sym("i64"), [sym("call"), "rt_val_to_raw_i64", sym("ms")]]],
        [
          sym("if"),
          [sym("=="), [sym("val->i64"), [sym("call"), "rt_acr_signal_arm"]], [sym("val->i64"), [null]]],
          [sym("ret"), [null]]
        ],
        [
          sym("let"),
          [[sym("first"), sym("val"), [sym("call"), "rt_acr_signal_take"]]],
          [
            sym("if"),
            [
              sym("or"),
              [sym("!="), [sym("val->i64"), sym("first")], [sym("val->i64"), [null]]],
              [sym("=="), sym("timeout"), 0n]
            ],
            [sym("ret"), sym("first")]
          ]
        ],
        [
          sym("let"),
          [
            [sym("now"), sym("i64"), [sym("call"), "rt_acr_now_ns"]],
            [sym("cap"), sym("i64"), 9223372036854775807n]
          ],
          [sym("if"), [sym("<"), sym("now"), 0n], [sym("ret"), [null]]],
          [
            sym("let*"),
            [
              [
                sym("ns"),
                sym("i64"),
                [
                  sym("if"),
                  [sym("or"), [sym("<"), sym("timeout"), 0n], [sym(">"), sym("timeout"), 9223372036854n]],
                  sym("cap"),
                  [sym("*"), sym("timeout"), 1000000n]
                ]
              ],
              [
                sym("dl"),
                sym("i64"),
                [
                  sym("if"),
                  [sym(">"), sym("ns"), [sym("-"), sym("cap"), sym("now")]],
                  sym("cap"),
                  [sym("+"), sym("now"), sym("ns")]
                ]
              ]
            ],
            [
              sym("while"),
              [sym("and"), [sym(">="), sym("now"), 0n], [sym("<"), sym("now"), sym("dl")]],
              [
                sym("let*"),
                [
                  [sym("left"), sym("i64"), [sym("-"), sym("dl"), sym("now")]],
                  [
                    sym("slice"),
                    sym("i64"),
                    [sym("+"), sym("now"), [sym("if"), [sym("<"), sym("left"), 10000000n], sym("left"), 10000000n]]
                  ],
                  [
                    sym("rc"),
                    sym("i64"),
                    [sym("call"), "rt_acr_reactor_wait_park", -1n, 0n, sym("slice"), 0n, 0n, 0n]
                  ]
                ],
                [sym("if"), [sym("=="), sym("rc"), -4n], [sym("call-void"), "rt_acr_poll_slow"]],
                [sym("if"), [sym("<"), sym("rc"), 0n], [sym("ret"), [null]]]
              ],
              [
                sym("let"),
                [[sym("sig"), sym("val"), [sym("call"), "rt_acr_signal_take"]]],
                [
                  sym("if"),
                  [sym("!="), [sym("val->i64"), sym("sig")], [sym("val->i64"), [null]]],
                  [sym("ret"), sym("sig")]
                ]
              ],
              [sym("set!"), sym("now"), [sym("call"), "rt_acr_now_ns"]]
            ],
            [sym("ret"), [null]]
          ]
        ]
      ]
    ]
  ];
}

