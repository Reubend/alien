// [Alien pure view (ts) | 28 fns, 0 structs | 0 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const sym = (s: string): symbol => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name

/** Emit the nofollow lstat helper and Unix-domain listen. */
// local
function xaAcrReactorUnixListenRoutines(): unknown {
  return [
    [
      sym("routine"),
      "rt_acr_ux_lstat",
      [[sym("cpath"), sym("i64")], [sym("out_i"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [
          sym("android"),
          [
            sym("let"),
            [[sym("buf"), sym("ptr"), [sym("alloca"), 256n]]],
            [sym("memset"), sym("buf"), 0n, 256n],
            [
              sym("let"),
              [
                [
                  sym("rc"),
                  sym("i64"),
                  [sym("sys"), sym("newfstatat"), -100n, sym("cpath"), [sym("ptr->i64"), sym("buf")], 256n]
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
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("out_i")], 0n, sym("mode")],
                [
                  sym("store"),
                  sym("i64"),
                  [sym("i64->ptr"), sym("out_i")],
                  24n,
                  [sym("load"), sym("i64"), sym("buf"), 8n]
                ],
                [
                  sym("store"),
                  sym("i64"),
                  [sym("i64->ptr"), sym("out_i")],
                  32n,
                  [sym("or"), [sym("shl"), sym("maj"), 32n], sym("min")]
                ],
                [sym("ret"), 0n]
              ]
            ]
          ]
        ],
        [
          sym("portable"),
          [
            sym("let"),
            [[sym("buf"), sym("ptr"), [sym("alloca"), 256n]]],
            [sym("memset"), sym("buf"), 0n, 256n],
            [
              sym("let"),
              [
                [
                  sym("rc"),
                  sym("i64"),
                  [sym("sys"), sym("statx"), -100n, sym("cpath"), 2304n, 2047n, [sym("ptr->i64"), sym("buf")]]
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
                    [sym("i64->ptr"), sym("out_i")],
                    0n,
                    [sym("and"), [sym("zext"), sym("i64"), [sym("load"), sym("i16"), sym("buf"), 28n]], 65535n]
                  ],
                  [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), sym("out_i")],
                    24n,
                    [sym("load"), sym("i64"), sym("buf"), 32n]
                  ],
                  [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), sym("out_i")],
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
                [
                  sym("progn"),
                  [sym("memset"), sym("buf"), 0n, 256n],
                  [
                    sym("set!"),
                    sym("rc"),
                    [sym("sys"), sym("newfstatat"), -100n, sym("cpath"), [sym("ptr->i64"), sym("buf")], 256n]
                  ],
                  [
                    sym("if"),
                    [sym("=="), sym("rc"), 0n],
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
                      [sym("store"), sym("i64"), [sym("i64->ptr"), sym("out_i")], 0n, sym("mode")],
                      [
                        sym("store"),
                        sym("i64"),
                        [sym("i64->ptr"), sym("out_i")],
                        24n,
                        [sym("load"), sym("i64"), sym("buf"), 8n]
                      ],
                      [
                        sym("store"),
                        sym("i64"),
                        [sym("i64->ptr"), sym("out_i")],
                        32n,
                        [sym("or"), [sym("shl"), sym("maj"), 32n], sym("min")]
                      ],
                      [sym("ret"), 0n]
                    ]
                  ]
                ]
              ],
              [sym("ret"), sym("rc")]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_unix_listen",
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
            [[sym("sfd"), sym("i64"), [sym("sys"), sym("socket"), 1n, 526337n, 0n]]],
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
                [sym("st_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 48n]]]
              ],
              [sym("call-void"), "rt_w1s_fill_sockaddr", sym("sa"), sym("path")],
              [
                sym("let"),
                [[sym("path_cstr"), sym("i64"), [sym("+"), sym("sa"), 2n]]],
                [
                  sym("if"),
                  [sym("<"), [sym("sys"), sym("bind"), sym("sfd"), sym("sa"), 110n], 0n],
                  [sym("progn"), [sym("sys-void"), sym("close"), sym("sfd")], [sym("ret"), [null]]]
                ],
                [
                  sym("if"),
                  [sym("<"), [sym("call"), "rt_acr_ux_lstat", sym("path_cstr"), sym("st_i")], 0n],
                  [sym("progn"), [sym("sys-void"), sym("close"), sym("sfd")], [sym("ret"), [null]]]
                ],
                [
                  sym("let*"),
                  [
                    [sym("mode"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st_i")], 0n]],
                    [sym("ino"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st_i")], 24n]],
                    [sym("dev"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st_i")], 32n]]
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
                      [sym("<"), [sym("sys"), sym("listen"), sym("sfd"), 128n], 0n]
                    ],
                    [
                      sym("progn"),
                      [
                        sym("if"),
                        [sym("=="), [sym("call"), "rt_acr_ux_lstat", sym("path_cstr"), sym("st_i")], 0n],
                        [
                          sym("let"),
                          [
                            [sym("cur_mode"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st_i")], 0n]],
                            [sym("cur_ino"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st_i")], 24n]],
                            [sym("cur_dev"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st_i")], 32n]]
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
                        sym("if"),
                        [sym("=="), [sym("call"), "rt_acr_ux_lstat", sym("path_cstr"), sym("st_i")], 0n],
                        [
                          sym("let"),
                          [
                            [sym("cur_mode"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st_i")], 0n]],
                            [sym("cur_ino"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st_i")], 24n]],
                            [sym("cur_dev"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st_i")], 32n]]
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
                      ]
                    ],
                    [sym("ret"), sym("pub")]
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

/** Emit Unix-domain connect and accept. */
// local
function xaAcrReactorUnixConnectRoutines(): unknown {
  return [
    [
      sym("routine"),
      "rt_acr_unix_connect",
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
            [[sym("sfd"), sym("i64"), [sym("sys"), sym("socket"), 1n, 526337n, 0n]]],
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
                [sym("retries"), sym("i64"), 0n]
              ],
              [sym("call-void"), "rt_w1s_fill_sockaddr", sym("sa"), sym("path")],
              [
                sym("while"),
                [sym("=="), 1n, 1n],
                [
                  sym("let"),
                  [[sym("rc"), sym("i64"), [sym("sys"), sym("connect"), sym("sfd"), sym("sa"), 110n]]],
                  [sym("if"), [sym("=="), sym("rc"), 0n], [sym("break")]],
                  [sym("if"), [sym("=="), sym("rc"), -4n], [sym("continue")]],
                  [
                    sym("if"),
                    [sym("=="), sym("rc"), -115n],
                    [
                      sym("let"),
                      [[sym("ev"), sym("i64"), [sym("call"), "rt_acr_reactor_wait_fd", sym("sfd"), 4n, -1n]]],
                      [
                        sym("if"),
                        [sym("<="), sym("ev"), 0n],
                        [sym("progn"), [sym("sys-void"), sym("close"), sym("sfd")], [sym("ret"), [null]]]
                      ],
                      [
                        sym("let"),
                        [[sym("so_err"), sym("ptr"), [sym("alloca"), 8n]], [sym("optlen"), sym("ptr"), [sym("alloca"), 8n]]],
                        [sym("store"), sym("i32"), sym("so_err"), 0n, [sym("trunc"), sym("i32"), 0n]],
                        [sym("store"), sym("i32"), sym("optlen"), 0n, [sym("trunc"), sym("i32"), 4n]],
                        [
                          sym("impl"),
                          [
                            sym("apple"),
                            [
                              sym("if"),
                              [
                                sym("or"),
                                [
                                  sym("<"),
                                  [sym("call"), "rt_pal_getsockopt", sym("sfd"), 1n, 4n, [sym("ptr->i64"), sym("so_err")], [sym("ptr->i64"), sym("optlen")]],
                                  0n
                                ],
                                [sym("!="), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("so_err"), 0n]], 0n]
                              ],
                              [sym("progn"), [sym("sys-void"), sym("close"), sym("sfd")], [sym("ret"), [null]]]
                            ]
                          ],
                          [
                            sym("portable"),
                            [
                              sym("if"),
                              [
                                sym("or"),
                                [
                                  sym("<"),
                                  [sym("sys"), sym("getsockopt"), sym("sfd"), 1n, 4n, [sym("ptr->i64"), sym("so_err")], [sym("ptr->i64"), sym("optlen")]],
                                  0n
                                ],
                                [sym("!="), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("so_err"), 0n]], 0n]
                              ],
                              [sym("progn"), [sym("sys-void"), sym("close"), sym("sfd")], [sym("ret"), [null]]]
                            ]
                          ]
                        ],
                        [sym("break")]
                      ]
                    ]
                  ],
                  [
                    sym("if"),
                    [sym("=="), sym("rc"), -11n],
                    [
                      sym("progn"),
                      [sym("set!"), sym("retries"), [sym("+"), sym("retries"), 1n]],
                      [
                        sym("if"),
                        [sym(">"), sym("retries"), 500n],
                        [sym("progn"), [sym("sys-void"), sym("close"), sym("sfd")], [sym("ret"), [null]]]
                      ],
                      [sym("call"), "rt_acr_reactor_wait_fd", sym("sfd"), 4n, 10n],
                      [sym("continue")]
                    ]
                  ],
                  [sym("sys-void"), sym("close"), sym("sfd")],
                  [sym("ret"), [null]]
                ]
              ],
              [sym("tailcall"), "rt_w1s_ux_fd_publish", sym("sfd")]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_unix_accept",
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
          [[sym("lfd"), sym("i64"), [sym("call"), "rt_w1s_ux_fd_get", [sym("sar"), sym("hw"), 3n], 0n]]],
          [sym("if"), [sym("<"), sym("lfd"), 0n], [sym("ret"), [null]]],
          [
            sym("let"),
            [[sym("cfd"), sym("i64"), -1n]],
            [
              sym("while"),
              [sym("=="), 1n, 1n],
              [sym("set!"), sym("cfd"), [sym("sys"), sym("accept4"), sym("lfd"), 0n, 0n, 526336n]],
              [sym("if"), [sym("=="), sym("cfd"), -4n], [sym("continue")]],
              [
                sym("if"),
                [sym("=="), sym("cfd"), -11n],
                [
                  sym("let"),
                  [
                    [
                      sym("ev"),
                      sym("i64"),
                      [
                        sym("call"),
                        "rt_acr_reactor_wait_fd_key",
                        sym("lfd"),
                        1n,
                        -1n,
                        [sym("or"), [sym("shl"), 1n, 62n], [sym("+"), [sym("sar"), sym("hw"), 3n], 1n]]
                      ]
                    ]
                  ],
                  [sym("if"), [sym(">"), sym("ev"), 0n], [sym("continue")]],
                  [sym("set!"), sym("cfd"), -1n],
                  [sym("break")]
                ]
              ],
              [sym("break")]
            ],
            [sym("call-void"), "rt_acr_reactor_del_fd", sym("lfd"), 1n],
            [sym("sys-void"), sym("close"), sym("lfd")],
            [sym("if"), [sym("<"), sym("cfd"), 0n], [sym("ret"), [null]]],
            [sym("tailcall"), "rt_w1s_ux_fd_publish", sym("cfd")]
          ]
        ]
      ]
    ]
  ];
}

/** Emit the shared non-blocking Unix-domain line reader. */
// local
function xaAcrReactorUnixReadRoutines(): unknown {
  return [[sym("routine"), "rt_acr_ux_read_line_impl", [[sym("h"), sym("val")], [sym("max_b"), sym("i64")], [sym("tmo_ms"), sym("i64")]], sym("->"), [sym("val")], [sym("call-void"), "rt_w1s_ux_sb_chk"], [sym("let"), [[sym("hw"), sym("i64"), [sym("val->i64"), sym("h")]]], [
    sym("if"),
    [sym("!="), [sym("and"), sym("hw"), 7n], 0n],
    [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [null]]]
  ], [sym("let"), [[sym("fd"), sym("i64"), [sym("call"), "rt_w1s_ux_fd_get", [sym("sar"), sym("hw"), 3n], 0n]]], [sym("if"), [sym("<"), sym("fd"), 0n], [sym("ret"), [null]]], [sym("let"), [[sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]], [sym("deadline"), sym("i64"), -1n]], [
    sym("store"),
    sym("i64"),
    [sym("i64->ptr"), [sym("+"), sym("tc"), 65520n]],
    0n,
    [sym("+"), sym("fd"), 1n]
  ], [
    sym("if"),
    [sym(">="), sym("tmo_ms"), 0n],
    [
      sym("let"),
      [[sym("now"), sym("i64"), [sym("call"), "rt_acr_now_ns"]]],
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
  ], [sym("let*"), [
    [
      sym("cap"),
      sym("i64"),
      [sym("if"), [sym(">="), sym("tmo_ms"), 0n], [sym("+"), sym("max_b"), 1n], sym("max_b")]
    ],
    [sym("buf"), sym("i64"), [sym("call"), "rt_w1s_mmap_anon", sym("cap"), 1n]]
  ], [
    sym("if"),
    [sym("<="), sym("buf"), 0n],
    [
      sym("progn"),
      [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 65520n]], 0n, 0n],
      [sym("sys-void"), sym("close"), sym("fd")],
      [sym("ret"), [null]]
    ]
  ], [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 88n]], 0n, sym("buf")], [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 312n]], 0n, sym("cap")], [
    sym("let"),
    [
      [sym("n"), sym("i64"), 0n],
      [sym("got"), sym("i64"), 0n],
      [sym("failed"), sym("i64"), 0n],
      [sym("peek_buf"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 4096n]]]
    ],
    [
      sym("while"),
      [sym("=="), 1n, 1n],
      [
        sym("if"),
        [sym(">="), sym("deadline"), 0n],
        [
          sym("let"),
          [[sym("left"), sym("i64"), [sym("-"), sym("deadline"), [sym("call"), "rt_acr_now_ns"]]]],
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
            [sym("sys"), sym("recvfrom"), sym("fd"), sym("peek_buf"), sym("want"), 66n, 0n, 0n]
          ]
        ],
        [sym("if"), [sym("=="), sym("rc"), -4n], [sym("continue")]],
        [
          sym("if"),
          [sym("=="), sym("rc"), -11n],
          [
            sym("let"),
            [[sym("wms"), sym("i64"), -1n]],
            [
              sym("if"),
              [sym(">="), sym("deadline"), 0n],
              [
                sym("let"),
                [[sym("left"), sym("i64"), [sym("-"), sym("deadline"), [sym("call"), "rt_acr_now_ns"]]]],
                [
                  sym("if"),
                  [sym("<="), sym("left"), 0n],
                  [sym("progn"), [sym("set!"), sym("failed"), 1n], [sym("break")]]
                ],
                [sym("set!"), sym("wms"), [sym("sdiv"), [sym("+"), sym("left"), 999999n], 1000000n]],
                [sym("if"), [sym("<"), sym("wms"), 1n], [sym("set!"), sym("wms"), 1n]]
              ]
            ],
            [
              sym("let"),
              [
                [
                  sym("ev"),
                  sym("i64"),
                  [
                    sym("call"),
                    "rt_acr_reactor_wait_fd_key",
                    sym("fd"),
                    1n,
                    sym("wms"),
                    [sym("or"), [sym("shl"), 1n, 62n], [sym("+"), [sym("sar"), sym("hw"), 3n], 1n]]
                  ]
                ]
              ],
              [sym("if"), [sym(">"), sym("ev"), 0n], [sym("continue")]],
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
              [sym("off"), sym("i64"), 0n],
              [sym("c_err"), sym("i64"), 0n]
            ],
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
                      [sym("+"), [sym("+"), sym("buf"), sym("n")], sym("off")],
                      [sym("-"), sym("consume"), sym("off")],
                      64n,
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
                      [sym("and"), [sym(">="), sym("deadline"), 0n], [sym("<="), [sym("-"), sym("deadline"), [sym("call"), "rt_acr_now_ns"]], 0n]],
                      [sym("progn"), [sym("set!"), sym("c_err"), 1n], [sym("break")]]
                    ],
                    [sym("continue")]
                  ]
                ],
                [
                  sym("if"),
                  [sym("=="), sym("crc"), -11n],
                  [
                    sym("let"),
                    [[sym("wms"), sym("i64"), -1n]],
                    [
                      sym("if"),
                      [sym(">="), sym("deadline"), 0n],
                      [sym("let"), [[sym("left"), sym("i64"), [sym("-"), sym("deadline"), [sym("call"), "rt_acr_now_ns"]]]], [sym("if"), [sym("<="), sym("left"), 0n], [sym("progn"), [sym("set!"), sym("c_err"), 1n], [sym("break")]]], [sym("set!"), sym("wms"), [sym("sdiv"), [sym("+"), sym("left"), 999999n], 1000000n]], [sym("if"), [sym("<"), sym("wms"), 1n], [sym("set!"), sym("wms"), 1n]]]
                    ],
                    [
                      sym("let"),
                      [[sym("ev"), sym("i64"), [sym("call"), "rt_acr_reactor_wait_fd_key", sym("fd"), 1n, sym("wms"), [sym("or"), [sym("shl"), 1n, 62n], [sym("+"), [sym("sar"), sym("hw"), 3n], 1n]]]]],
                      [sym("if"), [sym(">"), sym("ev"), 0n], [sym("continue")]],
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
    [sym("call-void"), "rt_acr_reactor_del_fd", sym("fd"), 1n],
    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 65520n]], 0n, 0n],
    [sym("sys-void"), sym("close"), sym("fd")],
    [
      sym("if"),
      [sym("or"), [sym("!="), sym("failed"), 0n], [sym("=="), sym("got"), 0n]],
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
      ],
      [sym("set!"), sym("n"), [sym("-"), sym("n"), 1n]]
    ],
    [
      sym("let"),
      [[sym("s"), sym("val"), [sym("call"), "rt_w1s_str_from_buf", sym("buf"), sym("n")]]],
      [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 88n]], 0n, 0n],
      [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 312n]], 0n, 0n],
      [sym("sys-void"), sym("munmap"), sym("buf"), sym("cap")],
      [sym("ret"), sym("s")]
    ]
  ]]]]]]];
}

/** Emit the line-read entry points, the shared writer, write entry points and close. */
// local
function xaAcrReactorUnixWriteRoutines(): unknown {
  return [
    [
      sym("routine"),
      "rt_acr_unix_read_line",
      [[sym("h"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("tailcall"), "rt_acr_ux_read_line_impl", sym("h"), 16777216n, -1n]
    ],
    [
      sym("routine"),
      "rt_acr_unix_read_line_bounded",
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
          [sym("tailcall"), "rt_acr_ux_read_line_impl", sym("h"), sym("mb"), sym("tm")]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_ux_write_impl",
      [[sym("h"), sym("val")], [sym("s"), sym("val")], [sym("tmo_ms"), sym("i64")]],
      sym("->"),
      [sym("val")],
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
            sym("let"),
            [[sym("deadline"), sym("i64"), -1n]],
            [
              sym("if"),
              [sym(">="), sym("tmo_ms"), 0n],
              [
                sym("let"),
                [[sym("now"), sym("i64"), [sym("call"), "rt_acr_now_ns"]]],
                [
                  sym("if"),
                  [sym("<"), sym("now"), 0n],
                  [sym("progn"), [sym("sys-void"), sym("close"), sym("fd")], [sym("ret"), [null]]]
                ],
                [
                  sym("let-mv"),
                  [[sym("dl"), sym("i64")], [sym("ovf"), sym("b1")]],
                  [sym("add-ovf"), sym("now"), [sym("*"), sym("tmo_ms"), 1000000n]],
                  [
                    sym("if"),
                    sym("ovf"),
                    [sym("progn"), [sym("sys-void"), sym("close"), sym("fd")], [sym("ret"), [null]]]
                  ],
                  [sym("set!"), sym("deadline"), sym("dl")]
                ]
              ]
            ],
            [
              sym("let*"),
              [
                [
                  sym("slen"),
                  sym("i64"),
                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("s")], 2n]], 8n]
                ],
                [sym("off"), sym("i64"), 0n],
                [sym("ok"), sym("i64"), 1n]
              ],
              [
                sym("while"),
                [sym("<"), sym("off"), sym("slen")],
                [
                  sym("if"),
                  [sym(">="), sym("deadline"), 0n],
                  [
                    sym("if"),
                    [sym("<="), [sym("-"), sym("deadline"), [sym("call"), "rt_acr_now_ns"]], 0n],
                    [sym("progn"), [sym("set!"), sym("ok"), 0n], [sym("break")]]
                  ]
                ],
                [
                  sym("let*"),
                  [
                    [
                      sym("p"),
                      sym("i64"),
                      [sym("+"), [sym("+"), [sym("-"), [sym("val->i64"), sym("s")], 2n], 16n], sym("off")]
                    ],
                    [
                      sym("rc"),
                      sym("i64"),
                      [
                        sym("sys"),
                        sym("sendto"),
                        sym("fd"),
                        sym("p"),
                        [sym("-"), sym("slen"), sym("off")],
                        16448n,
                        0n,
                        0n
                      ]
                    ]
                  ],
                  [sym("if"), [sym("=="), sym("rc"), -4n], [sym("continue")]],
                  [
                    sym("if"),
                    [sym("=="), sym("rc"), -11n],
                    [
                      sym("let"),
                      [[sym("wms"), sym("i64"), -1n]],
                      [
                        sym("if"),
                        [sym(">="), sym("deadline"), 0n],
                        [
                          sym("let"),
                          [[sym("left"), sym("i64"), [sym("-"), sym("deadline"), [sym("call"), "rt_acr_now_ns"]]]],
                          [
                            sym("if"),
                            [sym("<="), sym("left"), 0n],
                            [sym("progn"), [sym("set!"), sym("ok"), 0n], [sym("break")]]
                          ],
                          [sym("set!"), sym("wms"), [sym("sdiv"), [sym("+"), sym("left"), 999999n], 1000000n]],
                          [sym("if"), [sym("<"), sym("wms"), 1n], [sym("set!"), sym("wms"), 1n]]
                        ]
                      ],
                      [
                        sym("let"),
                        [
                          [
                            sym("ev"),
                            sym("i64"),
                            [
                              sym("call"),
                              "rt_acr_reactor_wait_fd_key",
                              sym("fd"),
                              4n,
                              sym("wms"),
                              [sym("or"), [sym("shl"), 1n, 62n], [sym("+"), [sym("sar"), sym("hw"), 3n], 1n]]
                            ]
                          ]
                        ],
                        [sym("if"), [sym(">"), sym("ev"), 0n], [sym("continue")]],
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
                  [sym("set!"), sym("off"), [sym("+"), sym("off"), sym("rc")]]
                ]
              ],
              [sym("call-void"), "rt_acr_reactor_del_fd", sym("fd"), 1n],
              [sym("sys-void"), sym("close"), sym("fd")],
              [sym("ret"), [sym("if"), [sym("!="), sym("ok"), 0n], [sym("true")], [null]]]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_unix_write",
      [[sym("h"), sym("val")], [sym("s"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("call-void"), "rt_w1s_ux_sb_chk"],
      [sym("tailcall"), "rt_acr_ux_write_impl", sym("h"), sym("s"), -1n]
    ],
    [
      sym("routine"),
      "rt_acr_unix_write_bounded",
      [[sym("h"), sym("val")], [sym("s"), sym("val")], [sym("timeout_ms"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("call-void"), "rt_w1s_ux_sb_chk"],
      [
        sym("let"),
        [[sym("tw"), sym("i64"), [sym("val->i64"), sym("timeout_ms")]]],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("tw"), 7n], 0n],
          [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [null]]]
        ],
        [
          sym("let"),
          [[sym("tm"), sym("i64"), [sym("sar"), sym("tw"), 3n]]],
          [
            sym("if"),
            [sym("or"), [sym("<"), sym("tm"), 1n], [sym(">"), sym("tm"), 60000n]],
            [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [null]]]
          ],
          [sym("tailcall"), "rt_acr_ux_write_impl", sym("h"), sym("s"), sym("tm")]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_unix_close",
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
          sym("let*"),
          [
            [sym("uh"), sym("i64"), [sym("sar"), sym("hw"), 3n]],
            [sym("fd"), sym("i64"), [sym("call"), "rt_w1s_ux_fd_get", sym("uh"), 1n]]
          ],
          [sym("if"), [sym("<"), sym("fd"), 0n], [sym("ret"), [null]]],
          [sym("sys-void"), sym("shutdown"), sym("fd"), 2n],
          [
            sym("call-void"),
            "rt_acr_reactor_cancel_key",
            [sym("or"), [sym("shl"), 1n, 62n], [sym("+"), sym("uh"), 1n]]
          ],
          [sym("call-void"), "rt_acr_reactor_del_fd", sym("fd"), 1n],
          [sym("sys-void"), sym("close"), sym("fd")],
          [sym("ret"), [sym("true")]]
        ]
      ]
    ]
  ];
}

/** Return Alien-S v2 routines for all 8 non-blocking green-actor unix-* builtins. */
export function xaAcrReactorUnixRoutines(): unknown {
  return xaAcrReactorConcat(
    [
      xaAcrReactorUnixListenRoutines(),
      xaAcrReactorUnixConnectRoutines(),
      xaAcrReactorUnixReadRoutines(),
      xaAcrReactorUnixWriteRoutines()
    ]
  );
}

/** Emit the owned handle table lock, publication, slot lookup and liveness checks. */
// local
function xaAcrReactorTcpTableRoutines(): unknown {
  return [
    [
      sym("routine"),
      "rt_acr_tcp_fd_lock_ptr",
      [[sym("h"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("ret"),
        [sym("+"), [sym("sym-addr"), "acr_tcp_fd_locks"], [sym("shl"), [sym("and"), sym("h"), 63n], 6n]]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_tcp_fd_publish",
      [[sym("fd"), sym("i64")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [sym("tailcall"), "rt_acr_tcp_fd_publish_kind", sym("fd"), 0n]
    ],
    [
      sym("routine"),
      "rt_acr_tcp_fd_publish_stream",
      [[sym("fd"), sym("i64")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [sym("tailcall"), "rt_acr_tcp_fd_publish_kind", sym("fd"), 1n]
    ],
    [
      sym("routine"),
      "rt_acr_tcp_fd_publish_kind",
      [[sym("fd"), sym("i64")], [sym("kind"), sym("i64")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [sym("or"), [sym("<"), sym("fd"), 0n], [sym("u>="), sym("fd"), 1048576n]],
        [
          sym("progn"),
          [sym("if"), [sym(">="), sym("fd"), 0n], [sym("sys-void"), sym("close"), sym("fd")]],
          [sym("ret"), [null]]
        ]
      ],
      [
        sym("let"),
        [
          [sym("init_lk"), sym("i64"), [sym("sym-addr"), "acr_tcp_fd_lock"]],
          [sym("tp"), sym("i64"), [sym("sym-addr"), "acr_tcp_fd_tbl"]]
        ],
        [sym("call-void"), "rt_spin_lock", sym("init_lk")],
        [
          sym("let"),
          [[sym("tbl"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tp")], 0n]]],
          [
            sym("if"),
            [sym("=="), sym("tbl"), 0n],
            [
              sym("progn"),
              [sym("set!"), sym("tbl"), [sym("sys"), sym("mmap"), 0n, 67108864n, 3n, 16418n, -1n, 0n]],
              [
                sym("if"),
                [sym("or"), [sym("<="), sym("tbl"), 0n], [sym("u>"), sym("tbl"), -4096n]],
                [
                  sym("progn"),
                  [sym("call-void"), "rt_spin_unlock", sym("init_lk")],
                  [sym("sys-void"), sym("close"), sym("fd")],
                  [sym("ret"), [null]]
                ]
              ],
              [
                sym("impl"),
                [sym("linux-kernel"), [sym("call"), "rt_acr_madvise", sym("tbl"), 67108864n, 15n]],
                [sym("portable"), [sym("progn")]]
              ],
              [
                sym("impl"),
                [sym("apple"), [sym("progn")]],
                [sym("android"), [sym("progn")]],
                [sym("windows"), [sym("progn")]],
                [
                  sym("portable"),
                  [
                    sym("if"),
                    [
                      sym("and"),
                      [
                        sym("=="),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_opt_sbworker"]], 0n],
                        0n
                      ],
                      [sym("!="), [sym("tc-load"), sym("sandbox")], 2n],
                      [sym("=="), [sym("call"), "rt_acr_sys_membarrier", 16n, 0n], 0n]
                    ],
                    [
                      sym("let"),
                      [[sym("pins"), sym("i64"), [sym("sys"), sym("mmap"), 0n, 16384n, 3n, 34n, -1n, 0n]]],
                      [
                        sym("if"),
                        [sym("and"), [sym(">"), sym("pins"), 0n], [sym("u<="), sym("pins"), -4096n]],
                        [
                          sym("progn"),
                          [
                            sym("store-rel"),
                            sym("i64"),
                            [sym("i64->ptr"), [sym("sym-addr"), "acr_tcp_fd_pins_raw"]],
                            0n,
                            sym("pins")
                          ],
                          [
                            sym("store-rel"),
                            sym("i64"),
                            [sym("i64->ptr"), [sym("sym-addr"), "acr_tcp_fd_pins"]],
                            0n,
                            sym("pins")
                          ]
                        ]
                      ]
                    ]
                  ]
                ]
              ],
              [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("tp")], 0n, sym("tbl")]
            ]
          ],
          [sym("call-void"), "rt_spin_unlock", sym("init_lk")],
          [
            sym("let"),
            [
              [sym("start"), sym("i64"), [sym("and"), sym("fd"), 1048575n]],
              [sym("step"), sym("i64"), 0n],
              [sym("h"), sym("i64"), -1n]
            ],
            [
              sym("while"),
              [sym("<"), sym("step"), 1048576n],
              [
                sym("let*"),
                [
                  [sym("i"), sym("i64"), [sym("and"), [sym("+"), sym("start"), sym("step")], 1048575n]],
                  [sym("ep"), sym("i64"), [sym("+"), sym("tbl"), [sym("shl"), sym("i"), 6n]]]
                ],
                [
                  sym("if"),
                  [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("ep")], 8n], 0n],
                  [
                    sym("let"),
                    [[sym("lk"), sym("i64"), [sym("call"), "rt_acr_tcp_fd_lock_ptr", sym("i")]]],
                    [sym("call-void"), "rt_spin_lock", sym("lk")],
                    [
                      sym("if"),
                      [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ep")], 8n], 0n],
                      [
                        sym("let"),
                        [
                          [
                            sym("gen"),
                            sym("i64"),
                            [
                              sym("and"),
                              [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ep")], 0n], 1n],
                              1099511627775n
                            ]
                          ],
                          [sym("hip"), sym("ptr"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tcp_fd_hi"]]],
                          [sym("want_hi"), sym("i64"), [sym("+"), sym("i"), 1n]]
                        ],
                        [sym("if"), [sym("=="), sym("gen"), 0n], [sym("set!"), sym("gen"), 1n]],
                        [
                          sym("while"),
                          [sym("<"), [sym("load-acq"), sym("i64"), sym("hip"), 0n], sym("want_hi")],
                          [
                            sym("let"),
                            [[sym("cur_hi"), sym("i64"), [sym("load-acq"), sym("i64"), sym("hip"), 0n]]],
                            [sym("if"), [sym(">="), sym("cur_hi"), sym("want_hi")], [sym("break")]],
                            [
                              sym("let-mv"),
                              [[sym("_oh"), sym("i64")], [sym("ok_h"), sym("b1")]],
                              [sym("cas"), sym("i64"), sym("hip"), 0n, sym("cur_hi"), sym("want_hi")],
                              [sym("if"), sym("ok_h"), [sym("break")]]
                            ]
                          ]
                        ],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ep")], 0n, sym("gen")],
                        [sym("call-void"), "rt_acr_upb_spill_drop", sym("ep")],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ep")], 16n, 0n],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ep")], 24n, sym("kind")],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ep")], 48n, 0n],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ep")], 56n, 0n],
                        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("ep")], 8n, [sym("+"), sym("fd"), 1n]],
                        [sym("set!"), sym("h"), [sym("or"), sym("i"), [sym("shl"), sym("gen"), 20n]]]
                      ]
                    ],
                    [sym("call-void"), "rt_spin_unlock", sym("lk")]
                  ]
                ]
              ],
              [sym("if"), [sym(">="), sym("h"), 0n], [sym("break")]],
              [sym("set!"), sym("step"), [sym("+"), sym("step"), 1n]]
            ],
            [
              sym("if"),
              [sym("<"), sym("h"), 0n],
              [sym("progn"), [sym("sys-void"), sym("close"), sym("fd")], [sym("ret"), [null]]]
            ],
            [sym("ret"), [sym("fix-word"), [sym("shl"), sym("h"), 3n]]]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_tcp_fd_slot_locked",
      [[sym("h"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [sym("or"), [sym("<"), sym("h"), 1048576n], [sym("u>="), sym("h"), 1152921504606846976n]],
        [sym("ret"), 0n]
      ],
      [
        sym("let"),
        [
          [
            sym("tbl"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tcp_fd_tbl"]], 0n]
          ]
        ],
        [sym("if"), [sym("=="), sym("tbl"), 0n], [sym("ret"), 0n]],
        [
          sym("let*"),
          [
            [sym("ep"), sym("i64"), [sym("+"), sym("tbl"), [sym("shl"), [sym("and"), sym("h"), 1048575n], 6n]]],
            [sym("st"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ep")], 8n]]
          ],
          [
            sym("if"),
            [
              sym("or"),
              [sym("=="), [sym("and"), sym("st"), 2097151n], 0n],
              [sym("!="), [sym("and"), sym("st"), 2097152n], 0n],
              [
                sym("!="),
                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ep")], 0n],
                [sym("shr"), sym("h"), 20n]
              ]
            ],
            [sym("ret"), 0n]
          ],
          [sym("ret"), sym("ep")]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_tcp_fd_live_p",
      [[sym("h"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [sym("or"), [sym("<"), sym("h"), 1048576n], [sym("u>="), sym("h"), 1152921504606846976n]],
        [sym("ret"), 0n]
      ],
      [
        sym("let"),
        [
          [
            sym("tbl"),
            sym("i64"),
            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tcp_fd_tbl"]], 0n]
          ]
        ],
        [sym("if"), [sym("=="), sym("tbl"), 0n], [sym("ret"), 0n]],
        [
          sym("let*"),
          [
            [sym("ep"), sym("i64"), [sym("+"), sym("tbl"), [sym("shl"), [sym("and"), sym("h"), 1048575n], 6n]]],
            [sym("st"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("ep")], 8n]],
            [sym("gen"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("ep")], 0n]]
          ],
          [
            sym("ret"),
            [
              sym("if"),
              [
                sym("and"),
                [sym("!="), [sym("and"), sym("st"), 2097151n], 0n],
                [sym("=="), [sym("and"), sym("st"), 2097152n], 0n],
                [sym("=="), sym("gen"), [sym("shr"), sym("h"), 20n]]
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

/** Emit asymmetric-barrier per-worker hazard unpin helper. */
// local
function xaAcrReactorTcpPinRoutines(): unknown {
  return [
    [
      sym("routine"),
      "rt_acr_tcp_fd_unpin_cur",
      null,
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [
            sym("pins"),
            sym("i64"),
            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tcp_fd_pins_raw"]], 0n]
          ]
        ],
        [
          sym("if"),
          [sym("!="), sym("pins"), 0n],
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
              [sym("!="), sym("cw"), 0n],
              [
                sym("store-rel"),
                sym("i64"),
                [
                  sym("i64->ptr"),
                  [
                    sym("+"),
                    sym("pins"),
                    [sym("shl"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cw")], 72n], 6n]
                  ]
                ],
                0n,
                0n
              ]
            ]
          ]
        ]
      ]
    ]
  ];
}

/** Emit handle reference get and take routines. */
// local
function xaAcrReactorTcpRefRoutines(): unknown {
  return [
    [
      sym("routine"),
      "rt_acr_tcp_fd_get",
      [[sym("h"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [sym("or"), [sym("<"), sym("h"), 1048576n], [sym("u>="), sym("h"), 1152921504606846976n]],
        [sym("ret"), -1n]
      ],
      [
        sym("let"),
        [
          [
            sym("tbl"),
            sym("i64"),
            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tcp_fd_tbl"]], 0n]
          ]
        ],
        [sym("if"), [sym("=="), sym("tbl"), 0n], [sym("ret"), -1n]],
        [
          sym("let"),
          [
            [sym("ep"), sym("i64"), [sym("+"), sym("tbl"), [sym("shl"), [sym("and"), sym("h"), 1048575n], 6n]]],
            [sym("want_gen"), sym("i64"), [sym("shr"), sym("h"), 20n]],
            [sym("fd_res"), sym("i64"), -1n],
            [sym("done"), sym("i64"), 0n]
          ],
          [
            sym("while"),
            [sym("=="), sym("done"), 0n],
            [
              sym("let"),
              [[sym("st"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("ep")], 8n]]],
              [
                sym("if"),
                [
                  sym("or"),
                  [sym("=="), [sym("and"), sym("st"), 2097151n], 0n],
                  [sym("!="), [sym("and"), sym("st"), 2097152n], 0n],
                  [sym(">="), [sym("and"), [sym("shr"), sym("st"), 23n], 268435455n], 268435454n]
                ],
                [sym("ret"), -1n]
              ],
              [
                sym("if"),
                [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("ep")], 0n], sym("want_gen")],
                [sym("ret"), -1n]
              ],
              [
                sym("let"),
                [[sym("nxt"), sym("i64"), [sym("+"), sym("st"), 8388608n]]],
                [
                  sym("if"),
                  [
                    sym("and"),
                    [sym("=="), [sym("and"), sym("st"), 4194304n], 0n],
                    [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ep")], 24n], 1n],
                    [
                      sym("!="),
                      [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tcp_fd_pins"]], 0n],
                      0n
                    ]
                  ],
                  [
                    sym("let"),
                    [[sym("bc"), sym("i64"), [sym("and"), [sym("shr"), sym("st"), 51n], 7n]]],
                    [
                      sym("if"),
                      [sym("<"), sym("bc"), 4n],
                      [sym("set!"), sym("nxt"), [sym("+"), sym("nxt"), 2251799813685248n]],
                      [
                        sym("let"),
                        [
                          [
                            sym("cw_p"),
                            sym("i64"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 122896n]], 0n]
                          ]
                        ],
                        [
                          sym("if"),
                          [sym("!="), sym("cw_p"), 0n],
                          [
                            sym("let*"),
                            [
                              [
                                sym("ow"),
                                sym("i64"),
                                [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cw_p")], 72n], 1n]
                              ],
                              [sym("rfd"), sym("i64"), [sym("-"), [sym("and"), sym("st"), 2097151n], 1n]],
                              [
                                sym("fdst_p"),
                                sym("i64"),
                                [
                                  sym("if"),
                                  [sym("u<"), sym("rfd"), 1048576n],
                                  [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_fdst"]], 0n],
                                  0n
                                ]
                              ],
                              [
                                sym("cell"),
                                sym("i64"),
                                [
                                  sym("if"),
                                  [sym("!="), sym("fdst_p"), 0n],
                                  [sym("and"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("+"), [sym("+"), sym("fdst_p"), 16n], [sym("shl"), sym("rfd"), 6n]]], 0n], 65535n],
                                  0n
                                ]
                              ]
                            ],
                            [
                              sym("if"),
                              [sym("and"), [sym(">"), sym("ow"), 0n], [sym("<="), sym("ow"), 256n]],
                              [
                                sym("if"),
                                [
                                  sym("or"),
                                  [sym("=="), sym("cell"), sym("ow")],
                                  [sym("and"), [sym("=="), sym("cell"), 0n], [sym(">="), sym("bc"), 5n]]
                                ],
                                [
                                  sym("set!"),
                                  sym("nxt"),
                                  [sym("or"), sym("nxt"), [sym("or"), 4194304n, [sym("shl"), sym("ow"), 54n]]]
                                ],
                                [
                                  sym("if"),
                                  [sym("and"), [sym("=="), sym("cell"), 0n], [sym("<"), sym("bc"), 5n]],
                                  [sym("set!"), sym("nxt"), [sym("+"), sym("nxt"), 2251799813685248n]]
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
                  sym("let-mv"),
                  [[sym("seen"), sym("i64")], [sym("ok"), sym("b1")]],
                  [sym("cas"), sym("i64"), [sym("i64->ptr"), sym("ep")], 8n, sym("st"), sym("nxt")],
                  [
                    sym("if"),
                    sym("ok"),
                    [
                      sym("let"),
                      [[sym("g2"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("ep")], 0n]]],
                      [
                        sym("if"),
                        [sym("=="), sym("g2"), sym("want_gen")],
                        [
                          sym("progn"),
                          [sym("set!"), sym("fd_res"), [sym("-"), [sym("and"), sym("st"), 2097151n], 1n]],
                          [sym("set!"), sym("done"), 1n]
                        ],
                        [
                          sym("progn"),
                          [
                            sym("call-void"),
                            "rt_acr_tcp_fd_put",
                            [sym("or"), [sym("and"), sym("h"), 1048575n], [sym("shl"), sym("g2"), 20n]]
                          ],
                          [sym("ret"), -1n]
                        ]
                      ]
                    ]
                  ]
                ]
              ]
            ]
          ],
          [sym("ret"), sym("fd_res")]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_tcp_fd_take",
      [[sym("h"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("lk"), sym("i64"), [sym("call"), "rt_acr_tcp_fd_lock_ptr", sym("h")]]],
        [sym("call-void"), "rt_spin_lock", sym("lk")],
        [
          sym("let"),
          [
            [sym("ep"), sym("i64"), 0n],
            [sym("fd_res"), sym("i64"), -1n],
            [sym("was_pinned"), sym("i64"), 0n],
            [sym("done"), sym("i64"), 0n]
          ],
          [
            sym("while"),
            [sym("=="), sym("done"), 0n],
            [sym("set!"), sym("ep"), [sym("call"), "rt_acr_tcp_fd_slot_locked", sym("h")]],
            [
              sym("if"),
              [sym("=="), sym("ep"), 0n],
              [sym("progn"), [sym("call-void"), "rt_spin_unlock", sym("lk")], [sym("ret"), -1n]]
            ],
            [
              sym("let"),
              [[sym("st"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("ep")], 8n]]],
              [
                sym("let-mv"),
                [[sym("seen"), sym("i64")], [sym("ok"), sym("b1")]],
                [
                  sym("cas"),
                  sym("i64"),
                  [sym("i64->ptr"), sym("ep")],
                  8n,
                  sym("st"),
                  [sym("+"), [sym("or"), sym("st"), 2097152n], 8388608n]
                ],
                [
                  sym("if"),
                  sym("ok"),
                  [
                    sym("progn"),
                    [
                      sym("if"),
                      [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ep")], 24n], 2n],
                      [sym("call-void"), "rt_acr_upb_spill_drop", sym("ep")]
                    ],
                    [
                      sym("set!"),
                      sym("was_pinned"),
                      [
                        sym("if"),
                        [sym("!="), [sym("and"), sym("st"), 4194304n], 0n],
                        [sym("and"), [sym("shr"), sym("st"), 54n], 511n],
                        0n
                      ]
                    ],
                    [sym("set!"), sym("fd_res"), [sym("-"), [sym("and"), sym("st"), 2097151n], 1n]],
                    [sym("set!"), sym("done"), 1n]
                  ]
                ]
              ]
            ]
          ],
          [sym("call-void"), "rt_spin_unlock", sym("lk")],
          [
            sym("if"),
            [sym("and"), [sym(">"), sym("was_pinned"), 0n], [sym("<="), sym("was_pinned"), 256n]],
            [
              sym("let*"),
              [
                [
                  sym("cw_c"),
                  sym("i64"),
                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 122896n]], 0n]
                ],
                [
                  sym("my_ow"),
                  sym("i64"),
                  [
                    sym("if"),
                    [sym("!="), sym("cw_c"), 0n],
                    [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cw_c")], 72n], 1n],
                    0n
                  ]
                ]
              ],
              [
                sym("if"),
                [sym("!="), sym("was_pinned"), sym("my_ow")],
                [
                  sym("let"),
                  [
                    [
                      sym("pins"),
                      sym("i64"),
                      [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tcp_fd_pins_raw"]], 0n]
                    ]
                  ],
                  [
                    sym("if"),
                    [sym("!="), sym("pins"), 0n],
                    [
                      sym("progn"),
                      [
                        sym("if"),
                        [sym("<"), [sym("call"), "rt_acr_sys_membarrier", 8n, 0n], 0n],
                        [
                          sym("let"),
                          [[sym("ts"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 16n]]]],
                          [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tcp_fd_pins"]], 0n, 0n],
                          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ts")], 0n, 0n],
                          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ts")], 8n, 1000000n],
                          [sym("sys-void"), sym("nanosleep"), sym("ts"), 0n]
                        ]
                      ],
                      [
                        sym("let"),
                        [
                          [
                            sym("ps"),
                            sym("i64"),
                            [sym("+"), sym("pins"), [sym("shl"), [sym("-"), sym("was_pinned"), 1n], 6n]]
                          ],
                          [sym("sp"), sym("i64"), 0n]
                        ],
                        [
                          sym("while"),
                          [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("ps")], 0n], sym("h")],
                          [sym("set!"), sym("sp"), [sym("+"), sym("sp"), 1n]],
                          [
                            sym("if"),
                            [sym(">="), sym("sp"), 1024n],
                            [sym("progn"), [sym("sys-void"), sym("sched_yield")], [sym("set!"), sym("sp"), 0n]],
                            [sym("spin-hint")]
                          ]
                        ]
                      ]
                    ]
                  ]
                ]
              ]
            ]
          ],
          [sym("ret"), sym("fd_res")]
        ]
      ]
    ]
  ];
}

/** Emit handle reference release (split cold closing path from fast register-only CAS) and deadline helper. */
// local
function xaAcrReactorTcpPutRoutines(): unknown {
  return [
    [
      sym("routine"),
      "rt_acr_tcp_fd_put_close",
      [[sym("h"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [
            sym("tbl"),
            sym("i64"),
            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tcp_fd_tbl"]], 0n]
          ],
          [sym("ep"), sym("i64"), [sym("+"), sym("tbl"), [sym("shl"), [sym("and"), sym("h"), 1048575n], 6n]]],
          [sym("want_gen"), sym("i64"), [sym("shr"), sym("h"), 20n]],
          [sym("lk"), sym("i64"), [sym("call"), "rt_acr_tcp_fd_lock_ptr", sym("h")]],
          [sym("done"), sym("i64"), 0n]
        ],
        [
          sym("while"),
          [sym("=="), sym("done"), 0n],
          [
            sym("let"),
            [
              [sym("cfd"), sym("i64"), -1n],
              [
                sym("dgram"),
                sym("i64"),
                [sym("if"), [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ep")], 24n], 2n], 1n, 0n]
              ]
            ],
            [sym("call-void"), "rt_spin_lock", sym("lk")],
            [
              sym("let*"),
              [
                [sym("st2"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("ep")], 8n]],
                [sym("refs2"), sym("i64"), [sym("and"), [sym("shr"), sym("st2"), 23n], 268435455n]]
              ],
              [
                sym("if"),
                [
                  sym("or"),
                  [sym("=="), [sym("and"), sym("st2"), 2097151n], 0n],
                  [sym("=="), sym("refs2"), 0n],
                  [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ep")], 0n], sym("want_gen")]
                ],
                [sym("set!"), sym("done"), 1n],
                [
                  sym("if"),
                  [sym("and"), [sym("!="), [sym("and"), sym("st2"), 2097152n], 0n], [sym("=="), sym("refs2"), 1n]],
                  [
                    sym("let-mv"),
                    [[sym("seen"), sym("i64")], [sym("ok"), sym("b1")]],
                    [sym("cas"), sym("i64"), [sym("i64->ptr"), sym("ep")], 8n, sym("st2"), 0n],
                    [
                      sym("if"),
                      sym("ok"),
                      [
                        sym("progn"),
                        [sym("call-void"), "rt_acr_upb_spill_drop", sym("ep")],
                        [sym("set!"), sym("cfd"), [sym("-"), [sym("and"), sym("st2"), 2097151n], 1n]],
                        [sym("set!"), sym("done"), 1n]
                      ]
                    ]
                  ],
                  [
                    sym("let-mv"),
                    [[sym("seen"), sym("i64")], [sym("ok"), sym("b1")]],
                    [
                      sym("cas"),
                      sym("i64"),
                      [sym("i64->ptr"), sym("ep")],
                      8n,
                      sym("st2"),
                      [sym("-"), sym("st2"), 8388608n]
                    ],
                    [sym("if"), sym("ok"), [sym("set!"), sym("done"), 1n]]
                  ]
                ]
              ]
            ],
            [sym("call-void"), "rt_spin_unlock", sym("lk")],
            [
              sym("if"),
              [sym(">="), sym("cfd"), 0n],
              [
                sym("progn"),
                [sym("call-void"), "rt_acr_reactor_del_fd", sym("cfd"), sym("dgram")],
                [sym("sys-void"), sym("close"), sym("cfd")]
              ]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_tcp_fd_put",
      [[sym("h"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [sym("or"), [sym("<"), sym("h"), 1048576n], [sym("u>="), sym("h"), 1152921504606846976n]],
        [sym("ret")]
      ],
      [
        sym("let"),
        [
          [
            sym("tbl"),
            sym("i64"),
            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tcp_fd_tbl"]], 0n]
          ]
        ],
        [sym("if"), [sym("=="), sym("tbl"), 0n], [sym("ret")]],
        [
          sym("let"),
          [
            [sym("ep"), sym("i64"), [sym("+"), sym("tbl"), [sym("shl"), [sym("and"), sym("h"), 1048575n], 6n]]],
            [sym("want_gen"), sym("i64"), [sym("shr"), sym("h"), 20n]]
          ],
          [
            sym("while"),
            [sym("=="), 1n, 1n],
            [
              sym("let*"),
              [
                [sym("st"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("ep")], 8n]],
                [sym("refs"), sym("i64"), [sym("and"), [sym("shr"), sym("st"), 23n], 268435455n]]
              ],
              [
                sym("if"),
                [
                  sym("or"),
                  [sym("=="), [sym("and"), sym("st"), 2097151n], 0n],
                  [sym("=="), sym("refs"), 0n],
                  [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("ep")], 0n], sym("want_gen")]
                ],
                [sym("ret")]
              ],
              [
                sym("if"),
                [sym("and"), [sym("!="), [sym("and"), sym("st"), 2097152n], 0n], [sym("=="), sym("refs"), 1n]],
                [sym("tailcall"), "rt_acr_tcp_fd_put_close", sym("h")]
              ],
              [
                sym("let-mv"),
                [[sym("seen"), sym("i64")], [sym("ok"), sym("b1")]],
                [
                  sym("cas"),
                  sym("i64"),
                  [sym("i64->ptr"), sym("ep")],
                  8n,
                  sym("st"),
                  [sym("-"), sym("st"), 8388608n]
                ],
                [sym("if"), sym("ok"), [sym("ret")]]
              ]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_net_wait_dl",
      [[sym("deadline"), sym("i64")], [sym("tmo_ms"), sym("i64")]],
      sym("->"),
      [sym("i64"), sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("now"), sym("i64"), [sym("call"), "rt_acr_now_ns"]]],
        [sym("if"), [sym("<"), sym("now"), 0n], [sym("ret"), -1n, -1n]],
        [
          sym("let"),
          [
            [
              sym("dl0"),
              sym("i64"),
              [
                sym("if"),
                [sym("<"), sym("deadline"), 0n],
                [
                  sym("+"),
                  sym("now"),
                  [sym("*"), [sym("if"), [sym(">"), sym("tmo_ms"), 86400000n], 86400000n, sym("tmo_ms")], 1000000n]
                ],
                sym("deadline")
              ]
            ]
          ],
          [
            sym("let"),
            [[sym("left"), sym("i64"), [sym("-"), sym("dl0"), sym("now")]]],
            [sym("if"), [sym("<="), sym("left"), 0n], [sym("ret"), -1n, -1n]],
            [
              sym("let"),
              [[sym("wms"), sym("i64"), [sym("sdiv"), [sym("+"), sym("left"), 999999n], 1000000n]]],
              [
                sym("ret"),
                sym("dl0"),
                [
                  sym("+"),
                  sym("now"),
                  [sym("*"), [sym("if"), [sym("<"), sym("wms"), 1n], 1n, sym("wms")], 1000000n]
                ]
              ]
            ]
          ]
        ]
      ]
    ]
  ];
}

/** Emit the owner-epoch CAS that lib/acr_tls.aln uses to reject stale or handed-off TLS connection states. */
// local
function xaAcrReactorTcpOwnerRoutines(): unknown {
  return [
    [
      sym("routine"),
      "rt_acr_tcp_owner_cas",
      [
        [sym("fd_val"), sym("val")],
        [sym("lane_val"), sym("val")],
        [sym("expect_val"), sym("val")],
        [sym("new_val"), sym("val")]
      ],
      sym("->"),
      [sym("val")],
      [sym("call-void"), "rt_w1s_chk_cap", 8n],
      [
        sym("let"),
        [
          [sym("fw"), sym("i64"), [sym("val->i64"), sym("fd_val")]],
          [sym("lw"), sym("i64"), [sym("val->i64"), sym("lane_val")]],
          [sym("ew"), sym("i64"), [sym("val->i64"), sym("expect_val")]],
          [sym("nw"), sym("i64"), [sym("val->i64"), sym("new_val")]]
        ],
        [
          sym("if"),
          [sym("!="), [sym("and"), [sym("or"), [sym("or"), sym("fw"), sym("ew")], sym("nw")], 7n], 0n],
          [sym("ret"), [null]]
        ],
        [
          sym("if"),
          [sym("=="), sym("lw"), 8n],
          [
            sym("if"),
            [
              sym("or"),
              [sym(">"), sym("ew"), -16n],
              [
                sym("and"),
                [sym("!="), sym("nw"), -8n],
                [sym("or"), [sym(">"), sym("nw"), -16n], [sym("!="), sym("nw"), [sym("-"), sym("ew"), 8n]]]
              ]
            ],
            [sym("ret"), [null]]
          ],
          [
            sym("if"),
            [
              sym("or"),
              [sym("and"), [sym("!="), sym("lw"), 0n], [sym("!="), sym("lw"), 16n]],
              [sym("<"), sym("ew"), 0n],
              [
                sym("and"),
                [sym("!="), sym("nw"), -8n],
                [sym("not"), [sym("and"), [sym("=="), sym("lw"), 0n], [sym("=="), sym("nw"), -16n]]],
                [sym("or"), [sym("<"), sym("nw"), 0n], [sym("!="), sym("nw"), [sym("+"), sym("ew"), 8n]]]
              ]
            ],
            [sym("ret"), [null]]
          ]
        ],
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
                sym("ep"),
                sym("i64"),
                [
                  sym("+"),
                  [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tcp_fd_tbl"]], 0n],
                  [sym("shl"), [sym("and"), sym("th"), 1048575n], 6n]
                ]
              ],
              [sym("at"), sym("i64"), [sym("+"), sym("ep"), [sym("if"), [sym("=="), sym("lw"), 16n], 56n, 48n]]]
            ],
            [
              sym("if"),
              [
                sym("and"),
                [sym("=="), sym("lw"), 16n],
                [sym(">"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("ep")], 48n], -16n]
              ],
              [sym("progn"), [sym("call-void"), "rt_acr_tcp_fd_put", sym("th")], [sym("ret"), [null]]]
            ],
            [
              sym("let-mv"),
              [[sym("seen"), sym("i64")], [sym("ok"), sym("b1")]],
              [sym("cas"), sym("i64"), [sym("i64->ptr"), sym("at")], 0n, sym("ew"), sym("nw")],
              [sym("call-void"), "rt_acr_tcp_fd_put", sym("th")],
              [sym("ret"), [sym("if"), sym("ok"), [sym("true")], [null]]]
            ]
          ]
        ]
      ]
    ]
  ];
}

/** Emit the connect wait and IPv4 listen variants. */
// local
function xaAcrReactorTcpListenRoutines(): unknown {
  return [
    [
      sym("routine"),
      "rt_acr_connect_wait",
      [[sym("fd"), sym("i64")], [sym("tmo_ms"), sym("i64")], [sym("deadline"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("so_err"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8n]]],
          [sym("optlen"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8n]]],
          [sym("pfd"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8n]]],
          [sym("ts"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 16n]]]
        ],
        [
          sym("while"),
          [sym("=="), 1n, 1n],
          [
            sym("let"),
            [[sym("wms"), sym("i64"), -1n]],
            [sym("if"), [sym("=="), sym("tmo_ms"), 0n], [sym("ret"), 0n]],
            [
              sym("if"),
              [sym(">"), sym("tmo_ms"), 0n],
              [
                sym("let"),
                [[sym("left"), sym("i64"), [sym("-"), sym("deadline"), [sym("call"), "rt_acr_now_ns"]]]],
                [sym("if"), [sym("<="), sym("left"), 0n], [sym("ret"), 0n]],
                [sym("set!"), sym("wms"), [sym("sdiv"), [sym("+"), sym("left"), 999999n], 1000000n]],
                [sym("if"), [sym("<"), sym("wms"), 1n], [sym("set!"), sym("wms"), 1n]]
              ]
            ],
            [
              sym("if"),
              [sym("<="), [sym("call"), "rt_acr_reactor_wait_fd", sym("fd"), 4n, sym("wms")], 0n],
              [sym("ret"), 0n]
            ],
            [sym("store"), sym("i32"), [sym("i64->ptr"), sym("so_err")], 0n, [sym("trunc"), sym("i32"), 0n]],
            [sym("store"), sym("i32"), [sym("i64->ptr"), sym("optlen")], 0n, [sym("trunc"), sym("i32"), 4n]],
            [
              sym("impl"),
              [
                sym("apple"),
                [
                  sym("if"),
                  [
                    sym("or"),
                    [sym("<"), [sym("call"), "rt_pal_getsockopt", sym("fd"), 1n, 4n, sym("so_err"), sym("optlen")], 0n],
                    [
                      sym("!="),
                      [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("so_err")], 0n]],
                      0n
                    ]
                  ],
                  [sym("ret"), 0n]
                ]
              ],
              [
                sym("portable"),
                [
                  sym("if"),
                  [
                    sym("or"),
                    [sym("<"), [sym("sys"), sym("getsockopt"), sym("fd"), 1n, 4n, sym("so_err"), sym("optlen")], 0n],
                    [
                      sym("!="),
                      [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("so_err")], 0n]],
                      0n
                    ]
                  ],
                  [sym("ret"), 0n]
                ]
              ]
            ],
            [sym("store"), sym("i32"), [sym("i64->ptr"), sym("pfd")], 0n, [sym("trunc"), sym("i32"), sym("fd")]],
            [sym("store"), sym("i16"), [sym("i64->ptr"), sym("pfd")], 4n, [sym("trunc"), sym("i16"), 4n]],
            [sym("store"), sym("i16"), [sym("i64->ptr"), sym("pfd")], 6n, [sym("trunc"), sym("i16"), 0n]],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ts")], 0n, 0n],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ts")], 8n, 0n],
            [
              sym("if"),
              [sym(">"), [sym("sys"), sym("ppoll"), sym("pfd"), 1n, sym("ts"), 0n, 8n], 0n],
              [
                sym("let"),
                [
                  [
                    sym("rev"),
                    sym("i64"),
                    [sym("zext"), sym("i64"), [sym("load"), sym("i16"), [sym("i64->ptr"), sym("pfd")], 6n]]
                  ]
                ],
                [sym("if"), [sym("!="), [sym("and"), sym("rev"), 24n], 0n], [sym("ret"), 0n]],
                [sym("if"), [sym("!="), [sym("and"), sym("rev"), 4n], 0n], [sym("ret"), 1n]]
              ]
            ]
          ]
        ],
        [sym("ret"), 0n]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_tcp_listen_publish",
      [[sym("lfd"), sym("i64")], [sym("salen"), sym("i64")]],
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [
          [sym("sa_out_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 32n]]],
          [sym("alen_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8n]]]
        ],
        [sym("memset"), [sym("i64->ptr"), sym("sa_out_i")], 0n, 32n],
        [
          sym("store"),
          sym("i32"),
          [sym("i64->ptr"), sym("alen_i")],
          0n,
          [sym("trunc"), sym("i32"), sym("salen")]
        ],
        [
          sym("if"),
          [sym("<"), [sym("call"), "rt_acr_sys_getsockname", sym("lfd"), sym("sa_out_i"), sym("alen_i")], 0n],
          [sym("progn"), [sym("sys-void"), sym("close"), sym("lfd")], [sym("ret"), [null]]]
        ],
        [
          sym("let*"),
          [
            [
              sym("hi"),
              sym("i64"),
              [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("sa_out_i")], 2n]]
            ],
            [
              sym("lo"),
              sym("i64"),
              [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("sa_out_i")], 3n]]
            ],
            [sym("bport"), sym("i64"), [sym("or"), [sym("shl"), sym("hi"), 8n], sym("lo")]],
            [sym("pub"), sym("val"), [sym("call"), "rt_acr_tcp_fd_publish", sym("lfd")]]
          ],
          [sym("if"), [sym("=="), [sym("val->i64"), sym("pub")], 7n], [sym("ret"), [null]]],
          [sym("tailcall"), "rt_b_cons", sym("pub"), [sym("fix-word"), [sym("shl"), sym("bport"), 3n]]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_tcp_listen",
      [[sym("port_val"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("call-void"), "rt_w1s_chk_cap", 8n],
      [
        sym("let"),
        [[sym("pw"), sym("i64"), [sym("val->i64"), sym("port_val")]]],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("pw"), 7n], 0n],
          [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [null]]]
        ],
        [
          sym("let*"),
          [
            [sym("raw_p"), sym("i64"), [sym("sar"), sym("pw"), 3n]],
            [sym("bind_ip"), sym("i64"), [sym("if"), [sym("<"), sym("raw_p"), 0n], 0n, 16777343n]],
            [
              sym("port"),
              sym("i64"),
              [sym("if"), [sym("<"), sym("raw_p"), 0n], [sym("-"), 0n, sym("raw_p")], sym("raw_p")]
            ]
          ],
          [
            sym("if"),
            [sym("or"), [sym("<"), sym("port"), 0n], [sym(">"), sym("port"), 65535n]],
            [sym("ret"), [null]]
          ],
          [
            sym("let"),
            [[sym("lfd"), sym("i64"), [sym("sys"), sym("socket"), 2n, 526337n, 0n]]],
            [sym("if"), [sym("<"), sym("lfd"), 0n], [sym("ret"), [null]]],
            [
              sym("let"),
              [
                [sym("one_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8n]]],
                [sym("sa_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 16n]]]
              ],
              [sym("store"), sym("i32"), [sym("i64->ptr"), sym("one_i")], 0n, [sym("trunc"), sym("i32"), 1n]],
              [sym("sys-void"), sym("setsockopt"), sym("lfd"), 1n, 2n, sym("one_i"), 4n],
              [sym("memset"), [sym("i64->ptr"), sym("sa_i")], 0n, 16n],
              [sym("store"), sym("i16"), [sym("i64->ptr"), sym("sa_i")], 0n, [sym("trunc"), sym("i16"), 2n]],
              [
                sym("store"),
                sym("i8"),
                [sym("i64->ptr"), sym("sa_i")],
                2n,
                [sym("trunc"), sym("i8"), [sym("and"), [sym("shr"), sym("port"), 8n], 255n]]
              ],
              [
                sym("store"),
                sym("i8"),
                [sym("i64->ptr"), sym("sa_i")],
                3n,
                [sym("trunc"), sym("i8"), [sym("and"), sym("port"), 255n]]
              ],
              [
                sym("store"),
                sym("i32"),
                [sym("i64->ptr"), sym("sa_i")],
                4n,
                [sym("trunc"), sym("i32"), sym("bind_ip")]
              ],
              [
                sym("if"),
                [sym("<"), [sym("sys"), sym("bind"), sym("lfd"), sym("sa_i"), 16n], 0n],
                [sym("progn"), [sym("sys-void"), sym("close"), sym("lfd")], [sym("ret"), [null]]]
              ],
              [
                sym("if"),
                [sym("<"), [sym("sys"), sym("listen"), sym("lfd"), 4096n], 0n],
                [sym("progn"), [sym("sys-void"), sym("close"), sym("lfd")], [sym("ret"), [null]]]
              ],
              [sym("tailcall"), "rt_acr_tcp_listen_publish", sym("lfd"), 16n]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_tcp_listen_reuseport",
      [[sym("port_val"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("call-void"), "rt_w1s_chk_cap", 8n],
      [
        sym("let"),
        [[sym("pw"), sym("i64"), [sym("val->i64"), sym("port_val")]]],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("pw"), 7n], 0n],
          [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [null]]]
        ],
        [
          sym("let*"),
          [
            [sym("raw_p"), sym("i64"), [sym("sar"), sym("pw"), 3n]],
            [sym("bind_ip"), sym("i64"), [sym("if"), [sym("<"), sym("raw_p"), 0n], 0n, 16777343n]],
            [
              sym("port"),
              sym("i64"),
              [sym("if"), [sym("<"), sym("raw_p"), 0n], [sym("-"), 0n, sym("raw_p")], sym("raw_p")]
            ]
          ],
          [
            sym("if"),
            [sym("or"), [sym("<"), sym("port"), 0n], [sym(">"), sym("port"), 65535n]],
            [sym("ret"), [null]]
          ],
          [
            sym("let"),
            [[sym("lfd"), sym("i64"), [sym("sys"), sym("socket"), 2n, 526337n, 0n]]],
            [sym("if"), [sym("<"), sym("lfd"), 0n], [sym("ret"), [null]]],
            [
              sym("let"),
              [
                [sym("one_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8n]]],
                [sym("sa_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 16n]]]
              ],
              [sym("store"), sym("i32"), [sym("i64->ptr"), sym("one_i")], 0n, [sym("trunc"), sym("i32"), 1n]],
              [sym("sys-void"), sym("setsockopt"), sym("lfd"), 1n, 2n, sym("one_i"), 4n],
              [
                sym("if"),
                [sym("<"), [sym("sys"), sym("setsockopt"), sym("lfd"), 1n, 15n, sym("one_i"), 4n], 0n],
                [sym("progn"), [sym("sys-void"), sym("close"), sym("lfd")], [sym("ret"), [null]]]
              ],
              [sym("memset"), [sym("i64->ptr"), sym("sa_i")], 0n, 16n],
              [sym("store"), sym("i16"), [sym("i64->ptr"), sym("sa_i")], 0n, [sym("trunc"), sym("i16"), 2n]],
              [
                sym("store"),
                sym("i8"),
                [sym("i64->ptr"), sym("sa_i")],
                2n,
                [sym("trunc"), sym("i8"), [sym("and"), [sym("shr"), sym("port"), 8n], 255n]]
              ],
              [
                sym("store"),
                sym("i8"),
                [sym("i64->ptr"), sym("sa_i")],
                3n,
                [sym("trunc"), sym("i8"), [sym("and"), sym("port"), 255n]]
              ],
              [
                sym("store"),
                sym("i32"),
                [sym("i64->ptr"), sym("sa_i")],
                4n,
                [sym("trunc"), sym("i32"), sym("bind_ip")]
              ],
              [
                sym("if"),
                [sym("<"), [sym("sys"), sym("bind"), sym("lfd"), sym("sa_i"), 16n], 0n],
                [sym("progn"), [sym("sys-void"), sym("close"), sym("lfd")], [sym("ret"), [null]]]
              ],
              [
                sym("if"),
                [sym("<"), [sym("sys"), sym("listen"), sym("lfd"), 4096n], 0n],
                [sym("progn"), [sym("sys-void"), sym("close"), sym("lfd")], [sym("ret"), [null]]]
              ],
              [sym("tailcall"), "rt_acr_tcp_listen_publish", sym("lfd"), 16n]
            ]
          ]
        ]
      ]
    ]
  ];
}

/** Emit IPv6 reuseport listen, accept, connect and the read entry point. */
// local
function xaAcrReactorTcpAcceptRoutines(): unknown {
  return [
    [
      sym("routine"),
      "rt_acr_tcp6_listen_reuseport",
      [[sym("port_val"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("call-void"), "rt_w1s_chk_cap", 8n],
      [
        sym("let"),
        [[sym("pw"), sym("i64"), [sym("val->i64"), sym("port_val")]]],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("pw"), 7n], 0n],
          [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [null]]]
        ],
        [
          sym("let*"),
          [
            [sym("raw_p"), sym("i64"), [sym("sar"), sym("pw"), 3n]],
            [sym("loopback"), sym("i64"), [sym("if"), [sym("<"), sym("raw_p"), 0n], 0n, 1n]],
            [
              sym("port"),
              sym("i64"),
              [sym("if"), [sym("<"), sym("raw_p"), 0n], [sym("-"), 0n, sym("raw_p")], sym("raw_p")]
            ]
          ],
          [
            sym("if"),
            [sym("or"), [sym("<"), sym("port"), 0n], [sym(">"), sym("port"), 65535n]],
            [sym("ret"), [null]]
          ],
          [
            sym("let"),
            [[sym("lfd"), sym("i64"), [sym("sys"), sym("socket"), 10n, 526337n, 0n]]],
            [sym("if"), [sym("<"), sym("lfd"), 0n], [sym("ret"), [null]]],
            [
              sym("let"),
              [
                [sym("one_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8n]]],
                [sym("sa_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 32n]]]
              ],
              [sym("store"), sym("i32"), [sym("i64->ptr"), sym("one_i")], 0n, [sym("trunc"), sym("i32"), 1n]],
              [sym("sys-void"), sym("setsockopt"), sym("lfd"), 1n, 2n, sym("one_i"), 4n],
              [
                sym("if"),
                [sym("<"), [sym("sys"), sym("setsockopt"), sym("lfd"), 1n, 15n, sym("one_i"), 4n], 0n],
                [sym("progn"), [sym("sys-void"), sym("close"), sym("lfd")], [sym("ret"), [null]]]
              ],
              [sym("memset"), [sym("i64->ptr"), sym("sa_i")], 0n, 28n],
              [sym("store"), sym("i16"), [sym("i64->ptr"), sym("sa_i")], 0n, [sym("trunc"), sym("i16"), 10n]],
              [
                sym("store"),
                sym("i8"),
                [sym("i64->ptr"), sym("sa_i")],
                2n,
                [sym("trunc"), sym("i8"), [sym("and"), [sym("shr"), sym("port"), 8n], 255n]]
              ],
              [
                sym("store"),
                sym("i8"),
                [sym("i64->ptr"), sym("sa_i")],
                3n,
                [sym("trunc"), sym("i8"), [sym("and"), sym("port"), 255n]]
              ],
              [
                sym("if"),
                [sym("!="), sym("loopback"), 0n],
                [sym("store"), sym("i8"), [sym("i64->ptr"), sym("sa_i")], 23n, [sym("trunc"), sym("i8"), 1n]]
              ],
              [
                sym("if"),
                [sym("<"), [sym("sys"), sym("bind"), sym("lfd"), sym("sa_i"), 28n], 0n],
                [sym("progn"), [sym("sys-void"), sym("close"), sym("lfd")], [sym("ret"), [null]]]
              ],
              [
                sym("if"),
                [sym("<"), [sym("sys"), sym("listen"), sym("lfd"), 4096n], 0n],
                [sym("progn"), [sym("sys-void"), sym("close"), sym("lfd")], [sym("ret"), [null]]]
              ],
              [sym("tailcall"), "rt_acr_tcp_listen_publish", sym("lfd"), 28n]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_tcp_accept",
      [[sym("lfd_val"), sym("val")], [sym("timeout_ms_val"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("call-void"), "rt_w1s_chk_cap", 8n],
      [
        sym("let"),
        [
          [sym("lw"), sym("i64"), [sym("val->i64"), sym("lfd_val")]],
          [sym("tw"), sym("i64"), [sym("val->i64"), sym("timeout_ms_val")]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("lw"), 7n], 0n],
            [sym("!="), [sym("and"), sym("tw"), 7n], 0n]
          ],
          [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [null]]]
        ],
        [
          sym("let*"),
          [
            [sym("lh"), sym("i64"), [sym("sar"), sym("lw"), 3n]],
            [sym("lfd"), sym("i64"), [sym("call"), "rt_acr_tcp_fd_get", sym("lh")]],
            [sym("tmo_ms"), sym("i64"), [sym("sar"), sym("tw"), 3n]],
            [sym("dp"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8n]]]
          ],
          [sym("if"), [sym("<"), sym("lfd"), 0n], [sym("ret"), [null]]],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("dp")], 0n, -1n],
          [
            sym("let"),
            [
              [
                sym("cfd"),
                sym("i64"),
                [sym("call"), "rt_acr_upb_accept", sym("lh"), sym("lfd"), sym("tmo_ms"), sym("dp")]
              ]
            ],
            [
              sym("if"),
              [sym("=="), sym("cfd"), -1000n],
              [
                sym("set!"),
                sym("cfd"),
                [
                  sym("call"),
                  "rt_acr_tcp_accept_poll",
                  sym("lh"),
                  sym("lfd"),
                  sym("tmo_ms"),
                  [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dp")], 0n]
                ]
              ]
            ],
            [sym("call-void"), "rt_acr_tcp_fd_put", sym("lh")],
            [sym("if"), [sym("<"), sym("cfd"), 0n], [sym("ret"), [null]]],
            [sym("tailcall"), "rt_acr_tcp_accept_publish", sym("cfd")]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_tcp_accept_poll",
      [
        [sym("lh"), sym("i64")],
        [sym("lfd"), sym("i64")],
        [sym("tmo_ms"), sym("i64")],
        [sym("dl"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("deadline"), sym("i64"), sym("dl")],
          [
            sym("act"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 122888n]], 0n]
          ]
        ],
        [
          sym("while"),
          [sym("=="), 1n, 1n],
          [
            sym("if"),
            [
              sym("and"),
              [sym("!="), sym("act"), 0n],
              [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("act")], 192n], 2n]
            ],
            [sym("ret"), -4n]
          ],
          [sym("if"), [sym("=="), [sym("call"), "rt_acr_tcp_fd_live_p", sym("lh")], 0n], [sym("ret"), -9n]],
          [
            sym("let"),
            [[sym("saved"), sym("i64"), [sym("call"), "rt_acr_upb_accept_saved", sym("lh"), -1n]]],
            [
              sym("if"),
              [sym(">="), sym("saved"), 0n],
              [
                sym("tailcall"),
                "rt_acr_upb_accept_result",
                sym("act"),
                sym("lh"),
                sym("lfd"),
                [sym("+"), sym("saved"), 1n]
              ]
            ]
          ],
          [
            sym("let*"),
            [
              [
                sym("epp"),
                sym("i64"),
                [
                  sym("if"),
                  [sym("=="), sym("tmo_ms"), 0n],
                  0n,
                  [sym("call"), "rt_acr_reactor_fdep_ptr", sym("lfd")]
                ]
              ],
              [
                sym("tok"),
                sym("i64"),
                [
                  sym("if"),
                  [sym("u<"), sym("lfd"), 1048576n],
                  [
                    sym("+"),
                    [
                      sym("if"),
                      [sym("=="), sym("epp"), 0n],
                      0n,
                      [sym("zext"), sym("i64"), [sym("load-acq"), sym("i32"), [sym("i64->ptr"), sym("epp")], 0n]]
                    ],
                    1n
                  ],
                  0n
                ]
              ],
              [sym("rc"), sym("i64"), [sym("sys"), sym("accept4"), sym("lfd"), 0n, 0n, 526336n]],
              [sym("wdl"), sym("i64"), -1n]
            ],
            [sym("if"), [sym("=="), sym("rc"), -4n], [sym("continue")]],
            [
              sym("if"),
              [sym("or"), [sym("!="), sym("rc"), -11n], [sym("=="), sym("tmo_ms"), 0n]],
              [sym("ret"), sym("rc")]
            ],
            [
              sym("if"),
              [sym(">"), sym("tmo_ms"), 0n],
              [
                sym("let-mv"),
                [[sym("d2"), sym("i64")], [sym("w2"), sym("i64")]],
                [sym("call"), "rt_acr_net_wait_dl", sym("deadline"), sym("tmo_ms")],
                [sym("set!"), sym("deadline"), sym("d2")],
                [sym("set!"), sym("wdl"), sym("w2")]
              ]
            ],
            [
              sym("if"),
              [
                sym("or"),
                [sym("and"), [sym(">"), sym("tmo_ms"), 0n], [sym("<"), sym("wdl"), 0n]],
                [
                  sym("<="),
                  [
                    sym("call"),
                    "rt_acr_reactor_wait_fd_tok",
                    sym("lfd"),
                    1n,
                    sym("wdl"),
                    [sym("+"), sym("lh"), 1n],
                    sym("tok")
                  ],
                  0n
                ]
              ],
              [sym("ret"), -11n]
            ]
          ]
        ],
        [sym("ret"), -11n]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_tcp_accept_publish",
      [[sym("cfd"), sym("i64")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("one_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8n]]]],
        [sym("store"), sym("i32"), [sym("i64->ptr"), sym("one_i")], 0n, [sym("trunc"), sym("i32"), 1n]],
        [sym("sys-void"), sym("setsockopt"), sym("cfd"), 6n, 1n, sym("one_i"), 4n],
        [sym("tailcall"), "rt_acr_tcp_fd_publish_stream", sym("cfd")]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_tcp_connect",
      [[sym("host_str"), sym("val")], [sym("port_val"), sym("val")], [sym("timeout_ms_val"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("call-void"), "rt_w1s_chk_cap", 8n],
      [
        sym("let"),
        [
          [sym("hw"), sym("i64"), [sym("val->i64"), sym("host_str")]],
          [sym("pw"), sym("i64"), [sym("val->i64"), sym("port_val")]],
          [sym("tw"), sym("i64"), [sym("val->i64"), sym("timeout_ms_val")]]
        ],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("hw"), 7n], 2n],
          [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [null]]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("pw"), 7n], 0n],
            [sym("!="), [sym("and"), sym("tw"), 7n], 0n]
          ],
          [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [null]]]
        ],
        [
          sym("let*"),
          [
            [sym("ho"), sym("i64"), [sym("-"), sym("hw"), 2n]],
            [sym("hlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ho")], 8n]],
            [sym("port"), sym("i64"), [sym("sar"), sym("pw"), 3n]],
            [sym("tmo_ms"), sym("i64"), [sym("sar"), sym("tw"), 3n]]
          ],
          [
            sym("if"),
            [sym("or"), [sym("<"), sym("port"), 1n], [sym(">"), sym("port"), 65535n]],
            [sym("ret"), [null]]
          ],
          [
            sym("let"),
            [[sym("ip"), sym("i64"), [sym("call"), "rt_w2p_parse_ipv4", [sym("+"), sym("ho"), 16n], sym("hlen")]]],
            [sym("if"), [sym("<"), sym("ip"), 0n], [sym("ret"), [null]]],
            [
              sym("let"),
              [[sym("fd"), sym("i64"), [sym("sys"), sym("socket"), 2n, 526337n, 0n]]],
              [sym("if"), [sym("<"), sym("fd"), 0n], [sym("ret"), [null]]],
              [
                sym("let"),
                [
                  [sym("one_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8n]]],
                  [sym("sa_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 16n]]],
                  [sym("deadline"), sym("i64"), -1n]
                ],
                [sym("store"), sym("i32"), [sym("i64->ptr"), sym("one_i")], 0n, [sym("trunc"), sym("i32"), 1n]],
                [sym("sys-void"), sym("setsockopt"), sym("fd"), 6n, 1n, sym("one_i"), 4n],
                [sym("memset"), [sym("i64->ptr"), sym("sa_i")], 0n, 16n],
                [sym("store"), sym("i16"), [sym("i64->ptr"), sym("sa_i")], 0n, [sym("trunc"), sym("i16"), 2n]],
                [
                  sym("store"),
                  sym("i8"),
                  [sym("i64->ptr"), sym("sa_i")],
                  2n,
                  [sym("trunc"), sym("i8"), [sym("and"), [sym("shr"), sym("port"), 8n], 255n]]
                ],
                [
                  sym("store"),
                  sym("i8"),
                  [sym("i64->ptr"), sym("sa_i")],
                  3n,
                  [sym("trunc"), sym("i8"), [sym("and"), sym("port"), 255n]]
                ],
                [
                  sym("store"),
                  sym("i32"),
                  [sym("i64->ptr"), sym("sa_i")],
                  4n,
                  [sym("trunc"), sym("i32"), sym("ip")]
                ],
                [
                  sym("if"),
                  [sym(">"), sym("tmo_ms"), 0n],
                  [
                    sym("let"),
                    [[sym("now"), sym("i64"), [sym("call"), "rt_acr_now_ns"]]],
                    [
                      sym("if"),
                      [sym("<"), sym("now"), 0n],
                      [sym("progn"), [sym("sys-void"), sym("close"), sym("fd")], [sym("ret"), [null]]]
                    ],
                    [
                      sym("let"),
                      [[sym("tc"), sym("i64"), [sym("if"), [sym(">"), sym("tmo_ms"), 86400000n], 86400000n, sym("tmo_ms")]]],
                      [sym("set!"), sym("deadline"), [sym("+"), sym("now"), [sym("*"), sym("tc"), 1000000n]]]
                    ]
                  ]
                ],
                [
                  sym("let"),
                  [[sym("rc"), sym("i64"), [sym("sys"), sym("connect"), sym("fd"), sym("sa_i"), 16n]]],
                  [
                    sym("if"),
                    [sym("=="), sym("rc"), 0n],
                    [sym("tailcall"), "rt_acr_tcp_fd_publish_stream", sym("fd")]
                  ],
                  [
                    sym("if"),
                    [
                      sym("or"),
                      [sym("=="), sym("rc"), -115n],
                      [sym("=="), sym("rc"), -114n],
                      [sym("=="), sym("rc"), -4n]
                    ],
                    [
                      sym("progn"),
                      [
                        sym("if"),
                        [sym("=="), [sym("call"), "rt_acr_connect_wait", sym("fd"), sym("tmo_ms"), sym("deadline")], 0n],
                        [sym("progn"), [sym("sys-void"), sym("close"), sym("fd")], [sym("ret"), [null]]]
                      ],
                      [sym("tailcall"), "rt_acr_tcp_fd_publish_stream", sym("fd")]
                    ]
                  ],
                  [sym("sys-void"), sym("close"), sym("fd")],
                  [sym("ret"), [null]]
                ]
              ]
            ]
          ]
        ]
      ]
    ]
  ];
}

/** Emit the TCP read entry point with direct worker-pinned fast dispatch. */
// local
function xaAcrReactorTcpReadEntryRoutines(): unknown {
  return [
    [
      sym("routine"),
      "rt_acr_tcp_read",
      [
        [sym("fd_val"), sym("val")],
        [sym("max_bytes_val"), sym("val")],
        [sym("timeout_ms_val"), sym("val")]
      ],
      sym("->"),
      [sym("val")],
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
          [sym("=="), sym("cw"), 0n],
          [sym("tailcall"), "rt_acr_tcp_read_stk", sym("fd_val"), sym("max_bytes_val"), sym("timeout_ms_val")]
        ],
        [
          sym("let"),
          [
            [sym("fw"), sym("i64"), [sym("val->i64"), sym("fd_val")]],
            [sym("mw"), sym("i64"), [sym("val->i64"), sym("max_bytes_val")]],
            [sym("tw"), sym("i64"), [sym("val->i64"), sym("timeout_ms_val")]]
          ],
          [
            sym("if"),
            [sym("=="), [sym("and"), [sym("or"), [sym("or"), sym("fw"), sym("mw")], sym("tw")], 7n], 0n],
            [
              sym("let"),
              [
                [sym("max_b"), sym("i64"), [sym("sar"), sym("mw"), 3n]],
                [sym("th"), sym("i64"), [sym("sar"), sym("fw"), 3n]]
              ],
              [
                sym("if"),
                [
                  sym("and"),
                  [sym(">"), sym("max_b"), 0n],
                  [sym("<="), sym("max_b"), 65536n],
                  [sym(">="), sym("th"), 1048576n],
                  [sym("u<"), sym("th"), 1152921504606846976n],
                  [
                    sym("=="),
                    [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_uring_pbuf_on"]], 0n],
                    0n
                  ]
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
                    ]
                  ],
                  [
                    sym("if"),
                    [sym("and"), [sym("!="), sym("pins"), 0n], [sym("!="), sym("tbl_p"), 0n]],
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
                            [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cw")], 72n], 1n]
                          ]
                        ],
                        [
                          sym("progn"),
                          [
                            sym("if"),
                            [
                              sym("and"),
                              [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
                              [sym("=="), [sym("and"), [sym("tc-load"), sym("caps-mask")], 8n], 0n]
                            ],
                            [sym("tailcall"), "rt_w2p_sb_cap_err_val"]
                          ],
                          [
                            sym("tailcall"),
                            "rt_acr_tcp_read_pinned",
                            sym("th"),
                            sym("max_b"),
                            [sym("sar"), sym("tw"), 3n],
                            sym("pins")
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
          sym("tailcall"),
          "rt_acr_tcp_read_core",
          sym("fd_val"),
          sym("max_bytes_val"),
          sym("timeout_ms_val"),
          0n
        ]
      ]
    ]
  ];
}

/** Emit TCP write, sendfile entry and transfer liveness and deadline helpers. */
// local
function xaAcrReactorTcpWriteRoutines(): unknown {
  return [
    [
      sym("routine"),
      "rt_acr_tcp_write_slow",
      [
        [sym("th"), sym("i64")],
        [sym("data_str"), sym("val")],
        [sym("tmo_ms"), sym("i64")],
        [sym("off0"), sym("i64")]
      ],
      sym("->"),
      [sym("val")],
      [
        sym("let*"),
        [
          [sym("fd"), sym("i64"), [sym("call"), "rt_acr_tcp_fd_get", sym("th")]],
          [
            sym("slen"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("data_str")], 2n]], 8n]
          ],
          [sym("deadline"), sym("i64"), -1n],
          [sym("off"), sym("i64"), sym("off0")],
          [sym("ok"), sym("i64"), 1n]
        ],
        [sym("if"), [sym("<"), sym("fd"), 0n], [sym("ret"), [null]]],
        [
          sym("if"),
          [sym("=="), sym("off"), 0n],
          [
            sym("let"),
            [
              [
                sym("u"),
                sym("val"),
                [sym("call"), "rt_acr_upb_write", sym("th"), sym("fd"), sym("data_str"), sym("tmo_ms")]
              ]
            ],
            [sym("if"), [sym("!="), [sym("val->i64"), sym("u")], -8n], [sym("ret"), sym("u")]]
          ]
        ],
        [
          sym("while"),
          [sym("<"), sym("off"), sym("slen")],
          [
            sym("let*"),
            [
              [
                sym("p"),
                sym("i64"),
                [sym("+"), [sym("+"), [sym("-"), [sym("val->i64"), sym("data_str")], 2n], 16n], sym("off")]
              ],
              [
                sym("rc"),
                sym("i64"),
                [
                  sym("sys"),
                  sym("sendto"),
                  sym("fd"),
                  sym("p"),
                  [sym("-"), sym("slen"), sym("off")],
                  16448n,
                  0n,
                  0n
                ]
              ]
            ],
            [sym("if"), [sym("=="), sym("rc"), -4n], [sym("continue")]],
            [
              sym("if"),
              [sym("=="), sym("rc"), -11n],
              [
                sym("let"),
                [[sym("wdl"), sym("i64"), -1n]],
                [
                  sym("if"),
                  [sym("=="), sym("tmo_ms"), 0n],
                  [sym("progn"), [sym("set!"), sym("ok"), 0n], [sym("break")]]
                ],
                [
                  sym("if"),
                  [sym(">"), sym("tmo_ms"), 0n],
                  [
                    sym("let-mv"),
                    [[sym("d2"), sym("i64")], [sym("w2"), sym("i64")]],
                    [sym("call"), "rt_acr_net_wait_dl", sym("deadline"), sym("tmo_ms")],
                    [sym("set!"), sym("deadline"), sym("d2")],
                    [sym("set!"), sym("wdl"), sym("w2")]
                  ]
                ],
                [
                  sym("if"),
                  [sym("and"), [sym(">"), sym("tmo_ms"), 0n], [sym("<"), sym("wdl"), 0n]],
                  [sym("progn"), [sym("set!"), sym("ok"), 0n], [sym("break")]]
                ],
                [
                  sym("if"),
                  [
                    sym("<="),
                    [sym("call"), "rt_acr_reactor_wait_fd_dl", sym("fd"), 4n, sym("wdl"), [sym("+"), sym("th"), 1n]],
                    0n
                  ],
                  [sym("progn"), [sym("set!"), sym("ok"), 0n], [sym("break")]]
                ],
                [sym("continue")]
              ]
            ],
            [
              sym("if"),
              [sym("<="), sym("rc"), 0n],
              [sym("progn"), [sym("set!"), sym("ok"), 0n], [sym("break")]]
            ],
            [sym("set!"), sym("off"), [sym("+"), sym("off"), sym("rc")]]
          ]
        ],
        [sym("call-void"), "rt_acr_tcp_fd_put", sym("th")],
        [
          sym("ret"),
          [sym("if"), [sym("!="), sym("ok"), 0n], [sym("fix-word"), [sym("shl"), sym("off"), 3n]], [null]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_tcp_write_pinned",
      [
        [sym("th"), sym("i64")],
        [sym("data_str"), sym("val")],
        [sym("tmo_ms"), sym("i64")],
        [sym("pins"), sym("i64")],
        [sym("cw"), sym("i64")]
      ],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [
            sym("tbl"),
            sym("i64"),
            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tcp_fd_tbl"]], 0n]
          ]
        ],
        [sym("if"), [sym("=="), sym("tbl"), 0n], [sym("ret"), [null]]],
        [
          sym("let*"),
          [
            [sym("wid"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cw")], 72n]],
            [sym("ep"), sym("i64"), [sym("+"), sym("tbl"), [sym("shl"), [sym("and"), sym("th"), 1048575n], 6n]]],
            [sym("ps"), sym("i64"), [sym("+"), sym("pins"), [sym("shl"), sym("wid"), 6n]]]
          ],
          [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("ps")], 0n, sym("th")],
          [
            sym("let"),
            [[sym("st"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("ep")], 8n]]],
            [
              sym("if"),
              [
                sym("and"),
                [sym("!="), [sym("and"), sym("st"), 2097151n], 0n],
                [sym("=="), [sym("and"), sym("st"), 6291456n], 4194304n],
                [sym("=="), [sym("and"), [sym("shr"), sym("st"), 54n], 511n], [sym("+"), sym("wid"), 1n]],
                [
                  sym("=="),
                  [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("ep")], 0n],
                  [sym("shr"), sym("th"), 20n]
                ],
                [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("ep")], 40n], 0n]
              ],
              [
                sym("let"),
                [
                  [
                    sym("slen"),
                    sym("i64"),
                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("data_str")], 2n]], 8n]
                  ]
                ],
                [
                  sym("if"),
                  [sym("=="), sym("slen"), 0n],
                  [
                    sym("progn"),
                    [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("ps")], 0n, 0n],
                    [sym("ret"), [sym("fix-word"), 0n]]
                  ]
                ],
                [
                  sym("let"),
                  [
                    [sym("fd"), sym("i64"), [sym("-"), [sym("and"), sym("st"), 2097151n], 1n]],
                    [sym("rc"), sym("i64"), -4n]
                  ],
                  [
                    sym("while"),
                    [sym("=="), sym("rc"), -4n],
                    [
                      sym("set!"),
                      sym("rc"),
                      [
                        sym("sys"),
                        sym("sendto"),
                        sym("fd"),
                        [sym("+"), [sym("-"), [sym("val->i64"), sym("data_str")], 2n], 16n],
                        sym("slen"),
                        16448n,
                        0n,
                        0n
                      ]
                    ]
                  ],
                  [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("ps")], 0n, 0n],
                  [
                    sym("if"),
                    [sym("=="), sym("rc"), sym("slen")],
                    [sym("ret"), [sym("fix-word"), [sym("shl"), sym("rc"), 3n]]]
                  ],
                  [
                    sym("if"),
                    [sym("=="), sym("rc"), -11n],
                    [
                      sym("if"),
                      [sym("=="), sym("tmo_ms"), 0n],
                      [sym("ret"), [null]],
                      [sym("tailcall"), "rt_acr_tcp_write_slow", sym("th"), sym("data_str"), sym("tmo_ms"), 0n]
                    ]
                  ],
                  [
                    sym("if"),
                    [sym(">"), sym("rc"), 0n],
                    [sym("tailcall"), "rt_acr_tcp_write_slow", sym("th"), sym("data_str"), sym("tmo_ms"), sym("rc")]
                  ],
                  [sym("ret"), [null]]
                ]
              ],
              [
                sym("progn"),
                [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("ps")], 0n, 0n],
                [sym("tailcall"), "rt_acr_tcp_write_slow", sym("th"), sym("data_str"), sym("tmo_ms"), 0n]
              ]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_tcp_write_err",
      [[sym("kind"), sym("i64")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [sym("=="), sym("kind"), 0n],
        [sym("call-void"), "rt_err_not_num"],
        [sym("call-void"), "rt_err_not_str"]
      ],
      [sym("ret"), [null]]
    ],
    [
      sym("routine"),
      "rt_acr_tcp_write",
      [[sym("fd_val"), sym("val")], [sym("data_str"), sym("val")], [sym("timeout_ms_val"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [
          sym("and"),
          [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
          [sym("=="), [sym("and"), [sym("tc-load"), sym("caps-mask")], 8n], 0n]
        ],
        [sym("tailcall"), "rt_w2p_sb_cap_err_val"]
      ],
      [
        sym("let"),
        [
          [sym("fw"), sym("i64"), [sym("val->i64"), sym("fd_val")]],
          [sym("dw"), sym("i64"), [sym("val->i64"), sym("data_str")]],
          [sym("tw"), sym("i64"), [sym("val->i64"), sym("timeout_ms_val")]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("fw"), 7n], 0n],
            [sym("!="), [sym("and"), sym("tw"), 7n], 0n]
          ],
          [sym("tailcall"), "rt_acr_tcp_write_err", 0n]
        ],
        [
          sym("if"),
          [sym("=="), [sym("and"), sym("dw"), 7n], 5n],
          [sym("tailcall"), "rt_acr_tcp_xfer", sym("fd_val"), sym("data_str"), sym("timeout_ms_val"), 0n]
        ],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("dw"), 7n], 2n],
          [sym("tailcall"), "rt_acr_tcp_write_err", 1n]
        ],
        [
          sym("let*"),
          [
            [sym("th"), sym("i64"), [sym("sar"), sym("fw"), 3n]],
            [sym("tmo_ms"), sym("i64"), [sym("sar"), sym("tw"), 3n]],
            [
              sym("pins"),
              sym("i64"),
              [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tcp_fd_pins"]], 0n]
            ],
            [
              sym("cw"),
              sym("i64"),
              [
                sym("if"),
                [sym("!="), sym("pins"), 0n],
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 122896n]], 0n],
                0n
              ]
            ],
            [
              sym("on"),
              sym("i64"),
              [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_uring_pbuf_on"]], 0n]
            ],
            [
              sym("slen"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("dw"), 2n]], 8n]
            ]
          ],
          [
            sym("if"),
            [
              sym("and"),
              [sym("!="), sym("cw"), 0n],
              [sym(">="), sym("th"), 1048576n],
              [sym("u<"), sym("th"), 1152921504606846976n],
              [
                sym("or"),
                [sym("=="), sym("on"), 0n],
                [
                  sym("and"),
                  [sym("=="), [sym("and"), sym("on"), 65536n], 0n],
                  [sym("<="), sym("slen"), 65536n],
                  [
                    sym("or"),
                    [sym("<"), sym("slen"), 16384n],
                    [
                      sym("=="),
                      [
                        sym("and"),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_uring_p3_ok"]], 0n],
                        4n
                      ],
                      0n
                    ]
                  ]
                ]
              ]
            ],
            [
              sym("tailcall"),
              "rt_acr_tcp_write_pinned",
              sym("th"),
              sym("data_str"),
              sym("tmo_ms"),
              sym("pins"),
              sym("cw")
            ]
          ],
          [sym("tailcall"), "rt_acr_tcp_write_slow", sym("th"), sym("data_str"), sym("tmo_ms"), 0n]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_tcp_sendfile",
      [[sym("fd_val"), sym("val")], [sym("spec"), sym("val")], [sym("timeout_ms_val"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("call-void"), "rt_w1s_chk_cap", 8n],
      [sym("call-void"), "rt_w1s_chk_cap", 2n],
      [
        sym("let"),
        [
          [sym("fw"), sym("i64"), [sym("val->i64"), sym("fd_val")]],
          [sym("sw"), sym("i64"), [sym("val->i64"), sym("spec")]],
          [sym("tw"), sym("i64"), [sym("val->i64"), sym("timeout_ms_val")]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("fw"), 7n], 0n],
            [sym("!="), [sym("and"), sym("tw"), 7n], 0n]
          ],
          [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [null]]]
        ],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("sw"), 7n], 5n],
          [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [null]]]
        ],
        [sym("tailcall"), "rt_acr_tcp_xfer", sym("fd_val"), sym("spec"), sym("timeout_ms_val"), 1n]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_xfer_live",
      [[sym("act"), sym("i64")], [sym("deadline"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("act")], 192n], 2n],
        [sym("ret"), 0n]
      ],
      [sym("if"), [sym("<"), sym("deadline"), 0n], [sym("ret"), 1n]],
      [
        sym("let"),
        [[sym("now"), sym("i64"), [sym("call"), "rt_acr_now_ns"]]],
        [
          sym("ret"),
          [
            sym("if"),
            [sym("or"), [sym("<"), sym("now"), 0n], [sym(">="), sym("now"), sym("deadline")]],
            0n,
            1n
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_xfer_deadline",
      [[sym("tmo_ms"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("if"), [sym("<="), sym("tmo_ms"), 0n], [sym("ret"), -1n]],
      [
        sym("let"),
        [[sym("now"), sym("i64"), [sym("call"), "rt_acr_now_ns"]]],
        [sym("if"), [sym("<"), sym("now"), 0n], [sym("ret"), 0n]],
        [
          sym("ret"),
          [
            sym("+"),
            sym("now"),
            [sym("*"), [sym("if"), [sym(">"), sym("tmo_ms"), 86400000n], 86400000n, sym("tmo_ms")], 1000000n]
          ]
        ]
      ]
    ]
  ];
}

/** Emit the shared non-blocking transfer loop. */
// local
function xaAcrReactorTcpXferRoutines(): unknown {
  return [[sym("routine"), "rt_acr_tcp_xfer", [
    [sym("fd_val"), sym("val")],
    [sym("spec"), sym("val")],
    [sym("timeout_ms_val"), sym("val")],
    [sym("allow_file"), sym("i64")]
  ], sym("->"), [sym("val")], [sym("let*"), [
    [sym("fw"), sym("i64"), [sym("val->i64"), sym("fd_val")]],
    [sym("sw"), sym("i64"), [sym("val->i64"), sym("spec")]],
    [sym("tw"), sym("i64"), [sym("val->i64"), sym("timeout_ms_val")]],
    [sym("so"), sym("i64"), [sym("-"), sym("sw"), 5n]]
  ], [
    sym("if"),
    [
      sym("or"),
      [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("so")], 0n], 248n], 104n],
      [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("so")], 8n], 5n]
    ],
    [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [null]]]
  ], [sym("let"), [
    [sym("e0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("so")], 16n]],
    [sym("e1"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("so")], 24n]],
    [sym("e2"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("so")], 32n]],
    [sym("e3"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("so")], 40n]],
    [sym("e4"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("so")], 48n]]
  ], [
    sym("if"),
    [
      sym("or"),
      [sym("!="), [sym("and"), sym("e0"), 7n], 0n],
      [sym("!="), [sym("and"), sym("e1"), 7n], 2n],
      [sym("!="), [sym("and"), sym("e2"), 7n], 0n],
      [sym("!="), [sym("and"), sym("e3"), 7n], 0n],
      [sym("!="), [sym("and"), sym("e4"), 7n], 2n]
    ],
    [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [null]]]
  ], [
    sym("let"),
    [
      [sym("op"), sym("i64"), [sym("sar"), sym("e0"), 3n]],
      [sym("th"), sym("i64"), [sym("sar"), sym("fw"), 3n]],
      [sym("tmo_ms"), sym("i64"), [sym("sar"), sym("tw"), 3n]],
      [sym("a"), sym("i64"), [sym("sar"), sym("e2"), 3n]],
      [sym("b"), sym("i64"), [sym("sar"), sym("e3"), 3n]]
    ],
    [
      sym("if"),
      [sym("!="), [sym("if"), [sym("=="), sym("op"), 1n], 1n, 0n], sym("allow_file")],
      [sym("ret"), [null]]
    ],
    [
      sym("if"),
      [sym("=="), sym("op"), 3n],
      [sym("ret"), [sym("fix-word"), [sym("shl"), [sym("call"), "rt_acr_uring_probe"], 3n]]]
    ],
    [
      sym("if"),
      [sym("=="), sym("op"), 4n],
      [sym("ret"), [sym("fix-word"), [sym("shl"), [sym("call"), "rt_acr_uring_shards"], 3n]]]
    ],
    [
      sym("if"),
      [sym("=="), sym("op"), 5n],
      [sym("ret"), [sym("fix-word"), [sym("shl"), [sym("call"), "rt_acr_upb_test_stat", sym("a")], 3n]]]
    ],
    [
      sym("if"),
      [sym("=="), sym("op"), 6n],
      [
        sym("let"),
        [[sym("fd"), sym("i64"), [sym("call"), "rt_acr_tcp_fd_get", sym("th")]]],
        [sym("if"), [sym("<"), sym("fd"), 0n], [sym("ret"), [null]]],
        [
          sym("let"),
          [[sym("rc"), sym("i64"), [sym("sys"), sym("shutdown"), sym("fd"), 1n]]],
          [sym("call-void"), "rt_acr_tcp_fd_put", sym("th")],
          [sym("ret"), [sym("if"), [sym("<"), sym("rc"), 0n], [null], [sym("fix-word"), 0n]]]
        ]
      ]
    ],
    [
      sym("if"),
      [sym("=="), sym("op"), 1n],
      [
        sym("progn"),
        [sym("call-void"), "rt_w1s_chk_cap", 2n],
        [
          sym("let*"),
          [
            [
              sym("po"),
              sym("i64"),
              [
                sym("-"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("spec")], 5n]], 24n],
                2n
              ]
            ],
            [sym("plen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("po")], 8n]],
            [sym("pstack"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 4096n]]]
          ],
          [
            sym("if"),
            [sym("or"), [sym("<"), sym("a"), 0n], [sym("<="), sym("plen"), 0n], [sym(">="), sym("plen"), 4096n]],
            [sym("ret"), [sym("fix-word"), -8n]]
          ],
          [
            sym("let-mv"),
            [[sym("cpath"), sym("i64")], [sym("_pcap"), sym("i64")]],
            [sym("call"), "rt_acr_dio_detach_cstr", [sym("+"), sym("po"), 16n], sym("plen"), sym("pstack")],
            [sym("if"), [sym("=="), sym("cpath"), 0n], [sym("ret"), [sym("fix-word"), -8n]]],
            [
              sym("let*"),
              [
                [sym("deadline"), sym("i64"), [sym("call"), "rt_acr_xfer_deadline", sym("tmo_ms")]],
                [sym("act"), sym("i64"), [sym("call"), "rt_acr_current_actor"]],
                [sym("fd"), sym("i64"), [sym("call"), "rt_acr_tcp_fd_get", sym("th")]]
              ],
              [sym("if"), [sym("<"), sym("fd"), 0n], [sym("ret"), [null]]],
              [
                sym("let-mv"),
                [[sym("ffd"), sym("i64")], [sym("rem"), sym("i64")]],
                [sym("call"), "rt_acr_tcp_file_open", sym("cpath"), sym("a"), sym("b")],
                [
                  sym("let"),
                  [
                    [
                      sym("xlen"),
                      sym("i64"),
                      [
                        sym("load"),
                        sym("i64"),
                        [
                          sym("i64->ptr"),
                          [sym("-"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("spec")], 5n]], 48n], 2n]
                        ],
                        8n
                      ]
                    ]
                  ],
                  [
                    sym("if"),
                    [sym("<"), sym("ffd"), 0n],
                    [
                      sym("progn"),
                      [sym("call-void"), "rt_acr_tcp_fd_put", sym("th")],
                      [sym("ret"), [sym("fix-word"), -8n]]
                    ]
                  ],
                  [
                    sym("if"),
                    [sym(">="), [sym("+"), sym("rem"), sym("xlen")], 1152921504606846976n],
                    [
                      sym("progn"),
                      [sym("sys-void"), sym("close"), sym("ffd")],
                      [sym("call-void"), "rt_acr_tcp_fd_put", sym("th")],
                      [sym("ret"), [sym("fix-word"), -8n]]
                    ]
                  ],
                  [
                    sym("if"),
                    [sym("=="), [sym("call"), "rt_acr_xfer_live", sym("act"), sym("deadline")], 0n],
                    [
                      sym("progn"),
                      [sym("sys-void"), sym("close"), sym("ffd")],
                      [sym("call-void"), "rt_acr_tcp_fd_put", sym("th")],
                      [sym("ret"), [null]]
                    ]
                  ],
                  [
                    sym("let"),
                    [[sym("off"), sym("i64"), 0n], [sym("ok"), sym("i64"), 1n]],
                    [
                      sym("while"),
                      [sym("<"), sym("off"), sym("xlen")],
                      [
                        sym("if"),
                        [sym("=="), [sym("call"), "rt_acr_xfer_live", sym("act"), sym("deadline")], 0n],
                        [sym("progn"), [sym("set!"), sym("ok"), 0n], [sym("break")]]
                      ],
                      [
                        sym("let*"),
                        [
                          [sym("xs"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("spec")], 5n]], 48n]],
                          [sym("p"), sym("i64"), [sym("+"), [sym("+"), [sym("-"), sym("xs"), 2n], 16n], sym("off")]],
                          [sym("left"), sym("i64"), [sym("-"), sym("xlen"), sym("off")]],
                          [sym("chunk"), sym("i64"), [sym("if"), [sym(">"), sym("left"), 262144n], 262144n, sym("left")]],
                          [sym("rc"), sym("i64"), [sym("sys"), sym("sendto"), sym("fd"), sym("p"), sym("chunk"), [sym("if"), [sym("or"), [sym(">"), sym("rem"), 0n], [sym("<"), sym("chunk"), sym("left")]], 49216n, 16448n], 0n, 0n]]
                        ],
                        [sym("if"), [sym("=="), sym("rc"), -4n], [sym("continue")]],
                        [
                          sym("if"),
                          [sym("=="), sym("rc"), -11n],
                          [sym("progn"), [sym("if"), [sym("=="), sym("tmo_ms"), 0n], [sym("progn"), [sym("set!"), sym("ok"), 0n], [sym("break")]]], [sym("let-mv"), [[sym("wr"), sym("i64")], [sym("d2"), sym("i64")]], [sym("call"), "rt_acr_reactor_wait_op", sym("fd"), 4n, sym("deadline"), sym("tmo_ms"), [sym("+"), sym("th"), 1n], 0n], [sym("set!"), sym("deadline"), sym("d2")], [sym("if"), [sym("<="), sym("wr"), 0n], [sym("progn"), [sym("set!"), sym("ok"), 0n], [sym("break")]]]], [sym("continue")]]
                        ],
                        [
                          sym("if"),
                          [sym("<="), sym("rc"), 0n],
                          [sym("progn"), [sym("set!"), sym("ok"), 0n], [sym("break")]]
                        ],
                        [sym("set!"), sym("off"), [sym("+"), sym("off"), sym("rc")]]
                      ]
                    ],
                    [
                      sym("let"),
                      [[sym("stp"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 16n]]]],
                      [sym("store"), sym("i64"), [sym("i64->ptr"), sym("stp")], 0n, sym("a")],
                      [sym("store"), sym("i64"), [sym("i64->ptr"), sym("stp")], 8n, sym("deadline")],
                      [
                        sym("let"),
                        [[sym("sent"), sym("i64"), [sym("if"), [sym("!="), sym("ok"), 0n], [sym("call"), "rt_acr_tcp_sendfile_impl", sym("th"), sym("fd"), sym("ffd"), sym("rem"), sym("tmo_ms"), sym("stp")], -1n]]],
                        [sym("sys-void"), sym("close"), sym("ffd")],
                        [sym("call-void"), "rt_acr_tcp_fd_put", sym("th")],
                        [
                          sym("ret"),
                          [sym("if"), [sym("<"), sym("sent"), 0n], [null], [sym("fix-word"), [sym("shl"), [sym("+"), sym("off"), sym("sent")], 3n]]]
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
    [
      sym("if"),
      [sym("=="), sym("op"), 2n],
      [
        sym("let"),
        [[sym("fd"), sym("i64"), [sym("call"), "rt_acr_tcp_fd_get", sym("th")]]],
        [sym("if"), [sym("<"), sym("fd"), 0n], [sym("ret"), [null]]],
        [
          sym("let"),
          [
            [
              sym("sfd"),
              sym("i64"),
              [sym("if"), [sym("=="), sym("a"), sym("th")], -1n, [sym("call"), "rt_acr_tcp_fd_get", sym("a")]]
            ]
          ],
          [
            sym("if"),
            [sym("<"), sym("sfd"), 0n],
            [sym("progn"), [sym("call-void"), "rt_acr_tcp_fd_put", sym("th")], [sym("ret"), [null]]]
          ],
          [
            sym("let"),
            [
              [
                sym("tot"),
                sym("i64"),
                [
                  sym("call"),
                  "rt_acr_tcp_splice_impl",
                  sym("th"),
                  sym("fd"),
                  sym("a"),
                  sym("sfd"),
                  sym("b"),
                  sym("tmo_ms")
                ]
              ]
            ],
            [sym("call-void"), "rt_acr_tcp_fd_put", sym("a")],
            [sym("call-void"), "rt_acr_tcp_fd_put", sym("th")],
            [
              sym("ret"),
              [sym("if"), [sym("<"), sym("tot"), 0n], [null], [sym("fix-word"), [sym("shl"), sym("tot"), 3n]]]
            ]
          ]
        ]
      ]
    ],
    [sym("ret"), [null]]
  ]]]]];
}

/** Emit sendfile file opening and transfer, the ring probe and TCP close. */
// local
function xaAcrReactorTcpSendfileRoutines(): unknown {
  return [
    [
      sym("routine"),
      "rt_acr_tcp_file_open",
      [[sym("cpath"), sym("i64")], [sym("off"), sym("i64")], [sym("cnt"), sym("i64")]],
      sym("->"),
      [sym("i64"), sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("nofollow"), sym("i64"), [sym("if"), [sym("=="), [sym("arch-id")], 0n], 131072n, 32768n]],
          [
            sym("oflags"),
            sym("i64"),
            [
              sym("or"),
              526336n,
              [sym("if"), [sym("=="), [sym("tc-load"), sym("sandbox")], 2n], sym("nofollow"), 0n]
            ]
          ],
          [sym("ffd"), sym("i64"), [sym("sys"), sym("openat"), -100n, sym("cpath"), sym("oflags"), 0n]]
        ],
        [sym("if"), [sym("<"), sym("ffd"), 0n], [sym("ret"), -1n, 0n]],
        [
          sym("let*"),
          [
            [sym("st_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 48n]]],
            [sym("src"), sym("i64"), [sym("call"), "rt_acr_dio_stat_fd", sym("ffd"), sym("st_i")]],
            [
              sym("mode"),
              sym("i64"),
              [
                sym("if"),
                [sym("<"), sym("src"), 0n],
                0n,
                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st_i")], 0n]
              ]
            ],
            [
              sym("fsize"),
              sym("i64"),
              [
                sym("if"),
                [sym("<"), sym("src"), 0n],
                0n,
                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st_i")], 8n]
              ]
            ]
          ],
          [
            sym("if"),
            [
              sym("or"),
              [sym("<"), sym("src"), 0n],
              [sym("!="), [sym("and"), sym("mode"), 61440n], 32768n],
              [sym("<"), sym("fsize"), 0n],
              [sym(">="), sym("fsize"), 1152921504606846976n],
              [sym(">"), sym("off"), sym("fsize")],
              [
                sym("and"),
                [sym(">="), sym("cnt"), 0n],
                [sym(">"), sym("cnt"), [sym("-"), sym("fsize"), sym("off")]]
              ]
            ],
            [sym("progn"), [sym("sys-void"), sym("close"), sym("ffd")], [sym("ret"), -1n, 0n]]
          ],
          [
            sym("ret"),
            sym("ffd"),
            [sym("if"), [sym("<"), sym("cnt"), 0n], [sym("-"), sym("fsize"), sym("off")], sym("cnt")]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_tcp_sendfile_impl",
      [
        [sym("th"), sym("i64")],
        [sym("fd"), sym("i64")],
        [sym("ffd"), sym("i64")],
        [sym("rem0"), sym("i64")],
        [sym("tmo_ms"), sym("i64")],
        [sym("stp"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("offp"), sym("i64"), sym("stp")],
          [sym("act"), sym("i64"), [sym("call"), "rt_acr_current_actor"]],
          [sym("rem"), sym("i64"), sym("rem0")],
          [sym("tot"), sym("i64"), 0n],
          [sym("deadline"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("stp")], 8n]],
          [sym("ok"), sym("i64"), 1n]
        ],
        [
          sym("while"),
          [sym(">"), sym("rem"), 0n],
          [
            sym("if"),
            [sym("=="), [sym("call"), "rt_acr_xfer_live", sym("act"), sym("deadline")], 0n],
            [sym("progn"), [sym("set!"), sym("ok"), 0n], [sym("break")]]
          ],
          [
            sym("let"),
            [
              [
                sym("rc"),
                sym("i64"),
                [
                  sym("call"),
                  "rt_acr_sys_sendfile",
                  sym("fd"),
                  sym("ffd"),
                  sym("offp"),
                  [sym("if"), [sym(">"), sym("rem"), 1048576n], 1048576n, sym("rem")]
                ]
              ]
            ],
            [sym("if"), [sym("=="), sym("rc"), -4n], [sym("continue")]],
            [
              sym("if"),
              [sym("=="), sym("rc"), -11n],
              [
                sym("progn"),
                [
                  sym("if"),
                  [sym("=="), sym("tmo_ms"), 0n],
                  [sym("progn"), [sym("set!"), sym("ok"), 0n], [sym("break")]]
                ],
                [
                  sym("let-mv"),
                  [[sym("wr"), sym("i64")], [sym("d2"), sym("i64")]],
                  [
                    sym("call"),
                    "rt_acr_reactor_wait_op",
                    sym("fd"),
                    4n,
                    sym("deadline"),
                    sym("tmo_ms"),
                    [sym("+"), sym("th"), 1n],
                    0n
                  ],
                  [sym("set!"), sym("deadline"), sym("d2")],
                  [
                    sym("if"),
                    [sym("<="), sym("wr"), 0n],
                    [sym("progn"), [sym("set!"), sym("ok"), 0n], [sym("break")]]
                  ]
                ],
                [sym("continue")]
              ]
            ],
            [sym("if"), [sym("=="), sym("rc"), 0n], [sym("break")]],
            [sym("if"), [sym("<"), sym("rc"), 0n], [sym("progn"), [sym("set!"), sym("ok"), 0n], [sym("break")]]],
            [sym("set!"), sym("tot"), [sym("+"), sym("tot"), sym("rc")]],
            [sym("set!"), sym("rem"), [sym("-"), sym("rem"), sym("rc")]]
          ]
        ],
        [
          sym("if"),
          [
            sym("and"),
            [sym("!="), sym("ok"), 0n],
            [sym("=="), [sym("call"), "rt_acr_xfer_live", sym("act"), sym("deadline")], 0n]
          ],
          [sym("set!"), sym("ok"), 0n]
        ],
        [sym("ret"), [sym("if"), [sym("!="), sym("ok"), 0n], sym("tot"), -1n]]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_uring_probe",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [sym("android"), [sym("ret"), -38n]],
        [
          sym("portable"),
          [
            sym("let"),
            [[sym("params"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 128n]]], [sym("i"), sym("i64"), 0n]],
            [
              sym("while"),
              [sym("<"), sym("i"), 128n],
              [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("params"), sym("i")]], 0n, 0n],
              [sym("set!"), sym("i"), [sym("+"), sym("i"), 8n]]
            ],
            [
              sym("let"),
              [[sym("rfd"), sym("i64"), [sym("call"), "rt_acr_sys_io_uring_setup", 4n, sym("params")]]],
              [sym("if"), [sym("<"), sym("rfd"), 0n], [sym("ret"), sym("rfd")]],
              [sym("sys-void"), sym("close"), sym("rfd")],
              [
                sym("ret"),
                [
                  sym("or"),
                  1n,
                  [
                    sym("if"),
                    [
                      sym("=="),
                      [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_inited"]], 0n],
                      0n
                    ],
                    0n,
                    [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_uring_p3_ok"]], 0n]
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
      "rt_acr_tcp_close",
      [[sym("fd_val"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("call-void"), "rt_w1s_chk_cap", 8n],
      [
        sym("let"),
        [[sym("fw"), sym("i64"), [sym("val->i64"), sym("fd_val")]]],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("fw"), 7n], 0n],
          [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [null]]]
        ],
        [
          sym("let*"),
          [
            [sym("th"), sym("i64"), [sym("sar"), sym("fw"), 3n]],
            [sym("fd"), sym("i64"), [sym("call"), "rt_acr_tcp_fd_take", sym("th")]]
          ],
          [sym("if"), [sym("<"), sym("fd"), 0n], [sym("ret"), [null]]],
          [sym("call-void"), "rt_acr_reactor_cancel_key_fd", [sym("+"), sym("th"), 1n], sym("fd")],
          [
            sym("if"),
            [sym("!="), [sym("call"), "rt_acr_upb_accept_close", sym("th"), sym("fd")], 0n],
            [sym("ret"), [sym("true")]]
          ],
          [sym("sys-void"), sym("shutdown"), sym("fd"), 2n],
          [sym("call-void"), "rt_acr_tcp_fd_put", sym("th")],
          [sym("ret"), [sym("true")]]
        ]
      ]
    ]
  ];
}

/** Return Alien-S v2 routines for the owned TCP handle table and all 6 non-blocking IPv4 TCP primitives. */
export function xaAcrReactorTcpRoutines(): unknown {
  return xaAcrReactorConcat(
    [
      xaAcrReactorTcpTableRoutines(),
      xaAcrReactorTcpPinRoutines(),
      xaAcrReactorTcpRefRoutines(),
      xaAcrReactorTcpPutRoutines(),
      xaAcrReactorTcpOwnerRoutines(),
      xaAcrReactorTcpListenRoutines(),
      xaAcrReactorTcpAcceptRoutines(),
      xaAcrReactorTcpReadEntryRoutines(),
      xaAcrReactorTcpWriteRoutines(),
      xaAcrReactorTcpXferRoutines(),
      xaAcrReactorTcpSendfileRoutines()
    ]
  );
}

/** Emit the IPv6 literal parser. */
// local
function xaAcrReactorV6ParseRoutines(): unknown {
  return [[
    sym("routine"),
    "rt_acr_parse_ipv6",
    [[sym("s_ptr"), sym("i64")], [sym("slen"), sym("i64")], [sym("out16"), sym("i64")]],
    sym("->"),
    [sym("i64")],
    [sym("attrs"), sym("noguard")],
    [
      sym("if"),
      [sym("=="), sym("slen"), 9n],
      [
        sym("let"),
        [
          [sym("lc"), sym("i64"), [sym("val->i64"), [sym("data"), "acr_d_reactor_localhost"]]],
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
        [
          sym("if"),
          [sym("!="), sym("eq_p"), 0n],
          [
            sym("progn"),
            [sym("memset"), [sym("i64->ptr"), sym("out16")], 0n, 16n],
            [sym("store"), sym("i8"), [sym("i64->ptr"), sym("out16")], 15n, [sym("trunc"), sym("i8"), 1n]],
            [sym("ret"), 1n]
          ]
        ]
      ]
    ],
    [
      sym("if"),
      [sym("or"), [sym("<"), sym("slen"), 2n], [sym(">"), sym("slen"), 45n]],
      [sym("ret"), 0n]
    ],
    [
      sym("let"),
      [
        [sym("groups"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 16n]]],
        [sym("ng"), sym("i64"), 0n],
        [sym("dc_idx"), sym("i64"), -1n],
        [sym("pos"), sym("i64"), 0n]
      ],
      [sym("memset"), [sym("i64->ptr"), sym("groups")], 0n, 16n],
      [
        sym("if"),
        [
          sym("=="),
          [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("s_ptr")], 0n]],
          58n
        ],
        [
          sym("progn"),
          [
            sym("if"),
            [
              sym("!="),
              [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("s_ptr")], 1n]],
              58n
            ],
            [sym("ret"), 0n]
          ],
          [sym("set!"), sym("dc_idx"), 0n],
          [sym("set!"), sym("pos"), 2n]
        ]
      ],
      [
        sym("while"),
        [sym("<"), sym("pos"), sym("slen")],
        [sym("if"), [sym(">="), sym("ng"), 8n], [sym("ret"), 0n]],
        [
          sym("let"),
          [
            [sym("gstart"), sym("i64"), sym("pos")],
            [sym("gval"), sym("i64"), 0n],
            [sym("nd"), sym("i64"), 0n]
          ],
          [
            sym("while"),
            [sym("<"), sym("pos"), sym("slen")],
            [
              sym("let"),
              [
                [
                  sym("c"),
                  sym("i64"),
                  [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("s_ptr")], sym("pos")]]
                ],
                [sym("d"), sym("i64"), -1n]
              ],
              [
                sym("if"),
                [sym("and"), [sym(">="), sym("c"), 48n], [sym("<="), sym("c"), 57n]],
                [sym("set!"), sym("d"), [sym("-"), sym("c"), 48n]],
                [
                  sym("if"),
                  [sym("and"), [sym(">="), sym("c"), 97n], [sym("<="), sym("c"), 102n]],
                  [sym("set!"), sym("d"), [sym("-"), sym("c"), 87n]],
                  [
                    sym("if"),
                    [sym("and"), [sym(">="), sym("c"), 65n], [sym("<="), sym("c"), 70n]],
                    [sym("set!"), sym("d"), [sym("-"), sym("c"), 55n]]
                  ]
                ]
              ],
              [sym("if"), [sym("<"), sym("d"), 0n], [sym("break")]],
              [sym("set!"), sym("gval"), [sym("or"), [sym("shl"), sym("gval"), 4n], sym("d")]],
              [sym("set!"), sym("nd"), [sym("+"), sym("nd"), 1n]],
              [sym("if"), [sym(">"), sym("nd"), 4n], [sym("ret"), 0n]],
              [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 1n]]
            ]
          ],
          [sym("if"), [sym("=="), sym("nd"), 0n], [sym("ret"), 0n]],
          [
            sym("if"),
            [
              sym("and"),
              [sym("<"), sym("pos"), sym("slen")],
              [
                sym("=="),
                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("s_ptr")], sym("pos")]],
                46n
              ]
            ],
            [
              sym("progn"),
              [
                sym("if"),
                [
                  sym("or"),
                  [sym("and"), [sym("=="), sym("ng"), 0n], [sym("<"), sym("dc_idx"), 0n]],
                  [sym(">"), sym("ng"), 6n]
                ],
                [sym("ret"), 0n]
              ],
              [
                sym("let"),
                [
                  [
                    sym("ip4"),
                    sym("i64"),
                    [
                      sym("call"),
                      "rt_w2p_parse_ipv4",
                      [sym("+"), sym("s_ptr"), sym("gstart")],
                      [sym("-"), sym("slen"), sym("gstart")]
                    ]
                  ]
                ],
                [sym("if"), [sym("<"), sym("ip4"), 0n], [sym("ret"), 0n]],
                [
                  sym("store"),
                  sym("i8"),
                  [sym("i64->ptr"), sym("groups")],
                  [sym("*"), sym("ng"), 2n],
                  [sym("trunc"), sym("i8"), [sym("and"), sym("ip4"), 255n]]
                ],
                [
                  sym("store"),
                  sym("i8"),
                  [sym("i64->ptr"), sym("groups")],
                  [sym("+"), [sym("*"), sym("ng"), 2n], 1n],
                  [sym("trunc"), sym("i8"), [sym("and"), [sym("shr"), sym("ip4"), 8n], 255n]]
                ],
                [
                  sym("store"),
                  sym("i8"),
                  [sym("i64->ptr"), sym("groups")],
                  [sym("+"), [sym("*"), sym("ng"), 2n], 2n],
                  [sym("trunc"), sym("i8"), [sym("and"), [sym("shr"), sym("ip4"), 16n], 255n]]
                ],
                [
                  sym("store"),
                  sym("i8"),
                  [sym("i64->ptr"), sym("groups")],
                  [sym("+"), [sym("*"), sym("ng"), 2n], 3n],
                  [sym("trunc"), sym("i8"), [sym("and"), [sym("shr"), sym("ip4"), 24n], 255n]]
                ],
                [sym("set!"), sym("ng"), [sym("+"), sym("ng"), 2n]],
                [sym("set!"), sym("pos"), sym("slen")],
                [sym("break")]
              ]
            ]
          ],
          [
            sym("store"),
            sym("i8"),
            [sym("i64->ptr"), sym("groups")],
            [sym("*"), sym("ng"), 2n],
            [sym("trunc"), sym("i8"), [sym("and"), [sym("shr"), sym("gval"), 8n], 255n]]
          ],
          [
            sym("store"),
            sym("i8"),
            [sym("i64->ptr"), sym("groups")],
            [sym("+"), [sym("*"), sym("ng"), 2n], 1n],
            [sym("trunc"), sym("i8"), [sym("and"), sym("gval"), 255n]]
          ],
          [sym("set!"), sym("ng"), [sym("+"), sym("ng"), 1n]],
          [sym("if"), [sym("=="), sym("pos"), sym("slen")], [sym("break")]],
          [
            sym("if"),
            [
              sym("!="),
              [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("s_ptr")], sym("pos")]],
              58n
            ],
            [sym("ret"), 0n]
          ],
          [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 1n]],
          [sym("if"), [sym("=="), sym("pos"), sym("slen")], [sym("ret"), 0n]],
          [
            sym("if"),
            [
              sym("=="),
              [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("s_ptr")], sym("pos")]],
              58n
            ],
            [
              sym("progn"),
              [sym("if"), [sym(">="), sym("dc_idx"), 0n], [sym("ret"), 0n]],
              [sym("set!"), sym("dc_idx"), sym("ng")],
              [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 1n]],
              [sym("if"), [sym("=="), sym("pos"), sym("slen")], [sym("break")]]
            ]
          ]
        ]
      ],
      [sym("memset"), [sym("i64->ptr"), sym("out16")], 0n, 16n],
      [
        sym("if"),
        [sym("<"), sym("dc_idx"), 0n],
        [
          sym("progn"),
          [sym("if"), [sym("!="), sym("ng"), 8n], [sym("ret"), 0n]],
          [
            sym("let"),
            [[sym("i"), sym("i64"), 0n]],
            [
              sym("while"),
              [sym("<"), sym("i"), 16n],
              [
                sym("store"),
                sym("i8"),
                [sym("i64->ptr"), sym("out16")],
                sym("i"),
                [sym("load"), sym("i8"), [sym("i64->ptr"), sym("groups")], sym("i")]
              ],
              [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
            ]
          ],
          [sym("ret"), 1n]
        ],
        [
          sym("progn"),
          [sym("if"), [sym(">="), sym("ng"), 8n], [sym("ret"), 0n]],
          [
            sym("let"),
            [
              [sym("head_b"), sym("i64"), [sym("*"), sym("dc_idx"), 2n]],
              [sym("zero_b"), sym("i64"), [sym("*"), [sym("-"), 8n, sym("ng")], 2n]],
              [sym("tail_b"), sym("i64"), [sym("*"), [sym("-"), sym("ng"), sym("dc_idx")], 2n]],
              [sym("i"), sym("i64"), 0n]
            ],
            [
              sym("while"),
              [sym("<"), sym("i"), sym("head_b")],
              [
                sym("store"),
                sym("i8"),
                [sym("i64->ptr"), sym("out16")],
                sym("i"),
                [sym("load"), sym("i8"), [sym("i64->ptr"), sym("groups")], sym("i")]
              ],
              [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
            ],
            [sym("set!"), sym("i"), 0n],
            [
              sym("while"),
              [sym("<"), sym("i"), sym("tail_b")],
              [
                sym("store"),
                sym("i8"),
                [sym("i64->ptr"), sym("out16")],
                [sym("+"), [sym("+"), sym("head_b"), sym("zero_b")], sym("i")],
                [sym("load"), sym("i8"), [sym("i64->ptr"), sym("groups")], [sym("+"), sym("head_b"), sym("i")]]
              ],
              [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
            ],
            [sym("ret"), 1n]
          ]
        ]
      ]
    ]
  ]];
}

/** Emit IPv4/IPv6 address formatting and IPv6 TCP listen. */
// local
function xaAcrReactorV6FmtRoutines(): unknown {
  return [
    [
      sym("routine"),
      "rt_acr_fmt_ipv4",
      [[sym("ip_ptr"), sym("i64")]],
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [
          [sym("buf"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 24n]]],
          [sym("pos"), sym("i64"), 0n],
          [sym("oct"), sym("i64"), 0n]
        ],
        [
          sym("while"),
          [sym("<"), sym("oct"), 4n],
          [
            sym("if"),
            [sym(">"), sym("oct"), 0n],
            [
              sym("progn"),
              [sym("store"), sym("i8"), [sym("i64->ptr"), sym("buf")], sym("pos"), [sym("trunc"), sym("i8"), 46n]],
              [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 1n]]
            ]
          ],
          [
            sym("let"),
            [
              [
                sym("v"),
                sym("i64"),
                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("ip_ptr")], sym("oct")]]
              ]
            ],
            [
              sym("if"),
              [sym(">="), sym("v"), 100n],
              [
                sym("let*"),
                [
                  [sym("d0"), sym("i64"), [sym("sdiv"), sym("v"), 100n]],
                  [sym("r0"), sym("i64"), [sym("-"), sym("v"), [sym("*"), sym("d0"), 100n]]],
                  [sym("d1"), sym("i64"), [sym("sdiv"), sym("r0"), 10n]],
                  [sym("d2"), sym("i64"), [sym("-"), sym("r0"), [sym("*"), sym("d1"), 10n]]]
                ],
                [
                  sym("store"),
                  sym("i8"),
                  [sym("i64->ptr"), sym("buf")],
                  sym("pos"),
                  [sym("trunc"), sym("i8"), [sym("+"), 48n, sym("d0")]]
                ],
                [
                  sym("store"),
                  sym("i8"),
                  [sym("i64->ptr"), sym("buf")],
                  [sym("+"), sym("pos"), 1n],
                  [sym("trunc"), sym("i8"), [sym("+"), 48n, sym("d1")]]
                ],
                [
                  sym("store"),
                  sym("i8"),
                  [sym("i64->ptr"), sym("buf")],
                  [sym("+"), sym("pos"), 2n],
                  [sym("trunc"), sym("i8"), [sym("+"), 48n, sym("d2")]]
                ],
                [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 3n]]
              ],
              [
                sym("if"),
                [sym(">="), sym("v"), 10n],
                [
                  sym("let*"),
                  [
                    [sym("d1"), sym("i64"), [sym("sdiv"), sym("v"), 10n]],
                    [sym("d2"), sym("i64"), [sym("-"), sym("v"), [sym("*"), sym("d1"), 10n]]]
                  ],
                  [
                    sym("store"),
                    sym("i8"),
                    [sym("i64->ptr"), sym("buf")],
                    sym("pos"),
                    [sym("trunc"), sym("i8"), [sym("+"), 48n, sym("d1")]]
                  ],
                  [
                    sym("store"),
                    sym("i8"),
                    [sym("i64->ptr"), sym("buf")],
                    [sym("+"), sym("pos"), 1n],
                    [sym("trunc"), sym("i8"), [sym("+"), 48n, sym("d2")]]
                  ],
                  [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 2n]]
                ],
                [
                  sym("progn"),
                  [
                    sym("store"),
                    sym("i8"),
                    [sym("i64->ptr"), sym("buf")],
                    sym("pos"),
                    [sym("trunc"), sym("i8"), [sym("+"), 48n, sym("v")]]
                  ],
                  [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 1n]]
                ]
              ]
            ]
          ],
          [sym("set!"), sym("oct"), [sym("+"), sym("oct"), 1n]]
        ],
        [sym("ret"), [sym("call"), "rt_w1s_str_from_buf", sym("buf"), sym("pos")]]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_fmt_ipv6",
      [[sym("addr16"), sym("i64")]],
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [
          [sym("ws"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 64n]]],
          [sym("buf"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 48n]]],
          [sym("i"), sym("i64"), 0n],
          [sym("best_pos"), sym("i64"), -1n],
          [sym("best_len"), sym("i64"), 0n],
          [sym("cur_pos"), sym("i64"), -1n],
          [sym("cur_len"), sym("i64"), 0n]
        ],
        [
          sym("while"),
          [sym("<"), sym("i"), 8n],
          [
            sym("let*"),
            [
              [
                sym("hi"),
                sym("i64"),
                [
                  sym("zext"),
                  sym("i64"),
                  [sym("load"), sym("i8"), [sym("i64->ptr"), sym("addr16")], [sym("*"), sym("i"), 2n]]
                ]
              ],
              [
                sym("lo"),
                sym("i64"),
                [
                  sym("zext"),
                  sym("i64"),
                  [sym("load"), sym("i8"), [sym("i64->ptr"), sym("addr16")], [sym("+"), [sym("*"), sym("i"), 2n], 1n]]
                ]
              ],
              [sym("w"), sym("i64"), [sym("or"), [sym("shl"), sym("hi"), 8n], sym("lo")]]
            ],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ws")], [sym("*"), sym("i"), 8n], sym("w")],
            [
              sym("if"),
              [sym("=="), sym("w"), 0n],
              [
                sym("progn"),
                [sym("if"), [sym("<"), sym("cur_pos"), 0n], [sym("set!"), sym("cur_pos"), sym("i")]],
                [sym("set!"), sym("cur_len"), [sym("+"), sym("cur_len"), 1n]],
                [
                  sym("if"),
                  [sym("and"), [sym(">="), sym("cur_len"), 2n], [sym(">"), sym("cur_len"), sym("best_len")]],
                  [
                    sym("progn"),
                    [sym("set!"), sym("best_pos"), sym("cur_pos")],
                    [sym("set!"), sym("best_len"), sym("cur_len")]
                  ]
                ]
              ],
              [sym("progn"), [sym("set!"), sym("cur_pos"), -1n], [sym("set!"), sym("cur_len"), 0n]]
            ]
          ],
          [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
        ],
        [
          sym("let"),
          [[sym("pos"), sym("i64"), 0n]],
          [sym("set!"), sym("i"), 0n],
          [
            sym("while"),
            [sym("<"), sym("i"), 8n],
            [
              sym("if"),
              [sym("and"), [sym(">="), sym("best_len"), 2n], [sym("=="), sym("i"), sym("best_pos")]],
              [
                sym("progn"),
                [sym("store"), sym("i8"), [sym("i64->ptr"), sym("buf")], sym("pos"), [sym("trunc"), sym("i8"), 58n]],
                [
                  sym("store"),
                  sym("i8"),
                  [sym("i64->ptr"), sym("buf")],
                  [sym("+"), sym("pos"), 1n],
                  [sym("trunc"), sym("i8"), 58n]
                ],
                [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 2n]],
                [sym("set!"), sym("i"), [sym("+"), sym("i"), sym("best_len")]],
                [sym("continue")]
              ]
            ],
            [
              sym("if"),
              [
                sym("and"),
                [sym(">"), sym("i"), 0n],
                [
                  sym("not"),
                  [
                    sym("and"),
                    [sym(">="), sym("best_len"), 2n],
                    [sym("=="), sym("i"), [sym("+"), sym("best_pos"), sym("best_len")]]
                  ]
                ]
              ],
              [
                sym("progn"),
                [sym("store"), sym("i8"), [sym("i64->ptr"), sym("buf")], sym("pos"), [sym("trunc"), sym("i8"), 58n]],
                [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 1n]]
              ]
            ],
            [
              sym("let"),
              [
                [
                  sym("w"),
                  sym("i64"),
                  [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ws")], [sym("*"), sym("i"), 8n]]
                ],
                [sym("started"), sym("i64"), 0n],
                [sym("sh"), sym("i64"), 12n]
              ],
              [
                sym("while"),
                [sym(">="), sym("sh"), 0n],
                [
                  sym("let"),
                  [[sym("nib"), sym("i64"), [sym("and"), [sym("shr"), sym("w"), sym("sh")], 15n]]],
                  [
                    sym("if"),
                    [
                      sym("or"),
                      [sym("!="), sym("nib"), 0n],
                      [sym("!="), sym("started"), 0n],
                      [sym("=="), sym("sh"), 0n]
                    ],
                    [
                      sym("let"),
                      [
                        [
                          sym("ch"),
                          sym("i64"),
                          [sym("if"), [sym("<"), sym("nib"), 10n], [sym("+"), 48n, sym("nib")], [sym("+"), 87n, sym("nib")]]
                        ]
                      ],
                      [
                        sym("store"),
                        sym("i8"),
                        [sym("i64->ptr"), sym("buf")],
                        sym("pos"),
                        [sym("trunc"), sym("i8"), sym("ch")]
                      ],
                      [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 1n]],
                      [sym("set!"), sym("started"), 1n]
                    ]
                  ]
                ],
                [sym("set!"), sym("sh"), [sym("-"), sym("sh"), 4n]]
              ]
            ],
            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
          ],
          [sym("ret"), [sym("call"), "rt_w1s_str_from_buf", sym("buf"), sym("pos")]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_tcp6_listen",
      [[sym("port_val"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("call-void"), "rt_w1s_chk_cap", 8n],
      [
        sym("let"),
        [[sym("pw"), sym("i64"), [sym("val->i64"), sym("port_val")]]],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("pw"), 7n], 0n],
          [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [null]]]
        ],
        [
          sym("let*"),
          [
            [sym("raw_p"), sym("i64"), [sym("sar"), sym("pw"), 3n]],
            [sym("loopback"), sym("i64"), [sym("if"), [sym("<"), sym("raw_p"), 0n], 0n, 1n]],
            [
              sym("port"),
              sym("i64"),
              [sym("if"), [sym("<"), sym("raw_p"), 0n], [sym("-"), 0n, sym("raw_p")], sym("raw_p")]
            ]
          ],
          [
            sym("if"),
            [sym("or"), [sym("<"), sym("port"), 0n], [sym(">"), sym("port"), 65535n]],
            [sym("ret"), [null]]
          ],
          [
            sym("let"),
            [[sym("lfd"), sym("i64"), [sym("sys"), sym("socket"), 10n, 526337n, 0n]]],
            [sym("if"), [sym("<"), sym("lfd"), 0n], [sym("ret"), [null]]],
            [
              sym("let"),
              [
                [sym("one_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8n]]],
                [sym("sa_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 32n]]]
              ],
              [sym("store"), sym("i32"), [sym("i64->ptr"), sym("one_i")], 0n, [sym("trunc"), sym("i32"), 1n]],
              [sym("sys-void"), sym("setsockopt"), sym("lfd"), 1n, 2n, sym("one_i"), 4n],
              [sym("memset"), [sym("i64->ptr"), sym("sa_i")], 0n, 28n],
              [sym("store"), sym("i16"), [sym("i64->ptr"), sym("sa_i")], 0n, [sym("trunc"), sym("i16"), 10n]],
              [
                sym("store"),
                sym("i8"),
                [sym("i64->ptr"), sym("sa_i")],
                2n,
                [sym("trunc"), sym("i8"), [sym("and"), [sym("shr"), sym("port"), 8n], 255n]]
              ],
              [
                sym("store"),
                sym("i8"),
                [sym("i64->ptr"), sym("sa_i")],
                3n,
                [sym("trunc"), sym("i8"), [sym("and"), sym("port"), 255n]]
              ],
              [
                sym("if"),
                [sym("!="), sym("loopback"), 0n],
                [sym("store"), sym("i8"), [sym("i64->ptr"), sym("sa_i")], 23n, [sym("trunc"), sym("i8"), 1n]]
              ],
              [
                sym("if"),
                [sym("<"), [sym("sys"), sym("bind"), sym("lfd"), sym("sa_i"), 28n], 0n],
                [sym("progn"), [sym("sys-void"), sym("close"), sym("lfd")], [sym("ret"), [null]]]
              ],
              [
                sym("if"),
                [sym("<"), [sym("sys"), sym("listen"), sym("lfd"), 4096n], 0n],
                [sym("progn"), [sym("sys-void"), sym("close"), sym("lfd")], [sym("ret"), [null]]]
              ],
              [sym("tailcall"), "rt_acr_tcp_listen_publish", sym("lfd"), 28n]
            ]
          ]
        ]
      ]
    ]
  ];
}

/** Emit IPv6 TCP connect and UDP bind. */
// local
function xaAcrReactorV6UdpBindRoutines(): unknown {
  return [
    [
      sym("routine"),
      "rt_acr_tcp6_connect",
      [[sym("host_str"), sym("val")], [sym("port_val"), sym("val")], [sym("timeout_ms_val"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("call-void"), "rt_w1s_chk_cap", 8n],
      [
        sym("let"),
        [
          [sym("hw"), sym("i64"), [sym("val->i64"), sym("host_str")]],
          [sym("pw"), sym("i64"), [sym("val->i64"), sym("port_val")]],
          [sym("tw"), sym("i64"), [sym("val->i64"), sym("timeout_ms_val")]]
        ],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("hw"), 7n], 2n],
          [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [null]]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("pw"), 7n], 0n],
            [sym("!="), [sym("and"), sym("tw"), 7n], 0n]
          ],
          [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [null]]]
        ],
        [
          sym("let*"),
          [
            [sym("ho"), sym("i64"), [sym("-"), sym("hw"), 2n]],
            [sym("hlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ho")], 8n]],
            [sym("port"), sym("i64"), [sym("sar"), sym("pw"), 3n]],
            [sym("tmo_ms"), sym("i64"), [sym("sar"), sym("tw"), 3n]]
          ],
          [
            sym("if"),
            [sym("or"), [sym("<"), sym("port"), 1n], [sym(">"), sym("port"), 65535n]],
            [sym("ret"), [null]]
          ],
          [
            sym("let"),
            [[sym("sa_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 32n]]]],
            [sym("memset"), [sym("i64->ptr"), sym("sa_i")], 0n, 28n],
            [
              sym("if"),
              [
                sym("=="),
                [
                  sym("call"),
                  "rt_acr_parse_ipv6",
                  [sym("+"), sym("ho"), 16n],
                  sym("hlen"),
                  [sym("+"), sym("sa_i"), 8n]
                ],
                0n
              ],
              [sym("ret"), [null]]
            ],
            [
              sym("let"),
              [[sym("fd"), sym("i64"), [sym("sys"), sym("socket"), 10n, 526337n, 0n]]],
              [sym("if"), [sym("<"), sym("fd"), 0n], [sym("ret"), [null]]],
              [
                sym("let"),
                [
                  [sym("one_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8n]]],
                  [sym("deadline"), sym("i64"), -1n]
                ],
                [sym("store"), sym("i32"), [sym("i64->ptr"), sym("one_i")], 0n, [sym("trunc"), sym("i32"), 1n]],
                [sym("sys-void"), sym("setsockopt"), sym("fd"), 6n, 1n, sym("one_i"), 4n],
                [sym("store"), sym("i16"), [sym("i64->ptr"), sym("sa_i")], 0n, [sym("trunc"), sym("i16"), 10n]],
                [
                  sym("store"),
                  sym("i8"),
                  [sym("i64->ptr"), sym("sa_i")],
                  2n,
                  [sym("trunc"), sym("i8"), [sym("and"), [sym("shr"), sym("port"), 8n], 255n]]
                ],
                [
                  sym("store"),
                  sym("i8"),
                  [sym("i64->ptr"), sym("sa_i")],
                  3n,
                  [sym("trunc"), sym("i8"), [sym("and"), sym("port"), 255n]]
                ],
                [
                  sym("if"),
                  [sym(">"), sym("tmo_ms"), 0n],
                  [
                    sym("let"),
                    [[sym("now"), sym("i64"), [sym("call"), "rt_acr_now_ns"]]],
                    [
                      sym("if"),
                      [sym("<"), sym("now"), 0n],
                      [sym("progn"), [sym("sys-void"), sym("close"), sym("fd")], [sym("ret"), [null]]]
                    ],
                    [
                      sym("let"),
                      [[sym("tc"), sym("i64"), [sym("if"), [sym(">"), sym("tmo_ms"), 86400000n], 86400000n, sym("tmo_ms")]]],
                      [sym("set!"), sym("deadline"), [sym("+"), sym("now"), [sym("*"), sym("tc"), 1000000n]]]
                    ]
                  ]
                ],
                [
                  sym("let"),
                  [[sym("rc"), sym("i64"), [sym("sys"), sym("connect"), sym("fd"), sym("sa_i"), 28n]]],
                  [
                    sym("if"),
                    [sym("=="), sym("rc"), 0n],
                    [sym("tailcall"), "rt_acr_tcp_fd_publish_stream", sym("fd")]
                  ],
                  [
                    sym("if"),
                    [
                      sym("or"),
                      [sym("=="), sym("rc"), -115n],
                      [sym("=="), sym("rc"), -114n],
                      [sym("=="), sym("rc"), -4n]
                    ],
                    [
                      sym("progn"),
                      [
                        sym("if"),
                        [sym("=="), [sym("call"), "rt_acr_connect_wait", sym("fd"), sym("tmo_ms"), sym("deadline")], 0n],
                        [sym("progn"), [sym("sys-void"), sym("close"), sym("fd")], [sym("ret"), [null]]]
                      ],
                      [sym("tailcall"), "rt_acr_tcp_fd_publish_stream", sym("fd")]
                    ]
                  ],
                  [sym("sys-void"), sym("close"), sym("fd")],
                  [sym("ret"), [null]]
                ]
              ]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_udp_bind",
      [[sym("host_str"), sym("val")], [sym("port_val"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("call-void"), "rt_w1s_chk_cap", 8n],
      [
        sym("let"),
        [
          [sym("hw"), sym("i64"), [sym("val->i64"), sym("host_str")]],
          [sym("pw"), sym("i64"), [sym("val->i64"), sym("port_val")]]
        ],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("hw"), 7n], 2n],
          [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [null]]]
        ],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("pw"), 7n], 0n],
          [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [null]]]
        ],
        [
          sym("let*"),
          [
            [sym("ho"), sym("i64"), [sym("-"), sym("hw"), 2n]],
            [sym("hlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ho")], 8n]],
            [sym("port"), sym("i64"), [sym("sar"), sym("pw"), 3n]]
          ],
          [
            sym("if"),
            [sym("or"), [sym("<"), sym("port"), 0n], [sym(">"), sym("port"), 65535n]],
            [sym("ret"), [null]]
          ],
          [
            sym("let"),
            [
              [sym("sa_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 32n]]],
              [sym("sa_out_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 32n]]],
              [sym("alen_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8n]]],
              [sym("af"), sym("i64"), 0n],
              [sym("salen"), sym("i64"), 0n]
            ],
            [sym("memset"), [sym("i64->ptr"), sym("sa_i")], 0n, 28n],
            [
              sym("if"),
              [sym("=="), sym("hlen"), 0n],
              [
                sym("progn"),
                [sym("set!"), sym("af"), 2n],
                [sym("set!"), sym("salen"), 16n],
                [sym("store"), sym("i16"), [sym("i64->ptr"), sym("sa_i")], 0n, [sym("trunc"), sym("i16"), 2n]],
                [
                  sym("store"),
                  sym("i8"),
                  [sym("i64->ptr"), sym("sa_i")],
                  2n,
                  [sym("trunc"), sym("i8"), [sym("and"), [sym("shr"), sym("port"), 8n], 255n]]
                ],
                [
                  sym("store"),
                  sym("i8"),
                  [sym("i64->ptr"), sym("sa_i")],
                  3n,
                  [sym("trunc"), sym("i8"), [sym("and"), sym("port"), 255n]]
                ],
                [sym("store"), sym("i32"), [sym("i64->ptr"), sym("sa_i")], 4n, [sym("trunc"), sym("i32"), 0n]]
              ],
              [
                sym("let"),
                [
                  [
                    sym("ip4"),
                    sym("i64"),
                    [sym("call"), "rt_w2p_parse_ipv4", [sym("+"), sym("ho"), 16n], sym("hlen")]
                  ]
                ],
                [
                  sym("if"),
                  [sym(">="), sym("ip4"), 0n],
                  [
                    sym("progn"),
                    [sym("set!"), sym("af"), 2n],
                    [sym("set!"), sym("salen"), 16n],
                    [sym("store"), sym("i16"), [sym("i64->ptr"), sym("sa_i")], 0n, [sym("trunc"), sym("i16"), 2n]],
                    [
                      sym("store"),
                      sym("i8"),
                      [sym("i64->ptr"), sym("sa_i")],
                      2n,
                      [sym("trunc"), sym("i8"), [sym("and"), [sym("shr"), sym("port"), 8n], 255n]]
                    ],
                    [
                      sym("store"),
                      sym("i8"),
                      [sym("i64->ptr"), sym("sa_i")],
                      3n,
                      [sym("trunc"), sym("i8"), [sym("and"), sym("port"), 255n]]
                    ],
                    [
                      sym("store"),
                      sym("i32"),
                      [sym("i64->ptr"), sym("sa_i")],
                      4n,
                      [sym("trunc"), sym("i32"), sym("ip4")]
                    ]
                  ],
                  [
                    sym("if"),
                    [
                      sym("!="),
                      [
                        sym("call"),
                        "rt_acr_parse_ipv6",
                        [sym("+"), sym("ho"), 16n],
                        sym("hlen"),
                        [sym("+"), sym("sa_i"), 8n]
                      ],
                      0n
                    ],
                    [
                      sym("progn"),
                      [sym("set!"), sym("af"), 10n],
                      [sym("set!"), sym("salen"), 28n],
                      [sym("store"), sym("i16"), [sym("i64->ptr"), sym("sa_i")], 0n, [sym("trunc"), sym("i16"), 10n]],
                      [
                        sym("store"),
                        sym("i8"),
                        [sym("i64->ptr"), sym("sa_i")],
                        2n,
                        [sym("trunc"), sym("i8"), [sym("and"), [sym("shr"), sym("port"), 8n], 255n]]
                      ],
                      [
                        sym("store"),
                        sym("i8"),
                        [sym("i64->ptr"), sym("sa_i")],
                        3n,
                        [sym("trunc"), sym("i8"), [sym("and"), sym("port"), 255n]]
                      ]
                    ],
                    [sym("ret"), [null]]
                  ]
                ]
              ]
            ],
            [
              sym("let"),
              [[sym("fd"), sym("i64"), [sym("sys"), sym("socket"), sym("af"), 526338n, 0n]]],
              [sym("if"), [sym("<"), sym("fd"), 0n], [sym("ret"), [null]]],
              [
                sym("if"),
                [sym("<"), [sym("sys"), sym("bind"), sym("fd"), sym("sa_i"), sym("salen")], 0n],
                [sym("progn"), [sym("sys-void"), sym("close"), sym("fd")], [sym("ret"), [null]]]
              ],
              [sym("memset"), [sym("i64->ptr"), sym("sa_out_i")], 0n, 28n],
              [sym("store"), sym("i32"), [sym("i64->ptr"), sym("alen_i")], 0n, [sym("trunc"), sym("i32"), 28n]],
              [
                sym("if"),
                [sym("<"), [sym("call"), "rt_acr_sys_getsockname", sym("fd"), sym("sa_out_i"), sym("alen_i")], 0n],
                [sym("progn"), [sym("sys-void"), sym("close"), sym("fd")], [sym("ret"), [null]]]
              ],
              [
                sym("let*"),
                [
                  [
                    sym("hi"),
                    sym("i64"),
                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("sa_out_i")], 2n]]
                  ],
                  [
                    sym("lo"),
                    sym("i64"),
                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("sa_out_i")], 3n]]
                  ],
                  [sym("bport"), sym("i64"), [sym("or"), [sym("shl"), sym("hi"), 8n], sym("lo")]],
                  [sym("pub"), sym("val"), [sym("call"), "rt_acr_tcp_fd_publish_kind", sym("fd"), 2n]]
                ],
                [sym("if"), [sym("=="), [sym("val->i64"), sym("pub")], 7n], [sym("ret"), [null]]],
                [sym("tailcall"), "rt_b_cons", sym("pub"), [sym("fix-word"), [sym("shl"), sym("bport"), 3n]]]
              ]
            ]
          ]
        ]
      ]
    ]
  ];
}

/** Emit the UDP FIFO copy, drain and page reclaim shared by recvfrom and recvmmsg. */
export function xaAcrReactorUdpFifoRoutines(): unknown {
  return [
    [
      sym("routine"),
      "rt_acr_udp_copy_msg",
      [[sym("src"), sym("ptr")], [sym("p"), sym("ptr")], [sym("maxb"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("iov"), sym("ptr"), [sym("i64->ptr"), [sym("load"), sym("i64"), sym("p"), 16n]]],
          [sym("n"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("src"), 8n]]],
          [sym("k"), sym("i64"), [sym("if"), [sym("<"), sym("n"), sym("maxb")], sym("n"), sym("maxb")]]
        ],
        [
          sym("memcpy"),
          [sym("i64->ptr"), [sym("load"), sym("i64"), sym("p"), 0n]],
          [sym("i64->ptr"), [sym("+"), [sym("ptr->i64"), sym("src")], 16n]],
          [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("src"), 0n]]
        ],
        [
          sym("if"),
          [sym(">"), sym("k"), 0n],
          [
            sym("memcpy"),
            [sym("i64->ptr"), [sym("load"), sym("i64"), sym("iov"), 0n]],
            [sym("i64->ptr"), [sym("+"), [sym("ptr->i64"), sym("src")], 44n]],
            sym("k")
          ]
        ],
        [sym("store"), sym("i32"), sym("p"), 56n, [sym("trunc"), sym("i32"), sym("k")]]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_udp_reclaim",
      [[sym("a"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [
            sym("hi"),
            sym("i64"),
            [sym("+"), [sym("+"), sym("a"), 4096n], [sym("load"), sym("i64"), [sym("i64->ptr"), sym("a")], 88n]]
          ],
          [sym("pg"), sym("i64"), [sym("call"), "rt_acr_pagesz"]]
        ],
        [sym("if"), [sym("=="), sym("pg"), 0n], [sym("ret")]],
        [
          sym("let"),
          [
            [
              sym("lo"),
              sym("i64"),
              [
                sym("and"),
                [sym("+"), [sym("+"), sym("a"), 4096n], [sym("-"), sym("pg"), 1n]],
                [sym("-"), 0n, sym("pg")]
              ]
            ]
          ],
          [
            sym("if"),
            [
              sym("or"),
              [sym("<="), sym("hi"), sym("lo")],
              [sym("=="), [sym("call"), "rt_acr_madvise", sym("lo"), [sym("-"), sym("hi"), sym("lo")], 4n], 0n]
            ],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("a")], 88n, 0n]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_udp_pop",
      [
        [sym("a"), sym("i64")],
        [sym("mvec"), sym("i64")],
        [sym("cnt"), sym("i64")],
        [sym("maxb"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("head"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("a")], 40n]],
          [sym("tail"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("a")], 48n]],
          [sym("i"), sym("i64"), 0n]
        ],
        [
          sym("while"),
          [sym("and"), [sym("<"), sym("i"), sym("cnt")], [sym("!="), sym("head"), sym("tail")]],
          [
            sym("let*"),
            [
              [
                sym("src"),
                sym("ptr"),
                [
                  sym("i64->ptr"),
                  [sym("+"), [sym("+"), sym("a"), 4096n], [sym("*"), [sym("and"), sym("head"), 63n], 69632n]]
                ]
              ],
              [sym("p"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("mvec"), [sym("shl"), sym("i"), 6n]]]]
            ],
            [sym("call-void"), "rt_acr_udp_copy_msg", sym("src"), sym("p"), sym("maxb")]
          ],
          [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]],
          [sym("set!"), sym("head"), [sym("+"), sym("head"), 1n]]
        ],
        [
          sym("if"),
          [sym("and"), [sym(">"), sym("i"), 0n], [sym("=="), sym("head"), sym("tail")]],
          [
            sym("progn"),
            [sym("call-void"), "rt_acr_udp_reclaim", sym("a")],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("a")], 40n, 0n],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("a")], 48n, 0n]
          ],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("a")], 40n, sym("head")]
        ],
        [sym("ret"), sym("i")]
      ]
    ]
  ];
}

/** Emit UDP multishot receive routing, parking and retirement handoff. */
export function xaAcrReactorUdpMshotRoutines(): unknown {
  return [[sym("routine"), "rt_acr_udp_mshot_recv", [
    [sym("th"), sym("i64")],
    [sym("fd"), sym("i64")],
    [sym("mvec"), sym("i64")],
    [sym("cnt"), sym("i64")],
    [sym("maxb"), sym("i64")],
    [sym("tmo"), sym("i64")]
  ], sym("->"), [sym("i64"), sym("i64")], [sym("attrs"), sym("noguard")], [
    sym("let"),
    [
      [
        sym("ep"),
        sym("i64"),
        [
          sym("+"),
          [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tcp_fd_tbl"]], 0n],
          [sym("shl"), [sym("and"), sym("th"), 1048575n], 6n]
        ]
      ]
    ],
    [
      sym("if"),
      [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ep")], 24n], 2n],
      [sym("ret"), -1000n, -1n]
    ],
    [
      sym("if"),
      [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("ep")], 16n], 0n],
      [
        sym("ret"),
        [sym("call"), "rt_acr_udp_spill_take", sym("th"), sym("ep"), sym("mvec"), sym("cnt"), sym("maxb")],
        -1n
      ]
    ],
    [
      sym("if"),
      [
        sym("=="),
        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_inited"]], 0n],
        0n
      ],
      [
        sym("if"),
        [
          sym("=="),
          [
            sym("call"),
            "rt_acr_parse_env_u64",
            [sym("val->i64"), [sym("data"), "acr_d_env_uring"]],
            19n,
            0n,
            0n,
            1n
          ],
          0n
        ],
        [sym("ret"), -1000n, -1n],
        [sym("call-void"), "rt_acr_reactor_ensure"]
      ]
    ],
    [
      sym("if"),
      [
        sym("=="),
        [
          sym("and"),
          [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_uring_p3_ok"]], 0n],
          2n
        ],
        0n
      ],
      [sym("ret"), -1000n, -1n]
    ],
    [
      sym("let"),
      [
        [sym("deadline"), sym("i64"), -1n],
        [sym("w"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 208n]]],
        [sym("polled"), sym("i64"), 0n]
      ],
      [
        sym("while"),
        [sym("=="), 1n, 1n],
        [
          sym("let*"),
          [
            [sym("sb"), sym("i64"), [sym("call"), "rt_acr_reactor_lock_route", sym("fd"), 1n]],
            [
              sym("r"),
              sym("i64"),
              [
                sym("if"),
                [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 64n], 0n],
                0n,
                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 48n]
              ]
            ],
            [
              sym("a"),
              sym("i64"),
              [sym("if"), [sym("=="), sym("r"), 0n], 0n, [sym("call"), "rt_acr_udp_state", sym("r"), sym("fd")]]
            ]
          ],
          [
            sym("if"),
            [sym("=="), [sym("call"), "rt_acr_tcp_fd_live_p", sym("th")], 0n],
            [sym("progn"), [sym("call-void"), "rt_spin_unlock", sym("sb")], [sym("ret"), -9n, sym("deadline")]]
          ],
          [
            sym("if"),
            [
              sym("or"),
              [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("ep")], 16n], 0n],
              [sym("=="), sym("r"), 0n],
              [sym("=="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 240n], 8192n], 0n]
            ],
            [
              sym("progn"),
              [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("ep")], 16n, 1n],
              [sym("call-void"), "rt_spin_unlock", sym("sb")],
              [
                sym("ret"),
                [sym("call"), "rt_acr_udp_spill_take", sym("th"), sym("ep"), sym("mvec"), sym("cnt"), sym("maxb")],
                sym("deadline")
              ]
            ]
          ],
          [
            sym("if"),
            [sym("and"), [sym("=="), sym("a"), 0n], [sym("!="), sym("tmo"), 0n]],
            [
              sym("progn"),
              [sym("set!"), sym("a"), [sym("call"), "rt_acr_udp_new", sym("r"), sym("fd"), sym("th")]],
              [
                sym("if"),
                [sym("=="), sym("a"), 0n],
                [
                  sym("progn"),
                  [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("ep")], 16n, 1n],
                  [sym("call-void"), "rt_spin_unlock", sym("sb")],
                  [sym("ret"), -1000n, sym("deadline")]
                ]
              ]
            ]
          ],
          [
            sym("if"),
            [
              sym("and"),
              [sym("!="), sym("a"), 0n],
              [
                sym("!="),
                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("a")], 40n],
                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("a")], 48n]
              ]
            ],
            [
              sym("let"),
              [
                [
                  sym("n"),
                  sym("i64"),
                  [sym("call"), "rt_acr_udp_pop", sym("a"), sym("mvec"), sym("cnt"), sym("maxb")]
                ]
              ],
              [sym("call-void"), "rt_spin_unlock", sym("sb")],
              [sym("ret"), sym("n"), sym("deadline")]
            ]
          ],
          [
            sym("if"),
            [
              sym("or"),
              [sym("=="), sym("a"), 0n],
              [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("a")], 24n], 0n]
            ],
            [
              sym("let"),
              [
                [
                  sym("f"),
                  sym("i64"),
                  [
                    sym("if"),
                    [sym("=="), sym("a"), 0n],
                    0n,
                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("a")], 32n]
                  ]
                ]
              ],
              [
                sym("if"),
                [sym("!="), [sym("and"), sym("f"), 8n], 0n],
                [
                  sym("progn"),
                  [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("ep")], 16n, 1n],
                  [sym("call-void"), "rt_spin_unlock", sym("sb")],
                  [sym("ret"), -1000n, sym("deadline")]
                ]
              ],
              [
                sym("if"),
                [sym("or"), [sym("=="), sym("tmo"), 0n], [sym("!="), [sym("and"), sym("f"), 16n], 0n]],
                [
                  sym("let"),
                  [
                    [
                      sym("n"),
                      sym("i64"),
                      [sym("call"), "rt_acr_sys_recvmmsg", sym("fd"), sym("mvec"), sym("cnt"), 64n, 0n]
                    ]
                  ],
                  [
                    sym("if"),
                    [sym("=="), sym("n"), -4n],
                    [sym("progn"), [sym("call-void"), "rt_spin_unlock", sym("sb")], [sym("continue")]]
                  ],
                  [
                    sym("if"),
                    [sym("or"), [sym("=="), sym("tmo"), 0n], [sym("!="), sym("n"), -11n]],
                    [
                      sym("progn"),
                      [sym("call-void"), "rt_spin_unlock", sym("sb")],
                      [
                        sym("ret"),
                        [sym("if"), [sym("or"), [sym(">"), sym("n"), 0n], [sym("=="), sym("n"), -11n]], sym("n"), -1000n],
                        sym("deadline")
                      ]
                    ]
                  ]
                ]
              ]
            ]
          ],
          [
            sym("if"),
            [sym("=="), sym("tmo"), 0n],
            [
              sym("progn"),
              [sym("call-void"), "rt_spin_unlock", sym("sb")],
              [
                sym("if"),
                [
                  sym("or"),
                  [sym("!="), sym("polled"), 0n],
                  [sym("=="), [sym("call"), "rt_acr_uring_local_p", sym("sb")], 0n]
                ],
                [sym("ret"), -11n, sym("deadline")]
              ],
              [sym("set!"), sym("polled"), 1n],
              [
                sym("call-void"),
                "rt_acr_reactor_poll_shard",
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 122896n]], 0n],
                0n,
                0n,
                0n,
                0n
              ],
              [sym("continue")]
            ]
          ],
          [
            sym("if"),
            [sym("=="), [sym("call"), "rt_acr_udp_arm", sym("sb"), sym("r"), sym("a"), sym("fd")], 0n],
            [
              sym("progn"),
              [sym("call-void"), "rt_spin_unlock", sym("sb")],
              [sym("ret"), -1000n, sym("deadline")]
            ]
          ],
          [
            sym("let"),
            [[sym("dl"), sym("i64"), 0n]],
            [
              sym("if"),
              [sym(">"), sym("tmo"), 0n],
              [
                sym("let-mv"),
                [[sym("d2"), sym("i64")], [sym("w2"), sym("i64")]],
                [sym("call"), "rt_acr_net_wait_dl", sym("deadline"), sym("tmo")],
                [sym("set!"), sym("deadline"), sym("d2")],
                [sym("set!"), sym("dl"), sym("w2")]
              ]
            ],
            [
              sym("if"),
              [sym("<"), sym("dl"), 0n],
              [
                sym("progn"),
                [sym("call-void"), "rt_acr_udp_wait_cancelled", sym("sb"), sym("fd")],
                [sym("call-void"), "rt_spin_unlock", sym("sb")],
                [sym("ret"), -11n, sym("deadline")]
              ]
            ],
            [sym("call-void"), "rt_acr_upb_fill", sym("w"), sym("fd"), sym("th"), 27n, 0n, sym("dl")],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 112n, 8n],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 168n, sym("maxb")],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 184n, sym("mvec")],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 192n, sym("cnt")],
            [
              sym("let*"),
              [
                [sym("rc"), sym("i64"), [sym("call"), "rt_acr_upb_park", sym("sb"), sym("w"), 0n]],
                [sym("filled"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 176n]]
              ],
              [sym("if"), [sym(">"), sym("filled"), 0n], [sym("ret"), sym("filled"), sym("deadline")]],
              [
                sym("if"),
                [sym("and"), [sym("<="), sym("rc"), 0n], [sym("!="), sym("rc"), -1000n]],
                [sym("ret"), sym("rc"), sym("deadline")]
              ]
            ]
          ]
        ]
      ],
      [sym("ret"), -11n, sym("deadline")]
    ]
  ]], [
    sym("routine"),
    "rt_acr_udp_spill_take",
    [
      [sym("th"), sym("i64")],
      [sym("ep"), sym("i64")],
      [sym("mvec"), sym("i64")],
      [sym("cnt"), sym("i64")],
      [sym("maxb"), sym("i64")]
    ],
    sym("->"),
    [sym("i64")],
    [sym("attrs"), sym("noguard")],
    [
      sym("if"),
      [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("ep")], 32n], 0n],
      [sym("ret"), -1000n]
    ],
    [
      sym("let*"),
      [
        [sym("lk"), sym("i64"), [sym("call"), "rt_acr_tcp_fd_lock_ptr", sym("th")]],
        [sym("n"), sym("i64"), 0n]
      ],
      [sym("call-void"), "rt_spin_lock", sym("lk")],
      [
        sym("let"),
        [[sym("a"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ep")], 32n]]],
        [
          sym("if"),
          [sym("!="), sym("a"), 0n],
          [
            sym("set!"),
            sym("n"),
            [sym("call"), "rt_acr_udp_pop", sym("a"), sym("mvec"), sym("cnt"), sym("maxb")]
          ]
        ]
      ],
      [sym("call-void"), "rt_spin_unlock", sym("lk")],
      [sym("ret"), [sym("if"), [sym("=="), sym("n"), 0n], -1000n, sym("n")]]
    ]
  ], [
    sym("routine"),
    "rt_acr_udp_arm",
    [[sym("sb"), sym("i64")], [sym("r"), sym("i64")], [sym("a"), sym("i64")], [sym("fd"), sym("i64")]],
    sym("->"),
    [sym("i64")],
    [sym("attrs"), sym("noguard")],
    [
      sym("if"),
      [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("a")], 24n], 0n],
      [sym("ret"), 1n]
    ],
    [
      sym("let"),
      [[sym("id"), sym("i64"), [sym("call"), "rt_acr_upb_token_locked", sym("r"), sym("fd"), 1n]]],
      [sym("if"), [sym("=="), sym("id"), 0n], [sym("ret"), 0n]],
      [
        sym("if"),
        [sym("=="), [sym("call"), "rt_acr_uring_enqueue_locked", sym("r"), sym("id"), 0n], 0n],
        [sym("ret"), 0n]
      ],
      [sym("store"), sym("i64"), [sym("i64->ptr"), sym("a")], 24n, sym("id")],
      [
        sym("if"),
        [sym("=="), [sym("call"), "rt_acr_uring_local_p", sym("sb")], 0n],
        [sym("call-void"), "rt_acr_uring_kick", sym("sb")]
      ],
      [sym("ret"), 1n]
    ]
  ], [
    sym("routine"),
    "rt_acr_udp_mshot_one",
    [
      [sym("th"), sym("i64")],
      [sym("fd"), sym("i64")],
      [sym("buf"), sym("i64")],
      [sym("sa"), sym("i64")],
      [sym("maxb"), sym("i64")],
      [sym("tmo"), sym("i64")]
    ],
    sym("->"),
    [sym("i64"), sym("i64")],
    [sym("attrs"), sym("noguard")],
    [
      sym("let"),
      [
        [sym("m"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 64n]]],
        [sym("iov"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 16n]]]
      ],
      [sym("memset"), [sym("i64->ptr"), sym("m")], 0n, 64n],
      [sym("store"), sym("i64"), [sym("i64->ptr"), sym("m")], 0n, sym("sa")],
      [sym("store"), sym("i32"), [sym("i64->ptr"), sym("m")], 8n, [sym("trunc"), sym("i32"), 32n]],
      [sym("store"), sym("i64"), [sym("i64->ptr"), sym("m")], 16n, sym("iov")],
      [sym("store"), sym("i64"), [sym("i64->ptr"), sym("m")], 24n, 1n],
      [sym("store"), sym("i64"), [sym("i64->ptr"), sym("iov")], 0n, sym("buf")],
      [sym("store"), sym("i64"), [sym("i64->ptr"), sym("iov")], 8n, sym("maxb")],
      [
        sym("let-mv"),
        [[sym("rc"), sym("i64")], [sym("dl"), sym("i64")]],
        [sym("call"), "rt_acr_udp_mshot_recv", sym("th"), sym("fd"), sym("m"), 1n, sym("maxb"), sym("tmo")],
        [
          sym("ret"),
          [
            sym("if"),
            [sym(">"), sym("rc"), 0n],
            [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("m")], 56n]],
            [sym("if"), [sym("=="), sym("rc"), 0n], -11n, sym("rc")]
          ],
          sym("dl")
        ]
      ]
    ]
  ]];
}

/** Emit UDP send, receive and close. */
// local
function xaAcrReactorV6UdpIoRoutines(): unknown {
  return [
    [
      sym("routine"),
      "rt_acr_udp_send_to",
      [
        [sym("fd_val"), sym("val")],
        [sym("host_str"), sym("val")],
        [sym("port_val"), sym("val")],
        [sym("data_str"), sym("val")],
        [sym("timeout_ms_val"), sym("val")]
      ],
      sym("->"),
      [sym("val")],
      [sym("call-void"), "rt_w1s_chk_cap", 8n],
      [
        sym("let"),
        [
          [sym("fw"), sym("i64"), [sym("val->i64"), sym("fd_val")]],
          [sym("hw"), sym("i64"), [sym("val->i64"), sym("host_str")]],
          [sym("pw"), sym("i64"), [sym("val->i64"), sym("port_val")]],
          [sym("dw"), sym("i64"), [sym("val->i64"), sym("data_str")]],
          [sym("tw"), sym("i64"), [sym("val->i64"), sym("timeout_ms_val")]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("fw"), 7n], 0n],
            [sym("!="), [sym("and"), sym("pw"), 7n], 0n],
            [sym("!="), [sym("and"), sym("tw"), 7n], 0n]
          ],
          [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [null]]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("hw"), 7n], 2n],
            [sym("!="), [sym("and"), sym("dw"), 7n], 2n]
          ],
          [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [null]]]
        ],
        [
          sym("let*"),
          [
            [sym("ho"), sym("i64"), [sym("-"), sym("hw"), 2n]],
            [sym("hlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ho")], 8n]],
            [sym("port"), sym("i64"), [sym("sar"), sym("pw"), 3n]],
            [sym("tmo_ms"), sym("i64"), [sym("sar"), sym("tw"), 3n]]
          ],
          [
            sym("if"),
            [sym("or"), [sym("<"), sym("port"), 1n], [sym(">"), sym("port"), 65535n]],
            [sym("ret"), [null]]
          ],
          [
            sym("let"),
            [[sym("sa_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 32n]]], [sym("salen"), sym("i64"), 0n]],
            [sym("memset"), [sym("i64->ptr"), sym("sa_i")], 0n, 28n],
            [
              sym("let"),
              [
                [
                  sym("ip4"),
                  sym("i64"),
                  [sym("call"), "rt_w2p_parse_ipv4", [sym("+"), sym("ho"), 16n], sym("hlen")]
                ]
              ],
              [
                sym("if"),
                [sym(">="), sym("ip4"), 0n],
                [
                  sym("progn"),
                  [sym("set!"), sym("salen"), 16n],
                  [sym("store"), sym("i16"), [sym("i64->ptr"), sym("sa_i")], 0n, [sym("trunc"), sym("i16"), 2n]],
                  [
                    sym("store"),
                    sym("i8"),
                    [sym("i64->ptr"), sym("sa_i")],
                    2n,
                    [sym("trunc"), sym("i8"), [sym("and"), [sym("shr"), sym("port"), 8n], 255n]]
                  ],
                  [
                    sym("store"),
                    sym("i8"),
                    [sym("i64->ptr"), sym("sa_i")],
                    3n,
                    [sym("trunc"), sym("i8"), [sym("and"), sym("port"), 255n]]
                  ],
                  [
                    sym("store"),
                    sym("i32"),
                    [sym("i64->ptr"), sym("sa_i")],
                    4n,
                    [sym("trunc"), sym("i32"), sym("ip4")]
                  ]
                ],
                [
                  sym("if"),
                  [
                    sym("!="),
                    [
                      sym("call"),
                      "rt_acr_parse_ipv6",
                      [sym("+"), sym("ho"), 16n],
                      sym("hlen"),
                      [sym("+"), sym("sa_i"), 8n]
                    ],
                    0n
                  ],
                  [
                    sym("progn"),
                    [sym("set!"), sym("salen"), 28n],
                    [sym("store"), sym("i16"), [sym("i64->ptr"), sym("sa_i")], 0n, [sym("trunc"), sym("i16"), 10n]],
                    [
                      sym("store"),
                      sym("i8"),
                      [sym("i64->ptr"), sym("sa_i")],
                      2n,
                      [sym("trunc"), sym("i8"), [sym("and"), [sym("shr"), sym("port"), 8n], 255n]]
                    ],
                    [
                      sym("store"),
                      sym("i8"),
                      [sym("i64->ptr"), sym("sa_i")],
                      3n,
                      [sym("trunc"), sym("i8"), [sym("and"), sym("port"), 255n]]
                    ]
                  ],
                  [sym("ret"), [null]]
                ]
              ]
            ],
            [
              sym("let*"),
              [
                [sym("th"), sym("i64"), [sym("sar"), sym("fw"), 3n]],
                [sym("fd"), sym("i64"), [sym("call"), "rt_acr_tcp_fd_get", sym("th")]],
                [sym("deadline"), sym("i64"), -1n],
                [sym("rc"), sym("i64"), -1n]
              ],
              [sym("if"), [sym("<"), sym("fd"), 0n], [sym("ret"), [null]]],
              [
                sym("while"),
                [sym("=="), 1n, 1n],
                [
                  sym("let*"),
                  [
                    [sym("doff"), sym("i64"), [sym("-"), [sym("val->i64"), sym("data_str")], 2n]],
                    [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("doff")], 8n]]
                  ],
                  [
                    sym("set!"),
                    sym("rc"),
                    [
                      sym("sys"),
                      sym("sendto"),
                      sym("fd"),
                      [sym("+"), sym("doff"), 16n],
                      sym("slen"),
                      16448n,
                      sym("sa_i"),
                      sym("salen")
                    ]
                  ]
                ],
                [sym("if"), [sym("=="), sym("rc"), -4n], [sym("continue")]],
                [sym("if"), [sym("!="), sym("rc"), -11n], [sym("break")]],
                [sym("if"), [sym("=="), sym("tmo_ms"), 0n], [sym("break")]],
                [
                  sym("let"),
                  [[sym("wdl"), sym("i64"), -1n]],
                  [
                    sym("if"),
                    [sym(">"), sym("tmo_ms"), 0n],
                    [
                      sym("let-mv"),
                      [[sym("d2"), sym("i64")], [sym("w2"), sym("i64")]],
                      [sym("call"), "rt_acr_net_wait_dl", sym("deadline"), sym("tmo_ms")],
                      [sym("set!"), sym("deadline"), sym("d2")],
                      [sym("set!"), sym("wdl"), sym("w2")]
                    ]
                  ],
                  [sym("if"), [sym("and"), [sym(">"), sym("tmo_ms"), 0n], [sym("<"), sym("wdl"), 0n]], [sym("break")]],
                  [
                    sym("if"),
                    [
                      sym("<="),
                      [sym("call"), "rt_acr_reactor_wait_fd_dl", sym("fd"), 4n, sym("wdl"), [sym("+"), sym("th"), 1n]],
                      0n
                    ],
                    [sym("break")]
                  ]
                ]
              ],
              [sym("call-void"), "rt_acr_tcp_fd_put", sym("th")],
              [
                sym("ret"),
                [sym("if"), [sym("<"), sym("rc"), 0n], [null], [sym("fix-word"), [sym("shl"), sym("rc"), 3n]]]
              ]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_udp_recv_from",
      [
        [sym("fd_val"), sym("val")],
        [sym("max_bytes_val"), sym("val")],
        [sym("timeout_ms_val"), sym("val")]
      ],
      sym("->"),
      [sym("val")],
      [sym("call-void"), "rt_w1s_chk_cap", 8n],
      [
        sym("let"),
        [
          [sym("fw"), sym("i64"), [sym("val->i64"), sym("fd_val")]],
          [sym("mw"), sym("i64"), [sym("val->i64"), sym("max_bytes_val")]],
          [sym("tw"), sym("i64"), [sym("val->i64"), sym("timeout_ms_val")]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("fw"), 7n], 0n],
            [sym("!="), [sym("and"), sym("mw"), 7n], 0n],
            [sym("!="), [sym("and"), sym("tw"), 7n], 0n]
          ],
          [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [null]]]
        ],
        [
          sym("let"),
          [
            [sym("max_b"), sym("i64"), [sym("sar"), sym("mw"), 3n]],
            [sym("tmo_ms"), sym("i64"), [sym("sar"), sym("tw"), 3n]]
          ],
          [
            sym("if"),
            [sym("or"), [sym("<"), sym("max_b"), 0n], [sym(">"), sym("max_b"), 16777216n]],
            [sym("ret"), [null]]
          ],
          [
            sym("let*"),
            [
              [sym("th"), sym("i64"), [sym("sar"), sym("fw"), 3n]],
              [sym("fd"), sym("i64"), [sym("call"), "rt_acr_tcp_fd_get", sym("th")]]
            ],
            [sym("if"), [sym("<"), sym("fd"), 0n], [sym("ret"), [null]]],
            [
              sym("let"),
              [
                [sym("sbuf"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 4096n]]],
                [sym("sa_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 128n]]],
                [sym("alen_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8n]]],
                [sym("buf"), sym("i64"), 0n],
                [sym("mcap"), sym("i64"), 0n],
                [sym("deadline"), sym("i64"), -1n],
                [sym("rc"), sym("i64"), -1n]
              ],
              [sym("memset"), [sym("i64->ptr"), sym("sa_i")], 0n, 128n],
              [
                sym("if"),
                [sym("<="), sym("max_b"), 4096n],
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
                sym("let-mv"),
                [[sym("nr"), sym("i64")], [sym("dl"), sym("i64")]],
                [
                  sym("call"),
                  "rt_acr_udp_mshot_one",
                  sym("th"),
                  sym("fd"),
                  sym("buf"),
                  sym("sa_i"),
                  sym("max_b"),
                  sym("tmo_ms")
                ],
                [sym("set!"), sym("rc"), sym("nr")],
                [sym("set!"), sym("deadline"), sym("dl")]
              ],
              [
                sym("while"),
                [sym("=="), sym("rc"), -1000n],
                [sym("memset"), [sym("i64->ptr"), sym("sa_i")], 0n, 128n],
                [sym("store"), sym("i32"), [sym("i64->ptr"), sym("alen_i")], 0n, [sym("trunc"), sym("i32"), 128n]],
                [
                  sym("set!"),
                  sym("rc"),
                  [sym("sys"), sym("recvfrom"), sym("fd"), sym("buf"), sym("max_b"), 64n, sym("sa_i"), sym("alen_i")]
                ],
                [
                  sym("if"),
                  [sym("=="), sym("rc"), -4n],
                  [sym("progn"), [sym("set!"), sym("rc"), -1000n], [sym("continue")]]
                ],
                [sym("if"), [sym("!="), sym("rc"), -11n], [sym("break")]],
                [sym("if"), [sym("=="), sym("tmo_ms"), 0n], [sym("break")]],
                [
                  sym("let"),
                  [[sym("wdl"), sym("i64"), -1n]],
                  [
                    sym("if"),
                    [sym(">"), sym("tmo_ms"), 0n],
                    [
                      sym("let-mv"),
                      [[sym("d2"), sym("i64")], [sym("w2"), sym("i64")]],
                      [sym("call"), "rt_acr_net_wait_dl", sym("deadline"), sym("tmo_ms")],
                      [sym("set!"), sym("deadline"), sym("d2")],
                      [sym("set!"), sym("wdl"), sym("w2")]
                    ]
                  ],
                  [sym("if"), [sym("and"), [sym(">"), sym("tmo_ms"), 0n], [sym("<"), sym("wdl"), 0n]], [sym("break")]],
                  [
                    sym("if"),
                    [
                      sym("<="),
                      [sym("call"), "rt_acr_reactor_wait_fd_dl", sym("fd"), 1n, sym("wdl"), [sym("+"), sym("th"), 1n]],
                      0n
                    ],
                    [sym("break")]
                  ]
                ],
                [sym("set!"), sym("rc"), -1000n]
              ],
              [sym("call-void"), "rt_acr_tcp_fd_put", sym("th")],
              [
                sym("if"),
                [sym("<"), sym("rc"), 0n],
                [
                  sym("progn"),
                  [sym("if"), [sym(">"), sym("mcap"), 0n], [sym("sys-void"), sym("munmap"), sym("buf"), sym("mcap")]],
                  [sym("ret"), [null]]
                ]
              ],
              [
                sym("let"),
                [
                  [
                    sym("payload"),
                    sym("val"),
                    [
                      sym("if"),
                      [sym("=="), sym("rc"), 0n],
                      [sym("data"), "acr_d_reactor_empty"],
                      [sym("call"), "rt_w1s_str_from_buf", sym("buf"), sym("rc")]
                    ]
                  ]
                ],
                [sym("if"), [sym(">"), sym("mcap"), 0n], [sym("sys-void"), sym("munmap"), sym("buf"), sym("mcap")]],
                [
                  sym("let*"),
                  [
                    [
                      sym("fam"),
                      sym("i64"),
                      [
                        sym("and"),
                        [sym("zext"), sym("i64"), [sym("load"), sym("i16"), [sym("i64->ptr"), sym("sa_i")], 0n]],
                        65535n
                      ]
                    ],
                    [
                      sym("phi"),
                      sym("i64"),
                      [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("sa_i")], 2n]]
                    ],
                    [
                      sym("plo"),
                      sym("i64"),
                      [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("sa_i")], 3n]]
                    ],
                    [sym("pport"), sym("i64"), [sym("or"), [sym("shl"), sym("phi"), 8n], sym("plo")]],
                    [
                      sym("peer_ip"),
                      sym("val"),
                      [
                        sym("if"),
                        [sym("=="), sym("fam"), 2n],
                        [sym("call"), "rt_acr_fmt_ipv4", [sym("+"), sym("sa_i"), 4n]],
                        [
                          sym("if"),
                          [sym("=="), sym("fam"), 10n],
                          [sym("call"), "rt_acr_fmt_ipv6", [sym("+"), sym("sa_i"), 8n]],
                          [sym("data"), "acr_d_reactor_empty"]
                        ]
                      ]
                    ],
                    [
                      sym("l2"),
                      sym("val"),
                      [sym("call"), "rt_b_cons", [sym("fix-word"), [sym("shl"), sym("pport"), 3n]], [null]]
                    ],
                    [sym("l1"), sym("val"), [sym("call"), "rt_b_cons", sym("peer_ip"), sym("l2")]]
                  ],
                  [sym("tailcall"), "rt_b_cons", sym("payload"), sym("l1")]
                ]
              ]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_udp_close",
      [[sym("fd_val"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("tailcall"), "rt_acr_tcp_close", sym("fd_val")]
    ]
  ];
}

/** Emit batched UDP receive routine using Linux recvmmsg(2) with non-blocking recvfrom fallback. */
// local
function xaAcrReactorV6UdpRecvBatchRoutine(): unknown {
  return [[sym("routine"), "rt_acr_udp_recv_batch", [
    [sym("fd_val"), sym("val")],
    [sym("max_bytes_val"), sym("val")],
    [sym("max_count_val"), sym("val")],
    [sym("timeout_ms_val"), sym("val")]
  ], sym("->"), [sym("val")], [sym("call-void"), "rt_w1s_chk_cap", 8n], [sym("let"), [
    [sym("fw"), sym("i64"), [sym("val->i64"), sym("fd_val")]],
    [sym("mw"), sym("i64"), [sym("val->i64"), sym("max_bytes_val")]],
    [sym("cw"), sym("i64"), [sym("val->i64"), sym("max_count_val")]],
    [sym("tw"), sym("i64"), [sym("val->i64"), sym("timeout_ms_val")]]
  ], [
    sym("if"),
    [
      sym("or"),
      [sym("!="), [sym("and"), sym("fw"), 7n], 0n],
      [sym("!="), [sym("and"), sym("mw"), 7n], 0n],
      [sym("!="), [sym("and"), sym("cw"), 7n], 0n],
      [sym("!="), [sym("and"), sym("tw"), 7n], 0n]
    ],
    [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [null]]]
  ], [sym("let"), [
    [sym("max_b"), sym("i64"), [sym("sar"), sym("mw"), 3n]],
    [sym("cnt"), sym("i64"), [sym("sar"), sym("cw"), 3n]],
    [sym("tmo_ms"), sym("i64"), [sym("sar"), sym("tw"), 3n]]
  ], [
    sym("if"),
    [
      sym("or"),
      [sym("<"), sym("max_b"), 0n],
      [sym(">"), sym("max_b"), 65536n],
      [sym("<="), sym("cnt"), 0n]
    ],
    [sym("ret"), [null]]
  ], [sym("if"), [sym(">"), sym("cnt"), 64n], [sym("set!"), sym("cnt"), 64n]], [sym("let*"), [
    [sym("th"), sym("i64"), [sym("sar"), sym("fw"), 3n]],
    [sym("fd"), sym("i64"), [sym("call"), "rt_acr_tcp_fd_get", sym("th")]]
  ], [sym("if"), [sym("<"), sym("fd"), 0n], [sym("ret"), [null]]], [sym("let*"), [
    [sym("stride"), sym("i64"), [sym("and"), [sym("+"), sym("max_b"), 7n], -8n]],
    [sym("mvec_sz"), sym("i64"), [sym("shl"), sym("cnt"), 6n]],
    [sym("iov_sz"), sym("i64"), [sym("shl"), sym("cnt"), 4n]],
    [sym("sa_sz"), sym("i64"), [sym("shl"), sym("cnt"), 5n]],
    [
      sym("tot"),
      sym("i64"),
      [
        sym("+"),
        [sym("+"), [sym("+"), sym("mvec_sz"), sym("iov_sz")], sym("sa_sz")],
        [sym("*"), sym("cnt"), [sym("if"), [sym(">"), sym("stride"), 0n], sym("stride"), 8n]]
      ]
    ],
    [
      sym("cap"),
      sym("i64"),
      [
        sym("if"),
        [sym("<="), sym("tot"), 69632n],
        69632n,
        [sym("and"), [sym("+"), sym("tot"), 4095n], -4096n]
      ]
    ],
    [sym("slab"), sym("i64"), 0n]
  ], [
    sym("if"),
    [sym("=="), sym("cap"), 69632n],
    [
      sym("let"),
      [[sym("cbase"), sym("i64"), [sym("sym-addr"), "acr_udp_batch_cache"]], [sym("s"), sym("i64"), 0n]],
      [
        sym("while"),
        [sym("and"), [sym("<"), sym("s"), 4n], [sym("=="), sym("slab"), 0n]],
        [
          sym("let"),
          [
            [
              sym("p"),
              sym("i64"),
              [
                sym("xchg"),
                sym("i64"),
                [sym("i64->ptr"), [sym("+"), sym("cbase"), [sym("shl"), sym("s"), 3n]]],
                0n,
                0n
              ]
            ]
          ],
          [sym("if"), [sym("!="), sym("p"), 0n], [sym("set!"), sym("slab"), sym("p")]]
        ],
        [sym("set!"), sym("s"), [sym("+"), sym("s"), 1n]]
      ]
    ]
  ], [
    sym("if"),
    [sym("=="), sym("slab"), 0n],
    [sym("set!"), sym("slab"), [sym("sys"), sym("mmap"), 0n, sym("cap"), 3n, 34n, -1n, 0n]]
  ], [
    sym("if"),
    [sym("or"), [sym("<="), sym("slab"), 0n], [sym("u>"), sym("slab"), -4096n]],
    [sym("progn"), [sym("call-void"), "rt_acr_tcp_fd_put", sym("th")], [sym("ret"), [null]]]
  ], [
    sym("let"),
    [
      [sym("mvec"), sym("i64"), sym("slab")],
      [sym("iovs"), sym("i64"), [sym("+"), sym("slab"), sym("mvec_sz")]],
      [sym("sas"), sym("i64"), [sym("+"), [sym("+"), sym("slab"), sym("mvec_sz")], sym("iov_sz")]],
      [
        sym("bufs"),
        sym("i64"),
        [sym("+"), [sym("+"), [sym("+"), sym("slab"), sym("mvec_sz")], sym("iov_sz")], sym("sa_sz")]
      ],
      [sym("bstride"), sym("i64"), [sym("if"), [sym(">"), sym("stride"), 0n], sym("stride"), 8n]],
      [sym("alen_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8n]]],
      [sym("deadline"), sym("i64"), -1n],
      [sym("rc"), sym("i64"), -1n],
      [sym("i"), sym("i64"), 0n],
      [sym("try_mshot"), sym("i64"), 1n]
    ],
    [
      sym("while"),
      [sym("=="), 1n, 1n],
      [sym("memset"), [sym("i64->ptr"), sym("mvec")], 0n, sym("mvec_sz")],
      [sym("memset"), [sym("i64->ptr"), sym("sas")], 0n, sym("sa_sz")],
      [sym("set!"), sym("i"), 0n],
      [
        sym("while"),
        [sym("<"), sym("i"), sym("cnt")],
        [
          sym("let"),
          [
            [sym("mp"), sym("i64"), [sym("+"), sym("mvec"), [sym("shl"), sym("i"), 6n]]],
            [sym("ip"), sym("i64"), [sym("+"), sym("iovs"), [sym("shl"), sym("i"), 4n]]]
          ],
          [
            sym("store"),
            sym("i64"),
            [sym("i64->ptr"), sym("ip")],
            0n,
            [sym("+"), sym("bufs"), [sym("*"), sym("i"), sym("bstride")]]
          ],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ip")], 8n, sym("max_b")],
          [
            sym("store"),
            sym("i64"),
            [sym("i64->ptr"), sym("mp")],
            0n,
            [sym("+"), sym("sas"), [sym("shl"), sym("i"), 5n]]
          ],
          [sym("store"), sym("i32"), [sym("i64->ptr"), sym("mp")], 8n, [sym("trunc"), sym("i32"), 32n]],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("mp")], 16n, sym("ip")],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("mp")], 24n, 1n]
        ],
        [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
      ],
      [
        sym("if"),
        [sym("!="), sym("try_mshot"), 0n],
        [
          sym("progn"),
          [sym("set!"), sym("try_mshot"), 0n],
          [
            sym("let-mv"),
            [[sym("nr"), sym("i64")], [sym("dl"), sym("i64")]],
            [
              sym("call"),
              "rt_acr_udp_mshot_recv",
              sym("th"),
              sym("fd"),
              sym("mvec"),
              sym("cnt"),
              sym("max_b"),
              sym("tmo_ms")
            ],
            [sym("set!"), sym("rc"), sym("nr")],
            [sym("set!"), sym("deadline"), sym("dl")]
          ],
          [sym("if"), [sym("!="), sym("rc"), -1000n], [sym("break")]]
        ]
      ],
      [
        sym("set!"),
        sym("rc"),
        [sym("call"), "rt_acr_sys_recvmmsg", sym("fd"), sym("mvec"), sym("cnt"), 64n, 0n]
      ],
      [
        sym("if"),
        [sym("=="), sym("rc"), -38n],
        [
          sym("let"),
          [[sym("k"), sym("i64"), 0n]],
          [sym("set!"), sym("rc"), 0n],
          [
            sym("while"),
            [sym("<"), sym("k"), sym("cnt")],
            [sym("store"), sym("i32"), [sym("i64->ptr"), sym("alen_i")], 0n, [sym("trunc"), sym("i32"), 32n]],
            [
              sym("let"),
              [
                [
                  sym("r"),
                  sym("i64"),
                  [
                    sym("sys"),
                    sym("recvfrom"),
                    sym("fd"),
                    [sym("+"), sym("bufs"), [sym("*"), sym("k"), sym("bstride")]],
                    sym("max_b"),
                    64n,
                    [sym("+"), sym("sas"), [sym("shl"), sym("k"), 5n]],
                    sym("alen_i")
                  ]
                ]
              ],
              [sym("if"), [sym("=="), sym("r"), -4n], [sym("continue")]],
              [
                sym("if"),
                [sym("<"), sym("r"), 0n],
                [
                  sym("progn"),
                  [sym("if"), [sym("=="), sym("k"), 0n], [sym("set!"), sym("rc"), sym("r")]],
                  [sym("break")]
                ]
              ],
              [
                sym("store"),
                sym("i32"),
                [sym("i64->ptr"), [sym("+"), sym("mvec"), [sym("shl"), sym("k"), 6n]]],
                56n,
                [sym("trunc"), sym("i32"), sym("r")]
              ],
              [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]],
              [sym("set!"), sym("rc"), sym("k")]
            ]
          ]
        ]
      ],
      [sym("if"), [sym("=="), sym("rc"), -4n], [sym("continue")]],
      [sym("if"), [sym("!="), sym("rc"), -11n], [sym("break")]],
      [sym("if"), [sym("=="), sym("tmo_ms"), 0n], [sym("break")]],
      [
        sym("let"),
        [[sym("wdl"), sym("i64"), -1n]],
        [
          sym("if"),
          [sym(">"), sym("tmo_ms"), 0n],
          [
            sym("let-mv"),
            [[sym("d2"), sym("i64")], [sym("w2"), sym("i64")]],
            [sym("call"), "rt_acr_net_wait_dl", sym("deadline"), sym("tmo_ms")],
            [sym("set!"), sym("deadline"), sym("d2")],
            [sym("set!"), sym("wdl"), sym("w2")]
          ]
        ],
        [sym("if"), [sym("and"), [sym(">"), sym("tmo_ms"), 0n], [sym("<"), sym("wdl"), 0n]], [sym("break")]],
        [
          sym("if"),
          [
            sym("<="),
            [sym("call"), "rt_acr_reactor_wait_fd_dl", sym("fd"), 1n, sym("wdl"), [sym("+"), sym("th"), 1n]],
            0n
          ],
          [sym("break")]
        ]
      ]
    ],
    [sym("call-void"), "rt_acr_tcp_fd_put", sym("th")],
    [
      sym("if"),
      [sym("<="), sym("rc"), 0n],
      [
        sym("progn"),
        [
          sym("let"),
          [[sym("kept"), sym("i64"), 0n]],
          [
            sym("if"),
            [sym("=="), sym("cap"), 69632n],
            [
              sym("let"),
              [[sym("cbase"), sym("i64"), [sym("sym-addr"), "acr_udp_batch_cache"]], [sym("s"), sym("i64"), 0n]],
              [
                sym("while"),
                [sym("and"), [sym("<"), sym("s"), 4n], [sym("=="), sym("kept"), 0n]],
                [
                  sym("let-mv"),
                  [[sym("_o"), sym("i64")], [sym("ok"), sym("b1")]],
                  [
                    sym("cas"),
                    sym("i64"),
                    [sym("i64->ptr"), [sym("+"), sym("cbase"), [sym("shl"), sym("s"), 3n]]],
                    0n,
                    0n,
                    sym("slab")
                  ],
                  [sym("if"), sym("ok"), [sym("set!"), sym("kept"), 1n]]
                ],
                [sym("set!"), sym("s"), [sym("+"), sym("s"), 1n]]
              ]
            ]
          ],
          [sym("if"), [sym("=="), sym("kept"), 0n], [sym("sys-void"), sym("munmap"), sym("slab"), sym("cap")]]
        ],
        [sym("ret"), [null]]
      ]
    ],
    [
      sym("let"),
      [[sym("acc"), sym("val"), [null]], [sym("j"), sym("i64"), [sym("-"), sym("rc"), 1n]]],
      [
        sym("while"),
        [sym(">="), sym("j"), 0n],
        [
          sym("let*"),
          [
            [
              sym("n"),
              sym("i64"),
              [
                sym("zext"),
                sym("i64"),
                [
                  sym("load"),
                  sym("i32"),
                  [sym("i64->ptr"), [sym("+"), sym("mvec"), [sym("shl"), sym("j"), 6n]]],
                  56n
                ]
              ]
            ],
            [
              sym("payload"),
              sym("val"),
              [
                sym("if"),
                [sym("=="), sym("n"), 0n],
                [sym("data"), "acr_d_reactor_empty"],
                [
                  sym("call"),
                  "rt_w1s_str_from_buf",
                  [sym("+"), sym("bufs"), [sym("*"), sym("j"), sym("bstride")]],
                  sym("n")
                ]
              ]
            ],
            [sym("sa"), sym("i64"), [sym("+"), sym("sas"), [sym("shl"), sym("j"), 5n]]],
            [
              sym("fam"),
              sym("i64"),
              [
                sym("and"),
                [sym("zext"), sym("i64"), [sym("load"), sym("i16"), [sym("i64->ptr"), sym("sa")], 0n]],
                65535n
              ]
            ],
            [
              sym("pport"),
              sym("i64"),
              [
                sym("or"),
                [
                  sym("shl"),
                  [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("sa")], 2n]],
                  8n
                ],
                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("sa")], 3n]]
              ]
            ],
            [
              sym("peer_ip"),
              sym("val"),
              [
                sym("if"),
                [sym("=="), sym("fam"), 2n],
                [sym("call"), "rt_acr_fmt_ipv4", [sym("+"), sym("sa"), 4n]],
                [
                  sym("if"),
                  [sym("=="), sym("fam"), 10n],
                  [sym("call"), "rt_acr_fmt_ipv6", [sym("+"), sym("sa"), 8n]],
                  [sym("data"), "acr_d_reactor_empty"]
                ]
              ]
            ],
            [
              sym("l2"),
              sym("val"),
              [sym("call"), "rt_b_cons", [sym("fix-word"), [sym("shl"), sym("pport"), 3n]], [null]]
            ],
            [sym("l1"), sym("val"), [sym("call"), "rt_b_cons", sym("peer_ip"), sym("l2")]],
            [sym("item"), sym("val"), [sym("call"), "rt_b_cons", sym("payload"), sym("l1")]]
          ],
          [sym("set!"), sym("acc"), [sym("call"), "rt_b_cons", sym("item"), sym("acc")]]
        ],
        [sym("set!"), sym("j"), [sym("-"), sym("j"), 1n]]
      ],
      [
        sym("let"),
        [[sym("kept"), sym("i64"), 0n]],
        [
          sym("if"),
          [sym("=="), sym("cap"), 69632n],
          [
            sym("let"),
            [[sym("cbase"), sym("i64"), [sym("sym-addr"), "acr_udp_batch_cache"]], [sym("s"), sym("i64"), 0n]],
            [
              sym("while"),
              [sym("and"), [sym("<"), sym("s"), 4n], [sym("=="), sym("kept"), 0n]],
              [
                sym("let-mv"),
                [[sym("_o"), sym("i64")], [sym("ok"), sym("b1")]],
                [
                  sym("cas"),
                  sym("i64"),
                  [sym("i64->ptr"), [sym("+"), sym("cbase"), [sym("shl"), sym("s"), 3n]]],
                  0n,
                  0n,
                  sym("slab")
                ],
                [sym("if"), sym("ok"), [sym("set!"), sym("kept"), 1n]]
              ],
              [sym("set!"), sym("s"), [sym("+"), sym("s"), 1n]]
            ]
          ]
        ],
        [sym("if"), [sym("=="), sym("kept"), 0n], [sym("sys-void"), sym("munmap"), sym("slab"), sym("cap")]]
      ],
      [sym("ret"), sym("acc")]
    ]
  ]]]]]]];
}

/** Emit batched UDP send routine using Linux sendmmsg(2) with non-blocking sendto fallback. */
// local
function xaAcrReactorV6UdpSendBatchRoutine(): unknown {
  return [[sym("routine"), "rt_acr_udp_send_batch", [
    [sym("fd_val"), sym("val")],
    [sym("host_str"), sym("val")],
    [sym("port_val"), sym("val")],
    [sym("pkts_val"), sym("val")],
    [sym("timeout_ms_val"), sym("val")]
  ], sym("->"), [sym("val")], [sym("call-void"), "rt_w1s_chk_cap", 8n], [sym("let"), [
    [sym("fw"), sym("i64"), [sym("val->i64"), sym("fd_val")]],
    [sym("hw"), sym("i64"), [sym("val->i64"), sym("host_str")]],
    [sym("pw"), sym("i64"), [sym("val->i64"), sym("port_val")]],
    [sym("tw"), sym("i64"), [sym("val->i64"), sym("timeout_ms_val")]]
  ], [
    sym("if"),
    [
      sym("or"),
      [sym("!="), [sym("and"), sym("fw"), 7n], 0n],
      [sym("!="), [sym("and"), sym("pw"), 7n], 0n],
      [sym("!="), [sym("and"), sym("tw"), 7n], 0n]
    ],
    [
      sym("progn"),
      [sym("call-void"), "rt_err_not_num"],
      [sym("ret"), [sym("fix-word"), [sym("shl"), -1n, 3n]]]
    ]
  ], [
    sym("if"),
    [sym("!="), [sym("and"), sym("hw"), 7n], 2n],
    [
      sym("progn"),
      [sym("call-void"), "rt_err_not_str"],
      [sym("ret"), [sym("fix-word"), [sym("shl"), -1n, 3n]]]
    ]
  ], [sym("let*"), [
    [sym("ho"), sym("i64"), [sym("-"), sym("hw"), 2n]],
    [sym("hlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ho")], 8n]],
    [sym("port"), sym("i64"), [sym("sar"), sym("pw"), 3n]],
    [sym("tmo_ms"), sym("i64"), [sym("sar"), sym("tw"), 3n]]
  ], [
    sym("if"),
    [sym("or"), [sym("<"), sym("port"), 1n], [sym(">"), sym("port"), 65535n]],
    [sym("ret"), [sym("fix-word"), [sym("shl"), -1n, 3n]]]
  ], [
    sym("let"),
    [[sym("sa_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 32n]]], [sym("salen"), sym("i64"), 0n]],
    [sym("memset"), [sym("i64->ptr"), sym("sa_i")], 0n, 28n],
    [
      sym("let"),
      [
        [
          sym("ip4"),
          sym("i64"),
          [sym("call"), "rt_w2p_parse_ipv4", [sym("+"), sym("ho"), 16n], sym("hlen")]
        ]
      ],
      [
        sym("if"),
        [sym(">="), sym("ip4"), 0n],
        [
          sym("progn"),
          [sym("set!"), sym("salen"), 16n],
          [sym("store"), sym("i16"), [sym("i64->ptr"), sym("sa_i")], 0n, [sym("trunc"), sym("i16"), 2n]],
          [
            sym("store"),
            sym("i8"),
            [sym("i64->ptr"), sym("sa_i")],
            2n,
            [sym("trunc"), sym("i8"), [sym("and"), [sym("shr"), sym("port"), 8n], 255n]]
          ],
          [
            sym("store"),
            sym("i8"),
            [sym("i64->ptr"), sym("sa_i")],
            3n,
            [sym("trunc"), sym("i8"), [sym("and"), sym("port"), 255n]]
          ],
          [
            sym("store"),
            sym("i32"),
            [sym("i64->ptr"), sym("sa_i")],
            4n,
            [sym("trunc"), sym("i32"), sym("ip4")]
          ]
        ],
        [
          sym("if"),
          [
            sym("!="),
            [
              sym("call"),
              "rt_acr_parse_ipv6",
              [sym("+"), sym("ho"), 16n],
              sym("hlen"),
              [sym("+"), sym("sa_i"), 8n]
            ],
            0n
          ],
          [
            sym("progn"),
            [sym("set!"), sym("salen"), 28n],
            [sym("store"), sym("i16"), [sym("i64->ptr"), sym("sa_i")], 0n, [sym("trunc"), sym("i16"), 10n]],
            [
              sym("store"),
              sym("i8"),
              [sym("i64->ptr"), sym("sa_i")],
              2n,
              [sym("trunc"), sym("i8"), [sym("and"), [sym("shr"), sym("port"), 8n], 255n]]
            ],
            [
              sym("store"),
              sym("i8"),
              [sym("i64->ptr"), sym("sa_i")],
              3n,
              [sym("trunc"), sym("i8"), [sym("and"), sym("port"), 255n]]
            ]
          ],
          [sym("ret"), [sym("fix-word"), [sym("shl"), -1n, 3n]]]
        ]
      ]
    ],
    [
      sym("let*"),
      [
        [sym("th"), sym("i64"), [sym("sar"), sym("fw"), 3n]],
        [sym("fd"), sym("i64"), [sym("call"), "rt_acr_tcp_fd_get", sym("th")]]
      ],
      [sym("if"), [sym("<"), sym("fd"), 0n], [sym("ret"), [sym("fix-word"), [sym("shl"), -1n, 3n]]]],
      [
        sym("let"),
        [
          [sym("mvec"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 2048n]]],
          [sym("iovs"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 512n]]],
          [sym("cur"), sym("val"), sym("pkts_val")],
          [sym("total"), sym("i64"), 0n],
          [sym("deadline"), sym("i64"), -1n]
        ],
        [
          sym("while"),
          [sym("=="), [sym("and"), [sym("val->i64"), sym("cur")], 7n], 1n],
          [
            sym("let"),
            [[sym("scan"), sym("val"), sym("cur")], [sym("cnt"), sym("i64"), 0n]],
            [sym("memset"), [sym("i64->ptr"), sym("mvec")], 0n, 2048n],
            [
              sym("while"),
              [
                sym("and"),
                [sym("<"), sym("cnt"), 32n],
                [sym("=="), [sym("and"), [sym("val->i64"), sym("scan")], 7n], 1n]
              ],
              [
                sym("let*"),
                [
                  [sym("cell"), sym("i64"), [sym("-"), [sym("val->i64"), sym("scan")], 1n]],
                  [sym("hd"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("cell")], 8n]],
                  [sym("hw2"), sym("i64"), [sym("val->i64"), sym("hd")]]
                ],
                [sym("if"), [sym("!="), [sym("and"), sym("hw2"), 7n], 2n], [sym("break")]],
                [
                  sym("let"),
                  [
                    [sym("doff"), sym("i64"), [sym("-"), sym("hw2"), 2n]],
                    [sym("mp"), sym("i64"), [sym("+"), sym("mvec"), [sym("shl"), sym("cnt"), 6n]]],
                    [sym("ip"), sym("i64"), [sym("+"), sym("iovs"), [sym("shl"), sym("cnt"), 4n]]]
                  ],
                  [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ip")], 0n, [sym("+"), sym("doff"), 16n]],
                  [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), sym("ip")],
                    8n,
                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("doff")], 8n]
                  ],
                  [sym("store"), sym("i64"), [sym("i64->ptr"), sym("mp")], 0n, sym("sa_i")],
                  [
                    sym("store"),
                    sym("i32"),
                    [sym("i64->ptr"), sym("mp")],
                    8n,
                    [sym("trunc"), sym("i32"), sym("salen")]
                  ],
                  [sym("store"), sym("i64"), [sym("i64->ptr"), sym("mp")], 16n, sym("ip")],
                  [sym("store"), sym("i64"), [sym("i64->ptr"), sym("mp")], 24n, 1n]
                ],
                [sym("set!"), sym("scan"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("cell")], 16n]],
                [sym("set!"), sym("cnt"), [sym("+"), sym("cnt"), 1n]]
              ]
            ],
            [sym("if"), [sym("=="), sym("cnt"), 0n], [sym("break")]],
            [
              sym("let"),
              [
                [
                  sym("rc"),
                  sym("i64"),
                  [sym("call"), "rt_acr_sys_sendmmsg", sym("fd"), sym("mvec"), sym("cnt"), 16448n]
                ]
              ],
              [
                sym("if"),
                [sym("=="), sym("rc"), -38n],
                [
                  sym("let"),
                  [[sym("k"), sym("i64"), 0n]],
                  [sym("set!"), sym("rc"), 0n],
                  [
                    sym("while"),
                    [sym("<"), sym("k"), sym("cnt")],
                    [
                      sym("let*"),
                      [
                        [sym("ip"), sym("i64"), [sym("+"), sym("iovs"), [sym("shl"), sym("k"), 4n]]],
                        [
                          sym("r"),
                          sym("i64"),
                          [sym("sys"), sym("sendto"), sym("fd"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ip")], 0n], [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ip")], 8n], 16448n, sym("sa_i"), sym("salen")]
                        ]
                      ],
                      [sym("if"), [sym("=="), sym("r"), -4n], [sym("continue")]],
                      [
                        sym("if"),
                        [sym("<"), sym("r"), 0n],
                        [
                          sym("progn"),
                          [sym("if"), [sym("=="), sym("k"), 0n], [sym("set!"), sym("rc"), sym("r")]],
                          [sym("break")]
                        ]
                      ],
                      [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]],
                      [sym("set!"), sym("rc"), sym("k")]
                    ]
                  ]
                ]
              ],
              [sym("if"), [sym("=="), sym("rc"), -4n], [sym("continue")]],
              [
                sym("if"),
                [sym("=="), sym("rc"), -11n],
                [
                  sym("progn"),
                  [sym("if"), [sym("=="), sym("tmo_ms"), 0n], [sym("break")]],
                  [
                    sym("let"),
                    [[sym("wdl"), sym("i64"), -1n]],
                    [
                      sym("if"),
                      [sym(">"), sym("tmo_ms"), 0n],
                      [
                        sym("let-mv"),
                        [[sym("d2"), sym("i64")], [sym("w2"), sym("i64")]],
                        [sym("call"), "rt_acr_net_wait_dl", sym("deadline"), sym("tmo_ms")],
                        [sym("set!"), sym("deadline"), sym("d2")],
                        [sym("set!"), sym("wdl"), sym("w2")]
                      ]
                    ],
                    [sym("if"), [sym("and"), [sym(">"), sym("tmo_ms"), 0n], [sym("<"), sym("wdl"), 0n]], [sym("break")]],
                    [
                      sym("if"),
                      [
                        sym("<="),
                        [sym("call"), "rt_acr_reactor_wait_fd_dl", sym("fd"), 4n, sym("wdl"), [sym("+"), sym("th"), 1n]],
                        0n
                      ],
                      [sym("break")]
                    ]
                  ],
                  [sym("continue")]
                ]
              ],
              [sym("if"), [sym("<="), sym("rc"), 0n], [sym("break")]],
              [sym("set!"), sym("total"), [sym("+"), sym("total"), sym("rc")]],
              [
                sym("let"),
                [[sym("adv"), sym("i64"), 0n]],
                [
                  sym("while"),
                  [sym("<"), sym("adv"), sym("rc")],
                  [
                    sym("set!"),
                    sym("cur"),
                    [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cur")], 1n]], 16n]
                  ],
                  [sym("set!"), sym("adv"), [sym("+"), sym("adv"), 1n]]
                ]
              ]
            ]
          ]
        ],
        [sym("call-void"), "rt_acr_tcp_fd_put", sym("th")],
        [sym("ret"), [sym("fix-word"), [sym("shl"), sym("total"), 3n]]]
      ]
    ]
  ]]]]];
}

/** Emit Linux UDP_GRO setsockopt and UDP_SEGMENT (GSO) sendmsg routines with negative-errno fallback. */
// local
function xaAcrReactorV6UdpGsoRoutines(): unknown {
  return [[
    sym("routine"),
    "rt_acr_udp_set_gro",
    [[sym("fd_val"), sym("val")], [sym("enable_val"), sym("val")]],
    sym("->"),
    [sym("val")],
    [sym("call-void"), "rt_w1s_chk_cap", 8n],
    [
      sym("let"),
      [[sym("fw"), sym("i64"), [sym("val->i64"), sym("fd_val")]]],
      [
        sym("if"),
        [sym("!="), [sym("and"), sym("fw"), 7n], 0n],
        [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [null]]]
      ],
      [
        sym("let*"),
        [
          [sym("th"), sym("i64"), [sym("sar"), sym("fw"), 3n]],
          [sym("fd"), sym("i64"), [sym("call"), "rt_acr_tcp_fd_get", sym("th")]]
        ],
        [sym("if"), [sym("<"), sym("fd"), 0n], [sym("ret"), [null]]],
        [
          sym("let"),
          [[sym("opt_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8n]]]],
          [
            sym("store"),
            sym("i32"),
            [sym("i64->ptr"), sym("opt_i")],
            0n,
            [
              sym("trunc"),
              sym("i32"),
              [sym("if"), [sym("=="), [sym("val->i64"), sym("enable_val")], 7n], 0n, 1n]
            ]
          ],
          [
            sym("let"),
            [[sym("rc"), sym("i64"), [sym("sys"), sym("setsockopt"), sym("fd"), 17n, 104n, sym("opt_i"), 4n]]],
            [sym("call-void"), "rt_acr_tcp_fd_put", sym("th")],
            [sym("ret"), [sym("if"), [sym("=="), sym("rc"), 0n], [sym("true")], [null]]]
          ]
        ]
      ]
    ]
  ], [sym("routine"), "rt_acr_udp_send_gso", [
    [sym("fd_val"), sym("val")],
    [sym("host_str"), sym("val")],
    [sym("port_val"), sym("val")],
    [sym("data_str"), sym("val")],
    [sym("seg_val"), sym("val")],
    [sym("timeout_ms_val"), sym("val")]
  ], sym("->"), [sym("val")], [sym("call-void"), "rt_w1s_chk_cap", 8n], [
    sym("let"),
    [
      [sym("fw"), sym("i64"), [sym("val->i64"), sym("fd_val")]],
      [sym("hw"), sym("i64"), [sym("val->i64"), sym("host_str")]],
      [sym("pw"), sym("i64"), [sym("val->i64"), sym("port_val")]],
      [sym("dw"), sym("i64"), [sym("val->i64"), sym("data_str")]],
      [sym("sw"), sym("i64"), [sym("val->i64"), sym("seg_val")]],
      [sym("tw"), sym("i64"), [sym("val->i64"), sym("timeout_ms_val")]]
    ],
    [
      sym("if"),
      [
        sym("or"),
        [sym("!="), [sym("and"), sym("fw"), 7n], 0n],
        [sym("!="), [sym("and"), sym("pw"), 7n], 0n],
        [sym("!="), [sym("and"), sym("sw"), 7n], 0n],
        [sym("!="), [sym("and"), sym("tw"), 7n], 0n]
      ],
      [
        sym("progn"),
        [sym("call-void"), "rt_err_not_num"],
        [sym("ret"), [sym("fix-word"), [sym("shl"), -1n, 3n]]]
      ]
    ],
    [
      sym("if"),
      [
        sym("or"),
        [sym("!="), [sym("and"), sym("hw"), 7n], 2n],
        [sym("!="), [sym("and"), sym("dw"), 7n], 2n]
      ],
      [
        sym("progn"),
        [sym("call-void"), "rt_err_not_str"],
        [sym("ret"), [sym("fix-word"), [sym("shl"), -1n, 3n]]]
      ]
    ],
    [
      sym("let*"),
      [
        [sym("ho"), sym("i64"), [sym("-"), sym("hw"), 2n]],
        [sym("hlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ho")], 8n]],
        [sym("port"), sym("i64"), [sym("sar"), sym("pw"), 3n]],
        [sym("seg_sz"), sym("i64"), [sym("sar"), sym("sw"), 3n]],
        [sym("tmo_ms"), sym("i64"), [sym("sar"), sym("tw"), 3n]]
      ],
      [
        sym("if"),
        [
          sym("or"),
          [sym("<"), sym("port"), 1n],
          [sym(">"), sym("port"), 65535n],
          [sym("<"), sym("seg_sz"), 1n],
          [sym(">"), sym("seg_sz"), 65507n]
        ],
        [sym("ret"), [sym("fix-word"), [sym("shl"), -22n, 3n]]]
      ],
      [
        sym("let"),
        [[sym("sa_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 32n]]], [sym("salen"), sym("i64"), 0n]],
        [sym("memset"), [sym("i64->ptr"), sym("sa_i")], 0n, 28n],
        [
          sym("let"),
          [
            [
              sym("ip4"),
              sym("i64"),
              [sym("call"), "rt_w2p_parse_ipv4", [sym("+"), sym("ho"), 16n], sym("hlen")]
            ]
          ],
          [
            sym("if"),
            [sym(">="), sym("ip4"), 0n],
            [
              sym("progn"),
              [sym("set!"), sym("salen"), 16n],
              [sym("store"), sym("i16"), [sym("i64->ptr"), sym("sa_i")], 0n, [sym("trunc"), sym("i16"), 2n]],
              [
                sym("store"),
                sym("i8"),
                [sym("i64->ptr"), sym("sa_i")],
                2n,
                [sym("trunc"), sym("i8"), [sym("and"), [sym("shr"), sym("port"), 8n], 255n]]
              ],
              [
                sym("store"),
                sym("i8"),
                [sym("i64->ptr"), sym("sa_i")],
                3n,
                [sym("trunc"), sym("i8"), [sym("and"), sym("port"), 255n]]
              ],
              [
                sym("store"),
                sym("i32"),
                [sym("i64->ptr"), sym("sa_i")],
                4n,
                [sym("trunc"), sym("i32"), sym("ip4")]
              ]
            ],
            [
              sym("if"),
              [
                sym("!="),
                [
                  sym("call"),
                  "rt_acr_parse_ipv6",
                  [sym("+"), sym("ho"), 16n],
                  sym("hlen"),
                  [sym("+"), sym("sa_i"), 8n]
                ],
                0n
              ],
              [
                sym("progn"),
                [sym("set!"), sym("salen"), 28n],
                [sym("store"), sym("i16"), [sym("i64->ptr"), sym("sa_i")], 0n, [sym("trunc"), sym("i16"), 10n]],
                [
                  sym("store"),
                  sym("i8"),
                  [sym("i64->ptr"), sym("sa_i")],
                  2n,
                  [sym("trunc"), sym("i8"), [sym("and"), [sym("shr"), sym("port"), 8n], 255n]]
                ],
                [
                  sym("store"),
                  sym("i8"),
                  [sym("i64->ptr"), sym("sa_i")],
                  3n,
                  [sym("trunc"), sym("i8"), [sym("and"), sym("port"), 255n]]
                ]
              ],
              [sym("ret"), [sym("fix-word"), [sym("shl"), -22n, 3n]]]
            ]
          ]
        ],
        [
          sym("let*"),
          [
            [sym("th"), sym("i64"), [sym("sar"), sym("fw"), 3n]],
            [sym("fd"), sym("i64"), [sym("call"), "rt_acr_tcp_fd_get", sym("th")]]
          ],
          [sym("if"), [sym("<"), sym("fd"), 0n], [sym("ret"), [sym("fix-word"), [sym("shl"), -9n, 3n]]]],
          [
            sym("let"),
            [
              [sym("mh"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 64n]]],
              [sym("iov"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 16n]]],
              [sym("cmsg"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 32n]]],
              [sym("deadline"), sym("i64"), -1n],
              [sym("rc"), sym("i64"), -1n]
            ],
            [
              sym("while"),
              [sym("=="), 1n, 1n],
              [
                sym("let*"),
                [
                  [sym("doff"), sym("i64"), [sym("-"), [sym("val->i64"), sym("data_str")], 2n]],
                  [sym("dlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("doff")], 8n]]
                ],
                [
                  sym("if"),
                  [sym("<="), sym("dlen"), 0n],
                  [sym("progn"), [sym("set!"), sym("rc"), 0n], [sym("break")]]
                ],
                [sym("memset"), [sym("i64->ptr"), sym("mh")], 0n, 56n],
                [sym("memset"), [sym("i64->ptr"), sym("cmsg")], 0n, 24n],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("iov")], 0n, [sym("+"), sym("doff"), 16n]],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("iov")], 8n, sym("dlen")],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cmsg")], 0n, 18n],
                [sym("store"), sym("i32"), [sym("i64->ptr"), sym("cmsg")], 8n, [sym("trunc"), sym("i32"), 17n]],
                [sym("store"), sym("i32"), [sym("i64->ptr"), sym("cmsg")], 12n, [sym("trunc"), sym("i32"), 103n]],
                [
                  sym("store"),
                  sym("i16"),
                  [sym("i64->ptr"), sym("cmsg")],
                  16n,
                  [sym("trunc"), sym("i16"), sym("seg_sz")]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("mh")], 0n, sym("sa_i")],
                [
                  sym("store"),
                  sym("i32"),
                  [sym("i64->ptr"), sym("mh")],
                  8n,
                  [sym("trunc"), sym("i32"), sym("salen")]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("mh")], 16n, sym("iov")],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("mh")], 24n, 1n],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("mh")], 32n, sym("cmsg")],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("mh")], 40n, 24n],
                [sym("set!"), sym("rc"), [sym("call"), "rt_acr_sys_sendmsg", sym("fd"), sym("mh"), 16448n]]
              ],
              [sym("if"), [sym("=="), sym("rc"), -4n], [sym("continue")]],
              [sym("if"), [sym("!="), sym("rc"), -11n], [sym("break")]],
              [sym("if"), [sym("=="), sym("tmo_ms"), 0n], [sym("break")]],
              [
                sym("let"),
                [[sym("wdl"), sym("i64"), -1n]],
                [
                  sym("if"),
                  [sym(">"), sym("tmo_ms"), 0n],
                  [
                    sym("let-mv"),
                    [[sym("d2"), sym("i64")], [sym("w2"), sym("i64")]],
                    [sym("call"), "rt_acr_net_wait_dl", sym("deadline"), sym("tmo_ms")],
                    [sym("set!"), sym("deadline"), sym("d2")],
                    [sym("set!"), sym("wdl"), sym("w2")]
                  ]
                ],
                [sym("if"), [sym("and"), [sym(">"), sym("tmo_ms"), 0n], [sym("<"), sym("wdl"), 0n]], [sym("break")]],
                [
                  sym("if"),
                  [
                    sym("<="),
                    [sym("call"), "rt_acr_reactor_wait_fd_dl", sym("fd"), 4n, sym("wdl"), [sym("+"), sym("th"), 1n]],
                    0n
                  ],
                  [sym("break")]
                ]
              ]
            ],
            [sym("call-void"), "rt_acr_tcp_fd_put", sym("th")],
            [sym("ret"), [sym("fix-word"), [sym("shl"), sym("rc"), 3n]]]
          ]
        ]
      ]
    ]
  ]]];
}

/** Emit Linux UDP_GRO recvmsg routine and segment-splitting helper sharing the 64 KiB slab cache. */
// local
function xaAcrReactorV6UdpGroRoutines(): unknown {
  return [[
    sym("routine"),
    "rt_acr_udp_gro_split",
    [
      [sym("buf"), sym("i64")],
      [sym("n"), sym("i64")],
      [sym("gso"), sym("i64")],
      [sym("sa"), sym("i64")]
    ],
    sym("->"),
    [sym("val")],
    [
      sym("let*"),
      [
        [
          sym("fam"),
          sym("i64"),
          [
            sym("and"),
            [sym("zext"), sym("i64"), [sym("load"), sym("i16"), [sym("i64->ptr"), sym("sa")], 0n]],
            65535n
          ]
        ],
        [
          sym("pport"),
          sym("i64"),
          [
            sym("or"),
            [
              sym("shl"),
              [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("sa")], 2n]],
              8n
            ],
            [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("sa")], 3n]]
          ]
        ],
        [
          sym("peer_ip"),
          sym("val"),
          [
            sym("if"),
            [sym("=="), sym("fam"), 2n],
            [sym("call"), "rt_acr_fmt_ipv4", [sym("+"), sym("sa"), 4n]],
            [
              sym("if"),
              [sym("=="), sym("fam"), 10n],
              [sym("call"), "rt_acr_fmt_ipv6", [sym("+"), sym("sa"), 8n]],
              [sym("data"), "acr_d_reactor_empty"]
            ]
          ]
        ],
        [
          sym("tail"),
          sym("val"),
          [
            sym("call"),
            "rt_b_cons",
            sym("peer_ip"),
            [sym("call"), "rt_b_cons", [sym("fix-word"), [sym("shl"), sym("pport"), 3n]], [null]]
          ]
        ],
        [
          sym("seg"),
          sym("i64"),
          [
            sym("if"),
            [sym("and"), [sym(">"), sym("gso"), 0n], [sym("<"), sym("gso"), sym("n")]],
            sym("gso"),
            sym("n")
          ]
        ],
        [
          sym("nsegs"),
          sym("i64"),
          [sym("sdiv"), [sym("+"), sym("n"), [sym("-"), sym("seg"), 1n]], sym("seg")]
        ],
        [sym("idx"), sym("i64"), [sym("-"), sym("nsegs"), 1n]],
        [sym("acc"), sym("val"), [null]]
      ],
      [
        sym("while"),
        [sym(">="), sym("idx"), 0n],
        [
          sym("let*"),
          [
            [sym("off"), sym("i64"), [sym("*"), sym("idx"), sym("seg")]],
            [sym("rem"), sym("i64"), [sym("-"), sym("n"), sym("off")]],
            [sym("slen"), sym("i64"), [sym("if"), [sym("<"), sym("rem"), sym("seg")], sym("rem"), sym("seg")]],
            [
              sym("payload"),
              sym("val"),
              [
                sym("if"),
                [sym("=="), sym("slen"), 0n],
                [sym("data"), "acr_d_reactor_empty"],
                [sym("call"), "rt_w1s_str_from_buf", [sym("+"), sym("buf"), sym("off")], sym("slen")]
              ]
            ],
            [sym("item"), sym("val"), [sym("call"), "rt_b_cons", sym("payload"), sym("tail")]]
          ],
          [sym("set!"), sym("acc"), [sym("call"), "rt_b_cons", sym("item"), sym("acc")]]
        ],
        [sym("set!"), sym("idx"), [sym("-"), sym("idx"), 1n]]
      ],
      [sym("ret"), sym("acc")]
    ]
  ], [sym("routine"), "rt_acr_udp_recv_gro", [
    [sym("fd_val"), sym("val")],
    [sym("max_bytes_val"), sym("val")],
    [sym("timeout_ms_val"), sym("val")]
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
    [sym("tmo_ms"), sym("i64"), [sym("sar"), sym("tw"), 3n]]
  ], [
    sym("if"),
    [sym("or"), [sym("<="), sym("max_b"), 0n], [sym(">"), sym("max_b"), 65535n]],
    [sym("set!"), sym("max_b"), [sym("if"), [sym("<="), sym("max_b"), 0n], 0n, 65535n]]
  ], [sym("if"), [sym("=="), sym("max_b"), 0n], [sym("ret"), [null]]], [sym("let*"), [
    [sym("th"), sym("i64"), [sym("sar"), sym("fw"), 3n]],
    [sym("fd"), sym("i64"), [sym("call"), "rt_acr_tcp_fd_get", sym("th")]]
  ], [sym("if"), [sym("<"), sym("fd"), 0n], [sym("ret"), [null]]], [
    sym("let"),
    [
      [sym("slab"), sym("i64"), 0n],
      [sym("cbase"), sym("i64"), [sym("sym-addr"), "acr_udp_batch_cache"]],
      [sym("s"), sym("i64"), 0n]
    ],
    [
      sym("while"),
      [sym("and"), [sym("<"), sym("s"), 4n], [sym("=="), sym("slab"), 0n]],
      [
        sym("let"),
        [
          [
            sym("p"),
            sym("i64"),
            [
              sym("xchg"),
              sym("i64"),
              [sym("i64->ptr"), [sym("+"), sym("cbase"), [sym("shl"), sym("s"), 3n]]],
              0n,
              0n
            ]
          ]
        ],
        [sym("if"), [sym("!="), sym("p"), 0n], [sym("set!"), sym("slab"), sym("p")]]
      ],
      [sym("set!"), sym("s"), [sym("+"), sym("s"), 1n]]
    ],
    [
      sym("if"),
      [sym("=="), sym("slab"), 0n],
      [sym("set!"), sym("slab"), [sym("sys"), sym("mmap"), 0n, 69632n, 3n, 34n, -1n, 0n]]
    ],
    [
      sym("if"),
      [sym("or"), [sym("<="), sym("slab"), 0n], [sym("u>"), sym("slab"), -4096n]],
      [sym("progn"), [sym("call-void"), "rt_acr_tcp_fd_put", sym("th")], [sym("ret"), [null]]]
    ],
    [
      sym("let"),
      [
        [sym("mh"), sym("i64"), sym("slab")],
        [sym("iov"), sym("i64"), [sym("+"), sym("slab"), 64n]],
        [sym("sa"), sym("i64"), [sym("+"), sym("slab"), 80n]],
        [sym("cmsg"), sym("i64"), [sym("+"), sym("slab"), 112n]],
        [sym("buf"), sym("i64"), [sym("+"), sym("slab"), 256n]],
        [sym("alen_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8n]]],
        [sym("deadline"), sym("i64"), -1n],
        [sym("rc"), sym("i64"), -1n]
      ],
      [
        sym("while"),
        [sym("=="), 1n, 1n],
        [sym("memset"), [sym("i64->ptr"), sym("mh")], 0n, 56n],
        [sym("memset"), [sym("i64->ptr"), sym("sa")], 0n, 32n],
        [sym("memset"), [sym("i64->ptr"), sym("cmsg")], 0n, 128n],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("iov")], 0n, sym("buf")],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("iov")], 8n, sym("max_b")],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("mh")], 0n, sym("sa")],
        [sym("store"), sym("i32"), [sym("i64->ptr"), sym("mh")], 8n, [sym("trunc"), sym("i32"), 32n]],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("mh")], 16n, sym("iov")],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("mh")], 24n, 1n],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("mh")], 32n, sym("cmsg")],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("mh")], 40n, 128n],
        [sym("set!"), sym("rc"), [sym("call"), "rt_acr_sys_recvmsg", sym("fd"), sym("mh"), 64n]],
        [
          sym("if"),
          [sym("=="), sym("rc"), -38n],
          [
            sym("progn"),
            [sym("store"), sym("i32"), [sym("i64->ptr"), sym("alen_i")], 0n, [sym("trunc"), sym("i32"), 32n]],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("mh")], 40n, 0n],
            [
              sym("set!"),
              sym("rc"),
              [sym("sys"), sym("recvfrom"), sym("fd"), sym("buf"), sym("max_b"), 64n, sym("sa"), sym("alen_i")]
            ]
          ]
        ],
        [sym("if"), [sym("=="), sym("rc"), -4n], [sym("continue")]],
        [sym("if"), [sym("!="), sym("rc"), -11n], [sym("break")]],
        [sym("if"), [sym("=="), sym("tmo_ms"), 0n], [sym("break")]],
        [
          sym("let"),
          [[sym("wdl"), sym("i64"), -1n]],
          [
            sym("if"),
            [sym(">"), sym("tmo_ms"), 0n],
            [
              sym("let-mv"),
              [[sym("d2"), sym("i64")], [sym("w2"), sym("i64")]],
              [sym("call"), "rt_acr_net_wait_dl", sym("deadline"), sym("tmo_ms")],
              [sym("set!"), sym("deadline"), sym("d2")],
              [sym("set!"), sym("wdl"), sym("w2")]
            ]
          ],
          [sym("if"), [sym("and"), [sym(">"), sym("tmo_ms"), 0n], [sym("<"), sym("wdl"), 0n]], [sym("break")]],
          [
            sym("if"),
            [
              sym("<="),
              [sym("call"), "rt_acr_reactor_wait_fd_dl", sym("fd"), 1n, sym("wdl"), [sym("+"), sym("th"), 1n]],
              0n
            ],
            [sym("break")]
          ]
        ]
      ],
      [sym("call-void"), "rt_acr_tcp_fd_put", sym("th")],
      [
        sym("let"),
        [[sym("res"), sym("val"), [null]]],
        [
          sym("if"),
          [sym(">"), sym("rc"), 0n],
          [
            sym("let"),
            [
              [sym("clen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("mh")], 40n]],
              [
                sym("mflags"),
                sym("i64"),
                [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("mh")], 48n]]
              ],
              [sym("pos"), sym("i64"), 0n],
              [sym("gso"), sym("i64"), 0n],
              [sym("eff_rc"), sym("i64"), sym("rc")]
            ],
            [sym("if"), [sym(">"), sym("clen"), 128n], [sym("set!"), sym("clen"), 128n]],
            [
              sym("while"),
              [sym("<="), [sym("+"), sym("pos"), 16n], sym("clen")],
              [
                sym("let"),
                [
                  [
                    sym("cl"),
                    sym("i64"),
                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cmsg"), sym("pos")]], 0n]
                  ]
                ],
                [
                  sym("if"),
                  [sym("or"), [sym("<"), sym("cl"), 16n], [sym(">"), [sym("+"), sym("pos"), sym("cl")], sym("clen")]],
                  [sym("break")]
                ],
                [
                  sym("let"),
                  [
                    [
                      sym("lvl"),
                      sym("i64"),
                      [
                        sym("zext"),
                        sym("i64"),
                        [sym("load"), sym("i32"), [sym("i64->ptr"), [sym("+"), sym("cmsg"), sym("pos")]], 8n]
                      ]
                    ],
                    [
                      sym("typ"),
                      sym("i64"),
                      [
                        sym("zext"),
                        sym("i64"),
                        [sym("load"), sym("i32"), [sym("i64->ptr"), [sym("+"), sym("cmsg"), sym("pos")]], 12n]
                      ]
                    ]
                  ],
                  [
                    sym("if"),
                    [
                      sym("and"),
                      [sym("=="), sym("lvl"), 17n],
                      [sym("=="), sym("typ"), 104n],
                      [sym(">="), sym("cl"), 18n]
                    ],
                    [
                      sym("set!"),
                      sym("gso"),
                      [
                        sym("and"),
                        [sym("zext"), sym("i64"), [sym("load"), sym("i16"), [sym("i64->ptr"), [sym("+"), sym("cmsg"), sym("pos")]], 16n]],
                        65535n
                      ]
                    ]
                  ]
                ],
                [sym("set!"), sym("pos"), [sym("+"), sym("pos"), [sym("and"), [sym("+"), sym("cl"), 7n], -8n]]]
              ]
            ],
            [
              sym("if"),
              [sym("!="), [sym("and"), sym("mflags"), 32n], 0n],
              [
                sym("set!"),
                sym("eff_rc"),
                [
                  sym("if"),
                  [sym(">"), sym("gso"), 0n],
                  [sym("*"), [sym("sdiv"), sym("rc"), sym("gso")], sym("gso")],
                  0n
                ]
              ]
            ],
            [
              sym("if"),
              [sym(">"), sym("eff_rc"), 0n],
              [
                sym("set!"),
                sym("res"),
                [sym("call"), "rt_acr_udp_gro_split", sym("buf"), sym("eff_rc"), sym("gso"), sym("sa")]
              ]
            ]
          ]
        ],
        [
          sym("let"),
          [[sym("kept"), sym("i64"), 0n], [sym("k"), sym("i64"), 0n]],
          [
            sym("while"),
            [sym("and"), [sym("<"), sym("k"), 4n], [sym("=="), sym("kept"), 0n]],
            [
              sym("let-mv"),
              [[sym("_o"), sym("i64")], [sym("ok"), sym("b1")]],
              [
                sym("cas"),
                sym("i64"),
                [sym("i64->ptr"), [sym("+"), sym("cbase"), [sym("shl"), sym("k"), 3n]]],
                0n,
                0n,
                sym("slab")
              ],
              [sym("if"), sym("ok"), [sym("set!"), sym("kept"), 1n]]
            ],
            [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
          ],
          [sym("if"), [sym("=="), sym("kept"), 0n], [sym("sys-void"), sym("munmap"), sym("slab"), 69632n]]
        ],
        [sym("ret"), sym("res")]
      ]
    ]
  ]]]]]];
}

/** Return Alien-S v2 routines for IPv6 parsing/formatting, IPv6 TCP, and non-blocking UDP. */
export function xaAcrReactorV6UdpRoutines(): unknown {
  return xaAcrReactorConcat(
    [
      xaAcrReactorV6ParseRoutines(),
      xaAcrReactorV6FmtRoutines(),
      xaAcrReactorV6UdpBindRoutines(),
      xaAcrReactorV6UdpIoRoutines(),
      xaAcrReactorV6UdpRecvBatchRoutine(),
      xaAcrReactorV6UdpSendBatchRoutine(),
      xaAcrReactorV6UdpGsoRoutines(),
      xaAcrReactorV6UdpGroRoutines()
    ]
  );
}

