// [Alien pure view (ts) | 5 fns, 0 structs | 0 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const sym = (s: string): symbol => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name

/** Return Alien-S v2 routines for the worker-local hazard-pinned TCP read fast path. */
// local
function xaAcrReactorTcpPinnedRoutines(): unknown {
  return [[sym("routine"), "rt_acr_tcp_read_pinned", [
    [sym("th"), sym("i64")],
    [sym("max_b"), sym("i64")],
    [sym("tmo_ms"), sym("i64")],
    [sym("pins"), sym("i64")]
  ], sym("->"), [sym("val")], [
    sym("if"),
    [
      sym("=="),
      [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_inited"]], 0n],
      0n
    ],
    [sym("call-void"), "rt_acr_reactor_ensure"]
  ], [sym("let"), [
    [
      sym("tbl"),
      sym("i64"),
      [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tcp_fd_tbl"]], 0n]
    ],
    [
      sym("fdst"),
      sym("i64"),
      [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_fdst"]], 0n]
    ],
    [sym("deadline"), sym("i64"), -1n],
    [sym("dlp"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8n]]],
    [sym("rel_used"), sym("i64"), 0n],
    [sym("checked_dtok"), sym("i64"), 0n]
  ], [sym("if"), [sym("=="), sym("tbl"), 0n], [sym("ret"), [null]]], [sym("let"), [
    [
      sym("tslot"),
      sym("i64"),
      [sym("+"), sym("tbl"), [sym("shl"), [sym("and"), sym("th"), 1048575n], 6n]]
    ],
    [sym("want_gen"), sym("i64"), [sym("shr"), sym("th"), 20n]]
  ], [sym("while"), [sym("=="), 1n, 1n], [
    sym("if"),
    [
      sym("and"),
      [sym("!="), sym("checked_dtok"), 0n],
      [
        sym("=="),
        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tcp_fd_pins"]], 0n],
        0n
      ]
    ],
    [
      sym("tailcall"),
      "rt_acr_tcp_read_core",
      [sym("fix-word"), [sym("shl"), sym("th"), 3n]],
      [sym("fix-word"), [sym("shl"), sym("max_b"), 3n]],
      [sym("fix-word"), [sym("shl"), sym("tmo_ms"), 3n]],
      0n
    ]
  ], [sym("let*"), [
    [
      sym("cw"),
      sym("i64"),
      [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 122896n]], 0n]
    ],
    [sym("wid_p"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cw")], 72n]],
    [sym("ps"), sym("i64"), [sym("+"), sym("pins"), [sym("shl"), sym("wid_p"), 6n]]]
  ], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("ps")], 0n, sym("th")], [
    sym("let"),
    [[sym("st"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("tslot")], 8n]]],
    [
      sym("if"),
      [
        sym("or"),
        [sym("=="), [sym("and"), sym("st"), 2097151n], 0n],
        [sym("!="), [sym("and"), sym("st"), 2097152n], 0n],
        [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("tslot")], 0n], sym("want_gen")]
      ],
      [
        sym("progn"),
        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("ps")], 0n, 0n],
        [sym("ret"), [null]]
      ]
    ],
    [
      sym("if"),
      [
        sym("or"),
        [sym("=="), [sym("and"), sym("st"), 4194304n], 0n],
        [sym("!="), [sym("and"), [sym("shr"), sym("st"), 54n], 511n], [sym("+"), sym("wid_p"), 1n]]
      ],
      [
        sym("progn"),
        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("ps")], 0n, 0n],
        [
          sym("let"),
          [[sym("rem_ms"), sym("i64"), sym("tmo_ms")]],
          [
            sym("if"),
            [sym(">"), sym("deadline"), 0n],
            [
              sym("let"),
              [[sym("left"), sym("i64"), [sym("-"), sym("deadline"), [sym("call"), "rt_acr_now_ns"]]]],
              [sym("if"), [sym("<="), sym("left"), 0n], [sym("ret"), [null]]],
              [sym("set!"), sym("rem_ms"), [sym("sdiv"), [sym("+"), sym("left"), 999999n], 1000000n]]
            ]
          ],
          [
            sym("tailcall"),
            "rt_acr_tcp_read_core",
            [sym("fix-word"), [sym("shl"), sym("th"), 3n]],
            [sym("fix-word"), [sym("shl"), sym("max_b"), 3n]],
            [sym("fix-word"), [sym("shl"), sym("rem_ms"), 3n]],
            0n
          ]
        ]
      ]
    ],
    [
      sym("let*"),
      [
        [sym("fd"), sym("i64"), [sym("-"), [sym("and"), sym("st"), 2097151n], 1n]],
        [
          sym("epp"),
          sym("i64"),
          [
            sym("if"),
            [sym("and"), [sym("!="), sym("fdst"), 0n], [sym("u<"), sym("fd"), 1048576n]],
            [sym("+"), [sym("+"), sym("fdst"), 4n], [sym("shl"), sym("fd"), 6n]],
            0n
          ]
        ],
        [
          sym("e0"),
          sym("i64"),
          [
            sym("if"),
            [sym("=="), sym("epp"), 0n],
            0n,
            [sym("zext"), sym("i64"), [sym("load-acq"), sym("i32"), [sym("i64->ptr"), sym("epp")], 0n]]
          ]
        ],
        [sym("wtok"), sym("i64"), 0n]
      ],
      [
        sym("if"),
        [sym("=="), sym("checked_dtok"), 0n],
        [
          sym("let"),
          [[sym("dtok"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tslot")], 16n]]],
          [sym("set!"), sym("checked_dtok"), 1n],
          [
            sym("if"),
            [sym("!="), sym("dtok"), 0n],
            [
              sym("progn"),
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tslot")], 16n, 0n],
              [
                sym("if"),
                [
                  sym("and"),
                  [sym("!="), sym("epp"), 0n],
                  [sym("!="), sym("tmo_ms"), 0n],
                  [sym("=="), sym("e0"), [sym("-"), sym("dtok"), 1n]]
                ],
                [sym("set!"), sym("wtok"), sym("dtok")]
              ]
            ]
          ]
        ]
      ],
      [
        sym("if"),
        [sym("=="), sym("wtok"), 0n],
        [
          sym("let*"),
          [
            [
              sym("rb_pages"),
              sym("i64"),
              [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tcp_rbufs"]], 0n]
            ],
            [
              sym("buf"),
              sym("i64"),
              [
                sym("if"),
                [sym("!="), sym("rb_pages"), 0n],
                [
                  sym("+"),
                  sym("rb_pages"),
                  [sym("shl"), [sym("+"), sym("wid_p"), [sym("shl"), sym("wid_p"), 1n]], 16n]
                ],
                [sym("call"), "rt_acr_tcp_rbuf"]
              ]
            ],
            [sym("rc"), sym("i64"), -4n]
          ],
          [
            sym("if"),
            [sym("=="), sym("buf"), 0n],
            [
              sym("progn"),
              [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("ps")], 0n, 0n],
              [sym("ret"), [null]]
            ]
          ],
          [
            sym("while"),
            [sym("=="), sym("rc"), -4n],
            [
              sym("set!"),
              sym("rc"),
              [sym("sys"), sym("recvfrom"), sym("fd"), sym("buf"), sym("max_b"), 64n, 0n, 0n]
            ]
          ],
          [
            sym("if"),
            [sym("!="), sym("rc"), -11n],
            [
              sym("progn"),
              [
                sym("if"),
                [
                  sym("and"),
                  [sym(">"), sym("rc"), 0n],
                  [sym("<"), sym("rc"), sym("max_b")],
                  [sym("!="), sym("epp"), 0n],
                  [sym("<"), sym("e0"), 2147483648n]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tslot")], 16n, [sym("+"), sym("e0"), 1n]]
              ],
              [
                sym("if"),
                [
                  sym("and"),
                  [sym("=="), sym("rc"), 0n],
                  [
                    sym("!="),
                    [sym("and"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("tslot")], 8n], 2097152n],
                    0n
                  ]
                ],
                [sym("set!"), sym("rc"), -1n]
              ],
              [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("ps")], 0n, 0n],
              [
                sym("if"),
                [sym("<="), sym("rc"), 0n],
                [sym("ret"), [sym("if"), [sym("=="), sym("rc"), 0n], [sym("data"), "acr_d_reactor_empty"], [null]]]
              ],
              [sym("ret"), [sym("call"), "rt_w1s_str_from_buf", sym("buf"), sym("rc")]]
            ]
          ]
        ]
      ],
      [
        sym("if"),
        [sym("=="), sym("tmo_ms"), 0n],
        [
          sym("progn"),
          [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("ps")], 0n, 0n],
          [sym("ret"), [null]]
        ]
      ],
      [
        sym("let"),
        [[sym("wdl"), sym("i64"), -1n], [sym("relp"), sym("i64"), 0n]],
        [
          sym("if"),
          [sym(">"), sym("tmo_ms"), 0n],
          [
            sym("if"),
            [sym("=="), sym("rel_used"), 0n],
            [
              sym("progn"),
              [sym("set!"), sym("rel_used"), 1n],
              [
                sym("store"),
                sym("i64"),
                [sym("i64->ptr"), sym("dlp")],
                0n,
                [sym("*"), [sym("if"), [sym(">"), sym("tmo_ms"), 86400000n], 86400000n, sym("tmo_ms")], 1000000n]
              ],
              [sym("set!"), sym("relp"), sym("dlp")]
            ],
            [
              sym("let-mv"),
              [[sym("d2"), sym("i64")], [sym("w2"), sym("i64")]],
              [sym("call"), "rt_acr_net_wait_dl", sym("deadline"), sym("tmo_ms")],
              [sym("set!"), sym("deadline"), sym("d2")],
              [sym("set!"), sym("wdl"), sym("w2")]
            ]
          ]
        ],
        [
          sym("if"),
          [
            sym("and"),
            [sym(">"), sym("tmo_ms"), 0n],
            [sym("=="), sym("relp"), 0n],
            [sym("<"), sym("wdl"), 0n]
          ],
          [
            sym("progn"),
            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("ps")], 0n, 0n],
            [sym("ret"), [null]]
          ]
        ],
        [
          sym("let*"),
          [
            [
              sym("pdl"),
              sym("i64"),
              [
                sym("if"),
                [sym("!="), sym("relp"), 0n],
                [sym("-"), 0n, sym("relp")],
                [sym("if"), [sym("<"), sym("wdl"), 0n], 0n, sym("wdl")]
              ]
            ],
            [
              sym("wr"),
              sym("i64"),
              [
                sym("if"),
                [
                  sym("and"),
                  [sym("!="), sym("relp"), 0n],
                  [sym(">="), sym("tmo_ms"), 50n],
                  [sym("u<"), sym("fd"), 1048576n]
                ],
                [
                  sym("call"),
                  "rt_acr_reactor_wait_park_fast",
                  sym("fd"),
                  sym("th"),
                  sym("tslot"),
                  sym("relp"),
                  sym("cw"),
                  sym("wtok")
                ],
                [
                  sym("call"),
                  "rt_acr_reactor_wait_park",
                  sym("fd"),
                  1n,
                  sym("pdl"),
                  [sym("+"), sym("th"), 1n],
                  0n,
                  [sym("or"), 1n, [sym("shl"), sym("wtok"), 1n]]
                ]
              ]
            ]
          ],
          [
            sym("if"),
            [sym("!="), sym("relp"), 0n],
            [
              sym("let"),
              [[sym("d"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dlp")], 0n]]],
              [sym("if"), [sym(">"), sym("d"), 0n], [sym("set!"), sym("deadline"), sym("d")]]
            ]
          ],
          [sym("if"), [sym("<="), sym("wr"), 0n], [sym("ret"), [null]]]
        ]
      ]
    ]
  ]]]]]]];
}

/** Return Alien-S v2 routines for the worker-local hazard-pinned io_uring pbuf read fast path. */
// local
function xaAcrReactorTcpUpbPinnedRoutines(): unknown {
  return [[sym("routine"), "rt_acr_upb_read_pinned", [[sym("th"), sym("i64")], [sym("max_b"), sym("i64")], [sym("tmo_ms"), sym("i64")], [sym("pins"), sym("i64")]], sym("->"), [sym("val")], [sym("let*"), [[sym("tbl"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tcp_fd_tbl"]], 0n]], [sym("fdst"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_fdst"]], 0n]], [sym("shs"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_wshards"]], 0n]], [sym("cw"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 122896n]], 0n]]], [sym("if"), [sym("or"), [sym("=="), sym("tbl"), 0n], [sym("=="), sym("fdst"), 0n], [sym("=="), sym("shs"), 0n], [sym("=="), sym("cw"), 0n]], [sym("ret"), [sym("fix-word"), 0n]]], [sym("let*"), [[sym("wid"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cw")], 72n]], [sym("want"), sym("i64"), [sym("+"), sym("wid"), 1n]], [sym("tslot"), sym("i64"), [sym("+"), sym("tbl"), [sym("shl"), [sym("and"), sym("th"), 1048575n], 6n]]], [sym("want_gen"), sym("i64"), [sym("shr"), sym("th"), 20n]], [sym("ps"), sym("i64"), [sym("+"), sym("pins"), [sym("shl"), sym("wid"), 6n]]], [sym("lbuf"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 4096n]]], [sym("w"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 208n]]]], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("ps")], 0n, sym("th")], [sym("let*"), [[sym("st"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("tslot")], 8n]], [sym("fd"), sym("i64"), [sym("-"), [sym("and"), sym("st"), 2097151n], 1n]]], [sym("if"), [sym("or"), [sym("<"), sym("fd"), 0n], [sym("!="), [sym("and"), sym("st"), 2097152n], 0n], [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("tslot")], 0n], sym("want_gen")]], [sym("progn"), [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("ps")], 0n, 0n], [sym("ret"), [null]]]], [sym("if"), [sym("or"), [sym("=="), [sym("and"), sym("st"), 4194304n], 0n], [sym("!="), [sym("and"), [sym("shr"), sym("st"), 54n], 511n], sym("want")], [sym("u>="), sym("fd"), 65536n], [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("tslot")], 32n], 0n], [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("fdst"), [sym("shl"), sym("fd"), 6n]]], 16n], sym("want")]], [sym("progn"), [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("ps")], 0n, 0n], [sym("ret"), [sym("fix-word"), 0n]]]], [sym("let"), [[sym("sb"), sym("i64"), [sym("+"), sym("shs"), [sym("shl"), sym("wid"), 7n]]], [sym("sp"), sym("i64"), [sym("+"), sym("fdst"), [sym("shl"), sym("fd"), 6n]]], [sym("act"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 122888n]], 0n]], [sym("wk"), sym("i64"), 0n]], [sym("if"), [sym("=="), sym("act"), 0n], [sym("progn"), [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("ps")], 0n, 0n], [sym("ret"), [sym("fix-word"), 0n]]]], [sym("if"), [sym("!="), [sym("xchg"), sym("i64"), [sym("i64->ptr"), sym("sb")], 0n, 1n], 0n], [sym("call-void"), "rt_spin_lock", sym("sb")]], [sym("let"), [[sym("r"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 48n]]], [sym("if"), [sym("or"), [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("sp")], 16n], sym("want")], [sym("=="), sym("r"), 0n], [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("r")], 216n], 0n], [sym("<="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 376n], 0n], [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 4064n], 0n]], [sym("progn"), [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("sb")], 0n, 0n], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("ps")], 0n, 0n], [sym("ret"), [sym("fix-word"), 0n]]]], [sym("let"), [[sym("e"), sym("i64"), [sym("call"), "rt_acr_upb_ent", sym("r"), sym("fd")]]], [sym("if"), [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("e")], 0n], 0n], [sym("progn"), [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("sb")], 0n, 0n], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("ps")], 0n, 0n], [sym("ret"), [sym("fix-word"), 0n]]]], [sym("if"), [sym("or"), [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("act")], 192n], 2n], [sym("!="), [sym("and"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("tslot")], 8n], 2097152n], 0n], [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("tslot")], 0n], sym("want_gen")]], [sym("progn"), [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("sb")], 0n, 0n], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("ps")], 0n, 0n], [sym("ret"), [null]]]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tslot")], 16n, 0n], [sym("if"), [sym("and"), [sym("=="), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("e")], 8n], [sym("trunc"), sym("i32"), 0n]], [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("e")], 24n], 0n]], [sym("let"), [[sym("q_empty"), sym("i64"), [sym("if"), [sym("and"), [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("cw")], 8n], 0n], [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("cw")], 80n], 0n]], 1n, 0n]], [sym("pend"), sym("i64"), [sym("call"), "rt_acr_uring_pending", sym("r")]]], [sym("if"), [sym("!="), sym("pend"), 0n], [sym("call-void"), "rt_acr_uring_submit_wait", sym("r"), sym("pend"), 0n], [sym("if"), [sym("and"), [sym("!="), sym("q_empty"), 0n], [sym("=="), [sym("call"), "rt_acr_uring_cq_ready", sym("r")], 0n], [sym("!="), [sym("call"), "rt_acr_uring_needs_enter", sym("r")], 0n]], [sym("call-void"), "rt_acr_uring_wait", sym("r"), 0n]]], [sym("if"), [sym("and"), [sym("!="), [sym("call"), "rt_acr_uring_cq_ready", sym("r")], 0n], [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("r")], 216n], 0n], [sym("or"), [sym("!="), sym("q_empty"), 0n], [sym(">="), [sym("and"), [sym("-"), [sym("zext"), sym("i64"), [sym("load-acq"), sym("i32"), [sym("i64->ptr"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 104n]], 0n]], [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 96n]], 0n]]], 4294967295n], 16n]]], [sym("set!"), sym("wk"), [sym("call"), "rt_acr_uring_harvest_locked", sym("sb"), sym("r"), 0n]]]]], [sym("let"), [[sym("got"), sym("i64"), [sym("call"), "rt_acr_upb_take_locked", sym("r"), sym("e"), sym("lbuf"), sym("max_b")]]], [sym("if"), [sym(">"), sym("got"), 0n], [sym("progn"), [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("sb")], 0n, 0n], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("ps")], 0n, 0n], [sym("if"), [sym("!="), sym("wk"), 0n], [sym("call"), "rt_acr_wake_batch_on_worker", sym("cw"), sym("wk"), 0n]], [sym("ret"), [sym("call"), "rt_w1s_str_from_buf", sym("lbuf"), sym("got")]]]]], [sym("let"), [[sym("end"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("e")], 24n]]], [sym("if"), [sym("!="), sym("end"), 0n], [sym("let"), [[sym("cl"), sym("i64"), [sym("and"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("tslot")], 8n], 2097152n]]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("e")], 24n, 0n], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("sb")], 0n, 0n], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("ps")], 0n, 0n], [sym("if"), [sym("!="), sym("wk"), 0n], [sym("call"), "rt_acr_wake_batch_on_worker", sym("cw"), sym("wk"), 0n]], [sym("ret"), [sym("if"), [sym("and"), [sym("=="), sym("end"), 1n], [sym("=="), sym("cl"), 0n]], [sym("data"), "acr_d_reactor_empty"], [null]]]]]], [sym("if"), [sym("or"), [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("e")], 0n], 0n], [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("r")], 216n], 0n]], [sym("progn"), [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("sb")], 0n, 0n], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("ps")], 0n, 0n], [sym("if"), [sym("!="), sym("wk"), 0n], [sym("call"), "rt_acr_wake_batch_on_worker", sym("cw"), sym("wk"), 0n]], [sym("ret"), [sym("fix-word"), 0n]]]], [sym("let"), [[sym("wp"), sym("ptr"), [sym("i64->ptr"), sym("w")]], [sym("rel"), sym("i64"), [sym("if"), [sym(">"), sym("tmo_ms"), 0n], [sym("*"), [sym("if"), [sym(">"), sym("tmo_ms"), 86400000n], 86400000n, sym("tmo_ms")], 1000000n], 0n]], [sym("old_hd"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 24n]], [sym("fh"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sp")], 8n]]], [sym("store"), sym("i64"), sym("wp"), 0n, sym("old_hd")], [sym("store"), sym("i64"), sym("wp"), 8n, 0n], [sym("store"), sym("i64"), sym("wp"), 16n, sym("fd")], [sym("store"), sym("i64"), sym("wp"), 24n, 1n], [sym("store"), sym("i64"), sym("wp"), 32n, 0n], [sym("store"), sym("i64"), sym("wp"), 40n, sym("act")], [sym("store"), sym("i64"), sym("wp"), 48n, 0n], [sym("store"), sym("i64"), sym("wp"), 56n, 0n], [sym("store"), sym("i64"), sym("wp"), 64n, [sym("+"), sym("th"), 1n]], [sym("store"), sym("i64"), sym("wp"), 72n, 0n], [sym("store"), sym("i64"), sym("wp"), 80n, 0n], [sym("store"), sym("i64"), sym("wp"), 88n, 0n], [sym("store"), sym("i64"), sym("wp"), 104n, 0n], [sym("store"), sym("i64"), sym("wp"), 112n, 4n], [sym("store"), sym("i64"), sym("wp"), 120n, sym("fh")], [sym("store"), sym("i64"), sym("wp"), 128n, 0n], [sym("store"), sym("i64"), sym("wp"), 144n, sym("rel")], [sym("store"), sym("i64"), sym("wp"), 152n, 27n], [sym("store"), sym("i64"), sym("wp"), 160n, 0n], [sym("store"), sym("i64"), sym("wp"), 168n, 0n], [sym("store"), sym("i64"), sym("wp"), 176n, 0n], [sym("store"), sym("i64"), sym("wp"), 184n, sym("lbuf")], [sym("store"), sym("i64"), sym("wp"), 192n, sym("max_b")], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("act")], 216n, 0n], [sym("if"), [sym("!="), sym("old_hd"), 0n], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("old_hd")], 8n, sym("w")]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sb")], 24n, sym("w")], [sym("if"), [sym("!="), sym("fh"), 0n], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("fh")], 128n, sym("w")]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sp")], 8n, sym("w")], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("sb")], 32n, [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 32n], 1n]], [sym("if"), [sym("!="), sym("rel"), 0n], [sym("let"), [[sym("sbf"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 80n]]], [sym("if"), [sym("=="), [sym("and"), sym("sbf"), 2n], 0n], [sym("let"), [[sym("stc"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cw")], 48n]]], [sym("if"), [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc"), 127512n]], 0n], 0n], [sym("let"), [[sym("ln"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc"), 126464n]], 0n]]], [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc"), 127512n]], 0n, [sym("if"), [sym(">"), sym("ln"), 0n], sym("ln"), 1n]]]], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("sb")], 80n, [sym("or"), sym("sbf"), 2n]]]]]], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("sb")], 0n, 0n], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("ps")], 0n, 0n], [sym("if"), [sym("!="), sym("wk"), 0n], [sym("call"), "rt_acr_wake_batch_on_worker", sym("cw"), sym("wk"), 0n]], xaAcrLinksIoFastHandoffForm(63n), [sym("while"), [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("w")], 56n], 0n], [sym("call-void"), "rt_acr_park_wait_io", sym("act")]], [sym("let"), [[sym("rc"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 48n]]], [sym("if"), [sym(">"), sym("rc"), 0n], [sym("ret"), [sym("call"), "rt_w1s_str_from_buf", sym("lbuf"), sym("rc")]]], [sym("if"), [sym("or"), [sym("=="), sym("rc"), -1000n], [sym("=="), sym("rc"), -105n]], [sym("ret"), [sym("fix-word"), 0n]]], [sym("if"), [sym("=="), sym("rc"), -2000n], [sym("let"), [[sym("st2"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("tslot")], 8n]]], [sym("if"), [sym("and"), [sym("!="), [sym("and"), sym("st2"), 2097151n], 0n], [sym("=="), [sym("and"), sym("st2"), 2097152n], 0n], [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("tslot")], 0n], sym("want_gen")]], [sym("ret"), [sym("data"), "acr_d_reactor_empty"]]]]], [sym("ret"), [null]]]]]]]]]]]];
}

/**
 * Return Alien-S v2 routines for owned-handle TCP reads: the worker scratch-region lookup, the stack-buffer entry for
 * threads with no ACR worker, and the shared receive loop.
 */
// local
function xaAcrReactorTcpReadCoreRoutines(): unknown {
  return [[
    sym("routine"),
    "rt_acr_tcp_rbuf",
    null,
    sym("->"),
    [sym("i64")],
    [sym("attrs"), sym("noguard")],
    [
      sym("let*"),
      [
        [sym("slot"), sym("i64"), [sym("sym-addr"), "acr_tcp_rbufs"]],
        [sym("pages"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("slot")], 0n]],
        [
          sym("cw"),
          sym("i64"),
          [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 122896n]], 0n]
        ],
        [
          sym("warr"),
          sym("i64"),
          [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_workers_ptr"]], 0n]
        ]
      ],
      [
        sym("if"),
        [
          sym("or"),
          [sym("=="), sym("cw"), 0n],
          [sym("u<"), sym("cw"), sym("warr")],
          [sym("u>="), [sym("-"), sym("cw"), sym("warr")], 49152n]
        ],
        [sym("ret"), 0n]
      ],
      [
        sym("if"),
        [sym("=="), sym("pages"), 0n],
        [
          sym("let"),
          [[sym("m"), sym("i64"), [sym("sys"), sym("mmap"), 0n, 50200576n, 3n, 16418n, -1n, 0n]]],
          [sym("if"), [sym("or"), [sym("<="), sym("m"), 0n], [sym("u>"), sym("m"), -4096n]], [sym("ret"), 0n]],
          [
            sym("impl"),
            [sym("linux-kernel"), [sym("call"), "rt_acr_madvise", sym("m"), 50200576n, 15n]],
            [sym("portable"), [sym("progn")]]
          ],
          [
            sym("let-mv"),
            [[sym("seen"), sym("i64")], [sym("ok"), sym("b1")]],
            [sym("cas"), sym("i64"), [sym("i64->ptr"), sym("slot")], 0n, 0n, sym("m")],
            [
              sym("if"),
              sym("ok"),
              [sym("set!"), sym("pages"), sym("m")],
              [
                sym("progn"),
                [sym("sys-void"), sym("munmap"), sym("m"), 50200576n],
                [sym("set!"), sym("pages"), sym("seen")]
              ]
            ]
          ]
        ]
      ],
      [
        sym("ret"),
        [sym("+"), sym("pages"), [sym("shl"), [sym("shr"), [sym("-"), sym("cw"), sym("warr")], 6n], 16n]]
      ]
    ]
  ], [
    sym("routine"),
    "rt_acr_tcp_read_stk",
    [
      [sym("fd_val"), sym("val")],
      [sym("max_bytes_val"), sym("val")],
      [sym("timeout_ms_val"), sym("val")]
    ],
    sym("->"),
    [sym("val")],
    [
      sym("let"),
      [[sym("sbuf"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 4096n]]]],
      [
        sym("ret"),
        [
          sym("call"),
          "rt_acr_tcp_read_core",
          sym("fd_val"),
          sym("max_bytes_val"),
          sym("timeout_ms_val"),
          sym("sbuf")
        ]
      ]
    ]
  ], [sym("routine"), "rt_acr_tcp_read_core", [
    [sym("fd_val"), sym("val")],
    [sym("max_bytes_val"), sym("val")],
    [sym("timeout_ms_val"), sym("val")],
    [sym("sbuf"), sym("i64")]
  ], sym("->"), [sym("val")], [sym("call-void"), "rt_w1s_chk_cap", 8n], [sym("let"), [
    [sym("fw"), sym("i64"), [sym("val->i64"), sym("fd_val")]],
    [sym("mw"), sym("i64"), [sym("val->i64"), sym("max_bytes_val")]],
    [sym("tw"), sym("i64"), [sym("val->i64"), sym("timeout_ms_val")]]
  ], [
    sym("if"),
    [
      sym("or"),
      [sym("!="), [sym("and"), sym("fw"), 7n], 0n],
      [sym("!="), [sym("and"), sym("mw"), 7n], 0n],
      [sym("!="), [sym("and"), sym("tw"), 7n], 0n]
    ],
    [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [null]]]
  ], [sym("let"), [
    [sym("max_b"), sym("i64"), [sym("sar"), sym("mw"), 3n]],
    [sym("tmo_ms"), sym("i64"), [sym("sar"), sym("tw"), 3n]],
    [sym("th"), sym("i64"), [sym("sar"), sym("fw"), 3n]]
  ], [
    sym("if"),
    [sym("or"), [sym("<"), sym("max_b"), 0n], [sym(">"), sym("max_b"), 16777216n]],
    [sym("ret"), [null]]
  ], [
    sym("if"),
    [
      sym("and"),
      [sym("=="), sym("sbuf"), 0n],
      [sym(">"), sym("max_b"), 0n],
      [sym("<="), sym("max_b"), 65536n],
      [sym(">="), sym("th"), 1048576n],
      [sym("u<"), sym("th"), 1152921504606846976n]
    ],
    [
      sym("let"),
      [
        [
          sym("pins"),
          sym("i64"),
          [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tcp_fd_pins"]], 0n]
        ],
        [
          sym("tbl_p"),
          sym("i64"),
          [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tcp_fd_tbl"]], 0n]
        ],
        [
          sym("cw_p"),
          sym("i64"),
          [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 122896n]], 0n]
        ],
        [
          sym("upb_on"),
          sym("i64"),
          [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_uring_pbuf_on"]], 0n]
        ]
      ],
      [
        sym("if"),
        [
          sym("and"),
          [sym("!="), sym("pins"), 0n],
          [sym("!="), sym("tbl_p"), 0n],
          [sym("!="), sym("cw_p"), 0n]
        ],
        [
          sym("let"),
          [
            [
              sym("st0"),
              sym("i64"),
              [
                sym("load-acq"),
                sym("i64"),
                [sym("i64->ptr"), [sym("+"), sym("tbl_p"), [sym("shl"), [sym("and"), sym("th"), 1048575n], 6n]]],
                8n
              ]
            ]
          ],
          [
            sym("if"),
            [
              sym("and"),
              [sym("!="), [sym("and"), sym("st0"), 4194304n], 0n],
              [
                sym("=="),
                [sym("and"), [sym("shr"), sym("st0"), 54n], 511n],
                [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cw_p")], 72n], 1n]
              ]
            ],
            [
              sym("if"),
              [sym("=="), sym("upb_on"), 0n],
              [sym("tailcall"), "rt_acr_tcp_read_pinned", sym("th"), sym("max_b"), sym("tmo_ms"), sym("pins")],
              [
                sym("if"),
                [
                  sym("and"),
                  [sym("<="), sym("max_b"), 4096n],
                  [sym("or"), [sym("<"), sym("tmo_ms"), 0n], [sym(">="), sym("tmo_ms"), 50n]]
                ],
                [
                  sym("let"),
                  [
                    [
                      sym("ur"),
                      sym("val"),
                      [sym("call"), "rt_acr_upb_read_pinned", sym("th"), sym("max_b"), sym("tmo_ms"), sym("pins")]
                    ]
                  ],
                  [sym("if"), [sym("!="), [sym("val->i64"), sym("ur")], 0n], [sym("ret"), sym("ur")]]
                ]
              ]
            ]
          ]
        ]
      ]
    ]
  ], [
    sym("let"),
    [[sym("fd"), sym("i64"), [sym("call"), "rt_acr_tcp_fd_get", sym("th")]]],
    [sym("if"), [sym("<"), sym("fd"), 0n], [sym("ret"), [null]]],
    [
      sym("if"),
      [sym("=="), sym("max_b"), 0n],
      [
        sym("progn"),
        [sym("call-void"), "rt_acr_tcp_fd_put", sym("th")],
        [sym("ret"), [sym("data"), "acr_d_reactor_empty"]]
      ]
    ],
    [
      sym("let"),
      [
        [
          sym("u"),
          sym("val"),
          [sym("call"), "rt_acr_upb_read", sym("th"), sym("fd"), sym("max_b"), sym("tmo_ms")]
        ]
      ],
      [sym("if"), [sym("!="), [sym("val->i64"), sym("u")], 0n], [sym("ret"), sym("u")]]
    ],
    [
      sym("let*"),
      [
        [sym("buf"), sym("i64"), 0n],
        [sym("mcap"), sym("i64"), 0n],
        [sym("deadline"), sym("i64"), -1n],
        [sym("rc"), sym("i64"), -1n],
        [
          sym("tslot"),
          sym("i64"),
          [
            sym("+"),
            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tcp_fd_tbl"]], 0n],
            [sym("shl"), [sym("and"), sym("th"), 1048575n], 6n]
          ]
        ],
        [sym("epp"), sym("i64"), [sym("call"), "rt_acr_reactor_fdep_ptr", sym("fd")]],
        [
          sym("dtok"),
          sym("i64"),
          [
            sym("if"),
            [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tslot")], 24n], 1n],
            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tslot")], 16n],
            0n
          ]
        ],
        [
          sym("wtok"),
          sym("i64"),
          [
            sym("if"),
            [
              sym("and"),
              [sym("!="), sym("dtok"), 0n],
              [sym("!="), sym("epp"), 0n],
              [sym("!="), sym("tmo_ms"), 0n]
            ],
            sym("dtok"),
            0n
          ]
        ],
        [sym("dlp"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8n]]],
        [sym("rel_used"), sym("i64"), 0n]
      ],
      [
        sym("if"),
        [sym("!="), sym("dtok"), 0n],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tslot")], 16n, 0n]
      ],
      [
        sym("if"),
        [sym("<="), sym("max_b"), [sym("if"), [sym("=="), sym("sbuf"), 0n], 65536n, 4096n]],
        [sym("set!"), sym("buf"), sym("sbuf")],
        [
          sym("let*"),
          [
            [sym("cap"), sym("i64"), [sym("and"), [sym("+"), sym("max_b"), 4095n], -4096n]],
            [sym("m"), sym("i64"), [sym("sys"), sym("mmap"), 0n, sym("cap"), 3n, 34n, -1n, 0n]]
          ],
          [
            sym("if"),
            [sym("or"), [sym("<="), sym("m"), 0n], [sym("u>"), sym("m"), -4096n]],
            [sym("progn"), [sym("call-void"), "rt_acr_tcp_fd_put", sym("th")], [sym("ret"), [null]]]
          ],
          [sym("set!"), sym("buf"), sym("m")],
          [sym("set!"), sym("mcap"), sym("cap")]
        ]
      ],
      [
        sym("while"),
        [sym("=="), 1n, 1n],
        [
          sym("if"),
          [
            sym("and"),
            [sym("=="), sym("sbuf"), 0n],
            [sym("=="), sym("mcap"), 0n],
            [sym("=="), sym("wtok"), 0n]
          ],
          [
            sym("progn"),
            [sym("set!"), sym("buf"), [sym("call"), "rt_acr_tcp_rbuf"]],
            [
              sym("if"),
              [sym("=="), sym("buf"), 0n],
              [sym("progn"), [sym("call-void"), "rt_acr_tcp_fd_put", sym("th")], [sym("ret"), [null]]]
            ]
          ]
        ],
        [
          sym("let"),
          [
            [
              sym("e0"),
              sym("i64"),
              [
                sym("if"),
                [sym("=="), sym("epp"), 0n],
                0n,
                [sym("zext"), sym("i64"), [sym("load-acq"), sym("i32"), [sym("i64->ptr"), sym("epp")], 0n]]
              ]
            ]
          ],
          [
            sym("if"),
            [sym("and"), [sym("!="), sym("wtok"), 0n], [sym("!="), sym("e0"), [sym("-"), sym("wtok"), 1n]]],
            [
              sym("progn"),
              [sym("set!"), sym("wtok"), 0n],
              [
                sym("if"),
                [sym("and"), [sym("=="), sym("sbuf"), 0n], [sym("=="), sym("mcap"), 0n]],
                [
                  sym("progn"),
                  [sym("set!"), sym("buf"), [sym("call"), "rt_acr_tcp_rbuf"]],
                  [
                    sym("if"),
                    [sym("=="), sym("buf"), 0n],
                    [sym("progn"), [sym("call-void"), "rt_acr_tcp_fd_put", sym("th")], [sym("ret"), [null]]]
                  ]
                ]
              ]
            ]
          ],
          [
            sym("set!"),
            sym("rc"),
            [
              sym("if"),
              [sym("!="), sym("wtok"), 0n],
              -11n,
              [sym("sys"), sym("recvfrom"), sym("fd"), sym("buf"), sym("max_b"), 64n, 0n, 0n]
            ]
          ],
          [sym("if"), [sym("=="), sym("rc"), -4n], [sym("continue")]],
          [
            sym("if"),
            [sym("!="), sym("rc"), -11n],
            [
              sym("progn"),
              [
                sym("if"),
                [
                  sym("and"),
                  [sym(">"), sym("rc"), 0n],
                  [sym("<"), sym("rc"), sym("max_b")],
                  [sym("!="), sym("epp"), 0n],
                  [sym("<"), sym("e0"), 2147483648n],
                  [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tslot")], 24n], 1n]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tslot")], 16n, [sym("+"), sym("e0"), 1n]]
              ],
              [sym("break")]
            ]
          ]
        ],
        [sym("if"), [sym("=="), sym("tmo_ms"), 0n], [sym("break")]],
        [
          sym("let"),
          [[sym("wdl"), sym("i64"), -1n], [sym("tk"), sym("i64"), sym("wtok")], [sym("relp"), sym("i64"), 0n]],
          [sym("set!"), sym("wtok"), 0n],
          [
            sym("if"),
            [sym(">"), sym("tmo_ms"), 0n],
            [
              sym("if"),
              [sym("=="), sym("rel_used"), 0n],
              [
                sym("progn"),
                [sym("set!"), sym("rel_used"), 1n],
                [
                  sym("store"),
                  sym("i64"),
                  [sym("i64->ptr"), sym("dlp")],
                  0n,
                  [sym("*"), [sym("if"), [sym(">"), sym("tmo_ms"), 86400000n], 86400000n, sym("tmo_ms")], 1000000n]
                ],
                [sym("set!"), sym("relp"), sym("dlp")]
              ],
              [
                sym("let-mv"),
                [[sym("d2"), sym("i64")], [sym("w2"), sym("i64")]],
                [sym("call"), "rt_acr_net_wait_dl", sym("deadline"), sym("tmo_ms")],
                [sym("set!"), sym("deadline"), sym("d2")],
                [sym("set!"), sym("wdl"), sym("w2")]
              ]
            ]
          ],
          [
            sym("if"),
            [
              sym("and"),
              [sym(">"), sym("tmo_ms"), 0n],
              [sym("=="), sym("relp"), 0n],
              [sym("<"), sym("wdl"), 0n]
            ],
            [sym("break")]
          ],
          [
            sym("let"),
            [
              [
                sym("wr"),
                sym("i64"),
                [
                  sym("if"),
                  [sym("!="), sym("relp"), 0n],
                  [
                    sym("call"),
                    "rt_acr_reactor_wait_fd_rel",
                    sym("fd"),
                    1n,
                    sym("relp"),
                    [sym("+"), sym("th"), 1n],
                    sym("tk")
                  ],
                  [
                    sym("if"),
                    [sym("=="), sym("tk"), 0n],
                    [sym("call"), "rt_acr_reactor_wait_fd_dl", sym("fd"), 1n, sym("wdl"), [sym("+"), sym("th"), 1n]],
                    [
                      sym("call"),
                      "rt_acr_reactor_wait_fd_tok",
                      sym("fd"),
                      1n,
                      sym("wdl"),
                      [sym("+"), sym("th"), 1n],
                      sym("tk")
                    ]
                  ]
                ]
              ]
            ],
            [
              sym("if"),
              [sym("!="), sym("relp"), 0n],
              [
                sym("let"),
                [[sym("d"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dlp")], 0n]]],
                [sym("if"), [sym(">"), sym("d"), 0n], [sym("set!"), sym("deadline"), sym("d")]]
              ]
            ],
            [sym("if"), [sym("<="), sym("wr"), 0n], [sym("break")]]
          ]
        ]
      ],
      [
        sym("if"),
        [
          sym("and"),
          [sym("=="), sym("rc"), 0n],
          [
            sym("!="),
            [sym("and"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("tslot")], 8n], 2097152n],
            0n
          ]
        ],
        [sym("set!"), sym("rc"), -1n]
      ],
      [sym("call-void"), "rt_acr_tcp_fd_put", sym("th")],
      [
        sym("if"),
        [sym("<="), sym("rc"), 0n],
        [
          sym("progn"),
          [sym("if"), [sym(">"), sym("mcap"), 0n], [sym("sys-void"), sym("munmap"), sym("buf"), sym("mcap")]],
          [sym("ret"), [sym("if"), [sym("=="), sym("rc"), 0n], [sym("data"), "acr_d_reactor_empty"], [null]]]
        ]
      ],
      [
        sym("let"),
        [[sym("out"), sym("val"), [sym("call"), "rt_w1s_str_from_buf", sym("buf"), sym("rc")]]],
        [sym("if"), [sym(">"), sym("mcap"), 0n], [sym("sys-void"), sym("munmap"), sym("buf"), sym("mcap")]],
        [sym("ret"), sym("out")]
      ]
    ]
  ]]]]];
}

/** Assemble the worker scratch-region, pinned fast-path, stack-buffer, and general TCP read routines. */
export function xaAcrReactorTcpReadRoutines(): unknown {
  return xaAcrReactorConcat(
    [
      xaAcrReactorTcpPinnedRoutines(),
      xaAcrReactorTcpUpbPinnedRoutines(),
      xaAcrReactorTcpReadCoreRoutines()
    ]
  );
}

/** Return Alien-S v2 routines for the owned-handle TCP peer address query. */
export function xaAcrReactorTcpPeerRoutines(): unknown {
  return [
    [
      sym("routine"),
      "rt_acr_tcp_peer_format",
      [
        [sym("ip"), sym("val")],
        [sym("family"), sym("i64")],
        [sym("port"), sym("i64")],
        [sym("mapped"), sym("i64")]
      ],
      sym("->"),
      [sym("val")],
      [
        sym("let*"),
        [
          [sym("buf"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 64n]]],
          [sym("p"), sym("ptr"), [sym("i64->ptr"), sym("buf")]],
          [sym("raw"), sym("i64"), [sym("-"), [sym("val->i64"), sym("ip")], 2n]],
          [sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("raw")], 8n]],
          [sym("pos"), sym("i64"), 64n],
          [sym("rem"), sym("i64"), sym("port")]
        ],
        [
          sym("while"),
          [sym("=="), 1n, 1n],
          [sym("set!"), sym("pos"), [sym("-"), sym("pos"), 1n]],
          [
            sym("store"),
            sym("i8"),
            sym("p"),
            sym("pos"),
            [sym("trunc"), sym("i8"), [sym("+"), 48n, [sym("urem"), sym("rem"), 10n]]]
          ],
          [sym("set!"), sym("rem"), [sym("udiv"), sym("rem"), 10n]],
          [sym("if"), [sym("=="), sym("rem"), 0n], [sym("break")]]
        ],
        [sym("set!"), sym("pos"), [sym("-"), sym("pos"), 1n]],
        [sym("store"), sym("i8"), sym("p"), sym("pos"), [sym("trunc"), sym("i8"), 58n]],
        [
          sym("if"),
          [sym("=="), sym("family"), 10n],
          [
            sym("progn"),
            [sym("set!"), sym("pos"), [sym("-"), sym("pos"), 1n]],
            [sym("store"), sym("i8"), sym("p"), sym("pos"), [sym("trunc"), sym("i8"), 93n]]
          ]
        ],
        [sym("set!"), sym("pos"), [sym("-"), sym("pos"), sym("n")]],
        [
          sym("memcpy"),
          [sym("i64->ptr"), [sym("+"), sym("buf"), sym("pos")]],
          [sym("i64->ptr"), [sym("+"), sym("raw"), 16n]],
          sym("n")
        ],
        [
          sym("if"),
          [sym("!="), sym("mapped"), 0n],
          [
            sym("progn"),
            [sym("set!"), sym("pos"), [sym("-"), sym("pos"), 7n]],
            [
              sym("memcpy"),
              [sym("i64->ptr"), [sym("+"), sym("buf"), sym("pos")]],
              [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "acr_d_tcp_peer_mapped"]]],
              7n
            ]
          ]
        ],
        [
          sym("if"),
          [sym("=="), sym("family"), 10n],
          [
            sym("progn"),
            [sym("set!"), sym("pos"), [sym("-"), sym("pos"), 1n]],
            [sym("store"), sym("i8"), sym("p"), sym("pos"), [sym("trunc"), sym("i8"), 91n]]
          ]
        ],
        [
          sym("ret"),
          [
            sym("call"),
            "rt_w1s_str_from_buf",
            [sym("+"), sym("buf"), sym("pos")],
            [sym("-"), 64n, sym("pos")]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_tcp_peer_addr",
      [[sym("fd_val"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("call-void"), "rt_w1s_chk_cap", 8n],
      [
        sym("let"),
        [[sym("fw"), sym("i64"), [sym("val->i64"), sym("fd_val")]]],
        [sym("if"), [sym("!="), [sym("and"), sym("fw"), 7n], 0n], [sym("ret"), [null]]],
        [
          sym("let*"),
          [
            [sym("th"), sym("i64"), [sym("sar"), sym("fw"), 3n]],
            [sym("fd"), sym("i64"), [sym("call"), "rt_acr_tcp_fd_get", sym("th")]]
          ],
          [sym("if"), [sym("<"), sym("fd"), 0n], [sym("ret"), [null]]],
          [
            sym("let*"),
            [
              [
                sym("tbl"),
                sym("i64"),
                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tcp_fd_tbl"]], 0n]
              ],
              [sym("ep"), sym("i64"), [sym("+"), sym("tbl"), [sym("shl"), [sym("and"), sym("th"), 1048575n], 6n]]],
              [
                sym("kind"),
                sym("i64"),
                [
                  sym("if"),
                  [sym("=="), sym("tbl"), 0n],
                  -1n,
                  [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ep")], 24n]
                ]
              ]
            ],
            [
              sym("if"),
              [sym("!="), sym("kind"), 1n],
              [sym("progn"), [sym("call-void"), "rt_acr_tcp_fd_put", sym("th")], [sym("ret"), [null]]]
            ],
            [
              sym("let"),
              [
                [sym("sa_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 32n]]],
                [sym("alen_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8n]]],
                [sym("rc"), sym("i64"), -1n]
              ],
              [sym("memset"), [sym("i64->ptr"), sym("sa_i")], 0n, 32n],
              [sym("store"), sym("i32"), [sym("i64->ptr"), sym("alen_i")], 0n, [sym("trunc"), sym("i32"), 32n]],
              [
                sym("impl"),
                [
                  sym("windows"),
                  [sym("set!"), sym("rc"), [sym("call"), "rt_pal_getpeername", sym("fd"), sym("sa_i"), sym("alen_i")]]
                ],
                [
                  sym("apple"),
                  [
                    sym("set!"),
                    sym("rc"),
                    [sym("call"), "rt_acr_sys_getpeername", sym("fd"), sym("sa_i"), sym("alen_i")]
                  ]
                ],
                [
                  sym("portable"),
                  [
                    sym("set!"),
                    sym("rc"),
                    [sym("call"), "rt_acr_sys_getpeername", sym("fd"), sym("sa_i"), sym("alen_i")]
                  ]
                ]
              ],
              [sym("call-void"), "rt_acr_tcp_fd_put", sym("th")],
              [sym("if"), [sym("<"), sym("rc"), 0n], [sym("ret"), [null]]],
              [
                sym("let*"),
                [
                  [
                    sym("alen"),
                    sym("i64"),
                    [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("alen_i")], 0n]]
                  ],
                  [
                    sym("fam"),
                    sym("i64"),
                    [sym("zext"), sym("i64"), [sym("load"), sym("i16"), [sym("i64->ptr"), sym("sa_i")], 0n]]
                  ],
                  [
                    sym("port"),
                    sym("i64"),
                    [
                      sym("or"),
                      [
                        sym("shl"),
                        [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("sa_i")], 2n]],
                        8n
                      ],
                      [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("sa_i")], 3n]]
                    ]
                  ]
                ],
                [
                  sym("if"),
                  [sym("and"), [sym("=="), sym("fam"), 2n], [sym(">="), sym("alen"), 16n]],
                  [
                    sym("tailcall"),
                    "rt_acr_tcp_peer_format",
                    [sym("call"), "rt_acr_fmt_ipv4", [sym("+"), sym("sa_i"), 4n]],
                    sym("fam"),
                    sym("port"),
                    0n
                  ]
                ],
                [
                  sym("if"),
                  [sym("and"), [sym("=="), sym("fam"), 10n], [sym(">="), sym("alen"), 28n]],
                  [
                    sym("let"),
                    [[sym("addr"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("sa_i"), 8n]]]],
                    [
                      sym("if"),
                      [
                        sym("and"),
                        [sym("=="), [sym("load"), sym("i64"), sym("addr"), 0n], 0n],
                        [sym("=="), [sym("load"), sym("i16"), sym("addr"), 8n], [sym("trunc"), sym("i16"), 0n]],
                        [sym("=="), [sym("load"), sym("i16"), sym("addr"), 10n], [sym("trunc"), sym("i16"), 65535n]]
                      ],
                      [
                        sym("tailcall"),
                        "rt_acr_tcp_peer_format",
                        [sym("call"), "rt_acr_fmt_ipv4", [sym("+"), sym("sa_i"), 20n]],
                        sym("fam"),
                        sym("port"),
                        1n
                      ],
                      [
                        sym("tailcall"),
                        "rt_acr_tcp_peer_format",
                        [sym("call"), "rt_acr_fmt_ipv6", [sym("+"), sym("sa_i"), 8n]],
                        sym("fam"),
                        sym("port"),
                        0n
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

