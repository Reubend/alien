// [Alien pure view (ts) | 33 fns, 0 structs | 0 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const sym = (s: string): symbol => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name

/** Part 1 of the work-steal pool routine bundle assembled by xa-air-rt-w2p-pool-routines: rt_w2p_in_jit_call_p .. rt_w2p_call_clo_barrier (8 routines). */
// local
function xaAirRtW2pPoolPart01(): unknown {
  return [
    [
      sym("routine"),
      "rt_w2p_in_jit_call_p",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [
            sym("node"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 400n]], 0n]
          ]
        ],
        [
          sym("while"),
          [sym("!="), sym("node"), 0n],
          [
            sym("if"),
            [
              sym("!="),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("node"), 33554352n]], 0n],
              2n
            ],
            [sym("ret"), 1n]
          ],
          [
            sym("set!"),
            sym("node"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("node"), 33554424n]], 0n]
          ]
        ],
        [sym("ret"), 0n]
      ]
    ],
    [
      sym("routine"),
      "rt_w2p_run_fresh_arena",
      [[sym("th"), sym("val")], [sym("direct"), sym("i64")]],
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [[sym("d"), sym("i64"), [sym("tc-load"), sym("arena-depth")]]],
        [
          sym("if"),
          [sym("=="), sym("d"), 0n],
          [
            sym("ret"),
            [
              sym("if"),
              [sym("!="), sym("direct"), 0n],
              [sym("call"), "rt_w2p_call_clo_barrier", sym("th"), 0n, 0n],
              [sym("call-rt"), "rt_b_xa_try", sym("th")]
            ]
          ]
        ],
        [
          sym("let*"),
          [
            [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
            [sym("cd"), sym("i64"), [sym("if"), [sym("u>"), sym("d"), 64n], 64n, sym("d")]],
            [sym("nb"), sym("i64"), [sym("shl"), sym("cd"), 5n]],
            [sym("sbuf"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 2560n]]],
            [sym("abase"), sym("i64"), [sym("tc-load"), sym("arena-base")]],
            [sym("aep"), sym("i64"), [sym("tc-load"), sym("arena-epoch")]],
            [
              sym("ep0"),
              sym("i64"),
              [sym("+"), [sym("tc-load"), sym("gc-minor-cnt")], [sym("tc-load"), sym("gc-major-cnt")]]
            ]
          ],
          [
            sym("memcpy"),
            [sym("i64->ptr"), sym("sbuf")],
            [sym("i64->ptr"), [sym("+"), sym("tc"), 63424n]],
            sym("nb")
          ],
          [
            sym("if"),
            [sym(">"), sym("cd"), 1n],
            [
              sym("memcpy"),
              [sym("i64->ptr"), [sym("+"), sym("sbuf"), 2048n]],
              [sym("i64->ptr"), [sym("+"), sym("tc"), 72192n]],
              [sym("shl"), sym("cd"), 3n]
            ]
          ],
          [sym("tc-store"), sym("arena-depth"), 0n],
          [sym("tc-store"), sym("arena-base"), 0n],
          [sym("tc-store"), sym("arena-epoch"), 0n],
          [
            sym("let"),
            [
              [
                sym("res"),
                sym("val"),
                [
                  sym("if"),
                  [sym("!="), sym("direct"), 0n],
                  [sym("call"), "rt_w2p_call_clo_barrier", sym("th"), 0n, 0n],
                  [sym("call-rt"), "rt_b_xa_try", sym("th")]
                ]
              ]
            ],
            [
              sym("memcpy"),
              [sym("i64->ptr"), [sym("+"), sym("tc"), 63424n]],
              [sym("i64->ptr"), sym("sbuf")],
              sym("nb")
            ],
            [
              sym("if"),
              [sym(">"), sym("cd"), 1n],
              [
                sym("memcpy"),
                [sym("i64->ptr"), [sym("+"), sym("tc"), 72192n]],
                [sym("i64->ptr"), [sym("+"), sym("sbuf"), 2048n]],
                [sym("shl"), sym("cd"), 3n]
              ]
            ],
            [sym("tc-store"), sym("arena-depth"), sym("cd")],
            [sym("tc-store"), sym("arena-epoch"), sym("aep")],
            [
              sym("if"),
              [
                sym("!="),
                [sym("+"), [sym("tc-load"), sym("gc-minor-cnt")], [sym("tc-load"), sym("gc-major-cnt")]],
                sym("ep0")
              ],
              [
                sym("let"),
                [[sym("ns"), sym("i64"), [sym("tc-load"), sym("nursery-start")]], [sym("i"), sym("i64"), 0n]],
                [
                  sym("while"),
                  [sym("<"), sym("i"), sym("cd")],
                  [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), [sym("+"), [sym("+"), sym("tc"), 63424n], [sym("shl"), sym("i"), 5n]]],
                    0n,
                    sym("ns")
                  ],
                  [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
                ],
                [sym("tc-store"), sym("arena-base"), sym("ns")]
              ],
              [sym("tc-store"), sym("arena-base"), sym("abase")]
            ],
            [
              sym("let"),
              [
                [
                  sym("top"),
                  sym("i64"),
                  [sym("+"), [sym("+"), sym("tc"), 63424n], [sym("shl"), [sym("-"), sym("cd"), 1n], 5n]]
                ]
              ],
              [
                sym("store"),
                sym("i64"),
                [sym("i64->ptr"), sym("top")],
                16n,
                [sym("or"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("top")], 16n], 1n]
              ]
            ],
            [sym("ret"), sym("res")]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w2p_try_fresh_arena",
      [[sym("th"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("tailcall"), "rt_w2p_run_fresh_arena", sym("th"), 0n]
    ],
    [
      sym("routine"),
      "rt_w2p_task_fresh_arena",
      [[sym("th"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("if"),
        [sym("=="), [sym("tc-load"), sym("sandbox")], 0n],
        [sym("tailcall"), "rt_w2p_run_fresh_arena", sym("th"), 1n]
      ],
      [
        sym("let*"),
        [
          [sym("res"), sym("val"), [sym("call"), "rt_w2p_run_fresh_arena", sym("th"), 0n]],
          [sym("rp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("res")], 5n]]],
          [sym("tag"), sym("val"), [sym("load"), sym("val"), sym("rp"), 16n]],
          [sym("payload"), sym("val"), [sym("load"), sym("val"), sym("rp"), 24n]]
        ],
        [
          sym("if"),
          [sym("!="), [sym("call"), "rt_w2p_is_ok_sym", sym("tag")], 0n],
          [sym("ret"), sym("payload")]
        ],
        [sym("call-void"), "rt_fatal_str", sym("payload")],
        [sym("ret"), [null]]
      ]
    ],
    [
      sym("routine"),
      "rt_w2p_task_vec_entry",
      null,
      sym("->"),
      [sym("val")],
      [
        sym("let*"),
        [
          [sym("self"), sym("val"), [sym("clo-self")]],
          [sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("self")], 4n]]],
          [sym("fn"), sym("val"), [sym("load"), sym("val"), sym("sp"), 40n]],
          [sym("av"), sym("val"), [sym("load"), sym("val"), sym("sp"), 48n]]
        ],
        [sym("ret"), [sym("call-rt"), "rt_call_clo_vec", sym("fn"), sym("av")]]
      ]
    ],
    [
      sym("routine"),
      "rt_w2p_task_fresh_p",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("if"), [sym("=="), [sym("tc-load"), sym("arena-depth")], 0n], [sym("ret"), 0n]],
      [
        sym("let"),
        [[sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]]],
        [
          sym("ret"),
          [sym("if"), [sym("or"), [sym("=="), sym("sb"), 0n], [sym("=="), sym("sb"), 3n]], 1n, 0n]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_call_clo_task",
      [[sym("clo"), sym("val")], [sym("argc"), sym("i64")], [sym("argv_i"), sym("i64")]],
      sym("->"),
      [sym("val")],
      [
        sym("if"),
        [sym("and"), [sym("=="), sym("argc"), 0n], [sym("!="), [sym("call"), "rt_w2p_task_fresh_p"], 0n]],
        [sym("tailcall"), "rt_w2p_task_fresh_arena", sym("clo")]
      ],
      [sym("tailcall"), "rt_w2p_call_clo_barrier", sym("clo"), sym("argc"), sym("argv_i")]
    ],
    [
      sym("routine"),
      "rt_w2p_call_clo_barrier",
      [[sym("clo"), sym("val")], [sym("argc"), sym("i64")], [sym("argv_i"), sym("i64")]],
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [[sym("saved_ct"), sym("i64"), [sym("tc-load"), sym("catch-top")]]],
        [
          sym("if"),
          [sym("=="), sym("saved_ct"), 0n],
          [sym("ret"), [sym("call-rt"), "rt_call_clo", sym("clo"), sym("argc"), sym("argv_i")]]
        ],
        [
          sym("let*"),
          [
            [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
            [sym("rec"), sym("i64"), [sym("+"), sym("saved_ct"), 32n]]
          ],
          [
            sym("if"),
            [sym("=="), sym("rec"), [sym("+"), sym("tc"), 63392n]],
            [sym("set!"), sym("rec"), [sym("+"), sym("tc"), 66624n]],
            [
              sym("if"),
              [sym("u>="), sym("rec"), [sym("+"), sym("tc"), 69632n]],
              [sym("progn"), [sym("call-void"), "rt_err_catch_depth"], [sym("ret"), [null]]]
            ]
          ],
          [
            sym("let"),
            [[sym("rp"), sym("ptr"), [sym("i64->ptr"), sym("rec")]]],
            [sym("store"), sym("i64"), sym("rp"), 0n, sym("saved_ct")],
            [sym("store"), sym("i64"), sym("rp"), 8n, [sym("fp-get")]],
            [sym("store"), sym("i64"), sym("rp"), 16n, [sym("ptr->i64"), [sym("alloca"), 8n]]],
            [sym("store"), sym("i64"), sym("rp"), 24n, [sym("sym-addr"), "rt_bad_ret"]],
            [sym("tc-store"), sym("catch-top"), sym("rec")],
            [
              sym("let"),
              [[sym("res"), sym("val"), [sym("call-rt"), "rt_call_clo", sym("clo"), sym("argc"), sym("argv_i")]]],
              [sym("tc-store"), sym("catch-top"), sym("saved_ct")],
              [sym("ret"), sym("res")]
            ]
          ]
        ]
      ]
    ]
  ];
}

/** Part 2 of the work-steal pool routine bundle assembled by xa-air-rt-w2p-pool-routines: rt_call_clo_task_vec .. rt_w2p_actor_reclaim_heap (3 routines). */
// local
function xaAirRtW2pPoolPart02(): unknown {
  return [
    [
      sym("routine"),
      "rt_call_clo_task_vec",
      [[sym("clo"), sym("val")], [sym("args_vec"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("if"),
        [sym("!="), [sym("call"), "rt_w2p_task_fresh_p"], 0n],
        [
          sym("let"),
          [
            [
              sym("th"),
              sym("val"),
              [sym("call"), "rt_alloc_clo", [sym("sym-addr"), "rt_w2p_task_vec_entry"], 0n, 2n, [null]]
            ]
          ],
          [
            sym("store"),
            sym("val"),
            [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("th")], 4n]],
            40n,
            sym("clo")
          ],
          [
            sym("store"),
            sym("val"),
            [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("th")], 4n]],
            48n,
            sym("args_vec")
          ],
          [sym("tailcall"), "rt_w2p_task_fresh_arena", sym("th")]
        ]
      ],
      [
        sym("let"),
        [[sym("saved_ct"), sym("i64"), [sym("tc-load"), sym("catch-top")]]],
        [
          sym("if"),
          [sym("=="), sym("saved_ct"), 0n],
          [sym("ret"), [sym("call-rt"), "rt_call_clo_vec", sym("clo"), sym("args_vec")]]
        ],
        [
          sym("let*"),
          [
            [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
            [sym("rec"), sym("i64"), [sym("+"), sym("saved_ct"), 32n]]
          ],
          [
            sym("if"),
            [sym("=="), sym("rec"), [sym("+"), sym("tc"), 63392n]],
            [sym("set!"), sym("rec"), [sym("+"), sym("tc"), 66624n]],
            [
              sym("if"),
              [sym("u>="), sym("rec"), [sym("+"), sym("tc"), 69632n]],
              [sym("progn"), [sym("call-void"), "rt_err_catch_depth"], [sym("ret"), [null]]]
            ]
          ],
          [
            sym("let"),
            [[sym("rp"), sym("ptr"), [sym("i64->ptr"), sym("rec")]]],
            [sym("store"), sym("i64"), sym("rp"), 0n, sym("saved_ct")],
            [sym("store"), sym("i64"), sym("rp"), 8n, [sym("fp-get")]],
            [sym("store"), sym("i64"), sym("rp"), 16n, [sym("ptr->i64"), [sym("alloca"), 8n]]],
            [sym("store"), sym("i64"), sym("rp"), 24n, [sym("sym-addr"), "rt_bad_ret"]],
            [sym("tc-store"), sym("catch-top"), sym("rec")],
            [
              sym("let"),
              [[sym("res"), sym("val"), [sym("call-rt"), "rt_call_clo_vec", sym("clo"), sym("args_vec")]]],
              [sym("tc-store"), sym("catch-top"), sym("saved_ct")],
              [sym("ret"), sym("res")]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w2p_apply1_entry",
      null,
      sym("->"),
      [sym("val")],
      [
        sym("let*"),
        [
          [sym("self"), sym("val"), [sym("clo-self")]],
          [sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("self")], 4n]]],
          [sym("fn"), sym("val"), [sym("load"), sym("val"), sym("sp"), 40n]],
          [sym("arg"), sym("val"), [sym("load"), sym("val"), sym("sp"), 48n]]
        ],
        [sym("ret"), [sym("call-clo"), sym("fn"), sym("arg")]]
      ]
    ],
    [
      sym("routine"),
      "rt_w2p_actor_reclaim_heap",
      [[sym("tc"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [sym("call-void"), "rt_w2p_pool_reset_scratch"],
      [sym("tc-store"), sym("is-major"), 0n],
      [
        sym("if"),
        [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69632n]], 0n], 0n],
        [
          sym("let"),
          [
            [sym("os"), sym("i64"), [sym("tc-load"), sym("old-start")]],
            [sym("oe"), sym("i64"), [sym("tc-load"), sym("old-end")]],
            [sym("alt_s"), sym("i64"), [sym("tc-load"), sym("old-alt-start")]],
            [sym("alt_e"), sym("i64"), [sym("tc-load"), sym("old-alt-end")]],
            [sym("rb"), sym("i64"), [sym("tc-load"), sym("remset-buf")]],
            [sym("rc"), sym("i64"), [sym("tc-load"), sym("remset-cap")]],
            [sym("ns"), sym("i64"), [sym("tc-load"), sym("nursery-start")]],
            [sym("ne"), sym("i64"), [sym("tc-load"), sym("nursery-end")]]
          ],
          [
            sym("if"),
            [sym("and"), [sym("!="), sym("os"), 0n], [sym("u>"), sym("oe"), sym("os")]],
            [sym("sys-void"), sym("munmap"), sym("os"), [sym("-"), sym("oe"), sym("os")]]
          ],
          [sym("tc-store"), sym("old-start"), 0n],
          [sym("tc-store"), sym("old-end"), 0n],
          [sym("tc-store"), sym("old-bump"), 0n],
          [
            sym("if"),
            [
              sym("and"),
              [sym("!="), sym("alt_s"), 0n],
              [sym("!="), sym("alt_s"), sym("os")],
              [sym("!="), sym("alt_s"), sym("ns")],
              [sym("u>"), sym("alt_e"), sym("alt_s")]
            ],
            [sym("sys-void"), sym("munmap"), sym("alt_s"), [sym("-"), sym("alt_e"), sym("alt_s")]]
          ],
          [sym("tc-store"), sym("old-alt-start"), 0n],
          [sym("tc-store"), sym("old-alt-end"), 0n],
          [
            sym("if"),
            [sym("and"), [sym("!="), sym("rb"), 0n], [sym(">"), sym("rc"), 0n]],
            [sym("sys-void"), sym("munmap"), sym("rb"), [sym("shl"), sym("rc"), 3n]]
          ],
          [sym("tc-store"), sym("remset-buf"), 0n],
          [sym("tc-store"), sym("remset-count"), 0n],
          [sym("tc-store"), sym("remset-cap"), 0n],
          [
            sym("if"),
            [
              sym("and"),
              [sym("!="), sym("ns"), 0n],
              [sym("u>"), sym("ne"), sym("ns")],
              [sym("u>"), [sym("-"), sym("ne"), sym("ns")], 65536n]
            ],
            [
              sym("let"),
              [[sym("nend"), sym("i64"), [sym("+"), sym("ns"), 65536n]]],
              [sym("sys-void"), sym("munmap"), sym("nend"), [sym("-"), sym("ne"), sym("nend")]],
              [sym("tc-store"), sym("nursery-end"), sym("nend")],
              [sym("tc-store"), sym("nursery-size"), 65536n],
              [sym("hl-set"), sym("nend")]
            ]
          ],
          [sym("tc-store"), sym("semi-size"), 65536n]
        ]
      ]
    ]
  ];
}

/** Part 3 of the work-steal pool routine bundle assembled by xa-air-rt-w2p-pool-routines: rt_w2p_actor_catch (1 routine). */
// local
function xaAirRtW2pPoolPart03(): unknown {
  return [
    [
      sym("routine"),
      "rt_w2p_actor_catch",
      [[sym("msg"), sym("val")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard"), sym("noreturn")],
      [
        sym("let*"),
        [
          [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
          [
            sym("act"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 264n]], 0n]
          ],
          [
            sym("sv"),
            sym("i64"),
            [
              sym("if"),
              [sym("!="), sym("act"), 0n],
              [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 96n],
              0n
            ]
          ],
          [sym("cur_msg"), sym("val"), sym("msg")]
        ],
        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 63392n]], 0n, 0n],
        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 504n]], 0n, 0n],
        [
          sym("if"),
          [sym("=="), sym("sv"), 0n],
          [
            sym("progn"),
            [sym("call-void"), "rt_write_cstr", 2n, [sym("data"), "rt_d_err_pfx"]],
            [sym("call-void"), "rt_write_cstr", 2n, sym("cur_msg")],
            [sym("call-void"), "rt_write_cstr", 2n, [sym("data"), "rt_d_nl"]],
            [sym("sys-void"), sym("exit_group"), 1n],
            [sym("ret")]
          ]
        ],
        [
          sym("store"),
          sym("i64"),
          [sym("i64->ptr"), [sym("+"), sym("tc"), 344n]],
          0n,
          [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sv")], 0n]
        ],
        [
          sym("store"),
          sym("i64"),
          [sym("i64->ptr"), [sym("+"), sym("tc"), 352n]],
          0n,
          [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sv")], 8n]
        ],
        [
          sym("store"),
          sym("i64"),
          [sym("i64->ptr"), [sym("+"), sym("tc"), 360n]],
          0n,
          [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sv")], 16n]
        ],
        [
          sym("store"),
          sym("i64"),
          [sym("i64->ptr"), [sym("+"), sym("tc"), 376n]],
          0n,
          [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sv")], 24n]
        ],
        [
          sym("store"),
          sym("i64"),
          [sym("i64->ptr"), [sym("+"), sym("tc"), 384n]],
          0n,
          [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sv")], 32n]
        ],
        [
          sym("store"),
          sym("i64"),
          [sym("i64->ptr"), [sym("+"), sym("tc"), 392n]],
          0n,
          [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sv")], 40n]
        ],
        [
          sym("while"),
          [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69632n]], 0n], 0n],
          [sym("call-void"), "rt_sb_unlock_locks", sym("cur_msg")],
          [
            sym("let*"),
            [
              [
                sym("sb_ptr"),
                sym("i64"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69632n]], 0n]
              ],
              [sym("is_n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb_ptr")], 2376n]],
              [sym("in_sblim"), sym("i64"), [sym("tc-load"), sym("sb-stack-limit")]],
              [sym("out_sblim"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb_ptr")], 216n]],
              [sym("mw"), sym("i64"), [sym("val->i64"), sym("cur_msg")]],
              [sym("mobj"), sym("i64"), [sym("and"), sym("mw"), -8n]],
              [sym("ns0"), sym("i64"), [sym("tc-load"), sym("nursery-start")]],
              [sym("ne0"), sym("i64"), [sym("tc-load"), sym("nursery-end")]],
              [sym("os0"), sym("i64"), [sym("tc-load"), sym("old-start")]],
              [sym("oe0"), sym("i64"), [sym("tc-load"), sym("old-end")]]
            ],
            [
              sym("if"),
              [sym("and"), [sym("!="), sym("in_sblim"), 0n], [sym("!="), sym("in_sblim"), sym("out_sblim")]],
              [
                sym("progn"),
                [sym("tc-store"), sym("sb-stack-limit"), 0n],
                [sym("sys-void"), sym("munmap"), [sym("-"), sym("in_sblim"), 131072n], 16777216n]
              ]
            ],
            [
              sym("if"),
              [
                sym("or"),
                [
                  sym("and"),
                  [sym("!="), sym("ns0"), 0n],
                  [sym("u>="), sym("mobj"), sym("ns0")],
                  [sym("u<"), sym("mobj"), sym("ne0")]
                ],
                [
                  sym("and"),
                  [sym("!="), sym("os0"), 0n],
                  [sym("u>="), sym("mobj"), sym("os0")],
                  [sym("u<"), sym("mobj"), sym("oe0")]
                ]
              ],
              [sym("set!"), sym("cur_msg"), [sym("data"), "rt_d_msg_user"]]
            ],
            [
              sym("if"),
              [sym("=="), sym("is_n"), 0n],
              [
                sym("let"),
                [
                  [
                    sym("j0"),
                    sym("i64"),
                    [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_l0_job"]], 0n]
                  ]
                ],
                [
                  sym("if"),
                  [sym("!="), sym("j0"), 0n],
                  [
                    sym("let"),
                    [
                      [sym("jn"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("j0")], 8n]],
                      [
                        sym("nw"),
                        sym("i64"),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_nworkers"]], 0n]
                      ],
                      [sym("done_p"), sym("ptr"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_l0_done"]]]
                    ],
                    [sym("xchg"), sym("i64"), [sym("i64->ptr"), sym("j0")], 16n, sym("jn")],
                    [
                      sym("while"),
                      [sym("=="), 1n, 1n],
                      [
                        sym("let"),
                        [[sym("d"), sym("i64"), [sym("load-acq"), sym("i64"), sym("done_p"), 0n]]],
                        [sym("if"), [sym("u>="), sym("d"), sym("nw")], [sym("break")]],
                        [sym("sys-void"), sym("futex"), [sym("sym-addr"), "rt_pool_l0_done"], 128n, sym("d"), 0n, 0n, 0n]
                      ]
                    ],
                    [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_l0_job"]], 0n, 0n],
                    [
                      sym("let"),
                      [
                        [sym("out_a"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("j0")], 40n]],
                        [sym("mbytes"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("j0")], 48n]],
                        [sym("k"), sym("i64"), 0n]
                      ],
                      [
                        sym("if"),
                        [sym("!="), sym("out_a"), 0n],
                        [
                          sym("while"),
                          [sym("<"), sym("k"), sym("jn")],
                          [
                            sym("let"),
                            [
                              [
                                sym("e"),
                                sym("i64"),
                                [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("out_a")], sym("k"), 8n, 0n]
                              ]
                            ],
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
                          [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
                        ]
                      ],
                      [
                        sym("if"),
                        [sym("!="), sym("mbytes"), 0n],
                        [sym("sys-void"), sym("munmap"), sym("j0"), sym("mbytes")]
                      ]
                    ]
                  ]
                ]
              ],
              [
                sym("let"),
                [
                  [
                    sym("j1"),
                    sym("i64"),
                    [sym("xchg"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_l1_job"]], 0n, 0n]
                  ]
                ],
                [
                  sym("if"),
                  [sym("!="), sym("j1"), 0n],
                  [
                    sym("xchg"),
                    sym("i64"),
                    [sym("i64->ptr"), sym("j1")],
                    16n,
                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("j1")], 8n]
                  ]
                ],
                [
                  sym("while"),
                  [sym("=="), 1n, 1n],
                  [
                    sym("let"),
                    [
                      [
                        sym("h"),
                        sym("i64"),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_l1_helpers"]], 0n]
                      ]
                    ],
                    [sym("if"), [sym("=="), sym("h"), 0n], [sym("break")]],
                    [sym("sys-void"), sym("futex"), [sym("sym-addr"), "rt_pool_l1_helpers"], 128n, sym("h"), 0n, 0n, 0n]
                  ]
                ],
                [
                  sym("if"),
                  [sym("!="), sym("j1"), 0n],
                  [
                    sym("let"),
                    [
                      [sym("jn1"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("j1")], 8n]],
                      [sym("out_a"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("j1")], 40n]],
                      [sym("k"), sym("i64"), 0n]
                    ],
                    [
                      sym("if"),
                      [sym("!="), sym("out_a"), 0n],
                      [
                        sym("while"),
                        [sym("<"), sym("k"), sym("jn1")],
                        [
                          sym("let"),
                          [
                            [
                              sym("e"),
                              sym("i64"),
                              [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("out_a")], sym("k"), 8n, 0n]
                            ]
                          ],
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
                        [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
                      ]
                    ]
                  ]
                ]
              ]
            ],
            [sym("call-void"), "rt_w2p_pool_exit_steal", sym("sb_ptr")]
          ]
        ],
        [sym("call-void"), "rt_sb_unlock_locks", sym("cur_msg")],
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
            [sym("if"), [sym("=="), sym("node"), 0n], [sym("break")]],
            [
              sym("store"),
              sym("i64"),
              [sym("i64->ptr"), [sym("+"), sym("tc"), 400n]],
              0n,
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("node"), 33554424n]], 0n]
            ],
            [sym("sys-void"), sym("munmap"), sym("node"), 33554432n]
          ]
        ],
        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 280n]], 0n, 0n],
        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 288n]], 0n, 0n],
        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 296n]], 0n, 0n],
        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 304n]], 0n, 0n],
        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 480n]], 0n, 0n],
        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 488n]], 0n, 0n],
        [
          sym("let"),
          [[sym("sblim"), sym("i64"), [sym("tc-load"), sym("sb-stack-limit")]]],
          [
            sym("if"),
            [sym("!="), sym("sblim"), 0n],
            [
              sym("progn"),
              [sym("tc-store"), sym("sb-stack-limit"), 0n],
              [sym("sys-void"), sym("munmap"), [sym("-"), sym("sblim"), 131072n], 16777216n]
            ]
          ]
        ],
        [sym("call-void"), "rt_w2p_actor_reclaim_heap", sym("tc")],
        [sym("call-void"), "rt_sb_longjmp", [null]],
        [sym("ret")]
      ]
    ]
  ];
}

/** Part 4 of the work-steal pool routine bundle assembled by xa-air-rt-w2p-pool-routines: rt_w2p_apply_list_entry .. rt_w2p_coll_elem (3 routines). */
// local
function xaAirRtW2pPoolPart04(): unknown {
  return [
    [
      sym("routine"),
      "rt_w2p_apply_list_entry",
      null,
      sym("->"),
      [sym("val")],
      [
        sym("let*"),
        [
          [sym("tc0"), sym("i64"), [sym("tc-load"), sym("base")]],
          [
            sym("act"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc0"), 264n]], 0n]
          ],
          [sym("sv"), sym("ptr"), [sym("alloca"), 48n]]
        ],
        [
          sym("store"),
          sym("i64"),
          sym("sv"),
          0n,
          [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc0"), 344n]], 0n]
        ],
        [
          sym("store"),
          sym("i64"),
          sym("sv"),
          8n,
          [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc0"), 352n]], 0n]
        ],
        [
          sym("store"),
          sym("i64"),
          sym("sv"),
          16n,
          [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc0"), 360n]], 0n]
        ],
        [
          sym("store"),
          sym("i64"),
          sym("sv"),
          24n,
          [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc0"), 376n]], 0n]
        ],
        [
          sym("store"),
          sym("i64"),
          sym("sv"),
          32n,
          [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc0"), 384n]], 0n]
        ],
        [
          sym("store"),
          sym("i64"),
          sym("sv"),
          40n,
          [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc0"), 392n]], 0n]
        ],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("act")], 96n, [sym("ptr->i64"), sym("sv")]],
        [
          sym("store"),
          sym("i64"),
          [sym("i64->ptr"), [sym("+"), sym("tc0"), 63392n]],
          0n,
          [sym("sym-addr"), "rt_w2p_actor_catch"]
        ],
        [sym("tc-store"), sym("sandbox"), 0n],
        [
          sym("let*"),
          [
            [sym("fn"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("act")], 80n]],
            [sym("amsg"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 88n]]
          ],
          [sym("store"), sym("val"), [sym("i64->ptr"), sym("act")], 80n, [null]],
          [
            sym("let"),
            [[sym("args"), sym("val"), [null]]],
            [
              sym("if"),
              [sym("!="), sym("amsg"), 0n],
              [
                sym("let-mv"),
                [[sym("dec"), sym("val")], [sym("ok"), sym("i64")]],
                [sym("call"), "rt_wire_decode", sym("amsg")],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("act")], 88n, 0n],
                [sym("call-void"), "rt_w2p_msg_free", sym("amsg")],
                [sym("if"), [sym("!="), sym("ok"), 0n], [sym("set!"), sym("args"), sym("dec")]]
              ]
            ],
            [
              sym("let"),
              [[sym("_ign"), sym("val"), [sym("call-rt"), "rt_apply_list", sym("fn"), sym("args")]]],
              [
                sym("let*"),
                [
                  [sym("tc1"), sym("i64"), [sym("tc-load"), sym("base")]],
                  [
                    sym("act1"),
                    sym("i64"),
                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc1"), 264n]], 0n]
                  ]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc1"), 63392n]], 0n, 0n],
                [
                  sym("if"),
                  [sym("!="), sym("act1"), 0n],
                  [sym("store"), sym("i64"), [sym("i64->ptr"), sym("act1")], 96n, 0n]
                ],
                [sym("call-void"), "rt_w2p_actor_reclaim_heap", sym("tc1")]
              ],
              [sym("ret"), [null]]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w2p_pmap_chunk_entry",
      null,
      sym("->"),
      [sym("val")],
      [
        sym("let*"),
        [
          [sym("self"), sym("val"), [sym("clo-self")]],
          [sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("self")], 4n]]],
          [sym("fn"), sym("val"), [sym("load"), sym("val"), sym("sp"), 40n]],
          [sym("v"), sym("val"), [sym("load"), sym("val"), sym("sp"), 48n]],
          [
            sym("lo"),
            sym("i64"),
            [sym("sar"), [sym("val->i64"), [sym("load"), sym("val"), sym("sp"), 56n]], 3n]
          ],
          [
            sym("hi"),
            sym("i64"),
            [sym("sar"), [sym("val->i64"), [sym("load"), sym("val"), sym("sp"), 64n]], 3n]
          ],
          [sym("cnt"), sym("i64"), [sym("-"), sym("hi"), sym("lo")]],
          [sym("out"), sym("val"), [sym("call"), "rt_w2p_alloc_vec_nil", sym("cnt")]],
          [sym("i"), sym("i64"), 0n]
        ],
        [
          sym("while"),
          [sym("<"), sym("i"), sym("cnt")],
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
                  [sym("+"), sym("lo"), sym("i")],
                  8n,
                  16n
                ]
              ],
              [sym("res"), sym("val"), [sym("call-clo"), sym("fn"), sym("el")]],
              [sym("oobj"), sym("i64"), [sym("-"), [sym("val->i64"), sym("out")], 5n]],
              [sym("ns"), sym("i64"), [sym("tc-load"), sym("nursery-start")]],
              [sym("ne"), sym("i64"), [sym("tc-load"), sym("nursery-end")]]
            ],
            [
              sym("if"),
              [sym("and"), [sym("u>="), sym("oobj"), sym("ns")], [sym("u<"), sym("oobj"), sym("ne")]],
              [sym("storex"), sym("val"), [sym("i64->ptr"), sym("oobj")], sym("i"), 8n, 16n, sym("res")],
              [
                sym("call-void"),
                "rt_rem_slot",
                [sym("+"), sym("oobj"), [sym("+"), 16n, [sym("shl"), sym("i"), 3n]]],
                [sym("val->i64"), sym("res")]
              ]
            ]
          ],
          [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
        ],
        [sym("ret"), sym("out")]
      ]
    ],
    [
      sym("routine"),
      "rt_w2p_coll_elem",
      [[sym("coll"), sym("val")], [sym("idx"), sym("i64")]],
      sym("->"),
      [sym("val")],
      [
        sym("let*"),
        [
          [sym("w"), sym("i64"), [sym("val->i64"), sym("coll")]],
          [
            sym("sub"),
            sym("i64"),
            [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 5n]], 0n], 248n]
          ],
          [sym("iv"), sym("val"), [sym("fix-word"), [sym("shl"), sym("idx"), 3n]]]
        ],
        [
          sym("if"),
          [sym("=="), sym("sub"), 104n],
          [
            sym("ret"),
            [sym("loadx"), sym("val"), [sym("i64->ptr"), [sym("-"), sym("w"), 5n]], sym("idx"), 8n, 16n]
          ]
        ],
        [
          sym("if"),
          [sym("=="), sym("sub"), 136n],
          [sym("ret"), [sym("call"), "rt_b_i64_vec_ref", sym("coll"), sym("iv")]]
        ],
        [
          sym("if"),
          [sym("=="), sym("sub"), 56n],
          [sym("ret"), [sym("call"), "rt_b_f64_vec_ref", sym("coll"), sym("iv")]]
        ],
        [
          sym("if"),
          [sym("=="), sym("sub"), 88n],
          [sym("ret"), [sym("call"), "rt_b_f32_vec_ref", sym("coll"), sym("iv")]]
        ],
        [
          sym("if"),
          [sym("=="), sym("sub"), 184n],
          [sym("ret"), [sym("call"), "rt_b_i32_vec_ref", sym("coll"), sym("iv")]]
        ],
        [sym("ret"), [sym("call"), "rt_b_u8_vec_ref", sym("coll"), sym("iv")]]
      ]
    ]
  ];
}

/** Part 5 of the work-steal pool routine bundle assembled by xa-air-rt-w2p-pool-routines: rt_w2p_pfold_chunk_entry .. rt_w2p_count_allowed_cpus (3 routines). */
// local
function xaAirRtW2pPoolPart05(): unknown {
  return [
    [
      sym("routine"),
      "rt_w2p_pfold_chunk_entry",
      null,
      sym("->"),
      [sym("val")],
      [
        sym("let*"),
        [
          [sym("self"), sym("val"), [sym("clo-self")]],
          [sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("self")], 4n]]],
          [sym("map_fn"), sym("val"), [sym("load"), sym("val"), sym("sp"), 40n]],
          [sym("comb"), sym("val"), [sym("load"), sym("val"), sym("sp"), 48n]],
          [sym("acc"), sym("val"), [sym("load"), sym("val"), sym("sp"), 56n]],
          [sym("xs"), sym("val"), [sym("load"), sym("val"), sym("sp"), 64n]],
          [
            sym("lo"),
            sym("i64"),
            [sym("sar"), [sym("val->i64"), [sym("load"), sym("val"), sym("sp"), 72n]], 3n]
          ],
          [
            sym("hi"),
            sym("i64"),
            [sym("sar"), [sym("val->i64"), [sym("load"), sym("val"), sym("sp"), 80n]], 3n]
          ],
          [
            sym("sub"),
            sym("i64"),
            [
              sym("and"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("xs")], 5n]], 0n],
              248n
            ]
          ],
          [sym("i"), sym("i64"), sym("lo")]
        ],
        [
          sym("if"),
          [
            sym("and"),
            [sym("=="), sym("sub"), 104n],
            [
              sym("=="),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("comb")], 4n]], 8n],
              [sym("sym-addr"), "rt_b_add"]
            ]
          ],
          [
            sym("progn"),
            [
              sym("while"),
              [sym("<"), sym("i"), sym("hi")],
              [
                sym("let*"),
                [
                  [
                    sym("el"),
                    sym("val"),
                    [
                      sym("loadx"),
                      sym("val"),
                      [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("xs")], 5n]],
                      sym("i"),
                      8n,
                      16n
                    ]
                  ],
                  [sym("mv"), sym("val"), [sym("call-clo"), sym("map_fn"), sym("el")]],
                  [sym("aw"), sym("i64"), [sym("val->i64"), sym("acc")]],
                  [sym("mw"), sym("i64"), [sym("val->i64"), sym("mv")]]
                ],
                [
                  sym("if"),
                  [sym("=="), [sym("and"), [sym("or"), sym("aw"), sym("mw")], 7n], 0n],
                  [
                    sym("let-mv"),
                    [[sym("sw"), sym("i64")], [sym("ov"), sym("b1")]],
                    [sym("add-ovf"), sym("aw"), sym("mw")],
                    [
                      sym("if"),
                      sym("ov"),
                      [sym("set!"), sym("acc"), [sym("call-clo"), sym("comb"), sym("acc"), sym("mv")]],
                      [sym("set!"), sym("acc"), [sym("i64->val"), sym("sw")]]
                    ]
                  ],
                  [sym("set!"), sym("acc"), [sym("call-clo"), sym("comb"), sym("acc"), sym("mv")]]
                ]
              ],
              [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
            ],
            [sym("ret"), sym("acc")]
          ]
        ],
        [
          sym("if"),
          [sym("=="), sym("sub"), 104n],
          [
            sym("while"),
            [sym("<"), sym("i"), sym("hi")],
            [
              sym("let*"),
              [
                [
                  sym("el"),
                  sym("val"),
                  [
                    sym("loadx"),
                    sym("val"),
                    [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("xs")], 5n]],
                    sym("i"),
                    8n,
                    16n
                  ]
                ],
                [sym("mv"), sym("val"), [sym("call-clo"), sym("map_fn"), sym("el")]]
              ],
              [sym("set!"), sym("acc"), [sym("call-clo"), sym("comb"), sym("acc"), sym("mv")]]
            ],
            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
          ],
          [
            sym("if"),
            [sym("=="), sym("sub"), 136n],
            [
              sym("while"),
              [sym("<"), sym("i"), sym("hi")],
              [
                sym("let*"),
                [
                  [
                    sym("raw"),
                    sym("i64"),
                    [
                      sym("loadx"),
                      sym("i64"),
                      [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("xs")], 5n]],
                      sym("i"),
                      8n,
                      16n
                    ]
                  ],
                  [
                    sym("el"),
                    sym("val"),
                    [
                      sym("if"),
                      [sym("=="), [sym("sar"), [sym("shl"), sym("raw"), 3n], 3n], sym("raw")],
                      [sym("fix-word"), [sym("shl"), sym("raw"), 3n]],
                      [sym("call"), "rt_i64_to_val", sym("raw")]
                    ]
                  ],
                  [sym("mv"), sym("val"), [sym("call-clo"), sym("map_fn"), sym("el")]]
                ],
                [sym("set!"), sym("acc"), [sym("call-clo"), sym("comb"), sym("acc"), sym("mv")]]
              ],
              [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
            ],
            [
              sym("if"),
              [sym("=="), sym("sub"), 248n],
              [
                sym("while"),
                [sym("<"), sym("i"), sym("hi")],
                [
                  sym("let*"),
                  [
                    [
                      sym("el"),
                      sym("val"),
                      [
                        sym("fix-word"),
                        [
                          sym("shl"),
                          [
                            sym("zext"),
                            sym("i64"),
                            [
                              sym("load"),
                              sym("i8"),
                              [sym("i64->ptr"), [sym("+"), [sym("-"), [sym("val->i64"), sym("xs")], 5n], 16n]],
                              sym("i")
                            ]
                          ],
                          3n
                        ]
                      ]
                    ],
                    [sym("mv"), sym("val"), [sym("call-clo"), sym("map_fn"), sym("el")]]
                  ],
                  [sym("set!"), sym("acc"), [sym("call-clo"), sym("comb"), sym("acc"), sym("mv")]]
                ],
                [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
              ],
              [
                sym("if"),
                [sym("=="), sym("sub"), 184n],
                [
                  sym("while"),
                  [sym("<"), sym("i"), sym("hi")],
                  [
                    sym("let*"),
                    [
                      [
                        sym("el"),
                        sym("val"),
                        [
                          sym("fix-word"),
                          [
                            sym("shl"),
                            [
                              sym("sext"),
                              sym("i64"),
                              [
                                sym("loadx"),
                                sym("i32"),
                                [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("xs")], 5n]],
                                sym("i"),
                                4n,
                                16n
                              ]
                            ],
                            3n
                          ]
                        ]
                      ],
                      [sym("mv"), sym("val"), [sym("call-clo"), sym("map_fn"), sym("el")]]
                    ],
                    [sym("set!"), sym("acc"), [sym("call-clo"), sym("comb"), sym("acc"), sym("mv")]]
                  ],
                  [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
                ],
                [
                  sym("while"),
                  [sym("<"), sym("i"), sym("hi")],
                  [
                    sym("let*"),
                    [
                      [sym("el"), sym("val"), [sym("call"), "rt_w2p_coll_elem", sym("xs"), sym("i")]],
                      [sym("mv"), sym("val"), [sym("call-clo"), sym("map_fn"), sym("el")]]
                    ],
                    [sym("set!"), sym("acc"), [sym("call-clo"), sym("comb"), sym("acc"), sym("mv")]]
                  ],
                  [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
                ]
              ]
            ]
          ]
        ],
        [sym("ret"), sym("acc")]
      ]
    ],
    [
      sym("routine"),
      "rt_w2p_alloc_vec_nil",
      [[sym("n"), sym("i64")]],
      sym("->"),
      [sym("val")],
      [
        sym("if"),
        [sym("or"), [sym("<"), sym("n"), 0n], [sym(">"), sym("n"), 33554432n]],
        [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [null]]]
      ],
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
    ],
    [
      sym("routine"),
      "rt_w2p_count_allowed_cpus",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [
            sym("fd"),
            sym("i64"),
            [
              sym("sys"),
              sym("openat"),
              -100n,
              [sym("val->i64"), [sym("data"), "rt_d_w2p_thread_status"]],
              0n,
              0n
            ]
          ]
        ],
        [sym("if"), [sym("<"), sym("fd"), 0n], [sym("ret"), 0n]],
        [
          sym("let*"),
          [
            [sym("buf"), sym("ptr"), [sym("alloca"), 4096n]],
            [sym("nr"), sym("i64"), [sym("sys"), sym("read"), sym("fd"), [sym("ptr->i64"), sym("buf")], 4096n]],
            [sym("i"), sym("i64"), 0n]
          ],
          [sym("sys-void"), sym("close"), sym("fd")],
          [
            sym("while"),
            [sym("<="), [sym("+"), sym("i"), 13n], sym("nr")],
            [
              sym("let"),
              [[sym("p"), sym("ptr"), [sym("ptr+"), sym("buf"), sym("i")]]],
              [
                sym("if"),
                [
                  sym("and"),
                  [sym("=="), [sym("load"), sym("i64"), sym("p"), 0n], 7812726516167831619n],
                  [sym("=="), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("p"), 8n]], 1684371311n],
                  [sym("=="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("p"), 12n]], 58n]
                ],
                [
                  sym("let"),
                  [[sym("cnt"), sym("i64"), 0n]],
                  [sym("set!"), sym("i"), [sym("+"), sym("i"), 13n]],
                  [
                    sym("while"),
                    [sym("<"), sym("i"), sym("nr")],
                    [
                      sym("let*"),
                      [
                        [sym("c"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("buf"), sym("i")]]],
                        [sym("lc"), sym("i64"), [sym("or"), sym("c"), 32n]]
                      ],
                      [sym("if"), [sym("=="), sym("c"), 10n], [sym("ret"), sym("cnt")]],
                      [
                        sym("if"),
                        [sym("and"), [sym(">="), sym("c"), 48n], [sym("<="), sym("c"), 57n]],
                        [sym("set!"), sym("cnt"), [sym("+"), sym("cnt"), [sym("popcnt"), [sym("-"), sym("c"), 48n]]]],
                        [
                          sym("if"),
                          [sym("and"), [sym(">="), sym("lc"), 97n], [sym("<="), sym("lc"), 102n]],
                          [sym("set!"), sym("cnt"), [sym("+"), sym("cnt"), [sym("popcnt"), [sym("-"), sym("lc"), 87n]]]],
                          [
                            sym("if"),
                            [sym("and"), [sym("!="), sym("c"), 44n], [sym("!="), sym("c"), 9n], [sym("!="), sym("c"), 32n]],
                            [sym("ret"), 0n]
                          ]
                        ]
                      ],
                      [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
                    ]
                  ],
                  [sym("ret"), 0n]
                ]
              ]
            ],
            [
              sym("while"),
              [
                sym("and"),
                [sym("<"), sym("i"), sym("nr")],
                [sym("!="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("buf"), sym("i")]], 10n]
              ],
              [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
            ],
            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
          ],
          [sym("ret"), 0n]
        ]
      ]
    ]
  ];
}

/** Part 6 of the work-steal pool routine bundle assembled by xa-air-rt-w2p-pool-routines: rt_w2p_count_online_cpus .. rt_w2p_pool_alloc_scratch (4 routines). */
// local
function xaAirRtW2pPoolPart06(): unknown {
  return [
    [
      sym("routine"),
      "rt_w2p_count_online_cpus",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [
            sym("fd"),
            sym("i64"),
            [sym("sys"), sym("openat"), -100n, [sym("val->i64"), [sym("data"), "rt_d_w2p_cpu_online"]], 0n, 0n]
          ]
        ],
        [sym("if"), [sym("<"), sym("fd"), 0n], [sym("ret"), 4n]],
        [
          sym("let*"),
          [
            [sym("buf"), sym("ptr"), [sym("alloca"), 128n]],
            [sym("nr"), sym("i64"), [sym("sys"), sym("read"), sym("fd"), [sym("ptr->i64"), sym("buf")], 127n]]
          ],
          [sym("sys-void"), sym("close"), sym("fd")],
          [sym("if"), [sym("<="), sym("nr"), 0n], [sym("ret"), 4n]],
          [
            sym("let"),
            [[sym("cnt"), sym("i64"), 0n], [sym("i"), sym("i64"), 0n]],
            [
              sym("while"),
              [sym("<"), sym("i"), sym("nr")],
              [
                sym("let"),
                [[sym("c"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("buf"), sym("i")]]]],
                [
                  sym("if"),
                  [sym("and"), [sym(">="), sym("c"), 48n], [sym("<="), sym("c"), 57n]],
                  [
                    sym("let"),
                    [[sym("a"), sym("i64"), 0n]],
                    [
                      sym("while"),
                      [
                        sym("and"),
                        [sym("<"), sym("i"), sym("nr")],
                        [sym(">="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("buf"), sym("i")]], 48n],
                        [sym("<="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("buf"), sym("i")]], 57n]
                      ],
                      [
                        sym("set!"),
                        sym("a"),
                        [
                          sym("+"),
                          [sym("*"), sym("a"), 10n],
                          [sym("-"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("buf"), sym("i")]], 48n]
                        ]
                      ],
                      [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
                    ],
                    [
                      sym("if"),
                      [
                        sym("and"),
                        [sym("<"), sym("i"), sym("nr")],
                        [sym("=="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("buf"), sym("i")]], 45n]
                      ],
                      [
                        sym("let"),
                        [[sym("b"), sym("i64"), 0n]],
                        [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]],
                        [
                          sym("while"),
                          [
                            sym("and"),
                            [sym("<"), sym("i"), sym("nr")],
                            [sym(">="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("buf"), sym("i")]], 48n],
                            [sym("<="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("buf"), sym("i")]], 57n]
                          ],
                          [
                            sym("set!"),
                            sym("b"),
                            [
                              sym("+"),
                              [sym("*"), sym("b"), 10n],
                              [sym("-"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("buf"), sym("i")]], 48n]
                            ]
                          ],
                          [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
                        ],
                        [
                          sym("if"),
                          [sym(">="), sym("b"), sym("a")],
                          [sym("set!"), sym("cnt"), [sym("+"), sym("cnt"), [sym("+"), [sym("-"), sym("b"), sym("a")], 1n]]]
                        ]
                      ],
                      [sym("set!"), sym("cnt"), [sym("+"), sym("cnt"), 1n]]
                    ]
                  ],
                  [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
                ]
              ]
            ],
            [sym("ret"), [sym("if"), [sym(">"), sym("cnt"), 0n], sym("cnt"), 4n]]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w2p_env_max_workers",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let-mv"),
        [[sym("vp"), sym("i64")], [sym("vl"), sym("i64")]],
        [sym("call"), "rt_w2p_env_get", [sym("val->i64"), [sym("data"), "rt_d_w2p_env_max_workers"]], 23n],
        [sym("if"), [sym("or"), [sym("=="), sym("vp"), 0n], [sym("=="), sym("vl"), 0n]], [sym("ret"), -1n]],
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
                  sym("ch"),
                  sym("i64"),
                  [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("vp")], sym("i")]]
                ]
              ],
              [sym("if"), [sym("or"), [sym("<"), sym("ch"), 48n], [sym(">"), sym("ch"), 57n]], [sym("ret"), 1n]],
              [
                sym("let"),
                [[sym("d"), sym("i64"), [sym("-"), sym("ch"), 48n]]],
                [
                  sym("if"),
                  [
                    sym("or"),
                    [sym("u>"), sym("acc"), 922337203685477580n],
                    [sym("and"), [sym("=="), sym("acc"), 922337203685477580n], [sym(">"), sym("d"), 7n]]
                  ],
                  [sym("ret"), 1n]
                ],
                [sym("set!"), sym("acc"), [sym("+"), [sym("*"), sym("acc"), 10n], sym("d")]]
              ]
            ],
            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
          ],
          [sym("if"), [sym("=="), sym("acc"), 0n], [sym("ret"), 1n]],
          [sym("ret"), [sym("if"), [sym(">"), sym("acc"), 1024n], 1024n, sym("acc")]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w2p_pool_worker_count",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("ncpu0"), sym("i64"), [sym("call"), "rt_w2p_count_allowed_cpus"]],
          [
            sym("ncpu"),
            sym("i64"),
            [sym("if"), [sym("<="), sym("ncpu0"), 0n], [sym("call"), "rt_w2p_count_online_cpus"], sym("ncpu0")]
          ],
          [sym("base"), sym("i64"), [sym("call"), "rt_w2p_pool_cap_of", sym("ncpu")]],
          [sym("env_tot"), sym("i64"), [sym("call"), "rt_w2p_env_max_workers"]]
        ],
        [
          sym("if"),
          [sym(">="), sym("env_tot"), 1n],
          [
            sym("let"),
            [[sym("ecap"), sym("i64"), [sym("-"), sym("env_tot"), 1n]]],
            [sym("ret"), [sym("if"), [sym("<"), sym("ecap"), sym("base")], sym("ecap"), sym("base")]]
          ]
        ],
        [sym("ret"), sym("base")]
      ]
    ],
    [
      sym("routine"),
      "rt_w2p_pool_nursery_sz",
      null,
      sym("->"),
      [sym("i64"), sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("semi"), sym("i64"), [sym("call"), "rt_w2p_semi_sz"]],
          [sym("wsz"), sym("i64"), [sym("if"), [sym("u>"), sym("semi"), 16777216n], 16777216n, sym("semi")]]
        ],
        [sym("if"), [sym("u<"), sym("semi"), 16777216n], [sym("ret"), sym("wsz"), 34n]],
        [
          sym("if"),
          [
            sym("and"),
            [
              sym("=="),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_opt_sbworker"]], 0n],
              0n
            ],
            [sym("!="), [sym("call"), "rt_w1s_rlim_ge2", -1n], 0n]
          ],
          [sym("ret"), sym("wsz"), 16418n]
        ],
        [sym("ret"), sym("wsz"), 34n]
      ]
    ],
    [
      sym("routine"),
      "rt_w2p_pool_alloc_scratch",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("sc"), sym("i64"), [sym("call"), "rt_perm_alloc", 2688n]]],
        [sym("if"), [sym("=="), sym("sc"), 0n], [sym("ret"), 0n]],
        [
          sym("let-mv"),
          [[sym("ssz0"), sym("i64")], [sym("mfl0"), sym("i64")]],
          [sym("call"), "rt_w2p_pool_nursery_sz"],
          [
            sym("let*"),
            [
              [sym("ssz"), sym("i64"), sym("ssz0")],
              [sym("mfl"), sym("i64"), sym("mfl0")],
              [sym("ns"), sym("i64"), [sym("sys"), sym("mmap"), 0n, sym("ssz"), 3n, sym("mfl"), -1n, 0n]]
            ],
            [
              sym("if"),
              [
                sym("and"),
                [sym("or"), [sym("<="), sym("ns"), 0n], [sym("u>"), sym("ns"), -4096n]],
                [sym("!="), sym("mfl"), 34n]
              ],
              [
                sym("progn"),
                [sym("set!"), sym("ssz"), 16777216n],
                [sym("set!"), sym("mfl"), 34n],
                [sym("set!"), sym("ns"), [sym("sys"), sym("mmap"), 0n, sym("ssz"), 3n, 34n, -1n, 0n]]
              ]
            ],
            [
              sym("if"),
              [sym("or"), [sym("<="), sym("ns"), 0n], [sym("u>"), sym("ns"), -4096n]],
              [sym("ret"), 0n]
            ],
            [
              sym("if"),
              [sym("=="), sym("mfl"), 16418n],
              [sym("call-void"), "rt_w1s_thp_hint", sym("ns"), sym("ssz"), 0n]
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
                    [sym("osz"), sym("i64"), [sym("shl"), sym("ssz"), 1n]],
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
                sym("let"),
                [[sym("sp"), sym("ptr"), [sym("i64->ptr"), sym("sc")]]],
                [sym("store"), sym("i64"), sym("sp"), 0n, sym("ns")],
                [sym("store"), sym("i64"), sym("sp"), 8n, [sym("+"), sym("ns"), sym("ssz")]],
                [sym("store"), sym("i64"), sym("sp"), 16n, sym("ssz")],
                [sym("store"), sym("i64"), sym("sp"), 24n, sym("os")],
                [sym("store"), sym("i64"), sym("sp"), 32n, sym("oe")],
                [sym("store"), sym("i64"), sym("sp"), 40n, sym("os")],
                [sym("store"), sym("i64"), sym("sp"), 48n, 0n],
                [sym("store"), sym("i64"), sym("sp"), 56n, 0n],
                [sym("store"), sym("i64"), sym("sp"), 64n, sym("ssz")],
                [sym("store"), sym("i64"), sym("sp"), 72n, [sym("+"), sym("sc"), 80n]],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("sc"), 2128n]], 0n, 0n],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("sc"), 2136n]], 0n, 0n],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("sc"), 2144n]], 0n, 0n],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("sc"), 2152n]], 0n, 0n],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("sc"), 2672n]], 0n, 0n],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("sc"), 2680n]], 0n, 0n],
                [sym("ret"), sym("sc")]
              ]
            ]
          ]
        ]
      ]
    ]
  ];
}

/** Part 7 of the work-steal pool routine bundle assembled by xa-air-rt-w2p-pool-routines: rt_w2p_pool_reset_scratch (1 routine). */
// local
function xaAirRtW2pPoolPart07(): unknown {
  return [
    [
      sym("routine"),
      "rt_w2p_pool_reset_scratch",
      null,
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
          [sym("sc"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69648n]]]
        ],
        [
          sym("if"),
          [sym("!="), [sym("load"), sym("i64"), sym("sc"), 0n], 0n],
          [sym("call-void"), "rt_w2p_sbin_release_all", 0n],
          [
            sym("progn"),
            [sym("store"), sym("i64"), sym("sc"), 56n, 0n],
            [sym("store"), sym("i64"), sym("sc"), 64n, 0n]
          ]
        ],
        [
          sym("if"),
          [sym("!="), [sym("load"), sym("i64"), sym("sc"), 72n], 0n],
          [
            sym("progn"),
            [sym("call-void"), "rt_w1s_fut_weak_release_all", sym("tc"), 0n],
            [sym("call-void"), "rt_w2p_fut_drain_dead", sym("tc")]
          ]
        ],
        [sym("store"), sym("i64"), sym("sc"), 104n, 0n],
        [sym("store"), sym("i64"), sym("sc"), 112n, 0n],
        [sym("store"), sym("i64"), sym("sc"), 120n, 0n],
        [sym("store"), sym("i64"), sym("sc"), 128n, 0n],
        [sym("store"), sym("i64"), sym("sc"), 136n, 0n],
        [sym("store"), sym("i64"), sym("sc"), 144n, 0n]
      ],
      [
        sym("let"),
        [
          [sym("ns"), sym("i64"), [sym("tc-load"), sym("nursery-start")]],
          [sym("ne"), sym("i64"), [sym("tc-load"), sym("nursery-end")]],
          [sym("os"), sym("i64"), [sym("tc-load"), sym("old-start")]]
        ],
        [sym("hp-set"), sym("ns")],
        [sym("hl-set"), sym("ne")],
        [sym("tc-store"), sym("old-bump"), sym("os")],
        [sym("tc-store"), sym("remset-count"), 0n],
        [sym("tc-store"), sym("arena-depth"), 0n],
        [sym("tc-store"), sym("arena-base"), 0n],
        [sym("tc-store"), sym("mv-count"), 0n],
        [sym("tc-store"), sym("mv-marker"), 0n],
        [sym("tc-store"), sym("catch-top"), 0n],
        [sym("tc-store"), sym("mv-roots"), 0n, [null]],
        [sym("tc-store"), sym("mv-roots"), 1n, [null]],
        [sym("tc-store"), sym("mv-roots"), 2n, [null]],
        [sym("tc-store"), sym("mv-roots"), 3n, [null]],
        [sym("tc-store"), sym("root-stash"), [null]]
      ]
    ]
  ];
}

/** Part 8 of the work-steal pool routine bundle assembled by xa-air-rt-w2p-pool-routines: rt_w2p_pool_enter_steal (1 routine). */
// local
function xaAirRtW2pPoolPart08(): unknown {
  return [
    [
      sym("routine"),
      "rt_w2p_pool_enter_steal",
      [[sym("save_buf"), sym("i64")], [sym("is_nest"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("sc"), sym("i64"), 0n], [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]]],
        [
          sym("if"),
          [sym("=="), sym("is_nest"), 0n],
          [
            sym("let"),
            [
              [
                sym("sc0"),
                sym("i64"),
                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_l0_scratch"]], 0n]
              ]
            ],
            [sym("set!"), sym("sc"), sym("sc0")],
            [
              sym("if"),
              [sym("=="), sym("sc"), 0n],
              [
                sym("progn"),
                [sym("set!"), sym("sc"), [sym("call"), "rt_w2p_pool_alloc_scratch"]],
                [
                  sym("if"),
                  [sym("=="), sym("sc"), 0n],
                  [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2p_msg_clone_err"]]
                ],
                [
                  sym("store-rel"),
                  sym("i64"),
                  [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_l0_scratch"]],
                  0n,
                  sym("sc")
                ]
              ]
            ]
          ],
          [
            sym("progn"),
            [
              sym("set!"),
              sym("sc"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69640n]], 0n]
            ],
            [
              sym("if"),
              [sym("=="), sym("sc"), 0n],
              [
                sym("progn"),
                [sym("set!"), sym("sc"), [sym("call"), "rt_w2p_pool_alloc_scratch"]],
                [
                  sym("if"),
                  [sym("=="), sym("sc"), 0n],
                  [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2p_msg_clone_err"]]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69640n]], 0n, sym("sc")]
              ]
            ]
          ]
        ],
        [
          sym("let"),
          [[sym("sb"), sym("ptr"), [sym("i64->ptr"), sym("save_buf")]]],
          [sym("store"), sym("i64"), sym("sb"), 0n, [sym("hp-get")]],
          [sym("store"), sym("i64"), sym("sb"), 8n, [sym("hl-get")]],
          [sym("store"), sym("i64"), sym("sb"), 16n, [sym("tc-load"), sym("nursery-start")]],
          [sym("store"), sym("i64"), sym("sb"), 24n, [sym("tc-load"), sym("nursery-end")]],
          [sym("store"), sym("i64"), sym("sb"), 32n, [sym("tc-load"), sym("nursery-size")]],
          [sym("store"), sym("i64"), sym("sb"), 40n, [sym("tc-load"), sym("old-start")]],
          [sym("store"), sym("i64"), sym("sb"), 48n, [sym("tc-load"), sym("old-end")]],
          [sym("store"), sym("i64"), sym("sb"), 56n, [sym("tc-load"), sym("old-bump")]],
          [sym("store"), sym("i64"), sym("sb"), 64n, [sym("tc-load"), sym("old-alt-start")]],
          [sym("store"), sym("i64"), sym("sb"), 72n, [sym("tc-load"), sym("old-alt-end")]],
          [sym("store"), sym("i64"), sym("sb"), 80n, [sym("tc-load"), sym("semi-size")]],
          [sym("store"), sym("i64"), sym("sb"), 88n, [sym("tc-load"), sym("remset-buf")]],
          [sym("store"), sym("i64"), sym("sb"), 96n, [sym("tc-load"), sym("remset-count")]],
          [sym("store"), sym("i64"), sym("sb"), 104n, [sym("tc-load"), sym("remset-cap")]],
          [sym("store"), sym("i64"), sym("sb"), 112n, [sym("tc-load"), sym("arena-base")]],
          [sym("store"), sym("i64"), sym("sb"), 120n, [sym("tc-load"), sym("arena-depth")]],
          [sym("store"), sym("i64"), sym("sb"), 128n, [sym("tc-load"), sym("non-main")]],
          [sym("store"), sym("val"), sym("sb"), 136n, [sym("tc-load"), sym("mv-roots"), 0n]],
          [sym("store"), sym("val"), sym("sb"), 144n, [sym("tc-load"), sym("mv-roots"), 1n]],
          [sym("store"), sym("val"), sym("sb"), 152n, [sym("tc-load"), sym("mv-roots"), 2n]],
          [sym("store"), sym("val"), sym("sb"), 160n, [sym("tc-load"), sym("mv-roots"), 3n]],
          [sym("store"), sym("val"), sym("sb"), 168n, [sym("tc-load"), sym("root-stash")]],
          [sym("store"), sym("i64"), sym("sb"), 176n, [sym("tc-load"), sym("catch-top")]],
          [sym("store"), sym("i64"), sym("sb"), 184n, [sym("tc-load"), sym("mv-count")]],
          [sym("store"), sym("i64"), sym("sb"), 192n, [sym("tc-load"), sym("mv-marker")]],
          [sym("store"), sym("i64"), sym("sb"), 200n, sym("sc")],
          [sym("store"), sym("i64"), sym("sb"), 208n, [sym("tc-load"), sym("sandbox")]],
          [sym("store"), sym("i64"), sym("sb"), 216n, [sym("tc-load"), sym("sb-stack-limit")]],
          [
            sym("store"),
            sym("i64"),
            sym("sb"),
            224n,
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69632n]], 0n]
          ],
          [
            sym("store"),
            sym("i64"),
            sym("sb"),
            232n,
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 432n]], 0n]
          ],
          [
            sym("store"),
            sym("i64"),
            sym("sb"),
            240n,
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69648n]], 0n]
          ],
          [
            sym("store"),
            sym("i64"),
            sym("sb"),
            248n,
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69696n]], 0n]
          ],
          [
            sym("store"),
            sym("i64"),
            sym("sb"),
            2304n,
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69704n]], 0n]
          ],
          [
            sym("store"),
            sym("i64"),
            sym("sb"),
            2312n,
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69712n]], 0n]
          ],
          [
            sym("store"),
            sym("i64"),
            sym("sb"),
            2320n,
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69720n]], 0n]
          ],
          [
            sym("store"),
            sym("i64"),
            sym("sb"),
            2328n,
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69752n]], 0n]
          ],
          [
            sym("store"),
            sym("i64"),
            sym("sb"),
            2336n,
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69760n]], 0n]
          ],
          [
            sym("store"),
            sym("i64"),
            sym("sb"),
            2344n,
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69768n]], 0n]
          ],
          [
            sym("store"),
            sym("i64"),
            sym("sb"),
            2352n,
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69776n]], 0n]
          ],
          [
            sym("store"),
            sym("i64"),
            sym("sb"),
            2360n,
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69784n]], 0n]
          ],
          [
            sym("store"),
            sym("i64"),
            sym("sb"),
            2368n,
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69792n]], 0n]
          ],
          [sym("store"), sym("i64"), sym("sb"), 2376n, sym("is_nest")],
          [sym("store"), sym("i64"), sym("sb"), 2384n, [sym("tc-load"), sym("arena-epoch")]],
          [
            sym("let"),
            [[sym("ad"), sym("i64"), [sym("tc-load"), sym("arena-depth")]]],
            [
              sym("if"),
              [sym(">"), sym("ad"), 0n],
              [
                sym("let"),
                [[sym("cad"), sym("i64"), [sym("if"), [sym(">"), sym("ad"), 64n], 64n, sym("ad")]]],
                [
                  sym("memcpy"),
                  [sym("i64->ptr"), [sym("+"), sym("save_buf"), 256n]],
                  [sym("i64->ptr"), [sym("+"), sym("tc"), 63424n]],
                  [sym("shl"), sym("cad"), 5n]
                ],
                [
                  sym("if"),
                  [sym(">"), sym("cad"), 1n],
                  [
                    sym("memcpy"),
                    [sym("i64->ptr"), [sym("+"), sym("save_buf"), 2392n]],
                    [sym("i64->ptr"), [sym("+"), sym("tc"), 72192n]],
                    [sym("shl"), sym("cad"), 3n]
                  ]
                ]
              ]
            ]
          ],
          [
            sym("let"),
            [[sym("scp"), sym("ptr"), [sym("i64->ptr"), sym("sc")]]],
            [sym("hp-set"), [sym("load"), sym("i64"), sym("scp"), 0n]],
            [sym("hl-set"), [sym("load"), sym("i64"), sym("scp"), 8n]],
            [sym("tc-store"), sym("nursery-start"), [sym("load"), sym("i64"), sym("scp"), 0n]],
            [sym("tc-store"), sym("nursery-end"), [sym("load"), sym("i64"), sym("scp"), 8n]],
            [sym("tc-store"), sym("nursery-size"), [sym("load"), sym("i64"), sym("scp"), 16n]],
            [sym("tc-store"), sym("old-start"), [sym("load"), sym("i64"), sym("scp"), 24n]],
            [sym("tc-store"), sym("old-end"), [sym("load"), sym("i64"), sym("scp"), 32n]],
            [sym("tc-store"), sym("old-bump"), [sym("load"), sym("i64"), sym("scp"), 40n]],
            [sym("tc-store"), sym("old-alt-start"), 0n],
            [sym("tc-store"), sym("old-alt-end"), 0n],
            [sym("tc-store"), sym("remset-buf"), [sym("load"), sym("i64"), sym("scp"), 48n]],
            [sym("tc-store"), sym("remset-count"), 0n],
            [sym("tc-store"), sym("remset-cap"), [sym("load"), sym("i64"), sym("scp"), 56n]],
            [sym("tc-store"), sym("semi-size"), [sym("load"), sym("i64"), sym("scp"), 64n]],
            [sym("tc-store"), sym("arena-base"), 0n],
            [sym("tc-store"), sym("arena-depth"), 0n],
            [sym("tc-store"), sym("arena-epoch"), 0n],
            [sym("tc-store"), sym("non-main"), 2n],
            [sym("tc-store"), sym("sandbox"), 0n],
            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69632n]], 0n, sym("save_buf")],
            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 432n]], 0n, 0n],
            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69648n]], 0n, 0n],
            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69696n]], 0n, 0n],
            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69704n]], 0n, 0n],
            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69712n]], 0n, 0n],
            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69720n]], 0n, 0n],
            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69752n]], 0n, 0n],
            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69760n]], 0n, 0n],
            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69768n]], 0n, 0n],
            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69776n]], 0n, 0n],
            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69784n]], 0n, 0n],
            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69792n]], 0n, 0n],
            [sym("tc-store"), sym("catch-top"), 0n],
            [sym("tc-store"), sym("mv-count"), 0n],
            [sym("tc-store"), sym("mv-marker"), 0n],
            [sym("tc-store"), sym("mv-roots"), 0n, [null]],
            [sym("tc-store"), sym("mv-roots"), 1n, [null]],
            [sym("tc-store"), sym("mv-roots"), 2n, [null]],
            [sym("tc-store"), sym("mv-roots"), 3n, [null]],
            [sym("tc-store"), sym("root-stash"), [null]]
          ]
        ]
      ]
    ]
  ];
}

/** Part 9 of the work-steal pool routine bundle assembled by xa-air-rt-w2p-pool-routines: rt_w2p_pool_exit_steal .. rt_w2p_pool_dec_out (3 routines). */
// local
function xaAirRtW2pPoolPart09(): unknown {
  return [
    [
      sym("routine"),
      "rt_w2p_pool_exit_steal",
      [[sym("save_buf"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("sb"), sym("ptr"), [sym("i64->ptr"), sym("save_buf")]],
          [sym("sc"), sym("i64"), [sym("load"), sym("i64"), sym("sb"), 200n]],
          [sym("scp"), sym("ptr"), [sym("i64->ptr"), sym("sc")]],
          [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]]
        ],
        [
          sym("if"),
          [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69648n]], 0n], 0n],
          [sym("call-void"), "rt_w2p_sbin_release_all", 1n],
          [
            sym("progn"),
            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69704n]], 0n, 0n],
            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69712n]], 0n, 0n]
          ]
        ],
        [
          sym("if"),
          [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69720n]], 0n], 0n],
          [
            sym("progn"),
            [sym("call-void"), "rt_w1s_fut_weak_release_all", sym("tc"), 0n],
            [sym("call-void"), "rt_w2p_fut_drain_dead", sym("tc")],
            [sym("call-void"), "rt_w1s_fut_weak_unmap_tab", sym("tc")]
          ]
        ],
        [sym("store"), sym("i64"), sym("scp"), 0n, [sym("tc-load"), sym("nursery-start")]],
        [sym("store"), sym("i64"), sym("scp"), 8n, [sym("tc-load"), sym("nursery-end")]],
        [sym("store"), sym("i64"), sym("scp"), 16n, [sym("tc-load"), sym("nursery-size")]],
        [sym("store"), sym("i64"), sym("scp"), 24n, [sym("tc-load"), sym("old-start")]],
        [sym("store"), sym("i64"), sym("scp"), 32n, [sym("tc-load"), sym("old-end")]],
        [sym("store"), sym("i64"), sym("scp"), 40n, [sym("tc-load"), sym("old-start")]],
        [sym("store"), sym("i64"), sym("scp"), 48n, [sym("tc-load"), sym("remset-buf")]],
        [sym("store"), sym("i64"), sym("scp"), 56n, [sym("tc-load"), sym("remset-cap")]],
        [sym("store"), sym("i64"), sym("scp"), 64n, [sym("tc-load"), sym("semi-size")]],
        [
          sym("let"),
          [
            [sym("sa"), sym("i64"), [sym("tc-load"), sym("old-alt-start")]],
            [sym("se"), sym("i64"), [sym("tc-load"), sym("old-alt-end")]]
          ],
          [
            sym("if"),
            [
              sym("and"),
              [sym("!="), sym("sa"), 0n],
              [sym("u>"), sym("se"), sym("sa")],
              [sym("!="), sym("sa"), [sym("tc-load"), sym("nursery-start")]],
              [sym("!="), sym("sa"), [sym("tc-load"), sym("old-start")]]
            ],
            [sym("sys-void"), sym("munmap"), sym("sa"), [sym("-"), sym("se"), sym("sa")]]
          ]
        ],
        [sym("hp-set"), [sym("load"), sym("i64"), sym("sb"), 0n]],
        [sym("hl-set"), [sym("load"), sym("i64"), sym("sb"), 8n]],
        [sym("tc-store"), sym("nursery-start"), [sym("load"), sym("i64"), sym("sb"), 16n]],
        [sym("tc-store"), sym("nursery-end"), [sym("load"), sym("i64"), sym("sb"), 24n]],
        [sym("tc-store"), sym("nursery-size"), [sym("load"), sym("i64"), sym("sb"), 32n]],
        [sym("tc-store"), sym("old-start"), [sym("load"), sym("i64"), sym("sb"), 40n]],
        [sym("tc-store"), sym("old-end"), [sym("load"), sym("i64"), sym("sb"), 48n]],
        [sym("tc-store"), sym("old-bump"), [sym("load"), sym("i64"), sym("sb"), 56n]],
        [sym("tc-store"), sym("old-alt-start"), [sym("load"), sym("i64"), sym("sb"), 64n]],
        [sym("tc-store"), sym("old-alt-end"), [sym("load"), sym("i64"), sym("sb"), 72n]],
        [sym("tc-store"), sym("semi-size"), [sym("load"), sym("i64"), sym("sb"), 80n]],
        [sym("tc-store"), sym("remset-buf"), [sym("load"), sym("i64"), sym("sb"), 88n]],
        [sym("tc-store"), sym("remset-count"), [sym("load"), sym("i64"), sym("sb"), 96n]],
        [sym("tc-store"), sym("remset-cap"), [sym("load"), sym("i64"), sym("sb"), 104n]],
        [sym("tc-store"), sym("arena-base"), [sym("load"), sym("i64"), sym("sb"), 112n]],
        [sym("tc-store"), sym("arena-epoch"), [sym("load"), sym("i64"), sym("sb"), 2384n]],
        [
          sym("let"),
          [[sym("ad"), sym("i64"), [sym("load"), sym("i64"), sym("sb"), 120n]]],
          [sym("tc-store"), sym("arena-depth"), sym("ad")],
          [
            sym("if"),
            [sym(">"), sym("ad"), 0n],
            [
              sym("let"),
              [[sym("cad"), sym("i64"), [sym("if"), [sym(">"), sym("ad"), 64n], 64n, sym("ad")]]],
              [
                sym("memcpy"),
                [sym("i64->ptr"), [sym("+"), sym("tc"), 63424n]],
                [sym("i64->ptr"), [sym("+"), sym("save_buf"), 256n]],
                [sym("shl"), sym("cad"), 5n]
              ],
              [
                sym("if"),
                [sym(">"), sym("cad"), 1n],
                [
                  sym("memcpy"),
                  [sym("i64->ptr"), [sym("+"), sym("tc"), 72192n]],
                  [sym("i64->ptr"), [sym("+"), sym("save_buf"), 2392n]],
                  [sym("shl"), sym("cad"), 3n]
                ]
              ]
            ]
          ]
        ],
        [sym("tc-store"), sym("non-main"), [sym("load"), sym("i64"), sym("sb"), 128n]],
        [sym("tc-store"), sym("mv-roots"), 0n, [sym("load"), sym("val"), sym("sb"), 136n]],
        [sym("tc-store"), sym("mv-roots"), 1n, [sym("load"), sym("val"), sym("sb"), 144n]],
        [sym("tc-store"), sym("mv-roots"), 2n, [sym("load"), sym("val"), sym("sb"), 152n]],
        [sym("tc-store"), sym("mv-roots"), 3n, [sym("load"), sym("val"), sym("sb"), 160n]],
        [sym("tc-store"), sym("root-stash"), [sym("load"), sym("val"), sym("sb"), 168n]],
        [sym("tc-store"), sym("catch-top"), [sym("load"), sym("i64"), sym("sb"), 176n]],
        [sym("tc-store"), sym("mv-count"), [sym("load"), sym("i64"), sym("sb"), 184n]],
        [sym("tc-store"), sym("mv-marker"), [sym("load"), sym("i64"), sym("sb"), 192n]],
        [sym("tc-store"), sym("sandbox"), [sym("load"), sym("i64"), sym("sb"), 208n]],
        [sym("tc-store"), sym("sb-stack-limit"), [sym("load"), sym("i64"), sym("sb"), 216n]],
        [
          sym("store"),
          sym("i64"),
          [sym("i64->ptr"), [sym("+"), sym("tc"), 69632n]],
          0n,
          [sym("load"), sym("i64"), sym("sb"), 224n]
        ],
        [
          sym("store"),
          sym("i64"),
          [sym("i64->ptr"), [sym("+"), sym("tc"), 432n]],
          0n,
          [sym("load"), sym("i64"), sym("sb"), 232n]
        ],
        [
          sym("store"),
          sym("i64"),
          [sym("i64->ptr"), [sym("+"), sym("tc"), 69648n]],
          0n,
          [sym("load"), sym("i64"), sym("sb"), 240n]
        ],
        [
          sym("store"),
          sym("i64"),
          [sym("i64->ptr"), [sym("+"), sym("tc"), 69696n]],
          0n,
          [sym("load"), sym("i64"), sym("sb"), 248n]
        ],
        [
          sym("store"),
          sym("i64"),
          [sym("i64->ptr"), [sym("+"), sym("tc"), 69704n]],
          0n,
          [sym("load"), sym("i64"), sym("sb"), 2304n]
        ],
        [
          sym("store"),
          sym("i64"),
          [sym("i64->ptr"), [sym("+"), sym("tc"), 69712n]],
          0n,
          [sym("load"), sym("i64"), sym("sb"), 2312n]
        ],
        [
          sym("store"),
          sym("i64"),
          [sym("i64->ptr"), [sym("+"), sym("tc"), 69720n]],
          0n,
          [sym("load"), sym("i64"), sym("sb"), 2320n]
        ],
        [
          sym("store"),
          sym("i64"),
          [sym("i64->ptr"), [sym("+"), sym("tc"), 69752n]],
          0n,
          [sym("load"), sym("i64"), sym("sb"), 2328n]
        ],
        [
          sym("store"),
          sym("i64"),
          [sym("i64->ptr"), [sym("+"), sym("tc"), 69760n]],
          0n,
          [sym("load"), sym("i64"), sym("sb"), 2336n]
        ],
        [
          sym("store"),
          sym("i64"),
          [sym("i64->ptr"), [sym("+"), sym("tc"), 69768n]],
          0n,
          [sym("load"), sym("i64"), sym("sb"), 2344n]
        ],
        [
          sym("store"),
          sym("i64"),
          [sym("i64->ptr"), [sym("+"), sym("tc"), 69776n]],
          0n,
          [sym("load"), sym("i64"), sym("sb"), 2352n]
        ],
        [
          sym("store"),
          sym("i64"),
          [sym("i64->ptr"), [sym("+"), sym("tc"), 69784n]],
          0n,
          [sym("load"), sym("i64"), sym("sb"), 2360n]
        ],
        [
          sym("store"),
          sym("i64"),
          [sym("i64->ptr"), [sym("+"), sym("tc"), 69792n]],
          0n,
          [sym("load"), sym("i64"), sym("sb"), 2368n]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w2p_pool_enc_out",
      [[sym("v"), sym("val")]],
      sym("->"),
      [sym("i64")],
      [
        sym("let"),
        [[sym("w"), sym("i64"), [sym("val->i64"), sym("v")]]],
        [
          sym("if"),
          [sym("or"), [sym("=="), [sym("and"), sym("w"), 7n], 0n], [sym("=="), sym("w"), 7n]],
          [sym("ret"), sym("w")]
        ],
        [
          sym("let-mv"),
          [[sym("m"), sym("i64")], [sym("st"), sym("i64")]],
          [sym("call"), "rt_w2p_xfer_pack", sym("v")],
          [sym("if"), [sym("=="), sym("m"), 0n], [sym("call-void"), "rt_w2p_xfer_raise", sym("st")]],
          [sym("ret"), [sym("or"), sym("m"), 1n]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w2p_pool_dec_out",
      [[sym("enc"), sym("i64")], [sym("keep"), sym("i64")]],
      sym("->"),
      [sym("val")],
      [
        sym("if"),
        [sym("or"), [sym("=="), [sym("and"), sym("enc"), 7n], 0n], [sym("=="), sym("enc"), 7n]],
        [sym("ret"), [sym("i64->val"), sym("enc")]]
      ],
      [
        sym("let*"),
        [
          [sym("msg"), sym("i64"), [sym("and"), sym("enc"), -8n]],
          [sym("v"), sym("val"), [sym("call"), "rt_w2p_xfer_unpack", sym("msg")]]
        ],
        [sym("if"), [sym("=="), sym("keep"), 0n], [sym("call-void"), "rt_w2p_msg_free", sym("msg")]],
        [sym("ret"), sym("v")]
      ]
    ]
  ];
}

/** Part 10 of the work-steal pool routine bundle assembled by xa-air-rt-w2p-pool-routines: rt_w2p_pool_check_traps .. rt_w2p_is_ok_sym (5 routines). */
// local
function xaAirRtW2pPoolPart10(): unknown {
  return [
    [
      sym("routine"),
      "rt_w2p_pool_check_traps",
      [
        [sym("out_arr"), sym("i64")],
        [sym("n"), sym("i64")],
        [sym("free_job"), sym("i64")],
        [sym("job"), sym("i64")],
        [sym("lock_addr"), sym("i64")]
      ],
      sym("->"),
      null,
      [
        sym("let"),
        [[sym("i"), sym("i64"), 0n], [sym("found"), sym("i64"), -1n]],
        [
          sym("while"),
          [sym("<"), sym("i"), sym("n")],
          [
            sym("let"),
            [
              [
                sym("e"),
                sym("i64"),
                [
                  sym("load-acq"),
                  sym("i64"),
                  [sym("i64->ptr"), [sym("+"), sym("out_arr"), [sym("shl"), sym("i"), 3n]]],
                  0n
                ]
              ]
            ],
            [
              sym("if"),
              [sym("=="), [sym("and"), sym("e"), 7n], 3n],
              [sym("progn"), [sym("set!"), sym("found"), sym("i")], [sym("break")]]
            ]
          ],
          [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
        ],
        [sym("if"), [sym("<"), sym("found"), 0n], [sym("ret")]],
        [
          sym("let"),
          [
            [
              sym("err_enc"),
              sym("i64"),
              [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("out_arr")], sym("found"), 8n, 0n]
            ],
            [sym("j"), sym("i64"), 0n]
          ],
          [
            sym("while"),
            [sym("<"), sym("j"), sym("n")],
            [
              sym("if"),
              [sym("!="), sym("j"), sym("found")],
              [
                sym("let"),
                [
                  [
                    sym("e"),
                    sym("i64"),
                    [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("out_arr")], sym("j"), 8n, 0n]
                  ]
                ],
                [
                  sym("if"),
                  [
                    sym("or"),
                    [sym("=="), [sym("and"), sym("e"), 7n], 1n],
                    [sym("=="), [sym("and"), sym("e"), 7n], 3n]
                  ],
                  [sym("call-void"), "rt_w2p_msg_free", [sym("and"), sym("e"), -8n]]
                ]
              ]
            ],
            [sym("set!"), sym("j"), [sym("+"), sym("j"), 1n]]
          ],
          [
            sym("if"),
            [sym("!="), sym("free_job"), 0n],
            [
              sym("sys-void"),
              sym("munmap"),
              sym("job"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 48n]
            ]
          ],
          [
            sym("if"),
            [sym("!="), sym("lock_addr"), 0n],
            [
              sym("progn"),
              [sym("call-void"), "rt_w2p_tc_lock_clr", 12n],
              [sym("call-void"), "rt_spin_unlock", sym("lock_addr")]
            ]
          ],
          [
            sym("let"),
            [
              [sym("one"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8n]]],
              [sym("tcr"), sym("i64"), [sym("tc-load"), sym("base")]]
            ],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("one")], 0n, sym("err_enc")],
            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tcr"), 69656n]], 0n, 0n],
            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tcr"), 69664n]], 0n, 0n],
            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tcr"), 69672n]], 0n, sym("one")],
            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tcr"), 69680n]], 0n, 1n],
            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tcr"), 69688n]], 0n, 0n]
          ],
          [
            sym("let*"),
            [
              [sym("err_msg"), sym("val"), [sym("call"), "rt_w2p_pool_dec_out", sym("err_enc"), 0n]],
              [sym("_clr"), sym("i64"), [sym("call"), "rt_w2p_pool_rec_clear"]],
              [
                sym("emsg"),
                sym("val"),
                [
                  sym("if"),
                  [sym("=="), [sym("and"), [sym("val->i64"), sym("err_msg")], 7n], 2n],
                  sym("err_msg"),
                  [sym("call"), "rt_b_format_sexp", sym("err_msg")]
                ]
              ],
              [sym("av"), sym("ptr"), [sym("alloca"), 8n]]
            ],
            [sym("store"), sym("val"), sym("av"), 0n, sym("emsg")],
            [sym("call-void"), "rt_b_error", 1n, sym("av")]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w2p_pfold_take_err",
      [
        [sym("res_arr"), sym("i64")],
        [sym("errj"), sym("i64")],
        [sym("nchunks"), sym("i64")],
        [sym("mbytes"), sym("i64")],
        [sym("job"), sym("i64")]
      ],
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [
          [
            sym("err_enc"),
            sym("i64"),
            [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("res_arr")], sym("errj"), 8n, 0n]
          ],
          [sym("j"), sym("i64"), [sym("+"), sym("errj"), 1n]]
        ],
        [sym("storex"), sym("i64"), [sym("i64->ptr"), sym("res_arr")], sym("errj"), 8n, 0n, 0n],
        [
          sym("while"),
          [sym("<"), sym("j"), sym("nchunks")],
          [
            sym("let"),
            [
              [
                sym("e"),
                sym("i64"),
                [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("res_arr")], sym("j"), 8n, 0n]
              ]
            ],
            [
              sym("if"),
              [
                sym("or"),
                [sym("=="), [sym("and"), sym("e"), 7n], 1n],
                [sym("=="), [sym("and"), sym("e"), 7n], 3n]
              ],
              [sym("call-void"), "rt_w2p_msg_free", [sym("and"), sym("e"), -8n]]
            ],
            [sym("storex"), sym("i64"), [sym("i64->ptr"), sym("res_arr")], sym("j"), 8n, 0n, 0n]
          ],
          [sym("set!"), sym("j"), [sym("+"), sym("j"), 1n]]
        ],
        [
          sym("if"),
          [sym("!="), sym("mbytes"), 0n],
          [sym("sys-void"), sym("munmap"), sym("job"), sym("mbytes")]
        ],
        [
          sym("let"),
          [
            [sym("one"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8n]]],
            [sym("tcr"), sym("i64"), [sym("tc-load"), sym("base")]]
          ],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("one")], 0n, sym("err_enc")],
          [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tcr"), 69656n]], 0n, 0n],
          [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tcr"), 69664n]], 0n, 0n],
          [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tcr"), 69672n]], 0n, sym("one")],
          [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tcr"), 69680n]], 0n, 1n],
          [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tcr"), 69688n]], 0n, 0n]
        ],
        [
          sym("let*"),
          [
            [sym("err_msg"), sym("val"), [sym("call"), "rt_w2p_pool_dec_out", sym("err_enc"), 0n]],
            [sym("_clr"), sym("i64"), [sym("call"), "rt_w2p_pool_rec_clear"]]
          ],
          [sym("ret"), sym("err_msg")]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w2p_pool_rec_clear",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]]],
        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69656n]], 0n, 0n],
        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69664n]], 0n, 0n],
        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69672n]], 0n, 0n],
        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69680n]], 0n, 0n],
        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69688n]], 0n, 0n],
        [sym("ret"), 0n]
      ]
    ],
    [
      sym("routine"),
      "rt_w2p_pool_prep_job",
      [[sym("kind"), sym("i64")], [sym("n"), sym("i64")], [sym("lock_to_unlk"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("j"), sym("i64"), 0n],
          [sym("in_a"), sym("i64"), 0n],
          [sym("out_a"), sym("i64"), 0n],
          [sym("mbytes"), sym("i64"), 0n]
        ],
        [
          sym("if"),
          [sym("<="), sym("n"), 126n],
          [
            sym("progn"),
            [sym("set!"), sym("j"), [sym("sym-addr"), "rt_pool_l0_inline_job"]],
            [sym("set!"), sym("in_a"), [sym("+"), sym("j"), 64n]],
            [sym("set!"), sym("out_a"), [sym("+"), sym("j"), 1088n]]
          ],
          [
            sym("progn"),
            [
              sym("if"),
              [sym("u>"), sym("n"), 1048576n],
              [
                sym("progn"),
                [
                  sym("if"),
                  [sym("!="), sym("lock_to_unlk"), 0n],
                  [
                    sym("progn"),
                    [sym("call-void"), "rt_w2p_tc_lock_clr", 4n],
                    [sym("call-void"), "rt_spin_unlock", sym("lock_to_unlk")]
                  ]
                ],
                [sym("call-void"), "rt_prim_oob"],
                [sym("ret"), 0n]
              ]
            ],
            [sym("set!"), sym("mbytes"), [sym("and"), [sym("+"), [sym("shl"), sym("n"), 4n], 4159n], -4096n]],
            [sym("set!"), sym("j"), [sym("sys"), sym("mmap"), 0n, sym("mbytes"), 3n, 34n, -1n, 0n]],
            [
              sym("if"),
              [sym("or"), [sym("<="), sym("j"), 0n], [sym("u>"), sym("j"), -4096n]],
              [
                sym("progn"),
                [
                  sym("if"),
                  [sym("!="), sym("lock_to_unlk"), 0n],
                  [
                    sym("progn"),
                    [sym("call-void"), "rt_w2p_tc_lock_clr", 4n],
                    [sym("call-void"), "rt_spin_unlock", sym("lock_to_unlk")]
                  ]
                ],
                [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2p_msg_clone_err"]],
                [sym("ret"), 0n]
              ]
            ],
            [sym("set!"), sym("in_a"), [sym("+"), sym("j"), 64n]],
            [sym("set!"), sym("out_a"), [sym("+"), sym("in_a"), [sym("shl"), sym("n"), 3n]]]
          ]
        ],
        [
          sym("let"),
          [[sym("jp"), sym("ptr"), [sym("i64->ptr"), sym("j")]]],
          [sym("store"), sym("i64"), sym("jp"), 0n, sym("kind")],
          [sym("store"), sym("i64"), sym("jp"), 8n, sym("n")],
          [sym("store"), sym("i64"), sym("jp"), 16n, 0n],
          [sym("store"), sym("i64"), sym("jp"), 24n, 0n],
          [sym("store"), sym("i64"), sym("jp"), 32n, sym("in_a")],
          [sym("store"), sym("i64"), sym("jp"), 40n, sym("out_a")],
          [sym("store"), sym("i64"), sym("jp"), 48n, sym("mbytes")],
          [sym("store"), sym("val"), sym("jp"), 56n, [null]],
          [
            sym("memset"),
            [sym("i64->ptr"), sym("out_a")],
            [sym("trunc"), sym("i8"), 0n],
            [sym("shl"), sym("n"), 3n]
          ],
          [sym("ret"), sym("j")]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w2p_pool_enc_entry",
      null,
      sym("->"),
      [sym("val")],
      [
        sym("let*"),
        [
          [sym("self"), sym("val"), [sym("clo-self")]],
          [sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("self")], 4n]]],
          [sym("payload"), sym("val"), [sym("load"), sym("val"), sym("sp"), 40n]],
          [
            sym("is_err"),
            sym("i64"),
            [sym("sar"), [sym("val->i64"), [sym("load"), sym("val"), sym("sp"), 48n]], 3n]
          ],
          [sym("enc_box"), sym("val"), [sym("load"), sym("val"), sym("sp"), 56n]],
          [sym("enc"), sym("i64"), 0n]
        ],
        [
          sym("if"),
          [sym("=="), sym("is_err"), 0n],
          [sym("set!"), sym("enc"), [sym("call"), "rt_w2p_pool_enc_out", sym("payload")]],
          [
            sym("let-mv"),
            [[sym("e"), sym("i64")], [sym("eok"), sym("i64")]],
            [sym("call"), "rt_w2p_pool_try_enc", sym("payload"), 1n],
            [sym("set!"), sym("enc"), sym("e")]
          ]
        ],
        [
          sym("store"),
          sym("i64"),
          [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("enc_box")], 5n]],
          16n,
          sym("enc")
        ],
        [sym("ret"), [sym("true")]]
      ]
    ],
    [
      sym("routine"),
      "rt_w2p_is_ok_sym",
      [[sym("x"), sym("val")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("w"), sym("i64"), [sym("val->i64"), sym("x")]]],
        [sym("if"), [sym("!="), [sym("and"), sym("w"), 7n], 3n], [sym("ret"), 0n]],
        [
          sym("let*"),
          [
            [sym("sn"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), sym("w"), 3n]], 8n]],
            [sym("sw"), sym("i64"), [sym("val->i64"), sym("sn")]]
          ],
          [sym("if"), [sym("!="), [sym("and"), sym("sw"), 7n], 2n], [sym("ret"), 0n]],
          [
            sym("let"),
            [[sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), sym("sw"), 2n]]]],
            [sym("if"), [sym("!="), [sym("load"), sym("i64"), sym("sp"), 8n], 2n], [sym("ret"), 0n]],
            [
              sym("ret"),
              [
                sym("select"),
                [sym("=="), [sym("zext"), sym("i64"), [sym("load"), sym("i16"), sym("sp"), 16n]], 27503n],
                1n,
                0n
              ]
            ]
          ]
        ]
      ]
    ]
  ];
}

/** Part 11 of the work-steal pool routine bundle assembled by xa-air-rt-w2p-pool-routines: rt_w2p_pool_try_enc_opt .. rt_w2p_fut_build_clo (5 routines). */
// local
function xaAirRtW2pPoolPart11(): unknown {
  return [
    [
      sym("routine"),
      "rt_w2p_pool_try_enc_opt",
      [[sym("payload"), sym("val")], [sym("is_err"), sym("i64")], [sym("allow_small"), sym("i64")]],
      sym("->"),
      [sym("i64"), sym("i64")],
      [
        sym("if"),
        [sym("=="), sym("is_err"), 0n],
        [
          sym("let"),
          [[sym("pw"), sym("i64"), [sym("val->i64"), sym("payload")]]],
          [
            sym("if"),
            [sym("or"), [sym("=="), [sym("and"), sym("pw"), 7n], 0n], [sym("=="), sym("pw"), 7n]],
            [sym("ret"), sym("pw"), 1n]
          ]
        ]
      ],
      [
        sym("let-mv"),
        [[sym("msg"), sym("i64")], [sym("st"), sym("i64")]],
        [sym("call"), "rt_w2p_xfer_pack_opt", sym("payload"), sym("allow_small")],
        [
          sym("if"),
          [sym("!="), sym("msg"), 0n],
          [sym("ret"), [sym("or"), sym("msg"), [sym("if"), [sym("=="), sym("is_err"), 0n], 1n, 3n]], 1n]
        ],
        [sym("if"), [sym("=="), sym("st"), 2n], [sym("ret"), 3n, 0n]],
        [
          sym("let"),
          [[sym("why"), sym("val"), [sym("call"), "rt_w2p_xfer_fail_msg", sym("st")]]],
          [
            sym("let-mv"),
            [[sym("fmsg"), sym("i64")], [sym("fst"), sym("i64")]],
            [sym("call"), "rt_w2p_xfer_pack_opt", sym("why"), sym("allow_small")],
            [sym("ret"), [sym("or"), sym("fmsg"), 3n], 0n]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w2p_pool_try_enc",
      [[sym("payload"), sym("val")], [sym("is_err"), sym("i64")]],
      sym("->"),
      [sym("i64"), sym("i64")],
      [sym("tailcall"), "rt_w2p_pool_try_enc_opt", sym("payload"), sym("is_err"), 0n]
    ],
    [
      sym("routine"),
      "rt_pool_exec_task",
      [[sym("job"), sym("i64")], [sym("idx"), sym("i64")]],
      sym("->"),
      null,
      [
        sym("let*"),
        [
          [sym("jp"), sym("ptr"), [sym("i64->ptr"), sym("job")]],
          [sym("kind"), sym("i64"), [sym("load"), sym("i64"), sym("jp"), 0n]],
          [sym("in_a"), sym("i64"), [sym("load"), sym("i64"), sym("jp"), 32n]],
          [sym("wclo"), sym("val"), [null]]
        ],
        [
          sym("if"),
          [sym("=="), sym("kind"), 5n],
          [
            sym("let"),
            [
              [
                sym("msg"),
                sym("i64"),
                [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("in_a")], sym("idx"), 8n, 0n]
              ]
            ],
            [
              sym("if"),
              [sym("!="), sym("msg"), 0n],
              [
                sym("let"),
                [
                  [
                    sym("dst"),
                    sym("i64"),
                    [
                      sym("loadx"),
                      sym("i64"),
                      [sym("i64->ptr"), [sym("load"), sym("i64"), sym("jp"), 40n]],
                      sym("idx"),
                      8n,
                      0n
                    ]
                  ],
                  [sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("msg")], 32n]]
                ],
                [
                  sym("memcpy"),
                  [sym("i64->ptr"), sym("dst")],
                  [sym("i64->ptr"), [sym("+"), sym("msg"), 48n]],
                  sym("n")
                ],
                [sym("call"), "rt_w2p_xf_reloc_range", sym("dst"), sym("n")]
              ]
            ],
            [sym("ret")]
          ]
        ],
        [
          sym("if"),
          [sym("=="), sym("kind"), 0n],
          [
            sym("let"),
            [
              [sym("fn"), sym("val"), [sym("load"), sym("val"), sym("jp"), 56n]],
              [
                sym("el"),
                sym("val"),
                [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("in_a")], sym("idx"), 8n, 0n]
              ]
            ],
            [
              sym("set!"),
              sym("wclo"),
              [sym("call"), "rt_alloc_clo", [sym("sym-addr"), "rt_w2p_apply1_entry"], 0n, 2n, [null]]
            ],
            [
              sym("store"),
              sym("val"),
              [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("wclo")], 4n]],
              40n,
              sym("fn")
            ],
            [
              sym("store"),
              sym("val"),
              [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("wclo")], 4n]],
              48n,
              sym("el")
            ]
          ],
          [
            sym("if"),
            [sym("=="), sym("kind"), 1n],
            [
              sym("set!"),
              sym("wclo"),
              [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("in_a")], sym("idx"), 8n, 0n]
            ],
            [
              sym("if"),
              [sym("=="), sym("kind"), 3n],
              [
                sym("let*"),
                [
                  [
                    sym("bounds"),
                    sym("i64"),
                    [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("in_a")], sym("idx"), 8n, 0n]
                  ],
                  [sym("lo"), sym("i64"), [sym("shr"), sym("bounds"), 32n]],
                  [sym("hi"), sym("i64"), [sym("and"), sym("bounds"), 4294967295n]],
                  [sym("fn"), sym("val"), [sym("load"), sym("val"), sym("jp"), 56n]],
                  [sym("vv"), sym("val"), [sym("load"), sym("val"), sym("jp"), 24n]]
                ],
                [
                  sym("set!"),
                  sym("wclo"),
                  [sym("call"), "rt_alloc_clo", [sym("sym-addr"), "rt_w2p_pmap_chunk_entry"], 0n, 4n, [null]]
                ],
                [
                  sym("store"),
                  sym("val"),
                  [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("wclo")], 4n]],
                  40n,
                  sym("fn")
                ],
                [
                  sym("store"),
                  sym("val"),
                  [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("wclo")], 4n]],
                  48n,
                  sym("vv")
                ],
                [
                  sym("store"),
                  sym("val"),
                  [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("wclo")], 4n]],
                  56n,
                  [sym("fix-word"), [sym("shl"), sym("lo"), 3n]]
                ],
                [
                  sym("store"),
                  sym("val"),
                  [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("wclo")], 4n]],
                  64n,
                  [sym("fix-word"), [sym("shl"), sym("hi"), 3n]]
                ]
              ],
              [
                sym("let*"),
                [
                  [
                    sym("bounds"),
                    sym("i64"),
                    [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("in_a")], sym("idx"), 8n, 0n]
                  ],
                  [sym("lo"), sym("i64"), [sym("shr"), sym("bounds"), 32n]],
                  [sym("hi"), sym("i64"), [sym("and"), sym("bounds"), 4294967295n]],
                  [sym("mfn"), sym("val"), [sym("load"), sym("val"), sym("jp"), 56n]],
                  [sym("ctxp"), sym("ptr"), [sym("i64->ptr"), [sym("load"), sym("i64"), sym("jp"), 24n]]],
                  [sym("xs"), sym("val"), [sym("load"), sym("val"), sym("ctxp"), 0n]],
                  [sym("comb"), sym("val"), [sym("load"), sym("val"), sym("ctxp"), 8n]],
                  [sym("init_v"), sym("val"), [sym("load"), sym("val"), sym("ctxp"), 16n]]
                ],
                [
                  sym("set!"),
                  sym("wclo"),
                  [sym("call"), "rt_alloc_clo", [sym("sym-addr"), "rt_w2p_pfold_chunk_entry"], 0n, 6n, [null]]
                ],
                [
                  sym("store"),
                  sym("val"),
                  [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("wclo")], 4n]],
                  40n,
                  sym("mfn")
                ],
                [
                  sym("store"),
                  sym("val"),
                  [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("wclo")], 4n]],
                  48n,
                  sym("comb")
                ],
                [
                  sym("store"),
                  sym("val"),
                  [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("wclo")], 4n]],
                  56n,
                  sym("init_v")
                ],
                [
                  sym("store"),
                  sym("val"),
                  [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("wclo")], 4n]],
                  64n,
                  sym("xs")
                ],
                [
                  sym("store"),
                  sym("val"),
                  [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("wclo")], 4n]],
                  72n,
                  [sym("fix-word"), [sym("shl"), sym("lo"), 3n]]
                ],
                [
                  sym("store"),
                  sym("val"),
                  [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("wclo")], 4n]],
                  80n,
                  [sym("fix-word"), [sym("shl"), sym("hi"), 3n]]
                ]
              ]
            ]
          ]
        ],
        [
          sym("let*"),
          [
            [sym("res"), sym("val"), [sym("call-rt"), "rt_b_xa_try", sym("wclo")]],
            [sym("rp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("res")], 5n]]],
            [sym("tag"), sym("val"), [sym("load"), sym("val"), sym("rp"), 16n]],
            [sym("payload"), sym("val"), [sym("load"), sym("val"), sym("rp"), 24n]],
            [
              sym("is_err"),
              sym("i64"),
              [sym("if"), [sym("!="), [sym("call"), "rt_w2p_is_ok_sym", sym("tag")], 0n], 0n, 1n]
            ],
            [sym("pw"), sym("i64"), [sym("val->i64"), sym("payload")]]
          ],
          [
            sym("if"),
            [
              sym("and"),
              [sym("=="), sym("is_err"), 0n],
              [sym("or"), [sym("=="), [sym("and"), sym("pw"), 7n], 0n], [sym("=="), sym("pw"), 7n]]
            ],
            [
              sym("let"),
              [[sym("out_a"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 40n]]],
              [
                sym("store-rel"),
                sym("i64"),
                [sym("i64->ptr"), [sym("+"), sym("out_a"), [sym("shl"), sym("idx"), 3n]]],
                0n,
                sym("pw")
              ],
              [sym("call-void"), "rt_w2p_pool_reset_scratch"]
            ],
            [
              sym("let-mv"),
              [[sym("enc"), sym("i64")], [sym("eok"), sym("i64")]],
              [sym("call"), "rt_w2p_pool_try_enc_opt", sym("payload"), sym("is_err"), 1n],
              [
                sym("let"),
                [[sym("out_a"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 40n]]],
                [
                  sym("store-rel"),
                  sym("i64"),
                  [sym("i64->ptr"), [sym("+"), sym("out_a"), [sym("shl"), sym("idx"), 3n]]],
                  0n,
                  sym("enc")
                ]
              ],
              [sym("call-void"), "rt_w2p_pool_reset_scratch"]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w2p_fut_release_blk",
      [[sym("blk"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [sym("if"), [sym("<="), sym("blk"), 2n], [sym("ret")]],
      [
        sym("let"),
        [
          [
            sym("old"),
            sym("i64"),
            [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("blk"), 56n]], 0n, -1n]
          ]
        ],
        [
          sym("if"),
          [sym("=="), sym("old"), 1n],
          [
            sym("let"),
            [
              [
                sym("enc"),
                sym("i64"),
                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("blk"), 40n]], 0n]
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
              [sym("i64->ptr"), sym("blk")],
              8n,
              [sym("if"), [sym("=="), [sym("arch-id")], 1n], 16384n, 4096n]
            ],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("blk")], 16n, 0n],
            [sym("call-void"), "rt_w2p_msg_free", sym("blk")]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w2p_fut_build_clo",
      [[sym("blk"), sym("i64")], [sym("clear_env_first"), sym("i64")]],
      sym("->"),
      [sym("val")],
      [
        sym("let*"),
        [
          [sym("bp"), sym("ptr"), [sym("i64->ptr"), sym("blk")]],
          [
            sym("env_msg"),
            sym("i64"),
            [
              sym("if"),
              [sym("!="), sym("clear_env_first"), 0n],
              [sym("xchg"), sym("i64"), sym("bp"), 32n, 0n],
              [sym("load"), sym("i64"), sym("bp"), 32n]
            ]
          ],
          [sym("env_lst"), sym("val"), [null]]
        ],
        [
          sym("if"),
          [sym("!="), sym("env_msg"), 0n],
          [
            sym("let"),
            [[sym("ev"), sym("val"), [sym("call"), "rt_w2p_xfer_unpack", sym("env_msg")]]],
            [
              sym("if"),
              [sym("=="), sym("clear_env_first"), 0n],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("blk")], 32n, 0n]
            ],
            [sym("call-void"), "rt_w2p_msg_free", sym("env_msg")],
            [sym("set!"), sym("env_lst"), sym("ev")]
          ]
        ],
        [
          sym("let*"),
          [
            [sym("bp2"), sym("ptr"), [sym("i64->ptr"), sym("blk")]],
            [sym("fn_p"), sym("i64"), [sym("load"), sym("i64"), sym("bp2"), 8n]],
            [sym("ar"), sym("i64"), [sym("load"), sym("i64"), sym("bp2"), 16n]],
            [sym("nenv"), sym("i64"), [sym("load"), sym("i64"), sym("bp2"), 24n]],
            [
              sym("sv"),
              sym("val"),
              [
                sym("if"),
                [sym("=="), [sym("and"), [sym("val->i64"), sym("env_lst")], 7n], 1n],
                [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("env_lst")], 1n]], 8n],
                [null]
              ]
            ],
            [
              sym("clo"),
              sym("val"),
              [sym("call"), "rt_alloc_clo", sym("fn_p"), sym("ar"), sym("nenv"), sym("sv")]
            ],
            [
              sym("cur"),
              sym("val"),
              [
                sym("if"),
                [sym("=="), [sym("and"), [sym("val->i64"), sym("env_lst")], 7n], 1n],
                [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("env_lst")], 1n]], 16n],
                [null]
              ]
            ],
            [sym("i"), sym("i64"), 0n]
          ],
          [
            sym("while"),
            [sym("<"), sym("i"), sym("nenv")],
            [
              sym("if"),
              [sym("=="), [sym("and"), [sym("val->i64"), sym("cur")], 7n], 1n],
              [
                sym("let"),
                [
                  [
                    sym("ev"),
                    sym("val"),
                    [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cur")], 1n]], 8n]
                  ],
                  [
                    sym("nx"),
                    sym("val"),
                    [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cur")], 1n]], 16n]
                  ]
                ],
                [
                  sym("call-void"),
                  "rt_rem_slot",
                  [sym("+"), [sym("-"), [sym("val->i64"), sym("clo")], 4n], [sym("+"), 40n, [sym("*"), sym("i"), 8n]]],
                  [sym("val->i64"), sym("ev")]
                ],
                [sym("set!"), sym("cur"), sym("nx")]
              ]
            ],
            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
          ],
          [sym("ret"), sym("clo")]
        ]
      ]
    ]
  ];
}

/** Part 12 of the work-steal pool routine bundle assembled by xa-air-rt-w2p-pool-routines: rt_w2p_fut_run_entry .. rt_w2p_exec_future_inline_try (3 routines). */
// local
function xaAirRtW2pPoolPart12(): unknown {
  return [
    [
      sym("routine"),
      "rt_w2p_fut_run_entry",
      null,
      sym("->"),
      [sym("val")],
      [
        sym("let*"),
        [
          [sym("self"), sym("val"), [sym("clo-self")]],
          [
            sym("blk"),
            sym("i64"),
            [
              sym("val->i64"),
              [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("self")], 4n]], 40n]
            ]
          ],
          [sym("clo"), sym("val"), [sym("call"), "rt_w2p_fut_build_clo", sym("blk"), 0n]]
        ],
        [sym("ret"), [sym("call-rt"), "rt_call_clo", sym("clo"), 0n, 0n]]
      ]
    ],
    [
      sym("routine"),
      "rt_pool_exec_future",
      [[sym("blk"), sym("i64")]],
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [
          [
            sym("wclo"),
            sym("val"),
            [sym("call"), "rt_alloc_clo", [sym("sym-addr"), "rt_w2p_fut_run_entry"], 0n, 1n, [null]]
          ]
        ],
        [
          sym("store"),
          sym("val"),
          [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("wclo")], 4n]],
          40n,
          [sym("i64->val"), sym("blk")]
        ],
        [
          sym("let*"),
          [
            [sym("res"), sym("val"), [sym("call"), "rt_w2p_try_fresh_arena", sym("wclo")]],
            [sym("left"), sym("i64"), [sym("xchg"), sym("i64"), [sym("i64->ptr"), sym("blk")], 32n, 0n]]
          ],
          [sym("if"), [sym("!="), sym("left"), 0n], [sym("call-void"), "rt_w2p_msg_free", sym("left")]],
          [
            sym("let*"),
            [
              [sym("rp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("res")], 5n]]],
              [sym("tag"), sym("val"), [sym("load"), sym("val"), sym("rp"), 16n]],
              [sym("payload"), sym("val"), [sym("load"), sym("val"), sym("rp"), 24n]],
              [
                sym("is_err"),
                sym("i64"),
                [sym("if"), [sym("!="), [sym("call"), "rt_w2p_is_ok_sym", sym("tag")], 0n], 0n, 1n]
              ]
            ],
            [
              sym("let-mv"),
              [[sym("enc"), sym("i64")], [sym("eok"), sym("i64")]],
              [sym("call"), "rt_w2p_pool_try_enc", sym("payload"), sym("is_err")],
              [
                sym("if"),
                [sym("and"), [sym("=="), sym("is_err"), 0n], [sym("!="), sym("eok"), 0n]],
                [
                  sym("progn"),
                  [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("blk")], 40n, sym("enc")],
                  [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("blk")], 0n, 2n],
                  [sym("sys-void"), sym("futex"), sym("blk"), 129n, 2147483647n, 0n, 0n, 0n],
                  [sym("call-void"), "rt_w2p_fut_release_blk", sym("blk")],
                  [sym("ret"), sym("payload")]
                ],
                [
                  sym("progn"),
                  [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("blk")], 40n, sym("enc")],
                  [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("blk")], 0n, 3n],
                  [sym("sys-void"), sym("futex"), sym("blk"), 129n, 2147483647n, 0n, 0n, 0n],
                  [sym("call-void"), "rt_w2p_fut_release_blk", sym("blk")],
                  [sym("ret"), sym("payload")]
                ]
              ]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w2p_exec_future_inline_try",
      [[sym("blk"), sym("i64")], [sym("prev_blk"), sym("i64")]],
      sym("->"),
      [sym("val")],
      [
        sym("let*"),
        [
          [sym("clo"), sym("val"), [sym("call"), "rt_w2p_fut_build_clo", sym("blk"), 0n]],
          [sym("payload"), sym("val"), [sym("call"), "rt_call_clo_task", sym("clo"), 0n, 0n]]
        ],
        [
          sym("let-mv"),
          [[sym("enc"), sym("i64")], [sym("eok"), sym("i64")]],
          [sym("call"), "rt_w2p_pool_try_enc", sym("payload"), 0n],
          [
            sym("store"),
            sym("i64"),
            [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 69696n]],
            0n,
            sym("prev_blk")
          ],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("blk")], 72n, 0n],
          [
            sym("if"),
            [sym("!="), sym("eok"), 0n],
            [
              sym("progn"),
              [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("blk")], 40n, sym("enc")],
              [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("blk")], 0n, 2n],
              [sym("sys-void"), sym("futex"), sym("blk"), 129n, 2147483647n, 0n, 0n, 0n],
              [sym("call-void"), "rt_w2p_fut_release_blk", sym("blk")],
              [sym("ret"), sym("payload")]
            ],
            [
              sym("progn"),
              [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("blk")], 40n, sym("enc")],
              [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("blk")], 0n, 3n],
              [sym("sys-void"), sym("futex"), sym("blk"), 129n, 2147483647n, 0n, 0n, 0n],
              [sym("call-void"), "rt_w2p_fut_release_blk", sym("blk")],
              [sym("ret"), sym("payload")]
            ]
          ]
        ]
      ]
    ]
  ];
}

/** Part 13 of the work-steal pool routine bundle assembled by xa-air-rt-w2p-pool-routines: rt_pool_worker_entry (1 routine). */
// local
function xaAirRtW2pPoolPart13(): unknown {
  return [
    [
      sym("routine"),
      "rt_pool_worker_entry",
      [[sym("arg"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("l0_gen_seen"), sym("i64"), 0n],
          [
            sym("trim_gen"),
            sym("i64"),
            [sym("if"), [sym("!="), [sym("tc-load"), sym("old-start")], 0n], 0n, -1n]
          ]
        ],
        [
          sym("while"),
          [sym("=="), 1n, 1n],
          [
            sym("impl"),
            [sym("static"), [sym("progn")]],
            [
              sym("linux"),
              [
                sym("if"),
                [
                  sym("!="),
                  [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_stop"]], 0n],
                  0n
                ],
                [sym("break")]
              ]
            ],
            [
              sym("android"),
              [
                sym("if"),
                [
                  sym("!="),
                  [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_stop"]], 0n],
                  0n
                ],
                [sym("break")]
              ]
            ],
            [
              sym("apple"),
              [
                sym("if"),
                [
                  sym("!="),
                  [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_stop"]], 0n],
                  0n
                ],
                [sym("break")]
              ]
            ]
          ],
          [
            sym("let"),
            [
              [
                sym("l0_gen"),
                sym("i64"),
                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_l0_gen"]], 0n]
              ],
              [sym("did_work"), sym("i64"), 0n]
            ],
            [
              sym("if"),
              [sym("!="), sym("l0_gen"), sym("l0_gen_seen")],
              [
                sym("let"),
                [
                  [
                    sym("j0"),
                    sym("i64"),
                    [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_l0_job"]], 0n]
                  ]
                ],
                [sym("set!"), sym("l0_gen_seen"), sym("l0_gen")],
                [
                  sym("if"),
                  [sym("!="), sym("j0"), 0n],
                  [
                    sym("let"),
                    [[sym("jn"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("j0")], 8n]]],
                    [
                      sym("while"),
                      [sym("=="), 1n, 1n],
                      [
                        sym("let"),
                        [[sym("idx"), sym("i64"), [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("j0")], 16n, 1n]]],
                        [sym("if"), [sym("u>="), sym("idx"), sym("jn")], [sym("break")]],
                        [sym("call-void"), "rt_pool_exec_task", sym("j0"), sym("idx")],
                        [sym("set!"), sym("did_work"), 1n]
                      ]
                    ],
                    [
                      sym("let*"),
                      [
                        [sym("done_p"), sym("ptr"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_l0_done"]]],
                        [sym("prev"), sym("i64"), [sym("xadd"), sym("i64"), sym("done_p"), 0n, 1n]]
                      ],
                      [
                        sym("if"),
                        [
                          sym("u>="),
                          [sym("+"), sym("prev"), 1n],
                          [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_nworkers"]], 0n]
                        ],
                        [sym("sys-void"), sym("futex"), [sym("sym-addr"), "rt_pool_l0_done"], 129n, 2147483647n, 0n, 0n, 0n]
                      ]
                    ]
                  ]
                ]
              ]
            ],
            [
              sym("let"),
              [
                [
                  sym("j1"),
                  sym("i64"),
                  [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_l1_job"]], 0n]
                ]
              ],
              [
                sym("if"),
                [sym("!="), sym("j1"), 0n],
                [
                  sym("progn"),
                  [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_l1_helpers"]], 0n, 1n],
                  [
                    sym("let"),
                    [
                      [
                        sym("j1b"),
                        sym("i64"),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_l1_job"]], 0n]
                      ]
                    ],
                    [
                      sym("if"),
                      [sym("!="), sym("j1b"), 0n],
                      [
                        sym("let"),
                        [[sym("jn1"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("j1b")], 8n]]],
                        [
                          sym("while"),
                          [sym("=="), 1n, 1n],
                          [
                            sym("let"),
                            [[sym("idx"), sym("i64"), [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("j1b")], 16n, 1n]]],
                            [sym("if"), [sym("u>="), sym("idx"), sym("jn1")], [sym("break")]],
                            [sym("call-void"), "rt_pool_exec_task", sym("j1b"), sym("idx")],
                            [sym("set!"), sym("did_work"), 1n],
                            [
                              sym("let"),
                              [
                                [
                                  sym("p1"),
                                  sym("i64"),
                                  [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_l1_done"]], 0n, 1n]
                                ]
                              ],
                              [
                                sym("if"),
                                [sym("u>="), [sym("+"), sym("p1"), 1n], sym("jn1")],
                                [sym("sys-void"), sym("futex"), [sym("sym-addr"), "rt_pool_l1_done"], 129n, 2147483647n, 0n, 0n, 0n]
                              ]
                            ]
                          ]
                        ]
                      ]
                    ]
                  ],
                  [
                    sym("let"),
                    [
                      [
                        sym("hp"),
                        sym("i64"),
                        [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_l1_helpers"]], 0n, -1n]
                      ]
                    ],
                    [
                      sym("if"),
                      [sym("=="), sym("hp"), 1n],
                      [
                        sym("sys-void"),
                        sym("futex"),
                        [sym("sym-addr"), "rt_pool_l1_helpers"],
                        129n,
                        2147483647n,
                        0n,
                        0n,
                        0n
                      ]
                    ]
                  ]
                ]
              ]
            ],
            [
              sym("let"),
              [
                [
                  sym("ring"),
                  sym("i64"),
                  [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_fut_ring"]], 0n]
                ]
              ],
              [
                sym("if"),
                [sym("!="), sym("ring"), 0n],
                [
                  sym("let"),
                  [
                    [
                      sym("hd"),
                      sym("i64"),
                      [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_fut_head"]], 0n]
                    ],
                    [
                      sym("tl"),
                      sym("i64"),
                      [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_fut_tail"]], 0n]
                    ]
                  ],
                  [
                    sym("if"),
                    [sym("!="), sym("hd"), sym("tl")],
                    [
                      sym("let"),
                      [[sym("flk"), sym("i64"), [sym("sym-addr"), "rt_pool_fut_lock"]], [sym("blk"), sym("i64"), 0n]],
                      [sym("call-void"), "rt_spin_lock", sym("flk")],
                      [sym("call-void"), "rt_w2p_tc_lock_set", 32n],
                      [
                        sym("let"),
                        [
                          [
                            sym("hd2"),
                            sym("i64"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_fut_head"]], 0n]
                          ],
                          [
                            sym("tl2"),
                            sym("i64"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_fut_tail"]], 0n]
                          ]
                        ],
                        [
                          sym("if"),
                          [sym("!="), sym("hd2"), sym("tl2")],
                          [
                            sym("progn"),
                            [
                              sym("set!"),
                              sym("blk"),
                              [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("ring")], [sym("and"), sym("hd2"), 255n], 8n, 0n]
                            ],
                            [
                              sym("store-rel"),
                              sym("i64"),
                              [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_fut_head"]],
                              0n,
                              [sym("+"), sym("hd2"), 1n]
                            ]
                          ]
                        ]
                      ],
                      [sym("call-void"), "rt_w2p_tc_lock_clr", 32n],
                      [sym("call-void"), "rt_spin_unlock", sym("flk")],
                      [
                        sym("if"),
                        [sym("!="), sym("blk"), 0n],
                        [
                          sym("let-mv"),
                          [[sym("old"), sym("i64")], [sym("ok"), sym("b1")]],
                          [sym("cas"), sym("i64"), [sym("i64->ptr"), sym("blk")], 0n, 0n, 1n],
                          [
                            sym("if"),
                            sym("ok"),
                            [
                              sym("progn"),
                              [sym("call"), "rt_pool_exec_future", sym("blk")],
                              [sym("call-void"), "rt_w2p_pool_reset_scratch"],
                              [sym("set!"), sym("did_work"), 1n]
                            ],
                            [sym("call-void"), "rt_w2p_fut_release_blk", sym("blk")]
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
              [sym("=="), sym("did_work"), 0n],
              [
                sym("let"),
                [[sym("sp"), sym("i64"), 0n], [sym("got_w"), sym("i64"), 0n]],
                [
                  sym("while"),
                  [sym("<"), sym("sp"), 256n],
                  [
                    sym("if"),
                    [
                      sym("!="),
                      [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_l0_gen"]], 0n],
                      sym("l0_gen_seen")
                    ],
                    [sym("progn"), [sym("set!"), sym("got_w"), 1n], [sym("break")]]
                  ],
                  [
                    sym("if"),
                    [
                      sym("!="),
                      [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_l1_job"]], 0n],
                      0n
                    ],
                    [sym("progn"), [sym("set!"), sym("got_w"), 1n], [sym("break")]]
                  ],
                  [
                    sym("let"),
                    [
                      [
                        sym("r2"),
                        sym("i64"),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_fut_ring"]], 0n]
                      ]
                    ],
                    [
                      sym("if"),
                      [
                        sym("and"),
                        [sym("!="), sym("r2"), 0n],
                        [
                          sym("!="),
                          [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_fut_head"]], 0n],
                          [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_fut_tail"]], 0n]
                        ]
                      ],
                      [sym("progn"), [sym("set!"), sym("got_w"), 1n], [sym("break")]]
                    ]
                  ],
                  [sym("spin-hint")],
                  [sym("set!"), sym("sp"), [sym("+"), sym("sp"), 1n]]
                ],
                [
                  sym("if"),
                  [sym("=="), sym("got_w"), 0n],
                  [
                    sym("let"),
                    [
                      [
                        sym("ws2"),
                        sym("i64"),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_wake_seq"]], 0n]
                      ]
                    ],
                    [
                      sym("if"),
                      [
                        sym("and"),
                        [
                          sym("=="),
                          [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_l0_gen"]], 0n],
                          sym("l0_gen_seen")
                        ],
                        [
                          sym("=="),
                          [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_l1_job"]], 0n],
                          0n
                        ]
                      ],
                      [
                        sym("let"),
                        [
                          [
                            sym("r3"),
                            sym("i64"),
                            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_fut_ring"]], 0n]
                          ]
                        ],
                        [
                          sym("if"),
                          [
                            sym("or"),
                            [sym("=="), sym("r3"), 0n],
                            [
                              sym("=="),
                              [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_fut_head"]], 0n],
                              [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_fut_tail"]], 0n]
                            ]
                          ],
                          [
                            sym("set!"),
                            sym("trim_gen"),
                            [sym("call"), "rt_w2p_pool_park", sym("ws2"), sym("trim_gen"), sym("l0_gen_seen")]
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
        [sym("call-void"), "rt_w2p_poa_drop", [sym("+"), [sym("tc-load"), sym("base")], 69952n]]
      ]
    ],
    [
      sym("routine"),
      "rt_w2p_pool_park",
      [[sym("ws2"), sym("i64")], [sym("trim_gen"), sym("i64")], [sym("gen"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [sym("and"), [sym(">="), sym("trim_gen"), 0n], [sym("!="), sym("trim_gen"), sym("gen")]],
        [
          sym("progn"),
          [
            sym("if"),
            [sym("!="), [sym("call"), "rt_w2p_pool_park_grace", sym("ws2")], 0n],
            [sym("ret"), [sym("call"), "rt_w2p_pool_park_trim", sym("trim_gen"), sym("gen")]]
          ],
          [sym("ret"), sym("trim_gen")]
        ]
      ],
      [
        sym("impl"),
        [
          sym("static"),
          [sym("sys-void"), sym("futex"), [sym("sym-addr"), "rt_pool_wake_seq"], 128n, sym("ws2"), 0n, 0n, 0n]
        ],
        [
          sym("linux"),
          [
            sym("if"),
            [
              sym("=="),
              [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_stop"]], 0n],
              0n
            ],
            [sym("sys-void"), sym("futex"), [sym("sym-addr"), "rt_pool_wake_seq"], 128n, sym("ws2"), 0n, 0n, 0n]
          ]
        ],
        [
          sym("android"),
          [
            sym("if"),
            [
              sym("=="),
              [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_stop"]], 0n],
              0n
            ],
            [sym("sys-void"), sym("futex"), [sym("sym-addr"), "rt_pool_wake_seq"], 128n, sym("ws2"), 0n, 0n, 0n]
          ]
        ],
        [
          sym("apple"),
          [
            sym("if"),
            [
              sym("=="),
              [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_stop"]], 0n],
              0n
            ],
            [sym("sys-void"), sym("futex"), [sym("sym-addr"), "rt_pool_wake_seq"], 128n, sym("ws2"), 0n, 0n, 0n]
          ]
        ],
        [
          sym("portable"),
          [sym("sys-void"), sym("futex"), [sym("sym-addr"), "rt_pool_wake_seq"], 128n, sym("ws2"), 0n, 0n, 0n]
        ]
      ],
      [sym("ret"), sym("trim_gen")]
    ],
    [
      sym("routine"),
      "rt_w2p_pool_park_grace",
      [[sym("ws"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [
          sym("static"),
          [
            sym("let"),
            [[sym("ts"), sym("ptr"), [sym("alloca"), 16n]]],
            [sym("store"), sym("i64"), sym("ts"), 0n, 0n],
            [sym("store"), sym("i64"), sym("ts"), 8n, 50000000n],
            [
              sym("ret"),
              [
                sym("select"),
                [
                  sym("=="),
                  [
                    sym("sys"),
                    sym("futex"),
                    [sym("sym-addr"), "rt_pool_wake_seq"],
                    128n,
                    sym("ws"),
                    [sym("ptr->i64"), sym("ts")],
                    0n,
                    0n
                  ],
                  -110n
                ],
                1n,
                0n
              ]
            ]
          ]
        ],
        [sym("portable"), [sym("ret"), 1n]]
      ]
    ]
  ];
}

/** Part 14 of the work-steal pool routine bundle assembled by xa-air-rt-w2p-pool-routines: rt_w2p_pool_init_abort (1 routine). */
// local
function xaAirRtW2pPoolPart14(): unknown {
  return [
    [
      sym("routine"),
      "rt_w2p_pool_init_abort",
      [[sym("spawned"), sym("i64")], [sym("plk"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard"), sym("noreturn")],
      [
        sym("store-rel"),
        sym("i64"),
        [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_nworkers"]],
        0n,
        sym("spawned")
      ],
      [
        sym("if"),
        [sym(">"), sym("spawned"), 0n],
        [
          sym("store-rel"),
          sym("i64"),
          [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_inited"]],
          0n,
          [sym("or"), 1n, [sym("shl"), sym("spawned"), 8n]]
        ]
      ],
      [sym("call-void"), "rt_spin_unlock", sym("plk")],
      [sym("tailcall"), "rt_fatal_str", [sym("data"), "rt_d_w2p_msg_clone_err"]]
    ]
  ];
}

/** Piece 1 of rt_pool_ensure_init: worker slot allocation and TC setup loop. */
// local
function xaAirRtW2pPoolInitPiece1(): unknown {
  return [
    sym("let*"),
    [
      [sym("cap"), sym("i64"), [sym("call"), "rt_w2p_pool_worker_count"]],
      [sym("nw"), sym("i64"), [sym("if"), [sym(">"), sym("cap"), 7n], 7n, sym("cap")]],
      [
        sym("nid"),
        sym("i64"),
        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_node_id"]], 0n]
      ],
      [sym("descs"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 280n]]],
      [sym("i"), sym("i64"), 0n]
    ],
    [
      sym("if"),
      [sym("<="), sym("cap"), 0n],
      [
        sym("progn"),
        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_nworkers"]], 0n, 0n],
        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_inited"]], 0n, 1n],
        [sym("call-void"), "rt_spin_unlock", sym("plk")],
        [sym("ret")]
      ]
    ],
    [
      sym("store-rel"),
      sym("i64"),
      [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_nworkers"]],
      0n,
      sym("nw")
    ],
    [
      sym("while"),
      [sym("<"), sym("i"), sym("nw")],
      [
        sym("let"),
        [[sym("blk"), sym("i64"), [sym("sys"), sym("mmap"), 0n, 2228224n, 3n, 34n, -1n, 0n]]],
        [
          sym("if"),
          [sym("or"), [sym("<="), sym("blk"), 0n], [sym("u>"), sym("blk"), -4096n]],
          [
            sym("let"),
            [[sym("k"), sym("i64"), 0n]],
            [
              sym("while"),
              [sym("<"), sym("k"), sym("i")],
              [
                sym("let*"),
                [
                  [sym("dp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("descs"), [sym("*"), sym("k"), 40n]]]],
                  [sym("kb"), sym("i64"), [sym("load"), sym("i64"), sym("dp"), 0n]],
                  [sym("kn"), sym("i64"), [sym("load"), sym("i64"), sym("dp"), 8n]],
                  [sym("kw"), sym("i64"), [sym("load"), sym("i64"), sym("dp"), 16n]],
                  [sym("ko"), sym("i64"), [sym("load"), sym("i64"), sym("dp"), 24n]],
                  [sym("ke"), sym("i64"), [sym("load"), sym("i64"), sym("dp"), 32n]]
                ],
                [
                  sym("if"),
                  [sym("and"), [sym("!="), sym("ko"), 0n], [sym("u>"), sym("ke"), sym("ko")]],
                  [sym("sys-void"), sym("munmap"), sym("ko"), [sym("-"), sym("ke"), sym("ko")]]
                ],
                [sym("sys-void"), sym("munmap"), sym("kn"), sym("kw")],
                [sym("sys-void"), sym("munmap"), sym("kb"), 2228224n]
              ],
              [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
            ],
            [sym("call-void"), "rt_w2p_pool_init_abort", 0n, sym("plk")]
          ]
        ],
        [
          sym("if"),
          [sym("<"), [sym("sys"), sym("mprotect"), sym("blk"), 4096n, 0n], 0n],
          [
            sym("let"),
            [[sym("k"), sym("i64"), 0n]],
            [sym("sys-void"), sym("munmap"), sym("blk"), 2228224n],
            [
              sym("while"),
              [sym("<"), sym("k"), sym("i")],
              [
                sym("let*"),
                [
                  [sym("dp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("descs"), [sym("*"), sym("k"), 40n]]]],
                  [sym("kb"), sym("i64"), [sym("load"), sym("i64"), sym("dp"), 0n]],
                  [sym("kn"), sym("i64"), [sym("load"), sym("i64"), sym("dp"), 8n]],
                  [sym("kw"), sym("i64"), [sym("load"), sym("i64"), sym("dp"), 16n]],
                  [sym("ko"), sym("i64"), [sym("load"), sym("i64"), sym("dp"), 24n]],
                  [sym("ke"), sym("i64"), [sym("load"), sym("i64"), sym("dp"), 32n]]
                ],
                [
                  sym("if"),
                  [sym("and"), [sym("!="), sym("ko"), 0n], [sym("u>"), sym("ke"), sym("ko")]],
                  [sym("sys-void"), sym("munmap"), sym("ko"), [sym("-"), sym("ke"), sym("ko")]]
                ],
                [sym("sys-void"), sym("munmap"), sym("kn"), sym("kw")],
                [sym("sys-void"), sym("munmap"), sym("kb"), 2228224n]
              ],
              [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
            ],
            [sym("call-void"), "rt_w2p_pool_init_abort", 0n, sym("plk")]
          ]
        ],
        [
          sym("let*"),
          [
            [sym("wsz"), sym("i64"), sym("wsz0")],
            [sym("mfl"), sym("i64"), sym("mfl0")],
            [sym("ns"), sym("i64"), [sym("sys"), sym("mmap"), 0n, sym("wsz"), 3n, sym("mfl"), -1n, 0n]]
          ],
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
              sym("let"),
              [[sym("k"), sym("i64"), 0n]],
              [sym("sys-void"), sym("munmap"), sym("blk"), 2228224n],
              [
                sym("while"),
                [sym("<"), sym("k"), sym("i")],
                [
                  sym("let*"),
                  [
                    [sym("dp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("descs"), [sym("*"), sym("k"), 40n]]]],
                    [sym("kb"), sym("i64"), [sym("load"), sym("i64"), sym("dp"), 0n]],
                    [sym("kn"), sym("i64"), [sym("load"), sym("i64"), sym("dp"), 8n]],
                    [sym("kw"), sym("i64"), [sym("load"), sym("i64"), sym("dp"), 16n]],
                    [sym("ko"), sym("i64"), [sym("load"), sym("i64"), sym("dp"), 24n]],
                    [sym("ke"), sym("i64"), [sym("load"), sym("i64"), sym("dp"), 32n]]
                  ],
                  [
                    sym("if"),
                    [sym("and"), [sym("!="), sym("ko"), 0n], [sym("u>"), sym("ke"), sym("ko")]],
                    [sym("sys-void"), sym("munmap"), sym("ko"), [sym("-"), sym("ke"), sym("ko")]]
                  ],
                  [sym("sys-void"), sym("munmap"), sym("kn"), sym("kw")],
                  [sym("sys-void"), sym("munmap"), sym("kb"), 2228224n]
                ],
                [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
              ],
              [sym("call-void"), "rt_w2p_pool_init_abort", 0n, sym("plk")]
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
                [sym("tp"), sym("ptr"), [sym("i64->ptr"), sym("tc")]],
                [sym("dp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("descs"), [sym("*"), sym("i"), 40n]]]]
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
              [sym("store"), sym("i64"), sym("dp"), 0n, sym("blk")],
              [sym("store"), sym("i64"), sym("dp"), 8n, sym("ns")],
              [sym("store"), sym("i64"), sym("dp"), 16n, sym("wsz")],
              [sym("store"), sym("i64"), sym("dp"), 24n, sym("os")],
              [sym("store"), sym("i64"), sym("dp"), 32n, sym("oe")]
            ]
          ]
        ]
      ],
      [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
    ]
  ];
}

/** Piece 2 of rt_pool_ensure_init: thread spawn loop and pool publication. */
// local
function xaAirRtW2pPoolInitPiece2(): unknown {
  return [
    [sym("set!"), sym("i"), 0n],
    [
      sym("while"),
      [sym("<"), sym("i"), sym("nw")],
      [
        sym("impl"),
        [
          sym("apple"),
          [
            sym("let*"),
            [
              [sym("dp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("descs"), [sym("*"), sym("i"), 40n]]]],
              [sym("blk"), sym("i64"), [sym("load"), sym("i64"), sym("dp"), 0n]],
              [sym("tc"), sym("i64"), [sym("+"), sym("blk"), 2097152n]],
              [sym("hout"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8n]]],
              [
                sym("tid"),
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
              sym("if"),
              [
                sym("and"),
                [sym(">="), sym("tid"), 0n],
                [
                  sym("!="),
                  [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_init_state"]], 0n],
                  0n
                ]
              ],
              [
                sym("let"),
                [
                  [
                    sym("ep"),
                    sym("ptr"),
                    [sym("i64->ptr"), [sym("+"), [sym("sym-addr"), "rt_lib_pool_thr"], [sym("shl"), sym("i"), 4n]]]
                  ]
                ],
                [
                  sym("store"),
                  sym("i64"),
                  sym("ep"),
                  0n,
                  [sym("or"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("hout")], 0n], [sym("shl"), 1n, 63n]]
                ],
                [sym("store"), sym("i64"), sym("ep"), 8n, sym("tc")]
              ]
            ],
            [
              sym("if"),
              [sym("<"), sym("tid"), 0n],
              [
                sym("let"),
                [[sym("k"), sym("i64"), sym("i")]],
                [
                  sym("while"),
                  [sym("<"), sym("k"), sym("nw")],
                  [
                    sym("let*"),
                    [
                      [sym("dp2"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("descs"), [sym("*"), sym("k"), 40n]]]],
                      [sym("kb"), sym("i64"), [sym("load"), sym("i64"), sym("dp2"), 0n]],
                      [sym("kn"), sym("i64"), [sym("load"), sym("i64"), sym("dp2"), 8n]],
                      [sym("kw"), sym("i64"), [sym("load"), sym("i64"), sym("dp2"), 16n]],
                      [sym("ko"), sym("i64"), [sym("load"), sym("i64"), sym("dp2"), 24n]],
                      [sym("ke"), sym("i64"), [sym("load"), sym("i64"), sym("dp2"), 32n]]
                    ],
                    [
                      sym("if"),
                      [sym("and"), [sym("!="), sym("ko"), 0n], [sym("u>"), sym("ke"), sym("ko")]],
                      [sym("sys-void"), sym("munmap"), sym("ko"), [sym("-"), sym("ke"), sym("ko")]]
                    ],
                    [sym("sys-void"), sym("munmap"), sym("kn"), sym("kw")],
                    [sym("sys-void"), sym("munmap"), sym("kb"), 2228224n]
                  ],
                  [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
                ],
                [sym("call-void"), "rt_w2p_pool_init_abort", sym("i"), sym("plk")]
              ]
            ]
          ]
        ],
        [
          sym("android"),
          [
            sym("let*"),
            [
              [sym("dp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("descs"), [sym("*"), sym("i"), 40n]]]],
              [sym("blk"), sym("i64"), [sym("load"), sym("i64"), sym("dp"), 0n]],
              [sym("tc"), sym("i64"), [sym("+"), sym("blk"), 2097152n]],
              [sym("hout"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8n]]],
              [
                sym("tid"),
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
              sym("if"),
              [sym(">="), sym("tid"), 0n],
              [
                sym("let"),
                [
                  [
                    sym("ep"),
                    sym("ptr"),
                    [sym("i64->ptr"), [sym("+"), [sym("sym-addr"), "rt_lib_pool_thr"], [sym("shl"), sym("i"), 4n]]]
                  ]
                ],
                [
                  sym("store"),
                  sym("i64"),
                  sym("ep"),
                  0n,
                  [sym("load"), sym("i64"), [sym("i64->ptr"), sym("hout")], 0n]
                ],
                [sym("store"), sym("i64"), sym("ep"), 8n, sym("tc")]
              ]
            ],
            [
              sym("if"),
              [sym("<"), sym("tid"), 0n],
              [
                sym("let"),
                [[sym("k"), sym("i64"), sym("i")]],
                [
                  sym("while"),
                  [sym("<"), sym("k"), sym("nw")],
                  [
                    sym("let*"),
                    [
                      [sym("dp2"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("descs"), [sym("*"), sym("k"), 40n]]]],
                      [sym("kb"), sym("i64"), [sym("load"), sym("i64"), sym("dp2"), 0n]],
                      [sym("kn"), sym("i64"), [sym("load"), sym("i64"), sym("dp2"), 8n]],
                      [sym("kw"), sym("i64"), [sym("load"), sym("i64"), sym("dp2"), 16n]],
                      [sym("ko"), sym("i64"), [sym("load"), sym("i64"), sym("dp2"), 24n]],
                      [sym("ke"), sym("i64"), [sym("load"), sym("i64"), sym("dp2"), 32n]]
                    ],
                    [
                      sym("if"),
                      [sym("and"), [sym("!="), sym("ko"), 0n], [sym("u>"), sym("ke"), sym("ko")]],
                      [sym("sys-void"), sym("munmap"), sym("ko"), [sym("-"), sym("ke"), sym("ko")]]
                    ],
                    [sym("sys-void"), sym("munmap"), sym("kn"), sym("kw")],
                    [sym("sys-void"), sym("munmap"), sym("kb"), 2228224n]
                  ],
                  [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
                ],
                [
                  sym("store-rel"),
                  sym("i64"),
                  [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_nworkers"]],
                  0n,
                  sym("i")
                ],
                [
                  sym("store-rel"),
                  sym("i64"),
                  [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_inited"]],
                  0n,
                  [sym("or"), 1n, [sym("shl"), sym("i"), 8n]]
                ],
                [sym("call-void"), "rt_spin_unlock", sym("plk")],
                [sym("ret")]
              ]
            ]
          ]
        ],
        [
          sym("portable"),
          [
            sym("let*"),
            [
              [sym("dp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("descs"), [sym("*"), sym("i"), 40n]]]],
              [sym("blk"), sym("i64"), [sym("load"), sym("i64"), sym("dp"), 0n]],
              [sym("tc"), sym("i64"), [sym("+"), sym("blk"), 2097152n]],
              [
                sym("tid"),
                sym("i64"),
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
            ],
            [
              sym("impl"),
              [sym("static"), [sym("progn")]],
              [
                sym("linux"),
                [
                  sym("if"),
                  [sym("u<="), sym("tid"), -4096n],
                  [
                    sym("let"),
                    [
                      [
                        sym("ep"),
                        sym("ptr"),
                        [sym("i64->ptr"), [sym("+"), [sym("sym-addr"), "rt_lib_pool_thr"], [sym("shl"), sym("i"), 4n]]]
                      ]
                    ],
                    [sym("store"), sym("i64"), sym("ep"), 0n, sym("tid")],
                    [sym("store"), sym("i64"), sym("ep"), 8n, sym("tc")]
                  ]
                ]
              ]
            ],
            [
              sym("if"),
              [sym("u>"), sym("tid"), -4096n],
              [
                sym("let"),
                [[sym("k"), sym("i64"), sym("i")]],
                [
                  sym("while"),
                  [sym("<"), sym("k"), sym("nw")],
                  [
                    sym("let*"),
                    [
                      [sym("dp2"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("descs"), [sym("*"), sym("k"), 40n]]]],
                      [sym("kb"), sym("i64"), [sym("load"), sym("i64"), sym("dp2"), 0n]],
                      [sym("kn"), sym("i64"), [sym("load"), sym("i64"), sym("dp2"), 8n]],
                      [sym("kw"), sym("i64"), [sym("load"), sym("i64"), sym("dp2"), 16n]],
                      [sym("ko"), sym("i64"), [sym("load"), sym("i64"), sym("dp2"), 24n]],
                      [sym("ke"), sym("i64"), [sym("load"), sym("i64"), sym("dp2"), 32n]]
                    ],
                    [
                      sym("if"),
                      [sym("and"), [sym("!="), sym("ko"), 0n], [sym("u>"), sym("ke"), sym("ko")]],
                      [sym("sys-void"), sym("munmap"), sym("ko"), [sym("-"), sym("ke"), sym("ko")]]
                    ],
                    [sym("sys-void"), sym("munmap"), sym("kn"), sym("kw")],
                    [sym("sys-void"), sym("munmap"), sym("kb"), 2228224n]
                  ],
                  [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
                ],
                [sym("call-void"), "rt_w2p_pool_init_abort", sym("i"), sym("plk")]
              ]
            ]
          ]
        ]
      ],
      [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
    ],
    [
      sym("store-rel"),
      sym("i64"),
      [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_inited"]],
      0n,
      [
        sym("or"),
        1n,
        [sym("shl"), [sym("if"), [sym("=="), sym("mfl0"), 16418n], sym("cap"), sym("nw")], 8n]
      ]
    ],
    [sym("call-void"), "rt_spin_unlock", sym("plk")]
  ];
}

/** Rebuilds rt_pool_ensure_init from quoted pieces so every helper stays under the size cap. */
// local
function xaAirRtW2pPoolEnsureInitForm(): unknown {
  return xaAirRtW2pConcat(
    [
      [
        sym("routine"),
        "rt_pool_ensure_init",
        null,
        sym("->"),
        null,
        [
          sym("if"),
          [
            sym("!="),
            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_inited"]], 0n],
            0n
          ],
          [sym("ret")]
        ]
      ],
      [
        xaAirRtW2pConcat(
          [
            [
              sym("let"),
              [[sym("plk"), sym("i64"), [sym("sym-addr"), "rt_pool_lock"]]],
              [sym("call-void"), "rt_spin_lock", sym("plk")],
              [
                sym("if"),
                [
                  sym("!="),
                  [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_inited"]], 0n],
                  0n
                ],
                [sym("progn"), [sym("call-void"), "rt_spin_unlock", sym("plk")], [sym("ret")]]
              ]
            ],
            [
              xaAirRtW2pConcat(
                [
                  [
                    sym("let-mv"),
                    [[sym("wsz0"), sym("i64")], [sym("mfl0"), sym("i64")]],
                    [sym("call"), "rt_w2p_pool_nursery_sz"]
                  ],
                  [xaAirRtW2pConcat([xaAirRtW2pPoolInitPiece1(), xaAirRtW2pPoolInitPiece2()])]
                ]
              )
            ]
          ]
        )
      ]
    ]
  );
}

/** Part 15 of the work-steal pool routine bundle assembled by xa-air-rt-w2p-pool-routines: rt_w2p_pool_run_l0 .. rt_b_pmap (2 routines). */
// local
function xaAirRtW2pPoolPart15(): unknown {
  return [
    [
      sym("routine"),
      "rt_w2p_pool_run_l0",
      [[sym("job"), sym("i64")]],
      sym("->"),
      null,
      [
        sym("let"),
        [
          [sym("save_buf"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 3088n]]],
          [sym("jn"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 8n]]
        ],
        [sym("call-void"), "rt_w2p_pool_enter_steal", sym("save_buf"), 0n],
        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_l0_done"]], 0n, 0n],
        [
          sym("store-rel"),
          sym("i64"),
          [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_l0_job"]],
          0n,
          sym("job")
        ],
        [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_l0_gen"]], 0n, 1n],
        [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_wake_seq"]], 0n, 1n],
        [
          sym("sys-void"),
          sym("futex"),
          [sym("sym-addr"), "rt_pool_wake_seq"],
          129n,
          [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_nworkers"]], 0n],
          0n,
          0n,
          0n
        ],
        [sym("call-void"), "rt_w2p_pool_grow", [sym("-"), sym("jn"), 1n]],
        [
          sym("while"),
          [sym("=="), 1n, 1n],
          [
            sym("let"),
            [[sym("idx"), sym("i64"), [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("job")], 16n, 1n]]],
            [sym("if"), [sym("u>="), sym("idx"), sym("jn")], [sym("break")]],
            [sym("call-void"), "rt_pool_exec_task", sym("job"), sym("idx")]
          ]
        ],
        [
          sym("let"),
          [
            [
              sym("nw"),
              sym("i64"),
              [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_nworkers"]], 0n]
            ],
            [sym("done_p"), sym("ptr"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_l0_done"]]],
            [sym("sp"), sym("i64"), 0n]
          ],
          [
            sym("while"),
            [sym("<"), sym("sp"), 1024n],
            [
              sym("if"),
              [sym("u>="), [sym("load-acq"), sym("i64"), sym("done_p"), 0n], sym("nw")],
              [sym("break")]
            ],
            [sym("spin-hint")],
            [sym("set!"), sym("sp"), [sym("+"), sym("sp"), 1n]]
          ],
          [
            sym("while"),
            [sym("=="), 1n, 1n],
            [
              sym("let"),
              [[sym("d"), sym("i64"), [sym("load-acq"), sym("i64"), sym("done_p"), 0n]]],
              [sym("if"), [sym("u>="), sym("d"), sym("nw")], [sym("break")]],
              [sym("sys-void"), sym("futex"), [sym("sym-addr"), "rt_pool_l0_done"], 128n, sym("d"), 0n, 0n, 0n]
            ]
          ]
        ],
        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_l0_job"]], 0n, 0n],
        [sym("call-void"), "rt_w2p_pool_exit_steal", sym("save_buf")]
      ]
    ],
    [
      sym("routine"),
      "rt_b_pmap",
      [[sym("fn"), sym("val")], [sym("xs"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("if"),
        [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
        [sym("progn"), [sym("call-void"), "rt_sb_cap_err"], [sym("ret"), [null]]]
      ],
      [
        sym("if"),
        [sym("!="), [sym("and"), [sym("val->i64"), sym("fn")], 7n], 4n],
        [sym("progn"), [sym("call-void"), "rt_err_notfn"], [sym("ret"), [null]]]
      ],
      [
        sym("impl"),
        [sym("wasm32"), [sym("progn")]],
        [
          sym("portable"),
          [sym("call-void"), "rt_ext_bytes_prescan_no_host", [sym("val->i64"), sym("fn")]],
          [sym("call-void"), "rt_ext_bytes_prescan_no_host", [sym("val->i64"), sym("xs")]]
        ]
      ],
      [sym("if"), [sym("=="), [sym("val->i64"), sym("xs")], 7n], [sym("ret"), [null]]],
      [
        sym("let"),
        [[sym("cur"), sym("val"), sym("xs")], [sym("cnt"), sym("i64"), 0n]],
        [
          sym("while"),
          [sym("!="), [sym("val->i64"), sym("cur")], 7n],
          [
            sym("if"),
            [sym("!="), [sym("and"), [sym("val->i64"), sym("cur")], 7n], 1n],
            [sym("progn"), [sym("call-void"), "rt_err_pair"], [sym("ret"), [null]]]
          ],
          [sym("set!"), sym("cnt"), [sym("+"), sym("cnt"), 1n]],
          [
            sym("set!"),
            sym("cur"),
            [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cur")], 1n]], 16n]
          ]
        ],
        [
          sym("impl"),
          [
            sym("wasm32"),
            [
              sym("let"),
              [[sym("racc"), sym("val"), [null]], [sym("c3"), sym("val"), sym("xs")]],
              [
                sym("while"),
                [sym("=="), [sym("and"), [sym("val->i64"), sym("c3")], 7n], 1n],
                [
                  sym("let"),
                  [
                    [
                      sym("hd"),
                      sym("val"),
                      [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("c3")], 1n]], 8n]
                    ],
                    [
                      sym("tl"),
                      sym("val"),
                      [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("c3")], 1n]], 16n]
                    ]
                  ],
                  [sym("set!"), sym("c3"), sym("tl")],
                  [
                    sym("let"),
                    [
                      [
                        sym("rv"),
                        sym("val"),
                        [
                          sym("if"),
                          [sym("=="), [sym("tc-load"), sym("arena-depth")], 0n],
                          [sym("call-clo"), sym("fn"), sym("hd")],
                          [sym("call"), "rt_w2p_wasm_call1", sym("fn"), sym("hd")]
                        ]
                      ]
                    ],
                    [sym("set!"), sym("racc"), [sym("call"), "rt_b_cons", sym("rv"), sym("racc")]]
                  ]
                ]
              ],
              [sym("ret"), [sym("call"), "rt_b_reverse", sym("racc")]]
            ]
          ],
          [
            sym("portable"),
            [
              sym("if"),
              [sym("=="), sym("cnt"), 1n],
              [
                sym("let*"),
                [
                  [
                    sym("el"),
                    sym("val"),
                    [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("xs")], 1n]], 8n]
                  ],
                  [sym("av"), sym("val"), [sym("call"), "rt_w2p_alloc_vec_nil", 1n]]
                ],
                [
                  sym("call-void"),
                  "rt_rem_slot",
                  [sym("+"), [sym("-"), [sym("val->i64"), sym("av")], 5n], 16n],
                  [sym("val->i64"), sym("el")]
                ],
                [
                  sym("let"),
                  [[sym("r"), sym("val"), [sym("call"), "rt_call_clo_task_vec", sym("fn"), sym("av")]]],
                  [sym("ret"), [sym("call"), "rt_b_cons", sym("r"), [null]]]
                ]
              ]
            ],
            [
              sym("let"),
              [[sym("use_pool"), sym("i64"), 0n], [sym("l0lk"), sym("i64"), [sym("sym-addr"), "rt_pool_l0_lock"]]],
              [
                sym("if"),
                [
                  sym("and"),
                  [sym("!="), [sym("tc-load"), sym("non-main")], 2n],
                  [sym("=="), [sym("call"), "rt_w2p_in_jit_call_p"], 0n]
                ],
                [
                  sym("progn"),
                  [sym("call-void"), "rt_w2p_enter_multicore"],
                  [sym("call-void"), "rt_pool_ensure_init"],
                  [
                    sym("if"),
                    [
                      sym(">"),
                      [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_nworkers"]], 0n],
                      0n
                    ],
                    [
                      sym("let-mv"),
                      [[sym("old"), sym("i64")], [sym("ok"), sym("b1")]],
                      [sym("cas"), sym("i64"), [sym("i64->ptr"), sym("l0lk")], 0n, 0n, 1n],
                      [
                        sym("if"),
                        sym("ok"),
                        [sym("progn"), [sym("call-void"), "rt_w2p_tc_lock_set", 4n], [sym("set!"), sym("use_pool"), 1n]]
                      ]
                    ]
                  ]
                ]
              ],
              [
                sym("if"),
                [sym("!="), sym("use_pool"), 0n],
                [
                  sym("let*"),
                  [
                    [sym("job"), sym("i64"), [sym("call"), "rt_w2p_pool_prep_job", 0n, sym("cnt"), sym("l0lk")]],
                    [sym("in_a"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 32n]],
                    [sym("c2"), sym("val"), sym("xs")],
                    [sym("i"), sym("i64"), 0n]
                  ],
                  [sym("store"), sym("val"), [sym("i64->ptr"), sym("job")], 56n, sym("fn")],
                  [
                    sym("while"),
                    [sym("<"), sym("i"), sym("cnt")],
                    [
                      sym("let"),
                      [
                        [
                          sym("hd"),
                          sym("val"),
                          [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("c2")], 1n]], 8n]
                        ],
                        [
                          sym("tl"),
                          sym("val"),
                          [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("c2")], 1n]], 16n]
                        ]
                      ],
                      [sym("storex"), sym("val"), [sym("i64->ptr"), sym("in_a")], sym("i"), 8n, 0n, sym("hd")],
                      [sym("set!"), sym("c2"), sym("tl")],
                      [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
                    ]
                  ],
                  [sym("call-void"), "rt_w2p_pool_run_l0", sym("job")],
                  [
                    sym("let*"),
                    [
                      [sym("out_a"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 40n]],
                      [sym("mbytes"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 48n]],
                      [sym("local_out"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 1008n]]],
                      [sym("res_arr"), sym("i64"), sym("out_a")]
                    ],
                    [
                      sym("if"),
                      [sym("=="), sym("mbytes"), 0n],
                      [
                        sym("progn"),
                        [
                          sym("memcpy"),
                          [sym("i64->ptr"), sym("local_out")],
                          [sym("i64->ptr"), sym("out_a")],
                          [sym("shl"), sym("cnt"), 3n]
                        ],
                        [sym("set!"), sym("res_arr"), sym("local_out")]
                      ]
                    ],
                    [sym("call-void"), "rt_w2p_tc_lock_clr", 4n],
                    [sym("call-void"), "rt_spin_unlock", sym("l0lk")],
                    [
                      sym("call-void"),
                      "rt_w2p_pool_check_traps",
                      sym("res_arr"),
                      sym("cnt"),
                      [sym("if"), [sym("!="), sym("mbytes"), 0n], 1n, 0n],
                      sym("job"),
                      0n
                    ],
                    [
                      sym("let"),
                      [[sym("tc0"), sym("i64"), [sym("tc-load"), sym("base")]]],
                      [
                        sym("store"),
                        sym("i64"),
                        [sym("i64->ptr"), [sym("+"), sym("tc0"), 69656n]],
                        0n,
                        [sym("if"), [sym("!="), sym("mbytes"), 0n], sym("job"), 0n]
                      ],
                      [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc0"), 69664n]], 0n, sym("mbytes")],
                      [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc0"), 69672n]], 0n, sym("res_arr")],
                      [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc0"), 69680n]], 0n, sym("cnt")],
                      [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc0"), 69688n]], 0n, 0n]
                    ],
                    [
                      sym("let"),
                      [[sym("acc"), sym("val"), [null]], [sym("k"), sym("i64"), [sym("-"), sym("cnt"), 1n]]],
                      [
                        sym("while"),
                        [sym(">="), sym("k"), 0n],
                        [
                          sym("let*"),
                          [
                            [
                              sym("enc"),
                              sym("i64"),
                              [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("res_arr")], sym("k"), 8n, 0n]
                            ],
                            [sym("dv"), sym("val"), [sym("call"), "rt_w2p_pool_dec_out", sym("enc"), 0n]]
                          ],
                          [sym("storex"), sym("i64"), [sym("i64->ptr"), sym("res_arr")], sym("k"), 8n, 0n, 0n],
                          [sym("set!"), sym("acc"), [sym("call"), "rt_b_cons", sym("dv"), sym("acc")]]
                        ],
                        [sym("set!"), sym("k"), [sym("-"), sym("k"), 1n]]
                      ],
                      [
                        sym("if"),
                        [sym("!="), sym("mbytes"), 0n],
                        [sym("sys-void"), sym("munmap"), sym("job"), sym("mbytes")]
                      ],
                      [
                        sym("let"),
                        [[sym("tc1"), sym("i64"), [sym("tc-load"), sym("base")]]],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc1"), 69656n]], 0n, 0n],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc1"), 69664n]], 0n, 0n],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc1"), 69672n]], 0n, 0n],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc1"), 69680n]], 0n, 0n],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc1"), 69688n]], 0n, 0n]
                      ],
                      [sym("ret"), sym("acc")]
                    ]
                  ]
                ]
              ],
              [
                sym("let"),
                [
                  [sym("racc"), sym("val"), [null]],
                  [sym("c3"), sym("val"), sym("xs")],
                  [sym("av"), sym("val"), [sym("call"), "rt_w2p_alloc_vec_nil", 1n]]
                ],
                [
                  sym("while"),
                  [sym("=="), [sym("and"), [sym("val->i64"), sym("c3")], 7n], 1n],
                  [sym("call-void"), "rt_w1s_sb_tick"],
                  [
                    sym("let"),
                    [
                      [
                        sym("hd"),
                        sym("val"),
                        [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("c3")], 1n]], 8n]
                      ],
                      [
                        sym("tl"),
                        sym("val"),
                        [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("c3")], 1n]], 16n]
                      ]
                    ],
                    [sym("set!"), sym("c3"), sym("tl")],
                    [
                      sym("call-void"),
                      "rt_rem_slot",
                      [sym("+"), [sym("-"), [sym("val->i64"), sym("av")], 5n], 16n],
                      [sym("val->i64"), sym("hd")]
                    ],
                    [
                      sym("let"),
                      [[sym("rv"), sym("val"), [sym("call"), "rt_call_clo_task_vec", sym("fn"), sym("av")]]],
                      [sym("set!"), sym("racc"), [sym("call"), "rt_b_cons", sym("rv"), sym("racc")]]
                    ]
                  ]
                ],
                [sym("ret"), [sym("call"), "rt_b_reverse", sym("racc")]]
              ]
            ]
          ]
        ]
      ]
    ]
  ];
}

/** Part 16 of the work-steal pool routine bundle assembled by xa-air-rt-w2p-pool-routines: rt_b_pmap_vec (1 routine). */
// local
function xaAirRtW2pPoolPart16(): unknown {
  return [
    [
      sym("routine"),
      "rt_b_pmap_vec",
      [[sym("fn"), sym("val")], [sym("v"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("if"),
        [sym("!="), [sym("and"), [sym("val->i64"), sym("fn")], 7n], 4n],
        [sym("progn"), [sym("call-void"), "rt_err_notfn"], [sym("ret"), [null]]]
      ],
      [
        sym("let"),
        [[sym("wv"), sym("i64"), [sym("val->i64"), sym("v")]]],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("wv"), 7n], 5n],
            [
              sym("!="),
              [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wv"), 5n]], 0n], 248n],
              104n
            ]
          ],
          [sym("progn"), [sym("call-void"), "rt_err_type"], [sym("ret"), [null]]]
        ],
        [
          sym("impl"),
          [sym("wasm32"), [sym("progn")]],
          [
            sym("portable"),
            [sym("call-void"), "rt_ext_bytes_prescan_no_host", [sym("val->i64"), sym("fn")]],
            [sym("call-void"), "rt_ext_bytes_prescan_no_host", sym("wv")]
          ]
        ],
        [
          sym("let"),
          [[sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wv"), 5n]], 8n]]],
          [sym("if"), [sym("=="), sym("n"), 0n], [sym("ret"), [sym("call"), "rt_w2p_alloc_vec_nil", 0n]]],
          [
            sym("impl"),
            [
              sym("wasm32"),
              [
                sym("let"),
                [
                  [sym("out"), sym("val"), [sym("call"), "rt_w2p_alloc_vec_nil", sym("n")]],
                  [sym("i"), sym("i64"), 0n]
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
                      [
                        sym("rv"),
                        sym("val"),
                        [
                          sym("if"),
                          [sym("=="), [sym("tc-load"), sym("arena-depth")], 0n],
                          [sym("call-clo"), sym("fn"), sym("el")],
                          [sym("call"), "rt_w2p_wasm_call1", sym("fn"), sym("el")]
                        ]
                      ]
                    ],
                    [
                      sym("call-void"),
                      "rt_rem_slot",
                      [
                        sym("+"),
                        [sym("-"), [sym("val->i64"), sym("out")], 5n],
                        [sym("+"), 16n, [sym("shl"), sym("i"), 3n]]
                      ],
                      [sym("val->i64"), sym("rv")]
                    ]
                  ],
                  [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
                ],
                [sym("ret"), sym("out")]
              ]
            ],
            [
              sym("portable"),
              [
                sym("let"),
                [[sym("use_pool"), sym("i64"), 0n], [sym("l0lk"), sym("i64"), [sym("sym-addr"), "rt_pool_l0_lock"]]],
                [
                  sym("if"),
                  [
                    sym("and"),
                    [sym("!="), [sym("tc-load"), sym("sandbox")], 2n],
                    [sym("!="), [sym("tc-load"), sym("non-main")], 2n],
                    [sym(">="), sym("n"), 4n],
                    [sym("=="), [sym("call"), "rt_w2p_in_jit_call_p"], 0n]
                  ],
                  [
                    sym("progn"),
                    [sym("call-void"), "rt_w2p_enter_multicore"],
                    [sym("call-void"), "rt_pool_ensure_init"],
                    [
                      sym("if"),
                      [
                        sym(">"),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_nworkers"]], 0n],
                        0n
                      ],
                      [
                        sym("let-mv"),
                        [[sym("old"), sym("i64")], [sym("ok"), sym("b1")]],
                        [sym("cas"), sym("i64"), [sym("i64->ptr"), sym("l0lk")], 0n, 0n, 1n],
                        [
                          sym("if"),
                          sym("ok"),
                          [sym("progn"), [sym("call-void"), "rt_w2p_tc_lock_set", 4n], [sym("set!"), sym("use_pool"), 1n]]
                        ]
                      ]
                    ]
                  ]
                ],
                [
                  sym("if"),
                  [sym("!="), sym("use_pool"), 0n],
                  [
                    sym("if"),
                    [sym("<="), sym("n"), 126n],
                    [
                      sym("let*"),
                      [
                        [sym("job"), sym("i64"), [sym("call"), "rt_w2p_pool_prep_job", 0n, sym("n"), sym("l0lk")]],
                        [sym("in_a"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 32n]],
                        [sym("i"), sym("i64"), 0n]
                      ],
                      [sym("store"), sym("val"), [sym("i64->ptr"), sym("job")], 56n, sym("fn")],
                      [
                        sym("while"),
                        [sym("<"), sym("i"), sym("n")],
                        [
                          sym("storex"),
                          sym("val"),
                          [sym("i64->ptr"), sym("in_a")],
                          sym("i"),
                          8n,
                          0n,
                          [
                            sym("loadx"),
                            sym("val"),
                            [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("v")], 5n]],
                            sym("i"),
                            8n,
                            16n
                          ]
                        ],
                        [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
                      ],
                      [sym("call-void"), "rt_w2p_pool_run_l0", sym("job")],
                      [
                        sym("let"),
                        [
                          [sym("out_a"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 40n]],
                          [sym("local_out"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 1008n]]]
                        ],
                        [
                          sym("memcpy"),
                          [sym("i64->ptr"), sym("local_out")],
                          [sym("i64->ptr"), sym("out_a")],
                          [sym("shl"), sym("n"), 3n]
                        ],
                        [sym("call-void"), "rt_w2p_tc_lock_clr", 4n],
                        [sym("call-void"), "rt_spin_unlock", sym("l0lk")],
                        [sym("call-void"), "rt_w2p_pool_check_traps", sym("local_out"), sym("n"), 0n, 0n, 0n],
                        [sym("ret"), [sym("call"), "rt_w2p_pmap_vec_dec_direct", sym("local_out"), sym("n")]]
                      ]
                    ],
                    [
                      sym("let*"),
                      [
                        [sym("nw"), sym("i64"), [sym("call"), "rt_w2p_pool_chunk_workers"]],
                        [sym("nchunks"), sym("i64"), [sym("shl"), [sym("+"), sym("nw"), 1n], 1n]],
                        [sym("job"), sym("i64"), [sym("call"), "rt_w2p_pool_prep_job", 3n, sym("nchunks"), sym("l0lk")]],
                        [sym("in_a"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 32n]],
                        [sym("c"), sym("i64"), 0n],
                        [sym("prev"), sym("i64"), 0n]
                      ],
                      [sym("store"), sym("val"), [sym("i64->ptr"), sym("job")], 56n, sym("fn")],
                      [sym("store"), sym("val"), [sym("i64->ptr"), sym("job")], 24n, sym("v")],
                      [
                        sym("while"),
                        [sym("<"), sym("c"), sym("nchunks")],
                        [
                          sym("let"),
                          [
                            [
                              sym("hi"),
                              sym("i64"),
                              [sym("udiv"), [sym("*"), [sym("+"), sym("c"), 1n], sym("n")], sym("nchunks")]
                            ]
                          ],
                          [
                            sym("storex"),
                            sym("i64"),
                            [sym("i64->ptr"), sym("in_a")],
                            sym("c"),
                            8n,
                            0n,
                            [sym("or"), [sym("shl"), sym("prev"), 32n], sym("hi")]
                          ],
                          [sym("set!"), sym("prev"), sym("hi")]
                        ],
                        [sym("set!"), sym("c"), [sym("+"), sym("c"), 1n]]
                      ],
                      [sym("call-void"), "rt_w2p_pool_run_l0", sym("job")],
                      [
                        sym("let"),
                        [
                          [sym("out_a"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 40n]],
                          [sym("local_out"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 256n]]]
                        ],
                        [
                          sym("memcpy"),
                          [sym("i64->ptr"), sym("local_out")],
                          [sym("i64->ptr"), sym("out_a")],
                          [sym("shl"), sym("nchunks"), 3n]
                        ],
                        [sym("call-void"), "rt_w2p_tc_lock_clr", 4n],
                        [sym("call-void"), "rt_spin_unlock", sym("l0lk")],
                        [sym("call-void"), "rt_w2p_pool_check_traps", sym("local_out"), sym("nchunks"), 0n, 0n, 0n],
                        [
                          sym("ret"),
                          [sym("call"), "rt_w2p_pmap_vec_dec_chunks", sym("local_out"), sym("nchunks"), sym("n")]
                        ]
                      ]
                    ]
                  ]
                ],
                [
                  sym("let"),
                  [
                    [sym("out"), sym("val"), [sym("call"), "rt_w2p_alloc_vec_nil", sym("n")]],
                    [sym("i"), sym("i64"), 0n],
                    [sym("av"), sym("val"), [sym("call"), "rt_w2p_alloc_vec_nil", 1n]]
                  ],
                  [
                    sym("while"),
                    [sym("<"), sym("i"), sym("n")],
                    [sym("call-void"), "rt_w1s_sb_tick"],
                    [
                      sym("let"),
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
                        ]
                      ],
                      [
                        sym("call-void"),
                        "rt_rem_slot",
                        [sym("+"), [sym("-"), [sym("val->i64"), sym("av")], 5n], 16n],
                        [sym("val->i64"), sym("el")]
                      ],
                      [
                        sym("let"),
                        [[sym("rv"), sym("val"), [sym("call"), "rt_call_clo_task_vec", sym("fn"), sym("av")]]],
                        [
                          sym("call-void"),
                          "rt_rem_slot",
                          [sym("+"), [sym("-"), [sym("val->i64"), sym("out")], 5n], [sym("+"), 16n, [sym("*"), sym("i"), 8n]]],
                          [sym("val->i64"), sym("rv")]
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
        ]
      ]
    ]
  ];
}

/** Part 16b of the work-steal pool routine bundle: parallel decode of pmap-vec task images into the caller's heap. */
// local
function xaAirRtW2pPoolPart16b(): unknown {
  return [
    [
      sym("routine"),
      "rt_w2p_pool_rec_set",
      [[sym("arr"), sym("i64")], [sym("m"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]]],
        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69656n]], 0n, 0n],
        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69664n]], 0n, 0n],
        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69672n]], 0n, sym("arr")],
        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69680n]], 0n, sym("m")],
        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69688n]], 0n, 0n]
      ]
    ],
    [
      sym("routine"),
      "rt_w2p_pool_dec_par_p",
      [[sym("e"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("if"), [sym("!="), [sym("and"), sym("e"), 7n], 1n], [sym("ret"), 0n]],
      [
        sym("let"),
        [[sym("msg"), sym("i64"), [sym("and"), sym("e"), -8n]]],
        [
          sym("if"),
          [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("msg")], 40n], 0n],
          [sym("ret"), 0n]
        ],
        [
          sym("ret"),
          [
            sym("select"),
            [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("msg")], 32n], 0n],
            1n,
            0n
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w2p_pool_decode_par",
      [[sym("arr"), sym("i64")], [sym("m"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [
        sym("if"),
        [
          sym("<"),
          [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_nworkers"]], 0n],
          2n
        ],
        [sym("ret"), 0n]
      ],
      [
        sym("let"),
        [
          [sym("total"), sym("i64"), 0n],
          [sym("k"), sym("i64"), 0n],
          [sym("l0lk"), sym("i64"), [sym("sym-addr"), "rt_pool_l0_lock"]]
        ],
        [
          sym("while"),
          [sym("<"), sym("k"), sym("m")],
          [
            sym("let"),
            [[sym("e"), sym("i64"), [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("arr")], sym("k"), 8n, 0n]]],
            [
              sym("if"),
              [sym("!="), [sym("call"), "rt_w2p_pool_dec_par_p", sym("e")], 0n],
              [
                sym("set!"),
                sym("total"),
                [
                  sym("+"),
                  sym("total"),
                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("and"), sym("e"), -8n]], 32n]
                ]
              ]
            ]
          ],
          [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
        ],
        [
          sym("if"),
          [sym("or"), [sym("u<"), sym("total"), 65536n], [sym("u>"), sym("total"), 536870912n]],
          [sym("ret"), 0n]
        ],
        [
          sym("let-mv"),
          [[sym("old"), sym("i64")], [sym("ok"), sym("b1")]],
          [sym("cas"), sym("i64"), [sym("i64->ptr"), sym("l0lk")], 0n, 0n, 1n],
          [sym("if"), [sym("not"), sym("ok")], [sym("ret"), 0n]]
        ],
        [sym("call-void"), "rt_w2p_tc_lock_set", 4n],
        [
          sym("let*"),
          [
            [sym("base"), sym("i64"), [sym("call"), "rt_alloc", sym("total")]],
            [sym("job"), sym("i64"), [sym("call"), "rt_w2p_pool_prep_job", 5n, sym("m"), sym("l0lk")]],
            [sym("in_a"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 32n]],
            [sym("out_a"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 40n]],
            [sym("off"), sym("i64"), sym("base")]
          ],
          [sym("set!"), sym("k"), 0n],
          [
            sym("while"),
            [sym("<"), sym("k"), sym("m")],
            [
              sym("let"),
              [[sym("e"), sym("i64"), [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("arr")], sym("k"), 8n, 0n]]],
              [
                sym("if"),
                [sym("!="), [sym("call"), "rt_w2p_pool_dec_par_p", sym("e")], 0n],
                [
                  sym("progn"),
                  [
                    sym("storex"),
                    sym("i64"),
                    [sym("i64->ptr"), sym("in_a")],
                    sym("k"),
                    8n,
                    0n,
                    [sym("and"), sym("e"), -8n]
                  ],
                  [sym("storex"), sym("i64"), [sym("i64->ptr"), sym("out_a")], sym("k"), 8n, 0n, sym("off")],
                  [
                    sym("set!"),
                    sym("off"),
                    [
                      sym("+"),
                      sym("off"),
                      [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("and"), sym("e"), -8n]], 32n]
                    ]
                  ]
                ],
                [sym("storex"), sym("i64"), [sym("i64->ptr"), sym("in_a")], sym("k"), 8n, 0n, 0n]
              ]
            ],
            [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
          ],
          [sym("call-void"), "rt_w2p_pool_run_l0", sym("job")],
          [sym("call-void"), "rt_w2p_tc_lock_clr", 4n],
          [sym("call-void"), "rt_spin_unlock", sym("l0lk")],
          [sym("ret"), sym("base")]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w2p_pool_dec_at",
      [[sym("e"), sym("i64")], [sym("dst"), sym("i64")]],
      sym("->"),
      [sym("val")],
      [
        sym("let*"),
        [
          [sym("msg"), sym("i64"), [sym("and"), sym("e"), -8n]],
          [sym("root"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("msg")], 24n]]
        ],
        [sym("call-void"), "rt_w2p_msg_free", sym("msg")],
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
    ],
    [
      sym("routine"),
      "rt_w2p_pmap_vec_dec_direct",
      [[sym("arr"), sym("i64")], [sym("n"), sym("i64")]],
      sym("->"),
      [sym("val")],
      [sym("call-void"), "rt_w2p_pool_rec_set", sym("arr"), sym("n")],
      [
        sym("let*"),
        [
          [sym("out"), sym("val"), [sym("call"), "rt_w2p_alloc_vec_nil", sym("n")]],
          [sym("off"), sym("i64"), [sym("call"), "rt_w2p_pool_decode_par", sym("arr"), sym("n")]],
          [sym("k"), sym("i64"), 0n]
        ],
        [
          sym("if"),
          [sym("!="), sym("off"), 0n],
          [
            sym("while"),
            [sym("<"), sym("k"), sym("n")],
            [
              sym("let"),
              [[sym("e"), sym("i64"), [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("arr")], sym("k"), 8n, 0n]]],
              [
                sym("if"),
                [sym("!="), [sym("call"), "rt_w2p_pool_dec_par_p", sym("e")], 0n],
                [
                  sym("let"),
                  [
                    [
                      sym("sz"),
                      sym("i64"),
                      [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("and"), sym("e"), -8n]], 32n]
                    ]
                  ],
                  [sym("storex"), sym("i64"), [sym("i64->ptr"), sym("arr")], sym("k"), 8n, 0n, 5n],
                  [
                    sym("let"),
                    [[sym("dv"), sym("val"), [sym("call"), "rt_w2p_pool_dec_at", sym("e"), sym("off")]]],
                    [
                      sym("call-void"),
                      "rt_rem_slot",
                      [
                        sym("+"),
                        [sym("-"), [sym("val->i64"), sym("out")], 5n],
                        [sym("+"), 16n, [sym("shl"), sym("k"), 3n]]
                      ],
                      [sym("val->i64"), sym("dv")]
                    ]
                  ],
                  [sym("set!"), sym("off"), [sym("+"), sym("off"), sym("sz")]]
                ]
              ]
            ],
            [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
          ]
        ],
        [sym("set!"), sym("k"), 0n],
        [
          sym("while"),
          [sym("<"), sym("k"), sym("n")],
          [
            sym("let"),
            [[sym("e"), sym("i64"), [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("arr")], sym("k"), 8n, 0n]]],
            [
              sym("if"),
              [sym("!="), sym("e"), 5n],
              [
                sym("let"),
                [[sym("dv"), sym("val"), [sym("call"), "rt_w2p_pool_dec_out", sym("e"), 0n]]],
                [sym("storex"), sym("i64"), [sym("i64->ptr"), sym("arr")], sym("k"), 8n, 0n, 5n],
                [
                  sym("call-void"),
                  "rt_rem_slot",
                  [
                    sym("+"),
                    [sym("-"), [sym("val->i64"), sym("out")], 5n],
                    [sym("+"), 16n, [sym("shl"), sym("k"), 3n]]
                  ],
                  [sym("val->i64"), sym("dv")]
                ]
              ]
            ]
          ],
          [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
        ],
        [sym("call"), "rt_w2p_pool_rec_clear"],
        [sym("ret"), sym("out")]
      ]
    ],
    [
      sym("routine"),
      "rt_w2p_pmap_vec_put_chunk",
      [[sym("out"), sym("val")], [sym("subv"), sym("val")], [sym("lo"), sym("i64")]],
      sym("->"),
      null,
      [
        sym("let"),
        [
          [
            sym("sn"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("subv")], 5n]], 8n]
          ],
          [sym("si"), sym("i64"), 0n]
        ],
        [
          sym("while"),
          [sym("<"), sym("si"), sym("sn")],
          [
            sym("let"),
            [
              [
                sym("el"),
                sym("val"),
                [
                  sym("loadx"),
                  sym("val"),
                  [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("subv")], 5n]],
                  sym("si"),
                  8n,
                  16n
                ]
              ]
            ],
            [
              sym("call-void"),
              "rt_rem_slot",
              [
                sym("+"),
                [sym("-"), [sym("val->i64"), sym("out")], 5n],
                [sym("+"), 16n, [sym("shl"), [sym("+"), sym("lo"), sym("si")], 3n]]
              ],
              [sym("val->i64"), sym("el")]
            ]
          ],
          [sym("set!"), sym("si"), [sym("+"), sym("si"), 1n]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w2p_pmap_vec_dec_chunks",
      [[sym("arr"), sym("i64")], [sym("nchunks"), sym("i64")], [sym("n"), sym("i64")]],
      sym("->"),
      [sym("val")],
      [sym("call-void"), "rt_w2p_pool_rec_set", sym("arr"), sym("nchunks")],
      [
        sym("let*"),
        [
          [sym("out"), sym("val"), [sym("call"), "rt_w2p_alloc_vec_nil", sym("n")]],
          [sym("off"), sym("i64"), [sym("call"), "rt_w2p_pool_decode_par", sym("arr"), sym("nchunks")]],
          [sym("ci"), sym("i64"), 0n]
        ],
        [
          sym("if"),
          [sym("!="), sym("off"), 0n],
          [
            sym("while"),
            [sym("<"), sym("ci"), sym("nchunks")],
            [
              sym("let"),
              [[sym("e"), sym("i64"), [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("arr")], sym("ci"), 8n, 0n]]],
              [
                sym("if"),
                [sym("!="), [sym("call"), "rt_w2p_pool_dec_par_p", sym("e")], 0n],
                [
                  sym("let"),
                  [
                    [
                      sym("sz"),
                      sym("i64"),
                      [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("and"), sym("e"), -8n]], 32n]
                    ]
                  ],
                  [sym("storex"), sym("i64"), [sym("i64->ptr"), sym("arr")], sym("ci"), 8n, 0n, 5n],
                  [
                    sym("let"),
                    [[sym("subv"), sym("val"), [sym("call"), "rt_w2p_pool_dec_at", sym("e"), sym("off")]]],
                    [
                      sym("call-void"),
                      "rt_w2p_pmap_vec_put_chunk",
                      sym("out"),
                      sym("subv"),
                      [sym("udiv"), [sym("*"), sym("ci"), sym("n")], sym("nchunks")]
                    ]
                  ],
                  [sym("set!"), sym("off"), [sym("+"), sym("off"), sym("sz")]]
                ]
              ]
            ],
            [sym("set!"), sym("ci"), [sym("+"), sym("ci"), 1n]]
          ]
        ],
        [sym("set!"), sym("ci"), 0n],
        [
          sym("while"),
          [sym("<"), sym("ci"), sym("nchunks")],
          [
            sym("let"),
            [[sym("e"), sym("i64"), [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("arr")], sym("ci"), 8n, 0n]]],
            [
              sym("if"),
              [sym("!="), sym("e"), 5n],
              [
                sym("let"),
                [[sym("subv"), sym("val"), [sym("call"), "rt_w2p_pool_dec_out", sym("e"), 0n]]],
                [sym("storex"), sym("i64"), [sym("i64->ptr"), sym("arr")], sym("ci"), 8n, 0n, 5n],
                [
                  sym("call-void"),
                  "rt_w2p_pmap_vec_put_chunk",
                  sym("out"),
                  sym("subv"),
                  [sym("udiv"), [sym("*"), sym("ci"), sym("n")], sym("nchunks")]
                ]
              ]
            ]
          ],
          [sym("set!"), sym("ci"), [sym("+"), sym("ci"), 1n]]
        ],
        [sym("call"), "rt_w2p_pool_rec_clear"],
        [sym("ret"), sym("out")]
      ]
    ]
  ];
}

/** Piece 1 of rt_b_pfold: parallel chunk dispatch and work-steal execution. */
// local
function xaAirRtW2pPfoldPiece1(): unknown {
  return [
    sym("let*"),
    [
      [sym("k0"), sym("i64"), [sym("shr"), sym("n"), 5n]],
      [
        sym("nchunks"),
        sym("i64"),
        [
          sym("if"),
          [sym("<"), sym("k0"), 1n],
          1n,
          [sym("if"), [sym(">"), sym("k0"), 4096n], 4096n, sym("k0")]
        ]
      ],
      [sym("use_pool"), sym("i64"), 0n],
      [sym("l0lk"), sym("i64"), [sym("sym-addr"), "rt_pool_l0_lock"]]
    ],
    [
      sym("if"),
      [
        sym("and"),
        [sym("!="), [sym("tc-load"), sym("sandbox")], 2n],
        [sym("!="), [sym("tc-load"), sym("non-main")], 2n],
        [sym(">="), sym("nchunks"), 2n],
        [sym("=="), [sym("call"), "rt_w2p_in_jit_call_p"], 0n]
      ],
      [
        sym("progn"),
        [sym("call-void"), "rt_w2p_enter_multicore"],
        [sym("call-void"), "rt_pool_ensure_init"],
        [
          sym("if"),
          [
            sym(">"),
            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_nworkers"]], 0n],
            0n
          ],
          [
            sym("let-mv"),
            [[sym("old"), sym("i64")], [sym("ok"), sym("b1")]],
            [sym("cas"), sym("i64"), [sym("i64->ptr"), sym("l0lk")], 0n, 0n, 1n],
            [
              sym("if"),
              sym("ok"),
              [sym("progn"), [sym("call-void"), "rt_w2p_tc_lock_set", 4n], [sym("set!"), sym("use_pool"), 1n]]
            ]
          ]
        ]
      ]
    ],
    [
      sym("if"),
      [sym("!="), sym("use_pool"), 0n],
      [
        sym("let"),
        [[sym("coll"), sym("val"), sym("xs")]],
        [
          sym("if"),
          [sym("!="), sym("is_list"), 0n],
          [
            sym("let"),
            [
              [sym("v"), sym("val"), [sym("call"), "rt_w2p_alloc_vec_nil", sym("n")]],
              [sym("c2"), sym("val"), sym("xs")],
              [sym("i"), sym("i64"), 0n]
            ],
            [
              sym("while"),
              [sym("<"), sym("i"), sym("n")],
              [
                sym("let"),
                [
                  [
                    sym("hd"),
                    sym("val"),
                    [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("c2")], 1n]], 8n]
                  ],
                  [
                    sym("tl"),
                    sym("val"),
                    [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("c2")], 1n]], 16n]
                  ]
                ],
                [
                  sym("storex"),
                  sym("val"),
                  [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("v")], 5n]],
                  sym("i"),
                  8n,
                  16n,
                  sym("hd")
                ],
                [sym("set!"), sym("c2"), sym("tl")]
              ],
              [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
            ],
            [sym("set!"), sym("coll"), sym("v")]
          ]
        ],
        [
          sym("let*"),
          [
            [sym("ctx"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 24n]]],
            [sym("job"), sym("i64"), [sym("call"), "rt_w2p_pool_prep_job", 4n, sym("nchunks"), sym("l0lk")]],
            [sym("in_a"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 32n]],
            [sym("c"), sym("i64"), 0n],
            [sym("prev"), sym("i64"), 0n]
          ],
          [sym("store"), sym("val"), [sym("i64->ptr"), sym("ctx")], 0n, sym("coll")],
          [sym("store"), sym("val"), [sym("i64->ptr"), sym("ctx")], 8n, sym("combine")],
          [sym("store"), sym("val"), [sym("i64->ptr"), sym("ctx")], 16n, sym("init")],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 24n, sym("ctx")],
          [sym("store"), sym("val"), [sym("i64->ptr"), sym("job")], 56n, sym("map_fn")],
          [
            sym("while"),
            [sym("<"), sym("c"), sym("nchunks")],
            [
              sym("let"),
              [
                [
                  sym("hi"),
                  sym("i64"),
                  [sym("udiv"), [sym("*"), [sym("+"), sym("c"), 1n], sym("n")], sym("nchunks")]
                ]
              ],
              [
                sym("storex"),
                sym("i64"),
                [sym("i64->ptr"), sym("in_a")],
                sym("c"),
                8n,
                0n,
                [sym("or"), [sym("shl"), sym("prev"), 32n], sym("hi")]
              ],
              [sym("set!"), sym("prev"), sym("hi")]
            ],
            [sym("set!"), sym("c"), [sym("+"), sym("c"), 1n]]
          ],
          [sym("call-void"), "rt_w2p_pool_run_l0", sym("job")],
          [
            sym("let*"),
            [
              [sym("out_a"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 40n]],
              [sym("mbytes"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 48n]],
              [sym("local_out"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 1008n]]],
              [sym("res_arr"), sym("i64"), sym("out_a")]
            ],
            [
              sym("if"),
              [sym("=="), sym("mbytes"), 0n],
              [
                sym("progn"),
                [
                  sym("memcpy"),
                  [sym("i64->ptr"), sym("local_out")],
                  [sym("i64->ptr"), sym("out_a")],
                  [sym("shl"), sym("nchunks"), 3n]
                ],
                [sym("set!"), sym("res_arr"), sym("local_out")]
              ]
            ],
            [sym("call-void"), "rt_w2p_tc_lock_clr", 4n],
            [sym("call-void"), "rt_spin_unlock", sym("l0lk")],
            [
              sym("let"),
              [[sym("tc0"), sym("i64"), [sym("tc-load"), sym("base")]]],
              [
                sym("store"),
                sym("i64"),
                [sym("i64->ptr"), [sym("+"), sym("tc0"), 69656n]],
                0n,
                [sym("if"), [sym("!="), sym("mbytes"), 0n], sym("job"), 0n]
              ],
              [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc0"), 69664n]], 0n, sym("mbytes")],
              [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc0"), 69672n]], 0n, sym("res_arr")],
              [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc0"), 69680n]], 0n, sym("nchunks")],
              [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc0"), 69688n]], 0n, 0n]
            ],
            [
              sym("let"),
              [
                [sym("cvec"), sym("val"), [sym("call"), "rt_w2p_alloc_vec_nil", sym("nchunks")]],
                [sym("ci"), sym("i64"), 0n],
                [sym("errj"), sym("i64"), -1n],
                [sym("err_msg"), sym("val"), [null]]
              ],
              [
                sym("while"),
                [sym("<"), sym("ci"), sym("nchunks")],
                [
                  sym("if"),
                  [
                    sym("=="),
                    [
                      sym("and"),
                      [
                        sym("load-acq"),
                        sym("i64"),
                        [sym("i64->ptr"), [sym("+"), sym("res_arr"), [sym("shl"), sym("ci"), 3n]]],
                        0n
                      ],
                      7n
                    ],
                    3n
                  ],
                  [sym("progn"), [sym("set!"), sym("errj"), sym("ci")], [sym("break")]]
                ],
                [
                  sym("let"),
                  [
                    [
                      sym("dv"),
                      sym("val"),
                      [
                        sym("call"),
                        "rt_w2p_pool_dec_out",
                        [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("res_arr")], sym("ci"), 8n, 0n],
                        0n
                      ]
                    ]
                  ],
                  [sym("storex"), sym("i64"), [sym("i64->ptr"), sym("res_arr")], sym("ci"), 8n, 0n, 0n],
                  [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 69688n]],
                    0n,
                    [sym("+"), sym("ci"), 1n]
                  ],
                  [
                    sym("call-void"),
                    "rt_rem_slot",
                    [
                      sym("+"),
                      [sym("-"), [sym("val->i64"), sym("cvec")], 5n],
                      [sym("+"), 16n, [sym("*"), sym("ci"), 8n]]
                    ],
                    [sym("val->i64"), sym("dv")]
                  ]
                ],
                [sym("set!"), sym("ci"), [sym("+"), sym("ci"), 1n]]
              ],
              [
                sym("if"),
                [sym("<"), sym("errj"), 0n],
                [
                  sym("progn"),
                  [
                    sym("if"),
                    [sym("!="), sym("mbytes"), 0n],
                    [sym("sys-void"), sym("munmap"), sym("job"), sym("mbytes")]
                  ],
                  [
                    sym("let"),
                    [[sym("_clr"), sym("i64"), [sym("call"), "rt_w2p_pool_rec_clear"]]],
                    [sym("set!"), sym("_clr"), 0n]
                  ]
                ],
                [
                  sym("set!"),
                  sym("err_msg"),
                  [
                    sym("call"),
                    "rt_w2p_pfold_take_err",
                    sym("res_arr"),
                    sym("errj"),
                    sym("nchunks"),
                    sym("mbytes"),
                    sym("job")
                  ]
                ]
              ],
              [
                sym("let"),
                [
                  [
                    sym("acc"),
                    sym("val"),
                    [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cvec")], 5n]], 16n]
                  ],
                  [sym("av2"), sym("val"), [sym("call"), "rt_w2p_alloc_vec_nil", 2n]],
                  [sym("k"), sym("i64"), 1n],
                  [sym("kend"), sym("i64"), [sym("if"), [sym("<"), sym("errj"), 0n], sym("nchunks"), sym("errj")]]
                ],
                [
                  sym("while"),
                  [sym("<"), sym("k"), sym("kend")],
                  [
                    sym("call-void"),
                    "rt_rem_slot",
                    [sym("+"), [sym("-"), [sym("val->i64"), sym("av2")], 5n], 16n],
                    [sym("val->i64"), sym("acc")]
                  ],
                  [
                    sym("call-void"),
                    "rt_rem_slot",
                    [sym("+"), [sym("-"), [sym("val->i64"), sym("av2")], 5n], 24n],
                    [
                      sym("val->i64"),
                      [
                        sym("loadx"),
                        sym("val"),
                        [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cvec")], 5n]],
                        sym("k"),
                        8n,
                        16n
                      ]
                    ]
                  ],
                  [sym("set!"), sym("acc"), [sym("call"), "rt_call_clo_task_vec", sym("combine"), sym("av2")]],
                  [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
                ],
                [
                  sym("if"),
                  [sym(">="), sym("errj"), 0n],
                  [
                    sym("let"),
                    [
                      [
                        sym("emsg"),
                        sym("val"),
                        [
                          sym("if"),
                          [sym("=="), [sym("and"), [sym("val->i64"), sym("err_msg")], 7n], 2n],
                          sym("err_msg"),
                          [sym("call"), "rt_b_format_sexp", sym("err_msg")]
                        ]
                      ],
                      [sym("av"), sym("ptr"), [sym("alloca"), 8n]]
                    ],
                    [sym("store"), sym("val"), sym("av"), 0n, sym("emsg")],
                    [sym("call-void"), "rt_b_error", 1n, sym("av")]
                  ]
                ],
                [sym("ret"), sym("acc")]
              ]
            ]
          ]
        ]
      ]
    ]
  ];
}

/** Piece 2 of rt_b_pfold: deterministic binary tree reduction of chunk results. */
// local
function xaAirRtW2pPfoldPiece2(): unknown {
  return [
    [
      sym("let"),
      [
        [sym("c"), sym("i64"), 0n],
        [sym("idx"), sym("i64"), 0n],
        [sym("cur"), sym("val"), sym("xs")],
        [sym("total"), sym("val"), sym("init")],
        [sym("av1"), sym("val"), [sym("call"), "rt_w2p_alloc_vec_nil", 1n]],
        [sym("av2"), sym("val"), [sym("call"), "rt_w2p_alloc_vec_nil", 2n]]
      ],
      [
        sym("while"),
        [sym("<"), sym("c"), sym("nchunks")],
        [
          sym("let"),
          [
            [
              sym("hi"),
              sym("i64"),
              [sym("udiv"), [sym("*"), [sym("+"), sym("c"), 1n], sym("n")], sym("nchunks")]
            ],
            [sym("cacc"), sym("val"), sym("init")]
          ],
          [
            sym("while"),
            [sym("<"), sym("idx"), sym("hi")],
            [sym("call-void"), "rt_w1s_sb_tick"],
            [
              sym("let"),
              [[sym("el"), sym("val"), [null]]],
              [
                sym("if"),
                [sym("!="), sym("is_list"), 0n],
                [
                  sym("progn"),
                  [
                    sym("set!"),
                    sym("el"),
                    [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cur")], 1n]], 8n]
                  ],
                  [
                    sym("set!"),
                    sym("cur"),
                    [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cur")], 1n]], 16n]
                  ]
                ],
                [sym("set!"), sym("el"), [sym("call"), "rt_w2p_coll_elem", sym("xs"), sym("idx")]]
              ],
              [
                sym("call-void"),
                "rt_rem_slot",
                [sym("+"), [sym("-"), [sym("val->i64"), sym("av1")], 5n], 16n],
                [sym("val->i64"), sym("el")]
              ],
              [
                sym("let"),
                [[sym("mv"), sym("val"), [sym("call"), "rt_call_clo_task_vec", sym("map_fn"), sym("av1")]]],
                [
                  sym("call-void"),
                  "rt_rem_slot",
                  [sym("+"), [sym("-"), [sym("val->i64"), sym("av2")], 5n], 16n],
                  [sym("val->i64"), sym("cacc")]
                ],
                [
                  sym("call-void"),
                  "rt_rem_slot",
                  [sym("+"), [sym("-"), [sym("val->i64"), sym("av2")], 5n], 24n],
                  [sym("val->i64"), sym("mv")]
                ],
                [sym("set!"), sym("cacc"), [sym("call"), "rt_call_clo_task_vec", sym("combine"), sym("av2")]]
              ]
            ],
            [sym("set!"), sym("idx"), [sym("+"), sym("idx"), 1n]]
          ],
          [
            sym("if"),
            [sym("=="), sym("c"), 0n],
            [sym("set!"), sym("total"), sym("cacc")],
            [
              sym("progn"),
              [
                sym("call-void"),
                "rt_rem_slot",
                [sym("+"), [sym("-"), [sym("val->i64"), sym("av2")], 5n], 16n],
                [sym("val->i64"), sym("total")]
              ],
              [
                sym("call-void"),
                "rt_rem_slot",
                [sym("+"), [sym("-"), [sym("val->i64"), sym("av2")], 5n], 24n],
                [sym("val->i64"), sym("cacc")]
              ],
              [sym("set!"), sym("total"), [sym("call"), "rt_call_clo_task_vec", sym("combine"), sym("av2")]]
            ]
          ]
        ],
        [sym("set!"), sym("c"), [sym("+"), sym("c"), 1n]]
      ],
      [sym("ret"), sym("total")]
    ]
  ];
}

/** Wasm32 single-threaded pfold body matching rt_b_pfold's exact chunk reduction tree and error precedence. */
// local
function xaAirRtW2pPfoldWasmPiece(): unknown {
  return [
    [
      sym("let*"),
      [
        [sym("k0"), sym("i64"), [sym("shr"), sym("n"), 5n]],
        [
          sym("nchunks"),
          sym("i64"),
          [
            sym("if"),
            [sym("<"), sym("k0"), 1n],
            1n,
            [sym("if"), [sym(">"), sym("k0"), 4096n], 4096n, sym("k0")]
          ]
        ],
        [sym("c"), sym("i64"), 0n],
        [sym("idx"), sym("i64"), 0n],
        [sym("cur"), sym("val"), sym("xs")],
        [sym("total"), sym("val"), sym("init")]
      ],
      [
        sym("while"),
        [sym("<"), sym("c"), sym("nchunks")],
        [
          sym("let"),
          [
            [
              sym("hi"),
              sym("i64"),
              [sym("udiv"), [sym("*"), [sym("+"), sym("c"), 1n], sym("n")], sym("nchunks")]
            ],
            [sym("cacc"), sym("val"), sym("init")]
          ],
          [
            sym("while"),
            [sym("<"), sym("idx"), sym("hi")],
            [
              sym("let"),
              [[sym("el"), sym("val"), [null]]],
              [
                sym("if"),
                [sym("!="), sym("is_list"), 0n],
                [
                  sym("progn"),
                  [
                    sym("set!"),
                    sym("el"),
                    [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cur")], 1n]], 8n]
                  ],
                  [
                    sym("set!"),
                    sym("cur"),
                    [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cur")], 1n]], 16n]
                  ]
                ],
                [sym("set!"), sym("el"), [sym("call"), "rt_w2p_coll_elem", sym("xs"), sym("idx")]]
              ],
              [
                sym("let"),
                [
                  [
                    sym("mv"),
                    sym("val"),
                    [
                      sym("if"),
                      [sym("=="), [sym("tc-load"), sym("arena-depth")], 0n],
                      [sym("call-clo"), sym("map_fn"), sym("el")],
                      [sym("call"), "rt_w2p_wasm_call1", sym("map_fn"), sym("el")]
                    ]
                  ]
                ],
                [
                  sym("set!"),
                  sym("cacc"),
                  [
                    sym("if"),
                    [sym("=="), [sym("tc-load"), sym("arena-depth")], 0n],
                    [sym("call-clo"), sym("combine"), sym("cacc"), sym("mv")],
                    [sym("call"), "rt_w2p_wasm_call2", sym("combine"), sym("cacc"), sym("mv")]
                  ]
                ]
              ]
            ],
            [sym("set!"), sym("idx"), [sym("+"), sym("idx"), 1n]]
          ],
          [
            sym("if"),
            [sym("=="), sym("c"), 0n],
            [sym("set!"), sym("total"), sym("cacc")],
            [
              sym("set!"),
              sym("total"),
              [
                sym("if"),
                [sym("=="), [sym("tc-load"), sym("arena-depth")], 0n],
                [sym("call-clo"), sym("combine"), sym("total"), sym("cacc")],
                [sym("call"), "rt_w2p_wasm_call2", sym("combine"), sym("total"), sym("cacc")]
              ]
            ]
          ]
        ],
        [sym("set!"), sym("c"), [sym("+"), sym("c"), 1n]]
      ],
      [sym("ret"), sym("total")]
    ]
  ];
}

/** Rebuilds rt_b_pfold from quoted pieces so every helper stays under the size cap. */
// local
function xaAirRtW2pPfoldForm(): unknown {
  return xaAirRtW2pConcat(
    [
      [
        sym("routine"),
        "rt_b_pfold",
        [
          [sym("map_fn"), sym("val")],
          [sym("combine"), sym("val")],
          [sym("init"), sym("val")],
          [sym("xs"), sym("val")]
        ],
        sym("->"),
        [sym("val")],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), [sym("val->i64"), sym("map_fn")], 7n], 4n],
            [sym("!="), [sym("and"), [sym("val->i64"), sym("combine")], 7n], 4n]
          ],
          [sym("progn"), [sym("call-void"), "rt_err_notfn"], [sym("ret"), [null]]]
        ],
        [
          sym("impl"),
          [sym("wasm32"), [sym("progn")]],
          [
            sym("portable"),
            [sym("call-void"), "rt_ext_bytes_prescan_no_host", [sym("val->i64"), sym("map_fn")]],
            [sym("call-void"), "rt_ext_bytes_prescan_no_host", [sym("val->i64"), sym("combine")]],
            [sym("call-void"), "rt_ext_bytes_prescan_no_host", [sym("val->i64"), sym("init")]],
            [sym("call-void"), "rt_ext_bytes_prescan_no_host", [sym("val->i64"), sym("xs")]]
          ]
        ],
        [sym("if"), [sym("=="), [sym("val->i64"), sym("xs")], 7n], [sym("ret"), sym("init")]]
      ],
      [
        xaAirRtW2pConcat(
          [
            [
              sym("let"),
              [
                [sym("is_list"), sym("i64"), 0n],
                [sym("n"), sym("i64"), 0n],
                [sym("wx"), sym("i64"), [sym("val->i64"), sym("xs")]]
              ],
              [
                sym("if"),
                [sym("=="), [sym("and"), sym("wx"), 7n], 1n],
                [
                  sym("let"),
                  [[sym("cur"), sym("val"), sym("xs")]],
                  [sym("set!"), sym("is_list"), 1n],
                  [
                    sym("while"),
                    [sym("!="), [sym("val->i64"), sym("cur")], 7n],
                    [
                      sym("if"),
                      [sym("!="), [sym("and"), [sym("val->i64"), sym("cur")], 7n], 1n],
                      [sym("progn"), [sym("call-void"), "rt_err_pair"], [sym("ret"), [null]]]
                    ],
                    [sym("set!"), sym("n"), [sym("+"), sym("n"), 1n]],
                    [
                      sym("set!"),
                      sym("cur"),
                      [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cur")], 1n]], 16n]
                    ]
                  ]
                ],
                [
                  sym("if"),
                  [sym("=="), [sym("and"), sym("wx"), 7n], 5n],
                  [
                    sym("let"),
                    [
                      [
                        sym("sub"),
                        sym("i64"),
                        [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wx"), 5n]], 0n], 248n]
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
                      [sym("set!"), sym("n"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wx"), 5n]], 8n]],
                      [sym("progn"), [sym("call-void"), "rt_err_type"], [sym("ret"), [null]]]
                    ]
                  ],
                  [sym("progn"), [sym("call-void"), "rt_err_type"], [sym("ret"), [null]]]
                ]
              ],
              [sym("if"), [sym("=="), sym("n"), 0n], [sym("ret"), sym("init")]]
            ],
            [
              [
                sym("impl"),
                cons(sym("wasm32"), xaAirRtW2pPfoldWasmPiece()),
                [sym("portable"), xaAirRtW2pConcat([xaAirRtW2pPfoldPiece1(), xaAirRtW2pPfoldPiece2()])]
              ]
            ]
          ]
        )
      ]
    ]
  );
}

/** Piece 1 of rt_b_par_run: L0 pool batch dispatch branch. */
// local
function xaAirRtW2pParRunPiece1(): unknown {
  return [
    sym("if"),
    [sym("!="), [sym("tc-load"), sym("non-main")], 2n],
    [
      sym("let"),
      [[sym("l0lk"), sym("i64"), [sym("sym-addr"), "rt_pool_l0_lock"]]],
      [sym("call-void"), "rt_w2p_enter_multicore"],
      [sym("call-void"), "rt_pool_ensure_init"],
      [
        sym("if"),
        [
          sym(">"),
          [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_nworkers"]], 0n],
          0n
        ],
        [
          sym("let-mv"),
          [[sym("old"), sym("i64")], [sym("ok"), sym("b1")]],
          [sym("cas"), sym("i64"), [sym("i64->ptr"), sym("l0lk")], 0n, 0n, 1n],
          [
            sym("if"),
            sym("ok"),
            [
              sym("progn"),
              [sym("call-void"), "rt_w2p_tc_lock_set", 4n],
              [
                sym("let*"),
                [
                  [sym("job"), sym("i64"), [sym("call"), "rt_w2p_pool_prep_job", 1n, sym("n"), sym("l0lk")]],
                  [sym("in_a"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 32n]],
                  [sym("k"), sym("i64"), 0n]
                ],
                [
                  sym("while"),
                  [sym("<"), sym("k"), sym("n")],
                  [
                    sym("storex"),
                    sym("val"),
                    [sym("i64->ptr"), sym("in_a")],
                    sym("k"),
                    8n,
                    0n,
                    [
                      sym("loadx"),
                      sym("val"),
                      [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("thunks")], 5n]],
                      sym("k"),
                      8n,
                      16n
                    ]
                  ],
                  [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
                ],
                [sym("call-void"), "rt_w2p_pool_run_l0", sym("job")],
                [
                  sym("let*"),
                  [
                    [sym("out_a"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 40n]],
                    [sym("mbytes"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 48n]],
                    [sym("local_out"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 1008n]]],
                    [sym("res_arr"), sym("i64"), sym("out_a")]
                  ],
                  [
                    sym("if"),
                    [sym("=="), sym("mbytes"), 0n],
                    [
                      sym("progn"),
                      [
                        sym("memcpy"),
                        [sym("i64->ptr"), sym("local_out")],
                        [sym("i64->ptr"), sym("out_a")],
                        [sym("shl"), sym("n"), 3n]
                      ],
                      [sym("set!"), sym("res_arr"), sym("local_out")]
                    ]
                  ],
                  [sym("call-void"), "rt_w2p_tc_lock_clr", 4n],
                  [sym("call-void"), "rt_spin_unlock", sym("l0lk")],
                  [
                    sym("call-void"),
                    "rt_w2p_pool_check_traps",
                    sym("res_arr"),
                    sym("n"),
                    [sym("if"), [sym("!="), sym("mbytes"), 0n], 1n, 0n],
                    sym("job"),
                    0n
                  ],
                  [
                    sym("let"),
                    [[sym("tc0"), sym("i64"), [sym("tc-load"), sym("base")]]],
                    [
                      sym("store"),
                      sym("i64"),
                      [sym("i64->ptr"), [sym("+"), sym("tc0"), 69656n]],
                      0n,
                      [sym("if"), [sym("!="), sym("mbytes"), 0n], sym("job"), 0n]
                    ],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc0"), 69664n]], 0n, sym("mbytes")],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc0"), 69672n]], 0n, sym("res_arr")],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc0"), 69680n]], 0n, sym("n")],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc0"), 69688n]], 0n, 0n]
                  ],
                  [
                    sym("let"),
                    [
                      [sym("out"), sym("val"), [sym("call"), "rt_w2p_alloc_vec_nil", sym("n")]],
                      [sym("m"), sym("i64"), 0n]
                    ],
                    [
                      sym("while"),
                      [sym("<"), sym("m"), sym("n")],
                      [
                        sym("let"),
                        [
                          [
                            sym("dv"),
                            sym("val"),
                            [
                              sym("call"),
                              "rt_w2p_pool_dec_out",
                              [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("res_arr")], sym("m"), 8n, 0n],
                              0n
                            ]
                          ]
                        ],
                        [sym("storex"), sym("i64"), [sym("i64->ptr"), sym("res_arr")], sym("m"), 8n, 0n, 0n],
                        [
                          sym("store"),
                          sym("i64"),
                          [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 69688n]],
                          0n,
                          [sym("+"), sym("m"), 1n]
                        ],
                        [
                          sym("call-void"),
                          "rt_rem_slot",
                          [sym("+"), [sym("-"), [sym("val->i64"), sym("out")], 5n], [sym("+"), 16n, [sym("*"), sym("m"), 8n]]],
                          [sym("val->i64"), sym("dv")]
                        ]
                      ],
                      [sym("set!"), sym("m"), [sym("+"), sym("m"), 1n]]
                    ],
                    [
                      sym("if"),
                      [sym("!="), sym("mbytes"), 0n],
                      [sym("sys-void"), sym("munmap"), sym("job"), sym("mbytes")]
                    ],
                    [
                      sym("let"),
                      [[sym("tc1"), sym("i64"), [sym("tc-load"), sym("base")]]],
                      [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc1"), 69656n]], 0n, 0n],
                      [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc1"), 69664n]], 0n, 0n],
                      [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc1"), 69672n]], 0n, 0n],
                      [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc1"), 69680n]], 0n, 0n],
                      [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc1"), 69688n]], 0n, 0n]
                    ],
                    [sym("ret"), sym("out")]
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

/** Piece 2 of rt_b_par_run: L1 nested pool dispatch branch. */
// local
function xaAirRtW2pParRunPiece2(): unknown {
  return [
    [
      sym("if"),
      [
        sym("and"),
        [
          sym("=="),
          [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 69632n]], 0n],
          0n
        ],
        [sym("<="), sym("n"), 16n]
      ],
      [
        sym("let"),
        [[sym("l1lk"), sym("i64"), [sym("sym-addr"), "rt_pool_l1_lock"]]],
        [
          sym("let-mv"),
          [[sym("old"), sym("i64")], [sym("ok"), sym("b1")]],
          [sym("cas"), sym("i64"), [sym("i64->ptr"), sym("l1lk")], 0n, 0n, 1n],
          [
            sym("if"),
            sym("ok"),
            [
              sym("progn"),
              [sym("call-void"), "rt_w2p_tc_lock_set", 8n],
              [
                sym("let*"),
                [
                  [sym("j1"), sym("i64"), [sym("sym-addr"), "rt_pool_l1_inline_job"]],
                  [sym("j1p"), sym("ptr"), [sym("i64->ptr"), sym("j1")]],
                  [sym("in_a"), sym("i64"), [sym("+"), sym("j1"), 64n]],
                  [sym("out_a"), sym("i64"), [sym("+"), sym("j1"), 192n]],
                  [sym("save_buf"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 3088n]]],
                  [sym("local_out"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 128n]]],
                  [sym("k"), sym("i64"), 0n]
                ],
                [sym("store"), sym("i64"), sym("j1p"), 0n, 1n],
                [sym("store"), sym("i64"), sym("j1p"), 8n, sym("n")],
                [sym("store"), sym("i64"), sym("j1p"), 16n, 0n],
                [sym("store"), sym("i64"), sym("j1p"), 24n, 0n],
                [sym("store"), sym("i64"), sym("j1p"), 32n, sym("in_a")],
                [sym("store"), sym("i64"), sym("j1p"), 40n, sym("out_a")],
                [sym("store"), sym("i64"), sym("j1p"), 48n, 0n],
                [sym("store"), sym("val"), sym("j1p"), 56n, [null]],
                [
                  sym("memset"),
                  [sym("i64->ptr"), sym("out_a")],
                  [sym("trunc"), sym("i8"), 0n],
                  [sym("shl"), sym("n"), 3n]
                ],
                [
                  sym("while"),
                  [sym("<"), sym("k"), sym("n")],
                  [
                    sym("storex"),
                    sym("val"),
                    [sym("i64->ptr"), sym("in_a")],
                    sym("k"),
                    8n,
                    0n,
                    [
                      sym("loadx"),
                      sym("val"),
                      [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("thunks")], 5n]],
                      sym("k"),
                      8n,
                      16n
                    ]
                  ],
                  [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
                ],
                [sym("call-void"), "rt_w2p_pool_enter_steal", sym("save_buf"), 1n],
                [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_l1_done"]], 0n, 0n],
                [
                  sym("store-rel"),
                  sym("i64"),
                  [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_l1_job"]],
                  0n,
                  sym("j1")
                ],
                [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_wake_seq"]], 0n, 1n],
                [
                  sym("sys-void"),
                  sym("futex"),
                  [sym("sym-addr"), "rt_pool_wake_seq"],
                  129n,
                  [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_nworkers"]], 0n],
                  0n,
                  0n,
                  0n
                ],
                [
                  sym("while"),
                  [sym("=="), 1n, 1n],
                  [
                    sym("let"),
                    [[sym("idx"), sym("i64"), [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("j1")], 16n, 1n]]],
                    [sym("if"), [sym("u>="), sym("idx"), sym("n")], [sym("break")]],
                    [sym("call-void"), "rt_pool_exec_task", sym("j1"), sym("idx")],
                    [
                      sym("let"),
                      [
                        [
                          sym("p1"),
                          sym("i64"),
                          [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_l1_done"]], 0n, 1n]
                        ]
                      ],
                      [
                        sym("if"),
                        [sym("u>="), [sym("+"), sym("p1"), 1n], sym("n")],
                        [sym("sys-void"), sym("futex"), [sym("sym-addr"), "rt_pool_l1_done"], 129n, 2147483647n, 0n, 0n, 0n]
                      ]
                    ]
                  ]
                ],
                [
                  sym("while"),
                  [sym("=="), 1n, 1n],
                  [
                    sym("let"),
                    [
                      [
                        sym("d"),
                        sym("i64"),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_l1_done"]], 0n]
                      ]
                    ],
                    [sym("if"), [sym("u>="), sym("d"), sym("n")], [sym("break")]],
                    [sym("sys-void"), sym("futex"), [sym("sym-addr"), "rt_pool_l1_done"], 128n, sym("d"), 0n, 0n, 0n]
                  ]
                ],
                [sym("xchg"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_l1_job"]], 0n, 0n],
                [
                  sym("while"),
                  [sym("=="), 1n, 1n],
                  [
                    sym("let"),
                    [
                      [
                        sym("h"),
                        sym("i64"),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_l1_helpers"]], 0n]
                      ]
                    ],
                    [sym("if"), [sym("=="), sym("h"), 0n], [sym("break")]],
                    [sym("sys-void"), sym("futex"), [sym("sym-addr"), "rt_pool_l1_helpers"], 128n, sym("h"), 0n, 0n, 0n]
                  ]
                ],
                [sym("call-void"), "rt_w2p_pool_exit_steal", sym("save_buf")],
                [
                  sym("memcpy"),
                  [sym("i64->ptr"), sym("local_out")],
                  [sym("i64->ptr"), sym("out_a")],
                  [sym("shl"), sym("n"), 3n]
                ],
                [sym("call-void"), "rt_w2p_tc_lock_clr", 8n],
                [sym("call-void"), "rt_spin_unlock", sym("l1lk")],
                [sym("call-void"), "rt_w2p_pool_check_traps", sym("local_out"), sym("n"), 0n, 0n, 0n],
                [
                  sym("let"),
                  [[sym("tc0"), sym("i64"), [sym("tc-load"), sym("base")]]],
                  [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc0"), 69656n]], 0n, 0n],
                  [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc0"), 69664n]], 0n, 0n],
                  [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc0"), 69672n]], 0n, sym("local_out")],
                  [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc0"), 69680n]], 0n, sym("n")],
                  [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc0"), 69688n]], 0n, 0n]
                ],
                [
                  sym("let"),
                  [
                    [sym("out"), sym("val"), [sym("call"), "rt_w2p_alloc_vec_nil", sym("n")]],
                    [sym("m"), sym("i64"), 0n]
                  ],
                  [
                    sym("while"),
                    [sym("<"), sym("m"), sym("n")],
                    [
                      sym("let"),
                      [
                        [
                          sym("dv"),
                          sym("val"),
                          [
                            sym("call"),
                            "rt_w2p_pool_dec_out",
                            [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("local_out")], sym("m"), 8n, 0n],
                            0n
                          ]
                        ]
                      ],
                      [sym("storex"), sym("i64"), [sym("i64->ptr"), sym("local_out")], sym("m"), 8n, 0n, 0n],
                      [
                        sym("store"),
                        sym("i64"),
                        [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 69688n]],
                        0n,
                        [sym("+"), sym("m"), 1n]
                      ],
                      [
                        sym("call-void"),
                        "rt_rem_slot",
                        [sym("+"), [sym("-"), [sym("val->i64"), sym("out")], 5n], [sym("+"), 16n, [sym("*"), sym("m"), 8n]]],
                        [sym("val->i64"), sym("dv")]
                      ]
                    ],
                    [sym("set!"), sym("m"), [sym("+"), sym("m"), 1n]]
                  ],
                  [
                    sym("let"),
                    [[sym("tc1"), sym("i64"), [sym("tc-load"), sym("base")]]],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc1"), 69672n]], 0n, 0n],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc1"), 69680n]], 0n, 0n],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc1"), 69688n]], 0n, 0n]
                  ],
                  [sym("ret"), sym("out")]
                ]
              ]
            ]
          ]
        ]
      ]
    ]
  ];
}

/** Wasm32 single-threaded par-run body executing thunks[0..n-1] sequentially with fresh arena budgets and GC rooting. */
// local
function xaAirRtW2pParRunWasmPiece(): unknown {
  return [
    [
      sym("let"),
      [
        [sym("out"), sym("val"), [sym("call"), "rt_w2p_alloc_vec_nil", sym("n")]],
        [sym("k"), sym("i64"), 0n]
      ],
      [
        sym("while"),
        [sym("<"), sym("k"), sym("n")],
        [
          sym("let*"),
          [
            [
              sym("th"),
              sym("val"),
              [
                sym("loadx"),
                sym("val"),
                [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("thunks")], 5n]],
                sym("k"),
                8n,
                16n
              ]
            ],
            [
              sym("rv"),
              sym("val"),
              [
                sym("if"),
                [sym("=="), [sym("tc-load"), sym("arena-depth")], 0n],
                [sym("call-clo"), sym("th")],
                [sym("call"), "rt_w2p_wasm_call0", sym("th")]
              ]
            ]
          ],
          [
            sym("call-void"),
            "rt_rem_slot",
            [
              sym("+"),
              [sym("-"), [sym("val->i64"), sym("out")], 5n],
              [sym("+"), 16n, [sym("shl"), sym("k"), 3n]]
            ],
            [sym("val->i64"), sym("rv")]
          ]
        ],
        [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
      ],
      [sym("ret"), sym("out")]
    ]
  ];
}

/** Rebuilds rt_b_par_run from quoted pieces so every helper stays under the size cap. */
// local
function xaAirRtW2pParRunForm(): unknown {
  return xaAirRtW2pConcat(
    [
      [sym("routine"), "rt_b_par_run", [[sym("thunks"), sym("val")]], sym("->"), [sym("val")]],
      [
        xaAirRtW2pConcat(
          [
            [
              sym("let"),
              [[sym("wt"), sym("i64"), [sym("val->i64"), sym("thunks")]]],
              [
                sym("if"),
                [
                  sym("or"),
                  [sym("!="), [sym("and"), sym("wt"), 7n], 5n],
                  [
                    sym("!="),
                    [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wt"), 5n]], 0n], 248n],
                    104n
                  ]
                ],
                [sym("progn"), [sym("call-void"), "rt_err_type"], [sym("ret"), [null]]]
              ],
              [
                sym("impl"),
                [sym("wasm32"), [sym("progn")]],
                [sym("portable"), [sym("call-void"), "rt_ext_bytes_prescan_no_host", sym("wt")]]
              ]
            ],
            [
              xaAirRtW2pConcat(
                [
                  [
                    sym("let"),
                    [
                      [sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wt"), 5n]], 8n]],
                      [sym("i"), sym("i64"), 0n]
                    ],
                    [
                      sym("while"),
                      [sym("<"), sym("i"), sym("n")],
                      [
                        sym("let"),
                        [
                          [
                            sym("th"),
                            sym("val"),
                            [
                              sym("loadx"),
                              sym("val"),
                              [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("thunks")], 5n]],
                              sym("i"),
                              8n,
                              16n
                            ]
                          ]
                        ],
                        [
                          sym("if"),
                          [sym("!="), [sym("and"), [sym("val->i64"), sym("th")], 7n], 4n],
                          [sym("progn"), [sym("call-void"), "rt_err_notfn"], [sym("ret"), [null]]]
                        ]
                      ],
                      [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
                    ],
                    [sym("if"), [sym("=="), sym("n"), 0n], [sym("ret"), [sym("call"), "rt_w2p_alloc_vec_nil", 0n]]]
                  ],
                  [
                    [
                      sym("impl"),
                      cons(sym("wasm32"), xaAirRtW2pParRunWasmPiece()),
                      cons(
                        sym("portable"),
                        [
                          xaAirRtW2pConcat(
                            [
                              [
                                sym("if"),
                                [
                                  sym("and"),
                                  [sym("!="), [sym("tc-load"), sym("sandbox")], 2n],
                                  [sym(">"), sym("n"), 1n],
                                  [sym("=="), [sym("call"), "rt_w2p_in_jit_call_p"], 0n]
                                ]
                              ],
                              [xaAirRtW2pConcat([xaAirRtW2pParRunPiece1(), xaAirRtW2pParRunPiece2()])]
                            ]
                          ),
                          [
                            sym("let"),
                            [
                              [sym("out"), sym("val"), [sym("call"), "rt_w2p_alloc_vec_nil", sym("n")]],
                              [sym("k"), sym("i64"), 0n]
                            ],
                            [
                              sym("while"),
                              [sym("<"), sym("k"), sym("n")],
                              [sym("call-void"), "rt_w1s_sb_tick"],
                              [
                                sym("let*"),
                                [
                                  [
                                    sym("th"),
                                    sym("val"),
                                    [
                                      sym("loadx"),
                                      sym("val"),
                                      [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("thunks")], 5n]],
                                      sym("k"),
                                      8n,
                                      16n
                                    ]
                                  ],
                                  [sym("rv"), sym("val"), [sym("call"), "rt_call_clo_task", sym("th"), 0n, 0n]]
                                ],
                                [
                                  sym("call-void"),
                                  "rt_rem_slot",
                                  [sym("+"), [sym("-"), [sym("val->i64"), sym("out")], 5n], [sym("+"), 16n, [sym("*"), sym("k"), 8n]]],
                                  [sym("val->i64"), sym("rv")]
                                ]
                              ],
                              [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
                            ],
                            [sym("ret"), sym("out")]
                          ]
                        ]
                      )
                    ]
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

/** Part 17 of the work-steal pool routine bundle assembled by xa-air-rt-w2p-pool-routines: rt_b_future .. rt_b_futurep (2 routines). */
// local
function xaAirRtW2pPoolPart17(): unknown {
  return [
    [
      sym("routine"),
      "rt_b_future",
      [[sym("thunk"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("if"),
        [sym("!="), [sym("and"), [sym("val->i64"), sym("thunk")], 7n], 4n],
        [sym("progn"), [sym("call-void"), "rt_err_notfn"], [sym("ret"), [null]]]
      ],
      [
        sym("impl"),
        [
          sym("wasm32"),
          [
            sym("let"),
            [[sym("fp"), sym("i64"), [sym("call"), "rt_alloc", 24n]]],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("fp")], 0n, 6320n],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("fp")], 16n, 1n],
            [sym("call-void"), "rt_rem_slot", [sym("+"), sym("fp"), 8n], [sym("val->i64"), sym("thunk")]],
            [sym("ret"), [sym("i64->val"), [sym("or"), sym("fp"), 5n]]]
          ]
        ],
        [
          sym("portable"),
          [sym("call-void"), "rt_ext_bytes_prescan_no_host", [sym("val->i64"), sym("thunk")]],
          [
            sym("if"),
            [
              sym("or"),
              [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
              [sym("!="), [sym("call"), "rt_w2p_in_jit_call_p"], 0n]
            ],
            [
              sym("let"),
              [[sym("fp"), sym("i64"), [sym("call"), "rt_alloc", 24n]]],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("fp")], 0n, 6320n],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("fp")], 16n, 1n],
              [sym("call-void"), "rt_rem_slot", [sym("+"), sym("fp"), 8n], [sym("val->i64"), sym("thunk")]],
              [sym("ret"), [sym("i64->val"), [sym("or"), sym("fp"), 5n]]]
            ]
          ],
          [sym("call-void"), "rt_w2p_enter_multicore"],
          [sym("call-void"), "rt_pool_ensure_init"],
          [
            sym("if"),
            [
              sym("=="),
              [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_nworkers"]], 0n],
              0n
            ],
            [
              sym("let"),
              [[sym("fp"), sym("i64"), [sym("call"), "rt_alloc", 24n]]],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("fp")], 0n, 6320n],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("fp")], 16n, 1n],
              [sym("call-void"), "rt_rem_slot", [sym("+"), sym("fp"), 8n], [sym("val->i64"), sym("thunk")]],
              [sym("ret"), [sym("i64->val"), [sym("or"), sym("fp"), 5n]]]
            ]
          ],
          [sym("call-void"), "rt_w2p_fut_gc_pressure"],
          [
            sym("let*"),
            [
              [sym("fp0"), sym("i64"), [sym("call"), "rt_alloc", 24n]],
              [sym("fval"), sym("val"), [sym("i64->val"), [sym("or"), sym("fp0"), 5n]]]
            ],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("fp0")], 0n, 6320n],
            [sym("store"), sym("val"), [sym("i64->ptr"), sym("fp0")], 8n, [null]],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("fp0")], 16n, 1n],
            [
              sym("let*"),
              [
                [sym("cp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("thunk")], 4n]]],
                [sym("fn_p"), sym("i64"), [sym("load"), sym("i64"), sym("cp"), 8n]],
                [sym("ar"), sym("i64"), [sym("load"), sym("i64"), sym("cp"), 16n]],
                [sym("nenv"), sym("i64"), [sym("load"), sym("i64"), sym("cp"), 24n]],
                [sym("sv"), sym("val"), [sym("load"), sym("val"), sym("cp"), 32n]],
                [sym("env_msg"), sym("i64"), 0n]
              ],
              [
                sym("if"),
                [sym("or"), [sym(">"), sym("nenv"), 0n], [sym("!="), [sym("val->i64"), sym("sv")], 7n]],
                [
                  sym("let"),
                  [[sym("acc"), sym("val"), [null]], [sym("i"), sym("i64"), [sym("-"), sym("nenv"), 1n]]],
                  [
                    sym("while"),
                    [sym(">="), sym("i"), 0n],
                    [
                      sym("let"),
                      [
                        [
                          sym("ev"),
                          sym("val"),
                          [
                            sym("loadx"),
                            sym("val"),
                            [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("thunk")], 4n]],
                            sym("i"),
                            8n,
                            40n
                          ]
                        ]
                      ],
                      [sym("set!"), sym("acc"), [sym("call"), "rt_b_cons", sym("ev"), sym("acc")]]
                    ],
                    [sym("set!"), sym("i"), [sym("-"), sym("i"), 1n]]
                  ],
                  [sym("set!"), sym("acc"), [sym("call"), "rt_b_cons", sym("sv"), sym("acc")]],
                  [
                    sym("let-mv"),
                    [[sym("em"), sym("i64")], [sym("es"), sym("i64")]],
                    [sym("call"), "rt_w2p_xfer_pack", sym("acc")],
                    [sym("if"), [sym("=="), sym("em"), 0n], [sym("call-void"), "rt_w2p_xfer_raise", sym("es")]],
                    [sym("set!"), sym("env_msg"), sym("em")]
                  ]
                ]
              ],
              [
                sym("let"),
                [[sym("blk"), sym("i64"), [sym("call"), "rt_w2p_msg_alloc", 0n]]],
                [
                  sym("if"),
                  [sym("=="), sym("blk"), 0n],
                  [
                    sym("progn"),
                    [sym("if"), [sym("!="), sym("env_msg"), 0n], [sym("call-void"), "rt_w2p_msg_free", sym("env_msg")]],
                    [sym("call-void"), "rt_gc_oom"],
                    [sym("ret"), [null]]
                  ]
                ],
                [
                  sym("let"),
                  [[sym("bp"), sym("ptr"), [sym("i64->ptr"), sym("blk")]]],
                  [sym("store"), sym("i64"), sym("bp"), 0n, 0n],
                  [sym("store"), sym("i64"), sym("bp"), 8n, sym("fn_p")],
                  [sym("store"), sym("i64"), sym("bp"), 16n, sym("ar")],
                  [sym("store"), sym("i64"), sym("bp"), 24n, sym("nenv")],
                  [sym("store"), sym("i64"), sym("bp"), 32n, sym("env_msg")],
                  [sym("store"), sym("i64"), sym("bp"), 40n, 0n],
                  [sym("store"), sym("i64"), sym("bp"), 48n, [sym("tc-load"), sym("base")]],
                  [sym("store"), sym("i64"), sym("bp"), 56n, 2n],
                  [sym("store"), sym("i64"), sym("bp"), 64n, 0n],
                  [sym("store"), sym("i64"), sym("bp"), 72n, 0n]
                ],
                [
                  sym("let"),
                  [
                    [
                      sym("wreg"),
                      sym("i64"),
                      [sym("call"), "rt_w1s_fut_weak_reg", [sym("-"), [sym("val->i64"), sym("fval")], 5n], sym("blk"), 0n]
                    ],
                    [sym("flk"), sym("i64"), [sym("sym-addr"), "rt_pool_fut_lock"]],
                    [sym("pushed"), sym("i64"), 0n]
                  ],
                  [
                    sym("if"),
                    [sym("!="), sym("wreg"), 0n],
                    [
                      sym("progn"),
                      [sym("call-void"), "rt_spin_lock", sym("flk")],
                      [sym("call-void"), "rt_w2p_tc_lock_set", 32n],
                      [
                        sym("let"),
                        [
                          [
                            sym("ring"),
                            sym("i64"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_fut_ring"]], 0n]
                          ]
                        ],
                        [
                          sym("if"),
                          [sym("=="), sym("ring"), 0n],
                          [
                            sym("progn"),
                            [sym("set!"), sym("ring"), [sym("call"), "rt_perm_alloc_try", 2048n]],
                            [
                              sym("if"),
                              [sym("!="), sym("ring"), 0n],
                              [
                                sym("store-rel"),
                                sym("i64"),
                                [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_fut_ring"]],
                                0n,
                                sym("ring")
                              ]
                            ]
                          ]
                        ],
                        [
                          sym("if"),
                          [sym("!="), sym("ring"), 0n],
                          [
                            sym("let*"),
                            [
                              [
                                sym("hd"),
                                sym("i64"),
                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_fut_head"]], 0n]
                              ],
                              [
                                sym("tl"),
                                sym("i64"),
                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_fut_tail"]], 0n]
                              ]
                            ],
                            [
                              sym("if"),
                              [sym("<"), [sym("-"), sym("tl"), sym("hd")], 256n],
                              [
                                sym("progn"),
                                [
                                  sym("storex"),
                                  sym("i64"),
                                  [sym("i64->ptr"), sym("ring")],
                                  [sym("and"), sym("tl"), 255n],
                                  8n,
                                  0n,
                                  sym("blk")
                                ],
                                [
                                  sym("store-rel"),
                                  sym("i64"),
                                  [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_fut_tail"]],
                                  0n,
                                  [sym("+"), sym("tl"), 1n]
                                ],
                                [sym("set!"), sym("pushed"), 1n]
                              ]
                            ]
                          ]
                        ]
                      ],
                      [sym("call-void"), "rt_w2p_tc_lock_clr", 32n],
                      [sym("call-void"), "rt_spin_unlock", sym("flk")]
                    ]
                  ],
                  [
                    sym("if"),
                    [sym("!="), sym("pushed"), 0n],
                    [
                      sym("progn"),
                      [
                        sym("store-rel"),
                        sym("i64"),
                        [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("fval")], 5n]],
                        16n,
                        sym("blk")
                      ],
                      [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_wake_seq"]], 0n, 1n],
                      [sym("sys-void"), sym("futex"), [sym("sym-addr"), "rt_pool_wake_seq"], 129n, 1n, 0n, 0n, 0n],
                      [sym("ret"), sym("fval")]
                    ],
                    [
                      sym("progn"),
                      [sym("if"), [sym("!="), sym("wreg"), 0n], [sym("call-void"), "rt_w1s_fut_weak_unreg", sym("blk")]],
                      [
                        sym("store"),
                        sym("i64"),
                        [sym("i64->ptr"), sym("blk")],
                        8n,
                        [sym("if"), [sym("=="), [sym("arch-id")], 1n], 16384n, 4096n]
                      ],
                      [sym("store"), sym("i64"), [sym("i64->ptr"), sym("blk")], 16n, 0n],
                      [sym("call-void"), "rt_w2p_msg_free", sym("blk")],
                      [sym("if"), [sym("!="), sym("env_msg"), 0n], [sym("call-void"), "rt_w2p_msg_free", sym("env_msg")]],
                      [
                        sym("let"),
                        [[sym("fp"), sym("i64"), [sym("-"), [sym("val->i64"), sym("fval")], 5n]]],
                        [sym("call-void"), "rt_rem_slot", [sym("+"), sym("fp"), 8n], [sym("val->i64"), sym("thunk")]],
                        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("fp")], 16n, 1n],
                        [sym("ret"), sym("fval")]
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
      sym("routine"),
      "rt_b_futurep",
      [[sym("x"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("w"), sym("i64"), [sym("val->i64"), sym("x")]]],
        [sym("if"), [sym("!="), [sym("and"), sym("w"), 7n], 5n], [sym("ret"), [null]]],
        [
          sym("if"),
          [
            sym("=="),
            [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 5n]], 0n], 248n],
            176n
          ],
          [sym("ret"), [sym("true")]]
        ],
        [sym("ret"), [null]]
      ]
    ]
  ];
}

/** Part 18 of the work-steal pool routine bundle assembled by xa-air-rt-w2p-pool-routines: rt_w2p_fut_gc_pressure .. rt_w2p_fut_cache_and_free (4 routines). */
// local
function xaAirRtW2pPoolPart18(): unknown {
  return [
    [
      sym("routine"),
      "rt_w2p_fut_gc_pressure",
      null,
      sym("->"),
      null,
      [
        sym("let"),
        [
          [
            sym("tab"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 69720n]], 0n]
          ],
          [sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]]
        ],
        [sym("if"), [sym("=="), sym("tab"), 0n], [sym("ret")]],
        [
          sym("let"),
          [
            [sym("flen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tab")], 8n]],
            [sym("fhd"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tab")], 24n]]
          ],
          [
            sym("if"),
            [
              sym("and"),
              [sym("!="), sym("sb"), 1n],
              [sym("!="), sym("sb"), 2n],
              [sym(">="), sym("flen"), 64n],
              [sym(">="), sym("flen"), [sym("shl"), [sym("shr"), sym("fhd"), 32n], 1n]]
            ],
            [sym("progn"), [sym("tc-store"), sym("is-major"), 1n], [sym("call-void"), "rt_gc_entry"]]
          ]
        ]
      ],
      [sym("call-void"), "rt_w2p_fut_drain_dead", [sym("tc-load"), sym("base")]]
    ],
    [
      sym("routine"),
      "rt_w2p_hold_gc_pressure",
      null,
      sym("->"),
      null,
      [
        sym("let"),
        [[sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]]],
        [
          sym("if"),
          [sym("and"), [sym("!="), sym("sb"), 1n], [sym("!="), sym("sb"), 2n]],
          [
            sym("let"),
            [[sym("stats"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 69704n]]]],
            [
              sym("if"),
              [
                sym("or"),
                [sym("u>="), [sym("load"), sym("i64"), sym("stats"), 0n], 134217728n],
                [sym("u>="), [sym("load"), sym("i64"), sym("stats"), 8n], 256n]
              ],
              [sym("progn"), [sym("tc-store"), sym("is-major"), 1n], [sym("call-void"), "rt_gc_entry"]]
            ]
          ]
        ]
      ],
      [sym("tailcall"), "rt_w2p_fut_gc_pressure"]
    ],
    [
      sym("routine"),
      "rt_w2p_fut_can_cache",
      [[sym("fobj"), sym("i64")], [sym("blk"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]]],
        [sym("if"), [sym("!="), [sym("tc-load"), sym("arena-depth")], 0n], [sym("ret"), 0n]],
        [
          sym("if"),
          [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69632n]], 0n], 0n],
          [sym("ret"), 0n]
        ],
        [
          sym("if"),
          [
            sym("and"),
            [sym("!="), sym("blk"), 0n],
            [
              sym("or"),
              [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("blk")], 48n], sym("tc")],
              [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("blk"), 64n]], 0n], 0n]
            ]
          ],
          [sym("ret"), 0n]
        ],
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
                [sym("u>="), sym("fobj"), sym("ns")],
                [sym("u<"), sym("fobj"), sym("ne")]
              ],
              [
                sym("and"),
                [sym("!="), sym("os"), 0n],
                [sym("u>="), sym("fobj"), sym("os")],
                [sym("u<"), sym("fobj"), sym("oe")]
              ]
            ],
            [sym("ret"), 1n]
          ]
        ],
        [sym("ret"), 0n]
      ]
    ],
    [
      sym("routine"),
      "rt_w2p_fut_cache_and_free",
      [
        [sym("fut"), sym("val")],
        [sym("res"), sym("val")],
        [sym("blk"), sym("i64")],
        [sym("is_err"), sym("i64")]
      ],
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [[sym("fobj0"), sym("i64"), [sym("-"), [sym("val->i64"), sym("fut")], 5n]]],
        [
          sym("if"),
          [sym("=="), [sym("call"), "rt_w2p_fut_can_cache", sym("fobj0"), sym("blk")], 0n],
          [sym("ret"), sym("res")]
        ],
        [
          sym("let"),
          [[sym("flk"), sym("i64"), [sym("sym-addr"), "rt_pool_fut_lock"]], [sym("freed"), sym("i64"), 0n]],
          [sym("call-void"), "rt_spin_lock", sym("flk")],
          [sym("call-void"), "rt_w2p_tc_lock_set", 32n],
          [
            sym("let"),
            [[sym("fobj"), sym("i64"), [sym("-"), [sym("val->i64"), sym("fut")], 5n]]],
            [
              sym("if"),
              [
                sym("and"),
                [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("fobj")], 16n], sym("blk")],
                [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("blk"), 64n]], 0n], 0n]
              ],
              [
                sym("progn"),
                [sym("call-void"), "rt_rem_slot", [sym("+"), sym("fobj"), 8n], [sym("val->i64"), sym("res")]],
                [
                  sym("store-rel"),
                  sym("i64"),
                  [sym("i64->ptr"), sym("fobj")],
                  16n,
                  [sym("if"), [sym("=="), sym("is_err"), 0n], 0n, 2n]
                ],
                [sym("set!"), sym("freed"), 1n]
              ]
            ]
          ],
          [sym("call-void"), "rt_w2p_tc_lock_clr", 32n],
          [sym("call-void"), "rt_spin_unlock", sym("flk")],
          [
            sym("if"),
            [sym("!="), sym("freed"), 0n],
            [
              sym("progn"),
              [sym("call-void"), "rt_w1s_fut_weak_unreg", sym("blk")],
              [sym("call-void"), "rt_w2p_fut_release_blk", sym("blk")]
            ]
          ],
          [sym("ret"), sym("res")]
        ]
      ]
    ]
  ];
}

/** Part 19 of the work-steal pool routine bundle assembled by xa-air-rt-w2p-pool-routines: rt_b_force (1 routine). */
// local
function xaAirRtW2pPoolPart19(): unknown {
  return [
    [
      sym("routine"),
      "rt_b_force",
      [[sym("fut"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("impl"),
        [
          sym("wasm32"),
          [
            sym("let"),
            [[sym("w"), sym("i64"), [sym("val->i64"), sym("fut")]]],
            [
              sym("if"),
              [
                sym("or"),
                [sym("!="), [sym("and"), sym("w"), 7n], 5n],
                [
                  sym("!="),
                  [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 5n]], 0n], 248n],
                  176n
                ]
              ],
              [
                sym("progn"),
                [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2p_msg_not_fut"]],
                [sym("ret"), [null]]
              ]
            ],
            [
              sym("let"),
              [[sym("st"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 5n]], 16n]]],
              [
                sym("if"),
                [sym("=="), sym("st"), 0n],
                [sym("ret"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), sym("w"), 5n]], 8n]]
              ],
              [
                sym("if"),
                [sym("=="), sym("st"), 2n],
                [
                  sym("progn"),
                  [
                    sym("call-void"),
                    "rt_fatal_str",
                    [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), sym("w"), 5n]], 8n]
                  ],
                  [sym("ret"), [null]]
                ]
              ],
              [
                sym("let*"),
                [
                  [sym("th"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), sym("w"), 5n]], 8n]],
                  [
                    sym("rv"),
                    sym("val"),
                    [
                      sym("if"),
                      [sym("=="), [sym("tc-load"), sym("arena-depth")], 0n],
                      [sym("call-clo"), sym("th")],
                      [sym("call"), "rt_w2p_wasm_call0", sym("th")]
                    ]
                  ]
                ],
                [
                  sym("let"),
                  [
                    [sym("fobj"), sym("i64"), [sym("-"), [sym("val->i64"), sym("fut")], 5n]],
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
                        [sym("u>="), sym("fobj"), sym("ns")],
                        [sym("u<"), sym("fobj"), sym("ne")]
                      ],
                      [
                        sym("and"),
                        [sym("!="), sym("os"), 0n],
                        [sym("u>="), sym("fobj"), sym("os")],
                        [sym("u<"), sym("fobj"), sym("oe")]
                      ]
                    ],
                    [
                      sym("progn"),
                      [sym("call-void"), "rt_rem_slot", [sym("+"), sym("fobj"), 8n], [sym("val->i64"), sym("rv")]],
                      [sym("store"), sym("i64"), [sym("i64->ptr"), sym("fobj")], 16n, 0n]
                    ]
                  ]
                ],
                [sym("ret"), sym("rv")]
              ]
            ]
          ]
        ],
        [
          sym("portable"),
          [sym("call-void"), "rt_w2p_fut_drain_dead", [sym("tc-load"), sym("base")]],
          [
            sym("let"),
            [[sym("w"), sym("i64"), [sym("val->i64"), sym("fut")]]],
            [
              sym("if"),
              [
                sym("or"),
                [sym("!="), [sym("and"), sym("w"), 7n], 5n],
                [
                  sym("!="),
                  [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 5n]], 0n], 248n],
                  176n
                ]
              ],
              [
                sym("progn"),
                [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2p_msg_not_fut"]],
                [sym("ret"), [null]]
              ]
            ],
            [
              sym("let"),
              [
                [
                  sym("st"),
                  sym("i64"),
                  [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 5n]], 16n]
                ]
              ],
              [
                sym("if"),
                [sym("=="), sym("st"), 0n],
                [sym("ret"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), sym("w"), 5n]], 8n]]
              ],
              [
                sym("if"),
                [sym("=="), sym("st"), 2n],
                [
                  sym("let"),
                  [[sym("av"), sym("ptr"), [sym("alloca"), 8n]]],
                  [
                    sym("store"),
                    sym("val"),
                    sym("av"),
                    0n,
                    [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), sym("w"), 5n]], 8n]
                  ],
                  [sym("call-void"), "rt_b_error", 1n, sym("av")],
                  [sym("ret"), [null]]
                ]
              ],
              [
                sym("if"),
                [sym("=="), sym("st"), 1n],
                [
                  sym("let*"),
                  [
                    [sym("th"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), sym("w"), 5n]], 8n]],
                    [sym("rv"), sym("val"), [sym("call"), "rt_call_clo_task", sym("th"), 0n, 0n]],
                    [sym("fobj0"), sym("i64"), [sym("-"), [sym("val->i64"), sym("fut")], 5n]]
                  ],
                  [
                    sym("if"),
                    [sym("!="), [sym("call"), "rt_w2p_fut_can_cache", sym("fobj0"), 0n], 0n],
                    [
                      sym("let"),
                      [[sym("flk"), sym("i64"), [sym("sym-addr"), "rt_pool_fut_lock"]]],
                      [sym("call-void"), "rt_spin_lock", sym("flk")],
                      [sym("call-void"), "rt_w2p_tc_lock_set", 32n],
                      [
                        sym("let"),
                        [[sym("fobj"), sym("i64"), [sym("-"), [sym("val->i64"), sym("fut")], 5n]]],
                        [
                          sym("if"),
                          [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("fobj")], 16n], 1n],
                          [
                            sym("progn"),
                            [sym("call-void"), "rt_rem_slot", [sym("+"), sym("fobj"), 8n], [sym("val->i64"), sym("rv")]],
                            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("fobj")], 16n, 0n]
                          ]
                        ]
                      ],
                      [sym("call-void"), "rt_w2p_tc_lock_clr", 32n],
                      [sym("call-void"), "rt_spin_unlock", sym("flk")]
                    ]
                  ],
                  [sym("ret"), sym("rv")]
                ]
              ],
              [
                sym("let*"),
                [
                  [sym("blk"), sym("i64"), sym("st")],
                  [sym("bst"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("blk")], 0n]]
                ],
                [
                  sym("if"),
                  [sym("=="), sym("bst"), 0n],
                  [
                    sym("progn"),
                    [
                      sym("if"),
                      [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
                      [
                        sym("progn"),
                        [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2p_msg_sb_fut"]],
                        [sym("ret"), [null]]
                      ]
                    ],
                    [
                      sym("let-mv"),
                      [[sym("old"), sym("i64")], [sym("ok"), sym("b1")]],
                      [sym("cas"), sym("i64"), [sym("i64->ptr"), sym("blk")], 0n, 0n, 1n],
                      [
                        sym("if"),
                        sym("ok"),
                        [
                          sym("let"),
                          [[sym("saved_sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]], [sym("rv"), sym("val"), [null]]],
                          [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("blk"), 56n]], 0n, 1n],
                          [
                            sym("if"),
                            [sym("=="), sym("saved_sb"), 3n],
                            [
                              sym("let*"),
                              [
                                [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
                                [
                                  sym("prev_blk"),
                                  sym("i64"),
                                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69696n]], 0n]
                                ]
                              ],
                              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("blk")], 72n, sym("prev_blk")],
                              [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69696n]], 0n, sym("blk")],
                              [
                                sym("set!"),
                                sym("rv"),
                                [sym("call"), "rt_w2p_exec_future_inline_try", sym("blk"), sym("prev_blk")]
                              ]
                            ],
                            [
                              sym("progn"),
                              [sym("tc-store"), sym("sandbox"), 0n],
                              [sym("set!"), sym("rv"), [sym("call"), "rt_pool_exec_future", sym("blk")]],
                              [sym("tc-store"), sym("sandbox"), sym("saved_sb")]
                            ]
                          ],
                          [
                            sym("if"),
                            [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("blk")], 0n], 3n],
                            [
                              sym("let*"),
                              [
                                [
                                  sym("err_v"),
                                  sym("val"),
                                  [
                                    sym("call"),
                                    "rt_w2p_pool_dec_out",
                                    [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("blk")], 40n],
                                    1n
                                  ]
                                ],
                                [
                                  sym("emsg"),
                                  sym("val"),
                                  [
                                    sym("if"),
                                    [sym("=="), [sym("and"), [sym("val->i64"), sym("err_v")], 7n], 2n],
                                    sym("err_v"),
                                    [sym("call"), "rt_b_format_sexp", sym("err_v")]
                                  ]
                                ]
                              ],
                              [sym("call"), "rt_w2p_fut_cache_and_free", sym("fut"), sym("emsg"), sym("blk"), 1n],
                              [
                                sym("let"),
                                [[sym("av"), sym("ptr"), [sym("alloca"), 8n]]],
                                [sym("store"), sym("val"), sym("av"), 0n, sym("emsg")],
                                [sym("call-void"), "rt_b_error", 1n, sym("av")],
                                [sym("ret"), [null]]
                              ]
                            ]
                          ],
                          [
                            sym("let"),
                            [
                              [
                                sym("dv"),
                                sym("val"),
                                [
                                  sym("call"),
                                  "rt_w2p_pool_dec_out",
                                  [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("blk")], 40n],
                                  1n
                                ]
                              ]
                            ],
                            [sym("tailcall"), "rt_w2p_fut_cache_and_free", sym("fut"), sym("dv"), sym("blk"), 0n]
                          ]
                        ]
                      ]
                    ]
                  ]
                ],
                [
                  sym("while"),
                  [sym("=="), 1n, 1n],
                  [sym("set!"), sym("bst"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("blk")], 0n]],
                  [sym("if"), [sym("or"), [sym("=="), sym("bst"), 2n], [sym("=="), sym("bst"), 3n]], [sym("break")]],
                  [
                    sym("if"),
                    [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
                    [
                      sym("progn"),
                      [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2p_msg_sb_fut"]],
                      [sym("ret"), [null]]
                    ]
                  ],
                  [sym("sys-void"), sym("futex"), sym("blk"), 128n, sym("bst"), 0n, 0n, 0n]
                ],
                [
                  sym("let"),
                  [[sym("enc"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("blk")], 40n]]],
                  [
                    sym("if"),
                    [sym("=="), sym("bst"), 2n],
                    [
                      sym("let"),
                      [[sym("dv"), sym("val"), [sym("call"), "rt_w2p_pool_dec_out", sym("enc"), 1n]]],
                      [sym("tailcall"), "rt_w2p_fut_cache_and_free", sym("fut"), sym("dv"), sym("blk"), 0n]
                    ]
                  ],
                  [
                    sym("let*"),
                    [
                      [sym("err_msg"), sym("val"), [sym("call"), "rt_w2p_pool_dec_out", sym("enc"), 1n]],
                      [
                        sym("emsg"),
                        sym("val"),
                        [
                          sym("if"),
                          [sym("=="), [sym("and"), [sym("val->i64"), sym("err_msg")], 7n], 2n],
                          sym("err_msg"),
                          [sym("call"), "rt_b_format_sexp", sym("err_msg")]
                        ]
                      ]
                    ],
                    [sym("call"), "rt_w2p_fut_cache_and_free", sym("fut"), sym("emsg"), sym("blk"), 1n],
                    [
                      sym("let"),
                      [[sym("av"), sym("ptr"), [sym("alloca"), 8n]]],
                      [sym("store"), sym("val"), sym("av"), 0n, sym("emsg")],
                      [sym("call-void"), "rt_b_error", 1n, sym("av")],
                      [sym("ret"), [null]]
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

/** Part 20 of the work-steal pool routine bundle: wasm32 fresh-arena task helpers and unwind hooks (6 routines). */
// local
function xaAirRtW2pPoolPart20(): unknown {
  return [
    [
      sym("routine"),
      "rt_w2p_wasm_arena_save",
      [[sym("sbuf"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [
          sym("wasm32"),
          [
            sym("if"),
            [sym("=="), sym("sbuf"), 0n],
            [sym("progn"), [sym("call-void"), "rt_w2p_wasm_arena_unwind", 0n], [sym("ret")]]
          ],
          [
            sym("let*"),
            [
              [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
              [sym("d"), sym("i64"), [sym("tc-load"), sym("arena-depth")]],
              [sym("cd"), sym("i64"), [sym("if"), [sym("u>"), sym("d"), 64n], 64n, sym("d")]]
            ],
            [
              sym("store"),
              sym("i64"),
              [sym("i64->ptr"), sym("sbuf")],
              0n,
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 70088n]], 0n]
            ],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sbuf")], 8n, sym("cd")],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sbuf")], 16n, [sym("tc-load"), sym("arena-base")]],
            [
              sym("store"),
              sym("i64"),
              [sym("i64->ptr"), sym("sbuf")],
              24n,
              [sym("+"), [sym("tc-load"), sym("gc-minor-cnt")], [sym("tc-load"), sym("gc-major-cnt")]]
            ],
            [
              sym("store"),
              sym("i64"),
              [sym("i64->ptr"), sym("sbuf")],
              32n,
              [sym("tc-load"), sym("arena-epoch")]
            ],
            [
              sym("memcpy"),
              [sym("i64->ptr"), [sym("+"), sym("sbuf"), 40n]],
              [sym("i64->ptr"), [sym("+"), sym("tc"), 63424n]],
              [sym("shl"), sym("cd"), 5n]
            ],
            [
              sym("if"),
              [sym(">"), sym("cd"), 1n],
              [
                sym("memcpy"),
                [sym("i64->ptr"), [sym("+"), sym("sbuf"), 2088n]],
                [sym("i64->ptr"), [sym("+"), sym("tc"), 72192n]],
                [sym("shl"), sym("cd"), 3n]
              ]
            ],
            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 70088n]], 0n, sym("sbuf")],
            [sym("tc-store"), sym("arena-depth"), 0n],
            [sym("tc-store"), sym("arena-base"), 0n],
            [sym("tc-store"), sym("arena-epoch"), 0n],
            [sym("ret")]
          ]
        ],
        [sym("portable"), [sym("ret")]]
      ]
    ],
    [
      sym("routine"),
      "rt_w2p_wasm_arena_restore",
      [[sym("sbuf"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [
          sym("wasm32"),
          [
            sym("let*"),
            [
              [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
              [sym("prev"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sbuf")], 0n]],
              [sym("cd"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sbuf")], 8n]],
              [sym("abase"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sbuf")], 16n]],
              [sym("ep0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sbuf")], 24n]],
              [sym("aep"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sbuf")], 32n]]
            ],
            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 70088n]], 0n, sym("prev")],
            [
              sym("memcpy"),
              [sym("i64->ptr"), [sym("+"), sym("tc"), 63424n]],
              [sym("i64->ptr"), [sym("+"), sym("sbuf"), 40n]],
              [sym("shl"), sym("cd"), 5n]
            ],
            [
              sym("if"),
              [sym(">"), sym("cd"), 1n],
              [
                sym("memcpy"),
                [sym("i64->ptr"), [sym("+"), sym("tc"), 72192n]],
                [sym("i64->ptr"), [sym("+"), sym("sbuf"), 2088n]],
                [sym("shl"), sym("cd"), 3n]
              ]
            ],
            [sym("tc-store"), sym("arena-depth"), sym("cd")],
            [sym("tc-store"), sym("arena-epoch"), sym("aep")],
            [
              sym("if"),
              [sym("=="), sym("cd"), 0n],
              [sym("progn"), [sym("tc-store"), sym("arena-base"), 0n], [sym("ret")]]
            ],
            [
              sym("if"),
              [
                sym("!="),
                [sym("+"), [sym("tc-load"), sym("gc-minor-cnt")], [sym("tc-load"), sym("gc-major-cnt")]],
                sym("ep0")
              ],
              [
                sym("let"),
                [[sym("ns"), sym("i64"), [sym("tc-load"), sym("nursery-start")]], [sym("i"), sym("i64"), 0n]],
                [
                  sym("while"),
                  [sym("<"), sym("i"), sym("cd")],
                  [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), [sym("+"), [sym("+"), sym("tc"), 63424n], [sym("shl"), sym("i"), 5n]]],
                    0n,
                    sym("ns")
                  ],
                  [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
                ],
                [sym("tc-store"), sym("arena-base"), sym("ns")]
              ],
              [sym("tc-store"), sym("arena-base"), sym("abase")]
            ],
            [
              sym("let"),
              [
                [
                  sym("top"),
                  sym("i64"),
                  [sym("+"), [sym("+"), sym("tc"), 63424n], [sym("shl"), [sym("-"), sym("cd"), 1n], 5n]]
                ]
              ],
              [
                sym("store"),
                sym("i64"),
                [sym("i64->ptr"), sym("top")],
                16n,
                [sym("or"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("top")], 16n], 1n]
              ]
            ],
            [sym("ret")]
          ]
        ],
        [sym("portable"), [sym("ret")]]
      ]
    ],
    [
      sym("routine"),
      "rt_w2p_wasm_arena_unwind",
      [[sym("limit_ssp"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [
          sym("wasm32"),
          [
            sym("let*"),
            [
              [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
              [
                sym("node"),
                sym("i64"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 70088n]], 0n]
              ]
            ],
            [
              sym("while"),
              [sym("and"), [sym("!="), sym("node"), 0n], [sym("u<"), sym("node"), sym("limit_ssp")]],
              [sym("call-void"), "rt_w2p_wasm_arena_restore", sym("node")],
              [
                sym("set!"),
                sym("node"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 70088n]], 0n]
              ]
            ],
            [sym("ret")]
          ]
        ],
        [sym("portable"), [sym("ret")]]
      ]
    ],
    [
      sym("routine"),
      "rt_w2p_wasm_call0",
      [[sym("th"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("impl"),
        [
          sym("wasm32"),
          [
            sym("let"),
            [[sym("sbuf"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 2600n]]]],
            [sym("call-void"), "rt_w2p_wasm_arena_save", sym("sbuf")],
            [
              sym("let"),
              [[sym("res"), sym("val"), [sym("call-clo"), sym("th")]]],
              [sym("call-void"), "rt_w2p_wasm_arena_restore", sym("sbuf")],
              [sym("ret"), sym("res")]
            ]
          ]
        ],
        [sym("portable"), [sym("ret"), [null]]]
      ]
    ],
    [
      sym("routine"),
      "rt_w2p_wasm_call1",
      [[sym("fn"), sym("val")], [sym("a"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("impl"),
        [
          sym("wasm32"),
          [
            sym("let"),
            [[sym("sbuf"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 2600n]]]],
            [sym("call-void"), "rt_w2p_wasm_arena_save", sym("sbuf")],
            [
              sym("let"),
              [[sym("res"), sym("val"), [sym("call-clo"), sym("fn"), sym("a")]]],
              [sym("call-void"), "rt_w2p_wasm_arena_restore", sym("sbuf")],
              [sym("ret"), sym("res")]
            ]
          ]
        ],
        [sym("portable"), [sym("ret"), [null]]]
      ]
    ],
    [
      sym("routine"),
      "rt_w2p_wasm_call2",
      [[sym("fn"), sym("val")], [sym("a"), sym("val")], [sym("b"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("impl"),
        [
          sym("wasm32"),
          [
            sym("let"),
            [[sym("sbuf"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 2600n]]]],
            [sym("call-void"), "rt_w2p_wasm_arena_save", sym("sbuf")],
            [
              sym("let"),
              [[sym("res"), sym("val"), [sym("call-clo"), sym("fn"), sym("a"), sym("b")]]],
              [sym("call-void"), "rt_w2p_wasm_arena_restore", sym("sbuf")],
              [sym("ret"), sym("res")]
            ]
          ]
        ],
        [sym("portable"), [sym("ret"), [null]]]
      ]
    ]
  ];
}

/** Returns Wave 2 Parallel work-stealing pool, pmap/pfold/par-run, and future routines. */
export function xaAirRtW2pPoolRoutines(): unknown {
  return xaAirRtW2pConcat(
    [
      xaAirRtW2pPoolPart01(),
      xaAirRtW2pPoolPart02(),
      xaAirRtW2pPoolPart03(),
      xaAirRtW2pPoolPart04(),
      xaAirRtW2pPoolPart05(),
      xaAirRtW2pPoolPart06(),
      xaAirRtW2pPoolPart07(),
      xaAirRtW2pPoolPart08(),
      xaAirRtW2pPoolPart09(),
      xaAirRtW2pPoolPart10(),
      xaAirRtW2pPoolPart11(),
      xaAirRtW2pPoolPart12(),
      xaAirRtW2pPoolPart13(),
      xaAirRtW2pPoolPart14(),
      [xaAirRtW2pPoolEnsureInitForm()],
      xaAirRtW2pPoolPart15(),
      xaAirRtW2pPoolPart16(),
      xaAirRtW2pPoolPart16b(),
      [xaAirRtW2pPfoldForm()],
      [xaAirRtW2pParRunForm()],
      xaAirRtW2pPoolPart17(),
      xaAirRtW2pPoolPart18(),
      xaAirRtW2pPoolPart19(),
      xaAirRtW2pPoolPart20()
    ]
  );
}

