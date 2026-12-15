// [Alien pure view (ts) | 21 fns, 0 structs | 0 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const sym = (s: string): symbol => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name

/** Part 01 of the guard routine bundle assembled by xa-air-rt-w2s-guard-routines: rt_sb_unlock_locks. */
// local
function xaAirRtW2sGuardPart01(): unknown {
  return [[sym("routine"), "rt_sb_unlock_locks", [[sym("msg"), sym("val")]], sym("->"), null, [sym("attrs"), sym("noguard")], [
    sym("let*"),
    [
      [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
      [
        sym("locks"),
        sym("i64"),
        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 432n]], 0n]
      ]
    ],
    [
      sym("if"),
      [sym("!="), sym("locks"), 0n],
      [
        sym("progn"),
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("locks"), 1n], 0n],
          [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_perm_lock"]], 0n, 0n]
        ],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("locks"), 2n], 0n],
          [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_sym_lock"]], 0n, 0n]
        ],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("locks"), 4n], 0n],
          [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_l0_lock"]], 0n, 0n]
        ],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("locks"), 8n], 0n],
          [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_l1_lock"]], 0n, 0n]
        ],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("locks"), 16n], 0n],
          [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_ux_fd_lock"]], 0n, 0n]
        ],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("locks"), 32n], 0n],
          [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_fut_lock"]], 0n, 0n]
        ],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("locks"), 64n], 0n],
          [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_peer_lock"]], 0n, 0n]
        ]
      ]
    ],
    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 432n]], 0n, 0n],
    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 440n]], 0n, 0n],
    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 448n]], 0n, 0n],
    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 456n]], 0n, 0n],
    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 464n]], 0n, 0n],
    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 472n]], 0n, 0n],
    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 496n]], 0n, 0n],
    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 504n]], 0n, 0n],
    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 63400n]], 0n, 0n],
    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 65528n]], 0n, 0n],
    [
      sym("let"),
      [
        [
          sym("jht"),
          sym("i64"),
          [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69728n]], 0n]
        ],
        [
          sym("jhsz"),
          sym("i64"),
          [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69736n]], 0n]
        ]
      ],
      [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69728n]], 0n, 0n],
      [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69736n]], 0n, 0n],
      [sym("store"), sym("val"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69744n]], 0n, [null]],
      [sym("if"), [sym("!="), sym("jht"), 0n], [sym("sys-void"), sym("munmap"), sym("jht"), sym("jhsz")]]
    ],
    [sym("tc-store"), sym("is-major"), 0n],
    [sym("tc-store"), sym("mv-count"), 0n],
    [
      sym("let"),
      [[sym("mv"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("tc"), 232n]]]],
      [sym("store"), sym("val"), sym("mv"), 0n, [null]],
      [sym("store"), sym("val"), sym("mv"), 8n, [null]],
      [sym("store"), sym("val"), sym("mv"), 16n, [null]],
      [sym("store"), sym("val"), sym("mv"), 24n, [null]]
    ],
    [
      sym("if"),
      [sym("=="), [sym("tc-load"), sym("sandbox")], 3n],
      [
        sym("let"),
        [
          [
            sym("stop_node"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 63408n]], 0n]
          ]
        ],
        [
          sym("while"),
          [sym("=="), 1n, 1n],
          [
            sym("let"),
            [
              [
                sym("node"),
                sym("i64"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 400n]], 0n]
              ]
            ],
            [
              sym("if"),
              [sym("or"), [sym("=="), sym("node"), 0n], [sym("=="), sym("node"), sym("stop_node")]],
              [sym("break")]
            ],
            [
              sym("if"),
              [
                sym("!="),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("node"), 33554352n]], 0n],
                1n
              ],
              [sym("break")]
            ],
            [
              sym("store"),
              sym("i64"),
              [sym("i64->ptr"), [sym("+"), sym("tc"), 280n]],
              0n,
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("node"), 33554360n]], 0n]
            ],
            [
              sym("store"),
              sym("i64"),
              [sym("i64->ptr"), [sym("+"), sym("tc"), 288n]],
              0n,
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("node"), 33554368n]], 0n]
            ],
            [
              sym("store"),
              sym("i64"),
              [sym("i64->ptr"), [sym("+"), sym("tc"), 296n]],
              0n,
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("node"), 33554376n]], 0n]
            ],
            [
              sym("store"),
              sym("i64"),
              [sym("i64->ptr"), [sym("+"), sym("tc"), 304n]],
              0n,
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("node"), 33554384n]], 0n]
            ],
            [
              sym("store"),
              sym("i64"),
              [sym("i64->ptr"), [sym("+"), sym("tc"), 480n]],
              0n,
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("node"), 33554392n]], 0n]
            ],
            [
              sym("store"),
              sym("i64"),
              [sym("i64->ptr"), [sym("+"), sym("tc"), 488n]],
              0n,
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("node"), 33554400n]], 0n]
            ],
            [
              sym("let"),
              [
                [
                  sym("nxt"),
                  sym("i64"),
                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("node"), 33554424n]], 0n]
                ]
              ],
              [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 400n]], 0n, sym("nxt")],
              [sym("sys-void"), sym("munmap"), sym("node"), 33554432n]
            ]
          ]
        ]
      ]
    ],
    [
      sym("let"),
      [
        [
          sym("maddr"),
          sym("i64"),
          [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 88n]], 0n]
        ],
        [
          sym("msz"),
          sym("i64"),
          [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 312n]], 0n]
        ]
      ],
      [
        sym("if"),
        [sym("!="), sym("maddr"), 0n],
        [
          sym("progn"),
          [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 88n]], 0n, 0n],
          [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 312n]], 0n, 0n],
          [sym("sys-void"), sym("munmap"), sym("maddr"), sym("msz")]
        ]
      ]
    ],
    [
      sym("let"),
      [
        [
          sym("ebuf"),
          sym("i64"),
          [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 65504n]], 0n]
        ],
        [
          sym("esz"),
          sym("i64"),
          [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 65512n]], 0n]
        ]
      ],
      [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 65504n]], 0n, 0n],
      [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 65512n]], 0n, 0n],
      [sym("if"), [sym("!="), sym("ebuf"), 0n], [sym("sys-void"), sym("munmap"), sym("ebuf"), sym("esz")]]
    ],
    [
      sym("let"),
      [
        [
          sym("fdp1"),
          sym("i64"),
          [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 65520n]], 0n]
        ]
      ],
      [
        sym("if"),
        [sym("!="), sym("fdp1"), 0n],
        [
          sym("progn"),
          [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 65520n]], 0n, 0n],
          [sym("sys-void"), sym("close"), [sym("-"), sym("fdp1"), 1n]]
        ]
      ]
    ],
    [
      sym("let"),
      [
        [
          sym("pjob"),
          sym("i64"),
          [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69656n]], 0n]
        ],
        [
          sym("pmbytes"),
          sym("i64"),
          [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69664n]], 0n]
        ],
        [
          sym("pout"),
          sym("i64"),
          [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69672n]], 0n]
        ],
        [
          sym("pcnt"),
          sym("i64"),
          [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69680n]], 0n]
        ],
        [
          sym("pidx"),
          sym("i64"),
          [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69688n]], 0n]
        ]
      ],
      [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69656n]], 0n, 0n],
      [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69664n]], 0n, 0n],
      [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69672n]], 0n, 0n],
      [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69680n]], 0n, 0n],
      [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69688n]], 0n, 0n],
      [
        sym("if"),
        [sym("!="), sym("pout"), 0n],
        [
          sym("let"),
          [[sym("i"), sym("i64"), sym("pidx")]],
          [
            sym("while"),
            [sym("<"), sym("i"), sym("pcnt")],
            [
              sym("let"),
              [[sym("e"), sym("i64"), [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("pout")], sym("i"), 8n, 0n]]],
              [
                sym("if"),
                [
                  sym("or"),
                  [sym("=="), [sym("and"), sym("e"), 7n], 1n],
                  [sym("=="), [sym("and"), sym("e"), 7n], 3n]
                ],
                [sym("call-void"), "rt_w2p_msg_free", [sym("and"), sym("e"), -8n]]
              ]
            ],
            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
          ]
        ]
      ],
      [
        sym("if"),
        [sym("and"), [sym("!="), sym("pjob"), 0n], [sym("!="), sym("pmbytes"), 0n]],
        [sym("sys-void"), sym("munmap"), sym("pjob"), sym("pmbytes")]
      ]
    ],
    [
      sym("let"),
      [
        [
          sym("fblk"),
          sym("i64"),
          [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69696n]], 0n]
        ]
      ],
      [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69696n]], 0n, 0n],
      [
        sym("while"),
        [sym("!="), sym("fblk"), 0n],
        [
          sym("let"),
          [
            [sym("nxt_fblk"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("fblk")], 72n]],
            [sym("fenv"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("fblk")], 32n]]
          ],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("fblk")], 72n, 0n],
          [
            sym("if"),
            [sym("!="), sym("fenv"), 0n],
            [
              sym("progn"),
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("fblk")], 32n, 0n],
              [sym("call-void"), "rt_w2p_msg_free", sym("fenv")]
            ]
          ],
          [
            sym("let-mv"),
            [[sym("fenc"), sym("i64")], [sym("fok"), sym("i64")]],
            [sym("call"), "rt_w2p_pool_try_enc", sym("msg"), 1n],
            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("fblk")], 40n, sym("fenc")]
          ],
          [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("fblk")], 0n, 3n],
          [sym("sys-void"), sym("futex"), sym("fblk"), 129n, 2147483647n, 0n, 0n, 0n],
          [sym("call-void"), "rt_w2p_fut_release_blk", sym("fblk")],
          [sym("set!"), sym("fblk"), sym("nxt_fblk")]
        ]
      ]
    ]
  ]]];
}

/** Part 02 of the guard routine bundle assembled by xa-air-rt-w2s-guard-routines: rt_w2s_unwind_try_jit + rt_fatal_str. */
// local
function xaAirRtW2sGuardPart02(): unknown {
  return [
    [
      sym("routine"),
      "rt_w2s_unwind_try_jit",
      [[sym("msg_in"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [sym("call-void"), "rt_w2s_jev_memo_end"],
      [
        sym("let"),
        [
          [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
          [
            sym("stop_node"),
            sym("i64"),
            [
              sym("if"),
              [sym("=="), [sym("tc-load"), sym("sandbox")], 3n],
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 63408n]], 0n],
              0n
            ]
          ],
          [sym("msg"), sym("val"), sym("msg_in")]
        ],
        [
          sym("while"),
          [sym("=="), 1n, 1n],
          [
            sym("let"),
            [
              [
                sym("node"),
                sym("i64"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 400n]], 0n]
              ]
            ],
            [
              sym("if"),
              [sym("or"), [sym("=="), sym("node"), 0n], [sym("=="), sym("node"), sym("stop_node")]],
              [sym("break")]
            ],
            [
              sym("if"),
              [
                sym("!="),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("node"), 33554352n]], 0n],
                1n
              ],
              [sym("break")]
            ],
            [
              sym("store"),
              sym("i64"),
              [sym("i64->ptr"), [sym("+"), sym("tc"), 280n]],
              0n,
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("node"), 33554360n]], 0n]
            ],
            [
              sym("store"),
              sym("i64"),
              [sym("i64->ptr"), [sym("+"), sym("tc"), 288n]],
              0n,
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("node"), 33554368n]], 0n]
            ],
            [
              sym("store"),
              sym("i64"),
              [sym("i64->ptr"), [sym("+"), sym("tc"), 296n]],
              0n,
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("node"), 33554376n]], 0n]
            ],
            [
              sym("store"),
              sym("i64"),
              [sym("i64->ptr"), [sym("+"), sym("tc"), 304n]],
              0n,
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("node"), 33554384n]], 0n]
            ],
            [
              sym("store"),
              sym("i64"),
              [sym("i64->ptr"), [sym("+"), sym("tc"), 480n]],
              0n,
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("node"), 33554392n]], 0n]
            ],
            [
              sym("store"),
              sym("i64"),
              [sym("i64->ptr"), [sym("+"), sym("tc"), 488n]],
              0n,
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("node"), 33554400n]], 0n]
            ],
            [
              sym("let"),
              [
                [
                  sym("nxt"),
                  sym("i64"),
                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("node"), 33554424n]], 0n]
                ]
              ],
              [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 400n]], 0n, sym("nxt")]
            ],
            [
              sym("let"),
              [
                [
                  sym("maddr"),
                  sym("i64"),
                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 88n]], 0n]
                ],
                [
                  sym("msz"),
                  sym("i64"),
                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 312n]], 0n]
                ]
              ],
              [
                sym("if"),
                [sym("!="), sym("maddr"), 0n],
                [
                  sym("progn"),
                  [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 88n]], 0n, 0n],
                  [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 312n]], 0n, 0n],
                  [sym("sys-void"), sym("munmap"), sym("maddr"), sym("msz")]
                ]
              ]
            ],
            [
              sym("let"),
              [
                [
                  sym("ebuf"),
                  sym("i64"),
                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 65504n]], 0n]
                ],
                [
                  sym("esz"),
                  sym("i64"),
                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 65512n]], 0n]
                ]
              ],
              [
                sym("if"),
                [sym("!="), sym("ebuf"), 0n],
                [
                  sym("progn"),
                  [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 65504n]], 0n, 0n],
                  [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 65512n]], 0n, 0n],
                  [sym("sys-void"), sym("munmap"), sym("ebuf"), sym("esz")]
                ]
              ]
            ],
            [
              sym("let"),
              [
                [
                  sym("fdp1"),
                  sym("i64"),
                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 65520n]], 0n]
                ]
              ],
              [
                sym("if"),
                [sym("!="), sym("fdp1"), 0n],
                [
                  sym("progn"),
                  [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 65520n]], 0n, 0n],
                  [sym("sys-void"), sym("close"), [sym("-"), sym("fdp1"), 1n]]
                ]
              ]
            ],
            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 88n]], 0n, sym("node")],
            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 312n]], 0n, 33554432n],
            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 448n]], 0n, 0n],
            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 472n]], 0n, 0n],
            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 65528n]], 0n, 0n],
            [
              sym("let"),
              [[sym("stash0"), sym("val"), [sym("tc-load"), sym("root-stash")]]],
              [sym("tc-store"), sym("root-stash"), [null]],
              [
                sym("if"),
                [sym("=="), [sym("and"), [sym("val->i64"), sym("msg")], 7n], 4n],
                [sym("set!"), sym("msg"), [sym("data"), "rt_d_w2s_msg_clo_jit"]]
              ],
              [
                sym("set!"),
                sym("msg"),
                [sym("call"), "rt_jit_evacuate_val", sym("msg"), sym("node"), [sym("+"), sym("node"), 33554432n]]
              ],
              [
                sym("let"),
                [[sym("sw"), sym("i64"), [sym("val->i64"), sym("stash0")]]],
                [
                  sym("if"),
                  [sym("!="), sym("sw"), 7n],
                  [
                    sym("if"),
                    [sym("=="), [sym("and"), sym("sw"), 7n], 0n],
                    [sym("tc-store"), sym("root-stash"), sym("stash0")],
                    [
                      sym("if"),
                      [sym("!="), [sym("and"), sym("sw"), 7n], 4n],
                      [
                        sym("tc-store"),
                        sym("root-stash"),
                        [sym("call"), "rt_jit_evacuate_val", sym("stash0"), sym("node"), [sym("+"), sym("node"), 33554432n]]
                      ]
                    ]
                  ]
                ]
              ]
            ],
            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 88n]], 0n, 0n],
            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 312n]], 0n, 0n],
            [sym("sys-void"), sym("munmap"), sym("node"), 33554432n]
          ]
        ],
        [sym("ret"), sym("msg")]
      ]
    ],
    [
      sym("routine"),
      "rt_fatal_str",
      [[sym("msg"), sym("val")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard"), sym("noreturn")],
      [sym("call-void"), "rt_restore_heap_regs"],
      [
        sym("let"),
        [[sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]]],
        [
          sym("if"),
          [sym("!="), sym("sb"), 0n],
          [
            sym("let"),
            [[sym("tc"), sym("ptr"), [sym("i64->ptr"), [sym("tc-load"), sym("base")]]]],
            [sym("tc-store"), sym("stack-limit"), 0n],
            [
              sym("if"),
              [sym("=="), sym("sb"), 2n],
              [
                sym("progn"),
                [sym("store"), sym("i64"), sym("tc"), 416n, [sym("hp-get")]],
                [
                  sym("let"),
                  [[sym("orig_hl"), sym("i64"), [sym("load"), sym("i64"), sym("tc"), 368n]]],
                  [sym("if"), [sym("!="), sym("orig_hl"), 0n], [sym("hl-set"), sym("orig_hl")]]
                ]
              ]
            ],
            [
              sym("if"),
              [sym("=="), sym("sb"), 3n],
              [
                sym("let"),
                [[sym("node"), sym("i64"), [sym("val->i64"), [sym("tc-load"), sym("jit-chain")]]]],
                [
                  sym("if"),
                  [
                    sym("and"),
                    [sym("!="), sym("node"), 0n],
                    [sym("!="), sym("node"), [sym("load"), sym("i64"), sym("tc"), 63408n]]
                  ],
                  [sym("set!"), sym("msg"), [sym("call"), "rt_w2s_unwind_try_jit", sym("msg")]]
                ]
              ]
            ],
            [sym("call-void"), "rt_sb_unlock_locks", sym("msg")],
            [sym("call-void"), "rt_sb_longjmp", sym("msg")],
            [sym("ret")]
          ]
        ]
      ],
      [
        sym("let"),
        [
          [
            sym("act_catch"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("tc-load"), sym("base")]], 63392n]
          ]
        ],
        [sym("call-void"), "rt_w2s_jev_memo_end"],
        [
          sym("if"),
          [sym("!="), sym("act_catch"), 0n],
          [
            sym("let"),
            [[sym("av"), sym("ptr"), [sym("alloca"), 8n]]],
            [sym("store"), sym("val"), sym("av"), 0n, sym("msg")],
            [
              sym("let"),
              [
                [
                  sym("_ign"),
                  sym("val"),
                  [
                    sym("call-rt"),
                    "rt_jit_invoke_tramp",
                    sym("act_catch"),
                    1n,
                    [sym("ptr->i64"), sym("av")],
                    0n,
                    0n,
                    0n,
                    0n
                  ]
                ]
              ],
              [sym("sys-void"), sym("exit_group"), 1n],
              [sym("ret")]
            ]
          ]
        ]
      ],
      [sym("call-void"), "rt_write_cstr", 2n, [sym("data"), "rt_d_err_pfx"]],
      [sym("call-void"), "rt_write_cstr", 2n, sym("msg")],
      [sym("call-void"), "rt_fatal_nl", sym("msg")],
      [sym("call-void"), "rt_print_backtrace"],
      [sym("sys-void"), sym("exit_group"), 1n],
      [sym("ret")]
    ]
  ];
}

/** Part 03 of the guard routine bundle assembled by xa-air-rt-w2s-guard-routines: rt_b_error .. rt_w2s_error_uncaught. */
// local
function xaAirRtW2sGuardPart03(): unknown {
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
        [[sym("av"), sym("i64"), [sym("ptr->i64"), sym("argv")]]],
        [sym("call-void"), "rt_restore_heap_regs"],
        [
          sym("let"),
          [[sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]]],
          [
            sym("if"),
            [sym("=="), sym("sb"), 0n],
            [sym("tailcall"), "rt_w2s_error_uncaught", sym("argc"), [sym("i64->ptr"), sym("av")]]
          ],
          [
            sym("if"),
            [sym("<="), sym("argc"), 0n],
            [sym("tailcall"), "rt_fatal_str", [sym("data"), "rt_d_msg_error"]]
          ],
          [
            sym("if"),
            [sym(">"), sym("argc"), 1n],
            [sym("tailcall"), "rt_w2s_error_join_fatal", sym("argc"), [sym("i64->ptr"), sym("av")]]
          ],
          [
            sym("let*"),
            [
              [sym("msg"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("av")], 0n]],
              [sym("tg"), sym("i64"), [sym("and"), [sym("val->i64"), sym("msg")], 7n]]
            ],
            [sym("if"), [sym("=="), sym("tg"), 2n], [sym("tailcall"), "rt_fatal_str", sym("msg")]],
            [
              sym("if"),
              [
                sym("and"),
                [sym("=="), sym("sb"), 2n],
                [sym("!="), sym("tg"), 0n],
                [sym("!="), sym("tg"), 3n],
                [sym("!="), sym("tg"), 7n]
              ],
              [sym("tailcall"), "rt_fatal_str", [sym("data"), "rt_d_w2s_msg_sb_err"]]
            ],
            [sym("tailcall"), "rt_w2s_error_format", sym("msg")]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w2s_error_format",
      [[sym("msg"), sym("val")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard"), sym("noreturn")],
      [
        sym("let"),
        [[sym("s"), sym("val"), [sym("call"), "rt_b_format_sexp", sym("msg")]]],
        [sym("tailcall"), "rt_fatal_str", sym("s")]
      ]
    ],
    [
      sym("routine"),
      "rt_w2s_error_join_fatal",
      [[sym("argc"), sym("i64")], [sym("argv"), sym("ptr")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard"), sym("noreturn")],
      [
        sym("let"),
        [[sym("s"), sym("val"), [sym("call"), "rt_w2s_error_join", sym("argc"), sym("argv")]]],
        [sym("tailcall"), "rt_fatal_str", sym("s")]
      ]
    ],
    [
      sym("routine"),
      "rt_w2s_error_join",
      [[sym("argc"), sym("i64")], [sym("argv"), sym("ptr")]],
      sym("->"),
      [sym("val")],
      [sym("if"), [sym("<="), sym("argc"), 0n], [sym("ret"), [sym("data"), "rt_d_msg_error"]]],
      [
        sym("let"),
        [[sym("av"), sym("i64"), [sym("ptr->i64"), sym("argv")]], [sym("i"), sym("i64"), 0n]],
        [
          sym("if"),
          [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
          [
            sym("while"),
            [sym("<"), sym("i"), sym("argc")],
            [
              sym("let"),
              [
                [
                  sym("tg"),
                  sym("i64"),
                  [
                    sym("and"),
                    [sym("val->i64"), [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("av")], sym("i"), 8n, 0n]],
                    7n
                  ]
                ]
              ],
              [
                sym("if"),
                [
                  sym("and"),
                  [sym("!="), sym("tg"), 0n],
                  [sym("!="), sym("tg"), 2n],
                  [sym("!="), sym("tg"), 3n],
                  [sym("!="), sym("tg"), 7n]
                ],
                [sym("ret"), [sym("data"), "rt_d_w2s_msg_sb_err"]]
              ]
            ],
            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
          ]
        ],
        [
          sym("let"),
          [
            [
              sym("acc"),
              sym("val"),
              [sym("call"), "rt_w2s_error_part", [sym("load"), sym("val"), [sym("i64->ptr"), sym("av")], 0n]]
            ],
            [sym("j"), sym("i64"), 1n]
          ],
          [
            sym("while"),
            [sym("<"), sym("j"), sym("argc")],
            [
              sym("let*"),
              [
                [sym("sp"), sym("val"), [sym("call"), "rt_str_append2", sym("acc"), [sym("data"), "rt_d_sp"]]],
                [
                  sym("part"),
                  sym("val"),
                  [
                    sym("call"),
                    "rt_w2s_error_part",
                    [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("av")], sym("j"), 8n, 0n]
                  ]
                ]
              ],
              [sym("set!"), sym("acc"), [sym("call"), "rt_str_append2", sym("sp"), sym("part")]]
            ],
            [sym("set!"), sym("j"), [sym("+"), sym("j"), 1n]]
          ],
          [sym("ret"), sym("acc")]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w2s_error_part",
      [[sym("x"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("if"), [sym("=="), [sym("and"), [sym("val->i64"), sym("x")], 7n], 2n], [sym("ret"), sym("x")]],
      [sym("tailcall"), "rt_b_format_sexp", sym("x")]
    ],
    [
      sym("routine"),
      "rt_w2s_error_uncaught",
      [[sym("argc"), sym("i64")], [sym("argv"), sym("ptr")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard"), sym("noreturn")],
      [
        sym("let"),
        [
          [
            sym("act_catch"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("tc-load"), sym("base")]], 63392n]
          ]
        ],
        [sym("call-void"), "rt_w2s_jev_memo_end"],
        [
          sym("if"),
          [sym("!="), sym("act_catch"), 0n],
          [
            sym("let"),
            [[sym("msg"), sym("val"), [sym("call"), "rt_w2s_error_join", sym("argc"), sym("argv")]]],
            [
              sym("let"),
              [[sym("av"), sym("ptr"), [sym("alloca"), 8n]]],
              [sym("store"), sym("val"), sym("av"), 0n, sym("msg")],
              [
                sym("let"),
                [
                  [
                    sym("_ign"),
                    sym("val"),
                    [
                      sym("call-rt"),
                      "rt_jit_invoke_tramp",
                      sym("act_catch"),
                      1n,
                      [sym("ptr->i64"), sym("av")],
                      0n,
                      0n,
                      0n,
                      0n
                    ]
                  ]
                ],
                [sym("sys-void"), sym("exit_group"), 1n],
                [sym("ret")]
              ]
            ]
          ]
        ]
      ],
      [
        sym("let"),
        [[sym("av_i"), sym("i64"), [sym("ptr->i64"), sym("argv")]], [sym("i"), sym("i64"), 0n]],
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
            [
              [
                sym("arg"),
                sym("val"),
                [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("av_i")], sym("i"), 8n, 0n]
              ]
            ],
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
    ]
  ];
}

/** Part 04 of the guard routine bundle assembled by xa-air-rt-w2s-guard-routines: rt_sb_stack_err .. rt_sb_chk_cap. */
// local
function xaAirRtW2sGuardPart04(): unknown {
  return [
    [
      sym("routine"),
      "rt_sb_stack_err",
      null,
      sym("->"),
      null,
      [sym("attrs"), sym("noguard"), sym("noreturn")],
      [
        sym("if"),
        [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
        [sym("tailcall"), "rt_fatal_str", [sym("data"), "rt_d_w2s_msg_sb_stack"]]
      ],
      [sym("tailcall"), "rt_fatal_str", [sym("data"), "rt_d_msg_stk_ovf"]]
    ],
    [
      sym("routine"),
      "rt_sandbox_stack_err",
      null,
      sym("->"),
      null,
      [sym("attrs"), sym("noguard"), sym("noreturn")],
      [sym("tailcall"), "rt_fatal_str", [sym("data"), "rt_d_w2s_msg_sb_stack"]]
    ],
    [
      sym("routine"),
      "rt_sandbox_fuel_err",
      null,
      sym("->"),
      null,
      [sym("attrs"), sym("noguard"), sym("noreturn")],
      [sym("tailcall"), "rt_fatal_str", [sym("data"), "rt_d_w2s_msg_sb_fuel"]]
    ],
    [
      sym("routine"),
      "rt_sandbox_mem_err",
      null,
      sym("->"),
      null,
      [sym("attrs"), sym("noguard"), sym("noreturn")],
      [
        sym("let"),
        [[sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]]],
        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 424n]], 0n, 1n]
      ],
      [sym("tailcall"), "rt_fatal_str", [sym("data"), "rt_d_w2s_msg_sb_mem"]]
    ],
    [
      sym("routine"),
      "rt_sandbox_tick",
      null,
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
        [
          sym("let*"),
          [
            [sym("tc"), sym("ptr"), [sym("i64->ptr"), [sym("tc-load"), sym("base")]]],
            [sym("f"), sym("i64"), [sym("-"), [sym("load"), sym("i64"), sym("tc"), 328n], 1n]]
          ],
          [sym("store"), sym("i64"), sym("tc"), 328n, sym("f")],
          [sym("if"), [sym("<"), sym("f"), 0n], [sym("tailcall"), "rt_sandbox_fuel_err"]]
        ]
      ],
      [
        sym("let"),
        [[sym("slim"), sym("i64"), [sym("tc-load"), sym("stack-limit")]]],
        [
          sym("if"),
          [sym("and"), [sym("!="), sym("slim"), 0n], [sym("u<="), [sym("fp-get")], sym("slim")]],
          [sym("call-void"), "rt_sb_stack_err"]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_sb_chk_cap",
      [[sym("need"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
        [
          sym("if"),
          [
            sym("or"),
            [sym("=="), sym("need"), 0n],
            [sym("!="), [sym("and"), [sym("tc-load"), sym("caps-mask")], sym("need")], sym("need")]
          ],
          [sym("call-void"), "rt_sb_cap_err"]
        ]
      ]
    ]
  ];
}

/** Part 05 of the guard routine bundle assembled by xa-air-rt-w2s-guard-routines: rt_alloc_slow. */
// local
function xaAirRtW2sGuardPart05(): unknown {
  return [[sym("routine"), "rt_alloc_slow", [[sym("nbytes"), sym("i64")]], sym("->"), [sym("i64")], [sym("attrs"), sym("noguard")], [
    sym("if"),
    [sym("u>"), sym("nbytes"), 536870912n],
    [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), 0n]]
  ], [
    sym("let*"),
    [
      [
        sym("sz"),
        sym("i64"),
        [sym("if"), [sym("<="), sym("nbytes"), 0n], 8n, [sym("and"), [sym("+"), sym("nbytes"), 7n], -8n]]
      ],
      [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]]
    ],
    [
      sym("if"),
      [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
      [
        sym("let*"),
        [
          [sym("tc_p"), sym("ptr"), [sym("i64->ptr"), sym("tc")]],
          [sym("cur_hp"), sym("i64"), [sym("hp-get")]],
          [sym("sbhp"), sym("i64"), [sym("load"), sym("i64"), sym("tc_p"), 408n]],
          [sym("used"), sym("i64"), [sym("-"), sym("cur_hp"), sym("sbhp")]],
          [sym("mlft"), sym("i64"), [sym("load"), sym("i64"), sym("tc_p"), 336n]]
        ],
        [
          sym("if"),
          [sym("u>"), sym("used"), sym("mlft")],
          [sym("progn"), [sym("call-void"), "rt_sandbox_mem_err"], [sym("ret"), 0n]]
        ],
        [
          sym("let"),
          [[sym("rem"), sym("i64"), [sym("-"), sym("mlft"), sym("used")]]],
          [
            sym("if"),
            [sym("u>"), sym("sz"), sym("rem")],
            [sym("progn"), [sym("call-void"), "rt_sandbox_mem_err"], [sym("ret"), 0n]]
          ],
          [
            sym("let*"),
            [
              [sym("nrem"), sym("i64"), [sym("-"), sym("rem"), sym("sz")]],
              [sym("orig_hl"), sym("i64"), [sym("load"), sym("i64"), sym("tc_p"), 368n]],
              [sym("avail"), sym("i64"), [sym("-"), sym("orig_hl"), sym("cur_hp")]]
            ],
            [sym("store"), sym("i64"), sym("tc_p"), 336n, sym("nrem")],
            [
              sym("if"),
              [sym("u<="), sym("sz"), sym("avail")],
              [
                sym("let"),
                [[sym("nhp"), sym("i64"), [sym("+"), sym("cur_hp"), sym("sz")]]],
                [sym("hp-set"), sym("nhp")],
                [sym("store"), sym("i64"), sym("tc_p"), 408n, sym("nhp")],
                [sym("store"), sym("i64"), sym("tc_p"), 416n, sym("nhp")],
                [
                  sym("hl-set"),
                  [
                    sym("if"),
                    [sym("u<"), sym("nrem"), [sym("-"), sym("avail"), sym("sz")]],
                    [sym("+"), sym("nhp"), sym("nrem")],
                    sym("orig_hl")
                  ]
                ],
                [sym("ret"), sym("cur_hp")]
              ]
            ],
            [sym("hl-set"), sym("orig_hl")]
          ]
        ]
      ]
    ],
    [
      sym("let*"),
      [
        [sym("c0"), sym("i64"), [sym("hp-get")]],
        [sym("l0"), sym("i64"), [sym("hl-get")]],
        [sym("n0"), sym("i64"), [sym("+"), sym("c0"), sym("sz")]]
      ],
      [
        sym("if"),
        [
          sym("and"),
          [sym("not"), [sym("and"), [sym("u>="), sym("n0"), sym("c0")], [sym("u<="), sym("n0"), sym("l0")]]],
          [
            sym("or"),
            [sym("u<"), sym("n0"), sym("c0")],
            [sym("=="), [sym("call"), "rt_w1s_arena_grow", sym("n0")], 0n]
          ]
        ],
        [
          sym("progn"),
          [
            sym("if"),
            [sym("!="), [sym("call"), "rt_w2s_large_old_p", sym("sz")], 0n],
            [
              sym("let*"),
              [
                [sym("sbm"), sym("i64"), [sym("tc-load"), sym("sandbox")]],
                [
                  sym("ac"),
                  sym("i64"),
                  [
                    sym("and"),
                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 122992n]], 0n],
                    1048575n
                  ]
                ],
                [sym("nsz0"), sym("i64"), [sym("tc-load"), sym("nursery-size")]],
                [sym("adep"), sym("i64"), [sym("tc-load"), sym("arena-depth")]],
                [
                  sym("ac_lim"),
                  sym("i64"),
                  [
                    sym("if"),
                    [sym(">"), sym("adep"), 0n],
                    [sym("-"), sym("ac"), [sym("shr"), sym("ac"), 2n]],
                    [sym("shr"), sym("ac"), 1n]
                  ]
                ]
              ],
              [
                sym("if"),
                [
                  sym("and"),
                  [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 122888n]], 0n], 0n],
                  [sym("!="), sym("ac"), 0n],
                  [sym("u<"), sym("nsz0"), sym("ac")],
                  [sym("u<="), sym("sz"), 131072n],
                  [sym("u<="), sym("sz"), sym("ac_lim")],
                  [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 122904n]], 0n], 0n],
                  [sym("or"), [sym("=="), sym("sbm"), 0n], [sym("=="), sym("sbm"), 3n]]
                ],
                [
                  sym("progn"),
                  [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 123000n]], 0n, sym("sz")],
                  [sym("call-void"), "rt_gc_entry"],
                  [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 123000n]], 0n, 0n],
                  [
                    sym("let*"),
                    [
                      [sym("cg"), sym("i64"), [sym("hp-get")]],
                      [sym("lg"), sym("i64"), [sym("hl-get")]],
                      [sym("ng"), sym("i64"), [sym("+"), sym("cg"), sym("sz")]],
                      [sym("nsz1"), sym("i64"), [sym("tc-load"), sym("nursery-size")]],
                      [
                        sym("nlim"),
                        sym("i64"),
                        [
                          sym("if"),
                          [sym(">"), sym("adep"), 0n],
                          [sym("-"), sym("nsz1"), [sym("shr"), sym("nsz1"), 2n]],
                          [sym("shr"), sym("nsz1"), 1n]
                        ]
                      ]
                    ],
                    [
                      sym("if"),
                      [
                        sym("and"),
                        [sym("u>="), sym("ng"), sym("cg")],
                        [sym("u<="), sym("ng"), sym("lg")],
                        [sym("u<="), sym("sz"), sym("nlim")]
                      ],
                      [sym("progn"), [sym("hp-set"), sym("ng")], [sym("ret"), sym("cg")]]
                    ]
                  ]
                ]
              ],
              [
                sym("if"),
                [sym("=="), sym("sbm"), 2n],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 408n, [sym("hp-get")]]
              ],
              [
                sym("let"),
                [[sym("lp"), sym("i64"), [sym("call"), "rt_w2s_alloc_old_large", sym("sz")]]],
                [
                  sym("if"),
                  [sym("=="), sym("sbm"), 2n],
                  [
                    sym("let*"),
                    [
                      [sym("tc_p"), sym("ptr"), [sym("i64->ptr"), sym("tc")]],
                      [sym("lhp"), sym("i64"), [sym("hp-get")]],
                      [sym("lhl0"), sym("i64"), [sym("load"), sym("i64"), sym("tc_p"), 368n]],
                      [sym("lhl"), sym("i64"), [sym("if"), [sym("=="), sym("lhl0"), 0n], [sym("hl-get")], sym("lhl0")]],
                      [sym("lmlft"), sym("i64"), [sym("load"), sym("i64"), sym("tc_p"), 336n]],
                      [
                        sym("lavail"),
                        sym("i64"),
                        [sym("if"), [sym("u>="), sym("lhl"), sym("lhp")], [sym("-"), sym("lhl"), sym("lhp")], 0n]
                      ]
                    ],
                    [sym("store"), sym("i64"), sym("tc_p"), 368n, sym("lhl")],
                    [sym("store"), sym("i64"), sym("tc_p"), 408n, sym("lhp")],
                    [sym("store"), sym("i64"), sym("tc_p"), 416n, sym("lhp")],
                    [
                      sym("hl-set"),
                      [
                        sym("if"),
                        [sym("u<"), sym("lmlft"), sym("lavail")],
                        [sym("+"), sym("lhp"), sym("lmlft")],
                        sym("lhl")
                      ]
                    ]
                  ]
                ],
                [sym("ret"), sym("lp")]
              ]
            ]
          ],
          [sym("call-void"), "rt_gc_entry"],
          [
            sym("let*"),
            [
              [sym("c1"), sym("i64"), [sym("hp-get")]],
              [sym("l1"), sym("i64"), [sym("hl-get")]],
              [sym("n1"), sym("i64"), [sym("+"), sym("c1"), sym("sz")]]
            ],
            [
              sym("if"),
              [
                sym("and"),
                [sym("not"), [sym("and"), [sym("u>="), sym("n1"), sym("c1")], [sym("u<="), sym("n1"), sym("l1")]]],
                [sym("=="), [sym("call"), "rt_w1s_nursery_lift", sym("n1")], 0n]
              ],
              [
                sym("progn"),
                [sym("call-void"), "rt_gc_grow_for", sym("sz")],
                [
                  sym("let*"),
                  [
                    [sym("c2"), sym("i64"), [sym("hp-get")]],
                    [sym("l2"), sym("i64"), [sym("hl-get")]],
                    [sym("n2"), sym("i64"), [sym("+"), sym("c2"), sym("sz")]]
                  ],
                  [
                    sym("if"),
                    [sym("not"), [sym("and"), [sym("u>="), sym("n2"), sym("c2")], [sym("u<="), sym("n2"), sym("l2")]]],
                    [sym("progn"), [sym("call-void"), "rt_gc_oom"], [sym("ret"), 0n]]
                  ]
                ]
              ]
            ]
          ]
        ]
      ]
    ],
    [
      sym("let*"),
      [[sym("p"), sym("i64"), [sym("hp-get")]], [sym("np"), sym("i64"), [sym("+"), sym("p"), sym("sz")]]],
      [sym("hp-set"), sym("np")],
      [
        sym("if"),
        [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
        [
          sym("let*"),
          [
            [sym("tc_p"), sym("ptr"), [sym("i64->ptr"), sym("tc")]],
            [sym("nhl"), sym("i64"), [sym("hl-get")]],
            [sym("mlft2"), sym("i64"), [sym("load"), sym("i64"), sym("tc_p"), 336n]],
            [sym("avail2"), sym("i64"), [sym("-"), sym("nhl"), sym("np")]]
          ],
          [sym("store"), sym("i64"), sym("tc_p"), 368n, sym("nhl")],
          [sym("store"), sym("i64"), sym("tc_p"), 408n, sym("np")],
          [sym("store"), sym("i64"), sym("tc_p"), 416n, sym("np")],
          [
            sym("if"),
            [sym("u<"), sym("mlft2"), sym("avail2")],
            [sym("hl-set"), [sym("+"), sym("np"), sym("mlft2")]]
          ]
        ]
      ],
      [sym("ret"), sym("p")]
    ]
  ]]];
}

/** Part 06 of the guard routine bundle assembled by xa-air-rt-w2s-guard-routines: rt_w2s_large_old_p .. rt_w2s_rem_push_obj. */
// local
function xaAirRtW2sGuardPart06(): unknown {
  return [
    [
      sym("routine"),
      "rt_w2s_large_old_p",
      [[sym("sz"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("nsz"), sym("i64"), [sym("tc-load"), sym("nursery-size")]]],
        [
          sym("if"),
          [sym("or"), [sym("=="), sym("nsz"), 0n], [sym("=="), [sym("tc-load"), sym("nursery-start")], 0n]],
          [sym("ret"), 0n]
        ],
        [
          sym("let*"),
          [
            [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
            [
              sym("lim"),
              sym("i64"),
              [
                sym("if"),
                [
                  sym("and"),
                  [sym(">"), [sym("tc-load"), sym("arena-depth")], 0n],
                  [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 122888n]], 0n], 0n]
                ],
                [sym("-"), sym("nsz"), [sym("shr"), sym("nsz"), 2n]],
                [sym("shr"), sym("nsz"), 1n]
              ]
            ]
          ],
          [sym("if"), [sym("u<="), sym("sz"), sym("lim")], [sym("ret"), 0n]]
        ],
        [
          sym("ret"),
          [
            sym("if"),
            [sym("or"), [sym("u<"), sym("nsz"), 4194304n], [sym("u>"), sym("sz"), [sym("shl"), sym("nsz"), 2n]]],
            1n,
            0n
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w2s_alloc_old_large",
      [[sym("sz"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("p"), sym("i64"), [sym("call"), "rt_old_alloc", sym("sz")]]],
        [sym("if"), [sym("=="), sym("p"), 0n], [sym("ret"), 0n]],
        [
          sym("if"),
          [sym("=="), [sym("tc-load"), sym("non-main")], 2n],
          [sym("memset"), [sym("i64->ptr"), sym("p")], [sym("trunc"), sym("i8"), 0n], sym("sz")]
        ],
        [
          sym("store"),
          sym("i64"),
          [sym("i64->ptr"), sym("p")],
          0n,
          [sym("or"), [sym("shl"), sym("sz"), 8n], 16n]
        ],
        [sym("call-void"), "rt_w2s_rem_push_obj", sym("p")],
        [
          sym("let"),
          [[sym("ad"), sym("i64"), [sym("tc-load"), sym("arena-depth")]]],
          [
            sym("if"),
            [sym(">"), sym("ad"), 0n],
            [
              sym("let*"),
              [
                [
                  sym("ent"),
                  sym("i64"),
                  [
                    sym("+"),
                    [sym("+"), [sym("tc-load"), sym("base")], 63424n],
                    [sym("shl"), [sym("-"), sym("ad"), 1n], 5n]
                  ]
                ],
                [sym("fl"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ent")], 16n]]
              ],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ent")], 16n, [sym("or"), sym("fl"), 2n]]
            ]
          ]
        ],
        [sym("ret"), sym("p")]
      ]
    ],
    [
      sym("routine"),
      "rt_w2s_rem_push_obj",
      [[sym("obj"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("cnt"), sym("i64"), [sym("tc-load"), sym("remset-count")]],
          [sym("cap"), sym("i64"), [sym("tc-load"), sym("remset-cap")]],
          [sym("buf"), sym("i64"), [sym("tc-load"), sym("remset-buf")]]
        ],
        [
          sym("if"),
          [sym("or"), [sym("=="), sym("buf"), 0n], [sym(">="), sym("cnt"), sym("cap")]],
          [
            sym("let*"),
            [
              [
                sym("ncap"),
                sym("i64"),
                [sym("if"), [sym("<="), sym("cap"), 0n], 512n, [sym("shl"), sym("cap"), 1n]]
              ],
              [sym("nbytes"), sym("i64"), [sym("shl"), sym("ncap"), 3n]],
              [sym("m"), sym("i64"), [sym("sys"), sym("mmap"), 0n, sym("nbytes"), 3n, 34n, -1n, 0n]]
            ],
            [
              sym("if"),
              [sym("or"), [sym("<="), sym("m"), 0n], [sym("u>"), sym("m"), -4096n]],
              [sym("progn"), [sym("call-void"), "rt_gc_oom"], [sym("ret")]]
            ],
            [
              sym("if"),
              [sym("and"), [sym("!="), sym("buf"), 0n], [sym(">"), sym("cnt"), 0n]],
              [
                sym("memcpy"),
                [sym("i64->ptr"), sym("m")],
                [sym("i64->ptr"), sym("buf")],
                [sym("shl"), sym("cnt"), 3n]
              ]
            ],
            [
              sym("if"),
              [sym("and"), [sym("!="), sym("buf"), 0n], [sym(">"), sym("cap"), 0n]],
              [sym("sys-void"), sym("munmap"), sym("buf"), [sym("shl"), sym("cap"), 3n]]
            ],
            [sym("set!"), sym("buf"), sym("m")],
            [sym("tc-store"), sym("remset-buf"), sym("m")],
            [sym("tc-store"), sym("remset-cap"), sym("ncap")]
          ]
        ],
        [
          sym("storex"),
          sym("i64"),
          [sym("i64->ptr"), sym("buf")],
          sym("cnt"),
          8n,
          0n,
          [sym("or"), sym("obj"), 1n]
        ],
        [sym("tc-store"), sym("remset-count"), [sym("+"), sym("cnt"), 1n]]
      ]
    ]
  ];
}

/**
 * Returns Wave 2 Sandbox abort/unwind guards (lock cleanup, rt_fatal_str, rt_b_error),
 * fuel/stack/memory-budget traps, capability checks, and sandbox-aware rt_alloc_slow.
 */
export function xaAirRtW2sGuardRoutines(): unknown {
  return xaAirRtW2sConcat(
    [
      xaAirRtW2sGuardPart01(),
      xaAirRtW2sGuardPart02(),
      xaAirRtW2sGuardPart03(),
      xaAirRtW2sGuardPart04(),
      xaAirRtW2sGuardPart05(),
      xaAirRtW2sGuardPart06()
    ]
  );
}

/** Part 01 of the jev routine bundle assembled by xa-air-rt-w2s-jev-routines: jev_charge .. jev_memo_sync. */
// local
function xaAirRtW2sJevPart01(): unknown {
  return [
    [
      sym("routine"),
      "rt_w2s_jev_charge",
      [[sym("nbytes"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
          [
            sym("left"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 65528n]], 0n]
          ]
        ],
        [
          sym("if"),
          [sym("!="), sym("left"), 0n],
          [
            sym("if"),
            [sym("u>="), sym("nbytes"), sym("left")],
            [sym("progn"), [sym("call-void"), "rt_w2s_jev_memo_end"], [sym("call-void"), "rt_sandbox_mem_err"]],
            [
              sym("store"),
              sym("i64"),
              [sym("i64->ptr"), [sym("+"), sym("tc"), 65528n]],
              0n,
              [sym("-"), sym("left"), sym("nbytes")]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w2s_jev_depth_inc",
      null,
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
          [
            sym("d"),
            sym("i64"),
            [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 448n]], 0n], 1n]
          ]
        ],
        [
          sym("if"),
          [sym("u>"), sym("d"), 256n],
          [
            sym("progn"),
            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 448n]], 0n, 0n],
            [sym("call-void"), "rt_w2s_jev_memo_end"],
            [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2s_msg_depth"]],
            [sym("ret")]
          ]
        ],
        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 448n]], 0n, sym("d")]
      ]
    ],
    [
      sym("routine"),
      "rt_w2s_jev_depth_dec",
      null,
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
          [
            sym("d"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 448n]], 0n]
          ]
        ],
        [
          sym("if"),
          [sym(">"), sym("d"), 0n],
          [
            sym("store"),
            sym("i64"),
            [sym("i64->ptr"), [sym("+"), sym("tc"), 448n]],
            0n,
            [sym("-"), sym("d"), 1n]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w2s_jev_memo_end",
      null,
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
          [
            sym("ht"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69728n]], 0n]
          ],
          [
            sym("hbytes"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69736n]], 0n]
          ]
        ],
        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 448n]], 0n, 0n],
        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69728n]], 0n, 0n],
        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69736n]], 0n, 0n],
        [sym("store"), sym("val"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69744n]], 0n, [null]],
        [sym("if"), [sym("!="), sym("ht"), 0n], [sym("sys-void"), sym("munmap"), sym("ht"), sym("hbytes")]]
      ]
    ],
    [
      sym("routine"),
      "rt_w2s_jev_memo_sync",
      [[sym("ht"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [
            sym("ep"),
            sym("i64"),
            [sym("+"), [sym("tc-load"), sym("gc-minor-cnt")], [sym("tc-load"), sym("gc-major-cnt")]]
          ]
        ],
        [
          sym("if"),
          [sym("=="), sym("ep"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ht")], 32n]],
          [sym("ret")]
        ],
        [
          sym("let*"),
          [
            [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
            [sym("cap"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ht")], 0n]],
            [sym("vlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ht")], 16n]],
            [sym("slots"), sym("i64"), [sym("+"), sym("ht"), 48n]],
            [sym("mask"), sym("i64"), [sym("-"), sym("cap"), 1n]],
            [
              sym("vv"),
              sym("val"),
              [sym("load"), sym("val"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69744n]], 0n]
            ],
            [sym("vv_p"), sym("i64"), [sym("-"), [sym("val->i64"), sym("vv")], 5n]],
            [sym("i"), sym("i64"), 0n]
          ],
          [sym("memset"), [sym("i64->ptr"), sym("slots")], 0n, [sym("shl"), sym("cap"), 4n]],
          [
            sym("while"),
            [sym("<"), sym("i"), sym("vlen")],
            [
              sym("let*"),
              [
                [
                  sym("orig"),
                  sym("val"),
                  [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("vv_p")], [sym("shl"), sym("i"), 1n], 8n, 16n]
                ],
                [sym("ek"), sym("i64"), [sym("val->i64"), sym("orig")]],
                [sym("k"), sym("i64"), [sym("shr"), sym("ek"), 3n]],
                [
                  sym("j"),
                  sym("i64"),
                  [
                    sym("and"),
                    [sym("*"), [sym("xor"), sym("k"), [sym("shr"), sym("k"), 30n]], -7046029254386353131n],
                    sym("mask")
                  ]
                ]
              ],
              [
                sym("while"),
                [
                  sym("!="),
                  [sym("load"), sym("i64"), [sym("i64->ptr"), sym("slots")], [sym("shl"), sym("j"), 4n]],
                  0n
                ],
                [sym("set!"), sym("j"), [sym("and"), [sym("+"), sym("j"), 1n], sym("mask")]]
              ],
              [
                sym("let"),
                [[sym("off"), sym("i64"), [sym("shl"), sym("j"), 4n]]],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("slots")], sym("off"), sym("ek")],
                [
                  sym("store"),
                  sym("i64"),
                  [sym("i64->ptr"), sym("slots")],
                  [sym("+"), sym("off"), 8n],
                  [sym("+"), sym("i"), 1n]
                ]
              ]
            ],
            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
          ],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ht")], 32n, sym("ep")]
        ]
      ]
    ]
  ];
}

/** Part 02 of the jev routine bundle assembled by xa-air-rt-w2s-jev-routines: jev_memo_get, jev_memo_put. */
// local
function xaAirRtW2sJevPart02(): unknown {
  return [[
    sym("routine"),
    "rt_w2s_jev_memo_get",
    [[sym("src_val"), sym("val")]],
    sym("->"),
    [sym("val"), sym("i64")],
    [sym("attrs"), sym("noguard")],
    [
      sym("let*"),
      [
        [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
        [
          sym("ht"),
          sym("i64"),
          [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69728n]], 0n]
        ]
      ],
      [sym("if"), [sym("=="), sym("ht"), 0n], [sym("ret"), [null], 0n]],
      [sym("call-void"), "rt_w2s_jev_memo_sync", sym("ht")],
      [
        sym("let*"),
        [
          [sym("key"), sym("i64"), [sym("val->i64"), sym("src_val")]],
          [sym("cap"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ht")], 0n]],
          [sym("mask"), sym("i64"), [sym("-"), sym("cap"), 1n]],
          [sym("k"), sym("i64"), [sym("shr"), sym("key"), 3n]],
          [
            sym("idx"),
            sym("i64"),
            [
              sym("and"),
              [sym("*"), [sym("xor"), sym("k"), [sym("shr"), sym("k"), 30n]], -7046029254386353131n],
              sym("mask")
            ]
          ],
          [sym("slots"), sym("i64"), [sym("+"), sym("ht"), 48n]]
        ],
        [
          sym("while"),
          [sym("=="), 1n, 1n],
          [
            sym("let*"),
            [
              [sym("off"), sym("i64"), [sym("shl"), sym("idx"), 4n]],
              [sym("ek"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("slots")], sym("off")]]
            ],
            [sym("if"), [sym("=="), sym("ek"), 0n], [sym("ret"), [null], 0n]],
            [
              sym("if"),
              [sym("=="), sym("ek"), sym("key")],
              [
                sym("let*"),
                [
                  [
                    sym("sidx"),
                    sym("i64"),
                    [
                      sym("-"),
                      [sym("load"), sym("i64"), [sym("i64->ptr"), sym("slots")], [sym("+"), sym("off"), 8n]],
                      1n
                    ]
                  ],
                  [
                    sym("vv"),
                    sym("val"),
                    [sym("load"), sym("val"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69744n]], 0n]
                  ]
                ],
                [
                  sym("ret"),
                  [
                    sym("loadx"),
                    sym("val"),
                    [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("vv")], 5n]],
                    [sym("+"), [sym("shl"), sym("sidx"), 1n], 1n],
                    8n,
                    16n
                  ],
                  1n
                ]
              ]
            ],
            [sym("set!"), sym("idx"), [sym("and"), [sym("+"), sym("idx"), 1n], sym("mask")]]
          ]
        ],
        [sym("ret"), [null], 0n]
      ]
    ]
  ], [sym("routine"), "rt_w2s_jev_memo_put", [[sym("src_val"), sym("val")], [sym("ev_val"), sym("val")]], sym("->"), null, [sym("let*"), [
    [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
    [
      sym("ht"),
      sym("i64"),
      [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69728n]], 0n]
    ]
  ], [
    sym("if"),
    [sym("=="), sym("ht"), 0n],
    [
      sym("let"),
      [[sym("m"), sym("i64"), [sym("sys"), sym("mmap"), 0n, 4096n, 3n, 34n, -1n, 0n]]],
      [
        sym("if"),
        [sym("or"), [sym("<="), sym("m"), 0n], [sym("u>"), sym("m"), -4096n]],
        [sym("progn"), [sym("call-void"), "rt_gc_oom"], [sym("ret")]]
      ],
      [sym("store"), sym("i64"), [sym("i64->ptr"), sym("m")], 0n, 128n],
      [sym("store"), sym("i64"), [sym("i64->ptr"), sym("m")], 8n, 0n],
      [sym("store"), sym("i64"), [sym("i64->ptr"), sym("m")], 16n, 0n],
      [sym("store"), sym("i64"), [sym("i64->ptr"), sym("m")], 24n, 64n],
      [
        sym("store"),
        sym("i64"),
        [sym("i64->ptr"), sym("m")],
        32n,
        [sym("+"), [sym("tc-load"), sym("gc-minor-cnt")], [sym("tc-load"), sym("gc-major-cnt")]]
      ],
      [sym("store"), sym("i64"), [sym("i64->ptr"), sym("m")], 40n, 0n],
      [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69728n]], 0n, sym("m")],
      [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69736n]], 0n, 4096n],
      [sym("set!"), sym("ht"), sym("m")],
      [
        sym("let*"),
        [
          [sym("vp"), sym("i64"), [sym("call"), "rt_alloc", 1040n]],
          [sym("vpp"), sym("ptr"), [sym("i64->ptr"), sym("vp")]],
          [sym("i"), sym("i64"), 0n]
        ],
        [sym("store"), sym("i64"), sym("vpp"), 0n, [sym("or"), [sym("shl"), 1040n, 8n], 104n]],
        [sym("store"), sym("i64"), sym("vpp"), 8n, 128n],
        [
          sym("while"),
          [sym("<"), sym("i"), 128n],
          [sym("storex"), sym("val"), sym("vpp"), sym("i"), 8n, 16n, [null]],
          [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
        ],
        [
          sym("store"),
          sym("val"),
          [sym("i64->ptr"), [sym("+"), sym("tc"), 69744n]],
          0n,
          [sym("i64->val"), [sym("or"), sym("vp"), 5n]]
        ]
      ]
    ]
  ], [
    sym("let"),
    [
      [sym("cap"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ht")], 0n]],
      [sym("cnt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ht")], 8n]],
      [sym("vlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ht")], 16n]],
      [sym("vcap"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ht")], 24n]]
    ],
    [
      sym("if"),
      [sym(">="), sym("vlen"), sym("vcap")],
      [
        sym("let*"),
        [
          [sym("nvcap"), sym("i64"), [sym("shl"), sym("vcap"), 1n]],
          [sym("nlen"), sym("i64"), [sym("shl"), sym("nvcap"), 1n]],
          [sym("ntot"), sym("i64"), [sym("+"), 16n, [sym("shl"), sym("nvcap"), 4n]]],
          [sym("nvp"), sym("i64"), [sym("call"), "rt_alloc", sym("ntot")]],
          [sym("nvpp"), sym("ptr"), [sym("i64->ptr"), sym("nvp")]],
          [
            sym("old_vv"),
            sym("val"),
            [sym("load"), sym("val"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69744n]], 0n]
          ],
          [sym("old_p"), sym("i64"), [sym("-"), [sym("val->i64"), sym("old_vv")], 5n]],
          [sym("copy_cnt"), sym("i64"), [sym("shl"), sym("vlen"), 1n]],
          [sym("i"), sym("i64"), 0n]
        ],
        [sym("store"), sym("i64"), sym("nvpp"), 0n, [sym("or"), [sym("shl"), sym("ntot"), 8n], 104n]],
        [sym("store"), sym("i64"), sym("nvpp"), 8n, sym("nlen")],
        [
          sym("while"),
          [sym("<"), sym("i"), sym("nlen")],
          [sym("storex"), sym("val"), sym("nvpp"), sym("i"), 8n, 16n, [null]],
          [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
        ],
        [sym("set!"), sym("i"), 0n],
        [
          sym("while"),
          [sym("<"), sym("i"), sym("copy_cnt")],
          [
            sym("call-void"),
            "rt_rem_slot",
            [sym("+"), sym("nvp"), [sym("+"), 16n, [sym("shl"), sym("i"), 3n]]],
            [sym("val->i64"), [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("old_p")], sym("i"), 8n, 16n]]
          ],
          [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
        ],
        [
          sym("store"),
          sym("val"),
          [sym("i64->ptr"), [sym("+"), sym("tc"), 69744n]],
          0n,
          [sym("i64->val"), [sym("or"), sym("nvp"), 5n]]
        ],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ht")], 24n, sym("nvcap")]
      ]
    ],
    [sym("call-void"), "rt_w2s_jev_memo_sync", sym("ht")],
    [
      sym("if"),
      [sym(">="), [sym("shl"), sym("cnt"), 1n], sym("cap")],
      [
        sym("let*"),
        [
          [
            sym("old_bytes"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69736n]], 0n]
          ],
          [sym("new_bytes"), sym("i64"), [sym("shl"), sym("old_bytes"), 1n]],
          [sym("new_cap"), sym("i64"), [sym("shl"), sym("cap"), 1n]],
          [sym("nmask"), sym("i64"), [sym("-"), sym("new_cap"), 1n]],
          [sym("nht"), sym("i64"), [sym("sys"), sym("mmap"), 0n, sym("new_bytes"), 3n, 34n, -1n, 0n]]
        ],
        [
          sym("if"),
          [sym("or"), [sym("<="), sym("nht"), 0n], [sym("u>"), sym("nht"), -4096n]],
          [
            sym("progn"),
            [sym("call-void"), "rt_w2s_jev_memo_end"],
            [sym("call-void"), "rt_gc_oom"],
            [sym("ret")]
          ]
        ],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("nht")], 0n, sym("new_cap")],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("nht")], 8n, sym("cnt")],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("nht")], 16n, sym("vlen")],
        [
          sym("store"),
          sym("i64"),
          [sym("i64->ptr"), sym("nht")],
          24n,
          [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ht")], 24n]
        ],
        [
          sym("store"),
          sym("i64"),
          [sym("i64->ptr"), sym("nht")],
          32n,
          [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ht")], 32n]
        ],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("nht")], 40n, 0n],
        [
          sym("let"),
          [
            [sym("oslots"), sym("i64"), [sym("+"), sym("ht"), 48n]],
            [sym("nslots"), sym("i64"), [sym("+"), sym("nht"), 48n]],
            [sym("i"), sym("i64"), 0n]
          ],
          [
            sym("while"),
            [sym("<"), sym("i"), sym("cap")],
            [
              sym("let*"),
              [
                [sym("off"), sym("i64"), [sym("shl"), sym("i"), 4n]],
                [sym("ek"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("oslots")], sym("off")]]
              ],
              [
                sym("if"),
                [sym("!="), sym("ek"), 0n],
                [
                  sym("let*"),
                  [
                    [
                      sym("ev"),
                      sym("i64"),
                      [sym("load"), sym("i64"), [sym("i64->ptr"), sym("oslots")], [sym("+"), sym("off"), 8n]]
                    ],
                    [sym("k"), sym("i64"), [sym("shr"), sym("ek"), 3n]],
                    [
                      sym("j"),
                      sym("i64"),
                      [
                        sym("and"),
                        [sym("*"), [sym("xor"), sym("k"), [sym("shr"), sym("k"), 30n]], -7046029254386353131n],
                        sym("nmask")
                      ]
                    ]
                  ],
                  [
                    sym("while"),
                    [
                      sym("!="),
                      [sym("load"), sym("i64"), [sym("i64->ptr"), sym("nslots")], [sym("shl"), sym("j"), 4n]],
                      0n
                    ],
                    [sym("set!"), sym("j"), [sym("and"), [sym("+"), sym("j"), 1n], sym("nmask")]]
                  ],
                  [
                    sym("let"),
                    [[sym("noff"), sym("i64"), [sym("shl"), sym("j"), 4n]]],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("nslots")], sym("noff"), sym("ek")],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("nslots")], [sym("+"), sym("noff"), 8n], sym("ev")]
                  ]
                ]
              ]
            ],
            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
          ]
        ],
        [sym("sys-void"), sym("munmap"), sym("ht"), sym("old_bytes")],
        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69728n]], 0n, sym("nht")],
        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69736n]], 0n, sym("new_bytes")],
        [sym("set!"), sym("ht"), sym("nht")],
        [sym("set!"), sym("cap"), sym("new_cap")]
      ]
    ],
    [
      sym("let*"),
      [
        [sym("sk"), sym("i64"), [sym("val->i64"), sym("src_val")]],
        [sym("mask"), sym("i64"), [sym("-"), sym("cap"), 1n]],
        [sym("k"), sym("i64"), [sym("shr"), sym("sk"), 3n]],
        [
          sym("idx"),
          sym("i64"),
          [
            sym("and"),
            [sym("*"), [sym("xor"), sym("k"), [sym("shr"), sym("k"), 30n]], -7046029254386353131n],
            sym("mask")
          ]
        ],
        [sym("slots"), sym("i64"), [sym("+"), sym("ht"), 48n]],
        [
          sym("vv"),
          sym("val"),
          [sym("load"), sym("val"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69744n]], 0n]
        ],
        [sym("vp"), sym("i64"), [sym("-"), [sym("val->i64"), sym("vv")], 5n]]
      ],
      [
        sym("while"),
        [sym("=="), 1n, 1n],
        [
          sym("let*"),
          [
            [sym("off"), sym("i64"), [sym("shl"), sym("idx"), 4n]],
            [sym("ek"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("slots")], sym("off")]]
          ],
          [
            sym("if"),
            [sym("=="), sym("ek"), sym("sk")],
            [
              sym("let"),
              [
                [
                  sym("sidx"),
                  sym("i64"),
                  [
                    sym("-"),
                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("slots")], [sym("+"), sym("off"), 8n]],
                    1n
                  ]
                ]
              ],
              [
                sym("call-void"),
                "rt_rem_slot",
                [sym("+"), sym("vp"), [sym("+"), 24n, [sym("shl"), sym("sidx"), 4n]]],
                [sym("val->i64"), sym("ev_val")]
              ],
              [sym("ret")]
            ]
          ],
          [
            sym("if"),
            [sym("=="), sym("ek"), 0n],
            [
              sym("progn"),
              [
                sym("call-void"),
                "rt_rem_slot",
                [sym("+"), sym("vp"), [sym("+"), 16n, [sym("shl"), sym("vlen"), 4n]]],
                sym("sk")
              ],
              [
                sym("call-void"),
                "rt_rem_slot",
                [sym("+"), sym("vp"), [sym("+"), 24n, [sym("shl"), sym("vlen"), 4n]]],
                [sym("val->i64"), sym("ev_val")]
              ],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ht")], 16n, [sym("+"), sym("vlen"), 1n]],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("slots")], sym("off"), sym("sk")],
              [
                sym("store"),
                sym("i64"),
                [sym("i64->ptr"), sym("slots")],
                [sym("+"), sym("off"), 8n],
                [sym("+"), sym("vlen"), 1n]
              ],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ht")], 8n, [sym("+"), sym("cnt"), 1n]],
              [sym("ret")]
            ]
          ],
          [sym("set!"), sym("idx"), [sym("and"), [sym("+"), sym("idx"), 1n], sym("mask")]]
        ]
      ]
    ]
  ]]]];
}

/** Part 03 of the jev routine bundle assembled by xa-air-rt-w2s-jev-routines: jev_rawbox, jev_tagbox1, jev_map. */
// local
function xaAirRtW2sJevPart03(): unknown {
  return [
    [
      sym("routine"),
      "rt_w2s_jev_rawbox",
      [[sym("v"), sym("val")], [sym("lo"), sym("i64")], [sym("hi"), sym("i64")]],
      sym("->"),
      [sym("val")],
      [
        sym("let*"),
        [
          [sym("w"), sym("i64"), [sym("val->i64"), sym("v")]],
          [sym("tg"), sym("i64"), [sym("and"), sym("w"), 7n]],
          [sym("obj"), sym("i64"), [sym("-"), sym("w"), sym("tg")]]
        ],
        [
          sym("if"),
          [sym("or"), [sym("u<"), sym("obj"), sym("lo")], [sym("u>="), sym("obj"), sym("hi")]],
          [sym("ret"), sym("v")]
        ],
        [
          sym("let*"),
          [
            [sym("hdr"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj")], 0n]],
            [sym("totb"), sym("i64"), [sym("shr"), sym("hdr"), 8n]]
          ],
          [sym("call-void"), "rt_w2s_jev_charge", sym("totb")],
          [
            sym("let*"),
            [
              [sym("dst"), sym("i64"), [sym("call"), "rt_alloc", sym("totb")]],
              [sym("src"), sym("i64"), [sym("-"), [sym("val->i64"), sym("v")], sym("tg")]]
            ],
            [sym("memcpy"), [sym("i64->ptr"), sym("dst")], [sym("i64->ptr"), sym("src")], sym("totb")],
            [
              sym("let"),
              [[sym("res"), sym("val"), [sym("i64->val"), [sym("or"), sym("dst"), sym("tg")]]]],
              [sym("call-void"), "rt_w2s_jev_memo_put", sym("v"), sym("res")],
              [sym("ret"), sym("res")]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w2s_jev_tagbox1",
      [[sym("v"), sym("val")], [sym("lo"), sym("i64")], [sym("hi"), sym("i64")]],
      sym("->"),
      [sym("val")],
      [sym("call-void"), "rt_w2s_jev_depth_inc"],
      [
        sym("let*"),
        [
          [sym("w0"), sym("i64"), [sym("val->i64"), sym("v")]],
          [sym("obj0"), sym("i64"), [sym("-"), sym("w0"), 5n]],
          [
            sym("in_jit"),
            sym("i64"),
            [
              sym("if"),
              [sym("and"), [sym("u>="), sym("obj0"), sym("lo")], [sym("u<"), sym("obj0"), sym("hi")]],
              1n,
              0n
            ]
          ]
        ],
        [
          sym("if"),
          [sym("!="), sym("in_jit"), 0n],
          [
            sym("let*"),
            [
              [sym("hdr0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj0")], 0n]],
              [sym("totb"), sym("i64"), [sym("shr"), sym("hdr0"), 8n]]
            ],
            [sym("call-void"), "rt_w2s_jev_charge", sym("totb")],
            [
              sym("let*"),
              [
                [sym("dst"), sym("i64"), [sym("call"), "rt_alloc", sym("totb")]],
                [sym("dv"), sym("val"), [sym("i64->val"), [sym("or"), sym("dst"), 5n]]]
              ],
              [sym("memcpy"), [sym("i64->ptr"), sym("dst")], [sym("i64->ptr"), sym("obj0")], sym("totb")],
              [sym("store"), sym("val"), [sym("i64->ptr"), sym("dst")], 8n, [null]],
              [sym("call-void"), "rt_w2s_jev_memo_put", sym("v"), sym("dv")],
              [
                sym("let*"),
                [
                  [sym("f0"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("obj0")], 8n]],
                  [sym("f1"), sym("val"), [sym("call"), "rt_w2s_jev_rec", sym("f0"), sym("lo"), sym("hi")]]
                ],
                [
                  sym("call-void"),
                  "rt_rem_slot",
                  [sym("+"), [sym("-"), [sym("val->i64"), sym("dv")], 5n], 8n],
                  [sym("val->i64"), sym("f1")]
                ],
                [sym("call-void"), "rt_w2s_jev_depth_dec"],
                [sym("ret"), sym("dv")]
              ]
            ]
          ]
        ],
        [
          sym("let*"),
          [
            [sym("f0"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("obj0")], 8n]],
            [sym("f1"), sym("val"), [sym("call"), "rt_w2s_jev_rec", sym("f0"), sym("lo"), sym("hi")]],
            [sym("obj"), sym("i64"), [sym("-"), [sym("val->i64"), sym("v")], 5n]]
          ],
          [
            sym("if"),
            [
              sym("=="),
              [sym("val->i64"), sym("f1")],
              [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("obj")], 8n]]
            ],
            [
              sym("progn"),
              [sym("call-void"), "rt_w2s_jev_memo_put", sym("v"), sym("v")],
              [sym("call-void"), "rt_w2s_jev_depth_dec"],
              [sym("ret"), sym("v")]
            ]
          ],
          [
            sym("let"),
            [
              [
                sym("totb"),
                sym("i64"),
                [sym("shr"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj")], 0n], 8n]
              ]
            ],
            [sym("call-void"), "rt_w2s_jev_charge", sym("totb")],
            [
              sym("let*"),
              [
                [sym("dst"), sym("i64"), [sym("call"), "rt_alloc", sym("totb")]],
                [sym("src"), sym("i64"), [sym("-"), [sym("val->i64"), sym("v")], 5n]]
              ],
              [sym("memcpy"), [sym("i64->ptr"), sym("dst")], [sym("i64->ptr"), sym("src")], sym("totb")],
              [sym("call-void"), "rt_rem_slot", [sym("+"), sym("dst"), 8n], [sym("val->i64"), sym("f1")]],
              [
                sym("let"),
                [[sym("res"), sym("val"), [sym("i64->val"), [sym("or"), sym("dst"), 5n]]]],
                [sym("call-void"), "rt_w2s_jev_memo_put", sym("v"), sym("res")],
                [sym("call-void"), "rt_w2s_jev_depth_dec"],
                [sym("ret"), sym("res")]
              ]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w2s_jev_map",
      [[sym("v"), sym("val")], [sym("lo"), sym("i64")], [sym("hi"), sym("i64")]],
      sym("->"),
      [sym("val")],
      [sym("call-void"), "rt_w2s_jev_depth_inc"],
      [
        sym("let*"),
        [
          [sym("obj0"), sym("i64"), [sym("-"), [sym("val->i64"), sym("v")], 5n]],
          [
            sym("in_jit"),
            sym("i64"),
            [
              sym("if"),
              [sym("and"), [sym("u>="), sym("obj0"), sym("lo")], [sym("u<"), sym("obj0"), sym("hi")]],
              1n,
              0n
            ]
          ]
        ],
        [
          sym("if"),
          [sym("!="), sym("in_jit"), 0n],
          [
            sym("progn"),
            [sym("call-void"), "rt_w2s_jev_charge", 24n],
            [
              sym("let*"),
              [
                [sym("dst"), sym("i64"), [sym("call"), "rt_alloc", 24n]],
                [sym("dp"), sym("ptr"), [sym("i64->ptr"), sym("dst")]],
                [sym("dv"), sym("val"), [sym("i64->val"), [sym("or"), sym("dst"), 5n]]]
              ],
              [sym("store"), sym("i64"), sym("dp"), 0n, 6312n],
              [
                sym("store"),
                sym("i64"),
                sym("dp"),
                8n,
                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj0")], 8n]
              ],
              [sym("store"), sym("val"), sym("dp"), 16n, [null]],
              [sym("call-void"), "rt_w2s_jev_memo_put", sym("v"), sym("dv")],
              [
                sym("let*"),
                [
                  [sym("r0"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("obj0")], 16n]],
                  [sym("r1"), sym("val"), [sym("call"), "rt_w2s_jev_rec", sym("r0"), sym("lo"), sym("hi")]]
                ],
                [
                  sym("call-void"),
                  "rt_rem_slot",
                  [sym("+"), [sym("-"), [sym("val->i64"), sym("dv")], 5n], 16n],
                  [sym("val->i64"), sym("r1")]
                ],
                [sym("call-void"), "rt_w2s_jev_depth_dec"],
                [sym("ret"), sym("dv")]
              ]
            ]
          ]
        ],
        [
          sym("let*"),
          [
            [sym("r0"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("obj0")], 16n]],
            [sym("r1"), sym("val"), [sym("call"), "rt_w2s_jev_rec", sym("r0"), sym("lo"), sym("hi")]],
            [sym("obj"), sym("i64"), [sym("-"), [sym("val->i64"), sym("v")], 5n]]
          ],
          [
            sym("if"),
            [
              sym("=="),
              [sym("val->i64"), sym("r1")],
              [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("obj")], 16n]]
            ],
            [
              sym("progn"),
              [sym("call-void"), "rt_w2s_jev_memo_put", sym("v"), sym("v")],
              [sym("call-void"), "rt_w2s_jev_depth_dec"],
              [sym("ret"), sym("v")]
            ]
          ],
          [sym("call-void"), "rt_w2s_jev_charge", 24n],
          [
            sym("let*"),
            [
              [sym("dst"), sym("i64"), [sym("call"), "rt_alloc", 24n]],
              [sym("src"), sym("i64"), [sym("-"), [sym("val->i64"), sym("v")], 5n]],
              [sym("dp"), sym("ptr"), [sym("i64->ptr"), sym("dst")]]
            ],
            [sym("store"), sym("i64"), sym("dp"), 0n, 6312n],
            [
              sym("store"),
              sym("i64"),
              sym("dp"),
              8n,
              [sym("load"), sym("i64"), [sym("i64->ptr"), sym("src")], 8n]
            ],
            [sym("call-void"), "rt_rem_slot", [sym("+"), sym("dst"), 16n], [sym("val->i64"), sym("r1")]],
            [
              sym("let"),
              [[sym("res"), sym("val"), [sym("i64->val"), [sym("or"), sym("dst"), 5n]]]],
              [sym("call-void"), "rt_w2s_jev_memo_put", sym("v"), sym("res")],
              [sym("call-void"), "rt_w2s_jev_depth_dec"],
              [sym("ret"), sym("res")]
            ]
          ]
        ]
      ]
    ]
  ];
}

/** Part 04 of the jev routine bundle assembled by xa-air-rt-w2s-jev-routines: jev_hnode, jev_vec. */
// local
function xaAirRtW2sJevPart04(): unknown {
  return [
    [
      sym("routine"),
      "rt_w2s_jev_hnode",
      [[sym("v"), sym("val")], [sym("lo"), sym("i64")], [sym("hi"), sym("i64")]],
      sym("->"),
      [sym("val")],
      [sym("call-void"), "rt_w2s_jev_depth_inc"],
      [
        sym("let*"),
        [
          [sym("obj0"), sym("i64"), [sym("-"), [sym("val->i64"), sym("v")], 5n]],
          [sym("hdr0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj0")], 0n]],
          [sym("totb"), sym("i64"), [sym("shr"), sym("hdr0"), 8n]],
          [sym("nslots"), sym("i64"), [sym("shr"), [sym("-"), sym("totb"), 16n], 3n]],
          [
            sym("in_jit"),
            sym("i64"),
            [
              sym("if"),
              [sym("and"), [sym("u>="), sym("obj0"), sym("lo")], [sym("u<"), sym("obj0"), sym("hi")]],
              1n,
              0n
            ]
          ],
          [sym("dv"), sym("val"), sym("v")],
          [sym("cloned"), sym("i64"), 0n],
          [sym("k"), sym("i64"), 0n]
        ],
        [
          sym("if"),
          [sym("!="), sym("in_jit"), 0n],
          [
            sym("progn"),
            [sym("call-void"), "rt_w2s_jev_charge", sym("totb")],
            [
              sym("let*"),
              [
                [sym("dst"), sym("i64"), [sym("call"), "rt_alloc", sym("totb")]],
                [sym("obj"), sym("i64"), [sym("-"), [sym("val->i64"), sym("v")], 5n]],
                [sym("dp"), sym("ptr"), [sym("i64->ptr"), sym("dst")]],
                [sym("i"), sym("i64"), 0n]
              ],
              [
                sym("store"),
                sym("i64"),
                sym("dp"),
                0n,
                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj")], 0n]
              ],
              [
                sym("store"),
                sym("i64"),
                sym("dp"),
                8n,
                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj")], 8n]
              ],
              [
                sym("while"),
                [sym("<"), sym("i"), sym("nslots")],
                [sym("storex"), sym("val"), sym("dp"), sym("i"), 8n, 16n, [null]],
                [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
              ],
              [sym("set!"), sym("dv"), [sym("i64->val"), [sym("or"), sym("dst"), 5n]]],
              [sym("set!"), sym("cloned"), 1n],
              [sym("call-void"), "rt_w2s_jev_memo_put", sym("v"), sym("dv")]
            ]
          ]
        ],
        [
          sym("while"),
          [sym("<"), sym("k"), sym("nslots")],
          [
            sym("let*"),
            [
              [sym("src_i"), sym("i64"), [sym("-"), [sym("val->i64"), sym("v")], 5n]],
              [
                sym("ov"),
                sym("val"),
                [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("src_i")], sym("k"), 8n, 16n]
              ],
              [sym("nv"), sym("val"), [sym("call"), "rt_w2s_jev_rec", sym("ov"), sym("lo"), sym("hi")]]
            ],
            [
              sym("if"),
              [sym("=="), sym("cloned"), 0n],
              [
                sym("let"),
                [
                  [
                    sym("ov2"),
                    sym("val"),
                    [
                      sym("loadx"),
                      sym("val"),
                      [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("v")], 5n]],
                      sym("k"),
                      8n,
                      16n
                    ]
                  ]
                ],
                [
                  sym("if"),
                  [sym("!="), [sym("val->i64"), sym("nv")], [sym("val->i64"), sym("ov2")]],
                  [
                    sym("progn"),
                    [sym("call-void"), "rt_w2s_jev_charge", sym("totb")],
                    [
                      sym("let*"),
                      [
                        [sym("dst"), sym("i64"), [sym("call"), "rt_alloc", sym("totb")]],
                        [sym("src2"), sym("i64"), [sym("-"), [sym("val->i64"), sym("v")], 5n]],
                        [sym("dp"), sym("ptr"), [sym("i64->ptr"), sym("dst")]],
                        [sym("j"), sym("i64"), 0n]
                      ],
                      [
                        sym("store"),
                        sym("i64"),
                        sym("dp"),
                        0n,
                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("src2")], 0n]
                      ],
                      [
                        sym("store"),
                        sym("i64"),
                        sym("dp"),
                        8n,
                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("src2")], 8n]
                      ],
                      [
                        sym("while"),
                        [sym("<"), sym("j"), sym("nslots")],
                        [sym("storex"), sym("val"), sym("dp"), sym("j"), 8n, 16n, [null]],
                        [sym("set!"), sym("j"), [sym("+"), sym("j"), 1n]]
                      ],
                      [sym("set!"), sym("dv"), [sym("i64->val"), [sym("or"), sym("dst"), 5n]]],
                      [sym("set!"), sym("cloned"), 1n],
                      [sym("set!"), sym("j"), 0n],
                      [
                        sym("while"),
                        [sym("<"), sym("j"), sym("k")],
                        [
                          sym("let"),
                          [
                            [
                              sym("el_j"),
                              sym("val"),
                              [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("src2")], sym("j"), 8n, 16n]
                            ],
                            [sym("dst_j"), sym("i64"), [sym("-"), [sym("val->i64"), sym("dv")], 5n]]
                          ],
                          [
                            sym("call-void"),
                            "rt_rem_slot",
                            [sym("+"), sym("dst_j"), 16n, [sym("*"), sym("j"), 8n]],
                            [sym("val->i64"), sym("el_j")]
                          ]
                        ],
                        [sym("set!"), sym("j"), [sym("+"), sym("j"), 1n]]
                      ]
                    ]
                  ]
                ]
              ]
            ],
            [
              sym("if"),
              [sym("!="), sym("cloned"), 0n],
              [
                sym("let"),
                [[sym("dst_i"), sym("i64"), [sym("-"), [sym("val->i64"), sym("dv")], 5n]]],
                [
                  sym("call-void"),
                  "rt_rem_slot",
                  [sym("+"), sym("dst_i"), 16n, [sym("*"), sym("k"), 8n]],
                  [sym("val->i64"), sym("nv")]
                ]
              ]
            ]
          ],
          [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
        ],
        [
          sym("if"),
          [sym("=="), sym("in_jit"), 0n],
          [sym("call-void"), "rt_w2s_jev_memo_put", sym("v"), sym("dv")]
        ],
        [sym("call-void"), "rt_w2s_jev_depth_dec"],
        [sym("ret"), sym("dv")]
      ]
    ],
    [
      sym("routine"),
      "rt_w2s_jev_vec",
      [[sym("v"), sym("val")], [sym("lo"), sym("i64")], [sym("hi"), sym("i64")]],
      sym("->"),
      [sym("val")],
      [sym("call-void"), "rt_w2s_jev_depth_inc"],
      [
        sym("let*"),
        [
          [sym("obj0"), sym("i64"), [sym("-"), [sym("val->i64"), sym("v")], 5n]],
          [sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj0")], 8n]],
          [sym("totb"), sym("i64"), [sym("+"), 16n, [sym("*"), sym("n"), 8n]]],
          [
            sym("in_jit"),
            sym("i64"),
            [
              sym("if"),
              [sym("and"), [sym("u>="), sym("obj0"), sym("lo")], [sym("u<"), sym("obj0"), sym("hi")]],
              1n,
              0n
            ]
          ],
          [sym("dv"), sym("val"), sym("v")],
          [sym("cloned"), sym("i64"), 0n],
          [sym("k"), sym("i64"), 0n]
        ],
        [
          sym("if"),
          [sym("!="), sym("in_jit"), 0n],
          [
            sym("progn"),
            [sym("call-void"), "rt_w2s_jev_charge", sym("totb")],
            [
              sym("let*"),
              [
                [sym("dst"), sym("i64"), [sym("call"), "rt_alloc", sym("totb")]],
                [sym("dp"), sym("ptr"), [sym("i64->ptr"), sym("dst")]],
                [sym("i"), sym("i64"), 0n]
              ],
              [sym("store"), sym("i64"), sym("dp"), 0n, [sym("or"), [sym("shl"), sym("totb"), 8n], 104n]],
              [sym("store"), sym("i64"), sym("dp"), 8n, sym("n")],
              [
                sym("while"),
                [sym("<"), sym("i"), sym("n")],
                [sym("storex"), sym("val"), sym("dp"), sym("i"), 8n, 16n, [null]],
                [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
              ],
              [sym("set!"), sym("dv"), [sym("i64->val"), [sym("or"), sym("dst"), 5n]]],
              [sym("set!"), sym("cloned"), 1n],
              [sym("call-void"), "rt_w2s_jev_memo_put", sym("v"), sym("dv")]
            ]
          ]
        ],
        [
          sym("while"),
          [sym("<"), sym("k"), sym("n")],
          [
            sym("let*"),
            [
              [sym("src_i"), sym("i64"), [sym("-"), [sym("val->i64"), sym("v")], 5n]],
              [
                sym("ov"),
                sym("val"),
                [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("src_i")], sym("k"), 8n, 16n]
              ],
              [sym("nv"), sym("val"), [sym("call"), "rt_w2s_jev_rec", sym("ov"), sym("lo"), sym("hi")]]
            ],
            [
              sym("if"),
              [sym("=="), sym("cloned"), 0n],
              [
                sym("let"),
                [
                  [
                    sym("ov2"),
                    sym("val"),
                    [
                      sym("loadx"),
                      sym("val"),
                      [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("v")], 5n]],
                      sym("k"),
                      8n,
                      16n
                    ]
                  ]
                ],
                [
                  sym("if"),
                  [sym("!="), [sym("val->i64"), sym("nv")], [sym("val->i64"), sym("ov2")]],
                  [
                    sym("progn"),
                    [sym("call-void"), "rt_w2s_jev_charge", sym("totb")],
                    [
                      sym("let*"),
                      [
                        [sym("dst"), sym("i64"), [sym("call"), "rt_alloc", sym("totb")]],
                        [sym("src2"), sym("i64"), [sym("-"), [sym("val->i64"), sym("v")], 5n]],
                        [sym("dp"), sym("ptr"), [sym("i64->ptr"), sym("dst")]],
                        [sym("j"), sym("i64"), 0n]
                      ],
                      [sym("store"), sym("i64"), sym("dp"), 0n, [sym("or"), [sym("shl"), sym("totb"), 8n], 104n]],
                      [sym("store"), sym("i64"), sym("dp"), 8n, sym("n")],
                      [
                        sym("while"),
                        [sym("<"), sym("j"), sym("n")],
                        [sym("storex"), sym("val"), sym("dp"), sym("j"), 8n, 16n, [null]],
                        [sym("set!"), sym("j"), [sym("+"), sym("j"), 1n]]
                      ],
                      [sym("set!"), sym("dv"), [sym("i64->val"), [sym("or"), sym("dst"), 5n]]],
                      [sym("set!"), sym("cloned"), 1n],
                      [sym("set!"), sym("j"), 0n],
                      [
                        sym("while"),
                        [sym("<"), sym("j"), sym("k")],
                        [
                          sym("let"),
                          [
                            [
                              sym("el_j"),
                              sym("val"),
                              [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("src2")], sym("j"), 8n, 16n]
                            ],
                            [sym("dst_j"), sym("i64"), [sym("-"), [sym("val->i64"), sym("dv")], 5n]]
                          ],
                          [
                            sym("call-void"),
                            "rt_rem_slot",
                            [sym("+"), sym("dst_j"), 16n, [sym("*"), sym("j"), 8n]],
                            [sym("val->i64"), sym("el_j")]
                          ]
                        ],
                        [sym("set!"), sym("j"), [sym("+"), sym("j"), 1n]]
                      ]
                    ]
                  ]
                ]
              ]
            ],
            [
              sym("if"),
              [sym("!="), sym("cloned"), 0n],
              [
                sym("let"),
                [[sym("dst_i"), sym("i64"), [sym("-"), [sym("val->i64"), sym("dv")], 5n]]],
                [
                  sym("call-void"),
                  "rt_rem_slot",
                  [sym("+"), sym("dst_i"), 16n, [sym("*"), sym("k"), 8n]],
                  [sym("val->i64"), sym("nv")]
                ]
              ]
            ]
          ],
          [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
        ],
        [
          sym("if"),
          [sym("=="), sym("in_jit"), 0n],
          [sym("call-void"), "rt_w2s_jev_memo_put", sym("v"), sym("dv")]
        ],
        [sym("call-void"), "rt_w2s_jev_depth_dec"],
        [sym("ret"), sym("dv")]
      ]
    ]
  ];
}

/** Part 05 of the jev routine bundle assembled by xa-air-rt-w2s-jev-routines: jev_pair_mark_clean .. jev_pair. */
// local
function xaAirRtW2sJevPart05(): unknown {
  return [
    [
      sym("routine"),
      "rt_w2s_jev_pair_mark_clean",
      [[sym("v"), sym("val")], [sym("clean_cnt"), sym("i64")]],
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [[sym("p"), sym("val"), sym("v")], [sym("i"), sym("i64"), 0n]],
        [
          sym("while"),
          [sym("<"), sym("i"), sym("clean_cnt")],
          [sym("call-void"), "rt_w2s_jev_memo_put", sym("p"), sym("p")],
          [
            sym("set!"),
            sym("p"),
            [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("p")], 1n]], 16n]
          ],
          [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
        ]
      ],
      [sym("call-void"), "rt_w2s_jev_depth_dec"],
      [sym("ret"), sym("v")]
    ],
    [
      sym("routine"),
      "rt_w2s_jev_pair_copy_prefix",
      [[sym("v"), sym("val")], [sym("clean_cnt"), sym("i64")]],
      sym("->"),
      [sym("val"), sym("val")],
      [
        sym("let"),
        [
          [sym("head_res"), sym("val"), [null]],
          [sym("prev"), sym("val"), [null]],
          [sym("p"), sym("val"), sym("v")],
          [sym("i"), sym("i64"), 0n]
        ],
        [
          sym("while"),
          [sym("<"), sym("i"), sym("clean_cnt")],
          [sym("call-void"), "rt_w2s_jev_charge", 24n],
          [
            sym("let*"),
            [
              [
                sym("hd"),
                sym("val"),
                [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("p")], 1n]], 8n]
              ],
              [sym("nc"), sym("val"), [sym("call"), "rt_b_cons", sym("hd"), [null]]]
            ],
            [sym("call-void"), "rt_w2s_jev_memo_put", sym("p"), sym("nc")],
            [
              sym("set!"),
              sym("p"),
              [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("p")], 1n]], 16n]
            ],
            [
              sym("if"),
              [sym("=="), [sym("val->i64"), sym("prev")], 7n],
              [sym("set!"), sym("head_res"), sym("nc")],
              [
                sym("call-void"),
                "rt_rem_slot",
                [sym("+"), [sym("-"), [sym("val->i64"), sym("prev")], 1n], 16n],
                [sym("val->i64"), sym("nc")]
              ]
            ],
            [sym("set!"), sym("prev"), sym("nc")]
          ],
          [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
        ],
        [sym("ret"), sym("head_res"), sym("prev")]
      ]
    ],
    [
      sym("routine"),
      "rt_w2s_jev_pair_finish_prefix",
      [[sym("v"), sym("val")], [sym("clean_cnt"), sym("i64")], [sym("tail"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [[sym("head_res"), sym("val"), [null]], [sym("prev"), sym("val"), [null]]],
        [
          sym("let-mv"),
          [[sym("hp"), sym("val")], [sym("pv"), sym("val")]],
          [sym("call"), "rt_w2s_jev_pair_copy_prefix", sym("v"), sym("clean_cnt")],
          [sym("set!"), sym("head_res"), sym("hp")],
          [sym("set!"), sym("prev"), sym("pv")]
        ],
        [
          sym("if"),
          [sym("=="), [sym("val->i64"), sym("prev")], 7n],
          [sym("set!"), sym("head_res"), sym("tail")],
          [
            sym("call-void"),
            "rt_rem_slot",
            [sym("+"), [sym("-"), [sym("val->i64"), sym("prev")], 1n], 16n],
            [sym("val->i64"), sym("tail")]
          ]
        ],
        [sym("call-void"), "rt_w2s_jev_depth_dec"],
        [sym("ret"), sym("head_res")]
      ]
    ],
    [
      sym("routine"),
      "rt_w2s_jev_pair",
      [[sym("v"), sym("val")], [sym("lo"), sym("i64")], [sym("hi"), sym("i64")]],
      sym("->"),
      [sym("val")],
      [sym("call-void"), "rt_w2s_jev_depth_inc"],
      [
        sym("let"),
        [
          [sym("cur"), sym("val"), sym("v")],
          [sym("clean_cnt"), sym("i64"), 0n],
          [sym("dirty_has_eh"), sym("i64"), 0n],
          [sym("first_eh"), sym("val"), [null]]
        ],
        [
          sym("while"),
          [sym("=="), [sym("and"), [sym("val->i64"), sym("cur")], 7n], 1n],
          [
            sym("let"),
            [[sym("obj"), sym("i64"), [sym("-"), [sym("val->i64"), sym("cur")], 1n]]],
            [
              sym("if"),
              [sym("and"), [sym("u>="), sym("obj"), sym("lo")], [sym("u<"), sym("obj"), sym("hi")]],
              [sym("break")]
            ],
            [
              sym("let-mv"),
              [[sym("cached"), sym("val")], [sym("hit"), sym("i64")]],
              [sym("call"), "rt_w2s_jev_memo_get", sym("cur")],
              [
                sym("if"),
                [sym("!="), sym("hit"), 0n],
                [
                  sym("if"),
                  [sym("=="), [sym("val->i64"), sym("cached")], [sym("val->i64"), sym("cur")]],
                  [sym("tailcall"), "rt_w2s_jev_pair_mark_clean", sym("v"), sym("clean_cnt")],
                  [sym("tailcall"), "rt_w2s_jev_pair_finish_prefix", sym("v"), sym("clean_cnt"), sym("cached")]
                ]
              ]
            ],
            [
              sym("let*"),
              [
                [sym("hd"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("obj")], 8n]],
                [sym("eh"), sym("val"), [sym("call"), "rt_w2s_jev_rec", sym("hd"), sym("lo"), sym("hi")]],
                [
                  sym("hd2"),
                  sym("val"),
                  [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cur")], 1n]], 8n]
                ]
              ],
              [
                sym("if"),
                [sym("!="), [sym("val->i64"), sym("eh")], [sym("val->i64"), sym("hd2")]],
                [
                  sym("progn"),
                  [sym("set!"), sym("first_eh"), sym("eh")],
                  [sym("set!"), sym("dirty_has_eh"), 1n],
                  [sym("break")]
                ]
              ],
              [sym("set!"), sym("clean_cnt"), [sym("+"), sym("clean_cnt"), 1n]],
              [
                sym("set!"),
                sym("cur"),
                [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cur")], 1n]], 16n]
              ]
            ]
          ]
        ],
        [
          sym("if"),
          [sym("!="), [sym("and"), [sym("val->i64"), sym("cur")], 7n], 1n],
          [
            sym("let"),
            [[sym("acc"), sym("val"), [sym("call"), "rt_w2s_jev_rec", sym("cur"), sym("lo"), sym("hi")]]],
            [
              sym("if"),
              [sym("=="), [sym("val->i64"), sym("acc")], [sym("val->i64"), sym("cur")]],
              [sym("tailcall"), "rt_w2s_jev_pair_mark_clean", sym("v"), sym("clean_cnt")],
              [sym("tailcall"), "rt_w2s_jev_pair_finish_prefix", sym("v"), sym("clean_cnt"), sym("acc")]
            ]
          ]
        ],
        [
          sym("let"),
          [[sym("head_res"), sym("val"), [null]], [sym("prev"), sym("val"), [null]]],
          [
            sym("let-mv"),
            [[sym("hp"), sym("val")], [sym("pv"), sym("val")]],
            [sym("call"), "rt_w2s_jev_pair_copy_prefix", sym("v"), sym("clean_cnt")],
            [sym("set!"), sym("head_res"), sym("hp")],
            [sym("set!"), sym("prev"), sym("pv")]
          ],
          [
            sym("if"),
            [sym("!="), sym("dirty_has_eh"), 0n],
            [
              sym("progn"),
              [sym("call-void"), "rt_w2s_jev_charge", 24n],
              [
                sym("let"),
                [[sym("nc"), sym("val"), [sym("call"), "rt_b_cons", sym("first_eh"), [null]]]],
                [sym("call-void"), "rt_w2s_jev_memo_put", sym("cur"), sym("nc")],
                [
                  sym("if"),
                  [sym("=="), [sym("val->i64"), sym("prev")], 7n],
                  [sym("set!"), sym("head_res"), sym("nc")],
                  [
                    sym("call-void"),
                    "rt_rem_slot",
                    [sym("+"), [sym("-"), [sym("val->i64"), sym("prev")], 1n], 16n],
                    [sym("val->i64"), sym("nc")]
                  ]
                ],
                [sym("set!"), sym("prev"), sym("nc")],
                [
                  sym("set!"),
                  sym("cur"),
                  [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cur")], 1n]], 16n]
                ]
              ]
            ]
          ],
          [
            sym("while"),
            [sym("=="), [sym("and"), [sym("val->i64"), sym("cur")], 7n], 1n],
            [
              sym("let-mv"),
              [[sym("cached"), sym("val")], [sym("hit"), sym("i64")]],
              [sym("call"), "rt_w2s_jev_memo_get", sym("cur")],
              [
                sym("if"),
                [sym("!="), sym("hit"), 0n],
                [
                  sym("progn"),
                  [
                    sym("if"),
                    [sym("=="), [sym("val->i64"), sym("prev")], 7n],
                    [sym("set!"), sym("head_res"), sym("cached")],
                    [
                      sym("call-void"),
                      "rt_rem_slot",
                      [sym("+"), [sym("-"), [sym("val->i64"), sym("prev")], 1n], 16n],
                      [sym("val->i64"), sym("cached")]
                    ]
                  ],
                  [sym("call-void"), "rt_w2s_jev_depth_dec"],
                  [sym("ret"), sym("head_res")]
                ]
              ]
            ],
            [sym("call-void"), "rt_w2s_jev_charge", 24n],
            [
              sym("let"),
              [[sym("nc"), sym("val"), [sym("call"), "rt_b_cons", [null], [null]]]],
              [sym("call-void"), "rt_w2s_jev_memo_put", sym("cur"), sym("nc")],
              [
                sym("if"),
                [sym("=="), [sym("val->i64"), sym("prev")], 7n],
                [sym("set!"), sym("head_res"), sym("nc")],
                [
                  sym("call-void"),
                  "rt_rem_slot",
                  [sym("+"), [sym("-"), [sym("val->i64"), sym("prev")], 1n], 16n],
                  [sym("val->i64"), sym("nc")]
                ]
              ],
              [sym("set!"), sym("prev"), sym("nc")],
              [
                sym("let*"),
                [
                  [
                    sym("hd"),
                    sym("val"),
                    [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cur")], 1n]], 8n]
                  ],
                  [sym("eh"), sym("val"), [sym("call"), "rt_w2s_jev_rec", sym("hd"), sym("lo"), sym("hi")]]
                ],
                [
                  sym("call-void"),
                  "rt_rem_slot",
                  [sym("+"), [sym("-"), [sym("val->i64"), sym("nc")], 1n], 8n],
                  [sym("val->i64"), sym("eh")]
                ],
                [
                  sym("set!"),
                  sym("cur"),
                  [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cur")], 1n]], 16n]
                ]
              ]
            ]
          ],
          [
            sym("let"),
            [[sym("acc"), sym("val"), [sym("call"), "rt_w2s_jev_rec", sym("cur"), sym("lo"), sym("hi")]]],
            [
              sym("if"),
              [sym("=="), [sym("val->i64"), sym("prev")], 7n],
              [sym("set!"), sym("head_res"), sym("acc")],
              [
                sym("call-void"),
                "rt_rem_slot",
                [sym("+"), [sym("-"), [sym("val->i64"), sym("prev")], 1n], 16n],
                [sym("val->i64"), sym("acc")]
              ]
            ],
            [sym("call-void"), "rt_w2s_jev_depth_dec"],
            [sym("ret"), sym("head_res")]
          ]
        ]
      ]
    ]
  ];
}

/** Part 06 of the jev routine bundle assembled by xa-air-rt-w2s-jev-routines: jev_rec, jit_evacuate_val, cleanup_jit_chain. */
// local
function xaAirRtW2sJevPart06(): unknown {
  return [[
    sym("routine"),
    "rt_w2s_jev_rec",
    [[sym("v"), sym("val")], [sym("lo"), sym("i64")], [sym("hi"), sym("i64")]],
    sym("->"),
    [sym("val")],
    [
      sym("let*"),
      [
        [sym("w"), sym("i64"), [sym("val->i64"), sym("v")]],
        [sym("tg"), sym("i64"), [sym("and"), sym("w"), 7n]]
      ],
      [
        sym("if"),
        [sym("or"), [sym("=="), sym("tg"), 0n], [sym("=="), sym("w"), 7n]],
        [sym("ret"), sym("v")]
      ],
      [
        sym("let*"),
        [
          [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
          [
            sym("bud"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 472n]], 0n]
          ]
        ],
        [
          sym("if"),
          [sym("!="), sym("bud"), 0n],
          [
            sym("let"),
            [[sym("nb"), sym("i64"), [sym("-"), sym("bud"), 1n]]],
            [
              sym("if"),
              [sym("<="), sym("nb"), 0n],
              [sym("progn"), [sym("call-void"), "rt_w2s_jev_memo_end"], [sym("call-void"), "rt_sandbox_mem_err"]]
            ],
            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 472n]], 0n, sym("nb")]
          ]
        ]
      ],
      [
        sym("if"),
        [sym("=="), sym("tg"), 4n],
        [
          sym("progn"),
          [sym("call-void"), "rt_w2s_jev_memo_end"],
          [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2s_msg_clo_jit"]],
          [sym("ret"), [null]]
        ]
      ],
      [
        sym("let*"),
        [
          [sym("obj"), sym("i64"), [sym("-"), sym("w"), sym("tg")]],
          [
            sym("in_jit"),
            sym("i64"),
            [
              sym("if"),
              [sym("and"), [sym("u>="), sym("obj"), sym("lo")], [sym("u<"), sym("obj"), sym("hi")]],
              1n,
              0n
            ]
          ]
        ],
        [
          sym("if"),
          [sym("=="), sym("tg"), 3n],
          [
            sym("let*"),
            [
              [sym("sv"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("obj")], 8n]],
              [sym("so"), sym("i64"), [sym("-"), [sym("val->i64"), sym("sv")], 2n]]
            ],
            [
              sym("if"),
              [
                sym("or"),
                [sym("!="), sym("in_jit"), 0n],
                [sym("and"), [sym("u>="), sym("so"), sym("lo")], [sym("u<"), sym("so"), sym("hi")]]
              ],
              [
                sym("progn"),
                [
                  sym("let-mv"),
                  [[sym("cached"), sym("val")], [sym("hit"), sym("i64")]],
                  [sym("call"), "rt_w2s_jev_memo_get", sym("v")],
                  [sym("if"), [sym("!="), sym("hit"), 0n], [sym("ret"), sym("cached")]]
                ],
                [
                  sym("let*"),
                  [
                    [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("so")], 8n]],
                    [sym("chgb"), sym("i64"), [sym("+"), 32n, [sym("and"), [sym("+"), sym("slen"), 24n], -8n]]]
                  ],
                  [sym("call-void"), "rt_w2s_jev_charge", sym("chgb")],
                  [
                    sym("let"),
                    [[sym("res"), sym("val"), [sym("call"), "rt_b_string_to_symbol", sym("sv")]]],
                    [sym("call-void"), "rt_w2s_jev_memo_put", sym("v"), sym("res")],
                    [sym("ret"), sym("res")]
                  ]
                ]
              ]
            ],
            [sym("ret"), sym("v")]
          ]
        ],
        [
          sym("if"),
          [sym("=="), sym("tg"), 6n],
          [
            sym("progn"),
            [sym("if"), [sym("=="), sym("in_jit"), 0n], [sym("ret"), sym("v")]],
            [
              sym("let-mv"),
              [[sym("cached"), sym("val")], [sym("hit"), sym("i64")]],
              [sym("call"), "rt_w2s_jev_memo_get", sym("v")],
              [sym("if"), [sym("!="), sym("hit"), 0n], [sym("ret"), sym("cached")]]
            ],
            [sym("tailcall"), "rt_w2s_jev_rawbox", sym("v"), sym("lo"), sym("hi")]
          ]
        ],
        [
          sym("if"),
          [sym("=="), sym("tg"), 2n],
          [
            sym("progn"),
            [sym("if"), [sym("=="), sym("in_jit"), 0n], [sym("ret"), sym("v")]],
            [
              sym("let-mv"),
              [[sym("cached"), sym("val")], [sym("hit"), sym("i64")]],
              [sym("call"), "rt_w2s_jev_memo_get", sym("v")],
              [sym("if"), [sym("!="), sym("hit"), 0n], [sym("ret"), sym("cached")]]
            ],
            [
              sym("let*"),
              [
                [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj")], 8n]],
                [sym("chgb"), sym("i64"), [sym("and"), [sym("+"), sym("slen"), 24n], -8n]]
              ],
              [sym("call-void"), "rt_w2s_jev_charge", sym("chgb")],
              [
                sym("let"),
                [
                  [
                    sym("res"),
                    sym("val"),
                    [sym("call"), "rt_w2s_str_from_buf", [sym("+"), sym("obj"), 16n], sym("slen")]
                  ]
                ],
                [sym("call-void"), "rt_w2s_jev_memo_put", sym("v"), sym("res")],
                [sym("ret"), sym("res")]
              ]
            ]
          ]
        ],
        [
          sym("if"),
          [sym("=="), sym("tg"), 1n],
          [
            sym("progn"),
            [
              sym("let-mv"),
              [[sym("cached"), sym("val")], [sym("hit"), sym("i64")]],
              [sym("call"), "rt_w2s_jev_memo_get", sym("v")],
              [sym("if"), [sym("!="), sym("hit"), 0n], [sym("ret"), sym("cached")]]
            ],
            [sym("tailcall"), "rt_w2s_jev_pair", sym("v"), sym("lo"), sym("hi")]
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
                [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj")], 0n], 248n]
              ]
            ],
            [
              sym("if"),
              [
                sym("or"),
                [sym("=="), sym("sub"), 56n],
                [sym("=="), sym("sub"), 72n],
                [sym("=="), sym("sub"), 88n],
                [sym("=="), sym("sub"), 136n],
                [sym("=="), sym("sub"), 184n],
                [sym("=="), sym("sub"), 208n],
                [sym("=="), sym("sub"), 216n],
                [sym("=="), sym("sub"), 248n]
              ],
              [
                sym("progn"),
                [sym("if"), [sym("=="), sym("in_jit"), 0n], [sym("ret"), sym("v")]],
                [
                  sym("let-mv"),
                  [[sym("cached"), sym("val")], [sym("hit"), sym("i64")]],
                  [sym("call"), "rt_w2s_jev_memo_get", sym("v")],
                  [sym("if"), [sym("!="), sym("hit"), 0n], [sym("ret"), sym("cached")]]
                ],
                [sym("tailcall"), "rt_w2s_jev_rawbox", sym("v"), sym("lo"), sym("hi")]
              ]
            ],
            [
              sym("if"),
              [
                sym("or"),
                [sym("=="), sym("sub"), 104n],
                [sym("=="), sym("sub"), 232n],
                [sym("=="), sym("sub"), 168n],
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
                  sym("let-mv"),
                  [[sym("cached"), sym("val")], [sym("hit"), sym("i64")]],
                  [sym("call"), "rt_w2s_jev_memo_get", sym("v")],
                  [sym("if"), [sym("!="), sym("hit"), 0n], [sym("ret"), sym("cached")]]
                ],
                [
                  sym("if"),
                  [sym("=="), sym("sub"), 104n],
                  [sym("tailcall"), "rt_w2s_jev_vec", sym("v"), sym("lo"), sym("hi")]
                ],
                [
                  sym("if"),
                  [sym("=="), sym("sub"), 232n],
                  [sym("tailcall"), "rt_w2s_jev_hnode", sym("v"), sym("lo"), sym("hi")]
                ],
                [
                  sym("if"),
                  [sym("=="), sym("sub"), 168n],
                  [sym("tailcall"), "rt_w2s_jev_map", sym("v"), sym("lo"), sym("hi")]
                ],
                [sym("tailcall"), "rt_w2s_jev_tagbox1", sym("v"), sym("lo"), sym("hi")]
              ]
            ]
          ]
        ],
        [sym("ret"), sym("v")]
      ]
    ]
  ], [
    sym("routine"),
    "rt_jit_evacuate_val",
    [[sym("v"), sym("val")], [sym("lo"), sym("i64")], [sym("hi"), sym("i64")]],
    sym("->"),
    [sym("val")],
    [
      sym("if"),
      [sym("!="), [sym("call"), "rt_ext_bytes_prescan_no_host_chk", [sym("val->i64"), sym("v")]], 0n],
      [sym("ret"), [null]]
    ],
    [
      sym("let*"),
      [
        [sym("w"), sym("i64"), [sym("val->i64"), sym("v")]],
        [sym("tg"), sym("i64"), [sym("and"), sym("w"), 7n]]
      ],
      [
        sym("if"),
        [sym("or"), [sym("=="), sym("tg"), 0n], [sym("=="), sym("w"), 7n]],
        [sym("ret"), sym("v")]
      ],
      [
        sym("let"),
        [[sym("res"), sym("val"), [sym("call"), "rt_w2s_jev_rec", sym("v"), sym("lo"), sym("hi")]]],
        [sym("call-void"), "rt_w2s_jev_memo_end"],
        [sym("ret"), sym("res")]
      ]
    ]
  ], [
    sym("routine"),
    "rt_w2s_cleanup_jit_chain",
    [[sym("stop_node"), sym("i64")], [sym("kept_in"), sym("val")]],
    sym("->"),
    [sym("val")],
    [
      sym("let"),
      [[sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]], [sym("kept"), sym("val"), sym("kept_in")]],
      [
        sym("while"),
        [sym("=="), 1n, 1n],
        [
          sym("let"),
          [
            [
              sym("node"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 400n]], 0n]
            ]
          ],
          [
            sym("if"),
            [sym("or"), [sym("=="), sym("node"), 0n], [sym("=="), sym("node"), sym("stop_node")]],
            [sym("break")]
          ],
          [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 448n]], 0n, 0n],
          [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 472n]], 0n, 0n],
          [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 65528n]], 0n, 0n],
          [
            sym("set!"),
            sym("kept"),
            [sym("call"), "rt_jit_evacuate_val", sym("kept"), sym("node"), [sym("+"), sym("node"), 33554432n]]
          ],
          [
            sym("let"),
            [
              [
                sym("nxt"),
                sym("i64"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("node"), 33554424n]], 0n]
              ]
            ],
            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 400n]], 0n, sym("nxt")],
            [sym("sys-void"), sym("munmap"), sym("node"), 33554432n]
          ]
        ]
      ],
      [sym("ret"), sym("kept")]
    ]
  ]];
}

/**
 * Returns Wave 2 Sandbox JIT-result evacuation helpers (memoization, raw/tagged boxing,
 * map/hnode/vec/pair/record copying) and the JIT-unit cleanup chain walker.
 */
export function xaAirRtW2sJevRoutines(): unknown {
  return xaAirRtW2sConcat(
    [
      xaAirRtW2sJevPart01(),
      xaAirRtW2sJevPart02(),
      xaAirRtW2sJevPart03(),
      xaAirRtW2sJevPart04(),
      xaAirRtW2sJevPart05(),
      xaAirRtW2sJevPart06()
    ]
  );
}

/** Part 01 of the sb routine bundle assembled by xa-air-rt-w2s-sb-routines: sb_parse_cap_tok .. sb_parse_caps. */
// local
function xaAirRtW2sSbPart01(): unknown {
  return [
    [
      sym("routine"),
      "rt_sb_parse_cap_tok",
      [[sym("buf"), sym("i64")], [sym("n"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("p"), sym("ptr"), [sym("i64->ptr"), sym("buf")]]],
        [
          sym("if"),
          [sym("=="), sym("n"), 2n],
          [
            sym("let"),
            [
              [sym("c0"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("p"), 0n]]],
              [sym("c1"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("p"), 1n]]]
            ],
            [
              sym("if"),
              [sym("and"), [sym("=="), sym("c0"), 105n], [sym("=="), sym("c1"), 111n]],
              [sym("ret"), 1n]
            ],
            [
              sym("if"),
              [sym("and"), [sym("=="), sym("c0"), 102n], [sym("=="), sym("c1"), 115n]],
              [sym("ret"), 6n]
            ],
            [sym("ret"), 0n]
          ]
        ],
        [
          sym("if"),
          [sym("=="), sym("n"), 3n],
          [
            sym("let"),
            [
              [sym("c0"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("p"), 0n]]],
              [sym("c1"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("p"), 1n]]],
              [sym("c2"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("p"), 2n]]]
            ],
            [
              sym("if"),
              [
                sym("and"),
                [sym("=="), sym("c0"), 110n],
                [sym("=="), sym("c1"), 101n],
                [sym("=="), sym("c2"), 116n]
              ],
              [sym("ret"), 8n]
            ],
            [
              sym("if"),
              [
                sym("and"),
                [sym("=="), sym("c0"), 106n],
                [sym("=="), sym("c1"), 105n],
                [sym("=="), sym("c2"), 116n]
              ],
              [sym("ret"), 0n]
            ],
            [
              sym("if"),
              [
                sym("and"),
                [sym("=="), sym("c0"), 102n],
                [sym("=="), sym("c1"), 102n],
                [sym("=="), sym("c2"), 105n]
              ],
              [sym("ret"), 0n]
            ],
            [
              sym("if"),
              [
                sym("and"),
                [sym("=="), sym("c0"), 116n],
                [sym("=="), sym("c1"), 114n],
                [sym("=="), sym("c2"), 121n]
              ],
              [sym("ret"), 128n]
            ],
            [
              sym("if"),
              [
                sym("and"),
                [sym("=="), sym("c0"), 100n],
                [sym("=="), sym("c1"), 121n],
                [sym("=="), sym("c2"), 110n]
              ],
              [sym("ret"), 256n]
            ],
            [sym("ret"), 0n]
          ]
        ],
        [
          sym("if"),
          [sym("=="), sym("n"), 4n],
          [
            sym("if"),
            [
              sym("and"),
              [sym("=="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("p"), 0n]], 101n],
              [sym("=="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("p"), 1n]], 120n],
              [sym("=="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("p"), 2n]], 101n],
              [sym("=="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("p"), 3n]], 99n]
            ],
            [sym("ret"), 16n],
            [sym("ret"), 0n]
          ]
        ],
        [
          sym("if"),
          [sym("=="), sym("n"), 5n],
          [
            sym("progn"),
            [
              sym("if"),
              [
                sym("and"),
                [sym("=="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("p"), 0n]], 102n],
                [sym("=="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("p"), 1n]], 115n],
                [sym("=="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("p"), 2n]], 45n],
                [sym("=="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("p"), 3n]], 114n]
              ],
              [
                sym("let"),
                [[sym("c4"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("p"), 4n]]]],
                [sym("if"), [sym("=="), sym("c4"), 111n], [sym("ret"), 2n]],
                [sym("if"), [sym("=="), sym("c4"), 119n], [sym("ret"), 6n]]
              ]
            ],
            [sym("ret"), 0n]
          ]
        ],
        [
          sym("if"),
          [sym("=="), sym("n"), 6n],
          [
            sym("if"),
            [
              sym("and"),
              [sym("=="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("p"), 0n]], 97n],
              [sym("=="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("p"), 1n]], 99n],
              [sym("=="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("p"), 2n]], 116n],
              [sym("=="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("p"), 3n]], 111n],
              [sym("=="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("p"), 4n]], 114n],
              [sym("=="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("p"), 5n]], 115n]
            ],
            [sym("ret"), 32n]
          ]
        ],
        [sym("ret"), 0n]
      ]
    ],
    [
      sym("routine"),
      "rt_w2s_sb_is_all_str",
      [[sym("s"), sym("val")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("obj"), sym("i64"), [sym("-"), [sym("val->i64"), sym("s")], 2n]],
          [sym("sp"), sym("ptr"), [sym("i64->ptr"), sym("obj")]],
          [sym("slen"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), 8n]]
        ],
        [
          sym("if"),
          [
            sym("and"),
            [sym("=="), sym("slen"), 1n],
            [sym("=="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), 16n]], 42n]
          ],
          [sym("ret"), 191n]
        ],
        [
          sym("if"),
          [
            sym("and"),
            [sym("=="), sym("slen"), 3n],
            [sym("=="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), 16n]], 97n],
            [sym("=="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), 17n]], 108n],
            [sym("=="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), 18n]], 108n]
          ],
          [sym("ret"), 191n]
        ],
        [sym("ret"), 0n]
      ]
    ],
    [
      sym("routine"),
      "rt_w2s_sb_parse_str_csv",
      [[sym("s"), sym("val")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("obj"), sym("i64"), [sym("-"), [sym("val->i64"), sym("s")], 2n]],
          [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj")], 8n]],
          [sym("base_p"), sym("i64"), [sym("+"), sym("obj"), 16n]],
          [sym("i"), sym("i64"), 0n],
          [sym("mask"), sym("i64"), 0n]
        ],
        [
          sym("while"),
          [sym("<"), sym("i"), sym("slen")],
          [
            sym("let"),
            [[sym("start"), sym("i64"), sym("i")]],
            [
              sym("while"),
              [
                sym("and"),
                [sym("<"), sym("i"), sym("slen")],
                [
                  sym("!="),
                  [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("base_p")], sym("i")]],
                  44n
                ]
              ],
              [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
            ],
            [
              sym("set!"),
              sym("mask"),
              [
                sym("or"),
                sym("mask"),
                [
                  sym("call"),
                  "rt_sb_parse_cap_tok",
                  [sym("+"), sym("base_p"), sym("start")],
                  [sym("-"), sym("i"), sym("start")]
                ]
              ]
            ],
            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
          ]
        ],
        [sym("ret"), sym("mask")]
      ]
    ],
    [
      sym("routine"),
      "rt_sb_parse_caps",
      [[sym("caps"), sym("val")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("w"), sym("i64"), [sym("val->i64"), sym("caps")]],
          [sym("tg"), sym("i64"), [sym("and"), sym("w"), 7n]]
        ],
        [sym("if"), [sym("=="), sym("w"), 7n], [sym("ret"), 0n]],
        [
          sym("if"),
          [sym("or"), [sym("=="), sym("tg"), 2n], [sym("=="), sym("tg"), 3n]],
          [
            sym("let*"),
            [
              [
                sym("sv"),
                sym("val"),
                [
                  sym("if"),
                  [sym("=="), sym("tg"), 2n],
                  sym("caps"),
                  [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), sym("w"), 3n]], 8n]
                ]
              ],
              [sym("allm"), sym("i64"), [sym("call"), "rt_w2s_sb_is_all_str", sym("sv")]]
            ],
            [sym("if"), [sym("!="), sym("allm"), 0n], [sym("ret"), sym("allm")]],
            [sym("tailcall"), "rt_w2s_sb_parse_str_csv", sym("sv")]
          ]
        ],
        [sym("if"), [sym("!="), sym("tg"), 1n], [sym("ret"), 0n]],
        [
          sym("let"),
          [
            [sym("hd"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), sym("w"), 1n]], 8n]],
            [sym("tl"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), sym("w"), 1n]], 16n]]
          ],
          [
            sym("if"),
            [sym("=="), [sym("val->i64"), sym("tl")], 7n],
            [
              sym("let*"),
              [
                [sym("hw"), sym("i64"), [sym("val->i64"), sym("hd")]],
                [sym("htg"), sym("i64"), [sym("and"), sym("hw"), 7n]]
              ],
              [
                sym("if"),
                [sym("or"), [sym("=="), sym("htg"), 2n], [sym("=="), sym("htg"), 3n]],
                [
                  sym("let*"),
                  [
                    [
                      sym("sv"),
                      sym("val"),
                      [
                        sym("if"),
                        [sym("=="), sym("htg"), 2n],
                        sym("hd"),
                        [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), sym("hw"), 3n]], 8n]
                      ]
                    ],
                    [sym("allm"), sym("i64"), [sym("call"), "rt_w2s_sb_is_all_str", sym("sv")]]
                  ],
                  [sym("if"), [sym("!="), sym("allm"), 0n], [sym("ret"), sym("allm")]],
                  [
                    sym("ret"),
                    [
                      sym("call"),
                      "rt_sb_parse_cap_tok",
                      [sym("+"), [sym("-"), [sym("val->i64"), sym("sv")], 2n], 16n],
                      [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("sv")], 2n]], 8n]
                    ]
                  ]
                ]
              ],
              [sym("ret"), 0n]
            ]
          ],
          [
            sym("let"),
            [[sym("cur"), sym("val"), sym("caps")], [sym("mask"), sym("i64"), 0n]],
            [
              sym("while"),
              [sym("=="), [sym("and"), [sym("val->i64"), sym("cur")], 7n], 1n],
              [
                sym("let*"),
                [
                  [
                    sym("el"),
                    sym("val"),
                    [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cur")], 1n]], 8n]
                  ],
                  [sym("ew"), sym("i64"), [sym("val->i64"), sym("el")]],
                  [sym("etg"), sym("i64"), [sym("and"), sym("ew"), 7n]]
                ],
                [
                  sym("if"),
                  [sym("or"), [sym("=="), sym("etg"), 2n], [sym("=="), sym("etg"), 3n]],
                  [
                    sym("let"),
                    [
                      [
                        sym("sv"),
                        sym("val"),
                        [
                          sym("if"),
                          [sym("=="), sym("etg"), 2n],
                          sym("el"),
                          [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), sym("ew"), 3n]], 8n]
                        ]
                      ]
                    ],
                    [
                      sym("set!"),
                      sym("mask"),
                      [
                        sym("or"),
                        sym("mask"),
                        [
                          sym("call"),
                          "rt_sb_parse_cap_tok",
                          [sym("+"), [sym("-"), [sym("val->i64"), sym("sv")], 2n], 16n],
                          [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("sv")], 2n]], 8n]
                        ]
                      ]
                    ]
                  ]
                ]
              ],
              [
                sym("set!"),
                sym("cur"),
                [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cur")], 1n]], 16n]
              ]
            ],
            [sym("ret"), sym("mask")]
          ]
        ]
      ]
    ]
  ];
}

/** Provide the original argument validation and diagnostics in standalone ELFs with no embedded JIT compiler. */
// local
function xaAirRtW2sUnbackedJitRoutines(): unknown {
  return [
    [
      sym("routine"),
      "rt_aot_jit_call",
      [[sym("forms"), sym("val")], [sym("fn_name"), sym("val")], [sym("args"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("if"),
        [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
        [
          sym("progn"),
          [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2s_msg_sb_jitcall"]],
          [sym("ret"), [null]]
        ]
      ],
      [
        sym("if"),
        [sym("!="), [sym("and"), [sym("val->i64"), sym("fn_name")], 7n], 2n],
        [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [null]]]
      ],
      [sym("call-void"), "rt_w2s_check_no_nul", sym("fn_name")],
      [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2s_msg_nojit"]],
      [sym("ret"), [null]]
    ],
    [
      sym("routine"),
      "rt_aot_jit_cli_exec",
      [[sym("forms"), sym("val")], [sym("fn_name"), sym("i64")], [sym("args"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2s_msg_nojit"]],
      [sym("ret"), [null]]
    ],
    [
      sym("routine"),
      "rt_aot_jit_unwind",
      [[sym("msg"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [sym("ret"), sym("msg")]
    ],
    [
      sym("routine"),
      "rt_sb_unlock_locks_nopar",
      [[sym("msg"), sym("val")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
          [
            sym("locks"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 432n]], 0n]
          ]
        ],
        [
          sym("if"),
          [sym("!="), sym("locks"), 0n],
          [
            sym("progn"),
            [
              sym("if"),
              [sym("!="), [sym("and"), sym("locks"), 1n], 0n],
              [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_perm_lock"]], 0n, 0n]
            ],
            [
              sym("if"),
              [sym("!="), [sym("and"), sym("locks"), 2n], 0n],
              [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_sym_lock"]], 0n, 0n]
            ],
            [
              sym("if"),
              [sym("!="), [sym("and"), sym("locks"), 4n], 0n],
              [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_l0_lock"]], 0n, 0n]
            ],
            [
              sym("if"),
              [sym("!="), [sym("and"), sym("locks"), 8n], 0n],
              [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_l1_lock"]], 0n, 0n]
            ],
            [
              sym("if"),
              [sym("!="), [sym("and"), sym("locks"), 16n], 0n],
              [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_ux_fd_lock"]], 0n, 0n]
            ],
            [
              sym("if"),
              [sym("!="), [sym("and"), sym("locks"), 32n], 0n],
              [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_fut_lock"]], 0n, 0n]
            ],
            [
              sym("if"),
              [sym("!="), [sym("and"), sym("locks"), 64n], 0n],
              [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_peer_lock"]], 0n, 0n]
            ]
          ]
        ],
        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 432n]], 0n, 0n],
        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 440n]], 0n, 0n],
        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 448n]], 0n, 0n],
        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 456n]], 0n, 0n],
        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 464n]], 0n, 0n],
        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 472n]], 0n, 0n],
        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 496n]], 0n, 0n],
        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 504n]], 0n, 0n],
        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 63400n]], 0n, 0n],
        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 65528n]], 0n, 0n],
        [
          sym("let"),
          [
            [
              sym("jht"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69728n]], 0n]
            ],
            [
              sym("jhsz"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69736n]], 0n]
            ]
          ],
          [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69728n]], 0n, 0n],
          [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69736n]], 0n, 0n],
          [sym("store"), sym("val"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69744n]], 0n, [null]],
          [sym("if"), [sym("!="), sym("jht"), 0n], [sym("sys-void"), sym("munmap"), sym("jht"), sym("jhsz")]]
        ],
        [sym("tc-store"), sym("is-major"), 0n],
        [sym("tc-store"), sym("mv-count"), 0n],
        [
          sym("let"),
          [[sym("mv"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("tc"), 232n]]]],
          [sym("store"), sym("val"), sym("mv"), 0n, [null]],
          [sym("store"), sym("val"), sym("mv"), 8n, [null]],
          [sym("store"), sym("val"), sym("mv"), 16n, [null]],
          [sym("store"), sym("val"), sym("mv"), 24n, [null]]
        ],
        [
          sym("let"),
          [
            [
              sym("maddr"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 88n]], 0n]
            ],
            [
              sym("msz"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 312n]], 0n]
            ]
          ],
          [
            sym("if"),
            [sym("!="), sym("maddr"), 0n],
            [
              sym("progn"),
              [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 88n]], 0n, 0n],
              [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 312n]], 0n, 0n],
              [sym("sys-void"), sym("munmap"), sym("maddr"), sym("msz")]
            ]
          ]
        ],
        [
          sym("let"),
          [
            [
              sym("ebuf"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 65504n]], 0n]
            ],
            [
              sym("esz"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 65512n]], 0n]
            ]
          ],
          [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 65504n]], 0n, 0n],
          [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 65512n]], 0n, 0n],
          [sym("if"), [sym("!="), sym("ebuf"), 0n], [sym("sys-void"), sym("munmap"), sym("ebuf"), sym("esz")]]
        ],
        [
          sym("let"),
          [
            [
              sym("fdp1"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 65520n]], 0n]
            ]
          ],
          [
            sym("if"),
            [sym("!="), sym("fdp1"), 0n],
            [
              sym("progn"),
              [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 65520n]], 0n, 0n],
              [sym("sys-void"), sym("close"), [sym("-"), sym("fdp1"), 1n]]
            ]
          ]
        ]
      ]
    ]
  ];
}

/** Part 02 of the sb routine bundle assembled by xa-air-rt-w2s-sb-routines: rt_b_xa_jit_call. */
// local
function xaAirRtW2sSbPart02(): unknown {
  return [[sym("routine"), "rt_b_xa_jit_call", [[sym("forms"), sym("val")], [sym("fn_name"), sym("val")], [sym("args"), sym("val")]], sym("->"), [sym("val")], [
    sym("if"),
    [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
    [
      sym("progn"),
      [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2s_msg_sb_jitcall"]],
      [sym("ret"), [null]]
    ]
  ], [
    sym("if"),
    [sym("!="), [sym("and"), [sym("val->i64"), sym("fn_name")], 7n], 2n],
    [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [null]]]
  ], [sym("call-void"), "rt_w2s_check_no_nul", sym("fn_name")], [sym("let"), [
    [
      sym("comp_clo"),
      sym("val"),
      [
        sym("call"),
        "rt_w2s_host_export_cached",
        8n,
        [sym("+"), [sym("-"), [sym("val->i64"), [sym("data"), "rt_d_w2s_jit_comp"]], 2n], 16n]
      ]
    ]
  ], [
    sym("if"),
    [sym("=="), [sym("val->i64"), sym("comp_clo")], 0n],
    [
      sym("progn"),
      [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2s_msg_nojit"]],
      [sym("ret"), [null]]
    ]
  ], [
    sym("let*"),
    [
      [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
      [sym("sb0"), sym("i64"), [sym("tc-load"), sym("sandbox")]],
      [
        sym("saved_jrs"),
        sym("i64"),
        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 280n]], 0n]
      ],
      [
        sym("saved_jre"),
        sym("i64"),
        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 288n]], 0n]
      ],
      [
        sym("saved_exp"),
        sym("i64"),
        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 296n]], 0n]
      ],
      [
        sym("saved_ini"),
        sym("i64"),
        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 304n]], 0n]
      ],
      [
        sym("saved_480"),
        sym("i64"),
        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 480n]], 0n]
      ],
      [
        sym("saved_488"),
        sym("i64"),
        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 488n]], 0n]
      ],
      [
        sym("saved_chain"),
        sym("i64"),
        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 400n]], 0n]
      ],
      [sym("jit_buf"), sym("i64"), [sym("call"), "rt_w2s_jit_acquire"]]
    ],
    [
      sym("if"),
      [sym("<="), sym("jit_buf"), 0n],
      [
        sym("progn"),
        [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2s_msg_jit_oom"]],
        [sym("ret"), [null]]
      ]
    ],
    [
      sym("store"),
      sym("i64"),
      [sym("i64->ptr"), [sym("+"), sym("jit_buf"), 33554352n]],
      0n,
      [sym("if"), [sym("=="), sym("sb0"), 3n], 1n, 0n]
    ],
    [
      sym("store"),
      sym("i64"),
      [sym("i64->ptr"), [sym("+"), sym("jit_buf"), 33554360n]],
      0n,
      sym("saved_jrs")
    ],
    [
      sym("store"),
      sym("i64"),
      [sym("i64->ptr"), [sym("+"), sym("jit_buf"), 33554368n]],
      0n,
      sym("saved_jre")
    ],
    [
      sym("store"),
      sym("i64"),
      [sym("i64->ptr"), [sym("+"), sym("jit_buf"), 33554376n]],
      0n,
      sym("saved_exp")
    ],
    [
      sym("store"),
      sym("i64"),
      [sym("i64->ptr"), [sym("+"), sym("jit_buf"), 33554384n]],
      0n,
      sym("saved_ini")
    ],
    [
      sym("store"),
      sym("i64"),
      [sym("i64->ptr"), [sym("+"), sym("jit_buf"), 33554392n]],
      0n,
      sym("saved_480")
    ],
    [
      sym("store"),
      sym("i64"),
      [sym("i64->ptr"), [sym("+"), sym("jit_buf"), 33554400n]],
      0n,
      sym("saved_488")
    ],
    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("jit_buf"), 33554408n]], 0n, 0n],
    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("jit_buf"), 33554416n]], 0n, 0n],
    [
      sym("store"),
      sym("i64"),
      [sym("i64->ptr"), [sym("+"), sym("jit_buf"), 33554424n]],
      0n,
      sym("saved_chain")
    ],
    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 400n]], 0n, sym("jit_buf")],
    [
      sym("let*"),
      [
        [sym("symalist"), sym("val"), [sym("call"), "rt_build_jit_symalist"]],
        [
          sym("cargs"),
          sym("val"),
          [
            sym("call"),
            "rt_b_cons",
            sym("forms"),
            [
              sym("call"),
              "rt_b_cons",
              sym("symalist"),
              [sym("call"), "rt_b_cons", [sym("i64->val"), [sym("shl"), sym("jit_buf"), 3n]], [null]]
            ]
          ]
        ],
        [sym("pkg"), sym("val"), [sym("call"), "rt_apply_list", sym("comp_clo"), sym("cargs")]]
      ],
      [
        sym("let-mv"),
        [
          [sym("init_fn"), sym("i64")],
          [sym("jit_exp"), sym("i64")],
          [sym("r_start"), sym("i64")],
          [sym("r_end"), sym("i64")]
        ],
        [sym("call"), "rt_w2s_install_jit", sym("jit_buf"), sym("pkg")],
        [
          sym("if"),
          [sym("=="), sym("init_fn"), 0n],
          [
            sym("progn"),
            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 400n]], 0n, sym("saved_chain")],
            [sym("call-void"), "rt_w2s_jit_release", sym("jit_buf")],
            [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2s_msg_jit_oom"]],
            [sym("ret"), [null]]
          ]
        ],
        [
          sym("let"),
          [
            [sym("saved_ct"), sym("i64"), [sym("tc-load"), sym("catch-top")]],
            [
              sym("saved_224"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 224n]], 0n]
            ]
          ],
          [
            sym("if"),
            [sym("!="), sym("saved_ct"), 0n],
            [
              sym("let"),
              [[sym("rec"), sym("i64"), [sym("+"), sym("saved_ct"), 32n]]],
              [
                sym("if"),
                [sym("=="), sym("rec"), [sym("+"), sym("tc"), 63392n]],
                [sym("set!"), sym("rec"), [sym("+"), sym("tc"), 66624n]],
                [
                  sym("if"),
                  [sym("u>="), sym("rec"), [sym("+"), sym("tc"), 69632n]],
                  [
                    sym("progn"),
                    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 400n]], 0n, sym("saved_chain")],
                    [sym("call-void"), "rt_w2s_jit_release", sym("jit_buf")],
                    [sym("call-void"), "rt_err_catch_depth"],
                    [sym("ret"), [null]]
                  ]
                ]
              ],
              [
                sym("let"),
                [[sym("rp"), sym("ptr"), [sym("i64->ptr"), sym("rec")]]],
                [sym("store"), sym("i64"), sym("rp"), 0n, sym("saved_ct")],
                [sym("store"), sym("i64"), sym("rp"), 8n, [sym("fp-get")]],
                [sym("store"), sym("i64"), sym("rp"), 16n, [sym("ptr->i64"), [sym("alloca"), 8n]]],
                [sym("store"), sym("i64"), sym("rp"), 24n, [sym("sym-addr"), "rt_bad_ret"]],
                [sym("tc-store"), sym("catch-top"), sym("rec")]
              ]
            ]
          ],
          [
            sym("if"),
            [sym("=="), sym("saved_480"), 0n],
            [
              sym("progn"),
              [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 480n]], 0n, sym("saved_jrs")],
              [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 488n]], 0n, sym("saved_jre")]
            ]
          ],
          [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 280n]], 0n, sym("r_start")],
          [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 288n]], 0n, sym("r_end")],
          [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 296n]], 0n, sym("jit_exp")],
          [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 304n]], 0n, sym("init_fn")],
          [
            sym("let"),
            [
              [
                sym("_init_ign"),
                sym("val"),
                [sym("call-rt"), "rt_jit_invoke_tramp", sym("init_fn"), 0n, 0n, 0n, 0n, 0n, 0n]
              ]
            ],
            [
              sym("let"),
              [
                [
                  sym("fn_clo"),
                  sym("val"),
                  [
                    sym("call"),
                    "rt_find_export",
                    sym("jit_exp"),
                    [sym("+"), [sym("-"), [sym("val->i64"), sym("fn_name")], 2n], 16n]
                  ]
                ]
              ],
              [
                sym("if"),
                [sym("=="), [sym("val->i64"), sym("fn_clo")], 0n],
                [
                  sym("progn"),
                  [sym("tc-store"), sym("catch-top"), sym("saved_ct")],
                  [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 224n]], 0n, sym("saved_224")],
                  [sym("tc-store"), sym("mv-count"), 0n],
                  [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 280n]], 0n, sym("saved_jrs")],
                  [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 288n]], 0n, sym("saved_jre")],
                  [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 296n]], 0n, sym("saved_exp")],
                  [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 304n]], 0n, sym("saved_ini")],
                  [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 480n]], 0n, sym("saved_480")],
                  [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 488n]], 0n, sym("saved_488")],
                  [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 400n]], 0n, sym("saved_chain")],
                  [sym("call-void"), "rt_w2s_jit_release", sym("jit_buf")],
                  [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2s_msg_notfound"]],
                  [sym("ret"), [null]]
                ]
              ],
              [
                sym("let"),
                [[sym("raw_res"), sym("val"), [sym("call"), "rt_apply_list", sym("fn_clo"), sym("args")]]],
                [sym("tc-store"), sym("catch-top"), sym("saved_ct")],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 224n]], 0n, sym("saved_224")],
                [sym("tc-store"), sym("mv-count"), 0n],
                [
                  sym("let*"),
                  [
                    [
                      sym("ev_res"),
                      sym("val"),
                      [
                        sym("call"),
                        "rt_jit_evacuate_val",
                        sym("raw_res"),
                        sym("jit_buf"),
                        [sym("+"), sym("jit_buf"), 33554432n]
                      ]
                    ],
                    [sym("stash0"), sym("val"), [sym("tc-load"), sym("root-stash")]]
                  ],
                  [
                    sym("if"),
                    [sym("!="), [sym("val->i64"), sym("stash0")], 7n],
                    [
                      sym("tc-store"),
                      sym("root-stash"),
                      [
                        sym("call"),
                        "rt_jit_evacuate_val",
                        sym("stash0"),
                        sym("jit_buf"),
                        [sym("+"), sym("jit_buf"), 33554432n]
                      ]
                    ]
                  ],
                  [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 280n]], 0n, sym("saved_jrs")],
                  [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 288n]], 0n, sym("saved_jre")],
                  [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 296n]], 0n, sym("saved_exp")],
                  [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 304n]], 0n, sym("saved_ini")],
                  [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 480n]], 0n, sym("saved_480")],
                  [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 488n]], 0n, sym("saved_488")],
                  [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 400n]], 0n, sym("saved_chain")],
                  [sym("call-void"), "rt_w2s_jit_release", sym("jit_buf")],
                  [sym("ret"), sym("ev_res")]
                ]
              ]
            ]
          ]
        ]
      ]
    ]
  ]]]];
}

/** Part 03 of the sb routine bundle assembled by xa-air-rt-w2s-sb-routines: jit_cli_cleanup, jit_cli_exec. */
// local
function xaAirRtW2sSbPart03(): unknown {
  return [[
    sym("routine"),
    "rt_w2s_jit_cli_cleanup",
    null,
    sym("->"),
    null,
    [sym("attrs"), sym("noguard")],
    [
      sym("let*"),
      [
        [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
        [
          sym("node"),
          sym("i64"),
          [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 400n]], 0n]
        ]
      ],
      [
        sym("if"),
        [
          sym("and"),
          [sym("!="), sym("node"), 0n],
          [
            sym("=="),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("node"), 33554352n]], 0n],
            2n
          ]
        ],
        [
          sym("progn"),
          [
            sym("store"),
            sym("i64"),
            [sym("i64->ptr"), [sym("+"), sym("tc"), 280n]],
            0n,
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("node"), 33554360n]], 0n]
          ],
          [
            sym("store"),
            sym("i64"),
            [sym("i64->ptr"), [sym("+"), sym("tc"), 288n]],
            0n,
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("node"), 33554368n]], 0n]
          ],
          [
            sym("store"),
            sym("i64"),
            [sym("i64->ptr"), [sym("+"), sym("tc"), 296n]],
            0n,
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("node"), 33554376n]], 0n]
          ],
          [
            sym("store"),
            sym("i64"),
            [sym("i64->ptr"), [sym("+"), sym("tc"), 304n]],
            0n,
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("node"), 33554384n]], 0n]
          ],
          [
            sym("store"),
            sym("i64"),
            [sym("i64->ptr"), [sym("+"), sym("tc"), 480n]],
            0n,
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("node"), 33554392n]], 0n]
          ],
          [
            sym("store"),
            sym("i64"),
            [sym("i64->ptr"), [sym("+"), sym("tc"), 488n]],
            0n,
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("node"), 33554400n]], 0n]
          ],
          [
            sym("let"),
            [
              [
                sym("nxt"),
                sym("i64"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("node"), 33554424n]], 0n]
              ]
            ],
            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 400n]], 0n, sym("nxt")],
            [
              sym("if"),
              [
                sym("=="),
                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_multicore_active"]], 0n],
                0n
              ],
              [sym("sys-void"), sym("munmap"), sym("node"), 33554432n]
            ]
          ]
        ]
      ]
    ]
  ], [
    sym("routine"),
    "rt_w2s_jit_cli_exec",
    [[sym("forms"), sym("val")], [sym("call_name_cstr"), sym("i64")], [sym("call_args"), sym("val")]],
    sym("->"),
    [sym("val")],
    [
      sym("let"),
      [
        [
          sym("comp_clo"),
          sym("val"),
          [
            sym("call"),
            "rt_w2s_host_export_cached",
            8n,
            [sym("+"), [sym("-"), [sym("val->i64"), [sym("data"), "rt_d_w2s_jit_comp"]], 2n], 16n]
          ]
        ],
        [sym("dem_clo"), sym("val"), [sym("i64->val"), 0n]]
      ],
      [
        sym("if"),
        [sym("=="), [sym("val->i64"), sym("comp_clo")], 0n],
        [
          sym("progn"),
          [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2s_msg_nojit"]],
          [sym("ret"), [null]]
        ]
      ],
      [
        sym("if"),
        [sym("!="), sym("call_name_cstr"), 0n],
        [
          sym("set!"),
          sym("dem_clo"),
          [
            sym("call"),
            "rt_find_export",
            [sym("sym-addr"), "xa_exports_table"],
            [sym("+"), [sym("-"), [sym("val->i64"), [sym("data"), "rt_d_w2s_jit_dem"]], 2n], 16n]
          ]
        ]
      ],
      [
        sym("let*"),
        [
          [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
          [
            sym("saved_jrs"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 280n]], 0n]
          ],
          [
            sym("saved_jre"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 288n]], 0n]
          ],
          [
            sym("saved_exp"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 296n]], 0n]
          ],
          [
            sym("saved_ini"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 304n]], 0n]
          ],
          [
            sym("saved_480"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 480n]], 0n]
          ],
          [
            sym("saved_488"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 488n]], 0n]
          ],
          [
            sym("saved_chain"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 400n]], 0n]
          ],
          [sym("jit_buf"), sym("i64"), [sym("call"), "rt_w2s_jit_mmap"]]
        ],
        [
          sym("if"),
          [sym("<="), sym("jit_buf"), 0n],
          [
            sym("progn"),
            [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2s_msg_jit_oom"]],
            [sym("ret"), [null]]
          ]
        ],
        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("jit_buf"), 33554352n]], 0n, 2n],
        [
          sym("store"),
          sym("i64"),
          [sym("i64->ptr"), [sym("+"), sym("jit_buf"), 33554360n]],
          0n,
          sym("saved_jrs")
        ],
        [
          sym("store"),
          sym("i64"),
          [sym("i64->ptr"), [sym("+"), sym("jit_buf"), 33554368n]],
          0n,
          sym("saved_jre")
        ],
        [
          sym("store"),
          sym("i64"),
          [sym("i64->ptr"), [sym("+"), sym("jit_buf"), 33554376n]],
          0n,
          sym("saved_exp")
        ],
        [
          sym("store"),
          sym("i64"),
          [sym("i64->ptr"), [sym("+"), sym("jit_buf"), 33554384n]],
          0n,
          sym("saved_ini")
        ],
        [
          sym("store"),
          sym("i64"),
          [sym("i64->ptr"), [sym("+"), sym("jit_buf"), 33554392n]],
          0n,
          sym("saved_480")
        ],
        [
          sym("store"),
          sym("i64"),
          [sym("i64->ptr"), [sym("+"), sym("jit_buf"), 33554400n]],
          0n,
          sym("saved_488")
        ],
        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("jit_buf"), 33554408n]], 0n, 0n],
        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("jit_buf"), 33554416n]], 0n, 0n],
        [
          sym("store"),
          sym("i64"),
          [sym("i64->ptr"), [sym("+"), sym("jit_buf"), 33554424n]],
          0n,
          sym("saved_chain")
        ],
        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 400n]], 0n, sym("jit_buf")],
        [
          sym("let*"),
          [
            [sym("symalist"), sym("val"), [sym("call"), "rt_build_jit_symalist"]],
            [sym("pkg"), sym("val"), [null]]
          ],
          [
            sym("if"),
            [sym("!="), [sym("val->i64"), sym("dem_clo")], 0n],
            [
              sym("set!"),
              sym("pkg"),
              [
                sym("call"),
                "rt_apply_list",
                sym("dem_clo"),
                [
                  sym("call"),
                  "rt_b_cons",
                  sym("forms"),
                  [
                    sym("call"),
                    "rt_b_cons",
                    sym("symalist"),
                    [
                      sym("call"),
                      "rt_b_cons",
                      [sym("i64->val"), [sym("shl"), sym("jit_buf"), 3n]],
                      [sym("call"), "rt_b_cons", [sym("call"), "rt_w1s_str_from_cstr", sym("call_name_cstr")], [null]]
                    ]
                  ]
                ]
              ]
            ],
            [
              sym("set!"),
              sym("pkg"),
              [
                sym("call"),
                "rt_apply_list",
                sym("comp_clo"),
                [
                  sym("call"),
                  "rt_b_cons",
                  sym("forms"),
                  [
                    sym("call"),
                    "rt_b_cons",
                    sym("symalist"),
                    [sym("call"), "rt_b_cons", [sym("i64->val"), [sym("shl"), sym("jit_buf"), 3n]], [null]]
                  ]
                ]
              ]
            ]
          ],
          [
            sym("let-mv"),
            [
              [sym("init_fn"), sym("i64")],
              [sym("jit_exp"), sym("i64")],
              [sym("r_start"), sym("i64")],
              [sym("r_end"), sym("i64")]
            ],
            [sym("call"), "rt_w2s_install_jit", sym("jit_buf"), sym("pkg")],
            [
              sym("if"),
              [sym("=="), sym("init_fn"), 0n],
              [
                sym("progn"),
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 400n]], 0n, sym("saved_chain")],
                [sym("sys-void"), sym("munmap"), sym("jit_buf"), 33554432n],
                [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2s_msg_jit_oom"]],
                [sym("ret"), [null]]
              ]
            ],
            [
              sym("if"),
              [sym("=="), sym("saved_480"), 0n],
              [
                sym("progn"),
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 480n]], 0n, sym("saved_jrs")],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 488n]], 0n, sym("saved_jre")]
              ]
            ],
            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 280n]], 0n, sym("r_start")],
            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 288n]], 0n, sym("r_end")],
            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 296n]], 0n, sym("jit_exp")],
            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 304n]], 0n, sym("init_fn")],
            [
              sym("let"),
              [
                [
                  sym("_init_ign"),
                  sym("val"),
                  [sym("call-rt"), "rt_jit_invoke_tramp", sym("init_fn"), 0n, 0n, 0n, 0n, 0n, 0n]
                ]
              ],
              [sym("call-void"), "rt_w2s_cli_freeze", 1n],
              [
                sym("if"),
                [sym("=="), sym("call_name_cstr"), 0n],
                [sym("progn"), [sym("call-void"), "rt_w2s_jit_cli_cleanup"], [sym("ret"), [null]]]
              ],
              [
                sym("let"),
                [[sym("fn_clo"), sym("val"), [sym("call"), "rt_find_export", sym("jit_exp"), sym("call_name_cstr")]]],
                [
                  sym("if"),
                  [sym("=="), [sym("val->i64"), sym("fn_clo")], 0n],
                  [
                    sym("progn"),
                    [sym("call-void"), "rt_w2s_jit_cli_cleanup"],
                    [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2s_msg_notfound"]],
                    [sym("ret"), [null]]
                  ]
                ],
                [
                  sym("let"),
                  [[sym("raw_res"), sym("val"), [sym("call"), "rt_apply_list", sym("fn_clo"), sym("call_args")]]],
                  [sym("ret"), sym("raw_res")]
                ]
              ]
            ]
          ]
        ]
      ]
    ]
  ]];
}

/** Part 04 of the sb routine bundle assembled by xa-air-rt-w2s-sb-routines: capture_sb_stats, sb_runner. */
// local
function xaAirRtW2sSbPart04(): unknown {
  return [[
    sym("routine"),
    "rt_w2s_capture_sb_stats",
    [[sym("stats_ptr"), sym("i64")]],
    sym("->"),
    null,
    [sym("attrs"), sym("noguard")],
    [
      sym("let*"),
      [
        [sym("sp"), sym("ptr"), [sym("i64->ptr"), sym("stats_ptr")]],
        [sym("now"), sym("i64"), [sym("call"), "rt_w2s_now_ns"]],
        [sym("t0"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), 0n]],
        [sym("ns_el"), sym("i64"), [sym("-"), sym("now"), sym("t0")]]
      ],
      [sym("if"), [sym("<"), sym("ns_el"), 0n], [sym("set!"), sym("ns_el"), 0n]],
      [sym("store"), sym("i64"), sym("sp"), 40n, sym("ns_el")],
      [
        sym("if"),
        [sym("=="), [sym("load"), sym("i64"), sym("sp"), 8n], 0n],
        [
          sym("progn"),
          [sym("store"), sym("i64"), sym("sp"), 24n, 0n],
          [sym("store"), sym("i64"), sym("sp"), 32n, 0n],
          [sym("store"), sym("i64"), sym("sp"), 16n, 1n],
          [sym("ret")]
        ]
      ],
      [
        sym("let*"),
        [
          [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
          [sym("max_s"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), 56n]],
          [
            sym("rem_s"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 328n]], 0n]
          ],
          [sym("st_used"), sym("i64"), [sym("-"), sym("max_s"), sym("rem_s")]]
        ],
        [sym("if"), [sym("<"), sym("st_used"), 0n], [sym("set!"), sym("st_used"), 0n]],
        [sym("if"), [sym(">"), sym("st_used"), sym("max_s")], [sym("set!"), sym("st_used"), sym("max_s")]],
        [sym("store"), sym("i64"), sym("sp"), 24n, sym("st_used")],
        [
          sym("let"),
          [
            [sym("mem_b"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), 64n]],
            [
              sym("oom_f"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 424n]], 0n]
            ]
          ],
          [
            sym("if"),
            [sym("!="), sym("oom_f"), 0n],
            [sym("store"), sym("i64"), sym("sp"), 32n, sym("mem_b")],
            [
              sym("let*"),
              [
                [
                  sym("hwm"),
                  sym("i64"),
                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 416n]], 0n]
                ],
                [
                  sym("sbhp"),
                  sym("i64"),
                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 408n]], 0n]
                ],
                [
                  sym("rem_m"),
                  sym("i64"),
                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 336n]], 0n]
                ],
                [
                  sym("cur_used"),
                  sym("i64"),
                  [sym("if"), [sym("u>"), sym("hwm"), sym("sbhp")], [sym("-"), sym("hwm"), sym("sbhp")], 0n]
                ],
                [sym("m_used"), sym("i64"), [sym("-"), sym("mem_b"), [sym("-"), sym("rem_m"), sym("cur_used")]]]
              ],
              [sym("if"), [sym("<"), sym("m_used"), 0n], [sym("set!"), sym("m_used"), 0n]],
              [sym("if"), [sym(">"), sym("m_used"), sym("mem_b")], [sym("set!"), sym("m_used"), sym("mem_b")]],
              [sym("store"), sym("i64"), sym("sp"), 32n, sym("m_used")]
            ]
          ]
        ],
        [sym("store"), sym("i64"), sym("sp"), 16n, 1n]
      ]
    ]
  ], [sym("routine"), "rt_w2s_sb_runner", [[sym("req"), sym("val")], [sym("stats_ptr"), sym("i64")]], sym("->"), [sym("val")], [sym("let*"), [
    [sym("rp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("req")], 5n]]],
    [sym("forms"), sym("val"), [sym("load"), sym("val"), sym("rp"), 16n]],
    [sym("fn_name"), sym("val"), [sym("load"), sym("val"), sym("rp"), 24n]],
    [sym("fn_args"), sym("val"), [sym("load"), sym("val"), sym("rp"), 32n]],
    [sym("caps"), sym("val"), [sym("load"), sym("val"), sym("rp"), 40n]],
    [sym("sp"), sym("ptr"), [sym("i64->ptr"), sym("stats_ptr")]],
    [sym("want_stats"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), 48n]],
    [sym("max_steps"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), 56n]],
    [sym("mem_bytes"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), 64n]],
    [sym("caps_mask"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), 72n]],
    [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
    [
      sym("saved_chain"),
      sym("i64"),
      [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 400n]], 0n]
    ]
  ], [
    sym("if"),
    [sym("!="), sym("want_stats"), 0n],
    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("stats_ptr")], 0n, [sym("call"), "rt_w2s_now_ns"]]
  ], [
    sym("let"),
    [[sym("jit_buf"), sym("i64"), [sym("call"), "rt_w2s_jit_mmap"]]],
    [
      sym("if"),
      [sym("<="), sym("jit_buf"), 0n],
      [
        sym("progn"),
        [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2s_msg_jit_oom"]],
        [sym("ret"), [null]]
      ]
    ],
    [
      sym("store"),
      sym("i64"),
      [sym("i64->ptr"), [sym("+"), sym("jit_buf"), 33554376n]],
      0n,
      [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 296n]], 0n]
    ],
    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("jit_buf"), 33554408n]], 0n, 0n],
    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("jit_buf"), 33554416n]], 0n, 0n],
    [
      sym("store"),
      sym("i64"),
      [sym("i64->ptr"), [sym("+"), sym("jit_buf"), 33554424n]],
      0n,
      sym("saved_chain")
    ],
    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 400n]], 0n, sym("jit_buf")],
    [
      sym("let*"),
      [
        [sym("symalist"), sym("val"), [sym("call"), "rt_build_jit_symalist"]],
        [
          sym("cargs"),
          sym("val"),
          [
            sym("call"),
            "rt_b_cons",
            sym("forms"),
            [
              sym("call"),
              "rt_b_cons",
              sym("symalist"),
              [
                sym("call"),
                "rt_b_cons",
                [sym("i64->val"), [sym("shl"), sym("jit_buf"), 3n]],
                [sym("call"), "rt_b_cons", sym("caps"), [null]]
              ]
            ]
          ]
        ],
        [
          sym("comp_clo"),
          sym("val"),
          [
            sym("call"),
            "rt_w2s_host_export_cached",
            16n,
            [sym("+"), [sym("-"), [sym("val->i64"), [sym("data"), "rt_d_w2s_jit_sb"]], 2n], 16n]
          ]
        ]
      ],
      [
        sym("if"),
        [sym("=="), [sym("val->i64"), sym("comp_clo")], 0n],
        [
          sym("progn"),
          [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2s_msg_nojit"]],
          [sym("ret"), [null]]
        ]
      ],
      [
        sym("let"),
        [[sym("pkg"), sym("val"), [sym("call"), "rt_apply_list", sym("comp_clo"), sym("cargs")]]],
        [
          sym("let-mv"),
          [
            [sym("init_fn"), sym("i64")],
            [sym("jit_exp"), sym("i64")],
            [sym("r_start"), sym("i64")],
            [sym("r_end"), sym("i64")]
          ],
          [sym("call"), "rt_w2s_install_jit", sym("jit_buf"), sym("pkg")],
          [
            sym("if"),
            [sym("=="), sym("init_fn"), 0n],
            [
              sym("progn"),
              [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2s_msg_jit_oom"]],
              [sym("ret"), [null]]
            ]
          ],
          [
            sym("if"),
            [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 480n]], 0n], 0n],
            [
              sym("progn"),
              [
                sym("store"),
                sym("i64"),
                [sym("i64->ptr"), [sym("+"), sym("tc"), 480n]],
                0n,
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 280n]], 0n]
              ],
              [
                sym("store"),
                sym("i64"),
                [sym("i64->ptr"), [sym("+"), sym("tc"), 488n]],
                0n,
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 288n]], 0n]
              ]
            ]
          ],
          [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 280n]], 0n, sym("r_start")],
          [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 288n]], 0n, sym("r_end")],
          [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 296n]], 0n, sym("jit_exp")],
          [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 304n]], 0n, sym("init_fn")],
          [
            sym("let"),
            [
              [sym("cur_hp"), sym("i64"), [sym("hp-get")]],
              [sym("cur_hl"), sym("i64"), [sym("call"), "rt_w1s_nursery_unsoft"]]
            ],
            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 328n]], 0n, sym("max_steps")],
            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 336n]], 0n, sym("mem_bytes")],
            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 368n]], 0n, sym("cur_hl")],
            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 408n]], 0n, sym("cur_hp")],
            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 416n]], 0n, sym("cur_hp")],
            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 424n]], 0n, 0n],
            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 496n]], 0n, sym("caps_mask")],
            [
              sym("if"),
              [sym("u<"), sym("mem_bytes"), [sym("-"), sym("cur_hl"), sym("cur_hp")]],
              [sym("hl-set"), [sym("+"), sym("cur_hp"), sym("mem_bytes")]]
            ]
          ],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("stats_ptr")], 8n, 1n],
          [
            sym("if"),
            [sym("!="), sym("want_stats"), 0n],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("stats_ptr")], 0n, [sym("call"), "rt_w2s_now_ns"]]
          ],
          [sym("tc-store"), sym("sandbox"), 2n],
          [
            sym("let"),
            [
              [
                sym("_init_ign"),
                sym("val"),
                [sym("call-rt"), "rt_jit_invoke_tramp", sym("init_fn"), 0n, 0n, 0n, 0n, 0n, 0n]
              ]
            ],
            [
              sym("let"),
              [
                [
                  sym("fn_clo"),
                  sym("val"),
                  [
                    sym("call"),
                    "rt_find_export",
                    sym("jit_exp"),
                    [sym("+"), [sym("-"), [sym("val->i64"), sym("fn_name")], 2n], 16n]
                  ]
                ]
              ],
              [
                sym("if"),
                [sym("=="), [sym("val->i64"), sym("fn_clo")], 0n],
                [
                  sym("progn"),
                  [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2s_msg_notfound"]],
                  [sym("ret"), [null]]
                ]
              ],
              [
                sym("let"),
                [[sym("raw_res"), sym("val"), [sym("call"), "rt_apply_list", sym("fn_clo"), sym("fn_args")]]],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 416n]], 0n, [sym("hp-get")]],
                [sym("hl-set"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 368n]], 0n]],
                [sym("tc-store"), sym("caps-mask"), 0n],
                [sym("tc-store"), sym("sandbox"), 1n],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("stats_ptr")], 16n, 0n],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 448n]], 0n, 0n],
                [
                  sym("let*"),
                  [
                    [sym("bud0"), sym("i64"), [sym("shr"), sym("mem_bytes"), 3n]],
                    [sym("bud1"), sym("i64"), [sym("if"), [sym("u<"), sym("bud0"), 65536n], 65536n, sym("bud0")]],
                    [sym("bud2"), sym("i64"), [sym("if"), [sym("u>"), sym("bud1"), 4194304n], 4194304n, sym("bud1")]]
                  ],
                  [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 472n]], 0n, sym("bud2")]
                ],
                [
                  sym("let"),
                  [
                    [
                      sym("cap_b"),
                      sym("i64"),
                      [sym("if"), [sym("u<"), sym("mem_bytes"), 16777216n], sym("mem_bytes"), 16777216n]
                    ]
                  ],
                  [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), [sym("+"), sym("tc"), 65528n]],
                    0n,
                    [sym("+"), sym("cap_b"), 1n]
                  ]
                ],
                [
                  sym("let"),
                  [
                    [
                      sym("ev_res"),
                      sym("val"),
                      [
                        sym("call"),
                        "rt_jit_evacuate_val",
                        sym("raw_res"),
                        sym("jit_buf"),
                        [sym("+"), sym("jit_buf"), 33554432n]
                      ]
                    ]
                  ],
                  [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 472n]], 0n, 0n],
                  [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 65528n]], 0n, 0n],
                  [
                    sym("if"),
                    [sym("!="), sym("want_stats"), 0n],
                    [sym("call-void"), "rt_w2s_capture_sb_stats", sym("stats_ptr")]
                  ],
                  [sym("ret"), sym("ev_res")]
                ]
              ]
            ]
          ]
        ]
      ]
    ]
  ]]]];
}

/** Part 05 of the sb routine bundle assembled by xa-air-rt-w2s-sb-routines: sb_early_err, sb_common, b_xa_jit_sandbox, b_xa_jit_sandbox_stats. */
// local
function xaAirRtW2sSbPart05(): unknown {
  return [[
    sym("routine"),
    "rt_w2s_sb_early_err",
    [[sym("msg"), sym("val")], [sym("want_stats"), sym("i64")], [sym("t0"), sym("i64")]],
    sym("->"),
    [sym("val")],
    [
      sym("let"),
      [
        [
          sym("esym"),
          sym("val"),
          [
            sym("call"),
            "rt_intern_buf",
            [sym("+"), [sym("-"), [sym("val->i64"), [sym("data"), "rt_d_w2s_err"]], 2n], 16n],
            3n
          ]
        ]
      ],
      [
        sym("if"),
        [sym("=="), sym("want_stats"), 0n],
        [sym("tailcall"), "rt_w2s_iso_mk_pair", sym("esym"), sym("msg")]
      ],
      [
        sym("let*"),
        [
          [sym("el0"), sym("i64"), [sym("-"), [sym("call"), "rt_w2s_now_ns"], sym("t0")]],
          [sym("el"), sym("i64"), [sym("if"), [sym("<"), sym("el0"), 0n], 0n, sym("el0")]],
          [sym("nv"), sym("val"), [sym("call-rt"), "rt_u64_to_val", sym("el")]],
          [sym("vp"), sym("i64"), [sym("call"), "rt_alloc", 56n]],
          [sym("vpp"), sym("ptr"), [sym("i64->ptr"), sym("vp")]]
        ],
        [sym("store"), sym("i64"), sym("vpp"), 0n, 14440n],
        [sym("store"), sym("i64"), sym("vpp"), 8n, 5n],
        [sym("storex"), sym("val"), sym("vpp"), 0n, 8n, 16n, sym("esym")],
        [sym("storex"), sym("val"), sym("vpp"), 1n, 8n, 16n, sym("msg")],
        [sym("storex"), sym("val"), sym("vpp"), 2n, 8n, 16n, [sym("i64->val"), 0n]],
        [sym("storex"), sym("val"), sym("vpp"), 3n, 8n, 16n, [sym("i64->val"), 0n]],
        [sym("storex"), sym("val"), sym("vpp"), 4n, 8n, 16n, sym("nv")],
        [sym("ret"), [sym("i64->val"), [sym("or"), sym("vp"), 5n]]]
      ]
    ]
  ], [sym("routine"), "rt_w2s_sb_common", [[sym("argc"), sym("i64")], [sym("argv"), sym("ptr")], [sym("want_stats"), sym("i64")]], sym("->"), [sym("val")], [
    sym("if"),
    [sym("!="), sym("argc"), 6n],
    [
      sym("progn"),
      [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2s_msg_sb_arity"]],
      [sym("ret"), [null]]
    ]
  ], [
    sym("if"),
    [sym("!="), [sym("tc-load"), sym("sandbox")], 0n],
    [
      sym("progn"),
      [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2s_msg_sb_nested"]],
      [sym("ret"), [null]]
    ]
  ], [
    sym("let*"),
    [
      [sym("av"), sym("i64"), [sym("ptr->i64"), sym("argv")]],
      [
        sym("t0"),
        sym("i64"),
        [sym("if"), [sym("!="), sym("want_stats"), 0n], [sym("call"), "rt_w2s_now_ns"], 0n]
      ],
      [sym("forms"), sym("val"), [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("av")], 0n, 8n, 0n]],
      [sym("fn_name"), sym("val"), [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("av")], 1n, 8n, 0n]],
      [sym("fn_args"), sym("val"), [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("av")], 2n, 8n, 0n]],
      [sym("caps"), sym("val"), [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("av")], 3n, 8n, 0n]],
      [sym("mem_v"), sym("val"), [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("av")], 4n, 8n, 0n]],
      [sym("steps_v"), sym("val"), [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("av")], 5n, 8n, 0n]],
      [sym("mw"), sym("i64"), [sym("val->i64"), sym("mem_v")]],
      [sym("sw"), sym("i64"), [sym("val->i64"), sym("steps_v")]]
    ],
    [
      sym("if"),
      [sym("!="), [sym("and"), sym("mw"), 7n], 0n],
      [
        sym("ret"),
        [
          sym("call"),
          "rt_w2s_sb_early_err",
          [sym("data"), "rt_d_msg_not_num"],
          sym("want_stats"),
          sym("t0")
        ]
      ]
    ],
    [
      sym("if"),
      [sym("<="), sym("mw"), 0n],
      [
        sym("ret"),
        [
          sym("call"),
          "rt_w2s_sb_early_err",
          [sym("data"), "rt_d_w2s_msg_sb_lim"],
          sym("want_stats"),
          sym("t0")
        ]
      ]
    ],
    [
      sym("if"),
      [sym("!="), [sym("and"), sym("sw"), 7n], 0n],
      [
        sym("ret"),
        [
          sym("call"),
          "rt_w2s_sb_early_err",
          [sym("data"), "rt_d_msg_not_num"],
          sym("want_stats"),
          sym("t0")
        ]
      ]
    ],
    [
      sym("if"),
      [sym("<="), sym("sw"), 0n],
      [
        sym("ret"),
        [
          sym("call"),
          "rt_w2s_sb_early_err",
          [sym("data"), "rt_d_w2s_msg_sb_lim"],
          sym("want_stats"),
          sym("t0")
        ]
      ]
    ],
    [
      sym("if"),
      [sym("!="), [sym("and"), [sym("val->i64"), sym("fn_name")], 7n], 2n],
      [
        sym("ret"),
        [
          sym("call"),
          "rt_w2s_sb_early_err",
          [sym("data"), "rt_d_msg_not_str"],
          sym("want_stats"),
          sym("t0")
        ]
      ]
    ],
    [
      sym("if"),
      [sym("!="), [sym("call"), "rt_w2s_str_has_nul", sym("fn_name")], 0n],
      [
        sym("ret"),
        [sym("call"), "rt_w2s_sb_early_err", [sym("data"), "rt_d_w1s_io"], sym("want_stats"), sym("t0")]
      ]
    ],
    [
      sym("let"),
      [
        [sym("mem_b0"), sym("i64"), [sym("sar"), sym("mw"), 3n]],
        [sym("steps0"), sym("i64"), [sym("sar"), sym("sw"), 3n]]
      ],
      [
        sym("let*"),
        [
          [
            sym("mem_bytes"),
            sym("i64"),
            [sym("if"), [sym(">"), sym("mem_b0"), 67108864n], 67108864n, sym("mem_b0")]
          ],
          [
            sym("max_steps"),
            sym("i64"),
            [sym("if"), [sym(">"), sym("steps0"), 1000000000n], 1000000000n, sym("steps0")]
          ],
          [sym("caps_mask"), sym("i64"), [sym("call"), "rt_sb_parse_caps", sym("caps")]],
          [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
          [
            sym("saved_jrs"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 280n]], 0n]
          ],
          [
            sym("saved_jre"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 288n]], 0n]
          ],
          [
            sym("saved_exp"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 296n]], 0n]
          ],
          [
            sym("saved_ini"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 304n]], 0n]
          ],
          [
            sym("saved_480"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 480n]], 0n]
          ],
          [
            sym("saved_488"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 488n]], 0n]
          ],
          [
            sym("saved_chain"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 400n]], 0n]
          ],
          [sym("saved_stash"), sym("val"), [sym("tc-load"), sym("root-stash")]],
          [sym("stats_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 96n]]],
          [sym("sb_stk"), sym("i64"), [sym("sys"), sym("mmap"), 0n, 16777216n, 3n, 16418n, -1n, 0n]]
        ],
        [
          sym("if"),
          [sym("or"), [sym("<="), sym("sb_stk"), 0n], [sym("u>"), sym("sb_stk"), -4096n]],
          [
            sym("progn"),
            [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2s_msg_jit_oom"]],
            [sym("ret"), [null]]
          ]
        ],
        [
          sym("if"),
          [sym("<"), [sym("sys"), sym("mprotect"), sym("sb_stk"), 65536n, 0n], 0n],
          [
            sym("progn"),
            [sym("sys-void"), sym("munmap"), sym("sb_stk"), 16777216n],
            [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2s_msg_jit_oom"]],
            [sym("ret"), [null]]
          ]
        ],
        [sym("tc-store"), sym("root-stash"), [null]],
        [sym("tc-store"), sym("sb-stack-limit"), [sym("+"), sym("sb_stk"), 131072n]],
        [sym("memset"), [sym("i64->ptr"), sym("stats_i")], 0n, 96n],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("stats_i")], 48n, sym("want_stats")],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("stats_i")], 56n, sym("max_steps")],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("stats_i")], 64n, sym("mem_bytes")],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("stats_i")], 72n, sym("caps_mask")],
        [
          sym("let*"),
          [
            [sym("req_p"), sym("i64"), [sym("call"), "rt_alloc", 48n]],
            [sym("req_pp"), sym("ptr"), [sym("i64->ptr"), sym("req_p")]]
          ],
          [sym("store"), sym("i64"), sym("req_pp"), 0n, 12392n],
          [sym("store"), sym("i64"), sym("req_pp"), 8n, 4n],
          [sym("storex"), sym("val"), sym("req_pp"), 0n, 8n, 16n, sym("forms")],
          [sym("storex"), sym("val"), sym("req_pp"), 1n, 8n, 16n, sym("fn_name")],
          [sym("storex"), sym("val"), sym("req_pp"), 2n, 8n, 16n, sym("fn_args")],
          [sym("storex"), sym("val"), sym("req_pp"), 3n, 8n, 16n, sym("caps")],
          [
            sym("let*"),
            [
              [sym("req"), sym("val"), [sym("i64->val"), [sym("or"), sym("req_p"), 5n]]],
              [sym("rav"), sym("ptr"), [sym("alloca"), 16n]]
            ],
            [sym("store"), sym("val"), sym("rav"), 0n, sym("req")],
            [sym("store"), sym("i64"), sym("rav"), 8n, sym("stats_i")],
            [
              sym("let"),
              [
                [
                  sym("res_pair"),
                  sym("val"),
                  [
                    sym("call-rt"),
                    "rt_jit_invoke_tramp",
                    [sym("sym-addr"), "rt_w2s_sb_runner"],
                    2n,
                    [sym("ptr->i64"), sym("rav")],
                    1n,
                    sym("max_steps"),
                    sym("mem_bytes"),
                    sym("caps_mask")
                  ]
                ]
              ],
              [sym("tc-store"), sym("sb-stack-limit"), 0n],
              [sym("sys-void"), sym("munmap"), sym("sb_stk"), 16777216n],
              [
                sym("if"),
                [
                  sym("and"),
                  [sym("!="), sym("want_stats"), 0n],
                  [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("stats_i")], 16n], 0n]
                ],
                [sym("call-void"), "rt_w2s_capture_sb_stats", sym("stats_i")]
              ],
              [
                sym("let*"),
                [
                  [sym("rp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("res_pair")], 5n]]],
                  [sym("tag_s"), sym("val"), [sym("load"), sym("val"), sym("rp"), 16n]],
                  [sym("payload"), sym("val"), [sym("load"), sym("val"), sym("rp"), 24n]],
                  [
                    sym("ev_pl"),
                    sym("val"),
                    [sym("call"), "rt_w2s_cleanup_jit_chain", sym("saved_chain"), sym("payload")]
                  ]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 280n]], 0n, sym("saved_jrs")],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 288n]], 0n, sym("saved_jre")],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 296n]], 0n, sym("saved_exp")],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 304n]], 0n, sym("saved_ini")],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 480n]], 0n, sym("saved_480")],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 488n]], 0n, sym("saved_488")],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 400n]], 0n, sym("saved_chain")],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 424n]], 0n, 0n],
                [sym("tc-store"), sym("root-stash"), sym("saved_stash")],
                [
                  sym("if"),
                  [sym("=="), sym("want_stats"), 0n],
                  [sym("tailcall"), "rt_w2s_iso_mk_pair", sym("tag_s"), sym("ev_pl")]
                ],
                [
                  sym("let*"),
                  [
                    [
                      sym("sv"),
                      sym("val"),
                      [sym("call-rt"), "rt_u64_to_val", [sym("load"), sym("i64"), [sym("i64->ptr"), sym("stats_i")], 24n]]
                    ],
                    [
                      sym("mv"),
                      sym("val"),
                      [sym("call-rt"), "rt_u64_to_val", [sym("load"), sym("i64"), [sym("i64->ptr"), sym("stats_i")], 32n]]
                    ],
                    [
                      sym("nv"),
                      sym("val"),
                      [sym("call-rt"), "rt_u64_to_val", [sym("load"), sym("i64"), [sym("i64->ptr"), sym("stats_i")], 40n]]
                    ],
                    [sym("vp"), sym("i64"), [sym("call"), "rt_alloc", 56n]],
                    [sym("vpp"), sym("ptr"), [sym("i64->ptr"), sym("vp")]]
                  ],
                  [sym("store"), sym("i64"), sym("vpp"), 0n, 14440n],
                  [sym("store"), sym("i64"), sym("vpp"), 8n, 5n],
                  [sym("storex"), sym("val"), sym("vpp"), 0n, 8n, 16n, sym("tag_s")],
                  [sym("storex"), sym("val"), sym("vpp"), 1n, 8n, 16n, sym("ev_pl")],
                  [sym("storex"), sym("val"), sym("vpp"), 2n, 8n, 16n, sym("sv")],
                  [sym("storex"), sym("val"), sym("vpp"), 3n, 8n, 16n, sym("mv")],
                  [sym("storex"), sym("val"), sym("vpp"), 4n, 8n, 16n, sym("nv")],
                  [sym("ret"), [sym("i64->val"), [sym("or"), sym("vp"), 5n]]]
                ]
              ]
            ]
          ]
        ]
      ]
    ]
  ]], [
    sym("routine"),
    "rt_b_xa_jit_sandbox",
    [[sym("argc"), sym("i64")], [sym("argv"), sym("ptr")]],
    sym("->"),
    [sym("val")],
    [sym("tailcall"), "rt_w2s_sb_common", sym("argc"), sym("argv"), 0n]
  ], [
    sym("routine"),
    "rt_b_xa_jit_sandbox_stats",
    [[sym("argc"), sym("i64")], [sym("argv"), sym("ptr")]],
    sym("->"),
    [sym("val")],
    [sym("tailcall"), "rt_w2s_sb_common", sym("argc"), sym("argv"), 1n]
  ]];
}

/**
 * Returns Wave 2 Sandbox capability parsing, the W^X xa-jit-call builtin,
 * xa-jit-sandbox entry/common runner, and per-sandbox stats capture.
 */
export function xaAirRtW2sSbRoutines(): unknown {
  return xaAirRtW2sConcat(
    [
      xaAirRtW2sSbPart01(),
      xaAirRtW2sUnbackedJitRoutines(),
      xaAirRtW2sSbPart02(),
      xaAirRtW2sSbPart03(),
      xaAirRtW2sSbPart04(),
      xaAirRtW2sSbPart05()
    ]
  );
}

