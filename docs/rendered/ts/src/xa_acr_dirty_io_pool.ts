// [Alien pure view (ts) | 33 fns, 0 structs | 0 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const sym = (s: string): symbol => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name

/** Emit off-heap copy, detach, and free helpers. */
// local
function xaAcrDioPoolBuffers(): unknown {
  return [
    [
      sym("routine"),
      "rt_acr_dio_memcpy",
      [[sym("dst"), sym("i64")], [sym("src"), sym("i64")], [sym("n"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [sym("memcpy"), [sym("i64->ptr"), sym("dst")], [sym("i64->ptr"), sym("src")], sym("n")]
    ],
    [
      sym("routine"),
      "rt_acr_dio_detach_cstr",
      [[sym("src"), sym("i64")], [sym("slen"), sym("i64")], [sym("stack_buf"), sym("i64")]],
      sym("->"),
      [sym("i64"), sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("k"), sym("i64"), 0n]],
        [
          sym("while"),
          [sym("<"), sym("k"), sym("slen")],
          [
            sym("if"),
            [
              sym("=="),
              [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("src")], sym("k")]],
              0n
            ],
            [sym("ret"), 0n, 0n]
          ],
          [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
        ]
      ],
      [
        sym("if"),
        [sym("<"), sym("slen"), 4096n],
        [
          sym("progn"),
          [sym("call-void"), "rt_acr_dio_memcpy", sym("stack_buf"), sym("src"), sym("slen")],
          [
            sym("store"),
            sym("i8"),
            [sym("i64->ptr"), sym("stack_buf")],
            sym("slen"),
            [sym("trunc"), sym("i8"), 0n]
          ],
          [sym("ret"), sym("stack_buf"), 0n]
        ],
        [
          sym("let*"),
          [
            [sym("cap"), sym("i64"), [sym("and"), [sym("+"), [sym("+"), sym("slen"), 1n], 4095n], -4096n]],
            [sym("buf"), sym("i64"), [sym("sys"), sym("mmap"), 0n, sym("cap"), 3n, 34n, -1n, 0n]]
          ],
          [
            sym("if"),
            [sym("or"), [sym("<="), sym("buf"), 0n], [sym("u>"), sym("buf"), -4096n]],
            [sym("ret"), 0n, 0n]
          ],
          [sym("call-void"), "rt_acr_dio_memcpy", sym("buf"), sym("src"), sym("slen")],
          [sym("store"), sym("i8"), [sym("i64->ptr"), sym("buf")], sym("slen"), [sym("trunc"), sym("i8"), 0n]],
          [sym("ret"), sym("buf"), sym("cap")]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_dio_detach_bytes",
      [[sym("src"), sym("i64")], [sym("dlen"), sym("i64")], [sym("stack_buf"), sym("i64")]],
      sym("->"),
      [sym("i64"), sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [sym("<="), sym("dlen"), 4096n],
        [
          sym("progn"),
          [sym("call-void"), "rt_acr_dio_memcpy", sym("stack_buf"), sym("src"), sym("dlen")],
          [sym("ret"), sym("stack_buf"), 0n]
        ],
        [
          sym("let*"),
          [
            [sym("cap"), sym("i64"), [sym("and"), [sym("+"), sym("dlen"), 4095n], -4096n]],
            [sym("buf"), sym("i64"), [sym("sys"), sym("mmap"), 0n, sym("cap"), 3n, 34n, -1n, 0n]]
          ],
          [
            sym("if"),
            [sym("or"), [sym("<="), sym("buf"), 0n], [sym("u>"), sym("buf"), -4096n]],
            [sym("ret"), 0n, 0n]
          ],
          [sym("call-void"), "rt_acr_dio_memcpy", sym("buf"), sym("src"), sym("dlen")],
          [sym("ret"), sym("buf"), sym("cap")]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_dio_free_buf",
      [[sym("buf"), sym("i64")], [sym("cap"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [sym("and"), [sym("!="), sym("buf"), 0n], [sym(">"), sym("cap"), 0n]],
        [sym("sys-void"), sym("munmap"), sym("buf"), sym("cap")]
      ]
    ]
  ];
}

/** Emit the fast and slow stream readers. */
// local
function xaAcrDioPoolStreams(): unknown {
  return [
    [
      sym("routine"),
      "rt_acr_dio_read_stream",
      [[sym("fd"), sym("i64")], [sym("scratch"), sym("i64")]],
      sym("->"),
      [sym("i64"), sym("i64"), sym("i64"), sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("cap"), sym("i64"), 4096n],
          [sym("buf"), sym("i64"), sym("scratch")],
          [sym("is_mmap"), sym("i64"), 0n],
          [sym("off"), sym("i64"), 0n]
        ],
        [
          sym("if"),
          [sym("=="), sym("buf"), 0n],
          [
            sym("progn"),
            [sym("set!"), sym("buf"), [sym("sys"), sym("mmap"), 0n, sym("cap"), 3n, 34n, -1n, 0n]],
            [
              sym("if"),
              [sym("or"), [sym("<="), sym("buf"), 0n], [sym("u>"), sym("buf"), -4096n]],
              [sym("ret"), 0n, 0n, 0n, 1n]
            ],
            [sym("set!"), sym("is_mmap"), 1n]
          ]
        ],
        [
          sym("while"),
          [sym("=="), 1n, 1n],
          [
            sym("if"),
            [sym("=="), sym("off"), sym("cap")],
            [
              sym("let*"),
              [[sym("ncap"), sym("i64"), [sym("*"), sym("cap"), 2n]]],
              [
                sym("if"),
                [sym("u>"), sym("ncap"), 268435456n],
                [
                  sym("progn"),
                  [
                    sym("if"),
                    [sym("!="), sym("is_mmap"), 0n],
                    [sym("sys-void"), sym("munmap"), sym("buf"), sym("cap")]
                  ],
                  [sym("ret"), 0n, 0n, 0n, 1n]
                ]
              ],
              [
                sym("let"),
                [[sym("nbuf"), sym("i64"), [sym("sys"), sym("mmap"), 0n, sym("ncap"), 3n, 34n, -1n, 0n]]],
                [
                  sym("if"),
                  [sym("or"), [sym("<="), sym("nbuf"), 0n], [sym("u>"), sym("nbuf"), -4096n]],
                  [
                    sym("progn"),
                    [
                      sym("if"),
                      [sym("!="), sym("is_mmap"), 0n],
                      [sym("sys-void"), sym("munmap"), sym("buf"), sym("cap")]
                    ],
                    [sym("ret"), 0n, 0n, 0n, 1n]
                  ]
                ],
                [sym("call-void"), "rt_acr_dio_memcpy", sym("nbuf"), sym("buf"), sym("off")],
                [
                  sym("if"),
                  [sym("!="), sym("is_mmap"), 0n],
                  [sym("sys-void"), sym("munmap"), sym("buf"), sym("cap")]
                ],
                [sym("set!"), sym("buf"), sym("nbuf")],
                [sym("set!"), sym("cap"), sym("ncap")],
                [sym("set!"), sym("is_mmap"), 1n]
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
                  [sym("-"), sym("cap"), sym("off")]
                ]
              ]
            ],
            [sym("if"), [sym("=="), sym("rc"), -4n], [sym("continue")]],
            [
              sym("if"),
              [sym("<"), sym("rc"), 0n],
              [
                sym("progn"),
                [
                  sym("if"),
                  [sym("!="), sym("is_mmap"), 0n],
                  [sym("sys-void"), sym("munmap"), sym("buf"), sym("cap")]
                ],
                [sym("ret"), 0n, 0n, 0n, 1n]
              ]
            ],
            [sym("if"), [sym("=="), sym("rc"), 0n], [sym("break")]],
            [sym("set!"), sym("off"), [sym("+"), sym("off"), sym("rc")]]
          ]
        ],
        [
          sym("ret"),
          sym("buf"),
          sym("off"),
          [sym("if"), [sym("!="), sym("is_mmap"), 0n], sym("cap"), 0n],
          0n
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_dio_read_stream_slow",
      [[sym("fd"), sym("i64")], [sym("scratch"), sym("i64")], [sym("job"), sym("i64")]],
      sym("->"),
      [sym("i64"), sym("i64"), sym("i64"), sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [sym("=="), [sym("call"), "rt_acr_dio_wait_fd", sym("fd"), 1n, sym("job")], 0n],
        [sym("ret"), 0n, 0n, 0n, 1n]
      ],
      [
        sym("let"),
        [
          [sym("cap"), sym("i64"), 4096n],
          [sym("buf"), sym("i64"), sym("scratch")],
          [sym("is_mmap"), sym("i64"), 0n],
          [sym("off"), sym("i64"), 0n]
        ],
        [
          sym("if"),
          [sym("=="), sym("buf"), 0n],
          [
            sym("progn"),
            [sym("set!"), sym("buf"), [sym("sys"), sym("mmap"), 0n, sym("cap"), 3n, 34n, -1n, 0n]],
            [
              sym("if"),
              [sym("or"), [sym("<="), sym("buf"), 0n], [sym("u>"), sym("buf"), -4096n]],
              [sym("ret"), 0n, 0n, 0n, 1n]
            ],
            [sym("set!"), sym("is_mmap"), 1n]
          ]
        ],
        [
          sym("while"),
          [sym("=="), 1n, 1n],
          [
            sym("if"),
            [sym("!="), [sym("call"), "rt_acr_dio_cancelled", sym("job")], 0n],
            [
              sym("progn"),
              [
                sym("if"),
                [sym("!="), sym("is_mmap"), 0n],
                [sym("sys-void"), sym("munmap"), sym("buf"), sym("cap")]
              ],
              [sym("ret"), 0n, 0n, 0n, 1n]
            ]
          ],
          [
            sym("if"),
            [sym("=="), sym("off"), sym("cap")],
            [
              sym("let*"),
              [[sym("ncap"), sym("i64"), [sym("*"), sym("cap"), 2n]]],
              [
                sym("if"),
                [sym("u>"), sym("ncap"), 268435456n],
                [
                  sym("progn"),
                  [
                    sym("if"),
                    [sym("!="), sym("is_mmap"), 0n],
                    [sym("sys-void"), sym("munmap"), sym("buf"), sym("cap")]
                  ],
                  [sym("ret"), 0n, 0n, 0n, 1n]
                ]
              ],
              [
                sym("let"),
                [[sym("nbuf"), sym("i64"), [sym("sys"), sym("mmap"), 0n, sym("ncap"), 3n, 34n, -1n, 0n]]],
                [
                  sym("if"),
                  [sym("or"), [sym("<="), sym("nbuf"), 0n], [sym("u>"), sym("nbuf"), -4096n]],
                  [
                    sym("progn"),
                    [
                      sym("if"),
                      [sym("!="), sym("is_mmap"), 0n],
                      [sym("sys-void"), sym("munmap"), sym("buf"), sym("cap")]
                    ],
                    [sym("ret"), 0n, 0n, 0n, 1n]
                  ]
                ],
                [sym("call-void"), "rt_acr_dio_memcpy", sym("nbuf"), sym("buf"), sym("off")],
                [
                  sym("if"),
                  [sym("!="), sym("is_mmap"), 0n],
                  [sym("sys-void"), sym("munmap"), sym("buf"), sym("cap")]
                ],
                [sym("set!"), sym("buf"), sym("nbuf")],
                [sym("set!"), sym("cap"), sym("ncap")],
                [sym("set!"), sym("is_mmap"), 1n]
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
                  [sym("-"), sym("cap"), sym("off")]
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
                  [sym("=="), [sym("call"), "rt_acr_dio_wait_fd", sym("fd"), 1n, sym("job")], 0n],
                  [
                    sym("progn"),
                    [
                      sym("if"),
                      [sym("!="), sym("is_mmap"), 0n],
                      [sym("sys-void"), sym("munmap"), sym("buf"), sym("cap")]
                    ],
                    [sym("ret"), 0n, 0n, 0n, 1n]
                  ]
                ],
                [sym("continue")]
              ]
            ],
            [
              sym("if"),
              [sym("<"), sym("rc"), 0n],
              [
                sym("progn"),
                [
                  sym("if"),
                  [sym("!="), sym("is_mmap"), 0n],
                  [sym("sys-void"), sym("munmap"), sym("buf"), sym("cap")]
                ],
                [sym("ret"), 0n, 0n, 0n, 1n]
              ]
            ],
            [sym("if"), [sym("=="), sym("rc"), 0n], [sym("break")]],
            [sym("set!"), sym("off"), [sym("+"), sym("off"), sym("rc")]]
          ]
        ],
        [
          sym("ret"),
          sym("buf"),
          sym("off"),
          [sym("if"), [sym("!="), sym("is_mmap"), 0n], sym("cap"), 0n],
          0n
        ]
      ]
    ]
  ];
}

/** Emit the normalized stat helpers and remaining sandbox budget lookup. */
// local
function xaAcrDioPoolStat(): unknown {
  return [
    [
      sym("routine"),
      "rt_acr_dio_stat_at",
      [
        [sym("dirfd"), sym("i64")],
        [sym("cpath"), sym("i64")],
        [sym("stx_flags"), sym("i64")],
        [sym("fstat_flags"), sym("i64")],
        [sym("out_i"), sym("i64")]
      ],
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
                sym("let"),
                [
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
                  8n,
                  [sym("load"), sym("i64"), sym("buf"), 48n]
                ],
                [
                  sym("store"),
                  sym("i64"),
                  [sym("i64->ptr"), sym("out_i")],
                  16n,
                  [sym("load"), sym("i64"), sym("buf"), 88n]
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
                    [sym("i64->ptr"), sym("out_i")],
                    0n,
                    [sym("and"), [sym("zext"), sym("i64"), [sym("load"), sym("i16"), sym("buf"), 28n]], 65535n]
                  ],
                  [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), sym("out_i")],
                    8n,
                    [sym("load"), sym("i64"), sym("buf"), 40n]
                  ],
                  [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), sym("out_i")],
                    16n,
                    [sym("load"), sym("i64"), sym("buf"), 112n]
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
                    [
                      sym("sys"),
                      sym("newfstatat"),
                      sym("dirfd"),
                      sym("cpath"),
                      [sym("ptr->i64"), sym("buf")],
                      sym("fstat_flags")
                    ]
                  ],
                  [
                    sym("if"),
                    [sym("=="), sym("rc"), 0n],
                    [
                      sym("let"),
                      [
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
                        8n,
                        [sym("load"), sym("i64"), sym("buf"), 48n]
                      ],
                      [
                        sym("store"),
                        sym("i64"),
                        [sym("i64->ptr"), sym("out_i")],
                        16n,
                        [sym("load"), sym("i64"), sym("buf"), 88n]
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
      "rt_acr_dio_stat_fd",
      [[sym("fd"), sym("i64")], [sym("out_i"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [
            sym("emp_c"),
            sym("i64"),
            [sym("+"), [sym("-"), [sym("val->i64"), [sym("data"), "acr_d_dio_empty"]], 2n], 16n]
          ]
        ],
        [sym("tailcall"), "rt_acr_dio_stat_at", sym("fd"), sym("emp_c"), 4096n, 4096n, sym("out_i")]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_dio_stat_path",
      [[sym("cpath"), sym("i64")], [sym("out_i"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("tailcall"), "rt_acr_dio_stat_at", -100n, sym("cpath"), 2048n, 0n, sym("out_i")]
    ],
    [
      sym("routine"),
      "rt_acr_dio_sb_rem",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("if"), [sym("!="), [sym("tc-load"), sym("sandbox")], 2n], [sym("ret"), -1n]],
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
        [sym("if"), [sym("u>"), sym("used_sb"), sym("mlft")], [sym("ret"), 0n]],
        [sym("ret"), [sym("-"), sym("mlft"), sym("used_sb")]]
      ]
    ]
  ];
}

/** Emit argv detachment and buffer growth for sys-exec. */
// local
function xaAcrDioPoolExecBuffers(): unknown {
  return [
    [
      sym("routine"),
      "rt_acr_dio_detach_argv",
      [[sym("argv"), sym("val")], [sym("stack_buf"), sym("i64")]],
      sym("->"),
      [sym("i64"), sym("i64")],
      [
        sym("if"),
        [sym("!="), [sym("and"), [sym("val->i64"), sym("argv")], 7n], 1n],
        [sym("progn"), [sym("call-void"), "rt_err_pair"], [sym("ret"), 0n, 0n]]
      ],
      [
        sym("let"),
        [
          [sym("cur"), sym("val"), sym("argv")],
          [sym("argc"), sym("i64"), 0n],
          [sym("str_tot"), sym("i64"), 0n]
        ],
        [
          sym("while"),
          [sym("=="), [sym("and"), [sym("val->i64"), sym("cur")], 7n], 1n],
          [
            sym("if"),
            [sym(">="), sym("argc"), 1048576n],
            [
              sym("progn"),
              [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_dio_argv_big"]],
              [sym("ret"), 0n, 0n]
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
              sym("let"),
              [
                [
                  sym("slen"),
                  sym("i64"),
                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("elem")], 2n]], 8n]
                ]
              ],
              [
                sym("if"),
                [sym("and"), [sym("=="), sym("argc"), 0n], [sym(">="), sym("slen"), 480n]],
                [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), 0n, 0n]]
              ],
              [sym("set!"), sym("str_tot"), [sym("+"), [sym("+"), sym("str_tot"), sym("slen")], 1n]],
              [
                sym("if"),
                [sym(">"), sym("str_tot"), 16777216n],
                [
                  sym("progn"),
                  [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_dio_argv_bytes"]],
                  [sym("ret"), 0n, 0n]
                ]
              ],
              [sym("set!"), sym("argc"), [sym("+"), sym("argc"), 1n]],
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
          [sym("!="), [sym("val->i64"), sym("cur")], 7n],
          [sym("progn"), [sym("call-void"), "rt_err_pair"], [sym("ret"), 0n, 0n]]
        ],
        [
          sym("let*"),
          [
            [sym("hdr_bytes"), sym("i64"), [sym("shl"), [sym("+"), sym("argc"), 1n], 3n]],
            [sym("need"), sym("i64"), [sym("+"), sym("hdr_bytes"), sym("str_tot")]],
            [sym("buf"), sym("i64"), 0n],
            [sym("cap"), sym("i64"), 0n]
          ],
          [
            sym("if"),
            [sym("<="), sym("need"), 4096n],
            [sym("set!"), sym("buf"), sym("stack_buf")],
            [
              sym("progn"),
              [sym("set!"), sym("cap"), [sym("and"), [sym("+"), sym("need"), 4095n], -4096n]],
              [sym("set!"), sym("buf"), [sym("sys"), sym("mmap"), 0n, sym("cap"), 3n, 34n, -1n, 0n]],
              [
                sym("if"),
                [sym("or"), [sym("<="), sym("buf"), 0n], [sym("u>"), sym("buf"), -4096n]],
                [sym("ret"), 0n, 0n]
              ]
            ]
          ],
          [
            sym("let"),
            [
              [sym("c2"), sym("val"), sym("argv")],
              [sym("idx"), sym("i64"), 0n],
              [sym("off"), sym("i64"), sym("hdr_bytes")]
            ],
            [
              sym("while"),
              [sym("<"), sym("idx"), sym("argc")],
              [
                sym("let*"),
                [
                  [
                    sym("el"),
                    sym("val"),
                    [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("c2")], 1n]], 8n]
                  ],
                  [sym("eo"), sym("i64"), [sym("-"), [sym("val->i64"), sym("el")], 2n]],
                  [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("eo")], 8n]],
                  [sym("dst"), sym("i64"), [sym("+"), sym("buf"), sym("off")]]
                ],
                [sym("call-void"), "rt_acr_dio_memcpy", sym("dst"), [sym("+"), sym("eo"), 16n], sym("slen")],
                [sym("store"), sym("i8"), [sym("i64->ptr"), sym("dst")], sym("slen"), [sym("trunc"), sym("i8"), 0n]],
                [sym("storex"), sym("i64"), [sym("i64->ptr"), sym("buf")], sym("idx"), 8n, 0n, sym("dst")],
                [sym("set!"), sym("off"), [sym("+"), [sym("+"), sym("off"), sym("slen")], 1n]],
                [sym("set!"), sym("idx"), [sym("+"), sym("idx"), 1n]],
                [
                  sym("set!"),
                  sym("c2"),
                  [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("c2")], 1n]], 16n]
                ]
              ]
            ],
            [sym("storex"), sym("i64"), [sym("i64->ptr"), sym("buf")], sym("argc"), 8n, 0n, 0n],
            [sym("ret"), sym("buf"), sym("cap")]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_dio_grow_buf",
      [
        [sym("old_p"), sym("i64")],
        [sym("used"), sym("i64")],
        [sym("cap"), sym("i64")],
        [sym("other_cap"), sym("i64")],
        [sym("sb_rem"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("ncap"), sym("i64"), [sym("shl"), sym("cap"), 1n]]],
        [
          sym("if"),
          [sym("or"), [sym("<="), sym("ncap"), 0n], [sym("u>"), sym("ncap"), 536870880n]],
          [sym("ret"), -1n]
        ],
        [
          sym("if"),
          [sym(">="), sym("sb_rem"), 0n],
          [
            sym("if"),
            [
              sym("or"),
              [sym("u>"), sym("ncap"), sym("sb_rem")],
              [sym("u>"), sym("other_cap"), sym("sb_rem")],
              [sym("u>"), [sym("+"), sym("ncap"), sym("other_cap")], sym("sb_rem")]
            ],
            [sym("ret"), -2n]
          ]
        ],
        [
          sym("let"),
          [[sym("nbuf"), sym("i64"), [sym("call"), "rt_w1s_mmap_anon", sym("ncap"), 0n]]],
          [sym("if"), [sym("<="), sym("nbuf"), 0n], [sym("ret"), -1n]],
          [
            sym("if"),
            [sym(">"), sym("used"), 0n],
            [sym("call-void"), "rt_acr_dio_memcpy", sym("nbuf"), sym("old_p"), sym("used")]
          ],
          [sym("sys-void"), sym("munmap"), sym("old_p"), sym("cap")],
          [sym("ret"), sym("nbuf")]
        ]
      ]
    ]
  ];
}

/** Emit readiness waits, lookahead, and stdin mode probing. */
// local
function xaAcrDioPoolLineReadiness(): unknown {
  return [
    [
      sym("routine"),
      "rt_acr_dio_wait_fd",
      [[sym("fd"), sym("i64")], [sym("events"), sym("i64")], [sym("job"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("pfd"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8n]]],
          [sym("ts"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 16n]]],
          [sym("scnt"), sym("i64"), [sym("sym-addr"), "acr_dio_slow"]],
          [sym("blocked"), sym("i64"), 0n],
          [sym("rc"), sym("i64"), 1n]
        ],
        [
          sym("while"),
          [sym("=="), 1n, 1n],
          [
            sym("if"),
            [sym("!="), [sym("call"), "rt_acr_dio_cancelled", sym("job")], 0n],
            [sym("progn"), [sym("set!"), sym("rc"), 0n], [sym("break")]]
          ],
          [sym("store"), sym("i32"), [sym("i64->ptr"), sym("pfd")], 0n, [sym("trunc"), sym("i32"), sym("fd")]],
          [
            sym("store"),
            sym("i16"),
            [sym("i64->ptr"), sym("pfd")],
            4n,
            [sym("trunc"), sym("i16"), sym("events")]
          ],
          [sym("store"), sym("i16"), [sym("i64->ptr"), sym("pfd")], 6n, [sym("trunc"), sym("i16"), 0n]],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ts")], 0n, 0n],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ts")], 8n, 20000000n],
          [
            sym("let"),
            [[sym("prc"), sym("i64"), [sym("sys"), sym("ppoll"), sym("pfd"), 1n, sym("ts"), 0n, 8n]]],
            [sym("if"), [sym(">"), sym("prc"), 0n], [sym("break")]],
            [sym("if"), [sym("and"), [sym("<"), sym("prc"), 0n], [sym("!="), sym("prc"), -4n]], [sym("break")]],
            [
              sym("if"),
              [sym("=="), sym("prc"), 0n],
              [
                sym("progn"),
                [
                  sym("if"),
                  [sym("=="), sym("blocked"), 0n],
                  [
                    sym("progn"),
                    [sym("set!"), sym("blocked"), 1n],
                    [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("scnt")], 0n, 1n]
                  ]
                ],
                [sym("call-void"), "rt_acr_dio_blocked_maybe_grow"]
              ]
            ]
          ]
        ],
        [
          sym("if"),
          [sym("!="), sym("blocked"), 0n],
          [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("scnt")], 0n, -1n]
        ],
        [sym("ret"), sym("rc")]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_dio_rl_lookahead",
      [[sym("fd"), sym("i64")], [sym("job"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("bp"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8n]]], [sym("seen_cr"), sym("i64"), 0n]],
        [
          sym("while"),
          [sym("=="), 1n, 1n],
          [
            sym("let"),
            [
              [
                sym("rc"),
                sym("i64"),
                [
                  sym("if"),
                  [sym("=="), sym("fd"), 0n],
                  [sym("call"), "rt_acr_dio_stdin_read1", sym("bp"), sym("job")],
                  [sym("sys"), sym("read"), sym("fd"), sym("bp"), 1n]
                ]
              ]
            ],
            [sym("if"), [sym("=="), sym("rc"), -2n], [sym("ret"), 4n]],
            [sym("if"), [sym("=="), sym("rc"), -4n], [sym("continue")]],
            [
              sym("if"),
              [sym("=="), sym("rc"), -11n],
              [
                sym("progn"),
                [
                  sym("if"),
                  [sym("=="), [sym("call"), "rt_acr_dio_wait_fd", sym("fd"), 1n, sym("job")], 0n],
                  [sym("ret"), 4n]
                ],
                [sym("continue")]
              ]
            ],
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
      "rt_acr_dio_stdin_mode",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("cell"), sym("i64"), [sym("sym-addr"), "acr_dio_stdin_mode"]],
          [sym("lk"), sym("i64"), [sym("sym-addr"), "acr_dio_init_lock"]],
          [sym("m"), sym("i64"), 0n]
        ],
        [sym("set!"), sym("m"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("cell")], 0n]],
        [sym("if"), [sym("!="), sym("m"), 0n], [sym("ret"), sym("m")]],
        [sym("call-void"), "rt_spin_lock", sym("lk")],
        [sym("set!"), sym("m"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("cell")], 0n]],
        [
          sym("if"),
          [sym("=="), sym("m"), 0n],
          [
            sym("let*"),
            [
              [sym("st_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 48n]]],
              [sym("src"), sym("i64"), [sym("call"), "rt_acr_dio_stat_fd", 0n, sym("st_i")]],
              [
                sym("fmt"),
                sym("i64"),
                [
                  sym("if"),
                  [sym("<"), sym("src"), 0n],
                  -1n,
                  [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st_i")], 0n], 61440n]
                ]
              ]
            ],
            [sym("set!"), sym("m"), 4n],
            [sym("if"), [sym("=="), sym("fmt"), 49152n], [sym("set!"), sym("m"), 3n]],
            [
              sym("if"),
              [sym("or"), [sym("=="), sym("fmt"), 4096n], [sym("=="), sym("fmt"), 8192n]],
              [
                sym("let"),
                [[sym("fl"), sym("i64"), [sym("sys"), sym("fcntl"), 0n, 3n, 0n]]],
                [
                  sym("if"),
                  [sym("and"), [sym(">="), sym("fl"), 0n], [sym("!="), [sym("and"), sym("fl"), 2048n], 0n]],
                  [sym("set!"), sym("m"), 2n],
                  [
                    sym("let"),
                    [
                      [
                        sym("nfd"),
                        sym("i64"),
                        [
                          sym("sys"),
                          sym("openat"),
                          -100n,
                          [sym("val->i64"), [sym("data"), "acr_d_dio_stdin_path"]],
                          526592n,
                          0n
                        ]
                      ]
                    ],
                    [
                      sym("if"),
                      [sym(">"), sym("nfd"), 0n],
                      [sym("set!"), sym("m"), [sym("or"), [sym("shl"), sym("nfd"), 8n], 2n]]
                    ]
                  ]
                ]
              ]
            ],
            [
              sym("if"),
              [
                sym("and"),
                [sym(">="), sym("fmt"), 0n],
                [sym("!="), sym("fmt"), 49152n],
                [sym("!="), sym("fmt"), 4096n],
                [sym("!="), sym("fmt"), 8192n]
              ],
              [sym("set!"), sym("m"), 1n]
            ],
            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("cell")], 0n, sym("m")]
          ]
        ],
        [sym("call-void"), "rt_spin_unlock", sym("lk")],
        [sym("ret"), sym("m")]
      ]
    ]
  ];
}

/** Emit byte reads, poisoning, and line extraction. */
// local
function xaAcrDioPoolLines(): unknown {
  return [
    [
      sym("routine"),
      "rt_acr_dio_stdin_read1",
      [[sym("bp"), sym("i64")], [sym("job"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("m"), sym("i64"), [sym("call"), "rt_acr_dio_stdin_mode"]],
          [sym("kind"), sym("i64"), [sym("and"), sym("m"), 255n]],
          [sym("fd"), sym("i64"), [sym("shr"), sym("m"), 8n]]
        ],
        [
          sym("while"),
          [sym("=="), 1n, 1n],
          [
            sym("if"),
            [sym("=="), sym("kind"), 4n],
            [
              sym("progn"),
              [
                sym("if"),
                [sym("=="), [sym("call"), "rt_acr_dio_wait_fd", 0n, 1n, sym("job")], 0n],
                [sym("ret"), -2n]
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
                  sym("if"),
                  [sym("=="), sym("kind"), 3n],
                  [sym("sys"), sym("recvfrom"), sym("fd"), sym("bp"), 1n, 64n, 0n, 0n],
                  [sym("sys"), sym("read"), sym("fd"), sym("bp"), 1n]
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
                  [sym("=="), [sym("call"), "rt_acr_dio_wait_fd", sym("fd"), 1n, sym("job")], 0n],
                  [sym("ret"), -2n]
                ],
                [sym("continue")]
              ]
            ],
            [sym("if"), [sym(">"), sym("rc"), 0n], [sym("ret"), 1n]],
            [sym("if"), [sym("=="), sym("rc"), 0n], [sym("ret"), 0n]],
            [sym("ret"), -1n]
          ]
        ],
        [sym("ret"), -1n]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_dio_rl_poison",
      [[sym("ctx"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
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
    ],
    [
      sym("routine"),
      "rt_acr_dio_fd_read_line",
      [
        [sym("fd"), sym("i64")],
        [sym("ctx"), sym("i64")],
        [sym("sb_rem"), sym("i64")],
        [sym("job"), sym("i64")]
      ],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [sym("and"), [sym(">="), sym("sb_rem"), 0n], [sym("u>"), 65536n, sym("sb_rem")]],
        [sym("progn"), [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88n, 2n], [sym("ret")]]
      ],
      [
        sym("let"),
        [[sym("buf"), sym("i64"), [sym("call"), "rt_w1s_mmap_anon", 65536n, 0n]]],
        [
          sym("if"),
          [sym("<="), sym("buf"), 0n],
          [sym("progn"), [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88n, 1n], [sym("ret")]]
        ],
        [
          sym("let"),
          [
            [sym("cap"), sym("i64"), 65536n],
            [sym("n"), sym("i64"), 0n],
            [sym("got"), sym("i64"), 0n],
            [sym("lim"), sym("i64"), 0n]
          ],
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
                    [sym("set!"), sym("lim"), [sym("call"), "rt_acr_dio_rl_lookahead", sym("fd"), sym("job")]],
                    [sym("break")]
                  ]
                ],
                [
                  sym("let"),
                  [[sym("ncap"), sym("i64"), [sym("shl"), sym("cap"), 1n]]],
                  [
                    sym("if"),
                    [
                      sym("and"),
                      [sym(">="), sym("sb_rem"), 0n],
                      [sym("u>"), [sym("+"), sym("cap"), sym("ncap")], sym("sb_rem")]
                    ],
                    [
                      sym("progn"),
                      [sym("sys-void"), sym("munmap"), sym("buf"), sym("cap")],
                      [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88n, 2n],
                      [sym("ret")]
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
                        [sym("sys-void"), sym("munmap"), sym("buf"), sym("cap")],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88n, 1n],
                        [sym("ret")]
                      ]
                    ],
                    [sym("call-void"), "rt_acr_dio_memcpy", sym("nbuf"), sym("buf"), sym("n")],
                    [sym("sys-void"), sym("munmap"), sym("buf"), sym("cap")],
                    [sym("set!"), sym("buf"), sym("nbuf")],
                    [sym("set!"), sym("cap"), sym("ncap")]
                  ]
                ]
              ]
            ],
            [
              sym("if"),
              [
                sym("and"),
                [sym("=="), [sym("and"), sym("n"), 4095n], 0n],
                [sym("!="), [sym("call"), "rt_acr_dio_cancelled", sym("job")], 0n]
              ],
              [sym("progn"), [sym("set!"), sym("got"), 0n], [sym("break")]]
            ],
            [
              sym("let"),
              [
                [
                  sym("rc"),
                  sym("i64"),
                  [
                    sym("if"),
                    [sym("=="), sym("ctx"), 0n],
                    [sym("call"), "rt_acr_dio_stdin_read1", [sym("+"), sym("buf"), sym("n")], sym("job")],
                    [sym("sys"), sym("read"), sym("fd"), [sym("+"), sym("buf"), sym("n")], 1n]
                  ]
                ]
              ],
              [
                sym("if"),
                [sym("=="), sym("rc"), -2n],
                [sym("progn"), [sym("set!"), sym("got"), 0n], [sym("break")]]
              ],
              [sym("if"), [sym("=="), sym("rc"), -4n], [sym("continue")]],
              [
                sym("if"),
                [sym("=="), sym("rc"), -11n],
                [
                  sym("progn"),
                  [
                    sym("if"),
                    [sym("=="), [sym("call"), "rt_acr_dio_wait_fd", sym("fd"), 1n, sym("job")], 0n],
                    [sym("progn"), [sym("set!"), sym("got"), 0n], [sym("break")]]
                  ],
                  [sym("continue")]
                ]
              ],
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
              [sym("sys-void"), sym("munmap"), sym("buf"), sym("cap")],
              [sym("call-void"), "rt_acr_dio_rl_poison", sym("ctx")],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88n, 3n],
              [sym("ret")]
            ]
          ],
          [sym("if"), [sym("=="), sym("lim"), 4n], [sym("set!"), sym("got"), 0n]],
          [
            sym("if"),
            [sym("=="), sym("got"), 0n],
            [
              sym("progn"),
              [sym("sys-void"), sym("munmap"), sym("buf"), sym("cap")],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 56n, 0n],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 64n, 0n],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 72n, 0n],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 80n, 0n],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88n, 0n],
              [sym("ret")]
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
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 56n, sym("buf")],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 64n, sym("n")],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 72n, sym("cap")],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 80n, 1n],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88n, 0n]
        ]
      ]
    ]
  ];
}

/** Emit the Darwin directory scan, which uses libSystem rather than getdents64. */
// local
function xaAcrDioReaddirApple(): unknown {
  return [
    sym("apple"),
    [
      sym("let"),
      [[sym("dirp"), sym("i64"), [sym("call-ext-raw"), "opendir", 0n, sym("cpath")]]],
      [
        sym("if"),
        [sym("=="), sym("dirp"), 0n],
        [
          sym("progn"),
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 56n, 0n],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 64n, 0n],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 72n, 0n],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88n, 1n],
          [sym("ret")]
        ]
      ],
      [
        sym("let"),
        [
          [sym("cap"), sym("i64"), 4096n],
          [sym("out"), sym("i64"), sym("scratch")],
          [sym("is_mmap"), sym("i64"), 0n],
          [sym("used"), sym("i64"), 0n]
        ],
        [
          sym("if"),
          [sym("=="), sym("out"), 0n],
          [
            sym("progn"),
            [sym("set!"), sym("out"), [sym("sys"), sym("mmap"), 0n, sym("cap"), 3n, 34n, -1n, 0n]],
            [
              sym("if"),
              [sym("or"), [sym("<="), sym("out"), 0n], [sym("u>"), sym("out"), -4096n]],
              [
                sym("progn"),
                [sym("call-ext-raw-void"), "closedir", 0n, sym("dirp")],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 56n, 0n],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 64n, 0n],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 72n, 0n],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88n, 1n],
                [sym("ret")]
              ]
            ],
            [sym("set!"), sym("is_mmap"), 1n]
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
                  sym("nlen"),
                  sym("i64"),
                  [sym("zext"), sym("i64"), [sym("load"), sym("i16"), [sym("i64->ptr"), sym("ent")], 18n]]
                ],
                [sym("name_p"), sym("i64"), [sym("+"), sym("ent"), 21n]],
                [sym("skip"), sym("i64"), 0n]
              ],
              [
                sym("if"),
                [
                  sym("and"),
                  [sym("=="), sym("nlen"), 1n],
                  [
                    sym("=="),
                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("name_p")], 0n]],
                    46n
                  ]
                ],
                [sym("set!"), sym("skip"), 1n]
              ],
              [
                sym("if"),
                [
                  sym("and"),
                  [sym("=="), sym("nlen"), 2n],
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
              ],
              [
                sym("if"),
                [sym("=="), sym("skip"), 0n],
                [
                  sym("let"),
                  [[sym("need"), sym("i64"), [sym("+"), [sym("+"), sym("used"), sym("nlen")], 1n]]],
                  [
                    sym("if"),
                    [sym("u>"), sym("need"), sym("cap")],
                    [
                      sym("let"),
                      [[sym("ncap"), sym("i64"), [sym("shl"), sym("cap"), 1n]]],
                      [
                        sym("while"),
                        [sym("u<"), sym("ncap"), sym("need")],
                        [sym("set!"), sym("ncap"), [sym("shl"), sym("ncap"), 1n]]
                      ],
                      [
                        sym("if"),
                        [sym("u>"), sym("ncap"), 268435456n],
                        [
                          sym("progn"),
                          [
                            sym("if"),
                            [sym("!="), sym("is_mmap"), 0n],
                            [sym("sys-void"), sym("munmap"), sym("out"), sym("cap")]
                          ],
                          [sym("call-ext-raw-void"), "closedir", 0n, sym("dirp")],
                          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 56n, 0n],
                          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 64n, 0n],
                          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 72n, 0n],
                          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88n, 1n],
                          [sym("ret")]
                        ]
                      ],
                      [
                        sym("let"),
                        [[sym("nout"), sym("i64"), [sym("sys"), sym("mmap"), 0n, sym("ncap"), 3n, 34n, -1n, 0n]]],
                        [
                          sym("if"),
                          [sym("or"), [sym("<="), sym("nout"), 0n], [sym("u>"), sym("nout"), -4096n]],
                          [
                            sym("progn"),
                            [
                              sym("if"),
                              [sym("!="), sym("is_mmap"), 0n],
                              [sym("sys-void"), sym("munmap"), sym("out"), sym("cap")]
                            ],
                            [sym("call-ext-raw-void"), "closedir", 0n, sym("dirp")],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 56n, 0n],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 64n, 0n],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 72n, 0n],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88n, 1n],
                            [sym("ret")]
                          ]
                        ],
                        [sym("call-void"), "rt_acr_dio_memcpy", sym("nout"), sym("out"), sym("used")],
                        [
                          sym("if"),
                          [sym("!="), sym("is_mmap"), 0n],
                          [sym("sys-void"), sym("munmap"), sym("out"), sym("cap")]
                        ],
                        [sym("set!"), sym("out"), sym("nout")],
                        [sym("set!"), sym("cap"), sym("ncap")],
                        [sym("set!"), sym("is_mmap"), 1n]
                      ]
                    ]
                  ],
                  [
                    sym("if"),
                    [sym(">"), sym("nlen"), 0n],
                    [
                      sym("call-void"),
                      "rt_acr_dio_memcpy",
                      [sym("+"), sym("out"), sym("used")],
                      sym("name_p"),
                      sym("nlen")
                    ]
                  ],
                  [
                    sym("store"),
                    sym("i8"),
                    [sym("i64->ptr"), [sym("+"), sym("out"), [sym("+"), sym("used"), sym("nlen")]]],
                    0n,
                    [sym("trunc"), sym("i8"), 0n]
                  ],
                  [sym("set!"), sym("used"), sym("need")]
                ]
              ]
            ]
          ]
        ],
        [sym("call-ext-raw-void"), "closedir", 0n, sym("dirp")],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 56n, sym("out")],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 64n, sym("used")],
        [
          sym("store"),
          sym("i64"),
          [sym("i64->ptr"), sym("job")],
          72n,
          [sym("if"), [sym("!="), sym("is_mmap"), 0n], sym("cap"), 0n]
        ],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88n, 0n],
        [sym("ret")]
      ]
    ]
  ];
}

/** Emit the getdents64 directory scan for the portable branch. */
// local
function xaAcrDioReaddirPortable(): unknown {
  return [sym("portable"), [sym("let*"), [
    [sym("oflags"), sym("i64"), [sym("if"), [sym("=="), [sym("arch-id")], 1n], 540672n, 589824n]],
    [sym("fd"), sym("i64"), [sym("sys"), sym("openat"), -100n, sym("cpath"), sym("oflags"), 0n]]
  ], [
    sym("if"),
    [sym("<"), sym("fd"), 0n],
    [
      sym("progn"),
      [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 56n, 0n],
      [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 64n, 0n],
      [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 72n, 0n],
      [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88n, 1n],
      [sym("ret")]
    ]
  ], [
    sym("let"),
    [
      [sym("dbuf"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 4096n]]],
      [sym("cap"), sym("i64"), 4096n],
      [sym("out"), sym("i64"), sym("scratch")],
      [sym("is_mmap"), sym("i64"), 0n],
      [sym("used"), sym("i64"), 0n]
    ],
    [
      sym("if"),
      [sym("=="), sym("out"), 0n],
      [
        sym("progn"),
        [sym("set!"), sym("out"), [sym("sys"), sym("mmap"), 0n, sym("cap"), 3n, 34n, -1n, 0n]],
        [
          sym("if"),
          [sym("or"), [sym("<="), sym("out"), 0n], [sym("u>"), sym("out"), -4096n]],
          [
            sym("progn"),
            [sym("sys-void"), sym("close"), sym("fd")],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 56n, 0n],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 64n, 0n],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 72n, 0n],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88n, 1n],
            [sym("ret")]
          ]
        ],
        [sym("set!"), sym("is_mmap"), 1n]
      ]
    ],
    [
      sym("while"),
      [sym("=="), 1n, 1n],
      [
        sym("let"),
        [[sym("nread"), sym("i64"), [sym("sys"), sym("getdents64"), sym("fd"), sym("dbuf"), 4096n]]],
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
                [sym("ent"), sym("i64"), [sym("+"), sym("dbuf"), sym("pos")]],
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
                    [[sym("nlen"), sym("i64"), 0n]],
                    [
                      sym("while"),
                      [
                        sym("!="),
                        [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("name_p")], sym("nlen")]],
                        0n
                      ],
                      [sym("set!"), sym("nlen"), [sym("+"), sym("nlen"), 1n]]
                    ],
                    [
                      sym("let"),
                      [[sym("need"), sym("i64"), [sym("+"), [sym("+"), sym("used"), sym("nlen")], 1n]]],
                      [
                        sym("if"),
                        [sym("u>"), sym("need"), sym("cap")],
                        [
                          sym("let"),
                          [[sym("ncap"), sym("i64"), [sym("shl"), sym("cap"), 1n]]],
                          [
                            sym("while"),
                            [sym("u<"), sym("ncap"), sym("need")],
                            [sym("set!"), sym("ncap"), [sym("shl"), sym("ncap"), 1n]]
                          ],
                          [
                            sym("if"),
                            [sym("u>"), sym("ncap"), 268435456n],
                            [
                              sym("progn"),
                              [sym("if"), [sym("!="), sym("is_mmap"), 0n], [sym("sys-void"), sym("munmap"), sym("out"), sym("cap")]],
                              [sym("sys-void"), sym("close"), sym("fd")],
                              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 56n, 0n],
                              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 64n, 0n],
                              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 72n, 0n],
                              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88n, 1n],
                              [sym("ret")]
                            ]
                          ],
                          [
                            sym("let"),
                            [[sym("nout"), sym("i64"), [sym("sys"), sym("mmap"), 0n, sym("ncap"), 3n, 34n, -1n, 0n]]],
                            [
                              sym("if"),
                              [sym("or"), [sym("<="), sym("nout"), 0n], [sym("u>"), sym("nout"), -4096n]],
                              [sym("progn"), [sym("if"), [sym("!="), sym("is_mmap"), 0n], [sym("sys-void"), sym("munmap"), sym("out"), sym("cap")]], [sym("sys-void"), sym("close"), sym("fd")], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 56n, 0n], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 64n, 0n], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 72n, 0n], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88n, 1n], [sym("ret")]]
                            ],
                            [sym("call-void"), "rt_acr_dio_memcpy", sym("nout"), sym("out"), sym("used")],
                            [
                              sym("if"),
                              [sym("!="), sym("is_mmap"), 0n],
                              [sym("sys-void"), sym("munmap"), sym("out"), sym("cap")]
                            ],
                            [sym("set!"), sym("out"), sym("nout")],
                            [sym("set!"), sym("cap"), sym("ncap")],
                            [sym("set!"), sym("is_mmap"), 1n]
                          ]
                        ]
                      ]
                    ],
                    [
                      sym("call-void"),
                      "rt_acr_dio_memcpy",
                      [sym("+"), sym("out"), sym("used")],
                      sym("name_p"),
                      [sym("+"), sym("nlen"), 1n]
                    ],
                    [sym("set!"), sym("used"), [sym("+"), [sym("+"), sym("used"), sym("nlen")], 1n]]
                  ]
                ]
              ]
            ]
          ]
        ]
      ]
    ],
    [sym("sys-void"), sym("close"), sym("fd")],
    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 56n, sym("out")],
    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 64n, sym("used")],
    [
      sym("store"),
      sym("i64"),
      [sym("i64->ptr"), sym("job")],
      72n,
      [sym("if"), [sym("!="), sym("is_mmap"), 0n], sym("cap"), 0n]
    ],
    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88n, 0n]
  ]]];
}

/** Emit the directory job with both target branches in the original impl. */
// local
function xaAcrDioPoolReaddir(): unknown {
  return [[sym("routine"), "rt_acr_dio_exec_readdir", [[sym("cpath"), sym("i64")], [sym("scratch"), sym("i64")], [sym("job"), sym("i64")]], sym("->"), null, [sym("attrs"), sym("noguard")], [sym("impl"), xaAcrDioReaddirApple(), xaAcrDioReaddirPortable()]]];
}

/** Emit cleanup for macOS image-activation failure. */
// local
function xaAcrDioPoolExecFailure(): unknown {
  return [
    [
      sym("routine"),
      "rt_acr_dio_exec_fail_job",
      [
        [sym("job"), sym("i64")],
        [sym("cmd0"), sym("i64")],
        [sym("in_rd"), sym("i64")],
        [sym("in_wr"), sym("i64")],
        [sym("out_rd"), sym("i64")],
        [sym("out_wr"), sym("i64")],
        [sym("err_rd"), sym("i64")],
        [sym("err_wr"), sym("i64")]
      ],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [sym("sys-void"), sym("close"), sym("in_rd")],
      [sym("sys-void"), sym("close"), sym("in_wr")],
      [sym("sys-void"), sym("close"), sym("out_rd")],
      [sym("sys-void"), sym("close"), sym("out_wr")],
      [sym("sys-void"), sym("close"), sym("err_rd")],
      [sym("sys-void"), sym("close"), sym("err_wr")],
      [
        sym("let"),
        [
          [sym("ob"), sym("i64"), [sym("call"), "rt_w1s_mmap_anon", 65536n, 0n]],
          [sym("eb"), sym("i64"), [sym("call"), "rt_w1s_mmap_anon", 65536n, 0n]]
        ],
        [
          sym("if"),
          [sym("or"), [sym("<="), sym("ob"), 0n], [sym("<="), sym("eb"), 0n]],
          [
            sym("progn"),
            [sym("if"), [sym(">"), sym("ob"), 0n], [sym("sys-void"), sym("munmap"), sym("ob"), 65536n]],
            [sym("if"), [sym(">"), sym("eb"), 0n], [sym("sys-void"), sym("munmap"), sym("eb"), 65536n]],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88n, 1n],
            [sym("ret")]
          ]
        ],
        [
          sym("let"),
          [
            [sym("el"), sym("i64"), [sym("call"), "rt_w1s_exec_fail_text", sym("eb"), 65536n, sym("cmd0")]],
            [sym("jp"), sym("ptr"), [sym("i64->ptr"), sym("job")]]
          ],
          [sym("store"), sym("i64"), sym("jp"), 56n, 127n],
          [sym("store"), sym("i64"), sym("jp"), 64n, sym("ob")],
          [sym("store"), sym("i64"), sym("jp"), 72n, 0n],
          [sym("store"), sym("i64"), sym("jp"), 80n, 65536n],
          [sym("store"), sym("i64"), sym("jp"), 96n, sym("eb")],
          [sym("store"), sym("i64"), sym("jp"), 104n, sym("el")],
          [sym("store"), sym("i64"), sym("jp"), 112n, 65536n],
          [sym("store"), sym("i64"), sym("jp"), 88n, 0n]
        ]
      ]
    ]
  ];
}

/** Emit the parent-side pipe polling, result collection, and child reaping. */
// local
function xaAcrDioExecCapture(): unknown {
  return [sym("let"), [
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
    [sym("blocked"), sym("i64"), 0n],
    [sym("scnt"), sym("i64"), [sym("sym-addr"), "acr_dio_slow"]],
    [sym("pfd"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 24n]]],
    [sym("ts"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 16n]]],
    [sym("wst"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8n]]]
  ], [
    sym("if"),
    [sym(">"), sym("sin_len"), 0n],
    [
      sym("progn"),
      [sym("sys-void"), sym("fcntl"), sym("in_wr"), 4n, 2048n],
      [sym("set!"), sym("in_open"), 1n]
    ],
    [sym("sys-void"), sym("close"), sym("in_wr")]
  ], [
    sym("if"),
    [sym("or"), [sym("<="), sym("out_buf"), 0n], [sym("<="), sym("err_buf"), 0n]],
    [sym("set!"), sym("grow_rc"), -1n],
    [
      sym("while"),
      [sym("!="), [sym("or"), [sym("or"), sym("out_open"), sym("err_open")], sym("in_open")], 0n],
      [sym("if"), [sym("!="), [sym("call"), "rt_acr_dio_cancelled", sym("job")], 0n], [sym("break")]],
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
      [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ts")], 0n, 0n],
      [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ts")], 8n, 20000000n],
      [
        sym("let"),
        [[sym("prc"), sym("i64"), [sym("sys"), sym("ppoll"), sym("pfd"), 3n, sym("ts"), 0n, 8n]]],
        [sym("if"), [sym("=="), sym("prc"), -4n], [sym("continue")]],
        [sym("if"), [sym("<"), sym("prc"), 0n], [sym("break")]],
        [
          sym("if"),
          [sym("=="), sym("prc"), 0n],
          [
            sym("progn"),
            [
              sym("if"),
              [sym("=="), sym("blocked"), 0n],
              [
                sym("progn"),
                [sym("set!"), sym("blocked"), 1n],
                [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("scnt")], 0n, 1n]
              ]
            ],
            [sym("call-void"), "rt_acr_dio_blocked_maybe_grow"],
            [sym("continue")]
          ]
        ],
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
                    [sym("sys"), sym("write"), sym("in_wr"), [sym("+"), sym("in_buf"), sym("sin_off")], sym("rem_in")]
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
                    [
                      sym("call"),
                      "rt_acr_dio_grow_buf",
                      sym("out_buf"),
                      sym("out_used"),
                      sym("out_cap"),
                      sym("err_cap"),
                      sym("sb_rem")
                    ]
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
                    [
                      sym("call"),
                      "rt_acr_dio_grow_buf",
                      sym("err_buf"),
                      sym("err_used"),
                      sym("err_cap"),
                      sym("out_cap"),
                      sym("sb_rem")
                    ]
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
    ]
  ], [
    sym("if"),
    [sym("!="), sym("blocked"), 0n],
    [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("scnt")], 0n, -1n]
  ], [sym("if"), [sym("!="), sym("in_open"), 0n], [sym("sys-void"), sym("close"), sym("in_wr")]], [sym("if"), [sym("!="), sym("out_open"), 0n], [sym("sys-void"), sym("close"), sym("out_rd")]], [sym("if"), [sym("!="), sym("err_open"), 0n], [sym("sys-void"), sym("close"), sym("err_rd")]], [
    sym("if"),
    [sym("<"), sym("grow_rc"), 0n],
    [
      sym("progn"),
      [sym("sys-void"), sym("kill"), sym("pid"), 9n],
      [sym("call"), "rt_acr_dio_reap_child", sym("job"), sym("pid"), sym("wst"), -1n],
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
        sym("store"),
        sym("i64"),
        [sym("i64->ptr"), sym("job")],
        88n,
        [sym("if"), [sym("=="), sym("grow_rc"), -2n], 2n, 1n]
      ],
      [sym("ret")]
    ]
  ], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("wst")], 0n, 0n], [sym("call"), "rt_acr_dio_reap_child", sym("job"), sym("pid"), sym("wst"), -1n], [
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
    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 56n, sym("code")],
    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 64n, sym("out_buf")],
    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 72n, sym("out_used")],
    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 80n, sym("out_cap")],
    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88n, 0n],
    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 96n, sym("err_buf")],
    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 104n, sym("err_used")],
    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 112n, sym("err_cap")]
  ]];
}

/** Emit the sys-exec worker path with capture in the original parent scope. */
// local
function xaAcrDioPoolExec(): unknown {
  return [[sym("routine"), "rt_acr_dio_exec_sys_exec", [[sym("job"), sym("i64")]], sym("->"), null, [sym("attrs"), sym("noguard")], [sym("let*"), [[sym("av_buf"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 24n]], [sym("in_buf"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 32n]], [sym("sin_len"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 40n]], [sym("sb_rem"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 48n]], [sym("p1"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8n]]], [sym("p2"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8n]]], [sym("p3"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8n]]], [sym("r1"), sym("i64"), [sym("sys"), sym("pipe2"), sym("p1"), 524288n]]], [sym("if"), [sym("<"), sym("r1"), 0n], [sym("progn"), [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88n, 1n], [sym("ret")]]], [sym("let"), [[sym("r2"), sym("i64"), [sym("sys"), sym("pipe2"), sym("p2"), 524288n]]], [sym("if"), [sym("<"), sym("r2"), 0n], [sym("progn"), [sym("sys-void"), sym("close"), [sym("sext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("p1")], 0n]]], [sym("sys-void"), sym("close"), [sym("sext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("p1")], 4n]]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88n, 1n], [sym("ret")]]]], [sym("let"), [[sym("r3"), sym("i64"), [sym("sys"), sym("pipe2"), sym("p3"), 524288n]]], [sym("if"), [sym("<"), sym("r3"), 0n], [sym("progn"), [sym("sys-void"), sym("close"), [sym("sext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("p1")], 0n]]], [sym("sys-void"), sym("close"), [sym("sext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("p1")], 4n]]], [sym("sys-void"), sym("close"), [sym("sext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("p2")], 0n]]], [sym("sys-void"), sym("close"), [sym("sext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("p2")], 4n]]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88n, 1n], [sym("ret")]]]], [sym("let*"), [[sym("in_rd"), sym("i64"), [sym("sext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("p1")], 0n]]], [sym("in_wr"), sym("i64"), [sym("sext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("p1")], 4n]]], [sym("out_rd"), sym("i64"), [sym("sext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("p2")], 0n]]], [sym("out_wr"), sym("i64"), [sym("sext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("p2")], 4n]]], [sym("err_rd"), sym("i64"), [sym("sext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("p3")], 0n]]], [sym("err_wr"), sym("i64"), [sym("sext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("p3")], 4n]]], [sym("pid"), sym("i64"), [sym("sys"), sym("clone"), 17n, 0n, 0n, 0n, 0n]]], [sym("impl"), [sym("darwin"), [sym("let"), [[sym("cmd0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("av_buf")], 0n]]], [sym("set!"), sym("pid"), [sym("call"), "rt_pal_spawn_exec_search", sym("cmd0"), sym("av_buf"), 0n, sym("in_rd"), sym("out_wr"), sym("err_wr")]], [sym("if"), [sym("!="), [sym("call"), "rt_w1s_exec_fail_p", sym("pid")], 0n], [sym("progn"), [sym("call-void"), "rt_acr_dio_exec_fail_job", sym("job"), sym("cmd0"), sym("in_rd"), sym("in_wr"), sym("out_rd"), sym("out_wr"), sym("err_rd"), sym("err_wr")], [sym("ret")]]]]], [sym("portable")]], [sym("if"), [sym("<"), sym("pid"), 0n], [sym("progn"), [sym("sys-void"), sym("close"), sym("in_rd")], [sym("sys-void"), sym("close"), sym("in_wr")], [sym("sys-void"), sym("close"), sym("out_rd")], [sym("sys-void"), sym("close"), sym("out_wr")], [sym("sys-void"), sym("close"), sym("err_rd")], [sym("sys-void"), sym("close"), sym("err_wr")], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88n, 1n], [sym("ret")]]], [sym("if"), [sym("=="), sym("pid"), 0n], [sym("let"), [[sym("cmd0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("av_buf")], 0n]], [sym("envp"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_cli_envp"]], 0n]], [sym("pbuf"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 512n]]]], [sym("call-void"), "rt_w1s_sig_dfl_child"], [sym("if"), [sym("!="), sym("in_rd"), 0n], [sym("sys-void"), sym("dup3"), sym("in_rd"), 0n, 0n], [sym("sys-void"), sym("fcntl"), 0n, 2n, 0n]], [sym("if"), [sym("!="), sym("out_wr"), 1n], [sym("sys-void"), sym("dup3"), sym("out_wr"), 1n, 0n], [sym("sys-void"), sym("fcntl"), 1n, 2n, 0n]], [sym("if"), [sym("!="), sym("err_wr"), 2n], [sym("sys-void"), sym("dup3"), sym("err_wr"), 2n, 0n], [sym("sys-void"), sym("fcntl"), 2n, 2n, 0n]], [sym("call-void"), "rt_w1s_close_gt2", sym("in_rd")], [sym("call-void"), "rt_w1s_close_gt2", sym("in_wr")], [sym("call-void"), "rt_w1s_close_gt2", sym("out_rd")], [sym("call-void"), "rt_w1s_close_gt2", sym("out_wr")], [sym("call-void"), "rt_w1s_close_gt2", sym("err_rd")], [sym("call-void"), "rt_w1s_close_gt2", sym("err_wr")], [sym("let"), [[sym("has_slash"), sym("i64"), 0n], [sym("clen"), sym("i64"), 0n]], [sym("while"), [sym("and"), [sym("<"), sym("clen"), 480n], [sym("!="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("cmd0")], sym("clen")]], 0n]], [sym("if"), [sym("=="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("cmd0")], sym("clen")]], 47n], [sym("set!"), sym("has_slash"), 1n]], [sym("set!"), sym("clen"), [sym("+"), sym("clen"), 1n]]], [sym("if"), [sym("!="), sym("has_slash"), 0n], [sym("sys-void"), sym("execve"), sym("cmd0"), sym("av_buf"), sym("envp")], [sym("if"), [sym(">"), sym("clen"), 0n], [sym("progn"), [sym("call-void"), "rt_w1s_exec_try_pfx", [sym("data"), "acr_d_dio_usrbin"], sym("cmd0"), sym("pbuf"), sym("av_buf"), sym("envp")], [sym("call-void"), "rt_w1s_exec_try_pfx", [sym("data"), "acr_d_dio_bin"], sym("cmd0"), sym("pbuf"), sym("av_buf"), sym("envp")], [sym("call-void"), "rt_w1s_exec_try_pfx", [sym("data"), "acr_d_dio_usrlocbin"], sym("cmd0"), sym("pbuf"), sym("av_buf"), sym("envp")]]]], [sym("call-void"), "rt_write_cstr", 2n, [sym("data"), "acr_d_dio_sexec_pre"]], [sym("call-void"), "rt_write_all", 2n, sym("cmd0"), sym("clen")], [sym("if"), [sym("!="), sym("has_slash"), 0n], [sym("call-void"), "rt_write_cstr", 2n, [sym("data"), "acr_d_dio_sexec_post2"]], [sym("call-void"), "rt_write_cstr", 2n, [sym("data"), "acr_d_dio_sexec_post"]]], [sym("call-void"), "rt_write_cstr", 2n, [sym("data"), "acr_d_dio_nl"]], [sym("sys-void"), sym("exit_group"), 127n]]]], [sym("call"), "rt_acr_dio_publish_child", sym("job"), sym("pid")], [sym("sys-void"), sym("close"), sym("in_rd")], [sym("sys-void"), sym("close"), sym("out_wr")], [sym("sys-void"), sym("close"), sym("err_wr")], xaAcrDioExecCapture()]]]];
}

/** Emit child PID publication, cancellation checks, and reaping. */
// local
function xaAcrDioPoolChildState(): unknown {
  return [
    [
      sym("routine"),
      "rt_acr_dio_publish_child",
      [[sym("job"), sym("i64")], [sym("pid"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("act"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 8n]],
          [sym("mlk"), sym("i64"), [sym("+"), sym("act"), 64n]],
          [sym("marked"), sym("i64"), 0n]
        ],
        [sym("call-void"), "rt_spin_lock", sym("mlk")],
        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("job")], 120n, sym("pid")],
        [
          sym("if"),
          [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("act")], 192n], 2n],
          [sym("set!"), sym("marked"), 1n]
        ],
        [sym("call-void"), "rt_spin_unlock", sym("mlk")],
        [sym("if"), [sym("!="), sym("marked"), 0n], [sym("sys-void"), sym("kill"), sym("pid"), 9n]],
        [sym("ret"), sym("marked")]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_dio_cancelled",
      [[sym("job"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("act"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 8n]]],
        [sym("if"), [sym("=="), sym("act"), 0n], [sym("ret"), 0n]],
        [
          sym("ret"),
          [
            sym("if"),
            [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("act")], 192n], 2n],
            1n,
            0n
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_dio_unpublish_child",
      [[sym("job"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("job")], 120n, -1n],
      [
        sym("let"),
        [[sym("act"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 8n]]],
        [
          sym("if"),
          [sym("!="), sym("act"), 0n],
          [
            sym("let"),
            [[sym("mlk"), sym("i64"), [sym("+"), sym("act"), 64n]]],
            [sym("call-void"), "rt_spin_lock", sym("mlk")],
            [sym("call-void"), "rt_spin_unlock", sym("mlk")]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_dio_reap_child",
      [
        [sym("job"), sym("i64")],
        [sym("pid"), sym("i64")],
        [sym("wst"), sym("i64")],
        [sym("slot"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("si"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 128n]]], [sym("wrc"), sym("i64"), 0n]],
        [
          sym("impl"),
          [
            sym("apple"),
            [sym("store"), sym("i32"), [sym("i64->ptr"), sym("si")], 0n, [sym("trunc"), sym("i32"), 0n]],
            [sym("store"), sym("i32"), [sym("i64->ptr"), sym("si")], 12n, [sym("trunc"), sym("i32"), 0n]],
            [
              sym("let"),
              [[sym("nh"), sym("i64"), [sym("call"), "rt_pal_waitid_exited_nowait_nohang", sym("pid"), sym("si")]]],
              [
                sym("if"),
                [
                  sym("or"),
                  [sym("=="), sym("nh"), -4n],
                  [
                    sym("and"),
                    [sym("=="), sym("nh"), 0n],
                    [
                      sym("=="),
                      [sym("load"), sym("i32"), [sym("i64->ptr"), sym("si")], 12n],
                      [sym("trunc"), sym("i32"), 0n]
                    ]
                  ]
                ],
                [
                  sym("let"),
                  [[sym("scnt"), sym("i64"), [sym("sym-addr"), "acr_dio_slow"]]],
                  [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("scnt")], 0n, 1n],
                  [sym("call-void"), "rt_acr_dio_blocked_maybe_grow"],
                  [
                    sym("while"),
                    [sym("=="), [sym("call"), "rt_pal_waitid_exited_nowait", sym("pid"), sym("si")], -4n],
                    [sym("set!"), sym("pid"), sym("pid")]
                  ],
                  [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("scnt")], 0n, -1n]
                ]
              ]
            ]
          ],
          [
            sym("portable"),
            [sym("store"), sym("i32"), [sym("i64->ptr"), sym("si")], 0n, [sym("trunc"), sym("i32"), 0n]],
            [
              sym("let"),
              [[sym("nh"), sym("i64"), [sym("sys"), sym("waitid"), 1n, sym("pid"), sym("si"), 16777221n, 0n]]],
              [
                sym("if"),
                [
                  sym("or"),
                  [sym("=="), sym("nh"), -4n],
                  [
                    sym("and"),
                    [sym("=="), sym("nh"), 0n],
                    [
                      sym("=="),
                      [sym("load"), sym("i32"), [sym("i64->ptr"), sym("si")], 0n],
                      [sym("trunc"), sym("i32"), 0n]
                    ]
                  ]
                ],
                [
                  sym("let"),
                  [[sym("scnt"), sym("i64"), [sym("sym-addr"), "acr_dio_slow"]]],
                  [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("scnt")], 0n, 1n],
                  [sym("call-void"), "rt_acr_dio_blocked_maybe_grow"],
                  [
                    sym("while"),
                    [sym("=="), [sym("sys"), sym("waitid"), 1n, sym("pid"), sym("si"), 16777220n, 0n], -4n],
                    [sym("set!"), sym("pid"), sym("pid")]
                  ],
                  [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("scnt")], 0n, -1n]
                ]
              ]
            ]
          ]
        ],
        [sym("call-void"), "rt_acr_dio_unpublish_child", sym("job")],
        [
          sym("if"),
          [sym(">="), sym("slot"), 0n],
          [
            sym("let"),
            [
              [
                sym("ref_addr"),
                sym("i64"),
                [sym("+"), [sym("sym-addr"), "acr_dio_proc_refs"], [sym("shl"), sym("slot"), 3n]]
              ],
              [sym("ts"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 16n]]]
            ],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ts")], 0n, 0n],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ts")], 8n, 1000000n],
            [
              sym("while"),
              [sym(">"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("ref_addr")], 0n], 0n],
              [sym("sys-void"), sym("nanosleep"), sym("ts"), 0n]
            ]
          ]
        ],
        [
          sym("while"),
          [sym("=="), 1n, 1n],
          [sym("set!"), sym("wrc"), [sym("sys"), sym("wait4"), sym("pid"), sym("wst"), 0n, 0n]],
          [sym("if"), [sym("!="), sym("wrc"), -4n], [sym("break")]]
        ],
        [sym("ret"), sym("wrc")]
      ]
    ]
  ];
}

/** Emit the worker-side proc-spawn operation. */
// local
function xaAcrDioPoolProcSpawn(): unknown {
  return [[sym("routine"), "rt_acr_dio_exec_proc_spawn", [[sym("job"), sym("i64")]], sym("->"), null, [sym("attrs"), sym("noguard")], [sym("let"), [
    [sym("av_buf"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 24n]],
    [sym("slot_idx"), sym("i64"), -1n],
    [sym("handle_i"), sym("i64"), 0n],
    [sym("tab"), sym("i64"), [sym("sym-addr"), "rt_proc_tab"]]
  ], [sym("call-void"), "rt_w1s_proc_lock"], [
    sym("let"),
    [[sym("i"), sym("i64"), 0n]],
    [
      sym("while"),
      [sym("<"), sym("i"), 64n],
      [
        sym("if"),
        [
          sym("=="),
          [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tab"), [sym("shl"), sym("i"), 5n]]], 0n],
          0n
        ],
        [sym("progn"), [sym("set!"), sym("slot_idx"), sym("i")], [sym("break")]]
      ],
      [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
    ]
  ], [
    sym("if"),
    [sym("<"), sym("slot_idx"), 0n],
    [
      sym("progn"),
      [sym("call-void"), "rt_w1s_proc_unlock"],
      [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88n, 4n],
      [sym("ret")]
    ]
  ], [
    sym("let*"),
    [
      [sym("gp"), sym("ptr"), [sym("i64->ptr"), [sym("sym-addr"), "rt_proc_generation"]]],
      [sym("gen"), sym("i64"), [sym("load"), sym("i64"), sym("gp"), 0n]]
    ],
    [
      sym("if"),
      [sym("u>="), sym("gen"), 281474976710655n],
      [
        sym("progn"),
        [sym("call-void"), "rt_w1s_proc_unlock"],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88n, 4n],
        [sym("ret")]
      ]
    ],
    [sym("set!"), sym("gen"), [sym("+"), sym("gen"), 1n]],
    [sym("store"), sym("i64"), sym("gp"), 0n, sym("gen")],
    [sym("set!"), sym("handle_i"), [sym("or"), [sym("shl"), sym("gen"), 6n], sym("slot_idx")]],
    [
      sym("let"),
      [
        [
          sym("sp"),
          sym("ptr"),
          [sym("i64->ptr"), [sym("+"), sym("tab"), [sym("shl"), sym("slot_idx"), 5n]]]
        ]
      ],
      [sym("store"), sym("i64"), sym("sp"), 0n, -1n],
      [sym("store"), sym("i64"), sym("sp"), 8n, 0n],
      [sym("store"), sym("i64"), sym("sp"), 16n, -1n],
      [sym("store"), sym("i64"), sym("sp"), 24n, -1n]
    ]
  ], [sym("call-void"), "rt_w1s_proc_unlock"], [
    sym("let*"),
    [
      [sym("p_in"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8n]]],
      [sym("p_out"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8n]]],
      [sym("r1"), sym("i64"), [sym("sys"), sym("pipe2"), sym("p_in"), 524288n]]
    ],
    [
      sym("if"),
      [sym("<"), sym("r1"), 0n],
      [
        sym("progn"),
        [sym("call-void"), "rt_w1s_proc_lock"],
        [
          sym("store"),
          sym("i64"),
          [sym("i64->ptr"), [sym("+"), sym("tab"), [sym("shl"), sym("slot_idx"), 5n]]],
          0n,
          0n
        ],
        [sym("call-void"), "rt_w1s_proc_unlock"],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88n, 1n],
        [sym("ret")]
      ]
    ],
    [
      sym("let"),
      [[sym("r2"), sym("i64"), [sym("sys"), sym("pipe2"), sym("p_out"), 524288n]]],
      [
        sym("if"),
        [sym("<"), sym("r2"), 0n],
        [
          sym("progn"),
          [
            sym("sys-void"),
            sym("close"),
            [sym("sext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("p_in")], 0n]]
          ],
          [
            sym("sys-void"),
            sym("close"),
            [sym("sext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("p_in")], 4n]]
          ],
          [sym("call-void"), "rt_w1s_proc_lock"],
          [
            sym("store"),
            sym("i64"),
            [sym("i64->ptr"), [sym("+"), sym("tab"), [sym("shl"), sym("slot_idx"), 5n]]],
            0n,
            0n
          ],
          [sym("call-void"), "rt_w1s_proc_unlock"],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88n, 1n],
          [sym("ret")]
        ]
      ]
    ],
    [
      sym("let*"),
      [
        [
          sym("in_rd"),
          sym("i64"),
          [sym("sext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("p_in")], 0n]]
        ],
        [
          sym("in_wr"),
          sym("i64"),
          [sym("sext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("p_in")], 4n]]
        ],
        [
          sym("out_rd"),
          sym("i64"),
          [sym("sext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("p_out")], 0n]]
        ],
        [
          sym("out_wr"),
          sym("i64"),
          [sym("sext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("p_out")], 4n]]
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
              0n,
              sym("in_rd"),
              sym("out_wr"),
              -1n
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
          [sym("call-void"), "rt_w1s_proc_lock"],
          [
            sym("store"),
            sym("i64"),
            [sym("i64->ptr"), [sym("+"), sym("tab"), [sym("shl"), sym("slot_idx"), 5n]]],
            0n,
            0n
          ],
          [sym("call-void"), "rt_w1s_proc_unlock"],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88n, 1n],
          [sym("ret")]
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
            [sym("sys-void"), sym("dup3"), sym("in_rd"), 0n, 0n]
          ],
          [
            sym("if"),
            [sym("=="), sym("out_wr"), 1n],
            [sym("sys-void"), sym("fcntl"), 1n, 2n, 0n],
            [sym("sys-void"), sym("dup3"), sym("out_wr"), 1n, 0n]
          ],
          [sym("call-void"), "rt_w1s_close_gt2", sym("in_rd")],
          [sym("call-void"), "rt_w1s_close_gt2", sym("in_wr")],
          [sym("call-void"), "rt_w1s_close_gt2", sym("out_rd")],
          [sym("call-void"), "rt_w1s_close_gt2", sym("out_wr")],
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
                    [sym("data"), "acr_d_dio_usrbin"],
                    sym("cmd0"),
                    sym("pbuf"),
                    sym("av_buf"),
                    sym("envp")
                  ],
                  [
                    sym("call-void"),
                    "rt_w1s_exec_try_pfx",
                    [sym("data"), "acr_d_dio_bin"],
                    sym("cmd0"),
                    sym("pbuf"),
                    sym("av_buf"),
                    sym("envp")
                  ],
                  [
                    sym("call-void"),
                    "rt_w1s_exec_try_pfx",
                    [sym("data"), "acr_d_dio_usrlocbin"],
                    sym("cmd0"),
                    sym("pbuf"),
                    sym("av_buf"),
                    sym("envp")
                  ]
                ]
              ]
            ],
            [sym("call-void"), "rt_write_cstr", 2n, [sym("data"), "acr_d_dio_pspawn_pre"]],
            [sym("call-void"), "rt_write_all", 2n, sym("cmd0"), sym("clen")],
            [
              sym("if"),
              [sym("!="), sym("has_slash"), 0n],
              [sym("call-void"), "rt_write_cstr", 2n, [sym("data"), "acr_d_dio_sexec_post2"]],
              [sym("call-void"), "rt_write_cstr", 2n, [sym("data"), "acr_d_dio_sexec_post"]]
            ],
            [sym("call-void"), "rt_write_cstr", 2n, [sym("data"), "acr_d_dio_nl"]],
            [sym("sys-void"), sym("exit_group"), 127n]
          ]
        ]
      ],
      [sym("sys-void"), sym("close"), sym("in_rd")],
      [sym("sys-void"), sym("close"), sym("out_wr")],
      [sym("sys-void"), sym("fcntl"), sym("in_wr"), 4n, 2048n],
      [sym("sys-void"), sym("fcntl"), sym("out_rd"), 4n, 2048n],
      [sym("call-void"), "rt_w1s_proc_lock"],
      [
        sym("let"),
        [
          [
            sym("sp"),
            sym("ptr"),
            [sym("i64->ptr"), [sym("+"), sym("tab"), [sym("shl"), sym("slot_idx"), 5n]]]
          ]
        ],
        [sym("store"), sym("i64"), sym("sp"), 8n, sym("pid")],
        [sym("store"), sym("i64"), sym("sp"), 16n, sym("in_wr")],
        [sym("store"), sym("i64"), sym("sp"), 24n, sym("out_rd")],
        [sym("store"), sym("i64"), sym("sp"), 0n, sym("handle_i")],
        [
          sym("xadd"),
          sym("i64"),
          [
            sym("i64->ptr"),
            [sym("+"), [sym("sym-addr"), "acr_dio_proc_refs"], [sym("shl"), sym("slot_idx"), 3n]]
          ],
          0n,
          1n
        ]
      ],
      [sym("call-void"), "rt_w1s_proc_unlock"],
      [sym("call"), "rt_acr_dio_publish_child", sym("job"), sym("pid")],
      [sym("call-void"), "rt_acr_dio_unpublish_child", sym("job")],
      [
        sym("xadd"),
        sym("i64"),
        [
          sym("i64->ptr"),
          [sym("+"), [sym("sym-addr"), "acr_dio_proc_refs"], [sym("shl"), sym("slot_idx"), 3n]]
        ],
        0n,
        -1n
      ],
      [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 56n, sym("handle_i")],
      [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88n, 0n],
      [
        sym("if"),
        [sym("!="), [sym("call"), "rt_acr_dio_cancelled", sym("job")], 0n],
        [
          sym("progn"),
          [sym("call-void"), "rt_acr_dio_cancel_proc", sym("job"), sym("handle_i")],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 56n, 0n],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88n, 6n]
        ]
      ]
    ]
  ]]]];
}

/** Emit worker operations that read and write subprocess pipes. */
// local
function xaAcrDioPoolProcPipes(): unknown {
  return [
    [
      sym("routine"),
      "rt_acr_dio_exec_proc_write",
      [[sym("job"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("hi"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 24n]],
          [sym("dbuf"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 32n]],
          [sym("dlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 40n]],
          [sym("slot"), sym("i64"), [sym("and"), sym("hi"), 63n]],
          [
            sym("sp_i"),
            sym("i64"),
            [sym("+"), [sym("sym-addr"), "rt_proc_tab"], [sym("shl"), sym("slot"), 5n]]
          ]
        ],
        [
          sym("if"),
          [sym("<"), sym("dlen"), 0n],
          [
            sym("progn"),
            [sym("call-void"), "rt_w1s_proc_lock"],
            [
              sym("if"),
              [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sp_i")], 0n], sym("hi")],
              [
                sym("progn"),
                [sym("call-void"), "rt_w1s_proc_unlock"],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88n, 5n],
                [sym("ret")]
              ]
            ],
            [
              sym("let"),
              [[sym("old_fd"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sp_i")], 16n]]],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sp_i")], 16n, -1n],
              [sym("call-void"), "rt_w1s_proc_unlock"],
              [sym("if"), [sym(">="), sym("old_fd"), 0n], [sym("sys-void"), sym("close"), sym("old_fd")]],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88n, 0n],
              [sym("ret")]
            ]
          ]
        ],
        [sym("call-void"), "rt_w1s_proc_lock"],
        [
          sym("if"),
          [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sp_i")], 0n], sym("hi")],
          [
            sym("progn"),
            [sym("call-void"), "rt_w1s_proc_unlock"],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88n, 5n],
            [sym("ret")]
          ]
        ],
        [
          sym("let"),
          [
            [sym("fd"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sp_i")], 16n]],
            [sym("pid"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sp_i")], 8n]]
          ],
          [
            sym("if"),
            [sym("<"), sym("fd"), 0n],
            [
              sym("progn"),
              [sym("call-void"), "rt_w1s_proc_unlock"],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88n, 1n],
              [sym("ret")]
            ]
          ],
          [
            sym("let"),
            [[sym("dupfd"), sym("i64"), [sym("sys"), sym("fcntl"), sym("fd"), 1030n, 0n]]],
            [
              sym("if"),
              [sym("<"), sym("dupfd"), 0n],
              [
                sym("progn"),
                [sym("call-void"), "rt_w1s_proc_unlock"],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88n, 1n],
                [sym("ret")]
              ]
            ],
            [
              sym("xadd"),
              sym("i64"),
              [sym("i64->ptr"), [sym("+"), [sym("sym-addr"), "acr_dio_proc_refs"], [sym("shl"), sym("slot"), 3n]]],
              0n,
              1n
            ],
            [sym("call-void"), "rt_w1s_proc_unlock"],
            [sym("call"), "rt_acr_dio_publish_child", sym("job"), sym("pid")],
            [
              sym("let"),
              [
                [
                  sym("rc"),
                  sym("i64"),
                  [sym("call"), "rt_acr_dio_write_all", sym("dupfd"), sym("dbuf"), sym("dlen"), sym("job")]
                ]
              ],
              [sym("sys-void"), sym("close"), sym("dupfd")],
              [sym("call-void"), "rt_acr_dio_unpublish_child", sym("job")],
              [
                sym("xadd"),
                sym("i64"),
                [sym("i64->ptr"), [sym("+"), [sym("sym-addr"), "acr_dio_proc_refs"], [sym("shl"), sym("slot"), 3n]]],
                0n,
                -1n
              ],
              [
                sym("store"),
                sym("i64"),
                [sym("i64->ptr"), sym("job")],
                88n,
                [sym("if"), [sym("<"), sym("rc"), 0n], 1n, 0n]
              ],
              [
                sym("if"),
                [sym("!="), [sym("call"), "rt_acr_dio_cancelled", sym("job")], 0n],
                [
                  sym("progn"),
                  [sym("call-void"), "rt_acr_dio_cancel_proc", sym("job"), sym("hi")],
                  [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 56n, 0n],
                  [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88n, 6n]
                ]
              ]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_dio_exec_proc_read_line",
      [[sym("job"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("hi"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 24n]],
          [sym("sb_rem"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 32n]],
          [sym("slot"), sym("i64"), [sym("and"), sym("hi"), 63n]],
          [
            sym("sp_i"),
            sym("i64"),
            [sym("+"), [sym("sym-addr"), "rt_proc_tab"], [sym("shl"), sym("slot"), 5n]]
          ]
        ],
        [sym("call-void"), "rt_w1s_proc_lock"],
        [
          sym("if"),
          [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sp_i")], 0n], sym("hi")],
          [
            sym("progn"),
            [sym("call-void"), "rt_w1s_proc_unlock"],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88n, 5n],
            [sym("ret")]
          ]
        ],
        [
          sym("let"),
          [
            [sym("fd"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sp_i")], 24n]],
            [sym("pid"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sp_i")], 8n]]
          ],
          [
            sym("if"),
            [sym("<"), sym("fd"), 0n],
            [
              sym("progn"),
              [sym("call-void"), "rt_w1s_proc_unlock"],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88n, 1n],
              [sym("ret")]
            ]
          ],
          [
            sym("if"),
            [sym("!="), [sym("shr"), sym("fd"), 32n], 0n],
            [
              sym("progn"),
              [sym("call-void"), "rt_w1s_proc_unlock"],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88n, 3n],
              [sym("ret")]
            ]
          ],
          [
            sym("let"),
            [[sym("dupfd"), sym("i64"), [sym("sys"), sym("fcntl"), sym("fd"), 1030n, 0n]]],
            [
              sym("if"),
              [sym("<"), sym("dupfd"), 0n],
              [
                sym("progn"),
                [sym("call-void"), "rt_w1s_proc_unlock"],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88n, 1n],
                [sym("ret")]
              ]
            ],
            [
              sym("xadd"),
              sym("i64"),
              [sym("i64->ptr"), [sym("+"), [sym("sym-addr"), "acr_dio_proc_refs"], [sym("shl"), sym("slot"), 3n]]],
              0n,
              1n
            ],
            [sym("call-void"), "rt_w1s_proc_unlock"],
            [sym("call"), "rt_acr_dio_publish_child", sym("job"), sym("pid")],
            [sym("call-void"), "rt_acr_dio_fd_read_line", sym("dupfd"), sym("hi"), sym("sb_rem"), sym("job")],
            [sym("sys-void"), sym("close"), sym("dupfd")],
            [sym("call-void"), "rt_acr_dio_unpublish_child", sym("job")],
            [
              sym("xadd"),
              sym("i64"),
              [sym("i64->ptr"), [sym("+"), [sym("sym-addr"), "acr_dio_proc_refs"], [sym("shl"), sym("slot"), 3n]]],
              0n,
              -1n
            ],
            [
              sym("if"),
              [sym("!="), [sym("call"), "rt_acr_dio_cancelled", sym("job")], 0n],
              [
                sym("progn"),
                [
                  sym("if"),
                  [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 88n], 0n],
                  [
                    sym("let"),
                    [
                      [sym("rbuf"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 56n]],
                      [sym("rcap"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 72n]]
                    ],
                    [
                      sym("if"),
                      [sym("and"), [sym("!="), sym("rbuf"), 0n], [sym(">"), sym("rcap"), 0n]],
                      [sym("sys-void"), sym("munmap"), sym("rbuf"), sym("rcap")]
                    ]
                  ]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 56n, 0n],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 64n, 0n],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 72n, 0n],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 80n, 0n],
                [sym("call-void"), "rt_acr_dio_cancel_proc", sym("job"), sym("hi")],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88n, 6n]
              ]
            ]
          ]
        ]
      ]
    ]
  ];
}

/** Emit shared write helpers, termination, and the proc-wait operation. */
// local
function xaAcrDioPoolProcWait(): unknown {
  return [
    [
      sym("routine"),
      "rt_acr_dio_write_nonblock",
      [[sym("fd"), sym("i64")], [sym("buf"), sym("i64")], [sym("n"), sym("i64")]],
      sym("->"),
      [sym("i64"), sym("i64")],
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
            [sym("if"), [sym("=="), sym("rc"), -11n], [sym("ret"), 1n, sym("off")]],
            [sym("if"), [sym("<="), sym("rc"), 0n], [sym("ret"), -1n, sym("off")]],
            [sym("set!"), sym("off"), [sym("+"), sym("off"), sym("rc")]]
          ]
        ],
        [sym("ret"), 0n, sym("off")]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_dio_write_all",
      [
        [sym("fd"), sym("i64")],
        [sym("buf"), sym("i64")],
        [sym("n"), sym("i64")],
        [sym("job"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("off"), sym("i64"), 0n]],
        [
          sym("while"),
          [sym("<"), sym("off"), sym("n")],
          [sym("if"), [sym("!="), [sym("call"), "rt_acr_dio_cancelled", sym("job")], 0n], [sym("ret"), -1n]],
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
            [
              sym("if"),
              [sym("=="), sym("rc"), -11n],
              [
                sym("progn"),
                [
                  sym("if"),
                  [sym("=="), [sym("call"), "rt_acr_dio_wait_fd", sym("fd"), 4n, sym("job")], 0n],
                  [sym("ret"), -1n]
                ],
                [sym("continue")]
              ]
            ],
            [sym("if"), [sym("<="), sym("rc"), 0n], [sym("ret"), -1n]],
            [sym("set!"), sym("off"), [sym("+"), sym("off"), sym("rc")]]
          ]
        ],
        [sym("ret"), 0n]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_dio_cancel_proc",
      [[sym("job"), sym("i64")], [sym("hi"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("a0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 24n]],
          [sym("r0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 56n]],
          [sym("e0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 88n]]
        ],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 24n, sym("hi")],
        [sym("call-void"), "rt_acr_dio_exec_proc_wait", sym("job")],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 24n, sym("a0")],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 56n, sym("r0")],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88n, sym("e0")]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_dio_exec_proc_wait",
      [[sym("job"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("hi"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 24n]],
          [sym("slot"), sym("i64"), [sym("and"), sym("hi"), 63n]],
          [
            sym("sp_i"),
            sym("i64"),
            [sym("+"), [sym("sym-addr"), "rt_proc_tab"], [sym("shl"), sym("slot"), 5n]]
          ]
        ],
        [sym("call-void"), "rt_w1s_proc_lock"],
        [
          sym("if"),
          [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sp_i")], 0n], sym("hi")],
          [
            sym("progn"),
            [sym("call-void"), "rt_w1s_proc_unlock"],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88n, 5n],
            [sym("ret")]
          ]
        ],
        [
          sym("let*"),
          [
            [sym("pid"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sp_i")], 8n]],
            [sym("in_w"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sp_i")], 16n]],
            [sym("out_raw"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sp_i")], 24n]],
            [
              sym("out_r"),
              sym("i64"),
              [sym("if"), [sym("<"), sym("out_raw"), 0n], -1n, [sym("and"), sym("out_raw"), 2147483647n]]
            ]
          ],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sp_i")], 0n, -1n],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sp_i")], 8n, 0n],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sp_i")], 16n, -1n],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sp_i")], 24n, -1n],
          [sym("call-void"), "rt_w1s_proc_unlock"],
          [sym("call"), "rt_acr_dio_publish_child", sym("job"), sym("pid")],
          [sym("if"), [sym(">="), sym("in_w"), 0n], [sym("sys-void"), sym("close"), sym("in_w")]],
          [
            sym("if"),
            [sym(">="), sym("out_r"), 0n],
            [
              sym("let"),
              [[sym("dbuf"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 2048n]]]],
              [
                sym("while"),
                [sym("=="), 1n, 1n],
                [sym("if"), [sym("!="), [sym("call"), "rt_acr_dio_cancelled", sym("job")], 0n], [sym("break")]],
                [
                  sym("let"),
                  [[sym("rc"), sym("i64"), [sym("sys"), sym("read"), sym("out_r"), sym("dbuf"), 2048n]]],
                  [sym("if"), [sym("=="), sym("rc"), -4n], [sym("continue")]],
                  [
                    sym("if"),
                    [sym("=="), sym("rc"), -11n],
                    [
                      sym("progn"),
                      [
                        sym("if"),
                        [sym("=="), [sym("call"), "rt_acr_dio_wait_fd", sym("out_r"), 1n, sym("job")], 0n],
                        [sym("break")]
                      ],
                      [sym("continue")]
                    ]
                  ],
                  [sym("if"), [sym("<="), sym("rc"), 0n], [sym("break")]]
                ]
              ]
            ]
          ],
          [
            sym("let"),
            [[sym("wst"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8n]]], [sym("wrc"), sym("i64"), 0n]],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("wst")], 0n, 0n],
            [
              sym("set!"),
              sym("wrc"),
              [sym("call"), "rt_acr_dio_reap_child", sym("job"), sym("pid"), sym("wst"), sym("slot")]
            ],
            [sym("if"), [sym(">="), sym("out_r"), 0n], [sym("sys-void"), sym("close"), sym("out_r")]],
            [sym("call-void"), "rt_w1s_proc_lock"],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sp_i")], 0n, 0n],
            [sym("call-void"), "rt_w1s_proc_unlock"],
            [
              sym("if"),
              [sym("<"), sym("wrc"), 0n],
              [sym("progn"), [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88n, 1n], [sym("ret")]]
            ],
            [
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
                    [sym("+"), 128n, sym("sig")]
                  ]
                ]
              ],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 56n, sym("code")],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88n, 0n]
            ]
          ]
        ]
      ]
    ]
  ];
}

/** Emit slow-lane stream writes and cooperative queue yielding. */
// local
function xaAcrDioPoolWriteSlow(): unknown {
  return [[sym("routine"), "rt_acr_dio_exec_write_slow", [[sym("job"), sym("i64")]], sym("->"), null, [sym("attrs"), sym("noguard")], [
    sym("let*"),
    [
      [sym("fd"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 24n]],
      [sym("buf"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 32n]],
      [sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 40n]],
      [sym("mflags"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 48n]],
      [sym("cpath"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 96n]],
      [sym("oflags"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 104n]],
      [sym("mode"), sym("i64"), [sym("and"), sym("mflags"), 4095n]],
      [sym("scnt"), sym("i64"), [sym("sym-addr"), "acr_dio_slow"]],
      [sym("qcnt"), sym("i64"), [sym("sym-addr"), "acr_dio_queued"]],
      [sym("ts"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 16n]]],
      [sym("pfd"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8n]]],
      [sym("blocked"), sym("i64"), 0n],
      [sym("off"), sym("i64"), 0n]
    ],
    [
      sym("while"),
      [sym("<"), sym("fd"), 0n],
      [
        sym("if"),
        [sym("!="), [sym("call"), "rt_acr_dio_cancelled", sym("job")], 0n],
        [
          sym("progn"),
          [
            sym("if"),
            [sym("!="), sym("blocked"), 0n],
            [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("scnt")], 0n, -1n]
          ],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88n, 1n],
          [sym("ret")]
        ]
      ],
      [
        sym("let"),
        [
          [
            sym("ofd"),
            sym("i64"),
            [sym("sys"), sym("openat"), -100n, sym("cpath"), sym("oflags"), sym("mode")]
          ]
        ],
        [
          sym("if"),
          [sym(">="), sym("ofd"), 0n],
          [sym("progn"), [sym("set!"), sym("fd"), sym("ofd")], [sym("break")]]
        ],
        [sym("if"), [sym("=="), sym("ofd"), -4n], [sym("continue")]],
        [
          sym("if"),
          [sym("!="), sym("ofd"), -6n],
          [
            sym("progn"),
            [
              sym("if"),
              [sym("!="), sym("blocked"), 0n],
              [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("scnt")], 0n, -1n]
            ],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88n, 1n],
            [sym("ret")]
          ]
        ],
        [
          sym("if"),
          [sym("=="), sym("blocked"), 0n],
          [
            sym("progn"),
            [sym("set!"), sym("blocked"), 1n],
            [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("scnt")], 0n, 1n]
          ]
        ],
        [sym("call-void"), "rt_acr_dio_blocked_maybe_grow"],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ts")], 0n, 0n],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ts")], 8n, 20000000n],
        [sym("sys-void"), sym("nanosleep"), sym("ts"), 0n],
        [
          sym("if"),
          [sym("!="), [sym("call"), "rt_acr_dio_cancelled", sym("job")], 0n],
          [
            sym("progn"),
            [
              sym("if"),
              [sym("!="), sym("blocked"), 0n],
              [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("scnt")], 0n, -1n]
            ],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88n, 1n],
            [sym("ret")]
          ]
        ],
        [
          sym("if"),
          [sym(">"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("qcnt")], 0n], 0n],
          [
            sym("let"),
            [
              [
                sym("ofd2"),
                sym("i64"),
                [sym("sys"), sym("openat"), -100n, sym("cpath"), sym("oflags"), sym("mode")]
              ]
            ],
            [
              sym("if"),
              [sym(">="), sym("ofd2"), 0n],
              [sym("progn"), [sym("set!"), sym("fd"), sym("ofd2")], [sym("break")]]
            ],
            [
              sym("if"),
              [sym("and"), [sym("!="), sym("ofd2"), -6n], [sym("!="), sym("ofd2"), -4n]],
              [
                sym("progn"),
                [
                  sym("if"),
                  [sym("!="), sym("blocked"), 0n],
                  [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("scnt")], 0n, -1n]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88n, 1n],
                [sym("ret")]
              ]
            ],
            [
              sym("if"),
              [sym("!="), sym("blocked"), 0n],
              [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("scnt")], 0n, -1n]
            ],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 56n, -1n],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 64n, 0n],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88n, 8n],
            [sym("ret")]
          ]
        ]
      ]
    ],
    [
      sym("while"),
      [sym("<"), sym("off"), sym("n")],
      [
        sym("if"),
        [sym("!="), [sym("call"), "rt_acr_dio_cancelled", sym("job")], 0n],
        [
          sym("progn"),
          [
            sym("if"),
            [sym("!="), sym("blocked"), 0n],
            [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("scnt")], 0n, -1n]
          ],
          [sym("sys-void"), sym("close"), sym("fd")],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88n, 1n],
          [sym("ret")]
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
              sym("write"),
              sym("fd"),
              [sym("+"), sym("buf"), sym("off")],
              [sym("-"), sym("n"), sym("off")]
            ]
          ]
        ],
        [sym("if"), [sym("=="), sym("rc"), -4n], [sym("continue")]],
        [
          sym("if"),
          [sym("=="), sym("rc"), -11n],
          [
            sym("progn"),
            [sym("store"), sym("i32"), [sym("i64->ptr"), sym("pfd")], 0n, [sym("trunc"), sym("i32"), sym("fd")]],
            [sym("store"), sym("i16"), [sym("i64->ptr"), sym("pfd")], 4n, [sym("trunc"), sym("i16"), 4n]],
            [sym("store"), sym("i16"), [sym("i64->ptr"), sym("pfd")], 6n, [sym("trunc"), sym("i16"), 0n]],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ts")], 0n, 0n],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ts")], 8n, 20000000n],
            [
              sym("let"),
              [[sym("prc"), sym("i64"), [sym("sys"), sym("ppoll"), sym("pfd"), 1n, sym("ts"), 0n, 8n]]],
              [sym("if"), [sym(">"), sym("prc"), 0n], [sym("continue")]],
              [
                sym("if"),
                [sym("=="), sym("prc"), 0n],
                [
                  sym("progn"),
                  [
                    sym("if"),
                    [sym("=="), sym("blocked"), 0n],
                    [
                      sym("progn"),
                      [sym("set!"), sym("blocked"), 1n],
                      [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("scnt")], 0n, 1n]
                    ]
                  ],
                  [sym("call-void"), "rt_acr_dio_blocked_maybe_grow"],
                  [
                    sym("if"),
                    [sym("!="), [sym("call"), "rt_acr_dio_cancelled", sym("job")], 0n],
                    [
                      sym("progn"),
                      [
                        sym("if"),
                        [sym("!="), sym("blocked"), 0n],
                        [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("scnt")], 0n, -1n]
                      ],
                      [sym("sys-void"), sym("close"), sym("fd")],
                      [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88n, 1n],
                      [sym("ret")]
                    ]
                  ],
                  [
                    sym("if"),
                    [sym(">"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("qcnt")], 0n], 0n],
                    [
                      sym("progn"),
                      [
                        sym("if"),
                        [sym("!="), sym("blocked"), 0n],
                        [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("scnt")], 0n, -1n]
                      ],
                      [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 56n, sym("fd")],
                      [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 64n, sym("off")],
                      [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88n, 8n],
                      [sym("ret")]
                    ]
                  ]
                ]
              ],
              [sym("continue")]
            ]
          ]
        ],
        [
          sym("if"),
          [sym("<="), sym("rc"), 0n],
          [
            sym("progn"),
            [
              sym("if"),
              [sym("!="), sym("blocked"), 0n],
              [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("scnt")], 0n, -1n]
            ],
            [sym("sys-void"), sym("close"), sym("fd")],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88n, 1n],
            [sym("ret")]
          ]
        ],
        [sym("set!"), sym("off"), [sym("+"), sym("off"), sym("rc")]]
      ]
    ],
    [
      sym("if"),
      [sym("!="), sym("blocked"), 0n],
      [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("scnt")], 0n, -1n]
    ],
    [
      sym("if"),
      [sym("!="), [sym("call"), "rt_acr_dio_cancelled", sym("job")], 0n],
      [
        sym("progn"),
        [sym("sys-void"), sym("close"), sym("fd")],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88n, 1n],
        [sym("ret")]
      ]
    ],
    [
      sym("if"),
      [sym("!="), [sym("and"), sym("mflags"), 65536n], 0n],
      [sym("sys-void"), sym("fchmod"), sym("fd"), sym("mode")]
    ],
    [sym("sys-void"), sym("close"), sym("fd")],
    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88n, 0n]
  ]]];
}

/** Emit dispatch for regular-file reads and their stream handoff. */
// local
function xaAcrDioDispatchRead(): unknown {
  return [
    [
      sym("if"),
      [sym("=="), sym("op"), 1n],
      [
        sym("let*"),
        [
          [sym("sb"), sym("i64"), sym("arg3")],
          [
            sym("oflags"),
            sym("i64"),
            [sym("or"), 526336n, [sym("if"), [sym("=="), sym("sb"), 2n], sym("nofollow"), 0n]]
          ],
          [sym("fd"), sym("i64"), [sym("sys"), sym("openat"), -100n, sym("arg0"), sym("oflags"), 0n]]
        ],
        [
          sym("if"),
          [sym("<"), sym("fd"), 0n],
          [sym("progn"), [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88n, 1n], [sym("ret")]]
        ],
        [
          sym("let*"),
          [
            [sym("st_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 48n]]],
            [sym("src"), sym("i64"), [sym("call"), "rt_acr_dio_stat_fd", sym("fd"), sym("st_i")]],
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
            [sym("or"), [sym("<"), sym("src"), 0n], [sym("=="), [sym("and"), sym("mode"), 61440n], 16384n]],
            [
              sym("progn"),
              [sym("sys-void"), sym("close"), sym("fd")],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88n, 1n],
              [sym("ret")]
            ]
          ],
          [
            sym("if"),
            [sym("!="), [sym("and"), sym("mode"), 61440n], 32768n],
            [
              sym("progn"),
              [
                sym("if"),
                [
                  sym("or"),
                  [sym("=="), sym("sb"), 2n],
                  [sym("!="), [sym("call"), "rt_acr_dio_cancelled", sym("job")], 0n]
                ],
                [
                  sym("progn"),
                  [sym("sys-void"), sym("close"), sym("fd")],
                  [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88n, 1n],
                  [sym("ret")]
                ]
              ],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 56n, sym("fd")],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 64n, 0n],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 72n, 0n],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88n, 7n],
              [sym("ret")]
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
                  [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 56n, 0n],
                  [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 64n, 0n],
                  [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 72n, 0n],
                  [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88n, 0n],
                  [sym("ret")]
                ]
              ],
              [
                sym("let-mv"),
                [[sym("b"), sym("i64")], [sym("n"), sym("i64")], [sym("c"), sym("i64")], [sym("e"), sym("i64")]],
                [sym("call"), "rt_acr_dio_read_stream", sym("fd"), sym("arg1")],
                [sym("sys-void"), sym("close"), sym("fd")],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 56n, sym("b")],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 64n, sym("n")],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 72n, sym("c")],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88n, sym("e")],
                [sym("ret")]
              ]
            ]
          ],
          [
            sym("if"),
            [sym("u>"), sym("fsize"), 268435456n],
            [
              sym("progn"),
              [sym("sys-void"), sym("close"), sym("fd")],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88n, 1n],
              [sym("ret")]
            ]
          ],
          [
            sym("if"),
            [sym("and"), [sym("<="), sym("fsize"), 4096n], [sym("!="), sym("arg1"), 0n]],
            [
              sym("let"),
              [[sym("off"), sym("i64"), 0n]],
              [
                sym("while"),
                [sym("<"), sym("off"), sym("fsize")],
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
                        [sym("+"), sym("arg1"), sym("off")],
                        [sym("-"), sym("fsize"), sym("off")]
                      ]
                    ]
                  ],
                  [sym("if"), [sym("=="), sym("rc"), -4n], [sym("continue")]],
                  [
                    sym("if"),
                    [sym("<"), sym("rc"), 0n],
                    [
                      sym("progn"),
                      [sym("sys-void"), sym("close"), sym("fd")],
                      [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88n, 1n],
                      [sym("ret")]
                    ]
                  ],
                  [sym("if"), [sym("=="), sym("rc"), 0n], [sym("break")]],
                  [sym("set!"), sym("off"), [sym("+"), sym("off"), sym("rc")]]
                ]
              ],
              [sym("sys-void"), sym("close"), sym("fd")],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 56n, sym("arg1")],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 64n, sym("off")],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 72n, 0n],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88n, 0n],
              [sym("ret")]
            ]
          ],
          [
            sym("let*"),
            [
              [sym("cap"), sym("i64"), [sym("and"), [sym("+"), sym("fsize"), 4095n], -4096n]],
              [sym("buf"), sym("i64"), [sym("sys"), sym("mmap"), 0n, sym("cap"), 3n, 34n, -1n, 0n]]
            ],
            [
              sym("if"),
              [sym("or"), [sym("<="), sym("buf"), 0n], [sym("u>"), sym("buf"), -4096n]],
              [
                sym("progn"),
                [sym("sys-void"), sym("close"), sym("fd")],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88n, 1n],
                [sym("ret")]
              ]
            ],
            [
              sym("let"),
              [[sym("off"), sym("i64"), 0n]],
              [
                sym("while"),
                [sym("<"), sym("off"), sym("fsize")],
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
                        [sym("-"), sym("fsize"), sym("off")]
                      ]
                    ]
                  ],
                  [sym("if"), [sym("=="), sym("rc"), -4n], [sym("continue")]],
                  [
                    sym("if"),
                    [sym("<"), sym("rc"), 0n],
                    [
                      sym("progn"),
                      [sym("sys-void"), sym("munmap"), sym("buf"), sym("cap")],
                      [sym("sys-void"), sym("close"), sym("fd")],
                      [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88n, 1n],
                      [sym("ret")]
                    ]
                  ],
                  [sym("if"), [sym("=="), sym("rc"), 0n], [sym("break")]],
                  [sym("set!"), sym("off"), [sym("+"), sym("off"), sym("rc")]]
                ]
              ],
              [sym("sys-void"), sym("close"), sym("fd")],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 56n, sym("buf")],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 64n, sym("off")],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 72n, sym("cap")],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88n, 0n],
              [sym("ret")]
            ]
          ]
        ]
      ]
    ]
  ];
}

/** Emit dispatch for writes, appends, and bytes-write-file. */
// local
function xaAcrDioDispatchWrite(): unknown {
  return [
    [
      sym("if"),
      [sym("or"), [sym("=="), sym("op"), 2n], [sym("=="), sym("op"), 3n]],
      [
        sym("let*"),
        [
          [sym("sb"), sym("i64"), sym("arg3")],
          [sym("base_fl"), sym("i64"), [sym("if"), [sym("=="), sym("op"), 2n], 526913n, 527425n]],
          [
            sym("oflags"),
            sym("i64"),
            [
              sym("or"),
              sym("base_fl"),
              [
                sym("if"),
                [sym("or"), [sym("=="), sym("op"), 3n], [sym("=="), sym("sb"), 2n]],
                sym("nofollow"),
                0n
              ]
            ]
          ],
          [sym("fd"), sym("i64"), [sym("sys"), sym("openat"), -100n, sym("arg0"), sym("oflags"), 420n]]
        ],
        [
          sym("if"),
          [sym("<"), sym("fd"), 0n],
          [
            sym("progn"),
            [
              sym("if"),
              [
                sym("and"),
                [sym("=="), sym("fd"), -6n],
                [sym("!="), sym("sb"), 2n],
                [sym("=="), [sym("call"), "rt_acr_dio_cancelled", sym("job")], 0n]
              ],
              [
                sym("let*"),
                [
                  [sym("st_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 48n]]],
                  [sym("src"), sym("i64"), [sym("call"), "rt_acr_dio_stat_path", sym("arg0"), sym("st_i")]],
                  [
                    sym("mode"),
                    sym("i64"),
                    [
                      sym("if"),
                      [sym("<"), sym("src"), 0n],
                      0n,
                      [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st_i")], 0n]
                    ]
                  ]
                ],
                [
                  sym("if"),
                  [sym("and"), [sym(">="), sym("src"), 0n], [sym("=="), [sym("and"), sym("mode"), 61440n], 4096n]],
                  [
                    sym("progn"),
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 56n, -1n],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 64n, 0n],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 104n, [sym("and"), sym("oflags"), -65n]],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88n, 7n],
                    [sym("ret")]
                  ]
                ]
              ]
            ],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88n, 1n],
            [sym("ret")]
          ]
        ],
        [
          sym("if"),
          [sym("=="), sym("sb"), 2n],
          [
            sym("let*"),
            [
              [sym("st_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 48n]]],
              [sym("src"), sym("i64"), [sym("call"), "rt_acr_dio_stat_fd", sym("fd"), sym("st_i")]],
              [
                sym("mode"),
                sym("i64"),
                [
                  sym("if"),
                  [sym("<"), sym("src"), 0n],
                  0n,
                  [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st_i")], 0n]
                ]
              ]
            ],
            [
              sym("if"),
              [sym("or"), [sym("<"), sym("src"), 0n], [sym("!="), [sym("and"), sym("mode"), 61440n], 32768n]],
              [
                sym("progn"),
                [sym("sys-void"), sym("close"), sym("fd")],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88n, 1n],
                [sym("ret")]
              ]
            ]
          ]
        ],
        [
          sym("let-mv"),
          [[sym("wst"), sym("i64")], [sym("woff"), sym("i64")]],
          [sym("call"), "rt_acr_dio_write_nonblock", sym("fd"), sym("arg1"), sym("arg2")],
          [
            sym("if"),
            [sym("=="), sym("wst"), 1n],
            [
              sym("progn"),
              [
                sym("if"),
                [
                  sym("or"),
                  [sym("=="), sym("sb"), 2n],
                  [sym("!="), [sym("call"), "rt_acr_dio_cancelled", sym("job")], 0n]
                ],
                [
                  sym("progn"),
                  [sym("sys-void"), sym("close"), sym("fd")],
                  [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88n, 1n],
                  [sym("ret")]
                ]
              ],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 56n, sym("fd")],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 64n, sym("woff")],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 104n, [sym("and"), sym("oflags"), -65n]],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88n, 7n],
              [sym("ret")]
            ]
          ],
          [sym("sys-void"), sym("close"), sym("fd")],
          [
            sym("store"),
            sym("i64"),
            [sym("i64->ptr"), sym("job")],
            88n,
            [sym("if"), [sym("<"), sym("wst"), 0n], 1n, 0n]
          ],
          [sym("ret")]
        ]
      ]
    ],
    [
      sym("if"),
      [sym("=="), sym("op"), 4n],
      [
        sym("let*"),
        [
          [sym("m"), sym("i64"), [sym("and"), sym("arg3"), 4095n]],
          [sym("sb"), sym("i64"), [sym("sar"), sym("arg3"), 16n]],
          [
            sym("oflags"),
            sym("i64"),
            [sym("or"), 526913n, [sym("if"), [sym("=="), sym("sb"), 2n], sym("nofollow"), 0n]]
          ],
          [sym("fd"), sym("i64"), [sym("sys"), sym("openat"), -100n, sym("arg0"), sym("oflags"), sym("m")]]
        ],
        [
          sym("if"),
          [sym("<"), sym("fd"), 0n],
          [
            sym("progn"),
            [
              sym("if"),
              [
                sym("and"),
                [sym("=="), sym("fd"), -6n],
                [sym("!="), sym("sb"), 2n],
                [sym("=="), [sym("call"), "rt_acr_dio_cancelled", sym("job")], 0n]
              ],
              [
                sym("let*"),
                [
                  [sym("st_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 48n]]],
                  [sym("src"), sym("i64"), [sym("call"), "rt_acr_dio_stat_path", sym("arg0"), sym("st_i")]],
                  [
                    sym("st_mode"),
                    sym("i64"),
                    [
                      sym("if"),
                      [sym("<"), sym("src"), 0n],
                      0n,
                      [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st_i")], 0n]
                    ]
                  ]
                ],
                [
                  sym("if"),
                  [sym("and"), [sym(">="), sym("src"), 0n], [sym("=="), [sym("and"), sym("st_mode"), 61440n], 4096n]],
                  [
                    sym("progn"),
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 56n, -1n],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 64n, 0n],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 104n, [sym("and"), sym("oflags"), -65n]],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88n, 7n],
                    [sym("ret")]
                  ]
                ]
              ]
            ],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88n, 1n],
            [sym("ret")]
          ]
        ],
        [
          sym("if"),
          [sym("=="), sym("sb"), 2n],
          [
            sym("let*"),
            [
              [sym("st_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 48n]]],
              [sym("src"), sym("i64"), [sym("call"), "rt_acr_dio_stat_fd", sym("fd"), sym("st_i")]],
              [
                sym("st_mode"),
                sym("i64"),
                [
                  sym("if"),
                  [sym("<"), sym("src"), 0n],
                  0n,
                  [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st_i")], 0n]
                ]
              ]
            ],
            [
              sym("if"),
              [sym("or"), [sym("<"), sym("src"), 0n], [sym("!="), [sym("and"), sym("st_mode"), 61440n], 32768n]],
              [
                sym("progn"),
                [sym("sys-void"), sym("close"), sym("fd")],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88n, 1n],
                [sym("ret")]
              ]
            ]
          ]
        ],
        [
          sym("let-mv"),
          [[sym("wst"), sym("i64")], [sym("woff"), sym("i64")]],
          [sym("call"), "rt_acr_dio_write_nonblock", sym("fd"), sym("arg1"), sym("arg2")],
          [
            sym("if"),
            [sym("=="), sym("wst"), 1n],
            [
              sym("progn"),
              [
                sym("if"),
                [
                  sym("or"),
                  [sym("=="), sym("sb"), 2n],
                  [sym("!="), [sym("call"), "rt_acr_dio_cancelled", sym("job")], 0n]
                ],
                [
                  sym("progn"),
                  [sym("sys-void"), sym("close"), sym("fd")],
                  [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88n, 1n],
                  [sym("ret")]
                ]
              ],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 56n, sym("fd")],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 64n, sym("woff")],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 104n, [sym("and"), sym("oflags"), -65n]],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88n, 7n],
              [sym("ret")]
            ]
          ],
          [
            sym("if"),
            [sym("<"), sym("wst"), 0n],
            [
              sym("progn"),
              [sym("sys-void"), sym("close"), sym("fd")],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88n, 1n],
              [sym("ret")]
            ]
          ],
          [sym("sys-void"), sym("fchmod"), sym("fd"), sym("m")],
          [sym("sys-void"), sym("close"), sym("fd")],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88n, 0n],
          [sym("ret")]
        ]
      ]
    ]
  ];
}

/** Emit dispatch for stat, mkdir, rename, and unlink jobs. */
// local
function xaAcrDioDispatchStat(): unknown {
  return [
    [
      sym("if"),
      [sym("=="), sym("op"), 5n],
      [
        sym("let*"),
        [
          [sym("st_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 48n]]],
          [sym("rc"), sym("i64"), [sym("call"), "rt_acr_dio_stat_path", sym("arg0"), sym("st_i")]]
        ],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 56n, sym("rc")],
        [
          sym("if"),
          [sym(">="), sym("rc"), 0n],
          [
            sym("progn"),
            [
              sym("store"),
              sym("i64"),
              [sym("i64->ptr"), sym("job")],
              64n,
              [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st_i")], 0n]
            ],
            [
              sym("store"),
              sym("i64"),
              [sym("i64->ptr"), sym("job")],
              72n,
              [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st_i")], 8n]
            ],
            [
              sym("store"),
              sym("i64"),
              [sym("i64->ptr"), sym("job")],
              80n,
              [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st_i")], 16n]
            ]
          ]
        ],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88n, 0n],
        [sym("ret")]
      ]
    ],
    [
      sym("if"),
      [sym("=="), sym("op"), 6n],
      [
        sym("let"),
        [[sym("rc"), sym("i64"), [sym("sys"), sym("mkdirat"), -100n, sym("arg0"), 493n]]],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 56n, sym("rc")],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88n, 0n],
        [sym("ret")]
      ]
    ],
    [
      sym("if"),
      [sym("=="), sym("op"), 7n],
      [
        sym("let"),
        [[sym("rc"), sym("i64"), [sym("sys"), sym("renameat"), -100n, sym("arg0"), -100n, sym("arg1")]]],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 56n, sym("rc")],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88n, 0n],
        [sym("ret")]
      ]
    ],
    [
      sym("if"),
      [sym("=="), sym("op"), 8n],
      [
        sym("let"),
        [[sym("rc"), sym("i64"), [sym("sys"), sym("unlinkat"), -100n, sym("arg0"), 0n]]],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 56n, sym("rc")],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88n, 0n],
        [sym("ret")]
      ]
    ]
  ];
}

/** Emit dispatch for the remaining path operations, stdin, and subprocess jobs. */
// local
function xaAcrDioDispatchPathsAndProc(): unknown {
  return [
    [
      sym("if"),
      [sym("=="), sym("op"), 10n],
      [
        sym("let*"),
        [
          [sym("st_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 48n]]],
          [
            sym("rc"),
            sym("i64"),
            [sym("call"), "rt_acr_dio_stat_at", -100n, sym("arg0"), 2304n, 256n, sym("st_i")]
          ]
        ],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 56n, sym("rc")],
        [
          sym("if"),
          [sym(">="), sym("rc"), 0n],
          [
            sym("progn"),
            [
              sym("store"),
              sym("i64"),
              [sym("i64->ptr"), sym("job")],
              64n,
              [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st_i")], 0n]
            ],
            [
              sym("store"),
              sym("i64"),
              [sym("i64->ptr"), sym("job")],
              72n,
              [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st_i")], 8n]
            ],
            [
              sym("store"),
              sym("i64"),
              [sym("i64->ptr"), sym("job")],
              80n,
              [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st_i")], 16n]
            ]
          ]
        ],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88n, 0n],
        [sym("ret")]
      ]
    ],
    [
      sym("if"),
      [sym("=="), sym("op"), 11n],
      [
        sym("let"),
        [[sym("rc"), sym("i64"), [sym("sys"), sym("readlinkat"), -100n, sym("arg0"), sym("arg1"), 4096n]]],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 56n, sym("rc")],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88n, 0n],
        [sym("ret")]
      ]
    ],
    [
      sym("if"),
      [sym("=="), sym("op"), 12n],
      [
        sym("let"),
        [[sym("rc"), sym("i64"), [sym("sys"), sym("getcwd"), sym("arg0"), 4096n]]],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 56n, sym("rc")],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88n, 0n],
        [sym("ret")]
      ]
    ],
    [
      sym("if"),
      [sym("=="), sym("op"), 13n],
      [
        sym("progn"),
        [sym("call-void"), "rt_acr_dio_exec_readdir", sym("arg0"), sym("arg1"), sym("job")],
        [sym("ret")]
      ]
    ],
    [
      sym("if"),
      [sym("=="), sym("op"), 14n],
      [
        sym("progn"),
        [sym("call-void"), "rt_acr_dio_fd_read_line", 0n, 0n, sym("arg0"), sym("job")],
        [sym("ret")]
      ]
    ],
    [
      sym("impl"),
      [
        sym("android"),
        [
          sym("if"),
          [sym("or"), [sym("=="), sym("op"), 15n], [sym("=="), sym("op"), 16n]],
          [sym("progn"), [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88n, 1n], [sym("ret")]]
        ]
      ],
      [
        sym("portable"),
        [
          sym("if"),
          [sym("=="), sym("op"), 15n],
          [sym("progn"), [sym("call-void"), "rt_acr_dio_exec_sys_exec", sym("job")], [sym("ret")]]
        ],
        [
          sym("if"),
          [sym("=="), sym("op"), 16n],
          [sym("progn"), [sym("call-void"), "rt_acr_dio_exec_proc_spawn", sym("job")], [sym("ret")]]
        ]
      ]
    ],
    [
      sym("if"),
      [sym("=="), sym("op"), 17n],
      [sym("progn"), [sym("call-void"), "rt_acr_dio_exec_proc_write", sym("job")], [sym("ret")]]
    ],
    [
      sym("if"),
      [sym("=="), sym("op"), 18n],
      [sym("progn"), [sym("call-void"), "rt_acr_dio_exec_proc_read_line", sym("job")], [sym("ret")]]
    ],
    [
      sym("if"),
      [sym("=="), sym("op"), 19n],
      [sym("progn"), [sym("call-void"), "rt_acr_dio_exec_proc_wait", sym("job")], [sym("ret")]]
    ]
  ];
}

/** Emit dispatch for SHM waits and both slow-lane stream handoffs. */
// local
function xaAcrDioDispatchRingAndStreams(): unknown {
  return [
    [
      sym("if"),
      [sym("=="), sym("op"), 20n],
      [
        sym("let"),
        [
          [sym("wst"), sym("i64"), 0n],
          [sym("spin"), sym("i64"), 4000n],
          [sym("scnt"), sym("i64"), [sym("sym-addr"), "acr_dio_fast_slow"]],
          [sym("blocked"), sym("i64"), 0n]
        ],
        [
          sym("while"),
          [sym("=="), 1n, 1n],
          [
            sym("let*"),
            [
              [sym("now"), sym("i64"), [sym("call"), "rt_acr_now_ns"]],
              [
                sym("slice_dl"),
                sym("i64"),
                [
                  sym("if"),
                  [sym("or"), [sym("<"), sym("now"), 0n], [sym("<"), [sym("-"), sym("arg1"), sym("now")], 100000000n]],
                  sym("arg1"),
                  [sym("+"), sym("now"), 100000000n]
                ]
              ]
            ],
            [
              sym("set!"),
              sym("wst"),
              [sym("call"), "rt_w1s_shm_call_wait", sym("arg0"), sym("spin"), sym("slice_dl")]
            ],
            [sym("set!"), sym("spin"), 0n],
            [sym("if"), [sym("!="), sym("wst"), 0n], [sym("break")]],
            [
              sym("let"),
              [[sym("now2"), sym("i64"), [sym("call"), "rt_acr_now_ns"]]],
              [
                sym("if"),
                [sym("or"), [sym("<"), sym("now2"), 0n], [sym(">="), sym("now2"), sym("arg1")]],
                [sym("break")]
              ]
            ],
            [sym("if"), [sym("!="), [sym("call"), "rt_acr_dio_cancelled", sym("job")], 0n], [sym("break")]],
            [
              sym("if"),
              [sym("=="), sym("blocked"), 0n],
              [
                sym("progn"),
                [sym("set!"), sym("blocked"), 1n],
                [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("scnt")], 0n, 1n]
              ]
            ],
            [sym("call-void"), "rt_acr_dio_fast_maybe_grow"]
          ]
        ],
        [
          sym("if"),
          [sym("!="), sym("blocked"), 0n],
          [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("scnt")], 0n, -1n]
        ],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 56n, sym("wst")],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88n, 0n],
        [sym("ret")]
      ]
    ],
    [
      sym("if"),
      [sym("=="), sym("op"), 21n],
      [
        sym("let-mv"),
        [[sym("b"), sym("i64")], [sym("n"), sym("i64")], [sym("c"), sym("i64")], [sym("e"), sym("i64")]],
        [sym("call"), "rt_acr_dio_read_stream_slow", sym("arg0"), sym("arg1"), sym("job")],
        [sym("sys-void"), sym("close"), sym("arg0")],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 56n, sym("b")],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 64n, sym("n")],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 72n, sym("c")],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88n, sym("e")],
        [sym("ret")]
      ]
    ],
    [
      sym("if"),
      [sym("=="), sym("op"), 22n],
      [sym("progn"), [sym("call-void"), "rt_acr_dio_exec_write_slow", sym("job")], [sym("ret")]]
    ]
  ];
}

/** Emit the cancellable lock wait and filesystem sync operations for fd jobs. */
// local
function xaAcrDioPoolFd(): unknown {
  return [
    [
      sym("routine"),
      "rt_acr_dio_flock_identity",
      [[sym("job"), sym("i64")], [sym("fd"), sym("i64")], [sym("capture"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [sym("apple"), [sym("ret"), -9n]],
        [
          sym("portable"),
          [
            sym("let"),
            [[sym("st"), sym("ptr"), [sym("alloca"), 144n]]],
            [
              sym("if"),
              [sym("!="), [sym("sys"), sym("fstat"), sym("fd"), [sym("ptr->i64"), sym("st")]], 0n],
              [sym("ret"), -9n]
            ],
            [
              sym("let"),
              [
                [sym("dev"), sym("i64"), [sym("load"), sym("i64"), sym("st"), 0n]],
                [sym("ino"), sym("i64"), [sym("load"), sym("i64"), sym("st"), 8n]]
              ],
              [
                sym("if"),
                [sym("!="), sym("capture"), 0n],
                [
                  sym("progn"),
                  [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 40n, sym("dev")],
                  [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 48n, sym("ino")]
                ],
                [
                  sym("if"),
                  [
                    sym("or"),
                    [sym("!="), sym("dev"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 40n]],
                    [sym("!="), sym("ino"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 48n]]
                  ],
                  [sym("ret"), -9n]
                ]
              ],
              [sym("ret"), 0n]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_dio_flock_wait",
      [[sym("job"), sym("i64")], [sym("fd"), sym("i64")], [sym("op"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("rc"), sym("i64"), -4n]],
        [
          sym("while"),
          [sym("=="), sym("rc"), -4n],
          [sym("if"), [sym("!="), [sym("call"), "rt_acr_dio_cancelled", sym("job")], 0n], [sym("ret"), -125n]],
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
                [sym("ret"), -125n]
              ]
            ]
          ],
          [
            sym("if"),
            [sym("!="), [sym("call"), "rt_acr_dio_flock_identity", sym("job"), sym("fd"), 0n], 0n],
            [sym("ret"), -9n]
          ],
          [sym("set!"), sym("rc"), [sym("sys"), sym("flock"), sym("fd"), sym("op")]]
        ],
        [sym("ret"), sym("rc")]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_dio_sync_dir",
      [[sym("cpath"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("flags"), sym("i64"), [sym("if"), [sym("=="), [sym("arch-id")], 0n], 589824n, 540672n]],
          [sym("fd"), sym("i64"), -4n],
          [sym("rc"), sym("i64"), -4n]
        ],
        [
          sym("while"),
          [sym("=="), sym("fd"), -4n],
          [sym("set!"), sym("fd"), [sym("sys"), sym("openat"), -100n, sym("cpath"), sym("flags"), 0n]]
        ],
        [sym("if"), [sym("<"), sym("fd"), 0n], [sym("ret"), sym("fd")]],
        [
          sym("while"),
          [sym("=="), sym("rc"), -4n],
          [sym("set!"), sym("rc"), [sym("sys"), sym("fsync"), sym("fd")]]
        ],
        [sym("sys-void"), sym("close"), sym("fd")],
        [sym("ret"), sym("rc")]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_dio_exec_fd",
      [
        [sym("job"), sym("i64")],
        [sym("op"), sym("i64")],
        [sym("arg0"), sym("i64")],
        [sym("arg1"), sym("i64")]
      ],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("rc"), sym("i64"), -4n]],
        [
          sym("if"),
          [sym("=="), sym("op"), 23n],
          [
            sym("set!"),
            sym("rc"),
            [sym("call"), "rt_acr_dio_flock_wait", sym("job"), sym("arg0"), sym("arg1")]
          ],
          [
            sym("if"),
            [sym("=="), sym("op"), 24n],
            [
              sym("while"),
              [sym("=="), sym("rc"), -4n],
              [sym("set!"), sym("rc"), [sym("sys"), sym("fdatasync"), sym("arg0")]]
            ],
            [sym("set!"), sym("rc"), [sym("call"), "rt_acr_dio_sync_dir", sym("arg0")]]
          ]
        ],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 56n, sym("rc")]
      ]
    ]
  ];
}

/** Emit worker dispatch, splicing op fragments under the same job locals. */
// local
function xaAcrDioPoolDispatch(): unknown {
  return [[sym("routine"), "rt_acr_dio_exec_job", [[sym("job"), sym("i64")]], sym("->"), null, [sym("attrs"), sym("noguard")], [sym("let"), [[sym("op"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 16n]], [sym("arg0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 24n]], [sym("arg1"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 32n]], [sym("arg2"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 40n]], [sym("arg3"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 48n]], [sym("nofollow"), sym("i64"), [sym("if"), [sym("=="), [sym("arch-id")], 0n], 131072n, 32768n]]], ...xaAcrDioDispatchRead(), ...xaAcrDioDispatchWrite(), ...xaAcrDioDispatchStat(), ...xaAcrDioDispatchPathsAndProc(), ...xaAcrDioDispatchRingAndStreams(), [sym("if"), [sym("and"), [sym(">="), sym("op"), 23n], [sym("<="), sym("op"), 25n]], [sym("call-void"), "rt_acr_dio_exec_fd", sym("job"), sym("op"), sym("arg0"), sym("arg1")]]]]];
}

/** Emit lane selection and OS thread creation. */
// local
function xaAcrDioPoolSpawn(): unknown {
  return [
    [
      sym("routine"),
      "rt_acr_dio_op_is_fast",
      [[sym("op"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("ret"),
        [
          sym("if"),
          [
            sym("or"),
            [sym("and"), [sym(">="), sym("op"), 1n], [sym("<="), sym("op"), 8n]],
            [sym("and"), [sym(">="), sym("op"), 10n], [sym("<="), sym("op"), 13n]],
            [sym("=="), sym("op"), 20n]
          ],
          1n,
          0n
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_dio_spawn_worker",
      [[sym("wid"), sym("i64")], [sym("lane"), sym("i64")]],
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
              [sym("tc"), sym("i64"), [sym("call"), "rt_w2p_alloc_thread_tc", 0n, 3n, 0n, 0n, 0n, 0n, 0n]],
              [sym("tid_out"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8n]]],
              [
                sym("entry"),
                sym("i64"),
                [
                  sym("if"),
                  [sym("!="), sym("lane"), 0n],
                  [sym("sym-addr"), "rt_acr_dio_fast_worker_entry"],
                  [sym("sym-addr"), "rt_acr_dio_worker_entry"]
                ]
              ]
            ],
            [sym("if"), [sym("=="), sym("tc"), 0n], [sym("ret"), -1n]],
            [
              sym("if"),
              [
                sym("<"),
                [sym("call"), "rt_pal_thread_spawn_tc", sym("entry"), sym("wid"), sym("tc"), sym("tid_out")],
                0n
              ],
              [sym("progn"), [sym("sys-void"), sym("munmap"), sym("tc"), 131072n], [sym("ret"), -1n]]
            ],
            [sym("ret"), 0n]
          ]
        ],
        [
          sym("android"),
          [
            sym("let"),
            [
              [sym("tc"), sym("i64"), [sym("call"), "rt_w2p_alloc_thread_tc", 0n, 3n, 0n, 0n, 0n, 0n, 0n]],
              [sym("tid_out"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8n]]],
              [
                sym("entry"),
                sym("i64"),
                [
                  sym("if"),
                  [sym("!="), sym("lane"), 0n],
                  [sym("sym-addr"), "rt_acr_dio_fast_worker_entry"],
                  [sym("sym-addr"), "rt_acr_dio_worker_entry"]
                ]
              ]
            ],
            [sym("if"), [sym("=="), sym("tc"), 0n], [sym("ret"), -1n]],
            [
              sym("if"),
              [
                sym("<"),
                [sym("call"), "rt_pal_thread_spawn_tc", sym("entry"), sym("wid"), sym("tc"), sym("tid_out")],
                0n
              ],
              [sym("progn"), [sym("sys-void"), sym("munmap"), sym("tc"), 131072n], [sym("ret"), -1n]]
            ],
            [sym("ret"), 0n]
          ]
        ],
        [
          sym("portable"),
          [
            sym("let"),
            [[sym("stk"), sym("i64"), [sym("sys"), sym("mmap"), 0n, 524288n, 3n, 34n, -1n, 0n]]],
            [
              sym("if"),
              [sym("or"), [sym("<="), sym("stk"), 0n], [sym("u>"), sym("stk"), -4096n]],
              [sym("ret"), -1n]
            ],
            [
              sym("if"),
              [sym("<"), [sym("sys"), sym("mprotect"), sym("stk"), 4096n, 0n], 0n],
              [sym("progn"), [sym("sys-void"), sym("munmap"), sym("stk"), 524288n], [sym("ret"), -1n]]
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
                [sym("progn"), [sym("sys-void"), sym("munmap"), sym("stk"), 524288n], [sym("ret"), -1n]]
              ],
              [
                sym("let*"),
                [
                  [
                    sym("entry"),
                    sym("i64"),
                    [
                      sym("if"),
                      [sym("!="), sym("lane"), 0n],
                      [sym("sym-addr"), "rt_acr_dio_fast_worker_entry"],
                      [sym("sym-addr"), "rt_acr_dio_worker_entry"]
                    ]
                  ],
                  [
                    sym("tid"),
                    sym("i64"),
                    [
                      sym("call"),
                      "rt_clone_thread",
                      sym("entry"),
                      sym("wid"),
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
                    [sym("sys-void"), sym("munmap"), sym("tc"), 131072n],
                    [sym("sys-void"), sym("munmap"), sym("stk"), 524288n],
                    [sym("ret"), -1n]
                  ]
                ],
                [sym("ret"), 0n]
              ]
            ]
          ]
        ]
      ]
    ]
  ];
}

/** Emit elastic growth for both lanes and lane-specific job classification. */
// local
function xaAcrDioPoolGrow(): unknown {
  return [
    [
      sym("routine"),
      "rt_acr_dio_maybe_grow",
      null,
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [
            sym("nw"),
            sym("i64"),
            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_dio_nworkers"]], 0n]
          ],
          [
            sym("q"),
            sym("i64"),
            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_dio_queued"]], 0n]
          ],
          [
            sym("r"),
            sym("i64"),
            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_dio_running"]], 0n]
          ],
          [
            sym("s"),
            sym("i64"),
            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_dio_slow"]], 0n]
          ],
          [
            sym("b"),
            sym("i64"),
            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_dio_readers"]], 0n]
          ],
          [
            sym("base"),
            sym("i64"),
            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_dio_base"]], 0n]
          ],
          [
            sym("lim"),
            sym("i64"),
            [
              sym("if"),
              [sym("and"), [sym(">="), sym("b"), 56n], [sym("<"), [sym("+"), sym("base"), sym("s")], 64n]],
              64n,
              [sym("+"), sym("base"), sym("s")]
            ]
          ]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("<="), sym("q"), 0n],
            [sym("<="), [sym("+"), sym("q"), sym("r")], sym("nw")],
            [sym(">="), sym("nw"), sym("lim")],
            [sym(">="), sym("nw"), 64n]
          ],
          [sym("ret")]
        ],
        [
          sym("let"),
          [[sym("lk"), sym("i64"), [sym("sym-addr"), "acr_dio_init_lock"]]],
          [sym("call-void"), "rt_spin_lock", sym("lk")],
          [
            sym("set!"),
            sym("nw"),
            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_dio_nworkers"]], 0n]
          ],
          [
            sym("set!"),
            sym("q"),
            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_dio_queued"]], 0n]
          ],
          [
            sym("set!"),
            sym("r"),
            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_dio_running"]], 0n]
          ],
          [
            sym("set!"),
            sym("s"),
            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_dio_slow"]], 0n]
          ],
          [
            sym("set!"),
            sym("b"),
            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_dio_readers"]], 0n]
          ],
          [
            sym("set!"),
            sym("lim"),
            [
              sym("if"),
              [sym("and"), [sym(">="), sym("b"), 56n], [sym("<"), [sym("+"), sym("base"), sym("s")], 64n]],
              64n,
              [sym("+"), sym("base"), sym("s")]
            ]
          ],
          [
            sym("if"),
            [
              sym("and"),
              [sym(">"), sym("q"), 0n],
              [sym(">"), [sym("+"), sym("q"), sym("r")], sym("nw")],
              [sym("<"), sym("nw"), sym("lim")],
              [sym("<"), sym("nw"), 64n]
            ],
            [
              sym("if"),
              [sym("=="), [sym("call"), "rt_acr_dio_spawn_worker", sym("nw"), 0n], 0n],
              [
                sym("store-rel"),
                sym("i64"),
                [sym("i64->ptr"), [sym("sym-addr"), "acr_dio_nworkers"]],
                0n,
                [sym("+"), sym("nw"), 1n]
              ]
            ]
          ],
          [sym("call-void"), "rt_spin_unlock", sym("lk")]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_dio_blocked_maybe_grow",
      null,
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [sym("call-void"), "rt_acr_dio_maybe_grow"],
      [
        sym("let*"),
        [
          [sym("d"), sym("i64"), [sym("sym-addr"), "acr_dio_deferred"]],
          [sym("s"), sym("i64"), [sym("sym-addr"), "acr_dio_slow"]],
          [sym("n"), sym("i64"), [sym("sym-addr"), "acr_dio_nworkers"]],
          [sym("nw"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("n")], 0n]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("d")], 0n], 0n],
            [sym("<"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("s")], 0n], sym("nw")],
            [sym(">="), sym("nw"), 64n]
          ],
          [sym("ret")]
        ],
        [
          sym("let"),
          [[sym("lk"), sym("i64"), [sym("sym-addr"), "acr_dio_init_lock"]]],
          [sym("call-void"), "rt_spin_lock", sym("lk")],
          [sym("set!"), sym("nw"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("n")], 0n]],
          [
            sym("if"),
            [
              sym("and"),
              [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("d")], 0n], 0n],
              [sym(">="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("s")], 0n], sym("nw")],
              [sym("<"), sym("nw"), 64n]
            ],
            [
              sym("if"),
              [sym("=="), [sym("call"), "rt_acr_dio_spawn_worker", sym("nw"), 0n], 0n],
              [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("n")], 0n, [sym("+"), sym("nw"), 1n]]
            ]
          ],
          [sym("call-void"), "rt_spin_unlock", sym("lk")]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_dio_fast_maybe_grow",
      null,
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [
            sym("nw"),
            sym("i64"),
            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_dio_fast_nworkers"]], 0n]
          ],
          [
            sym("q"),
            sym("i64"),
            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_dio_fast_queued"]], 0n]
          ],
          [
            sym("r"),
            sym("i64"),
            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_dio_fast_running"]], 0n]
          ],
          [
            sym("s"),
            sym("i64"),
            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_dio_fast_slow"]], 0n]
          ],
          [
            sym("b"),
            sym("i64"),
            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_dio_fast_readers"]], 0n]
          ],
          [
            sym("base"),
            sym("i64"),
            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_dio_fast_base"]], 0n]
          ],
          [
            sym("lim"),
            sym("i64"),
            [
              sym("if"),
              [sym("and"), [sym(">="), sym("b"), 24n], [sym("<"), [sym("+"), sym("base"), sym("s")], 25n]],
              25n,
              [sym("+"), sym("base"), sym("s")]
            ]
          ]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("<="), sym("q"), 0n],
            [sym("<="), [sym("+"), sym("q"), sym("r")], sym("nw")],
            [sym(">="), sym("nw"), sym("lim")],
            [sym(">="), sym("nw"), 32n]
          ],
          [sym("ret")]
        ],
        [
          sym("let"),
          [[sym("lk"), sym("i64"), [sym("sym-addr"), "acr_dio_fast_init_lock"]]],
          [sym("call-void"), "rt_spin_lock", sym("lk")],
          [
            sym("set!"),
            sym("nw"),
            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_dio_fast_nworkers"]], 0n]
          ],
          [
            sym("set!"),
            sym("q"),
            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_dio_fast_queued"]], 0n]
          ],
          [
            sym("set!"),
            sym("r"),
            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_dio_fast_running"]], 0n]
          ],
          [
            sym("set!"),
            sym("s"),
            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_dio_fast_slow"]], 0n]
          ],
          [
            sym("set!"),
            sym("b"),
            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_dio_fast_readers"]], 0n]
          ],
          [
            sym("set!"),
            sym("lim"),
            [
              sym("if"),
              [sym("and"), [sym(">="), sym("b"), 24n], [sym("<"), [sym("+"), sym("base"), sym("s")], 25n]],
              25n,
              [sym("+"), sym("base"), sym("s")]
            ]
          ],
          [
            sym("if"),
            [
              sym("and"),
              [sym(">"), sym("q"), 0n],
              [sym(">"), [sym("+"), sym("q"), sym("r")], sym("nw")],
              [sym("<"), sym("nw"), sym("lim")],
              [sym("<"), sym("nw"), 32n]
            ],
            [
              sym("if"),
              [sym("=="), [sym("call"), "rt_acr_dio_spawn_worker", sym("nw"), 1n], 0n],
              [
                sym("store-rel"),
                sym("i64"),
                [sym("i64->ptr"), [sym("sym-addr"), "acr_dio_fast_nworkers"]],
                0n,
                [sym("+"), sym("nw"), 1n]
              ]
            ]
          ],
          [sym("call-void"), "rt_spin_unlock", sym("lk")]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_dio_job_blocking",
      [[sym("job"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("op"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 16n]]],
        [
          sym("ret"),
          [
            sym("if"),
            [
              sym("or"),
              [sym("=="), sym("op"), 14n],
              [sym("and"), [sym(">="), sym("op"), 18n], [sym("<="), sym("op"), 21n]]
            ],
            1n,
            0n
          ]
        ]
      ]
    ]
  ];
}

/** Emit cancellation and resource cleanup for queued work. */
// local
function xaAcrDioPoolCancel(): unknown {
  return [
    [
      sym("routine"),
      "rt_acr_dio_cancel_job",
      [[sym("job"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("op"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 16n]],
          [sym("arg0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 24n]]
        ],
        [
          sym("if"),
          [sym("or"), [sym("=="), sym("op"), 21n], [sym("=="), sym("op"), 22n]],
          [
            sym("progn"),
            [sym("if"), [sym(">="), sym("arg0"), 0n], [sym("sys-void"), sym("close"), sym("arg0")]],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 56n, 0n],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 64n, 0n],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 72n, 0n],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88n, 1n],
            [sym("ret")]
          ]
        ],
        [
          sym("if"),
          [sym("=="), sym("op"), 18n],
          [
            sym("progn"),
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 56n, 0n],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 64n, 0n],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 72n, 0n],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 80n, 0n],
            [sym("call-void"), "rt_acr_dio_cancel_proc", sym("job"), sym("arg0")],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88n, 6n],
            [sym("ret")]
          ]
        ],
        [
          sym("if"),
          [sym("=="), sym("op"), 19n],
          [sym("progn"), [sym("call-void"), "rt_acr_dio_exec_proc_wait", sym("job")], [sym("ret")]]
        ],
        [
          sym("if"),
          [sym("=="), sym("op"), 20n],
          [
            sym("progn"),
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 56n, 0n],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88n, 0n],
            [sym("ret")]
          ]
        ],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 56n, 0n],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 64n, 0n],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 72n, 0n],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 80n, 0n],
        [
          sym("store"),
          sym("i64"),
          [sym("i64->ptr"), sym("job")],
          88n,
          [sym("if"), [sym("=="), sym("op"), 14n], 0n, 1n]
        ]
      ]
    ]
  ];
}

/** Emit constant-time FIFO link updates and the wake-free flock requeue. */
// local
function xaAcrDioPoolQueues(): unknown {
  return [
    [
      sym("routine"),
      "rt_acr_dio_append_locked",
      [[sym("job"), sym("i64")], [sym("head"), sym("i64")], [sym("tail"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 0n, 0n],
      [
        sym("let"),
        [[sym("prev"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tail")], 0n]]],
        [
          sym("if"),
          [sym("=="), sym("prev"), 0n],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("head")], 0n, sym("job")],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("prev")], 0n, sym("job")]
        ]
      ],
      [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tail")], 0n, sym("job")]
    ],
    [
      sym("routine"),
      "rt_acr_dio_unlink_locked",
      [
        [sym("job"), sym("i64")],
        [sym("prev"), sym("i64")],
        [sym("head"), sym("i64")],
        [sym("tail"), sym("i64")]
      ],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("next"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 0n]]],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 0n, 0n],
        [
          sym("store"),
          sym("i64"),
          [sym("i64->ptr"), [sym("if"), [sym("=="), sym("prev"), 0n], sym("head"), sym("prev")]],
          0n,
          sym("next")
        ],
        [
          sym("if"),
          [sym("=="), sym("next"), 0n],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tail")], 0n, sym("prev")]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_dio_retry_head_locked",
      null,
      sym("->"),
      [sym("i64"), sym("i64"), sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("short_head"), sym("i64"), [sym("sym-addr"), "acr_dio_d_head"]],
          [sym("long_head"), sym("i64"), [sym("sym-addr"), "acr_dio_d_backoff_head"]],
          [sym("short_job"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("short_head")], 0n]],
          [sym("long_job"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("long_head")], 0n]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("=="), sym("long_job"), 0n],
            [
              sym("and"),
              [sym("!="), sym("short_job"), 0n],
              [
                sym("<="),
                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("short_job")], 96n],
                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("long_job")], 96n]
              ]
            ]
          ],
          [sym("ret"), sym("short_job"), sym("short_head"), [sym("sym-addr"), "acr_dio_d_tail"]]
        ],
        [sym("ret"), sym("long_job"), sym("long_head"), [sym("sym-addr"), "acr_dio_d_backoff_tail"]]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_dio_defer_flock",
      [[sym("job"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("qlk"), sym("i64"), [sym("sym-addr"), "acr_dio_q_lock"]],
          [sym("dcnt"), sym("i64"), [sym("sym-addr"), "acr_dio_deferred"]]
        ],
        [sym("call-void"), "rt_spin_lock", sym("qlk")],
        [
          sym("let"),
          [[sym("now"), sym("i64"), [sym("call"), "rt_acr_now_ns"]]],
          [
            sym("if"),
            [sym(">="), sym("now"), 0n],
            [
              sym("let*"),
              [
                [sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dcnt")], 0n]],
                [sym("step"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 104n]]
              ],
              [
                sym("if"),
                [sym("<"), sym("step"), 4n],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 104n, [sym("+"), sym("step"), 1n]]
              ],
              [
                sym("if"),
                [sym("or"), [sym("<"), sym("step"), 4n], [sym("=="), sym("n"), 0n]],
                [
                  sym("progn"),
                  [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 96n, [sym("+"), sym("now"), 5000000n]],
                  [
                    sym("call-void"),
                    "rt_acr_dio_append_locked",
                    sym("job"),
                    [sym("sym-addr"), "acr_dio_d_head"],
                    [sym("sym-addr"), "acr_dio_d_tail"]
                  ]
                ],
                [
                  sym("progn"),
                  [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 96n, [sym("+"), sym("now"), 25000000n]],
                  [
                    sym("call-void"),
                    "rt_acr_dio_append_locked",
                    sym("job"),
                    [sym("sym-addr"), "acr_dio_d_backoff_head"],
                    [sym("sym-addr"), "acr_dio_d_backoff_tail"]
                  ]
                ]
              ],
              [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("dcnt")], 0n, [sym("+"), sym("n"), 1n]]
            ]
          ],
          [sym("call-void"), "rt_spin_unlock", sym("qlk")],
          [sym("ret"), [sym("if"), [sym("<"), sym("now"), 0n], sym("now"), 0n]]
        ]
      ]
    ]
  ];
}

/** Emit the shared worker loop, including the slow lane's exclusive retry role. */
// local
function xaAcrDioPoolWorker(): unknown {
  return [[sym("routine"), "rt_acr_dio_worker_loop", [[sym("lane"), sym("i64")], [sym("wid"), sym("i64")]], sym("->"), null, [sym("attrs"), sym("noguard")], [sym("let"), [
    [
      sym("qlk"),
      sym("i64"),
      [
        sym("if"),
        [sym("!="), sym("lane"), 0n],
        [sym("sym-addr"), "acr_dio_fast_q_lock"],
        [sym("sym-addr"), "acr_dio_q_lock"]
      ]
    ],
    [
      sym("qhd"),
      sym("i64"),
      [
        sym("if"),
        [sym("!="), sym("lane"), 0n],
        [sym("sym-addr"), "acr_dio_fast_q_head"],
        [sym("sym-addr"), "acr_dio_q_head"]
      ]
    ],
    [
      sym("qtl"),
      sym("i64"),
      [
        sym("if"),
        [sym("!="), sym("lane"), 0n],
        [sym("sym-addr"), "acr_dio_fast_q_tail"],
        [sym("sym-addr"), "acr_dio_q_tail"]
      ]
    ],
    [
      sym("qft"),
      sym("i64"),
      [
        sym("if"),
        [sym("!="), sym("lane"), 0n],
        [sym("sym-addr"), "acr_dio_fast_q_futex"],
        [sym("sym-addr"), "acr_dio_q_futex"]
      ]
    ],
    [
      sym("qcnt"),
      sym("i64"),
      [
        sym("if"),
        [sym("!="), sym("lane"), 0n],
        [sym("sym-addr"), "acr_dio_fast_queued"],
        [sym("sym-addr"), "acr_dio_queued"]
      ]
    ],
    [
      sym("rcnt"),
      sym("i64"),
      [
        sym("if"),
        [sym("!="), sym("lane"), 0n],
        [sym("sym-addr"), "acr_dio_fast_running"],
        [sym("sym-addr"), "acr_dio_running"]
      ]
    ],
    [
      sym("bcnt"),
      sym("i64"),
      [
        sym("if"),
        [sym("!="), sym("lane"), 0n],
        [sym("sym-addr"), "acr_dio_fast_readers"],
        [sym("sym-addr"), "acr_dio_readers"]
      ]
    ],
    [sym("bcap"), sym("i64"), [sym("if"), [sym("!="), sym("lane"), 0n], 24n, 56n]],
    [sym("dcnt"), sym("i64"), [sym("sym-addr"), "acr_dio_deferred"]],
    [sym("owner"), sym("i64"), [sym("sym-addr"), "acr_dio_retry_owner"]],
    [sym("ts"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 16n]]],
    [sym("token"), sym("i64"), [sym("+"), sym("wid"), 1n]],
    [sym("last_ready"), sym("i64"), 0n]
  ], [
    sym("while"),
    [sym("=="), 1n, 1n],
    [
      sym("let"),
      [
        [sym("job"), sym("i64"), 0n],
        [sym("first"), sym("i64"), 0n],
        [sym("dhead"), sym("i64"), 0n],
        [sym("dtail"), sym("i64"), 0n],
        [sym("flock_ns"), sym("i64"), 0n],
        [sym("prev"), sym("i64"), 0n],
        [sym("blk"), sym("i64"), 0n],
        [sym("can_cancel"), sym("i64"), 0n],
        [sym("wait_ns"), sym("i64"), 0n],
        [sym("wake_retry"), sym("i64"), 0n],
        [sym("stopping"), sym("i64"), 0n],
        [sym("seq"), sym("i64"), 0n],
        [sym("picked_cnt"), sym("i64"), sym("qcnt")]
      ],
      [sym("call-void"), "rt_spin_lock", sym("qlk")],
      [
        sym("if"),
        [sym("=="), sym("lane"), 0n],
        [
          sym("let"),
          [[sym("who"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("owner")], 0n]]],
          [
            sym("if"),
            [
              sym("or"),
              [sym("=="), sym("who"), 0n],
              [sym("=="), sym("who"), sym("token")],
              [sym("=="), sym("who"), [sym("-"), 0n, sym("token")]]
            ],
            [
              sym("if"),
              [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dcnt")], 0n], 0n],
              [
                sym("if"),
                [sym("!="), sym("who"), 0n],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("owner")], 0n, 0n]
              ],
              [
                sym("let-mv"),
                [[sym("head_job"), sym("i64")], [sym("head_cell"), sym("i64")], [sym("tail_cell"), sym("i64")]],
                [sym("call"), "rt_acr_dio_retry_head_locked"],
                [sym("set!"), sym("first"), sym("head_job")],
                [sym("set!"), sym("dhead"), sym("head_cell")],
                [sym("set!"), sym("dtail"), sym("tail_cell")],
                [
                  sym("let"),
                  [[sym("now"), sym("i64"), [sym("call"), "rt_acr_now_ns"]]],
                  [
                    sym("if"),
                    [sym(">="), sym("now"), 0n],
                    [
                      sym("set!"),
                      sym("flock_ns"),
                      [sym("-"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("first")], 96n], sym("now")]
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
          sym("or"),
          [sym("=="), sym("last_ready"), 0n],
          [sym("=="), sym("first"), 0n],
          [sym(">"), sym("flock_ns"), 0n]
        ],
        [
          sym("progn"),
          [sym("set!"), sym("job"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("qhd")], 0n]],
          [
            sym("while"),
            [sym("!="), sym("job"), 0n],
            [sym("set!"), sym("blk"), [sym("call"), "rt_acr_dio_job_blocking", sym("job")]],
            [sym("if"), [sym("=="), sym("blk"), 0n], [sym("break")]],
            [
              sym("if"),
              [sym("!="), [sym("call"), "rt_acr_dio_cancelled", sym("job")], 0n],
              [sym("progn"), [sym("set!"), sym("can_cancel"), 1n], [sym("break")]]
            ],
            [
              sym("if"),
              [sym("<"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("bcnt")], 0n], sym("bcap")],
              [sym("break")]
            ],
            [sym("set!"), sym("prev"), sym("job")],
            [sym("set!"), sym("job"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 0n]]
          ]
        ]
      ],
      [
        sym("if"),
        [sym("!="), sym("job"), 0n],
        [
          sym("progn"),
          [sym("set!"), sym("last_ready"), 1n],
          [sym("call-void"), "rt_acr_dio_unlink_locked", sym("job"), sym("prev"), sym("qhd"), sym("qtl")],
          [
            sym("if"),
            [sym("!="), sym("first"), 0n],
            [
              sym("progn"),
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("owner")], 0n, 0n],
              [sym("set!"), sym("wake_retry"), 1n],
              [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("qft")], 0n, 1n]
            ]
          ]
        ],
        [
          sym("progn"),
          [sym("set!"), sym("seq"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("qft")], 0n]],
          [
            sym("impl"),
            [
              sym("acr-lib"),
              [
                sym("set!"),
                sym("stopping"),
                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_lib_stopping"]], 0n]
              ]
            ]
          ],
          [
            sym("if"),
            [sym("=="), sym("first"), 0n],
            [sym("if"), [sym("!="), sym("prev"), 0n], [sym("set!"), sym("wait_ns"), 20000000n]],
            [
              sym("if"),
              [sym("or"), [sym("!="), sym("stopping"), 0n], [sym("<="), sym("flock_ns"), 0n]],
              [
                sym("progn"),
                [sym("set!"), sym("job"), sym("first")],
                [sym("set!"), sym("blk"), 0n],
                [sym("set!"), sym("last_ready"), 0n],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("owner")], 0n, sym("token")],
                [sym("set!"), sym("picked_cnt"), sym("dcnt")],
                [sym("call-void"), "rt_acr_dio_unlink_locked", sym("job"), 0n, sym("dhead"), sym("dtail")]
              ],
              [
                sym("progn"),
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("owner")], 0n, [sym("-"), 0n, sym("token")]],
                [
                  sym("set!"),
                  sym("wait_ns"),
                  [sym("if"), [sym(">"), sym("flock_ns"), 5000000n], 5000000n, sym("flock_ns")]
                ]
              ]
            ]
          ]
        ]
      ],
      [
        sym("if"),
        [sym("!="), sym("job"), 0n],
        [
          sym("progn"),
          [
            sym("store-rel"),
            sym("i64"),
            [sym("i64->ptr"), sym("picked_cnt")],
            0n,
            [sym("-"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("picked_cnt")], 0n], 1n]
          ],
          [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("rcnt")], 0n, 1n],
          [
            sym("if"),
            [sym("and"), [sym("!="), sym("blk"), 0n], [sym("=="), sym("can_cancel"), 0n]],
            [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("bcnt")], 0n, 1n]
          ]
        ]
      ],
      [sym("call-void"), "rt_spin_unlock", sym("qlk")],
      [
        sym("if"),
        [sym("!="), sym("wake_retry"), 0n],
        [sym("sys-void"), sym("futex"), sym("qft"), 129n, 1n, 0n, 0n, 0n]
      ],
      [
        sym("if"),
        [sym("=="), sym("job"), 0n],
        [
          sym("progn"),
          [sym("if"), [sym("!="), sym("stopping"), 0n], [sym("break")]],
          [
            sym("if"),
            [sym(">"), sym("wait_ns"), 0n],
            [
              sym("progn"),
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ts")], 0n, 0n],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ts")], 8n, sym("wait_ns")],
              [sym("sys-void"), sym("futex"), sym("qft"), 128n, sym("seq"), sym("ts"), 0n, 0n]
            ],
            [sym("sys-void"), sym("futex"), sym("qft"), 128n, sym("seq"), 0n, 0n, 0n]
          ],
          [sym("continue")]
        ]
      ],
      [
        sym("let"),
        [[sym("act"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 8n]]],
        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("job")], 120n, -1n],
        [
          sym("if"),
          [sym("!="), sym("can_cancel"), 0n],
          [sym("call-void"), "rt_acr_dio_cancel_job", sym("job")],
          [sym("call-void"), "rt_acr_dio_exec_job", sym("job")]
        ],
        [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("rcnt")], 0n, -1n],
        [
          sym("if"),
          [sym("and"), [sym("!="), sym("blk"), 0n], [sym("=="), sym("can_cancel"), 0n]],
          [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("bcnt")], 0n, -1n]
        ],
        [
          sym("if"),
          [
            sym("and"),
            [sym("=="), sym("lane"), 0n],
            [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 16n], 23n],
            [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 56n], -11n]
          ],
          [
            sym("let"),
            [[sym("rc"), sym("i64"), [sym("call"), "rt_acr_dio_defer_flock", sym("job")]]],
            [sym("if"), [sym("=="), sym("rc"), 0n], [sym("continue")]],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 56n, sym("rc")]
          ]
        ],
        [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("act")], 208n, 1n],
        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("job")], 120n, 1n],
        [sym("call-void"), "rt_acr_wake_from_io", sym("act")],
        [sym("call-void"), "rt_acr_desc_release", sym("act")]
      ]
    ]
  ]]]];
}

/** Emit the native entrypoints for the two dirty lanes. */
// local
function xaAcrDioPoolWorkerEntries(): unknown {
  return [
    [
      sym("routine"),
      "rt_acr_dio_worker_entry",
      [[sym("wid"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [sym("tailcall"), "rt_acr_dio_worker_loop", 0n, sym("wid")]
    ],
    [
      sym("routine"),
      "rt_acr_dio_fast_worker_entry",
      [[sym("wid"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [sym("tailcall"), "rt_acr_dio_worker_loop", 1n, sym("wid")]
    ]
  ];
}

/** Emit the per-lane lazy pool initialization routines. */
// local
function xaAcrDioPoolInit(): unknown {
  return [
    [
      sym("routine"),
      "rt_acr_dio_ensure",
      null,
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [
          sym("!="),
          [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_dio_inited"]], 0n],
          0n
        ],
        [sym("ret")]
      ],
      [sym("call-void"), "rt_w2p_enter_multicore"],
      [
        sym("let"),
        [[sym("lk"), sym("i64"), [sym("sym-addr"), "acr_dio_init_lock"]]],
        [sym("call-void"), "rt_spin_lock", sym("lk")],
        [
          sym("if"),
          [
            sym("!="),
            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_dio_inited"]], 0n],
            0n
          ],
          [sym("progn"), [sym("call-void"), "rt_spin_unlock", sym("lk")], [sym("ret")]]
        ],
        [
          sym("let"),
          [
            [
              sym("nw"),
              sym("i64"),
              [
                sym("call"),
                "rt_acr_parse_env_u64",
                [sym("val->i64"), [sym("data"), "acr_d_env_dirty_workers"]],
                24n,
                2n,
                1n,
                16n
              ]
            ],
            [sym("i"), sym("i64"), 0n]
          ],
          [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_dio_base"]], 0n, sym("nw")],
          [
            sym("store-rel"),
            sym("i64"),
            [sym("i64->ptr"), [sym("sym-addr"), "acr_dio_nworkers"]],
            0n,
            sym("nw")
          ],
          [
            sym("while"),
            [sym("<"), sym("i"), sym("nw")],
            [
              sym("if"),
              [sym("!="), [sym("call"), "rt_acr_dio_spawn_worker", sym("i"), 0n], 0n],
              [
                sym("progn"),
                [sym("call-void"), "rt_spin_unlock", sym("lk")],
                [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_msg_dio_init_err"]],
                [sym("ret")]
              ]
            ],
            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
          ],
          [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_dio_inited"]], 0n, 1n],
          [sym("call-void"), "rt_spin_unlock", sym("lk")]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_dio_fast_ensure",
      null,
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [
          sym("!="),
          [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_dio_fast_inited"]], 0n],
          0n
        ],
        [sym("ret")]
      ],
      [sym("call-void"), "rt_w2p_enter_multicore"],
      [
        sym("let"),
        [[sym("lk"), sym("i64"), [sym("sym-addr"), "acr_dio_fast_init_lock"]]],
        [sym("call-void"), "rt_spin_lock", sym("lk")],
        [
          sym("if"),
          [
            sym("!="),
            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_dio_fast_inited"]], 0n],
            0n
          ],
          [sym("progn"), [sym("call-void"), "rt_spin_unlock", sym("lk")], [sym("ret")]]
        ],
        [
          sym("let"),
          [
            [
              sym("nw"),
              sym("i64"),
              [
                sym("call"),
                "rt_acr_parse_env_u64",
                [sym("val->i64"), [sym("data"), "acr_d_env_dirty_workers"]],
                24n,
                2n,
                1n,
                16n
              ]
            ],
            [sym("i"), sym("i64"), 0n]
          ],
          [
            sym("store-rel"),
            sym("i64"),
            [sym("i64->ptr"), [sym("sym-addr"), "acr_dio_fast_base"]],
            0n,
            sym("nw")
          ],
          [
            sym("store-rel"),
            sym("i64"),
            [sym("i64->ptr"), [sym("sym-addr"), "acr_dio_fast_nworkers"]],
            0n,
            sym("nw")
          ],
          [
            sym("while"),
            [sym("<"), sym("i"), sym("nw")],
            [
              sym("if"),
              [sym("!="), [sym("call"), "rt_acr_dio_spawn_worker", sym("i"), 1n], 0n],
              [
                sym("progn"),
                [sym("call-void"), "rt_spin_unlock", sym("lk")],
                [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_msg_dio_init_err"]],
                [sym("ret")]
              ]
            ],
            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
          ],
          [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_dio_fast_inited"]], 0n, 1n],
          [sym("call-void"), "rt_spin_unlock", sym("lk")]
        ]
      ]
    ]
  ];
}

/** Emit the job enqueue, actor park, and final completion handshake. */
// local
function xaAcrDioPoolSubmit(): unknown {
  return [
    [
      sym("routine"),
      "rt_acr_dio_enqueue",
      [[sym("job"), sym("i64")], [sym("fast"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [
            sym("qlk"),
            sym("i64"),
            [
              sym("if"),
              [sym("!="), sym("fast"), 0n],
              [sym("sym-addr"), "acr_dio_fast_q_lock"],
              [sym("sym-addr"), "acr_dio_q_lock"]
            ]
          ],
          [
            sym("qhd"),
            sym("i64"),
            [
              sym("if"),
              [sym("!="), sym("fast"), 0n],
              [sym("sym-addr"), "acr_dio_fast_q_head"],
              [sym("sym-addr"), "acr_dio_q_head"]
            ]
          ],
          [
            sym("qtl"),
            sym("i64"),
            [
              sym("if"),
              [sym("!="), sym("fast"), 0n],
              [sym("sym-addr"), "acr_dio_fast_q_tail"],
              [sym("sym-addr"), "acr_dio_q_tail"]
            ]
          ],
          [
            sym("qft"),
            sym("i64"),
            [
              sym("if"),
              [sym("!="), sym("fast"), 0n],
              [sym("sym-addr"), "acr_dio_fast_q_futex"],
              [sym("sym-addr"), "acr_dio_q_futex"]
            ]
          ],
          [
            sym("qcnt"),
            sym("i64"),
            [
              sym("if"),
              [sym("!="), sym("fast"), 0n],
              [sym("sym-addr"), "acr_dio_fast_queued"],
              [sym("sym-addr"), "acr_dio_queued"]
            ]
          ]
        ],
        [sym("call-void"), "rt_spin_lock", sym("qlk")],
        [sym("call-void"), "rt_acr_dio_append_locked", sym("job"), sym("qhd"), sym("qtl")],
        [
          sym("store-rel"),
          sym("i64"),
          [sym("i64->ptr"), sym("qcnt")],
          0n,
          [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("qcnt")], 0n], 1n]
        ],
        [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("qft")], 0n, 1n],
        [sym("call-void"), "rt_spin_unlock", sym("qlk")],
        [sym("sys-void"), sym("futex"), sym("qft"), 129n, 1n, 0n, 0n, 0n]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_dio_submit_and_wait",
      [[sym("act"), sym("i64")], [sym("job"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [
            sym("fast"),
            sym("i64"),
            [
              sym("call"),
              "rt_acr_dio_op_is_fast",
              [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 16n]
            ]
          ]
        ],
        [
          sym("if"),
          [sym("!="), sym("fast"), 0n],
          [sym("call-void"), "rt_acr_dio_fast_ensure"],
          [sym("call-void"), "rt_acr_dio_ensure"]
        ],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 8n, sym("act")],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 120n, 0n],
        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("act")], 216n, 0n],
        [
          sym("let"),
          [[sym("mlk"), sym("i64"), [sym("+"), sym("act"), 64n]], [sym("tc"), sym("i64"), 0n]],
          [sym("call-void"), "rt_spin_lock", sym("mlk")],
          [sym("set!"), sym("tc"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 32n]],
          [
            sym("if"),
            [sym("!="), sym("tc"), 0n],
            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 122984n]], 0n, sym("job")]
          ],
          [sym("call-void"), "rt_spin_unlock", sym("mlk")]
        ],
        [sym("call-void"), "rt_acr_dio_enqueue", sym("job"), sym("fast")],
        [
          sym("if"),
          [sym("!="), sym("fast"), 0n],
          [sym("call-void"), "rt_acr_dio_fast_maybe_grow"],
          [sym("call-void"), "rt_acr_dio_maybe_grow"]
        ],
        [
          sym("while"),
          [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("job")], 120n], 1n],
          [sym("call-void"), "rt_acr_park_wait_io", sym("act")]
        ],
        [
          sym("let"),
          [[sym("mlk"), sym("i64"), [sym("+"), sym("act"), 64n]], [sym("tc"), sym("i64"), 0n]],
          [sym("call-void"), "rt_spin_lock", sym("mlk")],
          [sym("set!"), sym("tc"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 32n]],
          [
            sym("if"),
            [sym("!="), sym("tc"), 0n],
            [
              sym("if"),
              [
                sym("=="),
                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 122984n]], 0n],
                sym("job")
              ],
              [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 122984n]], 0n, 0n]
            ]
          ],
          [sym("call-void"), "rt_spin_unlock", sym("mlk")]
        ]
      ]
    ]
  ];
}

/** Collect detached-buffer, job, and worker routines in declaration order. */
export function xaAcrDioPoolRoutines(): unknown {
  return [...xaAcrDioPoolBuffers(), ...xaAcrDioPoolStreams(), ...xaAcrDioPoolStat(), ...xaAcrDioPoolExecBuffers(), ...xaAcrDioPoolLineReadiness(), ...xaAcrDioPoolLines(), ...xaAcrDioPoolReaddir(), ...xaAcrDioPoolExecFailure(), ...xaAcrDioPoolExec(), ...xaAcrDioPoolChildState(), ...xaAcrDioPoolProcSpawn(), ...xaAcrDioPoolProcPipes(), ...xaAcrDioPoolProcWait(), ...xaAcrDioPoolWriteSlow(), ...xaAcrDioPoolFd(), ...xaAcrDioPoolDispatch(), ...xaAcrDioPoolSpawn(), ...xaAcrDioPoolGrow(), ...xaAcrDioPoolCancel(), ...xaAcrDioPoolQueues(), ...xaAcrDioPoolWorker(), ...xaAcrDioPoolWorkerEntries(), ...xaAcrDioPoolInit(), ...xaAcrDioPoolSubmit()];
}

