// [Alien pure view (ts) | 30 fns, 0 structs | 0 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const sym = (s: string): symbol => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name

/** Piece 1 of the oversized `rt_b_sys_exec` routine body forms, concatenated verbatim by xa-air-rt-w1s-rt-b-sys-exec-form. */
// local
function xaAirRtW1sRtBSysExecPiece1(): unknown {
  return [
    [sym("call-void"), "rt_w1s_chk_cap", 16n],
    [
      sym("if"),
      [sym("!="), [sym("and"), [sym("val->i64"), sym("stdin_str")], 7n], 2n],
      [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [null]]]
    ],
    [
      sym("if"),
      [sym("!="), [sym("and"), [sym("val->i64"), sym("argv")], 7n], 1n],
      [sym("progn"), [sym("call-void"), "rt_err_pair"], [sym("ret"), [null]]]
    ]
  ];
}

/** Piece 2 of the oversized `rt_b_sys_exec` routine body forms, concatenated verbatim by xa-air-rt-w1s-rt-b-sys-exec-form; builds the char*[] argv (rt_w1s_argv_build) and constructs the top-level `(let* ...)` with same-shard sub-helpers for the pipe setup, fd/fork, parent I/O loop and result-build so each `def-` stays <= 140 LOC. */
// local
function xaAirRtW1sRtBSysExecPiece2(): unknown {
  return [
    [
      sym("let*"),
      [
        [sym("av_stk"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 2064n]]],
        [sym("av_buf"), sym("i64"), [sym("call"), "rt_w1s_argv_build", sym("argv"), sym("av_stk")]]
      ],
      xaAirRtW1sRtBSysExecPipesForm()
    ]
  ];
}

/** `rt_b_sys_exec` pipes form: allocates p1/p2/p3 + r1, checks each `pipe2` result (cleaning up earlier fds on failure), then delegates the fd/fork/parent sequence to `-fd-form`. */
// local
function xaAirRtW1sRtBSysExecPipesForm(): unknown {
  return [
    sym("let*"),
    [
      [sym("p1"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8n]]],
      [sym("p2"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8n]]],
      [sym("p3"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8n]]],
      [sym("r1"), sym("i64"), [sym("sys"), sym("pipe2"), sym("p1"), 524288n]]
    ],
    [
      sym("if"),
      [sym("<"), sym("r1"), 0n],
      [sym("progn"), [sym("call-void"), "rt_w1s_io_err"], [sym("ret"), [null]]]
    ],
    [
      sym("let"),
      [[sym("r2"), sym("i64"), [sym("sys"), sym("pipe2"), sym("p2"), 524288n]]],
      [
        sym("if"),
        [sym("<"), sym("r2"), 0n],
        [
          sym("progn"),
          [
            sym("sys-void"),
            sym("close"),
            [sym("sext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("p1")], 0n]]
          ],
          [
            sym("sys-void"),
            sym("close"),
            [sym("sext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("p1")], 4n]]
          ],
          [sym("call-void"), "rt_w1s_io_err"],
          [sym("ret"), [null]]
        ]
      ]
    ],
    [
      sym("let"),
      [[sym("r3"), sym("i64"), [sym("sys"), sym("pipe2"), sym("p3"), 524288n]]],
      [
        sym("if"),
        [sym("<"), sym("r3"), 0n],
        [
          sym("progn"),
          [
            sym("sys-void"),
            sym("close"),
            [sym("sext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("p1")], 0n]]
          ],
          [
            sym("sys-void"),
            sym("close"),
            [sym("sext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("p1")], 4n]]
          ],
          [
            sym("sys-void"),
            sym("close"),
            [sym("sext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("p2")], 0n]]
          ],
          [
            sym("sys-void"),
            sym("close"),
            [sym("sext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("p2")], 4n]]
          ],
          [sym("call-void"), "rt_w1s_io_err"],
          [sym("ret"), [null]]
        ]
      ]
    ],
    xaAirRtW1sRtBSysExecFdForm()
  ];
}

/** `rt_b_sys_exec` fd/fork form: destructures the 6 fds from p1/p2/p3, clones a child (or posix_spawns on macOS), runs the full child path inline, and after the child case closes the three inherited fds and hands off to `-parent-state-form`. */
// local
function xaAirRtW1sRtBSysExecFdForm(): unknown {
  return [
    sym("let*"),
    [
      [
        sym("in_rd"),
        sym("i64"),
        [sym("sext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("p1")], 0n]]
      ],
      [
        sym("in_wr"),
        sym("i64"),
        [sym("sext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("p1")], 4n]]
      ],
      [
        sym("out_rd"),
        sym("i64"),
        [sym("sext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("p2")], 0n]]
      ],
      [
        sym("out_wr"),
        sym("i64"),
        [sym("sext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("p2")], 4n]]
      ],
      [
        sym("err_rd"),
        sym("i64"),
        [sym("sext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("p3")], 0n]]
      ],
      [
        sym("err_wr"),
        sym("i64"),
        [sym("sext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("p3")], 4n]]
      ],
      [sym("pid"), sym("i64"), [sym("sys"), sym("clone"), 17n, 0n, 0n, 0n, 0n]]
    ],
    [
      sym("impl"),
      [
        sym("darwin"),
        [
          sym("set!"),
          sym("pid"),
          [
            sym("call"),
            "rt_pal_spawn_exec_search",
            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("av_buf")], 0n],
            sym("av_buf"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_cli_envp"]], 0n],
            sym("in_rd"),
            sym("out_wr"),
            sym("err_wr")
          ]
        ],
        [
          sym("if"),
          [sym("!="), [sym("call"), "rt_w1s_exec_fail_p", sym("pid")], 0n],
          [
            sym("let*"),
            [
              [sym("mb"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 4608n]]],
              [
                sym("ml"),
                sym("i64"),
                [
                  sym("call"),
                  "rt_w1s_exec_fail_text",
                  sym("mb"),
                  4608n,
                  [sym("load"), sym("i64"), [sym("i64->ptr"), sym("av_buf")], 0n]
                ]
              ]
            ],
            [sym("sys-void"), sym("close"), sym("in_rd")],
            [sym("sys-void"), sym("close"), sym("in_wr")],
            [sym("sys-void"), sym("close"), sym("out_rd")],
            [sym("sys-void"), sym("close"), sym("out_wr")],
            [sym("sys-void"), sym("close"), sym("err_rd")],
            [sym("sys-void"), sym("close"), sym("err_wr")],
            [
              sym("let*"),
              [
                [sym("err_s"), sym("val"), [sym("call"), "rt_w1s_str_from_buf", sym("mb"), sym("ml")]],
                [sym("l1"), sym("val"), [sym("call"), "rt_b_cons", sym("err_s"), [null]]],
                [sym("l2"), sym("val"), [sym("call"), "rt_b_cons", [sym("data"), "rt_d_empty"], sym("l1")]]
              ],
              [sym("ret"), [sym("call"), "rt_b_cons", [sym("fix-word"), [sym("shl"), 127n, 3n]], sym("l2")]]
            ]
          ]
        ]
      ],
      [sym("portable")]
    ],
    [
      sym("if"),
      [sym("<"), sym("pid"), 0n],
      [
        sym("progn"),
        [sym("sys-void"), sym("close"), sym("in_rd")],
        [sym("sys-void"), sym("close"), sym("in_wr")],
        [sym("sys-void"), sym("close"), sym("out_rd")],
        [sym("sys-void"), sym("close"), sym("out_wr")],
        [sym("sys-void"), sym("close"), sym("err_rd")],
        [sym("sys-void"), sym("close"), sym("err_wr")],
        [sym("call-void"), "rt_w1s_io_err"],
        [sym("ret"), [null]]
      ]
    ],
    [
      sym("if"),
      [sym("=="), sym("pid"), 0n],
      [
        sym("let"),
        [
          [sym("cmd0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("av_buf")], 0n]],
          [
            sym("envp"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_cli_envp"]], 0n]
          ],
          [sym("pbuf"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 512n]]]
        ],
        [sym("call-void"), "rt_w1s_sig_dfl_child"],
        [
          sym("if"),
          [sym("=="), sym("in_rd"), 0n],
          [sym("sys-void"), sym("fcntl"), 0n, 2n, 0n],
          [
            sym("while"),
            [sym("=="), [sym("sys"), sym("dup3"), sym("in_rd"), 0n, 0n], -4n],
            [sym("set!"), sym("in_rd"), sym("in_rd")]
          ]
        ],
        [
          sym("if"),
          [sym("=="), sym("out_wr"), 1n],
          [sym("sys-void"), sym("fcntl"), 1n, 2n, 0n],
          [
            sym("while"),
            [sym("=="), [sym("sys"), sym("dup3"), sym("out_wr"), 1n, 0n], -4n],
            [sym("set!"), sym("out_wr"), sym("out_wr")]
          ]
        ],
        [
          sym("if"),
          [sym("=="), sym("err_wr"), 2n],
          [sym("sys-void"), sym("fcntl"), 2n, 2n, 0n],
          [
            sym("while"),
            [sym("=="), [sym("sys"), sym("dup3"), sym("err_wr"), 2n, 0n], -4n],
            [sym("set!"), sym("err_wr"), sym("err_wr")]
          ]
        ],
        [sym("call-void"), "rt_w1s_close_gt2", sym("in_rd")],
        [sym("call-void"), "rt_w1s_close_gt2", sym("in_wr")],
        [sym("call-void"), "rt_w1s_close_gt2", sym("out_rd")],
        [sym("call-void"), "rt_w1s_close_gt2", sym("out_wr")],
        [sym("call-void"), "rt_w1s_close_gt2", sym("err_rd")],
        [sym("call-void"), "rt_w1s_close_gt2", sym("err_wr")],
        [
          sym("let"),
          [[sym("has_slash"), sym("i64"), 0n], [sym("clen"), sym("i64"), 0n]],
          [
            sym("while"),
            [
              sym("and"),
              [sym("<"), sym("clen"), 480n],
              [
                sym("!="),
                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("cmd0")], sym("clen")]],
                0n
              ]
            ],
            [
              sym("if"),
              [
                sym("=="),
                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("cmd0")], sym("clen")]],
                47n
              ],
              [sym("set!"), sym("has_slash"), 1n]
            ],
            [sym("set!"), sym("clen"), [sym("+"), sym("clen"), 1n]]
          ],
          [
            sym("if"),
            [sym("!="), sym("has_slash"), 0n],
            [sym("sys-void"), sym("execve"), sym("cmd0"), sym("av_buf"), sym("envp")],
            [
              sym("if"),
              [sym(">"), sym("clen"), 0n],
              [
                sym("progn"),
                [
                  sym("call-void"),
                  "rt_w1s_exec_try_pfx",
                  [sym("data"), "rt_d_w1s_usrbin"],
                  sym("cmd0"),
                  sym("pbuf"),
                  sym("av_buf"),
                  sym("envp")
                ],
                [
                  sym("call-void"),
                  "rt_w1s_exec_try_pfx",
                  [sym("data"), "rt_d_w1s_bin"],
                  sym("cmd0"),
                  sym("pbuf"),
                  sym("av_buf"),
                  sym("envp")
                ],
                [
                  sym("call-void"),
                  "rt_w1s_exec_try_pfx",
                  [sym("data"), "rt_d_w1s_usrlocbin"],
                  sym("cmd0"),
                  sym("pbuf"),
                  sym("av_buf"),
                  sym("envp")
                ]
              ]
            ]
          ],
          [sym("call-void"), "rt_write_cstr", 2n, [sym("data"), "rt_d_w1s_sexec_pre"]],
          [sym("call-void"), "rt_write_all", 2n, sym("cmd0"), sym("clen")],
          [
            sym("if"),
            [sym("!="), sym("has_slash"), 0n],
            [sym("call-void"), "rt_write_cstr", 2n, [sym("data"), "rt_d_w1s_sexec_post2"]],
            [sym("call-void"), "rt_write_cstr", 2n, [sym("data"), "rt_d_w1s_sexec_post"]]
          ],
          [sym("call-void"), "rt_write_cstr", 2n, [sym("data"), "rt_d_nl"]],
          [sym("sys-void"), sym("exit_group"), 127n]
        ]
      ]
    ],
    [sym("sys-void"), sym("close"), sym("in_rd")],
    [sym("sys-void"), sym("close"), sym("out_wr")],
    [sym("sys-void"), sym("close"), sym("err_wr")],
    xaAirRtW1sRtBSysExecParentStateForm()
  ];
}

/** `rt_b_sys_exec` parent-state form: binds every parent-side state slot (stdin cursor, open flags, mmapped out/err buffers, grow_rc, pfd/wst), runs the poll pump, cleans leftover fds, handles grow_rc<0, reaps the child, and hands off to `-result-form`. */
// local
function xaAirRtW1sRtBSysExecParentStateForm(): unknown {
  return [
    sym("let*"),
    [
      [sym("sobj0"), sym("i64"), [sym("-"), [sym("val->i64"), sym("stdin_str")], 2n]],
      [sym("sin_len"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sobj0")], 8n]],
      [sym("sin_off"), sym("i64"), 0n],
      [sym("in_open"), sym("i64"), 0n],
      [sym("out_open"), sym("i64"), 1n],
      [sym("err_open"), sym("i64"), 1n],
      [sym("out_buf"), sym("i64"), [sym("call"), "rt_w1s_mmap_anon", 65536n, 0n]],
      [sym("out_used"), sym("i64"), 0n],
      [sym("out_cap"), sym("i64"), 65536n],
      [sym("err_buf"), sym("i64"), [sym("call"), "rt_w1s_mmap_anon", 65536n, 0n]],
      [sym("err_used"), sym("i64"), 0n],
      [sym("err_cap"), sym("i64"), 65536n],
      [sym("grow_rc"), sym("i64"), 0n],
      [sym("pfd"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 24n]]],
      [sym("wst"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8n]]]
    ],
    [
      sym("if"),
      [sym(">"), sym("sin_len"), 0n],
      [
        sym("progn"),
        [sym("sys-void"), sym("fcntl"), sym("in_wr"), 4n, 2048n],
        [sym("set!"), sym("in_open"), 1n]
      ],
      [sym("sys-void"), sym("close"), sym("in_wr")]
    ],
    [
      sym("if"),
      [sym("or"), [sym("<="), sym("out_buf"), 0n], [sym("<="), sym("err_buf"), 0n]],
      [sym("set!"), sym("grow_rc"), -1n],
      xaAirRtW1sRtBSysExecPollLoopForm()
    ],
    [sym("if"), [sym("!="), sym("in_open"), 0n], [sym("sys-void"), sym("close"), sym("in_wr")]],
    [sym("if"), [sym("!="), sym("out_open"), 0n], [sym("sys-void"), sym("close"), sym("out_rd")]],
    [sym("if"), [sym("!="), sym("err_open"), 0n], [sym("sys-void"), sym("close"), sym("err_rd")]],
    [
      sym("if"),
      [sym("<"), sym("grow_rc"), 0n],
      [
        sym("progn"),
        [sym("sys-void"), sym("kill"), sym("pid"), 9n],
        [
          sym("while"),
          [sym("=="), [sym("sys"), sym("wait4"), sym("pid"), sym("wst"), 0n, 0n], -4n],
          [sym("set!"), sym("grow_rc"), sym("grow_rc")]
        ],
        [
          sym("if"),
          [sym(">"), sym("out_buf"), 0n],
          [sym("sys-void"), sym("munmap"), sym("out_buf"), sym("out_cap")]
        ],
        [
          sym("if"),
          [sym(">"), sym("err_buf"), 0n],
          [sym("sys-void"), sym("munmap"), sym("err_buf"), sym("err_cap")]
        ],
        [
          sym("if"),
          [sym("=="), sym("grow_rc"), -2n],
          [sym("call-void"), "rt_w1s_fatal_sb_mem"],
          [sym("call-void"), "rt_w1s_io_err"]
        ],
        [sym("ret"), [null]]
      ]
    ],
    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("wst")], 0n, 0n],
    [
      sym("while"),
      [sym("=="), [sym("sys"), sym("wait4"), sym("pid"), sym("wst"), 0n, 0n], -4n],
      [sym("set!"), sym("pid"), sym("pid")]
    ],
    xaAirRtW1sRtBSysExecResultForm()
  ];
}

/** `rt_b_sys_exec` poll-pump form: drains stdin into `in_wr`, reads stdout/stderr through `rt_w1s_grow_buf`-backed buffers until all three fds are closed, and records a negative `grow_rc` on allocator failure. */
// local
function xaAirRtW1sRtBSysExecPollLoopForm(): unknown {
  return [
    sym("while"),
    [sym("!="), [sym("or"), sym("out_open"), sym("err_open"), sym("in_open")], 0n],
    [
      sym("store"),
      sym("i32"),
      [sym("i64->ptr"), sym("pfd")],
      0n,
      [sym("trunc"), sym("i32"), [sym("if"), [sym("!="), sym("out_open"), 0n], sym("out_rd"), -1n]]
    ],
    [
      sym("store"),
      sym("i16"),
      [sym("i64->ptr"), sym("pfd")],
      4n,
      [sym("trunc"), sym("i16"), [sym("if"), [sym("!="), sym("out_open"), 0n], 1n, 0n]]
    ],
    [sym("store"), sym("i16"), [sym("i64->ptr"), sym("pfd")], 6n, [sym("trunc"), sym("i16"), 0n]],
    [
      sym("store"),
      sym("i32"),
      [sym("i64->ptr"), sym("pfd")],
      8n,
      [sym("trunc"), sym("i32"), [sym("if"), [sym("!="), sym("err_open"), 0n], sym("err_rd"), -1n]]
    ],
    [
      sym("store"),
      sym("i16"),
      [sym("i64->ptr"), sym("pfd")],
      12n,
      [sym("trunc"), sym("i16"), [sym("if"), [sym("!="), sym("err_open"), 0n], 1n, 0n]]
    ],
    [sym("store"), sym("i16"), [sym("i64->ptr"), sym("pfd")], 14n, [sym("trunc"), sym("i16"), 0n]],
    [
      sym("store"),
      sym("i32"),
      [sym("i64->ptr"), sym("pfd")],
      16n,
      [sym("trunc"), sym("i32"), [sym("if"), [sym("!="), sym("in_open"), 0n], sym("in_wr"), -1n]]
    ],
    [
      sym("store"),
      sym("i16"),
      [sym("i64->ptr"), sym("pfd")],
      20n,
      [sym("trunc"), sym("i16"), [sym("if"), [sym("!="), sym("in_open"), 0n], 4n, 0n]]
    ],
    [sym("store"), sym("i16"), [sym("i64->ptr"), sym("pfd")], 22n, [sym("trunc"), sym("i16"), 0n]],
    [
      sym("let"),
      [[sym("prc"), sym("i64"), [sym("sys"), sym("ppoll"), sym("pfd"), 3n, 0n, 0n, 8n]]],
      [sym("if"), [sym("=="), sym("prc"), -4n], [sym("continue")]],
      [sym("if"), [sym("<"), sym("prc"), 0n], [sym("break")]],
      [
        sym("if"),
        [
          sym("and"),
          [sym("!="), sym("in_open"), 0n],
          [
            sym("!="),
            [
              sym("and"),
              [sym("zext"), sym("i64"), [sym("load"), sym("i16"), [sym("i64->ptr"), sym("pfd")], 22n]],
              65535n
            ],
            0n
          ]
        ],
        [
          sym("let"),
          [[sym("rem_in"), sym("i64"), [sym("-"), sym("sin_len"), sym("sin_off")]]],
          [
            sym("if"),
            [sym("<="), sym("rem_in"), 0n],
            [sym("progn"), [sym("sys-void"), sym("close"), sym("in_wr")], [sym("set!"), sym("in_open"), 0n]],
            [
              sym("let"),
              [
                [
                  sym("wrc"),
                  sym("i64"),
                  [
                    sym("sys"),
                    sym("write"),
                    sym("in_wr"),
                    [sym("+"), [sym("-"), [sym("val->i64"), sym("stdin_str")], 2n], 16n, sym("sin_off")],
                    sym("rem_in")
                  ]
                ]
              ],
              [
                sym("if"),
                [sym("and"), [sym("!="), sym("wrc"), -4n], [sym("!="), sym("wrc"), -11n]],
                [
                  sym("if"),
                  [sym("<="), sym("wrc"), 0n],
                  [sym("progn"), [sym("sys-void"), sym("close"), sym("in_wr")], [sym("set!"), sym("in_open"), 0n]],
                  [
                    sym("progn"),
                    [sym("set!"), sym("sin_off"), [sym("+"), sym("sin_off"), sym("wrc")]],
                    [
                      sym("if"),
                      [sym("u>="), sym("sin_off"), sym("sin_len")],
                      [sym("progn"), [sym("sys-void"), sym("close"), sym("in_wr")], [sym("set!"), sym("in_open"), 0n]]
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
        [
          sym("and"),
          [sym("!="), sym("out_open"), 0n],
          [
            sym("!="),
            [
              sym("and"),
              [sym("zext"), sym("i64"), [sym("load"), sym("i16"), [sym("i64->ptr"), sym("pfd")], 6n]],
              65535n
            ],
            0n
          ]
        ],
        [
          sym("progn"),
          [
            sym("if"),
            [sym("u>"), [sym("+"), sym("out_used"), 4096n], sym("out_cap")],
            [
              sym("let"),
              [
                [
                  sym("nb"),
                  sym("i64"),
                  [sym("call"), "rt_w1s_grow_buf", sym("out_buf"), sym("out_used"), sym("out_cap"), sym("err_cap")]
                ]
              ],
              [
                sym("if"),
                [sym("<="), sym("nb"), 0n],
                [sym("progn"), [sym("set!"), sym("grow_rc"), sym("nb")], [sym("break")]]
              ],
              [sym("set!"), sym("out_buf"), sym("nb")],
              [sym("set!"), sym("out_cap"), [sym("shl"), sym("out_cap"), 1n]]
            ]
          ],
          [
            sym("let"),
            [
              [
                sym("rrc"),
                sym("i64"),
                [sym("sys"), sym("read"), sym("out_rd"), [sym("+"), sym("out_buf"), sym("out_used")], 4096n]
              ]
            ],
            [
              sym("if"),
              [sym("!="), sym("rrc"), -4n],
              [
                sym("if"),
                [sym("<="), sym("rrc"), 0n],
                [sym("progn"), [sym("sys-void"), sym("close"), sym("out_rd")], [sym("set!"), sym("out_open"), 0n]],
                [sym("set!"), sym("out_used"), [sym("+"), sym("out_used"), sym("rrc")]]
              ]
            ]
          ]
        ]
      ],
      [
        sym("if"),
        [
          sym("and"),
          [sym("!="), sym("err_open"), 0n],
          [
            sym("!="),
            [
              sym("and"),
              [sym("zext"), sym("i64"), [sym("load"), sym("i16"), [sym("i64->ptr"), sym("pfd")], 14n]],
              65535n
            ],
            0n
          ]
        ],
        [
          sym("progn"),
          [
            sym("if"),
            [sym("u>"), [sym("+"), sym("err_used"), 4096n], sym("err_cap")],
            [
              sym("let"),
              [
                [
                  sym("nb"),
                  sym("i64"),
                  [sym("call"), "rt_w1s_grow_buf", sym("err_buf"), sym("err_used"), sym("err_cap"), sym("out_cap")]
                ]
              ],
              [
                sym("if"),
                [sym("<="), sym("nb"), 0n],
                [sym("progn"), [sym("set!"), sym("grow_rc"), sym("nb")], [sym("break")]]
              ],
              [sym("set!"), sym("err_buf"), sym("nb")],
              [sym("set!"), sym("err_cap"), [sym("shl"), sym("err_cap"), 1n]]
            ]
          ],
          [
            sym("let"),
            [
              [
                sym("rrc"),
                sym("i64"),
                [sym("sys"), sym("read"), sym("err_rd"), [sym("+"), sym("err_buf"), sym("err_used")], 4096n]
              ]
            ],
            [
              sym("if"),
              [sym("!="), sym("rrc"), -4n],
              [
                sym("if"),
                [sym("<="), sym("rrc"), 0n],
                [sym("progn"), [sym("sys-void"), sym("close"), sym("err_rd")], [sym("set!"), sym("err_open"), 0n]],
                [sym("set!"), sym("err_used"), [sym("+"), sym("err_used"), sym("rrc")]]
              ]
            ]
          ]
        ]
      ]
    ]
  ];
}

/** `rt_b_sys_exec` result form: decodes the wait4 status into (status, sig, code), enforces output-size/sandbox caps, publishes the mmapped out/err buffers to the tc GC slots, and tail-cons-returns `(code out_s err_s)`. */
// local
function xaAirRtW1sRtBSysExecResultForm(): unknown {
  return [
    sym("let*"),
    [
      [
        sym("status"),
        sym("i64"),
        [
          sym("and"),
          [sym("sext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("wst")], 0n]],
          65535n
        ]
      ],
      [sym("sig"), sym("i64"), [sym("and"), sym("status"), 127n]],
      [
        sym("code"),
        sym("i64"),
        [
          sym("if"),
          [sym("=="), sym("sig"), 0n],
          [sym("and"), [sym("shr"), sym("status"), 8n], 255n],
          [sym("-"), 0n, sym("sig")]
        ]
      ]
    ],
    [
      sym("if"),
      [sym("or"), [sym("u>"), sym("out_used"), 536870880n], [sym("u>"), sym("err_used"), 536870880n]],
      [
        sym("progn"),
        [
          sym("if"),
          [sym(">"), sym("out_buf"), 0n],
          [sym("sys-void"), sym("munmap"), sym("out_buf"), sym("out_cap")]
        ],
        [
          sym("if"),
          [sym(">"), sym("err_buf"), 0n],
          [sym("sys-void"), sym("munmap"), sym("err_buf"), sym("err_cap")]
        ],
        [sym("call-void"), "rt_prim_oob"],
        [sym("ret"), [null]]
      ]
    ],
    [
      sym("if"),
      [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
      [
        sym("let*"),
        [
          [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
          [sym("need"), sym("i64"), [sym("+"), sym("out_used"), sym("err_used"), 256n]],
          [
            sym("used_sb"),
            sym("i64"),
            [
              sym("-"),
              [sym("hp-get")],
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 408n]], 0n]
            ]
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
            [sym("u>"), sym("used_sb"), sym("mlft")],
            [sym("u>"), sym("need"), [sym("-"), sym("mlft"), sym("used_sb")]]
          ],
          [
            sym("progn"),
            [
              sym("if"),
              [sym(">"), sym("out_buf"), 0n],
              [sym("sys-void"), sym("munmap"), sym("out_buf"), sym("out_cap")]
            ],
            [
              sym("if"),
              [sym(">"), sym("err_buf"), 0n],
              [sym("sys-void"), sym("munmap"), sym("err_buf"), sym("err_cap")]
            ],
            [sym("call-void"), "rt_w1s_fatal_sb_mem"],
            [sym("ret"), [null]]
          ]
        ]
      ]
    ],
    [
      sym("let"),
      [[sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]]],
      [
        sym("if"),
        [sym("and"), [sym("=="), sym("err_used"), 0n], [sym(">"), sym("err_buf"), 0n]],
        [
          sym("progn"),
          [sym("sys-void"), sym("munmap"), sym("err_buf"), sym("err_cap")],
          [sym("set!"), sym("err_buf"), 0n]
        ]
      ],
      [
        sym("if"),
        [sym(">"), sym("out_buf"), 0n],
        [
          sym("progn"),
          [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 88n]], 0n, sym("out_buf")],
          [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 312n]], 0n, sym("out_cap")]
        ]
      ],
      [
        sym("if"),
        [sym(">"), sym("err_buf"), 0n],
        [
          sym("progn"),
          [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 65504n]], 0n, sym("err_buf")],
          [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 65512n]], 0n, sym("err_cap")]
        ]
      ],
      [
        sym("let"),
        [[sym("out_s"), sym("val"), [sym("call"), "rt_w1s_str_from_buf", sym("out_buf"), sym("out_used")]]],
        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 88n]], 0n, 0n],
        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 312n]], 0n, 0n],
        [
          sym("if"),
          [sym(">"), sym("out_buf"), 0n],
          [sym("sys-void"), sym("munmap"), sym("out_buf"), sym("out_cap")]
        ],
        [
          sym("let"),
          [
            [
              sym("err_s"),
              sym("val"),
              [
                sym("if"),
                [sym("=="), sym("err_used"), 0n],
                [sym("data"), "rt_d_empty"],
                [sym("call"), "rt_w1s_str_from_buf", sym("err_buf"), sym("err_used")]
              ]
            ]
          ],
          [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 65504n]], 0n, 0n],
          [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 65512n]], 0n, 0n],
          [
            sym("if"),
            [sym(">"), sym("err_buf"), 0n],
            [sym("sys-void"), sym("munmap"), sym("err_buf"), sym("err_cap")]
          ],
          [
            sym("let*"),
            [
              [sym("l1"), sym("val"), [sym("call"), "rt_b_cons", sym("err_s"), [null]]],
              [sym("l2"), sym("val"), [sym("call"), "rt_b_cons", sym("out_s"), sym("l1")]]
            ],
            [sym("tailcall"), "rt_b_cons", [sym("fix-word"), [sym("shl"), sym("code"), 3n]], sym("l2")]
          ]
        ]
      ]
    ]
  ];
}

/** Rebuilds the oversized `rt_b_sys_exec` routine form from its inline head and 2 same-shard body pieces; the result is `equal` to the original. */
// local
function xaAirRtW1sRtBSysExecForm(): unknown {
  return append(
    [
      sym("routine"),
      "rt_b_sys_exec",
      [[sym("argv"), sym("val")], [sym("stdin_str"), sym("val")]],
      sym("->"),
      [sym("val")]
    ],
    xaAirRtW1sRtBSysExecPiece1(),
    xaAirRtW1sRtBSysExecPiece2()
  );
}

/** Part 1 of the xa-air-rt-w1s-os-io-routines Alien-S routine bundle: 10 routines. */
// local
function xaAirRtW1sOsIoRoutinesPart01(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1s_io_err",
      null,
      sym("->"),
      null,
      [sym("attrs"), sym("noguard"), sym("noreturn")],
      [sym("tailcall"), "rt_fatal_str", [sym("data"), "rt_d_w1s_io"]]
    ],
    [
      sym("routine"),
      "rt_w1s_chk_cap",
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
    ],
    [
      sym("routine"),
      "rt_w1s_sb_tick",
      null,
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [sym("tailcall"), "rt_sandbox_tick"]
    ],
    [
      sym("routine"),
      "rt_w1s_str_check_no_nul",
      [[sym("s"), sym("val")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("w"), sym("i64"), [sym("val->i64"), sym("s")]]],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("w"), 7n], 2n],
          [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret")]]
        ],
        [
          sym("let*"),
          [
            [sym("obj"), sym("i64"), [sym("-"), sym("w"), 2n]],
            [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj")], 8n]],
            [sym("base"), sym("i64"), [sym("+"), sym("obj"), 16n]],
            [sym("i"), sym("i64"), 0n]
          ],
          [
            sym("while"),
            [sym("<="), [sym("+"), sym("i"), 8n], sym("slen")],
            [
              sym("let"),
              [
                [
                  sym("q"),
                  sym("i64"),
                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("base"), sym("i")]], 0n]
                ]
              ],
              [
                sym("if"),
                [
                  sym("!="),
                  [
                    sym("and"),
                    [sym("and"), [sym("-"), sym("q"), 72340172838076673n], [sym("xor"), sym("q"), -1n]],
                    -9187201950435737472n
                  ],
                  0n
                ],
                [sym("progn"), [sym("call-void"), "rt_w1s_io_err"], [sym("ret")]]
              ]
            ],
            [sym("set!"), sym("i"), [sym("+"), sym("i"), 8n]]
          ],
          [
            sym("while"),
            [sym("<"), sym("i"), sym("slen")],
            [
              sym("if"),
              [
                sym("=="),
                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("base")], sym("i")]],
                0n
              ],
              [sym("progn"), [sym("call-void"), "rt_w1s_io_err"], [sym("ret")]]
            ],
            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1s_file_str_storage",
      [[sym("sz"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("tailcall"), "rt_w1s_pfree_large_alloc", sym("sz")]
    ],
    [
      sym("routine"),
      "rt_w1s_str_alloc_large",
      [[sym("nbytes"), sym("i64")], [sym("file_snapshot"), sym("i64")]],
      sym("->"),
      [sym("val")],
      [
        sym("if"),
        [sym("or"), [sym("<"), sym("nbytes"), 0n], [sym("u>"), sym("nbytes"), 536870888n]],
        [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [null]]]
      ],
      [sym("if"), [sym("=="), sym("nbytes"), 0n], [sym("ret"), [sym("data"), "rt_d_empty"]]],
      [
        sym("let*"),
        [
          [sym("totb"), sym("i64"), [sym("and"), [sym("+"), sym("nbytes"), 24n], -8n]],
          [
            sym("p"),
            sym("i64"),
            [
              sym("if"),
              [sym("!="), sym("file_snapshot"), 0n],
              [sym("call"), "rt_w1s_file_str_storage", sym("totb")],
              [sym("call"), "rt_alloc", sym("totb")]
            ]
          ],
          [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("p")]]
        ],
        [sym("store"), sym("i64"), sym("pp"), 0n, [sym("or"), [sym("shl"), sym("totb"), 8n], 16n]],
        [sym("store"), sym("i64"), sym("pp"), 8n, sym("nbytes")],
        [sym("store"), sym("i8"), sym("pp"), [sym("+"), 16n, sym("nbytes")], [sym("trunc"), sym("i8"), 0n]],
        [sym("ret"), [sym("i64->val"), [sym("or"), sym("p"), 2n]]]
      ]
    ],
    [
      sym("routine"),
      "rt_w1s_str_from_buf",
      [[sym("buf"), sym("i64")], [sym("n"), sym("i64")]],
      sym("->"),
      [sym("val")],
      [sym("if"), [sym("<="), sym("n"), 0n], [sym("ret"), [sym("data"), "rt_d_empty"]]],
      [
        sym("let"),
        [
          [
            sym("out"),
            sym("val"),
            [
              sym("if"),
              [sym("u>"), sym("n"), 67108864n],
              [sym("call"), "rt_w1s_str_alloc_large", sym("n"), 0n],
              [sym("call"), "rt_str_alloc", sym("n")]
            ]
          ]
        ],
        [
          sym("memcpy"),
          [sym("i64->ptr"), [sym("+"), [sym("-"), [sym("val->i64"), sym("out")], 2n], 16n]],
          [sym("i64->ptr"), sym("buf")],
          sym("n")
        ],
        [sym("ret"), sym("out")]
      ]
    ],
    [
      sym("routine"),
      "rt_w1s_str_from_cstr",
      [[sym("p"), sym("i64")]],
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [[sym("n"), sym("i64"), 0n]],
        [
          sym("while"),
          [
            sym("!="),
            [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("p")], sym("n")]],
            0n
          ],
          [sym("set!"), sym("n"), [sym("+"), sym("n"), 1n]]
        ],
        [sym("tailcall"), "rt_w1s_str_from_buf", sym("p"), sym("n")]
      ]
    ],
    [
      sym("routine"),
      "rt_w1s_write_all_chk",
      [[sym("fd"), sym("i64")], [sym("buf"), sym("i64")], [sym("n"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("off"), sym("i64"), 0n]],
        [
          sym("while"),
          [sym("<"), sym("off"), sym("n")],
          [
            sym("let"),
            [
              [
                sym("rc"),
                sym("i64"),
                [
                  sym("sys"),
                  sym("write"),
                  sym("fd"),
                  [sym("+"), sym("buf"), sym("off")],
                  [sym("-"), sym("n"), sym("off")]
                ]
              ]
            ],
            [sym("if"), [sym("=="), sym("rc"), -4n], [sym("continue")]],
            [sym("if"), [sym("<="), sym("rc"), 0n], [sym("ret"), -1n]],
            [sym("set!"), sym("off"), [sym("+"), sym("off"), sym("rc")]]
          ]
        ],
        [sym("ret"), 0n]
      ]
    ],
    [
      sym("routine"),
      "rt_w1s_out_oflags",
      [[sym("sb"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("if"), [sym("=="), sym("sb"), 2n], [sym("ret"), 526913n]],
      [
        sym("impl"),
        [sym("linux-kernel"), [sym("ret"), 524353n]],
        [sym("portable"), [sym("ret"), 524865n]]
      ]
    ]
  ];
}

/** Part 2 of the xa-air-rt-w1s-os-io-routines Alien-S routine bundle: 4 routines. */
// local
function xaAirRtW1sOsIoRoutinesPart02(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1s_trunc_tail",
      [[sym("fd"), sym("i64")], [sym("n"), sym("i64")], [sym("wrc"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [
          sym("linux-kernel"),
          [
            sym("if"),
            [sym("!="), sym("wrc"), 0n],
            [
              sym("let"),
              [[sym("zrc"), sym("i64"), -4n]],
              [
                sym("while"),
                [sym("=="), sym("zrc"), -4n],
                [sym("set!"), sym("zrc"), [sym("sys"), sym("ftruncate"), sym("fd"), 0n]]
              ],
              [sym("ret"), sym("wrc")]
            ]
          ],
          [
            sym("let"),
            [[sym("rc"), sym("i64"), -4n]],
            [
              sym("while"),
              [sym("=="), sym("rc"), -4n],
              [sym("set!"), sym("rc"), [sym("sys"), sym("ftruncate"), sym("fd"), sym("n")]]
            ],
            [sym("if"), [sym("=="), sym("rc"), 0n], [sym("ret"), 0n]]
          ],
          [
            sym("let*"),
            [
              [sym("st"), sym("ptr"), [sym("alloca"), 48n]],
              [sym("src"), sym("i64"), [sym("call"), "rt_w1s_stat_fd", sym("fd"), sym("st")]]
            ],
            [
              sym("if"),
              [
                sym("and"),
                [sym(">="), sym("src"), 0n],
                [sym("!="), [sym("and"), [sym("load"), sym("i64"), sym("st"), 0n], 61440n], 32768n]
              ],
              [sym("ret"), 0n]
            ],
            [sym("ret"), -1n]
          ]
        ],
        [sym("portable"), [sym("ret"), sym("wrc")]]
      ]
    ],
    [
      sym("routine"),
      "rt_w1s_mmap_anon",
      [[sym("nbytes"), sym("i64")], [sym("noreserve"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("flags"), sym("i64"), [sym("if"), [sym("!="), sym("noreserve"), 0n], 16418n, 34n]],
          [sym("m"), sym("i64"), [sym("sys"), sym("mmap"), 0n, sym("nbytes"), 3n, sym("flags"), -1n, 0n]]
        ],
        [
          sym("if"),
          [sym("or"), [sym("<="), sym("m"), 0n], [sym("u>"), sym("m"), -4096n]],
          [sym("ret"), -1n]
        ],
        [sym("ret"), sym("m")]
      ]
    ],
    [
      sym("routine"),
      "rt_w1s_grow_buf",
      [
        [sym("old_p"), sym("i64")],
        [sym("used"), sym("i64")],
        [sym("cap"), sym("i64")],
        [sym("other_cap"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("ncap"), sym("i64"), [sym("shl"), sym("cap"), 1n]]],
        [sym("if"), [sym("<="), sym("ncap"), 0n], [sym("ret"), -1n]],
        [
          sym("if"),
          [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
          [
            sym("let*"),
            [
              [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
              [
                sym("used_sb"),
                sym("i64"),
                [
                  sym("-"),
                  [sym("hp-get")],
                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 408n]], 0n]
                ]
              ],
              [
                sym("mlft"),
                sym("i64"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 336n]], 0n]
              ]
            ],
            [sym("if"), [sym("u>"), sym("used_sb"), sym("mlft")], [sym("ret"), -2n]],
            [
              sym("let"),
              [[sym("rem"), sym("i64"), [sym("-"), sym("mlft"), sym("used_sb")]]],
              [
                sym("if"),
                [
                  sym("or"),
                  [sym("u>"), sym("ncap"), sym("rem")],
                  [sym("u>"), sym("other_cap"), sym("rem")],
                  [sym("u>"), [sym("+"), sym("ncap"), sym("other_cap")], sym("rem")]
                ],
                [sym("ret"), -2n]
              ]
            ]
          ]
        ],
        [
          sym("let"),
          [[sym("nbuf"), sym("i64"), [sym("call"), "rt_w1s_mmap_anon", sym("ncap"), 0n]]],
          [sym("if"), [sym("<="), sym("nbuf"), 0n], [sym("ret"), -1n]],
          [
            sym("if"),
            [sym(">"), sym("used"), 0n],
            [sym("memcpy"), [sym("i64->ptr"), sym("nbuf")], [sym("i64->ptr"), sym("old_p")], sym("used")]
          ],
          [sym("sys-void"), sym("munmap"), sym("old_p"), sym("cap")],
          [sym("ret"), sym("nbuf")]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1s_read_stream",
      [[sym("fd"), sym("i64")]],
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [
          [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
          [sym("sbuf"), sym("ptr"), [sym("alloca"), 4096n]],
          [sym("off"), sym("i64"), 0n]
        ],
        [
          sym("store"),
          sym("i64"),
          [sym("i64->ptr"), [sym("+"), sym("tc"), 65520n]],
          0n,
          [sym("+"), sym("fd"), 1n]
        ],
        [
          sym("let"),
          [[sym("sb_i"), sym("i64"), [sym("ptr->i64"), sym("sbuf")]]],
          [
            sym("while"),
            [sym("<"), sym("off"), 4096n],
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
                    [sym("+"), sym("sb_i"), sym("off")],
                    [sym("-"), 4096n, sym("off")]
                  ]
                ]
              ],
              [sym("if"), [sym("=="), sym("rc"), -4n], [sym("continue")]],
              [
                sym("if"),
                [sym("<"), sym("rc"), 0n],
                [
                  sym("progn"),
                  [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 65520n]], 0n, 0n],
                  [sym("sys-void"), sym("close"), sym("fd")],
                  [sym("call-void"), "rt_w1s_io_err"],
                  [sym("ret"), [null]]
                ]
              ],
              [
                sym("if"),
                [sym("=="), sym("rc"), 0n],
                [
                  sym("progn"),
                  [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 65520n]], 0n, 0n],
                  [sym("sys-void"), sym("close"), sym("fd")],
                  [
                    sym("if"),
                    [sym("=="), sym("off"), 0n],
                    [sym("ret"), [sym("data"), "rt_d_empty"]],
                    [sym("ret"), [sym("call"), "rt_w1s_str_from_buf", sym("sb_i"), sym("off")]]
                  ]
                ]
              ],
              [sym("set!"), sym("off"), [sym("+"), sym("off"), sym("rc")]]
            ]
          ],
          [
            sym("let"),
            [[sym("m"), sym("i64"), [sym("call"), "rt_w1s_mmap_anon", 67112960n, 1n]]],
            [
              sym("if"),
              [sym("<="), sym("m"), 0n],
              [
                sym("progn"),
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 65520n]], 0n, 0n],
                [sym("sys-void"), sym("close"), sym("fd")],
                [sym("call-void"), "rt_w1s_io_err"],
                [sym("ret"), [null]]
              ]
            ],
            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 88n]], 0n, sym("m")],
            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 312n]], 0n, 67112960n],
            [sym("memcpy"), [sym("i64->ptr"), sym("m")], sym("sbuf"), sym("off")],
            [
              sym("while"),
              [sym("=="), 1n, 1n],
              [
                sym("let*"),
                [
                  [sym("rem"), sym("i64"), [sym("-"), 67108865n, sym("off")]],
                  [sym("chunk"), sym("i64"), [sym("if"), [sym(">"), sym("rem"), 65536n], 65536n, sym("rem")]],
                  [
                    sym("rc"),
                    sym("i64"),
                    [sym("sys"), sym("read"), sym("fd"), [sym("+"), sym("m"), sym("off")], sym("chunk")]
                  ]
                ],
                [sym("if"), [sym("=="), sym("rc"), -4n], [sym("continue")]],
                [
                  sym("if"),
                  [sym("<"), sym("rc"), 0n],
                  [
                    sym("progn"),
                    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 88n]], 0n, 0n],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 312n]], 0n, 0n],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 65520n]], 0n, 0n],
                    [sym("sys-void"), sym("munmap"), sym("m"), 67112960n],
                    [sym("sys-void"), sym("close"), sym("fd")],
                    [sym("call-void"), "rt_w1s_io_err"],
                    [sym("ret"), [null]]
                  ]
                ],
                [sym("if"), [sym("=="), sym("rc"), 0n], [sym("break")]],
                [sym("set!"), sym("off"), [sym("+"), sym("off"), sym("rc")]],
                [
                  sym("if"),
                  [sym(">"), sym("off"), 67108864n],
                  [
                    sym("progn"),
                    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 88n]], 0n, 0n],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 312n]], 0n, 0n],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 65520n]], 0n, 0n],
                    [sym("sys-void"), sym("munmap"), sym("m"), 67112960n],
                    [sym("sys-void"), sym("close"), sym("fd")],
                    [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w1s_rf_toolarge"]],
                    [sym("ret"), [null]]
                  ]
                ]
              ]
            ],
            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 65520n]], 0n, 0n],
            [sym("sys-void"), sym("close"), sym("fd")],
            [
              sym("let"),
              [[sym("s"), sym("val"), [sym("call"), "rt_w1s_str_from_buf", sym("m"), sym("off")]]],
              [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 88n]], 0n, 0n],
              [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 312n]], 0n, 0n],
              [sym("sys-void"), sym("munmap"), sym("m"), 67112960n],
              [sym("ret"), sym("s")]
            ]
          ]
        ]
      ]
    ]
  ];
}

/** Part 3 of the xa-air-rt-w1s-os-io-routines Alien-S routine bundle: 4 routines. */
// local
function xaAirRtW1sOsIoRoutinesPart03(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1s_stat_at",
      [
        [sym("dirfd"), sym("i64")],
        [sym("cpath"), sym("i64")],
        [sym("stx_flags"), sym("i64")],
        [sym("fstat_flags"), sym("i64")],
        [sym("out"), sym("ptr")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [
          sym("android"),
          [sym("tailcall"), "rt_w1s_fstatat_out", sym("dirfd"), sym("cpath"), sym("fstat_flags"), sym("out")]
        ],
        [
          sym("portable"),
          [
            sym("let*"),
            [
              [sym("buf"), sym("ptr"), [sym("alloca"), 256n]],
              [
                sym("rc"),
                sym("i64"),
                [
                  sym("sys"),
                  sym("statx"),
                  sym("dirfd"),
                  sym("cpath"),
                  sym("stx_flags"),
                  2047n,
                  [sym("ptr->i64"), sym("buf")]
                ]
              ]
            ],
            [
              sym("if"),
              [sym("=="), sym("rc"), 0n],
              [
                sym("progn"),
                [
                  sym("store"),
                  sym("i64"),
                  sym("out"),
                  0n,
                  [sym("and"), [sym("zext"), sym("i64"), [sym("load"), sym("i16"), sym("buf"), 28n]], 65535n]
                ],
                [sym("store"), sym("i64"), sym("out"), 8n, [sym("load"), sym("i64"), sym("buf"), 40n]],
                [sym("store"), sym("i64"), sym("out"), 16n, [sym("load"), sym("i64"), sym("buf"), 112n]],
                [sym("store"), sym("i64"), sym("out"), 24n, [sym("load"), sym("i64"), sym("buf"), 32n]],
                [
                  sym("store"),
                  sym("i64"),
                  sym("out"),
                  32n,
                  [
                    sym("or"),
                    [sym("shl"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("buf"), 136n]], 32n],
                    [sym("and"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("buf"), 140n]], 4294967295n]
                  ]
                ],
                [sym("ret"), 0n]
              ]
            ],
            [
              sym("if"),
              [sym("or"), [sym("=="), sym("rc"), -38n], [sym("=="), sym("rc"), -1n]],
              [sym("tailcall"), "rt_w1s_fstatat_out", sym("dirfd"), sym("cpath"), sym("fstat_flags"), sym("out")]
            ],
            [sym("ret"), sym("rc")]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1s_fstatat_out",
      [
        [sym("dirfd"), sym("i64")],
        [sym("cpath"), sym("i64")],
        [sym("fstat_flags"), sym("i64")],
        [sym("out"), sym("ptr")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("buf"), sym("ptr"), [sym("alloca"), 256n]],
          [
            sym("rc"),
            sym("i64"),
            [
              sym("sys"),
              sym("newfstatat"),
              sym("dirfd"),
              sym("cpath"),
              [sym("ptr->i64"), sym("buf")],
              sym("fstat_flags")
            ]
          ]
        ],
        [sym("if"), [sym("!="), sym("rc"), 0n], [sym("ret"), sym("rc")]],
        [
          sym("let*"),
          [
            [sym("st_dev"), sym("i64"), [sym("load"), sym("i64"), sym("buf"), 0n]],
            [
              sym("maj"),
              sym("i64"),
              [
                sym("or"),
                [sym("and"), [sym("shr"), sym("st_dev"), 8n], 4095n],
                [sym("and"), [sym("shr"), sym("st_dev"), 32n], 4294963200n]
              ]
            ],
            [
              sym("min"),
              sym("i64"),
              [
                sym("or"),
                [sym("and"), sym("st_dev"), 255n],
                [sym("and"), [sym("shr"), sym("st_dev"), 12n], 4294967040n]
              ]
            ],
            [
              sym("mode"),
              sym("i64"),
              [
                sym("if"),
                [sym("=="), [sym("arch-id")], 0n],
                [sym("and"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("buf"), 24n]], 4294967295n],
                [sym("and"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("buf"), 16n]], 4294967295n]
              ]
            ]
          ],
          [sym("store"), sym("i64"), sym("out"), 0n, sym("mode")],
          [sym("store"), sym("i64"), sym("out"), 8n, [sym("load"), sym("i64"), sym("buf"), 48n]],
          [sym("store"), sym("i64"), sym("out"), 16n, [sym("load"), sym("i64"), sym("buf"), 88n]],
          [sym("store"), sym("i64"), sym("out"), 24n, [sym("load"), sym("i64"), sym("buf"), 8n]],
          [sym("store"), sym("i64"), sym("out"), 32n, [sym("or"), [sym("shl"), sym("maj"), 32n], sym("min")]],
          [sym("ret"), 0n]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1s_stat_fd",
      [[sym("fd"), sym("i64")], [sym("out"), sym("ptr")]],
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
              [sym("ps"), sym("ptr"), [sym("alloca"), 48n]],
              [sym("rc"), sym("i64"), [sym("call"), "rt_pal_fstat", sym("fd"), [sym("ptr->i64"), sym("ps")]]]
            ],
            [sym("if"), [sym("!="), sym("rc"), 0n], [sym("ret"), sym("rc")]],
            [
              sym("store"),
              sym("i64"),
              sym("out"),
              0n,
              [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("ps"), 0n]]
            ],
            [sym("store"), sym("i64"), sym("out"), 8n, [sym("load"), sym("i64"), sym("ps"), 8n]],
            [sym("store"), sym("i64"), sym("out"), 16n, [sym("load"), sym("i64"), sym("ps"), 16n]],
            [sym("store"), sym("i64"), sym("out"), 24n, [sym("load"), sym("i64"), sym("ps"), 32n]],
            [sym("store"), sym("i64"), sym("out"), 32n, [sym("load"), sym("i64"), sym("ps"), 40n]],
            [sym("ret"), 0n]
          ]
        ],
        [
          sym("portable"),
          [
            sym("let"),
            [
              [
                sym("emp_c"),
                sym("i64"),
                [sym("+"), [sym("-"), [sym("val->i64"), [sym("data"), "rt_d_empty"]], 2n], 16n]
              ]
            ],
            [sym("tailcall"), "rt_w1s_stat_at", sym("fd"), sym("emp_c"), 4096n, 4096n, sym("out")]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1s_stat_path",
      [[sym("cpath"), sym("i64")], [sym("nofollow"), sym("i64")], [sym("out"), sym("ptr")]],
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
              [sym("ps"), sym("ptr"), [sym("alloca"), 48n]],
              [
                sym("rc"),
                sym("i64"),
                [sym("call"), "rt_pal_stat", sym("cpath"), sym("nofollow"), [sym("ptr->i64"), sym("ps")]]
              ]
            ],
            [sym("if"), [sym("!="), sym("rc"), 0n], [sym("ret"), sym("rc")]],
            [
              sym("store"),
              sym("i64"),
              sym("out"),
              0n,
              [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("ps"), 0n]]
            ],
            [sym("store"), sym("i64"), sym("out"), 8n, [sym("load"), sym("i64"), sym("ps"), 8n]],
            [sym("store"), sym("i64"), sym("out"), 16n, [sym("load"), sym("i64"), sym("ps"), 16n]],
            [sym("store"), sym("i64"), sym("out"), 24n, [sym("load"), sym("i64"), sym("ps"), 32n]],
            [sym("store"), sym("i64"), sym("out"), 32n, [sym("load"), sym("i64"), sym("ps"), 40n]],
            [sym("ret"), 0n]
          ]
        ],
        [
          sym("portable"),
          [
            sym("let"),
            [
              [sym("stx_fl"), sym("i64"), [sym("if"), [sym("!="), sym("nofollow"), 0n], 2304n, 2048n]],
              [sym("fstat_fl"), sym("i64"), [sym("if"), [sym("!="), sym("nofollow"), 0n], 256n, 0n]]
            ],
            [sym("tailcall"), "rt_w1s_stat_at", -100n, sym("cpath"), sym("stx_fl"), sym("fstat_fl"), sym("out")]
          ]
        ]
      ]
    ]
  ];
}

/** Part 4 of the xa-air-rt-w1s-os-io-routines Alien-S routine bundle: 3 routines. */
// local
function xaAirRtW1sOsIoRoutinesPart04(): unknown {
  return [
    [
      sym("routine"),
      "rt_b_read_file",
      [[sym("path"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [[sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]]],
        [
          sym("if"),
          [sym("=="), sym("sb"), 2n],
          [
            sym("if"),
            [sym("!="), [sym("and"), [sym("tc-load"), sym("caps-mask")], 2n], 2n],
            [sym("call-void"), "rt_sb_cap_err"]
          ]
        ],
        [sym("call-void"), "rt_w1s_str_check_no_nul", sym("path")],
        [
          sym("let*"),
          [
            [sym("oflags"), sym("i64"), [sym("+"), 524288n, [sym("if"), [sym("=="), sym("sb"), 2n], 2048n, 0n]]],
            [
              sym("fd"),
              sym("i64"),
              [
                sym("sys"),
                sym("openat"),
                -100n,
                [sym("+"), [sym("-"), [sym("val->i64"), sym("path")], 2n], 16n],
                sym("oflags"),
                0n
              ]
            ]
          ],
          [
            sym("if"),
            [sym("<"), sym("fd"), 0n],
            [sym("progn"), [sym("call-void"), "rt_w1s_io_err"], [sym("ret"), [null]]]
          ],
          [
            sym("let*"),
            [
              [sym("st"), sym("ptr"), [sym("alloca"), 48n]],
              [sym("src"), sym("i64"), [sym("call"), "rt_w1s_stat_fd", sym("fd"), sym("st")]],
              [
                sym("mode"),
                sym("i64"),
                [sym("if"), [sym("<"), sym("src"), 0n], 0n, [sym("load"), sym("i64"), sym("st"), 0n]]
              ],
              [
                sym("fsize"),
                sym("i64"),
                [sym("if"), [sym("<"), sym("src"), 0n], 0n, [sym("load"), sym("i64"), sym("st"), 8n]]
              ]
            ],
            [
              sym("if"),
              [sym("or"), [sym("<"), sym("src"), 0n], [sym("=="), [sym("and"), sym("mode"), 61440n], 16384n]],
              [
                sym("progn"),
                [sym("sys-void"), sym("close"), sym("fd")],
                [sym("call-void"), "rt_w1s_io_err"],
                [sym("ret"), [null]]
              ]
            ],
            [
              sym("if"),
              [sym("!="), [sym("and"), sym("mode"), 61440n], 32768n],
              [
                sym("progn"),
                [
                  sym("if"),
                  [sym("=="), sym("sb"), 2n],
                  [
                    sym("progn"),
                    [sym("sys-void"), sym("close"), sym("fd")],
                    [sym("call-void"), "rt_w1s_io_err"],
                    [sym("ret"), [null]]
                  ]
                ],
                [sym("tailcall"), "rt_w1s_read_stream", sym("fd")]
              ]
            ],
            [
              sym("if"),
              [sym("=="), sym("fsize"), 0n],
              [
                sym("progn"),
                [
                  sym("if"),
                  [sym("=="), sym("sb"), 2n],
                  [
                    sym("progn"),
                    [sym("sys-void"), sym("close"), sym("fd")],
                    [sym("ret"), [sym("data"), "rt_d_empty"]]
                  ]
                ],
                [sym("tailcall"), "rt_w1s_read_stream", sym("fd")]
              ]
            ],
            [
              sym("if"),
              [sym("u>"), sym("fsize"), 268435456n],
              [
                sym("progn"),
                [sym("sys-void"), sym("close"), sym("fd")],
                [sym("call-void"), "rt_w1s_io_err"],
                [sym("ret"), [null]]
              ]
            ],
            [
              sym("if"),
              [sym("=="), sym("sb"), 2n],
              [
                sym("let*"),
                [
                  [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
                  [sym("totb"), sym("i64"), [sym("and"), [sym("+"), sym("fsize"), 24n], -8n]],
                  [
                    sym("used_sb"),
                    sym("i64"),
                    [
                      sym("-"),
                      [sym("hp-get")],
                      [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 408n]], 0n]
                    ]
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
                    [sym("u>"), sym("used_sb"), sym("mlft")],
                    [sym("u>"), sym("totb"), [sym("-"), sym("mlft"), sym("used_sb")]]
                  ],
                  [
                    sym("progn"),
                    [sym("sys-void"), sym("close"), sym("fd")],
                    [sym("call-void"), "rt_w1s_fatal_sb_mem"],
                    [sym("ret"), [null]]
                  ]
                ]
              ]
            ],
            [
              sym("let"),
              [[sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]]],
              [
                sym("store"),
                sym("i64"),
                [sym("i64->ptr"), [sym("+"), sym("tc"), 65520n]],
                0n,
                [sym("+"), sym("fd"), 1n]
              ],
              [
                sym("let"),
                [
                  [sym("out"), sym("val"), [sym("call"), "rt_w1s_str_alloc_large", sym("fsize"), 1n]],
                  [sym("off"), sym("i64"), 0n]
                ],
                [
                  sym("while"),
                  [sym("<"), sym("off"), sym("fsize")],
                  [
                    sym("let*"),
                    [
                      [sym("buf"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("out")], 2n], 16n, sym("off")]],
                      [
                        sym("rc"),
                        sym("i64"),
                        [sym("sys"), sym("read"), sym("fd"), sym("buf"), [sym("-"), sym("fsize"), sym("off")]]
                      ]
                    ],
                    [sym("if"), [sym("=="), sym("rc"), -4n], [sym("continue")]],
                    [
                      sym("if"),
                      [sym("<"), sym("rc"), 0n],
                      [
                        sym("progn"),
                        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 65520n]], 0n, 0n],
                        [sym("sys-void"), sym("close"), sym("fd")],
                        [sym("call-void"), "rt_w1s_io_err"],
                        [sym("ret"), [null]]
                      ]
                    ],
                    [sym("if"), [sym("=="), sym("rc"), 0n], [sym("break")]],
                    [sym("set!"), sym("off"), [sym("+"), sym("off"), sym("rc")]]
                  ]
                ],
                [
                  sym("if"),
                  [sym("!="), sym("off"), sym("fsize")],
                  [
                    sym("let"),
                    [[sym("oo"), sym("i64"), [sym("-"), [sym("val->i64"), sym("out")], 2n]]],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("oo")], 8n, sym("off")],
                    [
                      sym("store"),
                      sym("i8"),
                      [sym("i64->ptr"), [sym("+"), sym("oo"), 16n]],
                      sym("off"),
                      [sym("trunc"), sym("i8"), 0n]
                    ]
                  ]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 65520n]], 0n, 0n],
                [sym("sys-void"), sym("close"), sym("fd")],
                [sym("ret"), sym("out")]
              ]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_b_write_file",
      [[sym("path"), sym("val")], [sym("content"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("call-void"), "rt_w1s_chk_cap", 4n],
      [
        sym("if"),
        [sym("!="), [sym("and"), [sym("val->i64"), sym("path")], 7n], 2n],
        [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [null]]]
      ],
      [
        sym("if"),
        [sym("!="), [sym("and"), [sym("val->i64"), sym("content")], 7n], 2n],
        [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [null]]]
      ],
      [sym("call-void"), "rt_w1s_str_check_no_nul", sym("path")],
      [
        sym("let*"),
        [
          [sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]],
          [sym("oflags"), sym("i64"), [sym("+"), 524865n, [sym("if"), [sym("=="), sym("sb"), 2n], 2048n, 0n]]],
          [
            sym("fd"),
            sym("i64"),
            [
              sym("sys"),
              sym("openat"),
              -100n,
              [sym("+"), [sym("-"), [sym("val->i64"), sym("path")], 2n], 16n],
              sym("oflags"),
              420n
            ]
          ]
        ],
        [
          sym("if"),
          [sym("<"), sym("fd"), 0n],
          [sym("progn"), [sym("call-void"), "rt_w1s_io_err"], [sym("ret"), [null]]]
        ],
        [
          sym("if"),
          [sym("=="), sym("sb"), 2n],
          [
            sym("let*"),
            [
              [sym("st"), sym("ptr"), [sym("alloca"), 48n]],
              [sym("src"), sym("i64"), [sym("call"), "rt_w1s_stat_fd", sym("fd"), sym("st")]],
              [
                sym("mode"),
                sym("i64"),
                [sym("if"), [sym("<"), sym("src"), 0n], 0n, [sym("load"), sym("i64"), sym("st"), 0n]]
              ]
            ],
            [
              sym("if"),
              [sym("or"), [sym("<"), sym("src"), 0n], [sym("!="), [sym("and"), sym("mode"), 61440n], 32768n]],
              [
                sym("progn"),
                [sym("sys-void"), sym("close"), sym("fd")],
                [sym("call-void"), "rt_w1s_io_err"],
                [sym("ret"), [null]]
              ]
            ]
          ]
        ],
        [
          sym("let*"),
          [
            [sym("co"), sym("i64"), [sym("-"), [sym("val->i64"), sym("content")], 2n]],
            [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("co")], 8n]],
            [
              sym("wrc"),
              sym("i64"),
              [sym("call"), "rt_w1s_write_all_chk", sym("fd"), [sym("+"), sym("co"), 16n], sym("slen")]
            ]
          ],
          [sym("sys-void"), sym("close"), sym("fd")],
          [
            sym("if"),
            [sym("<"), sym("wrc"), 0n],
            [sym("progn"), [sym("call-void"), "rt_w1s_io_err"], [sym("ret"), [null]]]
          ],
          [sym("ret"), [sym("true")]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_b_append_file",
      [[sym("path"), sym("val")], [sym("content"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("call-void"), "rt_w1s_chk_cap", 4n],
      [
        sym("if"),
        [sym("!="), [sym("and"), [sym("val->i64"), sym("path")], 7n], 2n],
        [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [null]]]
      ],
      [
        sym("if"),
        [sym("!="), [sym("and"), [sym("val->i64"), sym("content")], 7n], 2n],
        [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [null]]]
      ],
      [sym("call-void"), "rt_w1s_str_check_no_nul", sym("path")],
      [
        sym("let*"),
        [
          [sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]],
          [sym("base_flags"), sym("i64"), [sym("if"), [sym("=="), [sym("arch-id")], 0n], 656449n, 558145n]],
          [
            sym("oflags"),
            sym("i64"),
            [sym("+"), sym("base_flags"), [sym("if"), [sym("=="), sym("sb"), 2n], 2048n, 0n]]
          ],
          [
            sym("fd"),
            sym("i64"),
            [
              sym("sys"),
              sym("openat"),
              -100n,
              [sym("+"), [sym("-"), [sym("val->i64"), sym("path")], 2n], 16n],
              sym("oflags"),
              420n
            ]
          ]
        ],
        [
          sym("if"),
          [sym("<"), sym("fd"), 0n],
          [sym("progn"), [sym("call-void"), "rt_w1s_io_err"], [sym("ret"), [null]]]
        ],
        [
          sym("if"),
          [sym("=="), sym("sb"), 2n],
          [
            sym("let*"),
            [
              [sym("st"), sym("ptr"), [sym("alloca"), 48n]],
              [sym("src"), sym("i64"), [sym("call"), "rt_w1s_stat_fd", sym("fd"), sym("st")]],
              [
                sym("mode"),
                sym("i64"),
                [sym("if"), [sym("<"), sym("src"), 0n], 0n, [sym("load"), sym("i64"), sym("st"), 0n]]
              ]
            ],
            [
              sym("if"),
              [sym("or"), [sym("<"), sym("src"), 0n], [sym("!="), [sym("and"), sym("mode"), 61440n], 32768n]],
              [
                sym("progn"),
                [sym("sys-void"), sym("close"), sym("fd")],
                [sym("call-void"), "rt_w1s_io_err"],
                [sym("ret"), [null]]
              ]
            ]
          ]
        ],
        [
          sym("let*"),
          [
            [sym("co"), sym("i64"), [sym("-"), [sym("val->i64"), sym("content")], 2n]],
            [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("co")], 8n]],
            [
              sym("wrc"),
              sym("i64"),
              [sym("call"), "rt_w1s_write_all_chk", sym("fd"), [sym("+"), sym("co"), 16n], sym("slen")]
            ]
          ],
          [sym("sys-void"), sym("close"), sym("fd")],
          [
            sym("if"),
            [sym("<"), sym("wrc"), 0n],
            [sym("progn"), [sym("call-void"), "rt_w1s_io_err"], [sym("ret"), [null]]]
          ],
          [sym("ret"), [sym("true")]]
        ]
      ]
    ]
  ];
}

/** Part 5 of the xa-air-rt-w1s-os-io-routines Alien-S routine bundle: 3 routines. */
// local
function xaAirRtW1sOsIoRoutinesPart05(): unknown {
  return [
    [
      sym("routine"),
      "rt_b_mmap_file",
      [[sym("path"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("call-void"), "rt_w1s_chk_cap", 2n],
      [
        sym("if"),
        [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
        [
          sym("progn"),
          [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w1s_sb_mmap"]],
          [sym("ret"), [null]]
        ]
      ],
      [sym("call-void"), "rt_w1s_str_check_no_nul", sym("path")],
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
              [sym("+"), [sym("-"), [sym("val->i64"), sym("path")], 2n], 16n],
              526336n,
              0n
            ]
          ]
        ],
        [
          sym("if"),
          [sym("<"), sym("fd"), 0n],
          [sym("progn"), [sym("call-void"), "rt_w1s_io_err"], [sym("ret"), [null]]]
        ],
        [
          sym("let*"),
          [
            [sym("st"), sym("ptr"), [sym("alloca"), 48n]],
            [sym("src"), sym("i64"), [sym("call"), "rt_w1s_stat_fd", sym("fd"), sym("st")]],
            [
              sym("mode"),
              sym("i64"),
              [sym("if"), [sym("<"), sym("src"), 0n], 0n, [sym("load"), sym("i64"), sym("st"), 0n]]
            ],
            [
              sym("fsize"),
              sym("i64"),
              [sym("if"), [sym("<"), sym("src"), 0n], 0n, [sym("load"), sym("i64"), sym("st"), 8n]]
            ]
          ],
          [
            sym("if"),
            [sym("<"), sym("src"), 0n],
            [
              sym("progn"),
              [sym("sys-void"), sym("close"), sym("fd")],
              [sym("call-void"), "rt_w1s_io_err"],
              [sym("ret"), [null]]
            ]
          ],
          [
            sym("if"),
            [sym("!="), [sym("and"), sym("mode"), 61440n], 32768n],
            [
              sym("progn"),
              [sym("sys-void"), sym("close"), sym("fd")],
              [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w1s_mmf_notreg"]],
              [sym("ret"), [null]]
            ]
          ],
          [
            sym("if"),
            [sym("u>"), sym("fsize"), 536870888n],
            [
              sym("progn"),
              [sym("sys-void"), sym("close"), sym("fd")],
              [sym("call-void"), "rt_w1s_io_err"],
              [sym("ret"), [null]]
            ]
          ],
          [sym("if"), [sym("=="), sym("fsize"), 0n], [sym("tailcall"), "rt_w1s_read_stream", sym("fd")]],
          [
            sym("let"),
            [[sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]]],
            [
              sym("store"),
              sym("i64"),
              [sym("i64->ptr"), [sym("+"), sym("tc"), 65520n]],
              0n,
              [sym("+"), sym("fd"), 1n]
            ],
            [
              sym("let"),
              [
                [sym("out"), sym("val"), [sym("call"), "rt_w1s_str_alloc_large", sym("fsize"), 1n]],
                [sym("off"), sym("i64"), 0n]
              ],
              [
                sym("while"),
                [sym("<"), sym("off"), sym("fsize")],
                [
                  sym("let*"),
                  [
                    [sym("buf"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("out")], 2n], 16n, sym("off")]],
                    [
                      sym("rc"),
                      sym("i64"),
                      [sym("sys"), sym("read"), sym("fd"), sym("buf"), [sym("-"), sym("fsize"), sym("off")]]
                    ]
                  ],
                  [sym("if"), [sym("=="), sym("rc"), -4n], [sym("continue")]],
                  [
                    sym("if"),
                    [sym("<"), sym("rc"), 0n],
                    [
                      sym("progn"),
                      [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 65520n]], 0n, 0n],
                      [sym("sys-void"), sym("close"), sym("fd")],
                      [sym("call-void"), "rt_w1s_io_err"],
                      [sym("ret"), [null]]
                    ]
                  ],
                  [sym("if"), [sym("=="), sym("rc"), 0n], [sym("break")]],
                  [sym("set!"), sym("off"), [sym("+"), sym("off"), sym("rc")]]
                ]
              ],
              [
                sym("let"),
                [[sym("oo"), sym("i64"), [sym("-"), [sym("val->i64"), sym("out")], 2n]]],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("oo")], 8n, sym("off")],
                [
                  sym("store"),
                  sym("i8"),
                  [sym("i64->ptr"), [sym("+"), sym("oo"), 16n]],
                  sym("off"),
                  [sym("trunc"), sym("i8"), 0n]
                ]
              ],
              [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 65520n]], 0n, 0n],
              [sym("sys-void"), sym("close"), sym("fd")],
              [sym("ret"), sym("out")]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1s_rl_lookahead",
      [[sym("fd"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [
        sym("let"),
        [[sym("bp"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8n]]], [sym("seen_cr"), sym("i64"), 0n]],
        [
          sym("while"),
          [sym("=="), 1n, 1n],
          [
            sym("let"),
            [[sym("rc"), sym("i64"), [sym("sys"), sym("read"), sym("fd"), sym("bp"), 1n]]],
            [sym("if"), [sym("=="), sym("rc"), -4n], [sym("continue")]],
            [
              sym("if"),
              [sym("=="), sym("rc"), 0n],
              [sym("ret"), [sym("if"), [sym("!="), sym("seen_cr"), 0n], 2n, 1n]]
            ],
            [sym("if"), [sym("<"), sym("rc"), 0n], [sym("ret"), 4n]],
            [
              sym("let"),
              [
                [
                  sym("b"),
                  sym("i64"),
                  [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("bp")], 0n]]
                ]
              ],
              [
                sym("if"),
                [sym("=="), sym("b"), 10n],
                [sym("ret"), [sym("if"), [sym("!="), sym("seen_cr"), 0n], 2n, 1n]]
              ],
              [
                sym("if"),
                [sym("or"), [sym("!="), sym("b"), 13n], [sym("!="), sym("seen_cr"), 0n]],
                [sym("ret"), 3n]
              ],
              [sym("set!"), sym("seen_cr"), 1n]
            ]
          ]
        ],
        [sym("ret"), 3n]
      ]
    ],
    [
      sym("routine"),
      "rt_w1s_rl_poison",
      [[sym("ctx"), sym("i64")]],
      sym("->"),
      null,
      [sym("call-void"), "rt_w1s_proc_lock"],
      [
        sym("if"),
        [sym("=="), sym("ctx"), 0n],
        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_rl_stdin_poison"]], 0n, 1n],
        [
          sym("let"),
          [
            [
              sym("sp"),
              sym("ptr"),
              [
                sym("i64->ptr"),
                [sym("+"), [sym("sym-addr"), "rt_proc_tab"], [sym("shl"), [sym("and"), sym("ctx"), 63n], 5n]]
              ]
            ]
          ],
          [
            sym("if"),
            [sym("=="), [sym("load"), sym("i64"), sym("sp"), 0n], sym("ctx")],
            [
              sym("let"),
              [[sym("ofd"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), 24n]]],
              [
                sym("if"),
                [sym(">="), sym("ofd"), 0n],
                [sym("store"), sym("i64"), sym("sp"), 24n, [sym("or"), sym("ofd"), 4294967296n]]
              ]
            ]
          ]
        ]
      ],
      [sym("call-void"), "rt_w1s_proc_unlock"]
    ]
  ];
}

/** Part 6 of the xa-air-rt-w1s-os-io-routines Alien-S routine bundle: 2 routines. */
// local
function xaAirRtW1sOsIoRoutinesPart06(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1s_fd_read_line",
      [[sym("fd"), sym("i64")], [sym("ctx"), sym("i64")]],
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [[sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]]],
        [
          sym("if"),
          [
            sym("and"),
            [sym("=="), sym("ctx"), 0n],
            [
              sym("!="),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_rl_stdin_poison"]], 0n],
              0n
            ]
          ],
          [
            sym("progn"),
            [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w1s_rl_toolarge"]],
            [sym("ret"), [null]]
          ]
        ],
        [
          sym("if"),
          [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
          [
            sym("let*"),
            [
              [
                sym("used_sb"),
                sym("i64"),
                [
                  sym("-"),
                  [sym("hp-get")],
                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 408n]], 0n]
                ]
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
                [sym("u>"), sym("used_sb"), sym("mlft")],
                [sym("u>"), 65536n, [sym("-"), sym("mlft"), sym("used_sb")]]
              ],
              [sym("progn"), [sym("call-void"), "rt_sandbox_mem_err"], [sym("ret"), [null]]]
            ]
          ]
        ],
        [
          sym("let"),
          [[sym("buf"), sym("i64"), [sym("call"), "rt_w1s_mmap_anon", 65536n, 0n]]],
          [
            sym("if"),
            [sym("<="), sym("buf"), 0n],
            [sym("progn"), [sym("call-void"), "rt_w1s_io_err"], [sym("ret"), [null]]]
          ],
          [
            sym("let"),
            [
              [sym("cap"), sym("i64"), 65536n],
              [sym("n"), sym("i64"), 0n],
              [sym("got"), sym("i64"), 0n],
              [sym("lim"), sym("i64"), 0n]
            ],
            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 88n]], 0n, sym("buf")],
            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 312n]], 0n, sym("cap")],
            [
              sym("while"),
              [sym("=="), 1n, 1n],
              [
                sym("if"),
                [sym("=="), sym("n"), sym("cap")],
                [
                  sym("progn"),
                  [
                    sym("if"),
                    [sym("u>="), sym("cap"), 16777216n],
                    [
                      sym("progn"),
                      [sym("set!"), sym("lim"), [sym("call"), "rt_w1s_rl_lookahead", sym("fd")]],
                      [sym("break")]
                    ]
                  ],
                  [
                    sym("let"),
                    [[sym("ncap"), sym("i64"), [sym("shl"), sym("cap"), 1n]]],
                    [
                      sym("if"),
                      [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
                      [
                        sym("let*"),
                        [
                          [
                            sym("used_sb"),
                            sym("i64"),
                            [
                              sym("-"),
                              [sym("hp-get")],
                              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 408n]], 0n]
                            ]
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
                            [sym("u>"), sym("used_sb"), sym("mlft")],
                            [sym("u>"), [sym("+"), sym("cap"), sym("ncap")], [sym("-"), sym("mlft"), sym("used_sb")]]
                          ],
                          [
                            sym("progn"),
                            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 88n]], 0n, 0n],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 312n]], 0n, 0n],
                            [sym("sys-void"), sym("munmap"), sym("buf"), sym("cap")],
                            [sym("call-void"), "rt_sandbox_mem_err"],
                            [sym("ret"), [null]]
                          ]
                        ]
                      ]
                    ],
                    [
                      sym("let"),
                      [[sym("nbuf"), sym("i64"), [sym("call"), "rt_w1s_mmap_anon", sym("ncap"), 0n]]],
                      [
                        sym("if"),
                        [sym("<="), sym("nbuf"), 0n],
                        [
                          sym("progn"),
                          [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 88n]], 0n, 0n],
                          [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 312n]], 0n, 0n],
                          [sym("sys-void"), sym("munmap"), sym("buf"), sym("cap")],
                          [sym("call-void"), "rt_w1s_io_err"],
                          [sym("ret"), [null]]
                        ]
                      ],
                      [sym("memcpy"), [sym("i64->ptr"), sym("nbuf")], [sym("i64->ptr"), sym("buf")], sym("n")],
                      [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 88n]], 0n, sym("nbuf")],
                      [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 312n]], 0n, sym("ncap")],
                      [sym("sys-void"), sym("munmap"), sym("buf"), sym("cap")],
                      [sym("set!"), sym("buf"), sym("nbuf")],
                      [sym("set!"), sym("cap"), sym("ncap")]
                    ]
                  ]
                ]
              ],
              [
                sym("let"),
                [[sym("rc"), sym("i64"), [sym("sys"), sym("read"), sym("fd"), [sym("+"), sym("buf"), sym("n")], 1n]]],
                [sym("if"), [sym("=="), sym("rc"), -4n], [sym("continue")]],
                [sym("if"), [sym("=="), sym("rc"), 0n], [sym("break")]],
                [
                  sym("if"),
                  [sym("<"), sym("rc"), 0n],
                  [sym("progn"), [sym("set!"), sym("got"), 0n], [sym("break")]]
                ],
                [sym("set!"), sym("got"), 1n],
                [
                  sym("if"),
                  [
                    sym("=="),
                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("buf")], sym("n")]],
                    10n
                  ],
                  [sym("break")]
                ],
                [sym("set!"), sym("n"), [sym("+"), sym("n"), 1n]]
              ]
            ],
            [
              sym("if"),
              [sym("=="), sym("lim"), 3n],
              [
                sym("progn"),
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 88n]], 0n, 0n],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 312n]], 0n, 0n],
                [sym("sys-void"), sym("munmap"), sym("buf"), sym("cap")],
                [sym("call-void"), "rt_w1s_rl_poison", sym("ctx")],
                [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w1s_rl_toolarge"]],
                [sym("ret"), [null]]
              ]
            ],
            [sym("if"), [sym("=="), sym("lim"), 4n], [sym("set!"), sym("got"), 0n]],
            [
              sym("if"),
              [sym("=="), sym("got"), 0n],
              [
                sym("progn"),
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 88n]], 0n, 0n],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 312n]], 0n, 0n],
                [sym("sys-void"), sym("munmap"), sym("buf"), sym("cap")],
                [sym("ret"), [null]]
              ]
            ],
            [
              sym("if"),
              [
                sym("and"),
                [sym("!="), sym("lim"), 2n],
                [
                  sym("and"),
                  [sym(">"), sym("n"), 0n],
                  [
                    sym("=="),
                    [
                      sym("zext"),
                      sym("i64"),
                      [sym("load"), sym("i8"), [sym("i64->ptr"), sym("buf")], [sym("-"), sym("n"), 1n]]
                    ],
                    13n
                  ]
                ]
              ],
              [sym("set!"), sym("n"), [sym("-"), sym("n"), 1n]]
            ],
            [
              sym("if"),
              [sym("and"), [sym(">"), sym("n"), 0n], [sym("=="), [sym("tc-load"), sym("sandbox")], 2n]],
              [
                sym("let*"),
                [
                  [
                    sym("used_sb"),
                    sym("i64"),
                    [
                      sym("-"),
                      [sym("hp-get")],
                      [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 408n]], 0n]
                    ]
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
                    [sym("u>"), sym("used_sb"), sym("mlft")],
                    [
                      sym("u>"),
                      [sym("+"), sym("cap"), [sym("and"), [sym("+"), sym("n"), 24n], -8n]],
                      [sym("-"), sym("mlft"), sym("used_sb")]
                    ]
                  ],
                  [
                    sym("progn"),
                    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 88n]], 0n, 0n],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 312n]], 0n, 0n],
                    [sym("sys-void"), sym("munmap"), sym("buf"), sym("cap")],
                    [sym("call-void"), "rt_sandbox_mem_err"],
                    [sym("ret"), [null]]
                  ]
                ]
              ]
            ],
            [
              sym("let"),
              [[sym("s"), sym("val"), [sym("call"), "rt_w1s_str_from_buf", sym("buf"), sym("n")]]],
              [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 88n]], 0n, 0n],
              [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 312n]], 0n, 0n],
              [sym("sys-void"), sym("munmap"), sym("buf"), sym("cap")],
              [sym("ret"), sym("s")]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_b_read_line",
      null,
      sym("->"),
      [sym("val")],
      [sym("call-void"), "rt_w1s_chk_cap", 1n],
      [sym("tailcall"), "rt_w1s_fd_read_line", 0n, 0n]
    ]
  ];
}

/** Part 7 of the xa-air-rt-w1s-os-io-routines Alien-S routine bundle: 2 routines. */
// local
function xaAirRtW1sOsIoRoutinesPart07(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1s_unpack_i64pair",
      [
        [sym("p_in"), sym("i64")],
        [sym("dst_end"), sym("i64")],
        [sym("pobj"), sym("i64")],
        [sym("robj"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("plen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pobj")], 8n]],
          [sym("rlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("robj")], 8n]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("<"), sym("plen"), 0n],
            [sym("<"), sym("rlen"), 0n],
            [sym("!="), [sym("and"), sym("rlen"), 1n], 0n],
            [sym("u>"), sym("plen"), 67108864n],
            [sym("u>"), sym("rlen"), 67108864n]
          ],
          [sym("ret"), -1n]
        ],
        [
          sym("let"),
          [
            [sym("p"), sym("i64"), sym("p_in")],
            [sym("pi"), sym("i64"), 0n],
            [sym("ri"), sym("i64"), 0n],
            [
              sym("next_rel"),
              sym("i64"),
              [
                sym("if"),
                [sym("<"), 0n, sym("rlen")],
                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("robj")], 16n],
                -1n
              ]
            ],
            [sym("pp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("pobj"), 16n]]],
            [sym("rp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("robj"), 16n]]]
          ],
          [
            sym("while"),
            [sym("<"), sym("pi"), sym("plen")],
            [
              sym("let"),
              [[sym("v"), sym("i64"), 0n]],
              [
                sym("if"),
                [sym("=="), sym("pi"), sym("next_rel")],
                [
                  sym("progn"),
                  [sym("set!"), sym("v"), [sym("loadx"), sym("i64"), sym("rp"), [sym("+"), sym("ri"), 1n], 8n, 0n]],
                  [sym("set!"), sym("ri"), [sym("+"), sym("ri"), 2n]],
                  [
                    sym("set!"),
                    sym("next_rel"),
                    [
                      sym("if"),
                      [sym("<"), sym("ri"), sym("rlen")],
                      [sym("loadx"), sym("i64"), sym("rp"), sym("ri"), 8n, 0n],
                      -1n
                    ]
                  ]
                ],
                [sym("set!"), sym("v"), [sym("loadx"), sym("i64"), sym("pp"), sym("pi"), 8n, 0n]]
              ],
              [sym("set!"), sym("pi"), [sym("+"), sym("pi"), 1n]],
              [
                sym("if"),
                [sym("<"), sym("v"), 0n],
                [
                  sym("let"),
                  [[sym("zc"), sym("i64"), [sym("-"), 0n, sym("v")]]],
                  [sym("if"), [sym("u>"), sym("zc"), [sym("-"), sym("dst_end"), sym("p")]], [sym("ret"), -1n]],
                  [sym("set!"), sym("p"), [sym("+"), sym("p"), sym("zc")]]
                ],
                [
                  sym("let"),
                  [[sym("cnt"), sym("i64"), [sym("shr"), sym("v"), 56n]]],
                  [
                    sym("if"),
                    [
                      sym("or"),
                      [sym("u>"), sym("cnt"), 7n],
                      [sym("u>"), sym("cnt"), [sym("-"), sym("dst_end"), sym("p")]]
                    ],
                    [sym("ret"), -1n]
                  ],
                  [
                    sym("let"),
                    [
                      [
                        sym("val_u"),
                        sym("i64"),
                        [sym("and"), sym("v"), [sym("-"), [sym("shl"), 1n, [sym("shl"), sym("cnt"), 3n]], 1n]]
                      ]
                    ],
                    [
                      sym("if"),
                      [sym(">="), [sym("-"), sym("dst_end"), sym("p")], 8n],
                      [
                        sym("progn"),
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("p")], 0n, sym("val_u")],
                        [sym("set!"), sym("p"), [sym("+"), sym("p"), sym("cnt")]]
                      ],
                      [
                        sym("let"),
                        [[sym("k"), sym("i64"), 0n]],
                        [
                          sym("while"),
                          [sym("<"), sym("k"), sym("cnt")],
                          [sym("store"), sym("i8"), [sym("i64->ptr"), sym("p")], 0n, [sym("trunc"), sym("i8"), sym("val_u")]],
                          [sym("set!"), sym("val_u"), [sym("shr"), sym("val_u"), 8n]],
                          [sym("set!"), sym("p"), [sym("+"), sym("p"), 1n]],
                          [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
                        ]
                      ]
                    ]
                  ]
                ]
              ]
            ]
          ],
          [sym("if"), [sym("!="), sym("ri"), sym("rlen")], [sym("ret"), -1n]],
          [sym("ret"), sym("p")]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1s_unpack_chunks",
      [[sym("dst_start"), sym("i64")], [sym("chunks"), sym("val")], [sym("dst_end"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("p"), sym("i64"), sym("dst_start")],
          [sym("cur"), sym("i64"), [sym("val->i64"), sym("chunks")]]
        ],
        [
          sym("while"),
          [sym("=="), [sym("and"), sym("cur"), 7n], 1n],
          [
            sym("let"),
            [[sym("el"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 7n]]],
            [sym("set!"), sym("cur"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 15n]],
            [
              sym("if"),
              [sym("=="), [sym("and"), sym("el"), 7n], 0n],
              [
                sym("let"),
                [[sym("v"), sym("i64"), [sym("sar"), sym("el"), 3n]]],
                [
                  sym("if"),
                  [sym("<"), sym("v"), 0n],
                  [
                    sym("let"),
                    [[sym("zc"), sym("i64"), [sym("-"), 0n, sym("v")]]],
                    [sym("if"), [sym("u>"), sym("zc"), [sym("-"), sym("dst_end"), sym("p")]], [sym("ret"), -1n]],
                    [sym("set!"), sym("p"), [sym("+"), sym("p"), sym("zc")]]
                  ],
                  [
                    sym("let"),
                    [[sym("cnt"), sym("i64"), [sym("shr"), sym("v"), 56n]]],
                    [
                      sym("if"),
                      [
                        sym("or"),
                        [sym("u>"), sym("cnt"), 7n],
                        [sym("u>"), sym("cnt"), [sym("-"), sym("dst_end"), sym("p")]]
                      ],
                      [sym("ret"), -1n]
                    ],
                    [
                      sym("let"),
                      [
                        [
                          sym("val_u"),
                          sym("i64"),
                          [sym("and"), sym("v"), [sym("-"), [sym("shl"), 1n, [sym("shl"), sym("cnt"), 3n]], 1n]]
                        ]
                      ],
                      [
                        sym("if"),
                        [sym(">="), [sym("-"), sym("dst_end"), sym("p")], 8n],
                        [
                          sym("progn"),
                          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("p")], 0n, sym("val_u")],
                          [sym("set!"), sym("p"), [sym("+"), sym("p"), sym("cnt")]]
                        ],
                        [
                          sym("let"),
                          [[sym("k"), sym("i64"), 0n]],
                          [
                            sym("while"),
                            [sym("<"), sym("k"), sym("cnt")],
                            [sym("store"), sym("i8"), [sym("i64->ptr"), sym("p")], 0n, [sym("trunc"), sym("i8"), sym("val_u")]],
                            [sym("set!"), sym("val_u"), [sym("shr"), sym("val_u"), 8n]],
                            [sym("set!"), sym("p"), [sym("+"), sym("p"), 1n]],
                            [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
                          ]
                        ]
                      ]
                    ]
                  ]
                ]
              ],
              [
                sym("if"),
                [sym("=="), [sym("and"), sym("el"), 7n], 2n],
                [
                  sym("let*"),
                  [
                    [sym("sobj"), sym("i64"), [sym("-"), sym("el"), 2n]],
                    [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sobj")], 8n]]
                  ],
                  [sym("if"), [sym("u>"), sym("slen"), [sym("-"), sym("dst_end"), sym("p")]], [sym("ret"), -1n]],
                  [
                    sym("if"),
                    [sym(">"), sym("slen"), 0n],
                    [
                      sym("memcpy"),
                      [sym("i64->ptr"), sym("p")],
                      [sym("i64->ptr"), [sym("+"), sym("sobj"), 16n]],
                      sym("slen")
                    ]
                  ],
                  [sym("set!"), sym("p"), [sym("+"), sym("p"), sym("slen")]]
                ],
                [
                  sym("if"),
                  [sym("=="), [sym("and"), sym("el"), 7n], 5n],
                  [
                    sym("let"),
                    [[sym("vobj"), sym("i64"), [sym("-"), sym("el"), 5n]]],
                    [
                      sym("if"),
                      [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("vobj")], 0n], 248n], 104n],
                      [sym("ret"), -1n]
                    ],
                    [
                      sym("if"),
                      [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("vobj")], 8n], 2n],
                      [sym("ret"), -1n]
                    ],
                    [
                      sym("let"),
                      [
                        [sym("pv"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("vobj")], 16n]],
                        [sym("rv"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("vobj")], 24n]]
                      ],
                      [
                        sym("if"),
                        [
                          sym("or"),
                          [sym("!="), [sym("and"), sym("pv"), 7n], 5n],
                          [sym("!="), [sym("and"), sym("rv"), 7n], 5n]
                        ],
                        [sym("ret"), -1n]
                      ],
                      [
                        sym("let"),
                        [
                          [sym("pobj"), sym("i64"), [sym("-"), sym("pv"), 5n]],
                          [sym("robj"), sym("i64"), [sym("-"), sym("rv"), 5n]]
                        ],
                        [
                          sym("if"),
                          [
                            sym("or"),
                            [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pobj")], 0n], 248n], 136n],
                            [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("robj")], 0n], 248n], 136n]
                          ],
                          [sym("ret"), -1n]
                        ],
                        [
                          sym("let"),
                          [
                            [
                              sym("np"),
                              sym("i64"),
                              [sym("call"), "rt_w1s_unpack_i64pair", sym("p"), sym("dst_end"), sym("pobj"), sym("robj")]
                            ]
                          ],
                          [sym("if"), [sym("<"), sym("np"), 0n], [sym("ret"), -1n]],
                          [sym("set!"), sym("p"), sym("np")]
                        ]
                      ]
                    ]
                  ],
                  [sym("ret"), -1n]
                ]
              ]
            ]
          ]
        ],
        [sym("if"), [sym("!="), sym("cur"), 7n], [sym("ret"), -1n]],
        [sym("ret"), 0n]
      ]
    ]
  ];
}

/** Part 8 of the xa-air-rt-w1s-os-io-routines Alien-S routine bundle: 2 routines. */
// local
function xaAirRtW1sOsIoRoutinesPart08(): unknown {
  return [
    [
      sym("routine"),
      "rt_b_write_elf_raw",
      [[sym("path"), sym("val")], [sym("chunks"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("call-void"), "rt_w1s_chk_cap", 4n],
      [sym("call-void"), "rt_w1s_str_check_no_nul", sym("path")],
      [
        sym("if"),
        [sym("!="), [sym("and"), [sym("val->i64"), sym("chunks")], 7n], 1n],
        [sym("progn"), [sym("call-void"), "rt_err_pair"], [sym("ret"), [null]]]
      ],
      [
        sym("let*"),
        [
          [sym("co"), sym("i64"), [sym("-"), [sym("val->i64"), sym("chunks")], 1n]],
          [sym("hdr_w"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("co")], 8n]],
          [sym("tail"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("co")], 16n]]
        ],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("hdr_w"), 7n], 0n],
          [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [null]]]
        ],
        [
          sym("let"),
          [[sym("tsz"), sym("i64"), [sym("sar"), sym("hdr_w"), 3n]]],
          [
            sym("if"),
            [sym("or"), [sym("<"), sym("tsz"), 0n], [sym("u>"), sym("tsz"), 268435456n]],
            [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [null]]]
          ],
          [
            sym("let*"),
            [
              [sym("msz"), sym("i64"), [sym("+"), sym("tsz"), 4096n]],
              [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]]
            ],
            [
              sym("if"),
              [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
              [
                sym("let*"),
                [
                  [
                    sym("used_sb"),
                    sym("i64"),
                    [
                      sym("-"),
                      [sym("hp-get")],
                      [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 408n]], 0n]
                    ]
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
                    [sym("u>"), sym("used_sb"), sym("mlft")],
                    [sym("u>"), sym("msz"), [sym("-"), sym("mlft"), sym("used_sb")]]
                  ],
                  [sym("progn"), [sym("call-void"), "rt_sandbox_mem_err"], [sym("ret"), [null]]]
                ]
              ]
            ],
            [
              sym("let"),
              [[sym("buf"), sym("i64"), [sym("call"), "rt_w1s_mmap_anon", sym("msz"), 0n]]],
              [
                sym("if"),
                [sym("<="), sym("buf"), 0n],
                [sym("progn"), [sym("call-void"), "rt_w1s_io_err"], [sym("ret"), [null]]]
              ],
              [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 88n]], 0n, sym("buf")],
              [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 312n]], 0n, sym("msz")],
              [
                sym("if"),
                [
                  sym("!="),
                  [sym("call"), "rt_w1s_unpack_chunks", sym("buf"), sym("tail"), [sym("+"), sym("buf"), sym("tsz")]],
                  0n
                ],
                [
                  sym("progn"),
                  [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 88n]], 0n, 0n],
                  [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 312n]], 0n, 0n],
                  [sym("sys-void"), sym("munmap"), sym("buf"), sym("msz")],
                  [sym("call-void"), "rt_w1s_io_err"],
                  [sym("ret"), [null]]
                ]
              ],
              [
                sym("let*"),
                [
                  [sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]],
                  [sym("oflags"), sym("i64"), [sym("call"), "rt_w1s_out_oflags", sym("sb")]],
                  [
                    sym("fd"),
                    sym("i64"),
                    [
                      sym("sys"),
                      sym("openat"),
                      -100n,
                      [sym("+"), [sym("-"), [sym("val->i64"), sym("path")], 2n], 16n],
                      sym("oflags"),
                      493n
                    ]
                  ]
                ],
                [
                  sym("if"),
                  [sym("<"), sym("fd"), 0n],
                  [
                    sym("progn"),
                    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 88n]], 0n, 0n],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 312n]], 0n, 0n],
                    [sym("sys-void"), sym("munmap"), sym("buf"), sym("msz")],
                    [sym("call-void"), "rt_w1s_io_err"],
                    [sym("ret"), [null]]
                  ]
                ],
                [
                  sym("if"),
                  [sym("=="), sym("sb"), 2n],
                  [
                    sym("let*"),
                    [
                      [sym("st"), sym("ptr"), [sym("alloca"), 48n]],
                      [sym("src"), sym("i64"), [sym("call"), "rt_w1s_stat_fd", sym("fd"), sym("st")]],
                      [
                        sym("mode"),
                        sym("i64"),
                        [sym("if"), [sym("<"), sym("src"), 0n], 0n, [sym("load"), sym("i64"), sym("st"), 0n]]
                      ]
                    ],
                    [
                      sym("if"),
                      [sym("or"), [sym("<"), sym("src"), 0n], [sym("!="), [sym("and"), sym("mode"), 61440n], 32768n]],
                      [
                        sym("progn"),
                        [sym("sys-void"), sym("close"), sym("fd")],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 88n]], 0n, 0n],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 312n]], 0n, 0n],
                        [sym("sys-void"), sym("munmap"), sym("buf"), sym("msz")],
                        [sym("call-void"), "rt_w1s_io_err"],
                        [sym("ret"), [null]]
                      ]
                    ]
                  ]
                ],
                [
                  sym("let"),
                  [[sym("wrc"), sym("i64"), [sym("call"), "rt_w1s_write_all_chk", sym("fd"), sym("buf"), sym("tsz")]]],
                  [
                    sym("if"),
                    [sym("=="), [sym("and"), sym("oflags"), 512n], 0n],
                    [
                      sym("set!"),
                      sym("wrc"),
                      [
                        sym("call"),
                        "rt_w1s_trunc_tail",
                        sym("fd"),
                        [sym("if"), [sym("=="), sym("wrc"), 0n], sym("tsz"), 0n],
                        sym("wrc")
                      ]
                    ]
                  ],
                  [sym("if"), [sym("=="), sym("wrc"), 0n], [sym("sys-void"), sym("fchmod"), sym("fd"), 493n]],
                  [sym("sys-void"), sym("close"), sym("fd")],
                  [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 88n]], 0n, 0n],
                  [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 312n]], 0n, 0n],
                  [sym("sys-void"), sym("munmap"), sym("buf"), sym("msz")],
                  [
                    sym("if"),
                    [sym("<"), sym("wrc"), 0n],
                    [sym("progn"), [sym("call-void"), "rt_w1s_io_err"], [sym("ret"), [null]]]
                  ],
                  [sym("ret"), [sym("true")]]
                ]
              ]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_b_sys_stat",
      [[sym("path"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("if"),
        [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
        [
          sym("if"),
          [sym("!="), [sym("and"), [sym("tc-load"), sym("caps-mask")], 2n], 2n],
          [sym("call-void"), "rt_sb_cap_err"]
        ]
      ],
      [sym("call-void"), "rt_w1s_str_check_no_nul", sym("path")],
      [
        sym("let*"),
        [
          [sym("st"), sym("ptr"), [sym("alloca"), 48n]],
          [sym("cpath"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("path")], 2n], 16n]],
          [sym("rc"), sym("i64"), [sym("call"), "rt_w1s_stat_path", sym("cpath"), 0n, sym("st")]]
        ],
        [
          sym("if"),
          [sym("<"), sym("rc"), 0n],
          [
            sym("if"),
            [sym("or"), [sym("=="), sym("rc"), -2n], [sym("=="), sym("rc"), -20n], [sym("=="), sym("rc"), -36n]],
            [sym("ret"), [null]],
            [sym("progn"), [sym("call-void"), "rt_w1s_io_err"], [sym("ret"), [null]]]
          ]
        ],
        [
          sym("let*"),
          [
            [sym("mode"), sym("i64"), [sym("load"), sym("i64"), sym("st"), 0n]],
            [sym("fsize"), sym("i64"), [sym("load"), sym("i64"), sym("st"), 8n]],
            [sym("mtime"), sym("i64"), [sym("load"), sym("i64"), sym("st"), 16n]],
            [
              sym("dir_v"),
              sym("val"),
              [sym("if"), [sym("=="), [sym("and"), sym("mode"), 61440n], 16384n], [sym("true")], [null]]
            ],
            [sym("l1"), sym("val"), [sym("call"), "rt_b_cons", sym("dir_v"), [null]]],
            [
              sym("l2"),
              sym("val"),
              [sym("call"), "rt_b_cons", [sym("fix-word"), [sym("shl"), sym("mode"), 3n]], sym("l1")]
            ],
            [
              sym("mt_v"),
              sym("val"),
              [
                sym("if"),
                [
                  sym("and"),
                  [sym(">="), sym("mtime"), -1152921504606846976n],
                  [sym("<="), sym("mtime"), 1152921504606846975n]
                ],
                [sym("fix-word"), [sym("shl"), sym("mtime"), 3n]],
                [sym("call"), "rt_i64_to_val", sym("mtime")]
              ]
            ],
            [sym("l3"), sym("val"), [sym("call"), "rt_b_cons", sym("mt_v"), sym("l2")]],
            [
              sym("sz_v"),
              sym("val"),
              [
                sym("if"),
                [
                  sym("and"),
                  [sym(">="), sym("fsize"), -1152921504606846976n],
                  [sym("<="), sym("fsize"), 1152921504606846975n]
                ],
                [sym("fix-word"), [sym("shl"), sym("fsize"), 3n]],
                [sym("call"), "rt_i64_to_val", sym("fsize")]
              ]
            ]
          ],
          [sym("tailcall"), "rt_b_cons", sym("sz_v"), sym("l3")]
        ]
      ]
    ]
  ];
}

/** Part 9 of the xa-air-rt-w1s-os-io-routines Alien-S routine bundle: 4 routines. */
// local
function xaAirRtW1sOsIoRoutinesPart09(): unknown {
  return [
    [
      sym("routine"),
      "rt_b_sys_lstat",
      [[sym("path"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("if"),
        [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
        [
          sym("if"),
          [sym("!="), [sym("and"), [sym("tc-load"), sym("caps-mask")], 2n], 2n],
          [sym("call-void"), "rt_sb_cap_err"]
        ]
      ],
      [sym("call-void"), "rt_w1s_str_check_no_nul", sym("path")],
      [
        sym("let*"),
        [
          [sym("st"), sym("ptr"), [sym("alloca"), 48n]],
          [sym("cpath"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("path")], 2n], 16n]],
          [sym("rc"), sym("i64"), [sym("call"), "rt_w1s_stat_path", sym("cpath"), 1n, sym("st")]]
        ],
        [
          sym("if"),
          [sym("<"), sym("rc"), 0n],
          [
            sym("if"),
            [sym("or"), [sym("=="), sym("rc"), -2n], [sym("=="), sym("rc"), -20n], [sym("=="), sym("rc"), -36n]],
            [sym("ret"), [null]],
            [sym("progn"), [sym("call-void"), "rt_w1s_io_err"], [sym("ret"), [null]]]
          ]
        ],
        [
          sym("let*"),
          [
            [sym("mode"), sym("i64"), [sym("load"), sym("i64"), sym("st"), 0n]],
            [sym("fsize"), sym("i64"), [sym("load"), sym("i64"), sym("st"), 8n]],
            [sym("mtime"), sym("i64"), [sym("load"), sym("i64"), sym("st"), 16n]],
            [
              sym("dir_v"),
              sym("val"),
              [sym("if"), [sym("=="), [sym("and"), sym("mode"), 61440n], 16384n], [sym("true")], [null]]
            ],
            [sym("l1"), sym("val"), [sym("call"), "rt_b_cons", sym("dir_v"), [null]]],
            [
              sym("l2"),
              sym("val"),
              [sym("call"), "rt_b_cons", [sym("fix-word"), [sym("shl"), sym("mode"), 3n]], sym("l1")]
            ],
            [
              sym("mt_v"),
              sym("val"),
              [
                sym("if"),
                [
                  sym("and"),
                  [sym(">="), sym("mtime"), -1152921504606846976n],
                  [sym("<="), sym("mtime"), 1152921504606846975n]
                ],
                [sym("fix-word"), [sym("shl"), sym("mtime"), 3n]],
                [sym("call"), "rt_i64_to_val", sym("mtime")]
              ]
            ],
            [sym("l3"), sym("val"), [sym("call"), "rt_b_cons", sym("mt_v"), sym("l2")]],
            [
              sym("sz_v"),
              sym("val"),
              [
                sym("if"),
                [
                  sym("and"),
                  [sym(">="), sym("fsize"), -1152921504606846976n],
                  [sym("<="), sym("fsize"), 1152921504606846975n]
                ],
                [sym("fix-word"), [sym("shl"), sym("fsize"), 3n]],
                [sym("call"), "rt_i64_to_val", sym("fsize")]
              ]
            ]
          ],
          [sym("tailcall"), "rt_b_cons", sym("sz_v"), sym("l3")]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_b_sys_readlink",
      [[sym("path"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("call-void"), "rt_w1s_chk_cap", 2n],
      [sym("call-void"), "rt_w1s_str_check_no_nul", sym("path")],
      [
        sym("let*"),
        [
          [sym("buf"), sym("ptr"), [sym("alloca"), 4096n]],
          [sym("buf_i"), sym("i64"), [sym("ptr->i64"), sym("buf")]],
          [
            sym("rc"),
            sym("i64"),
            [
              sym("sys"),
              sym("readlinkat"),
              -100n,
              [sym("+"), [sym("-"), [sym("val->i64"), sym("path")], 2n], 16n],
              sym("buf_i"),
              4096n
            ]
          ]
        ],
        [
          sym("if"),
          [sym("or"), [sym("<"), sym("rc"), 0n], [sym(">="), sym("rc"), 4096n]],
          [sym("ret"), [null]]
        ],
        [sym("ret"), [sym("call"), "rt_w1s_str_from_buf", sym("buf_i"), sym("rc")]]
      ]
    ],
    [
      sym("routine"),
      "rt_b_sys_getcwd",
      null,
      sym("->"),
      [sym("val")],
      [sym("call-void"), "rt_w1s_chk_cap", 2n],
      [
        sym("let*"),
        [
          [sym("buf"), sym("ptr"), [sym("alloca"), 4096n]],
          [sym("buf_i"), sym("i64"), [sym("ptr->i64"), sym("buf")]],
          [sym("rc"), sym("i64"), [sym("sys"), sym("getcwd"), sym("buf_i"), 4096n]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("<"), sym("rc"), 2n],
            [sym("!="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("buf"), 0n]], 47n]
          ],
          [sym("progn"), [sym("call-void"), "rt_w1s_io_err"], [sym("ret"), [null]]]
        ],
        [sym("ret"), [sym("call"), "rt_w1s_str_from_buf", sym("buf_i"), [sym("-"), sym("rc"), 1n]]]
      ]
    ],
    [
      sym("routine"),
      "rt_b_write_stdout",
      [[sym("s"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("call-void"), "rt_w1s_chk_cap", 1n],
      [
        sym("let"),
        [[sym("ws"), sym("i64"), [sym("val->i64"), sym("s")]]],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("ws"), 7n], 2n],
          [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [null]]]
        ],
        [
          sym("let*"),
          [
            [sym("so"), sym("i64"), [sym("-"), sym("ws"), 2n]],
            [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("so")], 8n]],
            [
              sym("wrc"),
              sym("i64"),
              [sym("call"), "rt_w1s_write_all_chk", 1n, [sym("+"), sym("so"), 16n], sym("slen")]
            ]
          ],
          [
            sym("if"),
            [sym("<"), sym("wrc"), 0n],
            [sym("progn"), [sym("call-void"), "rt_w1s_io_err"], [sym("ret"), [null]]]
          ],
          [sym("ret"), [sym("true")]]
        ]
      ]
    ]
  ];
}

/** Part 10 of the xa-air-rt-w1s-os-io-routines Alien-S routine bundle: 3 routines. */
// local
function xaAirRtW1sOsIoRoutinesPart10(): unknown {
  return [
    [
      sym("routine"),
      "rt_b_sys_fd_read_bytes",
      [[sym("fdv"), sym("val")], [sym("nv"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("let*"),
        [
          [sym("fd"), sym("i64"), [sym("call"), "rt_val_to_raw_i64", sym("fdv")]],
          [sym("max_n"), sym("i64"), [sym("call"), "rt_val_to_raw_i64", sym("nv")]]
        ],
        [sym("call-void"), "rt_w1s_chk_cap", [sym("if"), [sym("u<="), sym("fd"), 2n], 1n, 3n]],
        [
          sym("if"),
          [sym("or"), [sym("<"), sym("fd"), 0n], [sym(">"), sym("fd"), 2147483647n]],
          [sym("progn"), [sym("call-void"), "rt_w1s_io_err"], [sym("ret"), [null]]]
        ],
        [
          sym("if"),
          [sym("or"), [sym("<"), sym("max_n"), 0n], [sym("u>"), sym("max_n"), 268435456n]],
          [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [null]]]
        ],
        [
          sym("if"),
          [sym("=="), sym("max_n"), 0n],
          [
            sym("let*"),
            [
              [sym("raw"), sym("i64"), [sym("call"), "rt_alloc", 16n]],
              [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("raw")]]
            ],
            [sym("store"), sym("i64"), sym("pp"), 0n, [sym("or"), [sym("shl"), 16n, 8n], 248n]],
            [sym("store"), sym("i64"), sym("pp"), 8n, 0n],
            [sym("ret"), [sym("i64->val"), [sym("or"), sym("raw"), 5n]]]
          ]
        ],
        [
          sym("if"),
          [sym("<="), sym("max_n"), 4096n],
          [
            sym("let"),
            [[sym("sbuf"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 4096n]]], [sym("r"), sym("i64"), -4n]],
            [
              sym("while"),
              [sym("=="), sym("r"), -4n],
              [sym("set!"), sym("r"), [sym("call"), "rt_pal_read", sym("fd"), sym("sbuf"), sym("max_n")]]
            ],
            [
              sym("if"),
              [sym("<"), sym("r"), 0n],
              [sym("progn"), [sym("call-void"), "rt_w1s_io_err"], [sym("ret"), [null]]]
            ],
            [
              sym("let*"),
              [
                [sym("totb"), sym("i64"), [sym("and"), [sym("+"), [sym("+"), 16n, sym("r")], 7n], -8n]],
                [sym("raw"), sym("i64"), [sym("call"), "rt_alloc", sym("totb")]],
                [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("raw")]]
              ],
              [sym("store"), sym("i64"), sym("pp"), 0n, [sym("or"), [sym("shl"), sym("totb"), 8n], 248n]],
              [sym("store"), sym("i64"), sym("pp"), 8n, sym("r")],
              [
                sym("if"),
                [sym(">"), sym("r"), 0n],
                [
                  sym("progn"),
                  [sym("store"), sym("i64"), sym("pp"), [sym("-"), sym("totb"), 8n], 0n],
                  [
                    sym("memcpy"),
                    [sym("i64->ptr"), [sym("+"), sym("raw"), 16n]],
                    [sym("i64->ptr"), sym("sbuf")],
                    sym("r")
                  ]
                ]
              ],
              [sym("ret"), [sym("i64->val"), [sym("or"), sym("raw"), 5n]]]
            ]
          ]
        ],
        [
          sym("let*"),
          [
            [sym("sz"), sym("i64"), [sym("and"), [sym("+"), sym("max_n"), 4095n], -4096n]],
            [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]]
          ],
          [
            sym("if"),
            [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
            [
              sym("let*"),
              [
                [
                  sym("used_sb"),
                  sym("i64"),
                  [
                    sym("-"),
                    [sym("hp-get")],
                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 408n]], 0n]
                  ]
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
                  [sym("u>"), sym("used_sb"), sym("mlft")],
                  [sym("u>"), sym("sz"), [sym("-"), sym("mlft"), sym("used_sb")]]
                ],
                [sym("progn"), [sym("call-void"), "rt_sandbox_mem_err"], [sym("ret"), [null]]]
              ]
            ]
          ],
          [
            sym("let"),
            [[sym("buf"), sym("i64"), [sym("call"), "rt_pal_mmap_anon", sym("sz")]]],
            [
              sym("if"),
              [sym("or"), [sym("<="), sym("buf"), 0n], [sym("u>"), sym("buf"), -4096n]],
              [sym("progn"), [sym("call-void"), "rt_gc_oom"], [sym("ret"), [null]]]
            ],
            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 88n]], 0n, sym("buf")],
            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 312n]], 0n, sym("sz")],
            [
              sym("let"),
              [[sym("r"), sym("i64"), -4n]],
              [
                sym("while"),
                [sym("=="), sym("r"), -4n],
                [sym("set!"), sym("r"), [sym("call"), "rt_pal_read", sym("fd"), sym("buf"), sym("max_n")]]
              ],
              [
                sym("if"),
                [sym("<"), sym("r"), 0n],
                [
                  sym("progn"),
                  [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 88n]], 0n, 0n],
                  [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 312n]], 0n, 0n],
                  [sym("call"), "rt_pal_munmap", sym("buf"), sym("sz")],
                  [sym("call-void"), "rt_w1s_io_err"],
                  [sym("ret"), [null]]
                ]
              ],
              [
                sym("let"),
                [[sym("totb"), sym("i64"), [sym("and"), [sym("+"), [sym("+"), 16n, sym("r")], 7n], -8n]]],
                [
                  sym("if"),
                  [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
                  [
                    sym("let*"),
                    [
                      [
                        sym("used_sb"),
                        sym("i64"),
                        [
                          sym("-"),
                          [sym("hp-get")],
                          [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 408n]], 0n]
                        ]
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
                        [sym("u>"), sym("used_sb"), sym("mlft")],
                        [sym("u>"), [sym("+"), sym("sz"), sym("totb")], [sym("-"), sym("mlft"), sym("used_sb")]]
                      ],
                      [
                        sym("progn"),
                        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 88n]], 0n, 0n],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 312n]], 0n, 0n],
                        [sym("call"), "rt_pal_munmap", sym("buf"), sym("sz")],
                        [sym("call-void"), "rt_sandbox_mem_err"],
                        [sym("ret"), [null]]
                      ]
                    ]
                  ]
                ],
                [
                  sym("let*"),
                  [
                    [sym("raw"), sym("i64"), [sym("call"), "rt_alloc", sym("totb")]],
                    [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("raw")]]
                  ],
                  [sym("store"), sym("i64"), sym("pp"), 0n, [sym("or"), [sym("shl"), sym("totb"), 8n], 248n]],
                  [sym("store"), sym("i64"), sym("pp"), 8n, sym("r")],
                  [
                    sym("if"),
                    [sym(">"), sym("r"), 0n],
                    [
                      sym("progn"),
                      [sym("store"), sym("i64"), sym("pp"), [sym("-"), sym("totb"), 8n], 0n],
                      [
                        sym("memcpy"),
                        [sym("i64->ptr"), [sym("+"), sym("raw"), 16n]],
                        [sym("i64->ptr"), sym("buf")],
                        sym("r")
                      ]
                    ]
                  ],
                  [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 88n]], 0n, 0n],
                  [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 312n]], 0n, 0n],
                  [sym("call"), "rt_pal_munmap", sym("buf"), sym("sz")],
                  [sym("ret"), [sym("i64->val"), [sym("or"), sym("raw"), 5n]]]
                ]
              ]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_b_sys_fd_write_bytes",
      [
        [sym("fdv"), sym("val")],
        [sym("buf"), sym("val")],
        [sym("offv"), sym("val")],
        [sym("lenv"), sym("val")]
      ],
      sym("->"),
      [sym("val")],
      [
        sym("let*"),
        [
          [sym("fd"), sym("i64"), [sym("call"), "rt_val_to_raw_i64", sym("fdv")]],
          [sym("off"), sym("i64"), [sym("call"), "rt_val_to_raw_i64", sym("offv")]],
          [sym("n"), sym("i64"), [sym("call"), "rt_val_to_raw_i64", sym("lenv")]]
        ],
        [sym("call-void"), "rt_w1s_chk_cap", [sym("if"), [sym("u<="), sym("fd"), 2n], 1n, 5n]],
        [
          sym("if"),
          [sym("or"), [sym("<"), sym("fd"), 0n], [sym(">"), sym("fd"), 2147483647n]],
          [sym("progn"), [sym("call-void"), "rt_w1s_io_err"], [sym("ret"), [null]]]
        ],
        [
          sym("let*"),
          [
            [sym("w"), sym("i64"), [sym("val->i64"), sym("buf")]],
            [sym("tg"), sym("i64"), [sym("and"), sym("w"), 7n]],
            [sym("obj"), sym("i64"), 0n]
          ],
          [
            sym("if"),
            [sym("=="), sym("tg"), 2n],
            [sym("set!"), sym("obj"), [sym("-"), sym("w"), 2n]],
            [
              sym("if"),
              [sym("=="), sym("tg"), 5n],
              [
                sym("let"),
                [[sym("o5"), sym("i64"), [sym("-"), sym("w"), 5n]]],
                [
                  sym("if"),
                  [sym("=="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("o5")], 0n], 248n], 248n],
                  [sym("set!"), sym("obj"), sym("o5")],
                  [sym("progn"), [sym("call-void"), "rt_err_type"], [sym("ret"), [null]]]
                ]
              ],
              [sym("progn"), [sym("call-void"), "rt_err_type"], [sym("ret"), [null]]]
            ]
          ],
          [
            sym("let"),
            [[sym("blen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj")], 8n]]],
            [
              sym("if"),
              [
                sym("or"),
                [sym("<"), sym("off"), 0n],
                [sym("<"), sym("n"), 0n],
                [sym(">"), sym("off"), sym("blen")],
                [sym(">"), sym("n"), [sym("-"), sym("blen"), sym("off")]]
              ],
              [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [null]]]
            ],
            [
              sym("let"),
              [[sym("sent"), sym("i64"), 0n]],
              [
                sym("while"),
                [sym("<"), sym("sent"), sym("n")],
                [
                  sym("let"),
                  [
                    [
                      sym("wrc"),
                      sym("i64"),
                      [
                        sym("call"),
                        "rt_pal_write",
                        sym("fd"),
                        [sym("+"), [sym("+"), sym("obj"), 16n], [sym("+"), sym("off"), sym("sent")]],
                        [sym("-"), sym("n"), sym("sent")]
                      ]
                    ]
                  ],
                  [sym("if"), [sym("=="), sym("wrc"), -4n], [sym("continue")]],
                  [
                    sym("if"),
                    [sym("<="), sym("wrc"), 0n],
                    [sym("progn"), [sym("call-void"), "rt_w1s_io_err"], [sym("ret"), [null]]]
                  ],
                  [sym("set!"), sym("sent"), [sym("+"), sym("sent"), sym("wrc")]]
                ]
              ],
              [sym("tailcall"), "rt_i64_to_val", sym("sent")]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_b_sys_mkdir",
      [[sym("path"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("call-void"), "rt_w1s_chk_cap", 4n],
      [sym("call-void"), "rt_w1s_str_check_no_nul", sym("path")],
      [
        sym("let"),
        [
          [
            sym("rc"),
            sym("i64"),
            [
              sym("sys"),
              sym("mkdirat"),
              -100n,
              [sym("+"), [sym("-"), [sym("val->i64"), sym("path")], 2n], 16n],
              493n
            ]
          ]
        ],
        [
          sym("ret"),
          [
            sym("if"),
            [sym("or"), [sym("=="), sym("rc"), 0n], [sym("=="), sym("rc"), -17n]],
            [sym("true")],
            [null]
          ]
        ]
      ]
    ]
  ];
}

/** Part 11 of the xa-air-rt-w1s-os-io-routines Alien-S routine bundle: 7 routines. */
// local
function xaAirRtW1sOsIoRoutinesPart11(): unknown {
  return [
    [
      sym("routine"),
      "rt_b_sys_rename",
      [[sym("src"), sym("val")], [sym("dst"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("call-void"), "rt_w1s_chk_cap", 4n],
      [sym("call-void"), "rt_w1s_str_check_no_nul", sym("src")],
      [sym("call-void"), "rt_w1s_str_check_no_nul", sym("dst")],
      [
        sym("let"),
        [
          [
            sym("rc"),
            sym("i64"),
            [
              sym("sys"),
              sym("renameat"),
              -100n,
              [sym("+"), [sym("-"), [sym("val->i64"), sym("src")], 2n], 16n],
              -100n,
              [sym("+"), [sym("-"), [sym("val->i64"), sym("dst")], 2n], 16n]
            ]
          ]
        ],
        [sym("ret"), [sym("if"), [sym("=="), sym("rc"), 0n], [sym("true")], [null]]]
      ]
    ],
    [
      sym("routine"),
      "rt_b_sys_unlink",
      [[sym("path"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("call-void"), "rt_w1s_chk_cap", 4n],
      [sym("call-void"), "rt_w1s_str_check_no_nul", sym("path")],
      [
        sym("let"),
        [
          [
            sym("rc"),
            sym("i64"),
            [
              sym("sys"),
              sym("unlinkat"),
              -100n,
              [sym("+"), [sym("-"), [sym("val->i64"), sym("path")], 2n], 16n],
              0n
            ]
          ]
        ],
        [sym("ret"), [sym("if"), [sym("=="), sym("rc"), 0n], [sym("true")], [null]]]
      ]
    ],
    [
      sym("routine"),
      "rt_b_sys_readdir",
      [[sym("path"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("call-void"), "rt_w1s_chk_cap", 2n],
      [sym("call-void"), "rt_w1s_str_check_no_nul", sym("path")],
      [
        sym("impl"),
        [
          sym("apple"),
          [
            sym("tailcall"),
            "rt_pal_dir_list",
            [sym("+"), [sym("-"), [sym("val->i64"), sym("path")], 2n], 16n]
          ]
        ],
        [sym("portable")]
      ],
      [
        sym("let*"),
        [
          [sym("oflags"), sym("i64"), [sym("if"), [sym("=="), [sym("arch-id")], 1n], 540672n, 589824n]],
          [
            sym("fd"),
            sym("i64"),
            [
              sym("sys"),
              sym("openat"),
              -100n,
              [sym("+"), [sym("-"), [sym("val->i64"), sym("path")], 2n], 16n],
              sym("oflags"),
              0n
            ]
          ]
        ],
        [sym("if"), [sym("<"), sym("fd"), 0n], [sym("ret"), [null]]],
        [
          sym("let"),
          [
            [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
            [sym("buf_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 4096n]]],
            [sym("acc"), sym("val"), [null]]
          ],
          [
            sym("store"),
            sym("i64"),
            [sym("i64->ptr"), [sym("+"), sym("tc"), 65520n]],
            0n,
            [sym("+"), sym("fd"), 1n]
          ],
          [
            sym("while"),
            [sym("=="), 1n, 1n],
            [
              sym("let"),
              [[sym("nread"), sym("i64"), [sym("sys"), sym("getdents64"), sym("fd"), sym("buf_i"), 4096n]]],
              [sym("if"), [sym("=="), sym("nread"), -4n], [sym("continue")]],
              [sym("if"), [sym("<="), sym("nread"), 0n], [sym("break")]],
              [
                sym("let"),
                [[sym("pos"), sym("i64"), 0n]],
                [
                  sym("while"),
                  [sym("<"), sym("pos"), sym("nread")],
                  [
                    sym("let*"),
                    [
                      [sym("ent"), sym("i64"), [sym("+"), sym("buf_i"), sym("pos")]],
                      [
                        sym("b0"),
                        sym("i64"),
                        [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("ent")], 16n]]
                      ],
                      [
                        sym("b1"),
                        sym("i64"),
                        [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("ent")], 17n]]
                      ],
                      [sym("reclen"), sym("i64"), [sym("or"), sym("b0"), [sym("shl"), sym("b1"), 8n]]]
                    ],
                    [sym("if"), [sym("<="), sym("reclen"), 0n], [sym("break")]],
                    [sym("set!"), sym("pos"), [sym("+"), sym("pos"), sym("reclen")]],
                    [
                      sym("let*"),
                      [
                        [sym("name_p"), sym("i64"), [sym("+"), sym("ent"), 19n]],
                        [
                          sym("c0"),
                          sym("i64"),
                          [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("name_p")], 0n]]
                        ],
                        [sym("skip"), sym("i64"), 0n]
                      ],
                      [
                        sym("if"),
                        [sym("=="), sym("c0"), 46n],
                        [
                          sym("let"),
                          [
                            [
                              sym("c1"),
                              sym("i64"),
                              [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("name_p")], 1n]]
                            ]
                          ],
                          [
                            sym("if"),
                            [sym("=="), sym("c1"), 0n],
                            [sym("set!"), sym("skip"), 1n],
                            [
                              sym("if"),
                              [
                                sym("and"),
                                [sym("=="), sym("c1"), 46n],
                                [
                                  sym("=="),
                                  [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("name_p")], 2n]],
                                  0n
                                ]
                              ],
                              [sym("set!"), sym("skip"), 1n]
                            ]
                          ]
                        ]
                      ],
                      [
                        sym("if"),
                        [sym("=="), sym("skip"), 0n],
                        [
                          sym("let"),
                          [[sym("s"), sym("val"), [sym("call"), "rt_w1s_str_from_cstr", sym("name_p")]]],
                          [sym("set!"), sym("acc"), [sym("call"), "rt_b_cons", sym("s"), sym("acc")]]
                        ]
                      ]
                    ]
                  ]
                ]
              ]
            ]
          ],
          [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 65520n]], 0n, 0n],
          [sym("sys-void"), sym("close"), sym("fd")],
          [sym("ret"), sym("acc")]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1s_close_gt2",
      [[sym("fd"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [sym("if"), [sym(">"), sym("fd"), 2n], [sym("sys-void"), sym("close"), sym("fd")]]
    ],
    [
      sym("routine"),
      "rt_w1s_exec_fail_p",
      [[sym("rc"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("if"),
        [
          sym("or"),
          [sym("=="), sym("rc"), -2n],
          [sym("=="), sym("rc"), -13n],
          [sym("=="), sym("rc"), -8n],
          [sym("=="), sym("rc"), -20n],
          [sym("=="), sym("rc"), -40n]
        ],
        [sym("ret"), 1n]
      ],
      [
        sym("if"),
        [
          sym("or"),
          [sym("=="), sym("rc"), -36n],
          [sym("=="), sym("rc"), -21n],
          [sym("=="), sym("rc"), -7n],
          [sym("=="), sym("rc"), -26n],
          [sym("=="), sym("rc"), -5n]
        ],
        [sym("ret"), 1n]
      ],
      [sym("ret"), 0n]
    ],
    [
      sym("routine"),
      "rt_w1s_exec_fail_text",
      [[sym("buf"), sym("i64")], [sym("cap"), sym("i64")], [sym("cmd0"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("let"),
        [[sym("clen"), sym("i64"), 0n], [sym("has_slash"), sym("i64"), 0n], [sym("n"), sym("i64"), 0n]],
        [
          sym("while"),
          [sym("<"), sym("clen"), 4096n],
          [
            sym("let"),
            [
              [
                sym("c"),
                sym("i64"),
                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("cmd0")], sym("clen")]]
              ]
            ],
            [sym("if"), [sym("=="), sym("c"), 0n], [sym("break")]],
            [sym("if"), [sym("=="), sym("c"), 47n], [sym("set!"), sym("has_slash"), 1n]]
          ],
          [sym("set!"), sym("clen"), [sym("+"), sym("clen"), 1n]]
        ],
        [
          sym("let*"),
          [
            [sym("pre"), sym("i64"), [sym("-"), [sym("val->i64"), [sym("data"), "rt_d_w1s_sexec_pre"]], 2n]],
            [
              sym("post"),
              sym("i64"),
              [
                sym("-"),
                [
                  sym("val->i64"),
                  [
                    sym("if"),
                    [sym("!="), sym("has_slash"), 0n],
                    [sym("data"), "rt_d_w1s_sexec_post2"],
                    [sym("data"), "rt_d_w1s_sexec_post"]
                  ]
                ],
                2n
              ]
            ],
            [sym("prel"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pre")], 8n]],
            [sym("postl"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("post")], 8n]]
          ],
          [
            sym("if"),
            [
              sym(">"),
              [sym("+"), [sym("+"), sym("prel"), sym("clen")], [sym("+"), sym("postl"), 1n]],
              sym("cap")
            ],
            [sym("ret"), 0n]
          ],
          [
            sym("memcpy"),
            [sym("i64->ptr"), sym("buf")],
            [sym("i64->ptr"), [sym("+"), sym("pre"), 16n]],
            sym("prel")
          ],
          [sym("set!"), sym("n"), sym("prel")],
          [
            sym("memcpy"),
            [sym("i64->ptr"), [sym("+"), sym("buf"), sym("n")]],
            [sym("i64->ptr"), sym("cmd0")],
            sym("clen")
          ],
          [sym("set!"), sym("n"), [sym("+"), sym("n"), sym("clen")]],
          [
            sym("memcpy"),
            [sym("i64->ptr"), [sym("+"), sym("buf"), sym("n")]],
            [sym("i64->ptr"), [sym("+"), sym("post"), 16n]],
            sym("postl")
          ],
          [sym("set!"), sym("n"), [sym("+"), sym("n"), sym("postl")]],
          [
            sym("store"),
            sym("i8"),
            [sym("i64->ptr"), [sym("+"), sym("buf"), sym("n")]],
            0n,
            [sym("trunc"), sym("i8"), 10n]
          ],
          [sym("ret"), [sym("+"), sym("n"), 1n]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1s_exec_try_pfx",
      [
        [sym("pfx"), sym("val")],
        [sym("cmd_cstr"), sym("i64")],
        [sym("pbuf"), sym("i64")],
        [sym("av_ptr"), sym("i64")],
        [sym("envp"), sym("i64")]
      ],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("po"), sym("i64"), [sym("-"), [sym("val->i64"), sym("pfx")], 2n]],
          [sym("plen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("po")], 8n]],
          [sym("clen"), sym("i64"), 0n]
        ],
        [
          sym("while"),
          [
            sym("!="),
            [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("cmd_cstr")], sym("clen")]],
            0n
          ],
          [sym("set!"), sym("clen"), [sym("+"), sym("clen"), 1n]]
        ],
        [sym("if"), [sym("u>="), [sym("+"), sym("plen"), sym("clen"), 1n], 512n], [sym("ret")]],
        [
          sym("memcpy"),
          [sym("i64->ptr"), sym("pbuf")],
          [sym("i64->ptr"), [sym("+"), sym("po"), 16n]],
          sym("plen")
        ],
        [
          sym("memcpy"),
          [sym("i64->ptr"), [sym("+"), sym("pbuf"), sym("plen")]],
          [sym("i64->ptr"), sym("cmd_cstr")],
          [sym("+"), sym("clen"), 1n]
        ],
        [sym("sys-void"), sym("execve"), sym("pbuf"), sym("av_ptr"), sym("envp")]
      ]
    ]
  ];
}

/**
 * Part 12 of the xa-air-rt-w1s-os-io-routines Alien-S routine bundle: the argv builder shared by sys-exec and
 * proc-spawn, then the oversized `rt_b_sys_exec` factored via xa-air-rt-w1s-rt-b-sys-exec-form.
 */
// local
function xaAirRtW1sOsIoRoutinesPart12(): unknown {
  return cons(
    [
      sym("routine"),
      "rt_w1s_argv_build",
      [[sym("argv"), sym("val")], [sym("stk"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [
        sym("let"),
        [[sym("cur"), sym("val"), sym("argv")], [sym("argc"), sym("i64"), 0n], [sym("tot"), sym("i64"), 0n]],
        [
          sym("while"),
          [sym("=="), [sym("and"), [sym("val->i64"), sym("cur")], 7n], 1n],
          [
            sym("if"),
            [sym(">="), sym("argc"), 1048576n],
            [
              sym("progn"),
              [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w1s_argv_big"]],
              [sym("ret"), 0n]
            ]
          ],
          [
            sym("let"),
            [
              [
                sym("elem"),
                sym("val"),
                [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cur")], 1n]], 8n]
              ]
            ],
            [sym("call-void"), "rt_w1s_str_check_no_nul", sym("elem")],
            [
              sym("set!"),
              sym("tot"),
              [
                sym("+"),
                [
                  sym("+"),
                  sym("tot"),
                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("elem")], 2n]], 8n]
                ],
                1n
              ]
            ],
            [
              sym("if"),
              [sym(">"), sym("tot"), 16777216n],
              [
                sym("progn"),
                [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w1s_argv_bytes"]],
                [sym("ret"), 0n]
              ]
            ]
          ],
          [sym("set!"), sym("argc"), [sym("+"), sym("argc"), 1n]],
          [
            sym("set!"),
            sym("cur"),
            [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cur")], 1n]], 16n]
          ]
        ],
        [
          sym("if"),
          [sym("!="), [sym("val->i64"), sym("cur")], 7n],
          [sym("progn"), [sym("call-void"), "rt_err_pair"], [sym("ret"), 0n]]
        ],
        [
          sym("let"),
          [[sym("buf"), sym("i64"), sym("stk")]],
          [
            sym("if"),
            [sym(">"), sym("argc"), 256n],
            [
              sym("let"),
              [
                [
                  sym("hb"),
                  sym("val"),
                  [sym("call"), "rt_str_alloc", [sym("shl"), [sym("+"), sym("argc"), 1n], 3n]]
                ]
              ],
              [sym("set!"), sym("buf"), [sym("+"), [sym("-"), [sym("val->i64"), sym("hb")], 2n], 16n]]
            ]
          ],
          [
            sym("let"),
            [[sym("c2"), sym("val"), sym("argv")], [sym("i"), sym("i64"), 0n]],
            [
              sym("while"),
              [sym("<"), sym("i"), sym("argc")],
              [
                sym("storex"),
                sym("i64"),
                [sym("i64->ptr"), sym("buf")],
                sym("i"),
                8n,
                0n,
                [
                  sym("+"),
                  [
                    sym("-"),
                    [
                      sym("val->i64"),
                      [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("c2")], 1n]], 8n]
                    ],
                    2n
                  ],
                  16n
                ]
              ],
              [
                sym("set!"),
                sym("c2"),
                [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("c2")], 1n]], 16n]
              ],
              [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
            ]
          ],
          [sym("storex"), sym("i64"), [sym("i64->ptr"), sym("buf")], sym("argc"), 8n, 0n, 0n],
          [sym("ret"), sym("buf")]
        ]
      ]
    ],
    [xaAirRtW1sRtBSysExecForm()]
  );
}

/** Assembles the os-io-routines Alien-S v2 routine bundle by appending its 12 decomposed parts. */
export function xaAirRtW1sOsIoRoutines(): unknown {
  return append(
    xaAirRtW1sOsIoRoutinesPart01(),
    xaAirRtW1sOsIoRoutinesPart02(),
    xaAirRtW1sOsIoRoutinesPart03(),
    xaAirRtW1sOsIoRoutinesPart04(),
    xaAirRtW1sOsIoRoutinesPart05(),
    xaAirRtW1sOsIoRoutinesPart06(),
    xaAirRtW1sOsIoRoutinesPart07(),
    xaAirRtW1sOsIoRoutinesPart08(),
    xaAirRtW1sOsIoRoutinesPart09(),
    xaAirRtW1sOsIoRoutinesPart10(),
    xaAirRtW1sOsIoRoutinesPart11(),
    xaAirRtW1sOsIoRoutinesPart12()
  );
}

/** Part 1 of the xa-air-rt-w1s-unix-routines Alien-S routine bundle: 8 routines. */
// local
function xaAirRtW1sUnixRoutinesPart01(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1s_ux_sb_chk",
      null,
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [sym("tailcall"), "rt_w1s_chk_cap", 8n]
    ],
    [
      sym("routine"),
      "rt_w1s_sb_fits",
      [[sym("need"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("if"), [sym("!="), [sym("tc-load"), sym("sandbox")], 2n], [sym("ret"), 1n]],
      [
        sym("let*"),
        [
          [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
          [
            sym("used_sb"),
            sym("i64"),
            [
              sym("-"),
              [sym("hp-get")],
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 408n]], 0n]
            ]
          ],
          [
            sym("mlft"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 336n]], 0n]
          ]
        ],
        [
          sym("ret"),
          [
            sym("if"),
            [
              sym("or"),
              [sym("u>"), sym("used_sb"), sym("mlft")],
              [sym("u>"), sym("need"), [sym("-"), sym("mlft"), sym("used_sb")]]
            ],
            0n,
            1n
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1s_ux_lock",
      null,
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("lp"), sym("ptr"), [sym("i64->ptr"), [sym("sym-addr"), "rt_ux_fd_lock"]]],
          [sym("lkp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 432n]]]
        ],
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
        ],
        [
          sym("store"),
          sym("i64"),
          sym("lkp"),
          0n,
          [sym("or"), [sym("load"), sym("i64"), sym("lkp"), 0n], 16n]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1s_ux_unlock",
      null,
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("lkp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 432n]]]],
        [
          sym("store"),
          sym("i64"),
          sym("lkp"),
          0n,
          [sym("and"), [sym("load"), sym("i64"), sym("lkp"), 0n], -17n]
        ],
        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_ux_fd_lock"]], 0n, 0n]
      ]
    ],
    [
      sym("routine"),
      "rt_w1s_ux_fd_publish",
      [[sym("fd"), sym("i64")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [sym("or"), [sym("<"), sym("fd"), 0n], [sym("u>="), sym("fd"), 4096n]],
        [
          sym("progn"),
          [sym("if"), [sym(">="), sym("fd"), 0n], [sym("sys-void"), sym("close"), sym("fd")]],
          [sym("ret"), [null]]
        ]
      ],
      [sym("call-void"), "rt_w1s_ux_lock"],
      [
        sym("let*"),
        [
          [sym("gp"), sym("ptr"), [sym("i64->ptr"), [sym("sym-addr"), "rt_ux_fd_generation"]]],
          [sym("gen"), sym("i64"), [sym("load"), sym("i64"), sym("gp"), 0n]]
        ],
        [
          sym("if"),
          [sym("u>="), sym("gen"), 281474976710655n],
          [
            sym("progn"),
            [sym("call-void"), "rt_w1s_ux_unlock"],
            [sym("sys-void"), sym("close"), sym("fd")],
            [sym("ret"), [null]]
          ]
        ],
        [sym("set!"), sym("gen"), [sym("+"), sym("gen"), 1n]],
        [sym("store"), sym("i64"), sym("gp"), 0n, sym("gen")],
        [
          sym("let"),
          [[sym("handle"), sym("i64"), [sym("or"), [sym("shl"), sym("gen"), 12n], sym("fd")]]],
          [
            sym("storex"),
            sym("i64"),
            [sym("i64->ptr"), [sym("sym-addr"), "rt_unix_fd_tab"]],
            sym("fd"),
            8n,
            0n,
            sym("handle")
          ],
          [sym("call-void"), "rt_w1s_ux_unlock"],
          [sym("ret"), [sym("fix-word"), [sym("shl"), sym("handle"), 3n]]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1s_ux_fd_get",
      [[sym("handle_i"), sym("i64")], [sym("remove_p"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("if"), [sym("<"), sym("handle_i"), 4096n], [sym("ret"), -1n]],
      [
        sym("let"),
        [[sym("fd"), sym("i64"), [sym("and"), sym("handle_i"), 4095n]]],
        [sym("call-void"), "rt_w1s_ux_lock"],
        [
          sym("let*"),
          [
            [sym("tab"), sym("ptr"), [sym("i64->ptr"), [sym("sym-addr"), "rt_unix_fd_tab"]]],
            [sym("cur"), sym("i64"), [sym("loadx"), sym("i64"), sym("tab"), sym("fd"), 8n, 0n]]
          ],
          [
            sym("if"),
            [sym("!="), sym("cur"), sym("handle_i")],
            [sym("progn"), [sym("call-void"), "rt_w1s_ux_unlock"], [sym("ret"), -1n]]
          ],
          [
            sym("if"),
            [sym("!="), sym("remove_p"), 0n],
            [
              sym("progn"),
              [sym("storex"), sym("i64"), sym("tab"), sym("fd"), 8n, 0n, 0n],
              [sym("call-void"), "rt_w1s_ux_unlock"],
              [sym("ret"), sym("fd")]
            ],
            [
              sym("let"),
              [[sym("dupfd"), sym("i64"), [sym("sys"), sym("fcntl"), sym("fd"), 1030n, 0n]]],
              [sym("call-void"), "rt_w1s_ux_unlock"],
              [sym("ret"), sym("dupfd")]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1s_fill_sockaddr",
      [[sym("addr"), sym("i64")], [sym("path"), sym("val")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [sym("memset"), [sym("i64->ptr"), sym("addr")], 0n, 112n],
      [sym("store"), sym("i16"), [sym("i64->ptr"), sym("addr")], 0n, [sym("trunc"), sym("i16"), 1n]],
      [
        sym("let*"),
        [
          [sym("po"), sym("i64"), [sym("-"), [sym("val->i64"), sym("path")], 2n]],
          [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("po")], 8n]]
        ],
        [
          sym("if"),
          [sym(">"), sym("slen"), 0n],
          [
            sym("memcpy"),
            [sym("i64->ptr"), [sym("+"), sym("addr"), 2n]],
            [sym("i64->ptr"), [sym("+"), sym("po"), 16n]],
            sym("slen")
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1s_now_ns",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("ts"), sym("ptr"), [sym("alloca"), 16n]],
          [sym("rc"), sym("i64"), [sym("sys"), sym("clock_gettime"), 1n, [sym("ptr->i64"), sym("ts")]]]
        ],
        [sym("if"), [sym("<"), sym("rc"), 0n], [sym("ret"), sym("rc")]],
        [
          sym("ret"),
          [
            sym("+"),
            [sym("*"), [sym("load"), sym("i64"), sym("ts"), 0n], 1000000000n],
            [sym("load"), sym("i64"), sym("ts"), 8n]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1s_ppoll_fd",
      [[sym("fd"), sym("i64")], [sym("events"), sym("i64")], [sym("tmo_ns"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("pfd"), sym("ptr"), [sym("alloca"), 8n]], [sym("ts"), sym("ptr"), [sym("alloca"), 16n]]],
        [sym("store"), sym("i32"), sym("pfd"), 0n, [sym("trunc"), sym("i32"), sym("fd")]],
        [sym("store"), sym("i16"), sym("pfd"), 4n, [sym("trunc"), sym("i16"), sym("events")]],
        [sym("store"), sym("i16"), sym("pfd"), 6n, [sym("trunc"), sym("i16"), 0n]],
        [sym("store"), sym("i64"), sym("ts"), 0n, [sym("sdiv"), sym("tmo_ns"), 1000000000n]],
        [sym("store"), sym("i64"), sym("ts"), 8n, [sym("srem"), sym("tmo_ns"), 1000000000n]],
        [
          sym("ret"),
          [sym("sys"), sym("ppoll"), [sym("ptr->i64"), sym("pfd")], 1n, [sym("ptr->i64"), sym("ts")], 0n, 8n]
        ]
      ]
    ]
  ];
}

/** Part 2 of the xa-air-rt-w1s-unix-routines Alien-S routine bundle: 3 routines. */
// local
function xaAirRtW1sUnixRoutinesPart02(): unknown {
  return [
    [
      sym("routine"),
      "rt_b_unix_listen",
      [[sym("path"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("call-void"), "rt_w1s_ux_sb_chk"],
      [
        sym("let"),
        [[sym("w"), sym("i64"), [sym("val->i64"), sym("path")]]],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("w"), 7n], 2n],
          [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [null]]]
        ],
        [
          sym("let"),
          [
            [
              sym("slen"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 2n]], 8n]
            ]
          ],
          [
            sym("if"),
            [sym("or"), [sym("<"), sym("slen"), 1n], [sym(">"), sym("slen"), 107n]],
            [sym("ret"), [null]]
          ],
          [sym("call-void"), "rt_w1s_str_check_no_nul", sym("path")],
          [
            sym("let"),
            [[sym("sfd"), sym("i64"), [sym("sys"), sym("socket"), 1n, 524289n, 0n]]],
            [sym("if"), [sym("<"), sym("sfd"), 0n], [sym("ret"), [null]]],
            [
              sym("if"),
              [sym("u>="), sym("sfd"), 4096n],
              [sym("progn"), [sym("sys-void"), sym("close"), sym("sfd")], [sym("ret"), [null]]]
            ],
            [
              sym("let"),
              [
                [sym("sa"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 112n]]],
                [sym("st"), sym("ptr"), [sym("alloca"), 48n]],
                [sym("path_cstr"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("path")], 2n], 16n]]
              ],
              [sym("call-void"), "rt_w1s_fill_sockaddr", sym("sa"), sym("path")],
              [
                sym("if"),
                [sym("<"), [sym("sys"), sym("bind"), sym("sfd"), sym("sa"), 110n], 0n],
                [sym("progn"), [sym("sys-void"), sym("close"), sym("sfd")], [sym("ret"), [null]]]
              ],
              [
                sym("if"),
                [sym("<"), [sym("call"), "rt_w1s_stat_path", sym("path_cstr"), 1n, sym("st")], 0n],
                [sym("progn"), [sym("sys-void"), sym("close"), sym("sfd")], [sym("ret"), [null]]]
              ],
              [
                sym("let*"),
                [
                  [sym("mode"), sym("i64"), [sym("load"), sym("i64"), sym("st"), 0n]],
                  [sym("ino"), sym("i64"), [sym("load"), sym("i64"), sym("st"), 24n]],
                  [sym("dev"), sym("i64"), [sym("load"), sym("i64"), sym("st"), 32n]]
                ],
                [
                  sym("if"),
                  [sym("!="), [sym("and"), sym("mode"), 61440n], 49152n],
                  [sym("progn"), [sym("sys-void"), sym("close"), sym("sfd")], [sym("ret"), [null]]]
                ],
                [
                  sym("if"),
                  [
                    sym("or"),
                    [sym("<"), [sym("sys"), sym("fchmodat"), -100n, sym("path_cstr"), 384n, 0n], 0n],
                    [sym("<"), [sym("sys"), sym("listen"), sym("sfd"), 16n], 0n]
                  ],
                  [
                    sym("progn"),
                    [
                      sym("if"),
                      [sym("=="), [sym("call"), "rt_w1s_stat_path", sym("path_cstr"), 1n, sym("st")], 0n],
                      [
                        sym("let"),
                        [
                          [sym("cur_mode"), sym("i64"), [sym("load"), sym("i64"), sym("st"), 0n]],
                          [sym("cur_ino"), sym("i64"), [sym("load"), sym("i64"), sym("st"), 24n]],
                          [sym("cur_dev"), sym("i64"), [sym("load"), sym("i64"), sym("st"), 32n]]
                        ],
                        [
                          sym("if"),
                          [
                            sym("and"),
                            [sym("=="), [sym("and"), sym("cur_mode"), 61440n], 49152n],
                            [sym("=="), sym("cur_ino"), sym("ino")],
                            [sym("=="), sym("cur_dev"), sym("dev")]
                          ],
                          [sym("sys-void"), sym("unlinkat"), -100n, sym("path_cstr"), 0n]
                        ]
                      ]
                    ],
                    [sym("sys-void"), sym("close"), sym("sfd")],
                    [sym("ret"), [null]]
                  ]
                ],
                [
                  sym("let"),
                  [[sym("pub"), sym("val"), [sym("call"), "rt_w1s_ux_fd_publish", sym("sfd")]]],
                  [
                    sym("if"),
                    [sym("=="), [sym("val->i64"), sym("pub")], 7n],
                    [
                      sym("let"),
                      [[sym("pc2"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("path")], 2n], 16n]]],
                      [
                        sym("if"),
                        [sym("=="), [sym("call"), "rt_w1s_stat_path", sym("pc2"), 1n, sym("st")], 0n],
                        [
                          sym("let"),
                          [
                            [sym("cur_mode"), sym("i64"), [sym("load"), sym("i64"), sym("st"), 0n]],
                            [sym("cur_ino"), sym("i64"), [sym("load"), sym("i64"), sym("st"), 24n]],
                            [sym("cur_dev"), sym("i64"), [sym("load"), sym("i64"), sym("st"), 32n]]
                          ],
                          [
                            sym("if"),
                            [
                              sym("and"),
                              [sym("=="), [sym("and"), sym("cur_mode"), 61440n], 49152n],
                              [sym("=="), sym("cur_ino"), sym("ino")],
                              [sym("=="), sym("cur_dev"), sym("dev")]
                            ],
                            [sym("sys-void"), sym("unlinkat"), -100n, sym("pc2"), 0n]
                          ]
                        ]
                      ]
                    ]
                  ],
                  [sym("ret"), sym("pub")]
                ]
              ]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_b_unix_connect",
      [[sym("path"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("call-void"), "rt_w1s_ux_sb_chk"],
      [
        sym("let"),
        [[sym("w"), sym("i64"), [sym("val->i64"), sym("path")]]],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("w"), 7n], 2n],
          [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [null]]]
        ],
        [
          sym("let"),
          [
            [
              sym("slen"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 2n]], 8n]
            ]
          ],
          [
            sym("if"),
            [sym("or"), [sym("<"), sym("slen"), 1n], [sym(">"), sym("slen"), 107n]],
            [sym("ret"), [null]]
          ],
          [sym("call-void"), "rt_w1s_str_check_no_nul", sym("path")],
          [
            sym("let"),
            [[sym("sfd"), sym("i64"), [sym("sys"), sym("socket"), 1n, 524289n, 0n]]],
            [sym("if"), [sym("<"), sym("sfd"), 0n], [sym("ret"), [null]]],
            [
              sym("if"),
              [sym("u>="), sym("sfd"), 4096n],
              [sym("progn"), [sym("sys-void"), sym("close"), sym("sfd")], [sym("ret"), [null]]]
            ],
            [
              sym("let"),
              [[sym("sa"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 112n]]], [sym("rc"), sym("i64"), -4n]],
              [sym("call-void"), "rt_w1s_fill_sockaddr", sym("sa"), sym("path")],
              [
                sym("while"),
                [sym("=="), sym("rc"), -4n],
                [sym("set!"), sym("rc"), [sym("sys"), sym("connect"), sym("sfd"), sym("sa"), 110n]]
              ],
              [
                sym("if"),
                [sym("<"), sym("rc"), 0n],
                [sym("progn"), [sym("sys-void"), sym("close"), sym("sfd")], [sym("ret"), [null]]]
              ],
              [sym("tailcall"), "rt_w1s_ux_fd_publish", sym("sfd")]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_b_unix_accept",
      [[sym("h"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("call-void"), "rt_w1s_ux_sb_chk"],
      [sym("call-void"), "rt_w1s_helper_reap", 100n],
      [
        sym("let"),
        [[sym("hw"), sym("i64"), [sym("val->i64"), sym("h")]]],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("hw"), 7n], 0n],
          [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [null]]]
        ],
        [
          sym("let"),
          [[sym("lfd"), sym("i64"), [sym("call"), "rt_w1s_ux_fd_get", [sym("sar"), sym("hw"), 3n], 0n]]],
          [sym("if"), [sym("<"), sym("lfd"), 0n], [sym("ret"), [null]]],
          [
            sym("let"),
            [[sym("cfd"), sym("i64"), -4n]],
            [
              sym("while"),
              [sym("=="), sym("cfd"), -4n],
              [sym("set!"), sym("cfd"), [sym("sys"), sym("accept4"), sym("lfd"), 0n, 0n, 524288n]]
            ],
            [sym("sys-void"), sym("close"), sym("lfd")],
            [sym("if"), [sym("<"), sym("cfd"), 0n], [sym("ret"), [null]]],
            [sym("tailcall"), "rt_w1s_ux_fd_publish", sym("cfd")]
          ]
        ]
      ]
    ]
  ];
}

/** Part 3 of the xa-air-rt-w1s-unix-routines Alien-S routine bundle: 1 routines. */
// local
function xaAirRtW1sUnixRoutinesPart03(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1s_ux_read_line_impl",
      [[sym("h"), sym("val")], [sym("max_b"), sym("i64")], [sym("tmo_ms"), sym("i64")]],
      sym("->"),
      [sym("val")],
      [sym("call-void"), "rt_w1s_ux_sb_chk"],
      [
        sym("let"),
        [[sym("hw"), sym("i64"), [sym("val->i64"), sym("h")]]],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("hw"), 7n], 0n],
          [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [null]]]
        ],
        [
          sym("let"),
          [[sym("fd"), sym("i64"), [sym("call"), "rt_w1s_ux_fd_get", [sym("sar"), sym("hw"), 3n], 0n]]],
          [sym("if"), [sym("<"), sym("fd"), 0n], [sym("ret"), [null]]],
          [
            sym("let"),
            [[sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]], [sym("deadline"), sym("i64"), -1n]],
            [
              sym("store"),
              sym("i64"),
              [sym("i64->ptr"), [sym("+"), sym("tc"), 65520n]],
              0n,
              [sym("+"), sym("fd"), 1n]
            ],
            [
              sym("if"),
              [sym(">="), sym("tmo_ms"), 0n],
              [
                sym("let"),
                [[sym("now"), sym("i64"), [sym("call"), "rt_w1s_now_ns"]]],
                [
                  sym("if"),
                  [sym("<"), sym("now"), 0n],
                  [
                    sym("progn"),
                    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 65520n]], 0n, 0n],
                    [sym("sys-void"), sym("close"), sym("fd")],
                    [sym("ret"), [null]]
                  ]
                ],
                [
                  sym("let-mv"),
                  [[sym("dl"), sym("i64")], [sym("ovf"), sym("b1")]],
                  [sym("add-ovf"), sym("now"), [sym("*"), sym("tmo_ms"), 1000000n]],
                  [
                    sym("if"),
                    sym("ovf"),
                    [
                      sym("progn"),
                      [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 65520n]], 0n, 0n],
                      [sym("sys-void"), sym("close"), sym("fd")],
                      [sym("ret"), [null]]
                    ]
                  ],
                  [sym("set!"), sym("deadline"), sym("dl")]
                ]
              ]
            ],
            [
              sym("let*"),
              [
                [
                  sym("cap"),
                  sym("i64"),
                  [sym("if"), [sym(">="), sym("tmo_ms"), 0n], [sym("+"), sym("max_b"), 1n], sym("max_b")]
                ],
                [sym("buf"), sym("i64"), 0n],
                [sym("sbuf"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 4096n]]]
              ],
              [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 88n]], 0n, 0n],
              [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 312n]], 0n, 0n],
              [
                sym("let"),
                [
                  [sym("n"), sym("i64"), 0n],
                  [sym("got"), sym("i64"), 0n],
                  [sym("failed"), sym("i64"), 0n],
                  [sym("peek_buf"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 4096n]]],
                  [sym("pflags"), sym("i64"), [sym("if"), [sym(">="), sym("deadline"), 0n], 66n, 2n]]
                ],
                [
                  sym("while"),
                  [sym("=="), 1n, 1n],
                  [
                    sym("if"),
                    [sym(">="), sym("deadline"), 0n],
                    [
                      sym("let"),
                      [[sym("left"), sym("i64"), [sym("-"), sym("deadline"), [sym("call"), "rt_w1s_now_ns"]]]],
                      [
                        sym("if"),
                        [sym("<="), sym("left"), 0n],
                        [sym("progn"), [sym("set!"), sym("failed"), 1n], [sym("break")]]
                      ]
                    ]
                  ],
                  [
                    sym("if"),
                    [sym("u>="), sym("n"), sym("cap")],
                    [sym("progn"), [sym("set!"), sym("failed"), 1n], [sym("break")]]
                  ],
                  [
                    sym("let*"),
                    [
                      [sym("rem_cap"), sym("i64"), [sym("-"), sym("cap"), sym("n")]],
                      [sym("want"), sym("i64"), [sym("if"), [sym(">"), sym("rem_cap"), 4096n], 4096n, sym("rem_cap")]],
                      [
                        sym("rc"),
                        sym("i64"),
                        [sym("sys"), sym("recvfrom"), sym("fd"), sym("peek_buf"), sym("want"), sym("pflags"), 0n, 0n]
                      ]
                    ],
                    [sym("if"), [sym("=="), sym("rc"), -4n], [sym("continue")]],
                    [
                      sym("if"),
                      [sym("and"), [sym(">="), sym("deadline"), 0n], [sym("=="), sym("rc"), -11n]],
                      [
                        sym("let"),
                        [[sym("left"), sym("i64"), [sym("-"), sym("deadline"), [sym("call"), "rt_w1s_now_ns"]]]],
                        [
                          sym("if"),
                          [sym("<="), sym("left"), 0n],
                          [sym("progn"), [sym("set!"), sym("failed"), 1n], [sym("break")]]
                        ],
                        [
                          sym("let"),
                          [[sym("prc"), sym("i64"), [sym("call"), "rt_w1s_ppoll_fd", sym("fd"), 1n, sym("left")]]],
                          [
                            sym("if"),
                            [sym("or"), [sym("=="), sym("prc"), -4n], [sym(">"), sym("prc"), 0n]],
                            [sym("continue")]
                          ],
                          [sym("set!"), sym("failed"), 1n],
                          [sym("break")]
                        ]
                      ]
                    ],
                    [
                      sym("if"),
                      [sym("<"), sym("rc"), 0n],
                      [sym("progn"), [sym("set!"), sym("failed"), 1n], [sym("break")]]
                    ],
                    [
                      sym("if"),
                      [sym("=="), sym("rc"), 0n],
                      [
                        sym("progn"),
                        [sym("if"), [sym(">="), sym("deadline"), 0n], [sym("set!"), sym("failed"), 1n]],
                        [sym("break")]
                      ]
                    ],
                    [
                      sym("let"),
                      [[sym("j"), sym("i64"), 0n], [sym("found_nl"), sym("i64"), 0n]],
                      [
                        sym("while"),
                        [sym("<"), sym("j"), sym("rc")],
                        [
                          sym("if"),
                          [
                            sym("=="),
                            [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("peek_buf")], sym("j")]],
                            10n
                          ],
                          [sym("progn"), [sym("set!"), sym("found_nl"), 1n], [sym("break")]]
                        ],
                        [sym("set!"), sym("j"), [sym("+"), sym("j"), 1n]]
                      ],
                      [
                        sym("let"),
                        [
                          [
                            sym("consume"),
                            sym("i64"),
                            [sym("if"), [sym("!="), sym("found_nl"), 0n], [sym("+"), sym("j"), 1n], sym("rc")]
                          ],
                          [sym("cflags"), sym("i64"), [sym("if"), [sym(">="), sym("deadline"), 0n], 64n, 0n]],
                          [sym("off"), sym("i64"), 0n],
                          [sym("c_err"), sym("i64"), 0n]
                        ],
                        [
                          sym("if"),
                          [sym("and"), [sym("=="), sym("buf"), 0n], [sym(">"), [sym("+"), sym("n"), sym("consume")], 4096n]],
                          [
                            sym("progn"),
                            [
                              sym("if"),
                              [sym("=="), [sym("call"), "rt_w1s_sb_fits", sym("cap")], 0n],
                              [
                                sym("progn"),
                                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 65520n]], 0n, 0n],
                                [sym("sys-void"), sym("close"), sym("fd")],
                                [sym("call-void"), "rt_sandbox_mem_err"],
                                [sym("ret"), [null]]
                              ]
                            ],
                            [
                              sym("let"),
                              [[sym("mb"), sym("i64"), [sym("call"), "rt_w1s_mmap_anon", sym("cap"), 0n]]],
                              [
                                sym("if"),
                                [sym("<="), sym("mb"), 0n],
                                [sym("progn"), [sym("set!"), sym("failed"), 1n], [sym("break")]]
                              ],
                              [sym("set!"), sym("buf"), sym("mb")],
                              [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 88n]], 0n, sym("buf")],
                              [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 312n]], 0n, sym("cap")],
                              [
                                sym("let"),
                                [[sym("ci"), sym("i64"), 0n]],
                                [
                                  sym("while"),
                                  [sym("<"), sym("ci"), sym("n")],
                                  [
                                    sym("store"),
                                    sym("i8"),
                                    [sym("i64->ptr"), sym("buf")],
                                    sym("ci"),
                                    [sym("load"), sym("i8"), [sym("i64->ptr"), sym("sbuf")], sym("ci")]
                                  ],
                                  [sym("set!"), sym("ci"), [sym("+"), sym("ci"), 1n]]
                                ]
                              ]
                            ]
                          ]
                        ],
                        [
                          sym("let"),
                          [[sym("dst"), sym("i64"), [sym("if"), [sym("!="), sym("buf"), 0n], sym("buf"), sym("sbuf")]]],
                          [
                            sym("while"),
                            [sym("<"), sym("off"), sym("consume")],
                            [
                              sym("let"),
                              [
                                [
                                  sym("crc"),
                                  sym("i64"),
                                  [
                                    sym("sys"),
                                    sym("recvfrom"),
                                    sym("fd"),
                                    [sym("+"), [sym("+"), sym("dst"), sym("n")], sym("off")],
                                    [sym("-"), sym("consume"), sym("off")],
                                    sym("cflags"),
                                    0n,
                                    0n
                                  ]
                                ]
                              ],
                              [
                                sym("if"),
                                [sym("=="), sym("crc"), -4n],
                                [
                                  sym("progn"),
                                  [
                                    sym("if"),
                                    [
                                      sym("and"),
                                      [sym(">="), sym("deadline"), 0n],
                                      [sym("<="), [sym("-"), sym("deadline"), [sym("call"), "rt_w1s_now_ns"]], 0n]
                                    ],
                                    [sym("progn"), [sym("set!"), sym("c_err"), 1n], [sym("break")]]
                                  ],
                                  [sym("continue")]
                                ]
                              ],
                              [
                                sym("if"),
                                [sym("and"), [sym(">="), sym("deadline"), 0n], [sym("=="), sym("crc"), -11n]],
                                [
                                  sym("let"),
                                  [[sym("left"), sym("i64"), [sym("-"), sym("deadline"), [sym("call"), "rt_w1s_now_ns"]]]],
                                  [
                                    sym("if"),
                                    [sym("<="), sym("left"), 0n],
                                    [sym("progn"), [sym("set!"), sym("c_err"), 1n], [sym("break")]]
                                  ],
                                  [
                                    sym("let"),
                                    [[sym("prc"), sym("i64"), [sym("call"), "rt_w1s_ppoll_fd", sym("fd"), 1n, sym("left")]]],
                                    [
                                      sym("if"),
                                      [sym("or"), [sym("=="), sym("prc"), -4n], [sym(">"), sym("prc"), 0n]],
                                      [sym("continue")]
                                    ],
                                    [sym("set!"), sym("c_err"), 1n],
                                    [sym("break")]
                                  ]
                                ]
                              ],
                              [
                                sym("if"),
                                [sym("<="), sym("crc"), 0n],
                                [sym("progn"), [sym("set!"), sym("c_err"), 1n], [sym("break")]]
                              ],
                              [sym("set!"), sym("off"), [sym("+"), sym("off"), sym("crc")]]
                            ]
                          ]
                        ],
                        [
                          sym("if"),
                          [sym("!="), sym("c_err"), 0n],
                          [sym("progn"), [sym("set!"), sym("failed"), 1n], [sym("break")]]
                        ],
                        [sym("set!"), sym("got"), 1n],
                        [
                          sym("if"),
                          [sym("!="), sym("found_nl"), 0n],
                          [sym("progn"), [sym("set!"), sym("n"), [sym("+"), sym("n"), sym("j")]], [sym("break")]]
                        ],
                        [sym("set!"), sym("n"), [sym("+"), sym("n"), sym("consume")]]
                      ]
                    ]
                  ]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 65520n]], 0n, 0n],
                [sym("sys-void"), sym("close"), sym("fd")],
                [
                  sym("if"),
                  [sym("or"), [sym("!="), sym("failed"), 0n], [sym("=="), sym("got"), 0n]],
                  [
                    sym("progn"),
                    [
                      sym("if"),
                      [sym("!="), sym("buf"), 0n],
                      [
                        sym("progn"),
                        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 88n]], 0n, 0n],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 312n]], 0n, 0n],
                        [sym("sys-void"), sym("munmap"), sym("buf"), sym("cap")]
                      ]
                    ],
                    [sym("ret"), [null]]
                  ]
                ],
                [
                  sym("let"),
                  [[sym("src"), sym("i64"), [sym("if"), [sym("!="), sym("buf"), 0n], sym("buf"), sym("sbuf")]]],
                  [
                    sym("if"),
                    [
                      sym("and"),
                      [sym(">"), sym("n"), 0n],
                      [
                        sym("=="),
                        [
                          sym("zext"),
                          sym("i64"),
                          [sym("load"), sym("i8"), [sym("i64->ptr"), sym("src")], [sym("-"), sym("n"), 1n]]
                        ],
                        13n
                      ]
                    ],
                    [sym("set!"), sym("n"), [sym("-"), sym("n"), 1n]]
                  ],
                  [
                    sym("if"),
                    [
                      sym("and"),
                      [sym("!="), sym("buf"), 0n],
                      [sym(">"), sym("n"), 0n],
                      [
                        sym("=="),
                        [
                          sym("call"),
                          "rt_w1s_sb_fits",
                          [sym("+"), sym("cap"), [sym("and"), [sym("+"), sym("n"), 24n], -8n]]
                        ],
                        0n
                      ]
                    ],
                    [
                      sym("progn"),
                      [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 88n]], 0n, 0n],
                      [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 312n]], 0n, 0n],
                      [sym("sys-void"), sym("munmap"), sym("buf"), sym("cap")],
                      [sym("call-void"), "rt_sandbox_mem_err"],
                      [sym("ret"), [null]]
                    ]
                  ],
                  [
                    sym("let"),
                    [[sym("s"), sym("val"), [sym("call"), "rt_w1s_str_from_buf", sym("src"), sym("n")]]],
                    [
                      sym("if"),
                      [sym("!="), sym("buf"), 0n],
                      [
                        sym("progn"),
                        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 88n]], 0n, 0n],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 312n]], 0n, 0n],
                        [sym("sys-void"), sym("munmap"), sym("buf"), sym("cap")]
                      ]
                    ],
                    [sym("ret"), sym("s")]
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

/** Part 4 of the xa-air-rt-w1s-unix-routines Alien-S routine bundle: 7 routines. */
// local
function xaAirRtW1sUnixRoutinesPart04(): unknown {
  return [
    [
      sym("routine"),
      "rt_b_unix_read_line",
      [[sym("h"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("tailcall"), "rt_w1s_ux_read_line_impl", sym("h"), 16777216n, -1n]
    ],
    [
      sym("routine"),
      "rt_b_unix_read_line_bounded",
      [[sym("h"), sym("val")], [sym("max_bytes"), sym("val")], [sym("timeout_ms"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("call-void"), "rt_w1s_ux_sb_chk"],
      [
        sym("let"),
        [
          [sym("mw"), sym("i64"), [sym("val->i64"), sym("max_bytes")]],
          [sym("tw"), sym("i64"), [sym("val->i64"), sym("timeout_ms")]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("mw"), 7n], 0n],
            [sym("!="), [sym("and"), sym("tw"), 7n], 0n]
          ],
          [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [null]]]
        ],
        [
          sym("let"),
          [
            [sym("mb"), sym("i64"), [sym("sar"), sym("mw"), 3n]],
            [sym("tm"), sym("i64"), [sym("sar"), sym("tw"), 3n]]
          ],
          [
            sym("if"),
            [
              sym("or"),
              [sym("<"), sym("mb"), 1n],
              [sym(">"), sym("mb"), 16777216n],
              [sym("<"), sym("tm"), 1n],
              [sym(">"), sym("tm"), 60000n]
            ],
            [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [null]]]
          ],
          [sym("tailcall"), "rt_w1s_ux_read_line_impl", sym("h"), sym("mb"), sym("tm")]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_b_unix_write",
      [[sym("h"), sym("val")], [sym("s"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("call-void"), "rt_w1s_ux_sb_chk"],
      [
        sym("let"),
        [
          [sym("hw"), sym("i64"), [sym("val->i64"), sym("h")]],
          [sym("sw"), sym("i64"), [sym("val->i64"), sym("s")]]
        ],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("hw"), 7n], 0n],
          [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [null]]]
        ],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("sw"), 7n], 2n],
          [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [null]]]
        ],
        [
          sym("let"),
          [[sym("fd"), sym("i64"), [sym("call"), "rt_w1s_ux_fd_get", [sym("sar"), sym("hw"), 3n], 0n]]],
          [sym("if"), [sym("<"), sym("fd"), 0n], [sym("ret"), [null]]],
          [
            sym("let*"),
            [
              [sym("so"), sym("i64"), [sym("-"), sym("sw"), 2n]],
              [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("so")], 8n]],
              [sym("p"), sym("i64"), [sym("+"), sym("so"), 16n]],
              [sym("rem"), sym("i64"), sym("slen")],
              [sym("ok"), sym("i64"), 1n]
            ],
            [
              sym("while"),
              [sym(">"), sym("rem"), 0n],
              [
                sym("let"),
                [
                  [
                    sym("rc"),
                    sym("i64"),
                    [sym("sys"), sym("sendto"), sym("fd"), sym("p"), sym("rem"), 16384n, 0n, 0n]
                  ]
                ],
                [sym("if"), [sym("=="), sym("rc"), -4n], [sym("continue")]],
                [
                  sym("if"),
                  [sym("<="), sym("rc"), 0n],
                  [sym("progn"), [sym("set!"), sym("ok"), 0n], [sym("break")]]
                ],
                [sym("set!"), sym("p"), [sym("+"), sym("p"), sym("rc")]],
                [sym("set!"), sym("rem"), [sym("-"), sym("rem"), sym("rc")]]
              ]
            ],
            [sym("sys-void"), sym("close"), sym("fd")],
            [sym("ret"), [sym("if"), [sym("!="), sym("ok"), 0n], [sym("true")], [null]]]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_b_unix_write_bounded",
      [[sym("h"), sym("val")], [sym("s"), sym("val")], [sym("timeout_ms"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("call-void"), "rt_w1s_ux_sb_chk"],
      [
        sym("let"),
        [
          [sym("hw"), sym("i64"), [sym("val->i64"), sym("h")]],
          [sym("sw"), sym("i64"), [sym("val->i64"), sym("s")]],
          [sym("tw"), sym("i64"), [sym("val->i64"), sym("timeout_ms")]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("hw"), 7n], 0n],
            [sym("!="), [sym("and"), sym("tw"), 7n], 0n]
          ],
          [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [null]]]
        ],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("sw"), 7n], 2n],
          [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [null]]]
        ],
        [
          sym("let"),
          [[sym("tm"), sym("i64"), [sym("sar"), sym("tw"), 3n]]],
          [
            sym("if"),
            [sym("or"), [sym("<"), sym("tm"), 1n], [sym(">"), sym("tm"), 60000n]],
            [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [null]]]
          ],
          [
            sym("let"),
            [[sym("fd"), sym("i64"), [sym("call"), "rt_w1s_ux_fd_get", [sym("sar"), sym("hw"), 3n], 0n]]],
            [sym("if"), [sym("<"), sym("fd"), 0n], [sym("ret"), [null]]],
            [
              sym("let"),
              [[sym("now"), sym("i64"), [sym("call"), "rt_w1s_now_ns"]]],
              [
                sym("if"),
                [sym("<"), sym("now"), 0n],
                [sym("progn"), [sym("sys-void"), sym("close"), sym("fd")], [sym("ret"), [null]]]
              ],
              [
                sym("let"),
                [[sym("deadline"), sym("i64"), 0n]],
                [
                  sym("let-mv"),
                  [[sym("dl"), sym("i64")], [sym("ovf"), sym("b1")]],
                  [sym("add-ovf"), sym("now"), [sym("*"), sym("tm"), 1000000n]],
                  [
                    sym("if"),
                    sym("ovf"),
                    [sym("progn"), [sym("sys-void"), sym("close"), sym("fd")], [sym("ret"), [null]]]
                  ],
                  [sym("set!"), sym("deadline"), sym("dl")]
                ],
                [
                  sym("let*"),
                  [
                    [sym("so"), sym("i64"), [sym("-"), sym("sw"), 2n]],
                    [sym("rem"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("so")], 8n]],
                    [sym("p"), sym("i64"), [sym("+"), sym("so"), 16n]],
                    [sym("ok"), sym("i64"), 1n]
                  ],
                  [
                    sym("while"),
                    [sym(">"), sym("rem"), 0n],
                    [
                      sym("let"),
                      [[sym("left"), sym("i64"), [sym("-"), sym("deadline"), [sym("call"), "rt_w1s_now_ns"]]]],
                      [
                        sym("if"),
                        [sym("<="), sym("left"), 0n],
                        [sym("progn"), [sym("set!"), sym("ok"), 0n], [sym("break")]]
                      ]
                    ],
                    [
                      sym("let"),
                      [
                        [
                          sym("rc"),
                          sym("i64"),
                          [sym("sys"), sym("sendto"), sym("fd"), sym("p"), sym("rem"), 16448n, 0n, 0n]
                        ]
                      ],
                      [sym("if"), [sym("=="), sym("rc"), -4n], [sym("continue")]],
                      [
                        sym("if"),
                        [sym("=="), sym("rc"), -11n],
                        [
                          sym("let"),
                          [[sym("left"), sym("i64"), [sym("-"), sym("deadline"), [sym("call"), "rt_w1s_now_ns"]]]],
                          [
                            sym("if"),
                            [sym("<="), sym("left"), 0n],
                            [sym("progn"), [sym("set!"), sym("ok"), 0n], [sym("break")]]
                          ],
                          [
                            sym("let"),
                            [[sym("prc"), sym("i64"), [sym("call"), "rt_w1s_ppoll_fd", sym("fd"), 4n, sym("left")]]],
                            [
                              sym("if"),
                              [sym("or"), [sym("=="), sym("prc"), -4n], [sym(">"), sym("prc"), 0n]],
                              [sym("continue")]
                            ],
                            [sym("set!"), sym("ok"), 0n],
                            [sym("break")]
                          ]
                        ]
                      ],
                      [
                        sym("if"),
                        [sym("<="), sym("rc"), 0n],
                        [sym("progn"), [sym("set!"), sym("ok"), 0n], [sym("break")]]
                      ],
                      [sym("set!"), sym("p"), [sym("+"), sym("p"), sym("rc")]],
                      [sym("set!"), sym("rem"), [sym("-"), sym("rem"), sym("rc")]]
                    ]
                  ],
                  [sym("sys-void"), sym("close"), sym("fd")],
                  [sym("ret"), [sym("if"), [sym("!="), sym("ok"), 0n], [sym("true")], [null]]]
                ]
              ]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_b_unix_close",
      [[sym("h"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("call-void"), "rt_w1s_ux_sb_chk"],
      [
        sym("let"),
        [[sym("hw"), sym("i64"), [sym("val->i64"), sym("h")]]],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("hw"), 7n], 0n],
          [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [null]]]
        ],
        [
          sym("let"),
          [[sym("fd"), sym("i64"), [sym("call"), "rt_w1s_ux_fd_get", [sym("sar"), sym("hw"), 3n], 1n]]],
          [sym("if"), [sym("<"), sym("fd"), 0n], [sym("ret"), [null]]],
          [sym("sys-void"), sym("close"), sym("fd")],
          [sym("ret"), [sym("true")]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1s_shm_sb_chk",
      null,
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [sym("call-void"), "rt_w1s_chk_cap", 8n],
      [sym("if"), [sym("=="), [sym("tc-load"), sym("sandbox")], 2n], [sym("call-void"), "rt_sb_cap_err"]]
    ],
    [
      sym("routine"),
      "rt_w1s_shm_unmap",
      [[sym("base"), sym("i64")], [sym("sz"), sym("i64")], [sym("fd1"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [sym("and"), [sym(">"), sym("base"), 0n], [sym(">"), sym("sz"), 0n]],
        [sym("sys-void"), sym("munmap"), sym("base"), sym("sz")]
      ],
      [sym("if"), [sym(">"), sym("fd1"), 0n], [sym("sys-void"), sym("close"), [sym("-"), sym("fd1"), 1n]]]
    ]
  ];
}

/** Part 5 of the xa-air-rt-w1s-unix-routines Alien-S routine bundle: 2 routines. */
// local
function xaAirRtW1sUnixRoutinesPart05(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1s_shm_peer_dead",
      [[sym("fd1"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("if"), [sym("<="), sym("fd1"), 0n], [sym("ret"), 0n]],
      [
        sym("impl"),
        [sym("apple"), [sym("ret"), 0n]],
        [
          sym("portable"),
          [
            sym("let"),
            [[sym("rc"), sym("i64"), [sym("sys"), sym("flock"), [sym("-"), sym("fd1"), 1n], 5n]]],
            [
              sym("if"),
              [sym("=="), sym("rc"), 0n],
              [sym("progn"), [sym("sys-void"), sym("flock"), [sym("-"), sym("fd1"), 1n], 8n], [sym("ret"), 1n]]
            ],
            [sym("ret"), 0n]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1s_shm_release",
      [[sym("idx"), sym("i64")], [sym("poison"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [sym("call-void"), "rt_w1s_ux_lock"],
      [
        sym("let*"),
        [
          [
            sym("sp"),
            sym("ptr"),
            [sym("i64->ptr"), [sym("+"), [sym("sym-addr"), "rt_shm_tab"], [sym("shl"), sym("idx"), 6n]]]
          ],
          [sym("st"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), 24n]]
        ],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("st"), 1n], 0n],
          [
            sym("let"),
            [
              [sym("base"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), 8n]],
              [sym("sz"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), 16n]],
              [sym("fd1"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), 48n]]
            ],
            [sym("memset"), sym("sp"), 0n, 64n],
            [sym("call-void"), "rt_w1s_ux_unlock"],
            [sym("call-void"), "rt_w1s_shm_unmap", sym("base"), sym("sz"), sym("fd1")]
          ],
          [
            sym("progn"),
            [sym("store"), sym("i64"), sym("sp"), 24n, [sym("if"), [sym("!="), sym("poison"), 0n], 4n, 0n]],
            [sym("call-void"), "rt_w1s_ux_unlock"]
          ]
        ]
      ]
    ]
  ];
}

/** Part 6 of the xa-air-rt-w1s-unix-routines Alien-S routine bundle: 1 routines. */
// local
function xaAirRtW1sUnixRoutinesPart06(): unknown {
  return [
    [
      sym("routine"),
      "rt_b_shm_ring_attach",
      [[sym("path"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("call-void"), "rt_w1s_shm_sb_chk"],
      [
        sym("let"),
        [[sym("w"), sym("i64"), [sym("val->i64"), sym("path")]]],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("w"), 7n], 2n],
          [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [null]]]
        ],
        [
          sym("let"),
          [
            [
              sym("slen"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 2n]], 8n]
            ]
          ],
          [sym("if"), [sym("<"), sym("slen"), 1n], [sym("ret"), [null]]],
          [sym("call-void"), "rt_w1s_str_check_no_nul", sym("path")],
          [
            sym("impl"),
            [sym("apple"), [sym("ret"), [null]]],
            [
              sym("portable"),
              [
                sym("let"),
                [
                  [sym("oflags"), sym("i64"), [sym("if"), [sym("=="), [sym("arch-id")], 0n], 655362n, 557058n]],
                  [sym("p_cstr"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("path")], 2n], 16n]],
                  [sym("fd"), sym("i64"), -4n]
                ],
                [
                  sym("while"),
                  [sym("=="), sym("fd"), -4n],
                  [sym("set!"), sym("fd"), [sym("sys"), sym("openat"), -100n, sym("p_cstr"), sym("oflags"), 0n]]
                ],
                [sym("if"), [sym("<"), sym("fd"), 0n], [sym("ret"), [null]]],
                [
                  sym("let*"),
                  [
                    [sym("stb"), sym("ptr"), [sym("alloca"), 48n]],
                    [sym("src"), sym("i64"), [sym("call"), "rt_w1s_stat_fd", sym("fd"), sym("stb")]]
                  ],
                  [
                    sym("if"),
                    [sym("<"), sym("src"), 0n],
                    [sym("progn"), [sym("sys-void"), sym("close"), sym("fd")], [sym("ret"), [null]]]
                  ],
                  [
                    sym("let"),
                    [
                      [sym("mode"), sym("i64"), [sym("load"), sym("i64"), sym("stb"), 0n]],
                      [sym("fsize"), sym("i64"), [sym("load"), sym("i64"), sym("stb"), 8n]]
                    ],
                    [
                      sym("if"),
                      [
                        sym("or"),
                        [sym("!="), [sym("and"), sym("mode"), 61440n], 32768n],
                        [sym("<"), sym("fsize"), 65536n],
                        [sym(">"), sym("fsize"), 268435456n]
                      ],
                      [sym("progn"), [sym("sys-void"), sym("close"), sym("fd")], [sym("ret"), [null]]]
                    ],
                    [
                      sym("let"),
                      [[sym("base"), sym("i64"), [sym("sys"), sym("mmap"), 0n, sym("fsize"), 3n, 1n, sym("fd"), 0n]]],
                      [
                        sym("if"),
                        [sym("or"), [sym("<="), sym("base"), 0n], [sym("u>"), sym("base"), -4096n]],
                        [sym("progn"), [sym("sys-void"), sym("close"), sym("fd")], [sym("ret"), [null]]]
                      ],
                      [
                        sym("let*"),
                        [
                          [sym("bp"), sym("ptr"), [sym("i64->ptr"), sym("base")]],
                          [sym("m_lo"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("bp"), 0n]]],
                          [sym("m_hi"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("bp"), 4n]]],
                          [sym("ver"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("bp"), 8n]]],
                          [
                            sym("hflags"),
                            sym("i64"),
                            [sym("zext"), sym("i64"), [sym("load-acq"), sym("i32"), sym("bp"), 12n]]
                          ],
                          [sym("req_off"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("bp"), 16n]]],
                          [sym("req_cap"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("bp"), 20n]]],
                          [sym("resp_off"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("bp"), 24n]]],
                          [sym("resp_cap"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("bp"), 28n]]],
                          [
                            sym("rq_seq"),
                            sym("i64"),
                            [sym("zext"), sym("i64"), [sym("load-acq"), sym("i32"), sym("bp"), 32n]]
                          ],
                          [
                            sym("rs_seq"),
                            sym("i64"),
                            [sym("zext"), sym("i64"), [sym("load-acq"), sym("i32"), sym("bp"), 44n]]
                          ],
                          [sym("req_end"), sym("i64"), [sym("+"), sym("req_off"), sym("req_cap")]],
                          [sym("resp_end"), sym("i64"), [sym("+"), sym("resp_off"), sym("resp_cap")]]
                        ],
                        [
                          sym("if"),
                          [
                            sym("or"),
                            [sym("!="), sym("m_lo"), 1313620312n],
                            [sym("!="), sym("m_hi"), 827148371n],
                            [sym("!="), sym("ver"), 2n],
                            [sym("!="), [sym("and"), sym("hflags"), 1n], 0n],
                            [sym("!="), sym("rs_seq"), sym("rq_seq")],
                            [sym("u>"), sym("rq_seq"), 2147483647n],
                            [sym("<"), sym("req_off"), 64n],
                            [sym("!="), [sym("and"), sym("req_off"), 63n], 0n],
                            [sym("<"), sym("req_cap"), 4096n],
                            [sym(">"), sym("req_end"), sym("fsize")],
                            [sym("<"), sym("resp_off"), 64n],
                            [sym("!="), [sym("and"), sym("resp_off"), 63n], 0n],
                            [sym("<"), sym("resp_cap"), 4096n],
                            [sym(">"), sym("resp_end"), sym("fsize")],
                            [
                              sym("and"),
                              [sym(">"), sym("req_end"), sym("resp_off")],
                              [sym(">"), sym("resp_end"), sym("req_off")]
                            ]
                          ],
                          [
                            sym("progn"),
                            [sym("sys-void"), sym("munmap"), sym("base"), sym("fsize")],
                            [sym("sys-void"), sym("close"), sym("fd")],
                            [sym("ret"), [null]]
                          ]
                        ],
                        [
                          sym("let"),
                          [[sym("fd1"), sym("i64"), 0n]],
                          [
                            sym("if"),
                            [sym("!="), [sym("and"), sym("hflags"), 2n], 0n],
                            [sym("set!"), sym("fd1"), [sym("+"), sym("fd"), 1n]],
                            [sym("sys-void"), sym("close"), sym("fd")]
                          ],
                          [
                            sym("if"),
                            [sym("!="), [sym("call"), "rt_w1s_shm_peer_dead", sym("fd1")], 0n],
                            [
                              sym("progn"),
                              [sym("call-void"), "rt_w1s_shm_unmap", sym("base"), sym("fsize"), sym("fd1")],
                              [sym("ret"), [null]]
                            ]
                          ],
                          [sym("call-void"), "rt_w1s_ux_lock"],
                          [
                            sym("let"),
                            [
                              [sym("tab"), sym("i64"), [sym("sym-addr"), "rt_shm_tab"]],
                              [sym("idx"), sym("i64"), -1n],
                              [sym("i"), sym("i64"), 0n]
                            ],
                            [
                              sym("while"),
                              [sym("<"), sym("i"), 32n],
                              [
                                sym("let"),
                                [[sym("ep"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("tab"), [sym("shl"), sym("i"), 6n]]]]],
                                [
                                  sym("if"),
                                  [
                                    sym("and"),
                                    [sym("=="), [sym("load"), sym("i64"), sym("ep"), 0n], 0n],
                                    [sym("=="), [sym("load"), sym("i64"), sym("ep"), 24n], 0n]
                                  ],
                                  [sym("progn"), [sym("set!"), sym("idx"), sym("i")], [sym("break")]]
                                ]
                              ],
                              [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
                            ],
                            [
                              sym("if"),
                              [sym("<"), sym("idx"), 0n],
                              [
                                sym("progn"),
                                [sym("call-void"), "rt_w1s_ux_unlock"],
                                [sym("call-void"), "rt_w1s_shm_unmap", sym("base"), sym("fsize"), sym("fd1")],
                                [sym("ret"), [null]]
                              ]
                            ],
                            [
                              sym("let*"),
                              [
                                [sym("gp"), sym("ptr"), [sym("i64->ptr"), [sym("sym-addr"), "rt_shm_generation"]]],
                                [sym("gen"), sym("i64"), [sym("load"), sym("i64"), sym("gp"), 0n]]
                              ],
                              [
                                sym("if"),
                                [sym("u>="), sym("gen"), 18014398509481983n],
                                [
                                  sym("progn"),
                                  [sym("call-void"), "rt_w1s_ux_unlock"],
                                  [sym("call-void"), "rt_w1s_shm_unmap", sym("base"), sym("fsize"), sym("fd1")],
                                  [sym("ret"), [null]]
                                ]
                              ],
                              [sym("set!"), sym("gen"), [sym("+"), sym("gen"), 1n]],
                              [sym("store"), sym("i64"), sym("gp"), 0n, sym("gen")],
                              [
                                sym("let"),
                                [
                                  [sym("handle"), sym("i64"), [sym("or"), [sym("shl"), sym("gen"), 5n], sym("idx")]],
                                  [sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("tab"), [sym("shl"), sym("idx"), 6n]]]]
                                ],
                                [sym("store"), sym("i64"), sym("sp"), 0n, sym("handle")],
                                [sym("store"), sym("i64"), sym("sp"), 8n, sym("base")],
                                [sym("store"), sym("i64"), sym("sp"), 16n, sym("fsize")],
                                [sym("store"), sym("i64"), sym("sp"), 24n, 0n],
                                [
                                  sym("store"),
                                  sym("i64"),
                                  sym("sp"),
                                  32n,
                                  [sym("or"), sym("req_off"), [sym("shl"), sym("req_cap"), 32n]]
                                ],
                                [
                                  sym("store"),
                                  sym("i64"),
                                  sym("sp"),
                                  40n,
                                  [sym("or"), sym("resp_off"), [sym("shl"), sym("resp_cap"), 32n]]
                                ],
                                [sym("store"), sym("i64"), sym("sp"), 48n, sym("fd1")],
                                [sym("store"), sym("i64"), sym("sp"), 56n, 0n],
                                [sym("call-void"), "rt_w1s_ux_unlock"],
                                [sym("ret"), [sym("fix-word"), [sym("shl"), sym("handle"), 3n]]]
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
      ]
    ]
  ];
}

/** Part 7 of the xa-air-rt-w1s-unix-routines Alien-S routine bundle: 4 routines. */
// local
function xaAirRtW1sUnixRoutinesPart07(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1s_shm_classify",
      [[sym("bp"), sym("ptr")], [sym("want"), sym("i64")], [sym("rs"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("if"), [sym("=="), [sym("and"), sym("rs"), 2147483647n], sym("want")], [sym("ret"), 1n]],
      [sym("if"), [sym("!="), [sym("and"), sym("rs"), 2147483648n], 0n], [sym("ret"), 2n]],
      [
        sym("if"),
        [
          sym("!="),
          [sym("and"), [sym("zext"), sym("i64"), [sym("load-acq"), sym("i32"), sym("bp"), 12n]], 1n],
          0n
        ],
        [
          sym("if"),
          [
            sym("=="),
            [sym("and"), [sym("zext"), sym("i64"), [sym("load-acq"), sym("i32"), sym("bp"), 44n]], 2147483647n],
            sym("want")
          ],
          [sym("ret"), 1n],
          [sym("ret"), 2n]
        ]
      ],
      [sym("ret"), 0n]
    ],
    [
      sym("routine"),
      "rt_w1s_shm_deadline",
      [[sym("tmo"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("if"), [sym("<="), sym("tmo"), 0n], [sym("ret"), -1n]],
      [
        sym("let"),
        [[sym("now"), sym("i64"), [sym("call"), "rt_w1s_now_ns"]]],
        [sym("if"), [sym("<"), sym("now"), 0n], [sym("ret"), -1n]],
        [
          sym("let-mv"),
          [[sym("dl"), sym("i64")], [sym("ovf"), sym("b1")]],
          [sym("add-ovf"), sym("now"), [sym("*"), sym("tmo"), 1000000n]],
          [sym("ret"), [sym("if"), sym("ovf"), 9223372036854775807n, sym("dl")]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1s_shm_call_begin",
      [[sym("h"), sym("val")], [sym("req"), sym("val")], [sym("timeout_ms"), sym("val")]],
      sym("->"),
      [sym("i64")],
      [sym("call-void"), "rt_w1s_shm_sb_chk"],
      [
        sym("let"),
        [
          [sym("hw"), sym("i64"), [sym("val->i64"), sym("h")]],
          [sym("rw"), sym("i64"), [sym("val->i64"), sym("req")]],
          [sym("tw"), sym("i64"), [sym("val->i64"), sym("timeout_ms")]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("hw"), 7n], 0n],
            [sym("!="), [sym("and"), sym("tw"), 7n], 0n]
          ],
          [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), -1n]]
        ],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("rw"), 7n], 2n],
          [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), -1n]]
        ],
        [
          sym("let"),
          [
            [sym("hi"), sym("i64"), [sym("sar"), sym("hw"), 3n]],
            [sym("tmo"), sym("i64"), [sym("sar"), sym("tw"), 3n]],
            [sym("ro"), sym("i64"), [sym("-"), sym("rw"), 2n]]
          ],
          [
            sym("if"),
            [
              sym("or"),
              [sym("<"), sym("hi"), 32n],
              [sym("<"), sym("tmo"), 0n],
              [sym(">"), sym("tmo"), 3600000n]
            ],
            [sym("ret"), -1n]
          ],
          [
            sym("let"),
            [
              [sym("idx"), sym("i64"), [sym("and"), sym("hi"), 31n]],
              [sym("rlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ro")], 8n]],
              [sym("base"), sym("i64"), 0n],
              [sym("reqw"), sym("i64"), 0n]
            ],
            [sym("call-void"), "rt_w1s_ux_lock"],
            [
              sym("let"),
              [
                [
                  sym("sp"),
                  sym("ptr"),
                  [sym("i64->ptr"), [sym("+"), [sym("sym-addr"), "rt_shm_tab"], [sym("shl"), sym("idx"), 6n]]]
                ]
              ],
              [
                sym("if"),
                [
                  sym("or"),
                  [sym("!="), [sym("load"), sym("i64"), sym("sp"), 0n], sym("hi")],
                  [sym("!="), [sym("load"), sym("i64"), sym("sp"), 24n], 0n]
                ],
                [sym("progn"), [sym("call-void"), "rt_w1s_ux_unlock"], [sym("ret"), -1n]]
              ],
              [sym("set!"), sym("reqw"), [sym("load"), sym("i64"), sym("sp"), 32n]],
              [
                sym("if"),
                [sym("u>"), sym("rlen"), [sym("shr"), sym("reqw"), 32n]],
                [sym("progn"), [sym("call-void"), "rt_w1s_ux_unlock"], [sym("ret"), -1n]]
              ],
              [sym("store"), sym("i64"), sym("sp"), 24n, 2n],
              [sym("set!"), sym("base"), [sym("load"), sym("i64"), sym("sp"), 8n]],
              [sym("call-void"), "rt_w1s_ux_unlock"],
              [
                sym("let*"),
                [
                  [sym("bp"), sym("ptr"), [sym("i64->ptr"), sym("base")]],
                  [
                    sym("cur_req"),
                    sym("i64"),
                    [sym("zext"), sym("i64"), [sym("load-acq"), sym("i32"), sym("bp"), 32n]]
                  ],
                  [sym("rs"), sym("i64"), [sym("zext"), sym("i64"), [sym("load-acq"), sym("i32"), sym("bp"), 44n]]]
                ],
                [
                  sym("if"),
                  [
                    sym("or"),
                    [
                      sym("!="),
                      [sym("and"), [sym("zext"), sym("i64"), [sym("load-acq"), sym("i32"), sym("bp"), 12n]], 1n],
                      0n
                    ],
                    [sym("u>"), sym("cur_req"), 2147483647n],
                    [sym("!="), sym("rs"), sym("cur_req")]
                  ],
                  [sym("progn"), [sym("call-void"), "rt_w1s_shm_release", sym("idx"), 1n], [sym("ret"), -1n]]
                ],
                [
                  sym("if"),
                  [sym(">"), sym("rlen"), 0n],
                  [
                    sym("memcpy"),
                    [sym("i64->ptr"), [sym("+"), sym("base"), [sym("and"), sym("reqw"), 4294967295n]]],
                    [sym("i64->ptr"), [sym("+"), sym("ro"), 16n]],
                    sym("rlen")
                  ]
                ],
                [sym("store-rel"), sym("i32"), sym("bp"), 36n, [sym("trunc"), sym("i32"), sym("rlen")]],
                [
                  sym("let"),
                  [[sym("new_req"), sym("i64"), [sym("and"), [sym("+"), sym("cur_req"), 1n], 2147483647n]]],
                  [sym("store"), sym("i64"), sym("sp"), 56n, sym("new_req")],
                  [sym("store-rel"), sym("i32"), sym("bp"), 32n, [sym("trunc"), sym("i32"), sym("new_req")]],
                  [sym("fence")],
                  [
                    sym("if"),
                    [sym("!="), [sym("zext"), sym("i64"), [sym("load-acq"), sym("i32"), sym("bp"), 40n]], 0n],
                    [sym("sys-void"), sym("futex"), [sym("+"), sym("base"), 32n], 1n, 1n, 0n, 0n, 0n]
                  ],
                  [sym("ret"), sym("idx")]
                ]
              ]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1s_shm_call_wait",
      [[sym("idx"), sym("i64")], [sym("spin_iters"), sym("i64")], [sym("deadline_ns"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [
            sym("sp"),
            sym("ptr"),
            [sym("i64->ptr"), [sym("+"), [sym("sym-addr"), "rt_shm_tab"], [sym("shl"), sym("idx"), 6n]]]
          ],
          [sym("base"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), 8n]],
          [sym("fd1"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), 48n]],
          [sym("want"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), 56n]],
          [sym("bp"), sym("ptr"), [sym("i64->ptr"), sym("base")]],
          [sym("ts"), sym("ptr"), [sym("alloca"), 16n]],
          [
            sym("fast_lim"),
            sym("i64"),
            [
              sym("if"),
              [sym("and"), [sym(">="), sym("deadline_ns"), 0n], [sym(">"), sym("spin_iters"), 1024n]],
              1024n,
              sym("spin_iters")
            ]
          ],
          [sym("spin"), sym("i64"), 0n]
        ],
        [
          sym("while"),
          [sym("<"), sym("spin"), sym("fast_lim")],
          [
            sym("let"),
            [
              [
                sym("s0"),
                sym("i64"),
                [
                  sym("call"),
                  "rt_w1s_shm_classify",
                  sym("bp"),
                  sym("want"),
                  [sym("zext"), sym("i64"), [sym("load-acq"), sym("i32"), sym("bp"), 44n]]
                ]
              ]
            ],
            [sym("if"), [sym("!="), sym("s0"), 0n], [sym("ret"), sym("s0")]]
          ],
          [sym("spin-hint")],
          [sym("set!"), sym("spin"), [sym("+"), sym("spin"), 1n]]
        ],
        [
          sym("let"),
          [
            [
              sym("s1"),
              sym("i64"),
              [
                sym("call"),
                "rt_w1s_shm_classify",
                sym("bp"),
                sym("want"),
                [sym("zext"), sym("i64"), [sym("load-acq"), sym("i32"), sym("bp"), 44n]]
              ]
            ]
          ],
          [
            sym("if"),
            [sym("or"), [sym("!="), sym("s1"), 0n], [sym("<"), sym("deadline_ns"), 0n]],
            [sym("ret"), sym("s1")]
          ]
        ],
        [
          sym("if"),
          [sym(">="), sym("spin_iters"), 4000n],
          [
            sym("let"),
            [[sym("t0"), sym("i64"), [sym("call"), "rt_w1s_now_ns"]]],
            [
              sym("if"),
              [sym(">="), sym("t0"), 0n],
              [
                sym("if"),
                [sym(">="), sym("t0"), sym("deadline_ns")],
                [
                  sym("ret"),
                  [
                    sym("call"),
                    "rt_w1s_shm_classify",
                    sym("bp"),
                    sym("want"),
                    [sym("zext"), sym("i64"), [sym("load-acq"), sym("i32"), sym("bp"), 44n]]
                  ]
                ],
                [
                  sym("let-mv"),
                  [[sym("spin_dl"), sym("i64")], [sym("ovf"), sym("b1")]],
                  [sym("add-ovf"), sym("t0"), 4000000n],
                  [
                    sym("let"),
                    [
                      [
                        sym("cap_dl"),
                        sym("i64"),
                        [
                          sym("if"),
                          [sym("or"), sym("ovf"), [sym(">="), sym("spin_dl"), sym("deadline_ns")]],
                          sym("deadline_ns"),
                          sym("spin_dl")
                        ]
                      ],
                      [sym("keep"), sym("i64"), 1n]
                    ],
                    [
                      sym("while"),
                      [sym("=="), sym("keep"), 1n],
                      [
                        sym("let"),
                        [[sym("k"), sym("i64"), 0n]],
                        [
                          sym("while"),
                          [sym("<"), sym("k"), 1024n],
                          [
                            sym("let"),
                            [
                              [
                                sym("sk"),
                                sym("i64"),
                                [
                                  sym("call"),
                                  "rt_w1s_shm_classify",
                                  sym("bp"),
                                  sym("want"),
                                  [sym("zext"), sym("i64"), [sym("load-acq"), sym("i32"), sym("bp"), 44n]]
                                ]
                              ]
                            ],
                            [sym("if"), [sym("!="), sym("sk"), 0n], [sym("ret"), sym("sk")]]
                          ],
                          [sym("spin-hint")],
                          [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
                        ]
                      ],
                      [
                        sym("let"),
                        [[sym("tn"), sym("i64"), [sym("call"), "rt_w1s_now_ns"]]],
                        [
                          sym("if"),
                          [sym("<"), sym("tn"), 0n],
                          [sym("set!"), sym("keep"), 0n],
                          [
                            sym("if"),
                            [sym(">="), sym("tn"), sym("deadline_ns")],
                            [
                              sym("ret"),
                              [
                                sym("call"),
                                "rt_w1s_shm_classify",
                                sym("bp"),
                                sym("want"),
                                [sym("zext"), sym("i64"), [sym("load-acq"), sym("i32"), sym("bp"), 44n]]
                              ]
                            ],
                            [sym("if"), [sym(">="), sym("tn"), sym("cap_dl")], [sym("set!"), sym("keep"), 0n]]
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
          sym("while"),
          [sym("=="), 1n, 1n],
          [sym("store-rel"), sym("i32"), sym("bp"), 52n, [sym("trunc"), sym("i32"), 1n]],
          [sym("fence")],
          [
            sym("let*"),
            [
              [sym("rs"), sym("i64"), [sym("zext"), sym("i64"), [sym("load-acq"), sym("i32"), sym("bp"), 44n]]],
              [sym("s2"), sym("i64"), [sym("call"), "rt_w1s_shm_classify", sym("bp"), sym("want"), sym("rs")]]
            ],
            [
              sym("if"),
              [sym("!="), sym("s2"), 0n],
              [
                sym("progn"),
                [sym("store-rel"), sym("i32"), sym("bp"), 52n, [sym("trunc"), sym("i32"), 0n]],
                [sym("ret"), sym("s2")]
              ]
            ],
            [
              sym("let"),
              [[sym("now"), sym("i64"), [sym("call"), "rt_w1s_now_ns"]]],
              [
                sym("if"),
                [sym("or"), [sym("<"), sym("now"), 0n], [sym(">="), sym("now"), sym("deadline_ns")]],
                [
                  sym("progn"),
                  [sym("store-rel"), sym("i32"), sym("bp"), 52n, [sym("trunc"), sym("i32"), 0n]],
                  [
                    sym("ret"),
                    [
                      sym("call"),
                      "rt_w1s_shm_classify",
                      sym("bp"),
                      sym("want"),
                      [sym("zext"), sym("i64"), [sym("load-acq"), sym("i32"), sym("bp"), 44n]]
                    ]
                  ]
                ]
              ],
              [
                sym("let"),
                [[sym("slice"), sym("i64"), [sym("-"), sym("deadline_ns"), sym("now")]]],
                [sym("if"), [sym(">"), sym("slice"), 100000000n], [sym("set!"), sym("slice"), 100000000n]],
                [sym("store"), sym("i64"), sym("ts"), 0n, [sym("sdiv"), sym("slice"), 1000000000n]],
                [sym("store"), sym("i64"), sym("ts"), 8n, [sym("srem"), sym("slice"), 1000000000n]],
                [
                  sym("sys-void"),
                  sym("futex"),
                  [sym("+"), sym("base"), 44n],
                  0n,
                  sym("rs"),
                  [sym("ptr->i64"), sym("ts")],
                  0n,
                  0n
                ],
                [sym("store-rel"), sym("i32"), sym("bp"), 52n, [sym("trunc"), sym("i32"), 0n]],
                [
                  sym("let"),
                  [
                    [
                      sym("s3"),
                      sym("i64"),
                      [
                        sym("call"),
                        "rt_w1s_shm_classify",
                        sym("bp"),
                        sym("want"),
                        [sym("zext"), sym("i64"), [sym("load-acq"), sym("i32"), sym("bp"), 44n]]
                      ]
                    ]
                  ],
                  [sym("if"), [sym("!="), sym("s3"), 0n], [sym("ret"), sym("s3")]]
                ],
                [sym("if"), [sym("!="), [sym("call"), "rt_w1s_shm_peer_dead", sym("fd1")], 0n], [sym("ret"), 3n]]
              ]
            ]
          ]
        ],
        [sym("ret"), 0n]
      ]
    ]
  ];
}

/** Part 8 of the xa-air-rt-w1s-unix-routines Alien-S routine bundle: 3 routines. */
// local
function xaAirRtW1sUnixRoutinesPart08(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1s_shm_call_finish",
      [[sym("hi"), sym("i64")], [sym("idx"), sym("i64")], [sym("st"), sym("i64")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [sym("!="), sym("st"), 1n],
        [sym("progn"), [sym("call-void"), "rt_w1s_shm_release", sym("idx"), 1n], [sym("ret"), [null]]]
      ],
      [
        sym("let*"),
        [
          [sym("ent"), sym("i64"), [sym("+"), [sym("sym-addr"), "rt_shm_tab"], [sym("shl"), sym("idx"), 6n]]],
          [sym("base"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ent")], 8n]],
          [sym("want"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ent")], 56n]],
          [sym("respw"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ent")], 40n]],
          [
            sym("rlen"),
            sym("i64"),
            [sym("zext"), sym("i64"), [sym("load-acq"), sym("i32"), [sym("i64->ptr"), sym("base")], 48n]]
          ]
        ],
        [
          sym("if"),
          [sym("u>"), sym("rlen"), [sym("shr"), sym("respw"), 32n]],
          [sym("progn"), [sym("call-void"), "rt_w1s_shm_release", sym("idx"), 1n], [sym("ret"), [null]]]
        ],
        [sym("call-void"), "rt_w1s_shm_release", sym("idx"), 0n],
        [sym("if"), [sym("=="), sym("rlen"), 0n], [sym("ret"), [sym("data"), "rt_d_empty"]]],
        [
          sym("let*"),
          [
            [
              sym("out"),
              sym("val"),
              [
                sym("if"),
                [sym("u>"), sym("rlen"), 67108864n],
                [sym("call"), "rt_w1s_str_alloc_large", sym("rlen"), 0n],
                [sym("call"), "rt_str_alloc", sym("rlen")]
              ]
            ],
            [sym("sp"), sym("ptr"), [sym("i64->ptr"), sym("ent")]],
            [sym("bp"), sym("ptr"), [sym("i64->ptr"), sym("base")]]
          ],
          [sym("call-void"), "rt_w1s_ux_lock"],
          [
            sym("if"),
            [
              sym("or"),
              [sym("!="), [sym("load"), sym("i64"), sym("sp"), 0n], sym("hi")],
              [sym("!="), [sym("load"), sym("i64"), sym("sp"), 24n], 0n]
            ],
            [sym("progn"), [sym("call-void"), "rt_w1s_ux_unlock"], [sym("ret"), [null]]]
          ],
          [
            sym("if"),
            [
              sym("or"),
              [sym("!="), [sym("zext"), sym("i64"), [sym("load-acq"), sym("i32"), sym("bp"), 32n]], sym("want")],
              [
                sym("!="),
                [sym("and"), [sym("zext"), sym("i64"), [sym("load-acq"), sym("i32"), sym("bp"), 44n]], 2147483647n],
                sym("want")
              ]
            ],
            [sym("progn"), [sym("call-void"), "rt_w1s_ux_unlock"], [sym("ret"), [null]]]
          ],
          [sym("store"), sym("i64"), sym("sp"), 24n, 2n],
          [sym("call-void"), "rt_w1s_ux_unlock"],
          [
            sym("memcpy"),
            [sym("i64->ptr"), [sym("+"), [sym("-"), [sym("val->i64"), sym("out")], 2n], 16n]],
            [sym("i64->ptr"), [sym("+"), sym("base"), [sym("and"), sym("respw"), 4294967295n]]],
            sym("rlen")
          ],
          [sym("call-void"), "rt_w1s_shm_release", sym("idx"), 0n],
          [sym("ret"), sym("out")]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_b_shm_ring_call",
      [[sym("h"), sym("val")], [sym("req"), sym("val")], [sym("timeout_ms"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [
          [
            sym("idx"),
            sym("i64"),
            [sym("call"), "rt_w1s_shm_call_begin", sym("h"), sym("req"), sym("timeout_ms")]
          ]
        ],
        [sym("if"), [sym("<"), sym("idx"), 0n], [sym("ret"), [null]]],
        [
          sym("let"),
          [[sym("st"), sym("i64"), [sym("call"), "rt_w1s_shm_call_wait", sym("idx"), 256n, -1n]]],
          [
            sym("if"),
            [sym("=="), sym("st"), 0n],
            [
              sym("let"),
              [[sym("tmo"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("timeout_ms")], 3n]]],
              [
                sym("if"),
                [sym("<="), sym("tmo"), 0n],
                [sym("set!"), sym("st"), [sym("call"), "rt_w1s_shm_call_wait", sym("idx"), 3744n, -1n]],
                [
                  sym("let"),
                  [[sym("dl"), sym("i64"), [sym("call"), "rt_w1s_shm_deadline", sym("tmo")]]],
                  [sym("set!"), sym("st"), [sym("call"), "rt_w1s_shm_call_wait", sym("idx"), 4000n, sym("dl")]]
                ]
              ]
            ]
          ],
          [
            sym("tailcall"),
            "rt_w1s_shm_call_finish",
            [sym("sar"), [sym("val->i64"), sym("h")], 3n],
            sym("idx"),
            sym("st")
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_b_shm_ring_close",
      [[sym("h"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("call-void"), "rt_w1s_shm_sb_chk"],
      [
        sym("let"),
        [[sym("hw"), sym("i64"), [sym("val->i64"), sym("h")]]],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("hw"), 7n], 0n],
          [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [null]]]
        ],
        [
          sym("let"),
          [[sym("hi"), sym("i64"), [sym("sar"), sym("hw"), 3n]]],
          [sym("if"), [sym("<"), sym("hi"), 32n], [sym("ret"), [null]]],
          [
            sym("let"),
            [[sym("idx"), sym("i64"), [sym("and"), sym("hi"), 31n]]],
            [sym("call-void"), "rt_w1s_ux_lock"],
            [
              sym("let*"),
              [
                [
                  sym("sp"),
                  sym("ptr"),
                  [sym("i64->ptr"), [sym("+"), [sym("sym-addr"), "rt_shm_tab"], [sym("shl"), sym("idx"), 6n]]]
                ],
                [sym("cur"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), 0n]],
                [sym("st"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), 24n]]
              ],
              [
                sym("if"),
                [sym("or"), [sym("!="), sym("cur"), sym("hi")], [sym("!="), [sym("and"), sym("st"), 1n], 0n]],
                [sym("progn"), [sym("call-void"), "rt_w1s_ux_unlock"], [sym("ret"), [null]]]
              ],
              [
                sym("if"),
                [sym("!="), [sym("and"), sym("st"), 2n], 0n],
                [
                  sym("progn"),
                  [sym("store"), sym("i64"), sym("sp"), 0n, 0n],
                  [sym("store"), sym("i64"), sym("sp"), 24n, [sym("or"), sym("st"), 1n]],
                  [sym("call-void"), "rt_w1s_ux_unlock"],
                  [sym("ret"), [sym("true")]]
                ],
                [
                  sym("let"),
                  [
                    [sym("base"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), 8n]],
                    [sym("sz"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), 16n]],
                    [sym("fd1"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), 48n]]
                  ],
                  [sym("memset"), sym("sp"), 0n, 64n],
                  [sym("call-void"), "rt_w1s_ux_unlock"],
                  [sym("call-void"), "rt_w1s_shm_unmap", sym("base"), sym("sz"), sym("fd1")],
                  [sym("ret"), [sym("true")]]
                ]
              ]
            ]
          ]
        ]
      ]
    ]
  ];
}

/** Assembles the unix-routines Alien-S v2 routine bundle by appending its 8 decomposed parts. */
export function xaAirRtW1sUnixRoutines(): unknown {
  return append(
    xaAirRtW1sUnixRoutinesPart01(),
    xaAirRtW1sUnixRoutinesPart02(),
    xaAirRtW1sUnixRoutinesPart03(),
    xaAirRtW1sUnixRoutinesPart04(),
    xaAirRtW1sUnixRoutinesPart05(),
    xaAirRtW1sUnixRoutinesPart06(),
    xaAirRtW1sUnixRoutinesPart07(),
    xaAirRtW1sUnixRoutinesPart08()
  );
}

