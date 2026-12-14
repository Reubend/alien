// [Alien pure view (ts) | 16 fns, 0 structs | 0 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const sym = (s: string): symbol => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name

/** Return static (data ...) forms for the Win32 PAL (all Win32 PAL state lives inside rt_pal_futex_table). */
export function xaAirRtPalWinData(): unknown {
  return null;
}

/** Normalize Win32 errors and provide virtual memory wrappers. */
// local
function xaAirRtPalWinCore(): unknown {
  return [
    [
      sym("routine"),
      "rt_pal_init_fsgsbase",
      null,
      sym("->"),
      null,
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("let*"),
        [
          [sym("buf"), sym("ptr"), [sym("alloca"), 8n]],
          [
            sym("n_avx"),
            sym("i64"),
            [
              sym("zext"),
              sym("i64"),
              [
                sym("trunc"),
                sym("i32"),
                [
                  sym("call-ext-raw"),
                  "GetEnvironmentVariableA",
                  0n,
                  [sym("+"), [sym("val->i64"), [sym("data"), "rt_d_pal_no_avx2"]], 14n],
                  [sym("ptr->i64"), sym("buf")],
                  4n
                ]
              ]
            ]
          ],
          [
            sym("no_avx"),
            sym("i64"),
            [
              sym("if"),
              [
                sym("and"),
                [sym("=="), sym("n_avx"), 1n],
                [sym("=="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("buf"), 0n]], 49n]
              ],
              1n,
              0n
            ]
          ],
          [
            sym("n_fma"),
            sym("i64"),
            [
              sym("zext"),
              sym("i64"),
              [
                sym("trunc"),
                sym("i32"),
                [
                  sym("call-ext-raw"),
                  "GetEnvironmentVariableA",
                  0n,
                  [sym("+"), [sym("val->i64"), [sym("data"), "rt_d_pal_no_fma3"]], 14n],
                  [sym("ptr->i64"), sym("buf")],
                  4n
                ]
              ]
            ]
          ],
          [
            sym("no_fma"),
            sym("i64"),
            [
              sym("if"),
              [
                sym("and"),
                [sym("=="), sym("n_fma"), 1n],
                [sym("=="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("buf"), 0n]], 49n]
              ],
              1n,
              0n
            ]
          ],
          [
            sym("n_sse"),
            sym("i64"),
            [
              sym("zext"),
              sym("i64"),
              [
                sym("trunc"),
                sym("i32"),
                [
                  sym("call-ext-raw"),
                  "GetEnvironmentVariableA",
                  0n,
                  [sym("+"), [sym("val->i64"), [sym("data"), "rt_d_pal_no_sse42"]], 14n],
                  [sym("ptr->i64"), sym("buf")],
                  4n
                ]
              ]
            ]
          ],
          [
            sym("no_sse"),
            sym("i64"),
            [
              sym("if"),
              [
                sym("and"),
                [sym("=="), sym("n_sse"), 1n],
                [sym("=="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("buf"), 0n]], 49n]
              ],
              1n,
              0n
            ]
          ]
        ],
        [
          sym("if"),
          [sym("!="), sym("no_sse"), 0n],
          [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_has_sse42"]], 0n, 2n],
          [
            sym("if"),
            [sym("!="), sym("no_avx"), 0n],
            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_has_sse42"]], 0n, 8n]
          ]
        ],
        [
          sym("if"),
          [sym("and"), [sym("=="), sym("no_avx"), 0n], [sym("=="), sym("no_fma"), 0n]],
          [
            sym("progn"),
            [sym("call-void"), "rt_x64_detect_avx2_fma"],
            [
              sym("let"),
              [
                [
                  sym("n_512"),
                  sym("i64"),
                  [
                    sym("zext"),
                    sym("i64"),
                    [
                      sym("trunc"),
                      sym("i32"),
                      [
                        sym("call-ext-raw"),
                        "GetEnvironmentVariableA",
                        0n,
                        [sym("+"), [sym("val->i64"), [sym("data"), "rt_d_pal_no_avx512"]], 14n],
                        [sym("ptr->i64"), sym("buf")],
                        4n
                      ]
                    ]
                  ]
                ]
              ],
              [
                sym("if"),
                [
                  sym("not"),
                  [
                    sym("and"),
                    [sym("=="), sym("n_512"), 1n],
                    [sym("=="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("buf"), 0n]], 49n]
                  ]
                ],
                [sym("call-void"), "rt_x64_detect_avx512vl_dq"]
              ]
            ]
          ]
        ],
        [
          sym("let"),
          [
            [
              sym("n_s41"),
              sym("i64"),
              [
                sym("zext"),
                sym("i64"),
                [
                  sym("trunc"),
                  sym("i32"),
                  [
                    sym("call-ext-raw"),
                    "GetEnvironmentVariableA",
                    0n,
                    [sym("+"), [sym("val->i64"), [sym("data"), "rt_d_pal_no_sse41"]], 14n],
                    [sym("ptr->i64"), sym("buf")],
                    4n
                  ]
                ]
              ]
            ]
          ],
          [
            sym("if"),
            [
              sym("not"),
              [
                sym("and"),
                [sym("=="), sym("n_s41"), 1n],
                [sym("=="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("buf"), 0n]], 49n]
              ]
            ],
            [sym("call-void"), "rt_x64_detect_sse41"]
          ]
        ],
        [sym("ret")]
      ]
    ],
    [
      sym("routine"),
      "rt_pal_map_os_errno",
      [[sym("e"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [sym("if"), [sym("=="), sym("e"), 0n], [sym("ret"), 0n]],
      [sym("if"), [sym("or"), [sym("=="), sym("e"), 2n], [sym("=="), sym("e"), 3n]], [sym("ret"), 2n]],
      [sym("if"), [sym("=="), sym("e"), 4n], [sym("ret"), 24n]],
      [sym("if"), [sym("or"), [sym("=="), sym("e"), 5n], [sym("=="), sym("e"), 32n]], [sym("ret"), 13n]],
      [sym("if"), [sym("=="), sym("e"), 6n], [sym("ret"), 9n]],
      [sym("if"), [sym("or"), [sym("=="), sym("e"), 8n], [sym("=="), sym("e"), 14n]], [sym("ret"), 12n]],
      [sym("if"), [sym("=="), sym("e"), 87n], [sym("ret"), 22n]],
      [sym("if"), [sym("or"), [sym("=="), sym("e"), 80n], [sym("=="), sym("e"), 183n]], [sym("ret"), 17n]],
      [
        sym("if"),
        [sym("or"), [sym("=="), sym("e"), 109n], [sym("=="), sym("e"), 232n]],
        [sym("ret"), 32n]
      ],
      [sym("if"), [sym("=="), sym("e"), 112n], [sym("ret"), 28n]],
      [
        sym("if"),
        [sym("or"), [sym("=="), sym("e"), 122n], [sym("=="), sym("e"), 206n]],
        [sym("ret"), 34n]
      ],
      [sym("if"), [sym("=="), sym("e"), 145n], [sym("ret"), 39n]],
      [sym("if"), [sym("=="), sym("e"), 267n], [sym("ret"), 20n]],
      [
        sym("if"),
        [
          sym("or"),
          [sym("=="), sym("e"), 258n],
          [sym("=="), sym("e"), 1460n],
          [sym("=="), sym("e"), 10060n]
        ],
        [sym("ret"), 110n]
      ],
      [sym("if"), [sym("=="), sym("e"), 10004n], [sym("ret"), 4n]],
      [sym("if"), [sym("=="), sym("e"), 10009n], [sym("ret"), 9n]],
      [sym("if"), [sym("=="), sym("e"), 10013n], [sym("ret"), 13n]],
      [sym("if"), [sym("=="), sym("e"), 10014n], [sym("ret"), 14n]],
      [sym("if"), [sym("=="), sym("e"), 10022n], [sym("ret"), 22n]],
      [sym("if"), [sym("=="), sym("e"), 10024n], [sym("ret"), 24n]],
      [sym("if"), [sym("=="), sym("e"), 10035n], [sym("ret"), 11n]],
      [sym("if"), [sym("=="), sym("e"), 10036n], [sym("ret"), 115n]],
      [sym("if"), [sym("=="), sym("e"), 10037n], [sym("ret"), 114n]],
      [sym("if"), [sym("=="), sym("e"), 10038n], [sym("ret"), 88n]],
      [sym("if"), [sym("=="), sym("e"), 10040n], [sym("ret"), 90n]],
      [sym("if"), [sym("=="), sym("e"), 10042n], [sym("ret"), 92n]],
      [sym("if"), [sym("=="), sym("e"), 10047n], [sym("ret"), 97n]],
      [sym("if"), [sym("=="), sym("e"), 10048n], [sym("ret"), 98n]],
      [sym("if"), [sym("=="), sym("e"), 10049n], [sym("ret"), 99n]],
      [sym("if"), [sym("=="), sym("e"), 10051n], [sym("ret"), 101n]],
      [sym("if"), [sym("=="), sym("e"), 10053n], [sym("ret"), 103n]],
      [sym("if"), [sym("=="), sym("e"), 10054n], [sym("ret"), 104n]],
      [sym("if"), [sym("=="), sym("e"), 10055n], [sym("ret"), 105n]],
      [sym("if"), [sym("=="), sym("e"), 10056n], [sym("ret"), 106n]],
      [sym("if"), [sym("=="), sym("e"), 10057n], [sym("ret"), 107n]],
      [sym("if"), [sym("=="), sym("e"), 10058n], [sym("ret"), 32n]],
      [sym("if"), [sym("=="), sym("e"), 10061n], [sym("ret"), 111n]],
      [sym("if"), [sym("=="), sym("e"), 10065n], [sym("ret"), 113n]],
      [sym("ret"), 5n]
    ],
    [
      sym("routine"),
      "rt_pal_neg_errno",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [
            sym("e"),
            sym("i64"),
            [sym("zext"), sym("i64"), [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "GetLastError", 0n]]]
          ]
        ],
        [sym("ret"), [sym("-"), 0n, [sym("call"), "rt_pal_map_os_errno", sym("e")]]]
      ]
    ],
    [
      sym("routine"),
      "rt_pal_neg_errno_raw",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("let"),
        [
          [
            sym("e"),
            sym("i64"),
            [sym("zext"), sym("i64"), [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "GetLastError", 0n]]]
          ]
        ],
        [sym("ret"), [sym("-"), 0n, [sym("call"), "rt_pal_map_os_errno", sym("e")]]]
      ]
    ],
    [
      sym("routine"),
      "rt_pal_mmap_anon",
      [[sym("sz"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("p"), sym("i64"), [sym("call-ext-raw"), "VirtualAlloc", 0n, 0n, sym("sz"), 12288n, 4n]]],
        [sym("if"), [sym("=="), sym("p"), 0n], [sym("ret"), -12n], [sym("ret"), sym("p")]]
      ]
    ],
    [
      sym("routine"),
      "rt_pal_mmap_anon_raw",
      [[sym("sz"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("let"),
        [[sym("p"), sym("i64"), [sym("call-ext-raw"), "VirtualAlloc", 0n, 0n, sym("sz"), 12288n, 4n]]],
        [sym("if"), [sym("=="), sym("p"), 0n], [sym("ret"), -12n], [sym("ret"), sym("p")]]
      ]
    ],
    [
      sym("routine"),
      "rt_pal_munmap",
      [[sym("addr"), sym("i64")], [sym("sz"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [
            sym("ok"),
            sym("i64"),
            [
              sym("zext"),
              sym("i64"),
              [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "VirtualFree", 0n, sym("addr"), 0n, 32768n]]
            ]
          ]
        ],
        [
          sym("if"),
          [sym("=="), sym("ok"), 0n],
          [sym("ret"), [sym("call"), "rt_pal_neg_errno"]],
          [sym("ret"), 0n]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_pal_munmap_raw",
      [[sym("addr"), sym("i64")], [sym("sz"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("let"),
        [
          [
            sym("ok"),
            sym("i64"),
            [
              sym("zext"),
              sym("i64"),
              [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "VirtualFree", 0n, sym("addr"), 0n, 32768n]]
            ]
          ]
        ],
        [
          sym("if"),
          [sym("=="), sym("ok"), 0n],
          [sym("ret"), [sym("call"), "rt_pal_neg_errno_raw"]],
          [sym("ret"), 0n]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_pal_win_prot",
      [[sym("prot"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("let"),
        [[sym("p"), sym("i64"), [sym("and"), sym("prot"), 7n]]],
        [sym("if"), [sym("=="), sym("p"), 0n], [sym("ret"), 1n]],
        [sym("if"), [sym("=="), sym("p"), 1n], [sym("ret"), 2n]],
        [sym("if"), [sym("or"), [sym("=="), sym("p"), 2n], [sym("=="), sym("p"), 3n]], [sym("ret"), 4n]],
        [sym("if"), [sym("=="), sym("p"), 4n], [sym("ret"), 16n]],
        [sym("if"), [sym("=="), sym("p"), 5n], [sym("ret"), 32n]],
        [sym("ret"), 64n]
      ]
    ],
    [
      sym("routine"),
      "rt_pal_mprotect",
      [[sym("addr"), sym("i64")], [sym("sz"), sym("i64")], [sym("prot"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("wp"), sym("i64"), [sym("call"), "rt_pal_win_prot", sym("prot")]],
          [sym("oldp"), sym("ptr"), [sym("alloca"), 8n]]
        ],
        [
          sym("let"),
          [
            [
              sym("ok"),
              sym("i64"),
              [
                sym("zext"),
                sym("i64"),
                [
                  sym("trunc"),
                  sym("i32"),
                  [
                    sym("call-ext-raw"),
                    "VirtualProtect",
                    0n,
                    sym("addr"),
                    sym("sz"),
                    sym("wp"),
                    [sym("ptr->i64"), sym("oldp")]
                  ]
                ]
              ]
            ]
          ],
          [
            sym("if"),
            [sym("=="), sym("ok"), 0n],
            [sym("ret"), [sym("call"), "rt_pal_neg_errno"]],
            [sym("ret"), 0n]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_pal_mmap_file_ro",
      [[sym("fd"), sym("i64")], [sym("sz"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("ret"), -38n]
    ],
    [
      sym("routine"),
      "rt_pal_jit_wx",
      [[sym("write_p"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [sym("ret")]
    ]
  ];
}

/** Store native handles and sockets behind PAL descriptors. */
// local
function xaAirRtPalWinFdTable(): unknown {
  return [
    [
      sym("routine"),
      "rt_win_fdt",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("let*"),
        [
          [
            sym("sp"),
            sym("ptr"),
            [sym("i64->ptr"), [sym("+"), [sym("sym-addr"), "rt_pal_futex_table"], 1568n]]
          ],
          [sym("cur"), sym("i64"), [sym("load-acq"), sym("i64"), sym("sp"), 0n]]
        ],
        [sym("if"), [sym("!="), sym("cur"), 0n], [sym("ret"), sym("cur")]],
        [
          sym("let"),
          [[sym("nt"), sym("i64"), [sym("call-ext-raw"), "VirtualAlloc", 0n, 0n, 65536n, 12288n, 4n]]],
          [sym("if"), [sym("=="), sym("nt"), 0n], [sym("ret"), 0n]],
          [
            sym("let-mv"),
            [[sym("old"), sym("i64")], [sym("ok"), sym("b1")]],
            [sym("cas"), sym("i64"), sym("sp"), 0n, 0n, sym("nt")],
            [sym("if"), sym("ok"), [sym("ret"), sym("nt")]],
            [sym("call-ext-raw-void"), "VirtualFree", 0n, sym("nt"), 0n, 32768n],
            [sym("ret"), sym("old")]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_win_fd_alloc",
      [[sym("h"), sym("i64")], [sym("kind"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("let"),
        [[sym("ft"), sym("i64"), [sym("call"), "rt_win_fdt"]], [sym("i"), sym("i64"), 3n]],
        [sym("if"), [sym("=="), sym("ft"), 0n], [sym("ret"), -12n]],
        [
          sym("while"),
          [sym("<"), sym("i"), 4096n],
          [
            sym("let"),
            [
              [
                sym("kp"),
                sym("ptr"),
                [sym("i64->ptr"), [sym("+"), sym("ft"), [sym("+"), [sym("shl"), sym("i"), 4n], 8n]]]
              ]
            ],
            [
              sym("if"),
              [sym("=="), [sym("load-acq"), sym("i64"), sym("kp"), 0n], 0n],
              [
                sym("let-mv"),
                [[sym("old"), sym("i64")], [sym("ok"), sym("b1")]],
                [sym("cas"), sym("i64"), sym("kp"), 0n, 0n, -1n],
                [
                  sym("if"),
                  sym("ok"),
                  [
                    sym("progn"),
                    [
                      sym("store"),
                      sym("i64"),
                      [sym("i64->ptr"), [sym("+"), sym("ft"), [sym("shl"), sym("i"), 4n]]],
                      0n,
                      sym("h")
                    ],
                    [sym("store-rel"), sym("i64"), sym("kp"), 0n, sym("kind")],
                    [sym("ret"), sym("i")]
                  ]
                ]
              ]
            ]
          ],
          [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
        ],
        [sym("ret"), -24n]
      ]
    ],
    [
      sym("routine"),
      "rt_win_fd_kind",
      [[sym("fd"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [sym("if"), [sym("and"), [sym(">="), sym("fd"), 0n], [sym("<"), sym("fd"), 3n]], [sym("ret"), 1n]],
      [sym("if"), [sym("or"), [sym("<"), sym("fd"), 3n], [sym(">="), sym("fd"), 4096n]], [sym("ret"), 0n]],
      [
        sym("let"),
        [
          [
            sym("ft"),
            sym("i64"),
            [
              sym("load-acq"),
              sym("i64"),
              [sym("i64->ptr"), [sym("+"), [sym("sym-addr"), "rt_pal_futex_table"], 1568n]],
              0n
            ]
          ]
        ],
        [sym("if"), [sym("=="), sym("ft"), 0n], [sym("ret"), 0n]],
        [
          sym("let"),
          [
            [
              sym("k"),
              sym("i64"),
              [
                sym("load-acq"),
                sym("i64"),
                [sym("i64->ptr"), [sym("+"), sym("ft"), [sym("+"), [sym("shl"), sym("fd"), 4n], 8n]]],
                0n
              ]
            ]
          ],
          [sym("if"), [sym("<"), sym("k"), 0n], [sym("ret"), 0n], [sym("ret"), sym("k")]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_win_fd_to_handle",
      [[sym("fd"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("if"),
        [sym("=="), sym("fd"), 0n],
        [sym("ret"), [sym("call-ext-raw"), "GetStdHandle", 0n, -10n]]
      ],
      [
        sym("if"),
        [sym("=="), sym("fd"), 1n],
        [sym("ret"), [sym("call-ext-raw"), "GetStdHandle", 0n, -11n]]
      ],
      [
        sym("if"),
        [sym("=="), sym("fd"), 2n],
        [sym("ret"), [sym("call-ext-raw"), "GetStdHandle", 0n, -12n]]
      ],
      [sym("if"), [sym("=="), [sym("call"), "rt_win_fd_kind", sym("fd")], 0n], [sym("ret"), -1n]],
      [
        sym("let"),
        [
          [
            sym("ft"),
            sym("i64"),
            [
              sym("load-acq"),
              sym("i64"),
              [sym("i64->ptr"), [sym("+"), [sym("sym-addr"), "rt_pal_futex_table"], 1568n]],
              0n
            ]
          ]
        ],
        [
          sym("ret"),
          [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("ft"), [sym("shl"), sym("fd"), 4n]]], 0n]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_win_fd_release",
      [[sym("fd"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [sym("if"), [sym("or"), [sym("<"), sym("fd"), 3n], [sym(">="), sym("fd"), 4096n]], [sym("ret")]],
      [
        sym("let"),
        [
          [
            sym("ft"),
            sym("i64"),
            [
              sym("load-acq"),
              sym("i64"),
              [sym("i64->ptr"), [sym("+"), [sym("sym-addr"), "rt_pal_futex_table"], 1568n]],
              0n
            ]
          ]
        ],
        [sym("if"), [sym("=="), sym("ft"), 0n], [sym("ret")]],
        [
          sym("store"),
          sym("i64"),
          [sym("i64->ptr"), [sym("+"), sym("ft"), [sym("shl"), sym("fd"), 4n]]],
          0n,
          0n
        ],
        [
          sym("store-rel"),
          sym("i64"),
          [sym("i64->ptr"), [sym("+"), sym("ft"), [sym("+"), [sym("shl"), sym("fd"), 4n], 8n]]],
          0n,
          0n
        ],
        [sym("ret")]
      ]
    ]
  ];
}

/** Open, close, read, write, and stat Win32 files and console handles. */
// local
function xaAirRtPalWinFdIo(): unknown {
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
        [
          [sym("amode"), sym("i64"), [sym("and"), sym("pal_flags"), 3n]],
          [sym("access"), sym("i64"), 2147483648n],
          [sym("disp"), sym("i64"), 3n],
          [sym("kind"), sym("i64"), 1n]
        ],
        [sym("if"), [sym("=="), sym("amode"), 1n], [sym("set!"), sym("access"), 1073741824n]],
        [sym("if"), [sym("=="), sym("amode"), 2n], [sym("set!"), sym("access"), 3221225472n]],
        [
          sym("let"),
          [
            [sym("creat"), sym("i64"), [sym("and"), sym("pal_flags"), 4n]],
            [sym("trunc_f"), sym("i64"), [sym("and"), sym("pal_flags"), 8n]]
          ],
          [
            sym("if"),
            [sym("!="), [sym("and"), sym("pal_flags"), 16n], 0n],
            [
              sym("if"),
              [sym("=="), sym("trunc_f"), 0n],
              [
                sym("set!"),
                sym("access"),
                [sym("or"), [sym("if"), [sym("=="), sym("amode"), 2n], 2147483648n, 0n], 1048580n]
              ],
              [sym("set!"), sym("kind"), 3n]
            ]
          ],
          [
            sym("if"),
            [sym("and"), [sym("!="), sym("creat"), 0n], [sym("!="), sym("trunc_f"), 0n]],
            [sym("set!"), sym("disp"), 2n],
            [
              sym("if"),
              [sym("!="), sym("creat"), 0n],
              [sym("set!"), sym("disp"), 4n],
              [sym("if"), [sym("!="), sym("trunc_f"), 0n], [sym("set!"), sym("disp"), 5n]]
            ]
          ]
        ],
        [
          sym("let"),
          [
            [
              sym("h"),
              sym("i64"),
              [sym("call-ext-raw"), "CreateFileA", 0n, sym("path"), sym("access"), 7n, 0n, sym("disp"), 128n, 0n]
            ]
          ],
          [sym("if"), [sym("=="), sym("h"), -1n], [sym("ret"), [sym("call"), "rt_pal_neg_errno"]]],
          [
            sym("let"),
            [[sym("fd"), sym("i64"), [sym("call"), "rt_win_fd_alloc", sym("h"), sym("kind")]]],
            [sym("if"), [sym("<"), sym("fd"), 0n], [sym("call-ext-raw-void"), "CloseHandle", 0n, sym("h")]],
            [sym("ret"), sym("fd")]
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
        sym("if"),
        [sym("and"), [sym(">="), sym("fd"), 0n], [sym("<"), sym("fd"), 3n]],
        [
          sym("let"),
          [[sym("h"), sym("i64"), [sym("call"), "rt_win_fd_to_handle", sym("fd")]]],
          [
            sym("let"),
            [
              [
                sym("ok"),
                sym("i64"),
                [
                  sym("zext"),
                  sym("i64"),
                  [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "CloseHandle", 0n, sym("h")]]
                ]
              ]
            ],
            [sym("if"), [sym("=="), sym("ok"), 0n], [sym("ret"), [sym("call"), "rt_pal_neg_errno"]]],
            [sym("ret"), 0n]
          ]
        ]
      ],
      [
        sym("if"),
        [sym("or"), [sym("<"), sym("fd"), 3n], [sym(">="), sym("fd"), 4096n]],
        [sym("ret"), -9n]
      ],
      [
        sym("let"),
        [
          [
            sym("ft"),
            sym("i64"),
            [
              sym("load-acq"),
              sym("i64"),
              [sym("i64->ptr"), [sym("+"), [sym("sym-addr"), "rt_pal_futex_table"], 1568n]],
              0n
            ]
          ]
        ],
        [sym("if"), [sym("=="), sym("ft"), 0n], [sym("ret"), -9n]],
        [
          sym("let*"),
          [
            [
              sym("kp"),
              sym("ptr"),
              [sym("i64->ptr"), [sym("+"), sym("ft"), [sym("+"), [sym("shl"), sym("fd"), 4n], 8n]]]
            ],
            [sym("k"), sym("i64"), [sym("load-acq"), sym("i64"), sym("kp"), 0n]]
          ],
          [sym("if"), [sym("<="), sym("k"), 0n], [sym("ret"), -9n]],
          [
            sym("let-mv"),
            [[sym("old"), sym("i64")], [sym("ok_cas"), sym("b1")]],
            [sym("cas"), sym("i64"), sym("kp"), 0n, sym("k"), -1n],
            [sym("if"), [sym("not"), sym("ok_cas")], [sym("ret"), -9n]]
          ],
          [
            sym("let"),
            [
              [
                sym("h"),
                sym("i64"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("ft"), [sym("shl"), sym("fd"), 4n]]], 0n]
              ],
              [sym("res"), sym("i64"), 0n]
            ],
            [
              sym("if"),
              [sym("=="), sym("k"), 2n],
              [
                sym("let"),
                [
                  [
                    sym("rc"),
                    sym("i64"),
                    [
                      sym("sext"),
                      sym("i64"),
                      [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "closesocket", 0n, sym("h")]]
                    ]
                  ]
                ],
                [
                  sym("if"),
                  [sym("!="), sym("rc"), 0n],
                  [sym("set!"), sym("res"), [sym("call"), "rt_win_wsa_neg_errno"]]
                ]
              ],
              [
                sym("let"),
                [
                  [
                    sym("ok"),
                    sym("i64"),
                    [
                      sym("zext"),
                      sym("i64"),
                      [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "CloseHandle", 0n, sym("h")]]
                    ]
                  ]
                ],
                [
                  sym("if"),
                  [sym("=="), sym("ok"), 0n],
                  [sym("set!"), sym("res"), [sym("call"), "rt_pal_neg_errno"]]
                ]
              ]
            ],
            [sym("call-void"), "rt_win_fd_release", sym("fd")],
            [sym("ret"), sym("res")]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_pal_read",
      [[sym("fd"), sym("i64")], [sym("buf"), sym("i64")], [sym("n"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("if"), [sym("<"), sym("n"), 0n], [sym("ret"), -22n]],
      [
        sym("let"),
        [[sym("k"), sym("i64"), [sym("call"), "rt_win_fd_kind", sym("fd")]]],
        [sym("if"), [sym("=="), sym("k"), 0n], [sym("ret"), -9n]],
        [
          sym("if"),
          [sym("=="), sym("k"), 2n],
          [sym("ret"), [sym("call"), "rt_pal_recvfrom", sym("fd"), sym("buf"), sym("n"), 0n, 0n, 0n]]
        ],
        [
          sym("let"),
          [
            [sym("h"), sym("i64"), [sym("call"), "rt_win_fd_to_handle", sym("fd")]],
            [sym("nr"), sym("ptr"), [sym("alloca"), 8n]],
            [sym("cnt"), sym("i64"), sym("n")]
          ],
          [sym("if"), [sym(">"), sym("cnt"), 2147483647n], [sym("set!"), sym("cnt"), 2147483647n]],
          [sym("store"), sym("i64"), sym("nr"), 0n, 0n],
          [
            sym("let"),
            [
              [
                sym("ok"),
                sym("i64"),
                [
                  sym("zext"),
                  sym("i64"),
                  [
                    sym("trunc"),
                    sym("i32"),
                    [
                      sym("call-ext-raw"),
                      "ReadFile",
                      0n,
                      sym("h"),
                      sym("buf"),
                      sym("cnt"),
                      [sym("ptr->i64"), sym("nr")],
                      0n
                    ]
                  ]
                ]
              ]
            ],
            [
              sym("if"),
              [sym("=="), sym("ok"), 0n],
              [
                sym("let"),
                [
                  [
                    sym("e"),
                    sym("i64"),
                    [sym("zext"), sym("i64"), [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "GetLastError", 0n]]]
                  ]
                ],
                [sym("if"), [sym("=="), sym("e"), 109n], [sym("ret"), 0n]],
                [sym("ret"), [sym("-"), 0n, [sym("call"), "rt_pal_map_os_errno", sym("e")]]]
              ]
            ],
            [sym("ret"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("nr"), 0n]]]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_pal_write",
      [[sym("fd"), sym("i64")], [sym("buf"), sym("i64")], [sym("n"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("if"), [sym("<"), sym("n"), 0n], [sym("ret"), -22n]],
      [
        sym("let"),
        [[sym("k"), sym("i64"), [sym("call"), "rt_win_fd_kind", sym("fd")]]],
        [sym("if"), [sym("=="), sym("k"), 0n], [sym("ret"), -9n]],
        [
          sym("if"),
          [sym("=="), sym("k"), 2n],
          [sym("ret"), [sym("call"), "rt_pal_sendto", sym("fd"), sym("buf"), sym("n"), 0n, 0n, 0n]]
        ],
        [
          sym("let"),
          [
            [sym("h"), sym("i64"), [sym("call"), "rt_win_fd_to_handle", sym("fd")]],
            [sym("nw"), sym("ptr"), [sym("alloca"), 8n]],
            [sym("cnt"), sym("i64"), sym("n")]
          ],
          [
            sym("if"),
            [sym("=="), sym("k"), 3n],
            [
              sym("let"),
              [
                [
                  sym("sk"),
                  sym("i64"),
                  [
                    sym("zext"),
                    sym("i64"),
                    [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "SetFilePointerEx", 0n, sym("h"), 0n, 0n, 2n]]
                  ]
                ]
              ],
              [sym("if"), [sym("=="), sym("sk"), 0n], [sym("ret"), [sym("call"), "rt_pal_neg_errno"]]]
            ]
          ],
          [sym("if"), [sym(">"), sym("cnt"), 2147483647n], [sym("set!"), sym("cnt"), 2147483647n]],
          [sym("store"), sym("i64"), sym("nw"), 0n, 0n],
          [
            sym("let"),
            [
              [
                sym("ok"),
                sym("i64"),
                [
                  sym("zext"),
                  sym("i64"),
                  [
                    sym("trunc"),
                    sym("i32"),
                    [
                      sym("call-ext-raw"),
                      "WriteFile",
                      0n,
                      sym("h"),
                      sym("buf"),
                      sym("cnt"),
                      [sym("ptr->i64"), sym("nw")],
                      0n
                    ]
                  ]
                ]
              ]
            ],
            [sym("if"), [sym("=="), sym("ok"), 0n], [sym("ret"), [sym("call"), "rt_pal_neg_errno"]]],
            [sym("ret"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("nw"), 0n]]]
          ]
        ]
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
        sym("let"),
        [[sym("fad"), sym("ptr"), [sym("alloca"), 40n]]],
        [
          sym("let"),
          [
            [
              sym("ok"),
              sym("i64"),
              [
                sym("zext"),
                sym("i64"),
                [
                  sym("trunc"),
                  sym("i32"),
                  [sym("call-ext-raw"), "GetFileAttributesExA", 0n, sym("path"), 0n, [sym("ptr->i64"), sym("fad")]]
                ]
              ]
            ]
          ],
          [sym("if"), [sym("=="), sym("ok"), 0n], [sym("ret"), [sym("call"), "rt_pal_neg_errno"]]],
          [
            sym("let*"),
            [
              [sym("attrs"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("fad"), 0n]]],
              [sym("sz_hi"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("fad"), 28n]]],
              [sym("sz_lo"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("fad"), 32n]]],
              [sym("sz"), sym("i64"), [sym("or"), [sym("shl"), sym("sz_hi"), 32n], sym("sz_lo")]],
              [sym("ft_lo"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("fad"), 20n]]],
              [sym("ft_hi"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("fad"), 24n]]],
              [sym("ft"), sym("i64"), [sym("or"), [sym("shl"), sym("ft_hi"), 32n], sym("ft_lo")]],
              [sym("unix_100ns"), sym("i64"), [sym("-"), sym("ft"), 116444736000000000n]],
              [sym("mtime_ns"), sym("i64"), [sym("*"), sym("unix_100ns"), 100n]],
              [
                sym("mode"),
                sym("i64"),
                [sym("if"), [sym("!="), [sym("and"), sym("attrs"), 16n], 0n], 16877n, 33188n]
              ],
              [sym("op"), sym("ptr"), [sym("i64->ptr"), sym("out_i")]]
            ],
            [sym("store"), sym("i64"), sym("op"), 0n, sym("sz")],
            [sym("store"), sym("i64"), sym("op"), 8n, sym("mode")],
            [sym("store"), sym("i64"), sym("op"), 16n, sym("mtime_ns")],
            [sym("ret"), 0n]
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
      [sym("if"), [sym("=="), [sym("call"), "rt_win_fd_kind", sym("fd")], 0n], [sym("ret"), -9n]],
      [
        sym("let"),
        [
          [sym("h"), sym("i64"), [sym("call"), "rt_win_fd_to_handle", sym("fd")]],
          [sym("szp"), sym("ptr"), [sym("alloca"), 8n]]
        ],
        [sym("store"), sym("i64"), sym("szp"), 0n, 0n],
        [
          sym("let"),
          [
            [
              sym("ok"),
              sym("i64"),
              [
                sym("zext"),
                sym("i64"),
                [
                  sym("trunc"),
                  sym("i32"),
                  [sym("call-ext-raw"), "GetFileSizeEx", 0n, sym("h"), [sym("ptr->i64"), sym("szp")]]
                ]
              ]
            ]
          ],
          [sym("if"), [sym("=="), sym("ok"), 0n], [sym("ret"), [sym("call"), "rt_pal_neg_errno"]]],
          [
            sym("let"),
            [[sym("op"), sym("ptr"), [sym("i64->ptr"), sym("out_i")]]],
            [sym("store"), sym("i64"), sym("op"), 0n, [sym("load"), sym("i64"), sym("szp"), 0n]],
            [sym("store"), sym("i64"), sym("op"), 8n, 33188n],
            [sym("store"), sym("i64"), sym("op"), 16n, 0n],
            [sym("ret"), 0n]
          ]
        ]
      ]
    ]
  ];
}

/** Wrap Windows path operations and descriptor flags; stub unsupported calls. */
// local
function xaAirRtPalWinPathsAndFlags(): unknown {
  return [
    [
      sym("routine"),
      "rt_pal_mkdir",
      [[sym("path"), sym("i64")], [sym("mode"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [
            sym("ok"),
            sym("i64"),
            [
              sym("zext"),
              sym("i64"),
              [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "CreateDirectoryA", 0n, sym("path"), 0n]]
            ]
          ]
        ],
        [
          sym("if"),
          [sym("=="), sym("ok"), 0n],
          [sym("ret"), [sym("call"), "rt_pal_neg_errno"]],
          [sym("ret"), 0n]
        ]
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
        sym("let"),
        [
          [
            sym("ok"),
            sym("i64"),
            [
              sym("zext"),
              sym("i64"),
              [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "DeleteFileA", 0n, sym("path")]]
            ]
          ]
        ],
        [
          sym("if"),
          [sym("=="), sym("ok"), 0n],
          [sym("ret"), [sym("call"), "rt_pal_neg_errno"]],
          [sym("ret"), 0n]
        ]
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
        sym("let"),
        [
          [
            sym("ok"),
            sym("i64"),
            [
              sym("zext"),
              sym("i64"),
              [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "MoveFileExA", 0n, sym("src"), sym("dst"), 1n]]
            ]
          ]
        ],
        [
          sym("if"),
          [sym("=="), sym("ok"), 0n],
          [sym("ret"), [sym("call"), "rt_pal_neg_errno"]],
          [sym("ret"), 0n]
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
        sym("let"),
        [
          [
            sym("n"),
            sym("i64"),
            [
              sym("zext"),
              sym("i64"),
              [
                sym("trunc"),
                sym("i32"),
                [sym("call-ext-raw"), "GetCurrentDirectoryA", 0n, sym("buflen"), sym("buf")]
              ]
            ]
          ]
        ],
        [sym("if"), [sym("=="), sym("n"), 0n], [sym("ret"), [sym("call"), "rt_pal_neg_errno"]]],
        [sym("if"), [sym(">="), sym("n"), sym("buflen")], [sym("ret"), -34n]],
        [sym("ret"), [sym("+"), sym("n"), 1n]]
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
        sym("let"),
        [
          [
            sym("n"),
            sym("i64"),
            [
              sym("zext"),
              sym("i64"),
              [
                sym("trunc"),
                sym("i32"),
                [sym("call-ext-raw"), "GetModuleFileNameA", 0n, 0n, sym("buf"), sym("buflen")]
              ]
            ]
          ]
        ],
        [sym("if"), [sym("=="), sym("n"), 0n], [sym("ret"), [sym("call"), "rt_pal_neg_errno"]]],
        [sym("if"), [sym(">="), sym("n"), sym("buflen")], [sym("ret"), -34n]],
        [sym("ret"), sym("n")]
      ]
    ],
    [
      sym("routine"),
      "rt_pal_readlink",
      [[sym("path"), sym("i64")], [sym("buf"), sym("i64")], [sym("buflen"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("ret"), -38n]
    ],
    [
      sym("routine"),
      "rt_pal_chmod",
      [[sym("path"), sym("i64")], [sym("mode"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("ret"), -38n]
    ],
    [
      sym("routine"),
      "rt_pal_fcntl_cloexec",
      [[sym("fd"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("ret"), 0n]
    ],
    [
      sym("routine"),
      "rt_pal_pipe",
      [[sym("fds_ptr"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("ret"), -38n]
    ],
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
      [sym("ret"), -38n]
    ],
    [
      sym("routine"),
      "rt_pal_fcntl_nonblock",
      [[sym("fd"), sym("i64")], [sym("on"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("if"), [sym("!="), [sym("call"), "rt_win_fd_kind", sym("fd")], 2n], [sym("ret"), -38n]],
      [
        sym("let"),
        [[sym("argp"), sym("ptr"), [sym("alloca"), 8n]]],
        [sym("store"), sym("i64"), sym("argp"), 0n, [sym("if"), [sym("!="), sym("on"), 0n], 1n, 0n]],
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
                    "ioctlsocket",
                    0n,
                    [sym("call"), "rt_win_fd_to_handle", sym("fd")],
                    2147772030n,
                    [sym("ptr->i64"), sym("argp")]
                  ]
                ]
              ]
            ]
          ],
          [
            sym("if"),
            [sym("!="), sym("rc"), 0n],
            [sym("ret"), [sym("call"), "rt_win_wsa_neg_errno"]],
            [sym("ret"), 0n]
          ]
        ]
      ]
    ]
  ];
}

/** Provide clocks, RNG, process operations, and thread stack bounds. */
// local
function xaAirRtPalWinProcessAndThreads(): unknown {
  return [
    [
      sym("routine"),
      "rt_pal_clock_ns",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [
            sym("fp"),
            sym("ptr"),
            [sym("i64->ptr"), [sym("+"), [sym("sym-addr"), "rt_pal_futex_table"], 1032n]]
          ],
          [sym("freq"), sym("i64"), [sym("load"), sym("i64"), sym("fp"), 0n]]
        ],
        [
          sym("if"),
          [sym("=="), sym("freq"), 0n],
          [
            sym("let"),
            [[sym("fbuf"), sym("ptr"), [sym("alloca"), 8n]]],
            [sym("call-ext-raw-void"), "QueryPerformanceFrequency", 0n, [sym("ptr->i64"), sym("fbuf")]],
            [sym("set!"), sym("freq"), [sym("load"), sym("i64"), sym("fbuf"), 0n]],
            [sym("if"), [sym("<="), sym("freq"), 0n], [sym("set!"), sym("freq"), 10000000n]],
            [sym("store"), sym("i64"), sym("fp"), 0n, sym("freq")]
          ]
        ],
        [
          sym("let"),
          [[sym("cbuf"), sym("ptr"), [sym("alloca"), 8n]]],
          [sym("call-ext-raw-void"), "QueryPerformanceCounter", 0n, [sym("ptr->i64"), sym("cbuf")]],
          [
            sym("let*"),
            [
              [sym("cnt"), sym("i64"), [sym("load"), sym("i64"), sym("cbuf"), 0n]],
              [sym("sec"), sym("i64"), [sym("sdiv"), sym("cnt"), sym("freq")]],
              [sym("rem"), sym("i64"), [sym("srem"), sym("cnt"), sym("freq")]]
            ],
            [
              sym("ret"),
              [
                sym("+"),
                [sym("*"), sym("sec"), 1000000000n],
                [sym("sdiv"), [sym("*"), sym("rem"), 1000000000n], sym("freq")]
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
      [
        sym("if"),
        [sym("<="), sym("ns"), 0n],
        [sym("progn"), [sym("call-ext-raw-void"), "Sleep", 0n, 0n], [sym("ret"), 0n]]
      ],
      [
        sym("let"),
        [[sym("ms"), sym("i64"), [sym("sdiv"), sym("ns"), 1000000n]]],
        [sym("if"), [sym("=="), sym("ms"), 0n], [sym("set!"), sym("ms"), 1n]],
        [
          sym("while"),
          [sym(">"), sym("ms"), 0n],
          [
            sym("let"),
            [[sym("chunk"), sym("i64"), [sym("if"), [sym(">"), sym("ms"), 2147483647n], 2147483647n, sym("ms")]]],
            [sym("call-ext-raw-void"), "Sleep", 0n, sym("chunk")],
            [sym("set!"), sym("ms"), [sym("-"), sym("ms"), sym("chunk")]]
          ]
        ],
        [sym("ret"), 0n]
      ]
    ],
    [
      sym("routine"),
      "rt_pal_getrandom",
      [[sym("buf"), sym("i64")], [sym("n"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("if"), [sym("<"), sym("n"), 0n], [sym("ret"), -22n]],
      [
        sym("let"),
        [[sym("off"), sym("i64"), 0n]],
        [
          sym("while"),
          [sym("<"), sym("off"), sym("n")],
          [
            sym("let*"),
            [
              [sym("rem"), sym("i64"), [sym("-"), sym("n"), sym("off")]],
              [
                sym("chunk"),
                sym("i64"),
                [sym("if"), [sym(">"), sym("rem"), 2147483647n], 2147483647n, sym("rem")]
              ],
              [
                sym("st"),
                sym("i64"),
                [
                  sym("zext"),
                  sym("i64"),
                  [
                    sym("trunc"),
                    sym("i32"),
                    [
                      sym("call-ext-raw"),
                      "BCryptGenRandom",
                      0n,
                      0n,
                      [sym("+"), sym("buf"), sym("off")],
                      sym("chunk"),
                      2n
                    ]
                  ]
                ]
              ]
            ],
            [sym("if"), [sym("!="), sym("st"), 0n], [sym("ret"), -5n]],
            [sym("set!"), sym("off"), [sym("+"), sym("off"), sym("chunk")]]
          ]
        ],
        [sym("ret"), sym("n")]
      ]
    ],
    [
      sym("routine"),
      "rt_pal_exit",
      [[sym("code"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [sym("call-ext-raw-void"), "ExitProcess", 0n, sym("code")],
      [sym("ret")]
    ],
    [
      sym("routine"),
      "rt_pal_tid",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("ret"),
        [
          sym("zext"),
          sym("i64"),
          [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "GetCurrentThreadId", 0n]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_pal_sched_yield",
      null,
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [sym("call-ext-raw-void"), "SwitchToThread", 0n],
      [sym("ret")]
    ],
    [
      sym("routine"),
      "rt_pal_stack_limit",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("lo"), sym("ptr"), [sym("alloca"), 8n]], [sym("hi"), sym("ptr"), [sym("alloca"), 8n]]],
        [sym("store"), sym("i64"), sym("lo"), 0n, 0n],
        [
          sym("call-ext-raw-void"),
          "GetCurrentThreadStackLimits",
          0n,
          [sym("ptr->i64"), sym("lo")],
          [sym("ptr->i64"), sym("hi")]
        ],
        [
          sym("let"),
          [[sym("v"), sym("i64"), [sym("load"), sym("i64"), sym("lo"), 0n]]],
          [sym("if"), [sym("=="), sym("v"), 0n], [sym("ret"), 0n], [sym("ret"), [sym("+"), sym("v"), 65536n]]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_pal_stack_limit_raw",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("let"),
        [[sym("lo"), sym("ptr"), [sym("alloca"), 8n]], [sym("hi"), sym("ptr"), [sym("alloca"), 8n]]],
        [sym("store"), sym("i64"), sym("lo"), 0n, 0n],
        [
          sym("call-ext-raw-void"),
          "GetCurrentThreadStackLimits",
          0n,
          [sym("ptr->i64"), sym("lo")],
          [sym("ptr->i64"), sym("hi")]
        ],
        [
          sym("let"),
          [[sym("v"), sym("i64"), [sym("load"), sym("i64"), sym("lo"), 0n]]],
          [sym("if"), [sym("=="), sym("v"), 0n], [sym("ret"), 0n], [sym("ret"), [sym("+"), sym("v"), 65536n]]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_pal_spawn_thread",
      [
        [sym("entry"), sym("i64")],
        [sym("arg"), sym("i64")],
        [sym("sbase"), sym("i64")],
        [sym("ssz"), sym("i64")],
        [sym("tc"), sym("i64")],
        [sym("counted"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("ret"), -38n]
    ],
    [
      sym("routine"),
      "rt_pal_thread_handle",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("ret"),
        [
          sym("zext"),
          sym("i64"),
          [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "GetCurrentThreadId", 0n]]
        ]
      ]
    ]
  ];
}

/** Provide Win32 futex waits and wakes using SRW locks and condition variables. */
// local
function xaAirRtPalWinFutex(): unknown {
  return [
    [
      sym("routine"),
      "rt_pal_futex_table_init",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [sym("ret"), 0n]
    ],
    [
      sym("routine"),
      "rt_pal_futex_table_destroy",
      null,
      sym("->"),
      null,
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [sym("ret")]
    ],
    [
      sym("routine"),
      "rt_pal_futex_wait",
      [[sym("addr"), sym("i64")], [sym("expected"), sym("i64")], [sym("timeout_ns"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("if"), [sym("<"), sym("timeout_ns"), -1n], [sym("ret"), -22n]],
      [
        sym("let*"),
        [
          [sym("tbl"), sym("i64"), [sym("sym-addr"), "rt_pal_futex_table"]],
          [
            sym("b"),
            sym("i64"),
            [sym("and"), [sym("xor"), [sym("shr"), sym("addr"), 3n], [sym("shr"), sym("addr"), 11n]], 63n]
          ],
          [sym("srw"), sym("i64"), [sym("+"), sym("tbl"), [sym("*"), sym("b"), 8n]]],
          [sym("cv"), sym("i64"), [sym("+"), [sym("+"), sym("tbl"), 512n], [sym("*"), sym("b"), 8n]]],
          [
            sym("wc"),
            sym("ptr"),
            [sym("i64->ptr"), [sym("+"), [sym("+"), sym("tbl"), 2048n], [sym("*"), sym("b"), 8n]]]
          ]
        ],
        [sym("call-ext-raw-void"), "AcquireSRWLockExclusive", 0n, sym("srw")],
        [
          sym("let"),
          [
            [
              sym("cur"),
              sym("i64"),
              [sym("zext"), sym("i64"), [sym("load-acq"), sym("i32"), [sym("i64->ptr"), sym("addr")], 0n]]
            ]
          ],
          [
            sym("if"),
            [sym("!="), sym("cur"), [sym("and"), sym("expected"), 4294967295n]],
            [
              sym("progn"),
              [sym("call-ext-raw-void"), "ReleaseSRWLockExclusive", 0n, sym("srw")],
              [sym("ret"), -11n]
            ]
          ]
        ],
        [
          sym("if"),
          [sym("=="), sym("timeout_ns"), 0n],
          [
            sym("progn"),
            [sym("call-ext-raw-void"), "ReleaseSRWLockExclusive", 0n, sym("srw")],
            [sym("ret"), -110n]
          ]
        ],
        [
          sym("let"),
          [[sym("tms"), sym("i64"), 4294967295n]],
          [
            sym("if"),
            [sym(">"), sym("timeout_ns"), 0n],
            [
              sym("if"),
              [sym(">"), sym("timeout_ns"), 4294967294000000n],
              [sym("set!"), sym("tms"), 4294967294n],
              [sym("set!"), sym("tms"), [sym("sdiv"), [sym("+"), sym("timeout_ns"), 999999n], 1000000n]]
            ]
          ],
          [sym("store"), sym("i64"), sym("wc"), 0n, [sym("+"), [sym("load"), sym("i64"), sym("wc"), 0n], 1n]],
          [
            sym("let"),
            [
              [
                sym("ok"),
                sym("i64"),
                [
                  sym("zext"),
                  sym("i64"),
                  [
                    sym("trunc"),
                    sym("i32"),
                    [sym("call-ext-raw"), "SleepConditionVariableSRW", 0n, sym("cv"), sym("srw"), sym("tms"), 0n]
                  ]
                ]
              ]
            ],
            [
              sym("if"),
              [sym("=="), sym("ok"), 0n],
              [
                sym("let"),
                [
                  [
                    sym("e"),
                    sym("i64"),
                    [sym("zext"), sym("i64"), [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "GetLastError", 0n]]]
                  ]
                ],
                [sym("store"), sym("i64"), sym("wc"), 0n, [sym("-"), [sym("load"), sym("i64"), sym("wc"), 0n], 1n]],
                [sym("call-ext-raw-void"), "ReleaseSRWLockExclusive", 0n, sym("srw")],
                [sym("if"), [sym("=="), sym("e"), 1460n], [sym("ret"), -110n]],
                [sym("ret"), [sym("-"), 0n, [sym("call"), "rt_pal_map_os_errno", sym("e")]]]
              ]
            ],
            [sym("store"), sym("i64"), sym("wc"), 0n, [sym("-"), [sym("load"), sym("i64"), sym("wc"), 0n], 1n]],
            [sym("call-ext-raw-void"), "ReleaseSRWLockExclusive", 0n, sym("srw")],
            [sym("ret"), 0n]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_pal_futex_wake",
      [[sym("addr"), sym("i64")], [sym("count"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("if"), [sym("<="), sym("count"), 0n], [sym("ret"), 0n]],
      [
        sym("let*"),
        [
          [sym("tbl"), sym("i64"), [sym("sym-addr"), "rt_pal_futex_table"]],
          [
            sym("b"),
            sym("i64"),
            [sym("and"), [sym("xor"), [sym("shr"), sym("addr"), 3n], [sym("shr"), sym("addr"), 11n]], 63n]
          ],
          [sym("srw"), sym("i64"), [sym("+"), sym("tbl"), [sym("*"), sym("b"), 8n]]],
          [sym("cv"), sym("i64"), [sym("+"), [sym("+"), sym("tbl"), 512n], [sym("*"), sym("b"), 8n]]],
          [
            sym("wc"),
            sym("ptr"),
            [sym("i64->ptr"), [sym("+"), [sym("+"), sym("tbl"), 2048n], [sym("*"), sym("b"), 8n]]]
          ]
        ],
        [sym("call-ext-raw-void"), "AcquireSRWLockExclusive", 0n, sym("srw")],
        [
          sym("let"),
          [[sym("w"), sym("i64"), [sym("load"), sym("i64"), sym("wc"), 0n]]],
          [
            sym("if"),
            [sym(">"), sym("w"), 0n],
            [sym("call-ext-raw-void"), "WakeAllConditionVariable", 0n, sym("cv")]
          ],
          [sym("call-ext-raw-void"), "ReleaseSRWLockExclusive", 0n, sym("srw")],
          [sym("if"), [sym("<"), sym("w"), sym("count")], [sym("ret"), sym("w")], [sym("ret"), sym("count")]]
        ]
      ]
    ]
  ];
}

/** Initialize Winsock and translate PAL socket handles, addresses, and flags. */
// local
function xaAirRtPalWinSocketHelpers(): unknown {
  return [
    [
      sym("routine"),
      "rt_win_wsa_ensure",
      null,
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("tbl"), sym("i64"), [sym("sym-addr"), "rt_pal_futex_table"]],
          [sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("tbl"), 1040n]]]
        ],
        [
          sym("if"),
          [sym("=="), [sym("load-acq"), sym("i64"), sym("sp"), 0n], 0n],
          [
            sym("let*"),
            [
              [sym("wsa"), sym("ptr"), [sym("alloca"), 408n]],
              [
                sym("rc"),
                sym("i64"),
                [
                  sym("sext"),
                  sym("i64"),
                  [
                    sym("trunc"),
                    sym("i32"),
                    [sym("call-ext-raw"), "WSAStartup", 0n, 514n, [sym("ptr->i64"), sym("wsa")]]
                  ]
                ]
              ]
            ],
            [sym("if"), [sym("=="), sym("rc"), 0n], [sym("store-rel"), sym("i64"), sym("sp"), 0n, 1n]]
          ]
        ]
      ],
      [sym("ret")]
    ],
    [
      sym("routine"),
      "rt_win_wsa_neg_errno",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [
            sym("e"),
            sym("i64"),
            [sym("zext"), sym("i64"), [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "WSAGetLastError", 0n]]]
          ]
        ],
        [sym("ret"), [sym("-"), 0n, [sym("call"), "rt_pal_map_os_errno", sym("e")]]]
      ]
    ],
    [
      sym("routine"),
      "rt_win_sock_of",
      [[sym("fd"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [sym("if"), [sym("!="), [sym("call"), "rt_win_fd_kind", sym("fd")], 2n], [sym("ret"), -1n]],
      [sym("ret"), [sym("call"), "rt_win_fd_to_handle", sym("fd")]]
    ],
    [
      sym("routine"),
      "rt_win_sa_in",
      [[sym("addr"), sym("i64")], [sym("len"), sym("i64")], [sym("tmp"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("if"),
        [sym("or"), [sym("=="), sym("addr"), 0n], [sym("<"), sym("len"), 2n], [sym(">"), sym("len"), 128n]],
        [sym("ret"), sym("addr")]
      ],
      [sym("memcpy"), [sym("i64->ptr"), sym("tmp")], [sym("i64->ptr"), sym("addr")], sym("len")],
      [
        sym("if"),
        [
          sym("=="),
          [sym("zext"), sym("i64"), [sym("load"), sym("i16"), [sym("i64->ptr"), sym("tmp")], 0n]],
          10n
        ],
        [sym("store"), sym("i16"), [sym("i64->ptr"), sym("tmp")], 0n, [sym("trunc"), sym("i16"), 23n]]
      ],
      [sym("ret"), sym("tmp")]
    ],
    [
      sym("routine"),
      "rt_win_sa_out",
      [[sym("addr"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("if"),
        [sym("!="), sym("addr"), 0n],
        [
          sym("if"),
          [
            sym("=="),
            [sym("zext"), sym("i64"), [sym("load"), sym("i16"), [sym("i64->ptr"), sym("addr")], 0n]],
            23n
          ],
          [sym("store"), sym("i16"), [sym("i64->ptr"), sym("addr")], 0n, [sym("trunc"), sym("i16"), 10n]]
        ]
      ],
      [sym("ret")]
    ],
    [
      sym("routine"),
      "rt_win_msg_flags",
      [[sym("fl"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("let"),
        [[sym("w"), sym("i64"), [sym("and"), sym("fl"), 3n]]],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("fl"), 256n], 0n],
          [sym("set!"), sym("w"), [sym("or"), sym("w"), 8n]]
        ],
        [sym("ret"), sym("w")]
      ]
    ],
    [
      sym("routine"),
      "rt_win_sock_ready",
      [[sym("s"), sym("i64")], [sym("want"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("p"), sym("ptr"), [sym("alloca"), 16n]]],
        [sym("store"), sym("i64"), sym("p"), 0n, sym("s")],
        [sym("store"), sym("i16"), sym("p"), 8n, [sym("trunc"), sym("i16"), sym("want")]],
        [sym("store"), sym("i16"), sym("p"), 10n, [sym("trunc"), sym("i16"), 0n]],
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
                  [sym("call-ext-raw"), "WSAPoll", 0n, [sym("ptr->i64"), sym("p")], 1n, 0n]
                ]
              ]
            ]
          ],
          [sym("if"), [sym(">"), sym("rc"), 0n], [sym("ret"), 1n], [sym("ret"), 0n]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_win_sock_flags",
      [[sym("s"), sym("i64")], [sym("fl"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [sym("!="), [sym("and"), sym("fl"), 2048n], 0n],
        [
          sym("let"),
          [[sym("argp"), sym("ptr"), [sym("alloca"), 8n]]],
          [sym("store"), sym("i64"), sym("argp"), 0n, 1n],
          [sym("call-ext-raw-void"), "ioctlsocket", 0n, sym("s"), 2147772030n, [sym("ptr->i64"), sym("argp")]]
        ]
      ],
      [sym("ret")]
    ]
  ];
}

/** Provide Winsock connection setup and datagram I/O. */
// local
function xaAirRtPalWinSocketIo(): unknown {
  return [
    [
      sym("routine"),
      "rt_pal_socket",
      [[sym("domain"), sym("i64")], [sym("stype"), sym("i64")], [sym("proto"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("call-void"), "rt_win_wsa_ensure"],
      [
        sym("let*"),
        [
          [sym("wd"), sym("i64"), [sym("if"), [sym("=="), sym("domain"), 10n], 23n, sym("domain")]],
          [
            sym("s"),
            sym("i64"),
            [sym("call-ext-raw"), "socket", 0n, sym("wd"), [sym("and"), sym("stype"), 15n], sym("proto")]
          ]
        ],
        [sym("if"), [sym("=="), sym("s"), -1n], [sym("ret"), [sym("call"), "rt_win_wsa_neg_errno"]]],
        [sym("call-void"), "rt_win_sock_flags", sym("s"), sym("stype")],
        [
          sym("let"),
          [[sym("fd"), sym("i64"), [sym("call"), "rt_win_fd_alloc", sym("s"), 2n]]],
          [sym("if"), [sym("<"), sym("fd"), 0n], [sym("call-ext-raw-void"), "closesocket", 0n, sym("s")]],
          [sym("ret"), sym("fd")]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_pal_bind",
      [[sym("fd"), sym("i64")], [sym("addr"), sym("i64")], [sym("addrlen"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("s"), sym("i64"), [sym("call"), "rt_win_sock_of", sym("fd")]],
          [sym("tmp"), sym("ptr"), [sym("alloca"), 128n]]
        ],
        [sym("if"), [sym("=="), sym("s"), -1n], [sym("ret"), -88n]],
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
                    "bind",
                    0n,
                    sym("s"),
                    [sym("call"), "rt_win_sa_in", sym("addr"), sym("addrlen"), [sym("ptr->i64"), sym("tmp")]],
                    sym("addrlen")
                  ]
                ]
              ]
            ]
          ],
          [
            sym("if"),
            [sym("<"), sym("rc"), 0n],
            [sym("ret"), [sym("call"), "rt_win_wsa_neg_errno"]],
            [sym("ret"), 0n]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_pal_listen",
      [[sym("fd"), sym("i64")], [sym("backlog"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("s"), sym("i64"), [sym("call"), "rt_win_sock_of", sym("fd")]]],
        [sym("if"), [sym("=="), sym("s"), -1n], [sym("ret"), -88n]],
        [
          sym("let"),
          [
            [
              sym("rc"),
              sym("i64"),
              [
                sym("sext"),
                sym("i64"),
                [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "listen", 0n, sym("s"), sym("backlog")]]
              ]
            ]
          ],
          [
            sym("if"),
            [sym("<"), sym("rc"), 0n],
            [sym("ret"), [sym("call"), "rt_win_wsa_neg_errno"]],
            [sym("ret"), 0n]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_pal_accept",
      [
        [sym("fd"), sym("i64")],
        [sym("addr"), sym("i64")],
        [sym("addrlen_ptr"), sym("i64")],
        [sym("flags"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("ls"), sym("i64"), [sym("call"), "rt_win_sock_of", sym("fd")]]],
        [sym("if"), [sym("=="), sym("ls"), -1n], [sym("ret"), -88n]],
        [
          sym("let"),
          [
            [
              sym("s"),
              sym("i64"),
              [sym("call-ext-raw"), "accept", 0n, sym("ls"), sym("addr"), sym("addrlen_ptr")]
            ]
          ],
          [sym("if"), [sym("=="), sym("s"), -1n], [sym("ret"), [sym("call"), "rt_win_wsa_neg_errno"]]],
          [sym("call-void"), "rt_win_sa_out", sym("addr")],
          [sym("call-void"), "rt_win_sock_flags", sym("s"), sym("flags")],
          [
            sym("let"),
            [[sym("nfd"), sym("i64"), [sym("call"), "rt_win_fd_alloc", sym("s"), 2n]]],
            [sym("if"), [sym("<"), sym("nfd"), 0n], [sym("call-ext-raw-void"), "closesocket", 0n, sym("s")]],
            [sym("ret"), sym("nfd")]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_pal_connect",
      [[sym("fd"), sym("i64")], [sym("addr"), sym("i64")], [sym("addrlen"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("s"), sym("i64"), [sym("call"), "rt_win_sock_of", sym("fd")]],
          [sym("tmp"), sym("ptr"), [sym("alloca"), 128n]]
        ],
        [sym("if"), [sym("=="), sym("s"), -1n], [sym("ret"), -88n]],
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
                    "connect",
                    0n,
                    sym("s"),
                    [sym("call"), "rt_win_sa_in", sym("addr"), sym("addrlen"), [sym("ptr->i64"), sym("tmp")]],
                    sym("addrlen")
                  ]
                ]
              ]
            ]
          ],
          [
            sym("if"),
            [sym("<"), sym("rc"), 0n],
            [sym("ret"), [sym("call"), "rt_win_wsa_neg_errno"]],
            [sym("ret"), 0n]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_pal_sendto",
      [
        [sym("fd"), sym("i64")],
        [sym("buf"), sym("i64")],
        [sym("n"), sym("i64")],
        [sym("flags"), sym("i64")],
        [sym("addr"), sym("i64")],
        [sym("addrlen"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("if"), [sym("<"), sym("n"), 0n], [sym("ret"), -22n]],
      [
        sym("let"),
        [
          [sym("s"), sym("i64"), [sym("call"), "rt_win_sock_of", sym("fd")]],
          [sym("tmp"), sym("ptr"), [sym("alloca"), 128n]],
          [sym("cnt"), sym("i64"), sym("n")]
        ],
        [sym("if"), [sym("=="), sym("s"), -1n], [sym("ret"), -88n]],
        [sym("if"), [sym(">"), sym("cnt"), 2147483647n], [sym("set!"), sym("cnt"), 2147483647n]],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("flags"), 64n], 0n],
          [sym("if"), [sym("=="), [sym("call"), "rt_win_sock_ready", sym("s"), 16n], 0n], [sym("ret"), -11n]]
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
                  [
                    sym("call-ext-raw"),
                    "sendto",
                    0n,
                    sym("s"),
                    sym("buf"),
                    sym("cnt"),
                    [sym("call"), "rt_win_msg_flags", sym("flags")],
                    [sym("call"), "rt_win_sa_in", sym("addr"), sym("addrlen"), [sym("ptr->i64"), sym("tmp")]],
                    sym("addrlen")
                  ]
                ]
              ]
            ]
          ],
          [
            sym("if"),
            [sym("<"), sym("rc"), 0n],
            [sym("ret"), [sym("call"), "rt_win_wsa_neg_errno"]],
            [sym("ret"), sym("rc")]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_pal_recvfrom",
      [
        [sym("fd"), sym("i64")],
        [sym("buf"), sym("i64")],
        [sym("n"), sym("i64")],
        [sym("flags"), sym("i64")],
        [sym("addr"), sym("i64")],
        [sym("addrlen_ptr"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("if"), [sym("<"), sym("n"), 0n], [sym("ret"), -22n]],
      [
        sym("let"),
        [
          [sym("s"), sym("i64"), [sym("call"), "rt_win_sock_of", sym("fd")]],
          [sym("cnt"), sym("i64"), sym("n")]
        ],
        [sym("if"), [sym("=="), sym("s"), -1n], [sym("ret"), -88n]],
        [sym("if"), [sym(">"), sym("cnt"), 2147483647n], [sym("set!"), sym("cnt"), 2147483647n]],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("flags"), 64n], 0n],
          [sym("if"), [sym("=="), [sym("call"), "rt_win_sock_ready", sym("s"), 256n], 0n], [sym("ret"), -11n]]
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
                  [
                    sym("call-ext-raw"),
                    "recvfrom",
                    0n,
                    sym("s"),
                    sym("buf"),
                    sym("cnt"),
                    [sym("call"), "rt_win_msg_flags", sym("flags")],
                    sym("addr"),
                    sym("addrlen_ptr")
                  ]
                ]
              ]
            ]
          ],
          [sym("if"), [sym("<"), sym("rc"), 0n], [sym("ret"), [sym("call"), "rt_win_wsa_neg_errno"]]],
          [sym("call-void"), "rt_win_sa_out", sym("addr")],
          [sym("ret"), sym("rc")]
        ]
      ]
    ]
  ];
}

/** Translate socket options and provide option access and shutdown. */
// local
function xaAirRtPalWinSocketOptions(): unknown {
  return [
    [
      sym("routine"),
      "rt_win_sol_opt",
      [[sym("opt"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [sym("if"), [sym("=="), sym("opt"), 2n], [sym("ret"), 4n]],
      [sym("if"), [sym("=="), sym("opt"), 3n], [sym("ret"), 4104n]],
      [sym("if"), [sym("=="), sym("opt"), 4n], [sym("ret"), 4103n]],
      [sym("if"), [sym("=="), sym("opt"), 6n], [sym("ret"), 32n]],
      [sym("if"), [sym("=="), sym("opt"), 7n], [sym("ret"), 4097n]],
      [sym("if"), [sym("=="), sym("opt"), 8n], [sym("ret"), 4098n]],
      [sym("if"), [sym("=="), sym("opt"), 9n], [sym("ret"), 8n]],
      [sym("if"), [sym("=="), sym("opt"), 13n], [sym("ret"), 128n]],
      [sym("if"), [sym("=="), sym("opt"), 20n], [sym("ret"), 4102n]],
      [sym("if"), [sym("=="), sym("opt"), 21n], [sym("ret"), 4101n]],
      [sym("ret"), -1n]
    ],
    [
      sym("routine"),
      "rt_pal_setsockopt",
      [
        [sym("fd"), sym("i64")],
        [sym("level"), sym("i64")],
        [sym("optname"), sym("i64")],
        [sym("optval"), sym("i64")],
        [sym("optlen"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("s"), sym("i64"), [sym("call"), "rt_win_sock_of", sym("fd")]],
          [sym("wl"), sym("i64"), sym("level")],
          [sym("wo"), sym("i64"), sym("optname")],
          [sym("vp"), sym("i64"), sym("optval")],
          [sym("vl"), sym("i64"), sym("optlen")],
          [sym("tmp"), sym("ptr"), [sym("alloca"), 16n]]
        ],
        [sym("if"), [sym("=="), sym("s"), -1n], [sym("ret"), -88n]],
        [
          sym("if"),
          [sym("=="), sym("level"), 1n],
          [
            sym("progn"),
            [sym("set!"), sym("wl"), 65535n],
            [sym("set!"), sym("wo"), [sym("call"), "rt_win_sol_opt", sym("optname")]],
            [sym("if"), [sym("<"), sym("wo"), 0n], [sym("ret"), -92n]],
            [
              sym("if"),
              [
                sym("and"),
                [sym("or"), [sym("=="), sym("optname"), 20n], [sym("=="), sym("optname"), 21n]],
                [sym(">="), sym("optlen"), 16n]
              ],
              [
                sym("let*"),
                [
                  [sym("tv"), sym("ptr"), [sym("i64->ptr"), sym("optval")]],
                  [
                    sym("ms"),
                    sym("i64"),
                    [
                      sym("+"),
                      [sym("*"), [sym("load"), sym("i64"), sym("tv"), 0n], 1000n],
                      [sym("sdiv"), [sym("load"), sym("i64"), sym("tv"), 8n], 1000n]
                    ]
                  ]
                ],
                [
                  sym("if"),
                  [sym("and"), [sym("=="), sym("ms"), 0n], [sym(">"), [sym("load"), sym("i64"), sym("tv"), 8n], 0n]],
                  [sym("set!"), sym("ms"), 1n]
                ],
                [sym("store"), sym("i32"), sym("tmp"), 0n, [sym("trunc"), sym("i32"), sym("ms")]],
                [sym("set!"), sym("vp"), [sym("ptr->i64"), sym("tmp")]],
                [sym("set!"), sym("vl"), 4n]
              ]
            ],
            [
              sym("if"),
              [sym("and"), [sym("=="), sym("optname"), 13n], [sym(">="), sym("optlen"), 8n]],
              [
                sym("let"),
                [[sym("lp"), sym("ptr"), [sym("i64->ptr"), sym("optval")]]],
                [
                  sym("store"),
                  sym("i16"),
                  sym("tmp"),
                  0n,
                  [sym("trunc"), sym("i16"), [sym("load"), sym("i32"), sym("lp"), 0n]]
                ],
                [
                  sym("store"),
                  sym("i16"),
                  sym("tmp"),
                  2n,
                  [sym("trunc"), sym("i16"), [sym("load"), sym("i32"), sym("lp"), 4n]]
                ],
                [sym("set!"), sym("vp"), [sym("ptr->i64"), sym("tmp")]],
                [sym("set!"), sym("vl"), 4n]
              ]
            ]
          ]
        ],
        [
          sym("if"),
          [sym("and"), [sym("=="), sym("level"), 41n], [sym("=="), sym("optname"), 26n]],
          [sym("set!"), sym("wo"), 27n]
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
                  [sym("call-ext-raw"), "setsockopt", 0n, sym("s"), sym("wl"), sym("wo"), sym("vp"), sym("vl")]
                ]
              ]
            ]
          ],
          [
            sym("if"),
            [sym("<"), sym("rc"), 0n],
            [sym("ret"), [sym("call"), "rt_win_wsa_neg_errno"]],
            [sym("ret"), 0n]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_pal_getsockopt",
      [
        [sym("fd"), sym("i64")],
        [sym("level"), sym("i64")],
        [sym("optname"), sym("i64")],
        [sym("optval"), sym("i64")],
        [sym("optlen_ptr"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("s"), sym("i64"), [sym("call"), "rt_win_sock_of", sym("fd")]],
          [sym("wl"), sym("i64"), sym("level")],
          [sym("wo"), sym("i64"), sym("optname")]
        ],
        [sym("if"), [sym("=="), sym("s"), -1n], [sym("ret"), -88n]],
        [
          sym("if"),
          [sym("=="), sym("level"), 1n],
          [
            sym("progn"),
            [sym("set!"), sym("wl"), 65535n],
            [sym("set!"), sym("wo"), [sym("call"), "rt_win_sol_opt", sym("optname")]],
            [sym("if"), [sym("<"), sym("wo"), 0n], [sym("ret"), -92n]]
          ]
        ],
        [
          sym("if"),
          [sym("and"), [sym("=="), sym("level"), 41n], [sym("=="), sym("optname"), 26n]],
          [sym("set!"), sym("wo"), 27n]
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
                  [
                    sym("call-ext-raw"),
                    "getsockopt",
                    0n,
                    sym("s"),
                    sym("wl"),
                    sym("wo"),
                    sym("optval"),
                    sym("optlen_ptr")
                  ]
                ]
              ]
            ]
          ],
          [sym("if"), [sym("<"), sym("rc"), 0n], [sym("ret"), [sym("call"), "rt_win_wsa_neg_errno"]]],
          [
            sym("if"),
            [sym("and"), [sym("=="), sym("level"), 1n], [sym("=="), sym("optname"), 4n]],
            [
              sym("let"),
              [
                [
                  sym("ev"),
                  sym("i64"),
                  [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("optval")], 0n]]
                ]
              ],
              [
                sym("store"),
                sym("i32"),
                [sym("i64->ptr"), sym("optval")],
                0n,
                [sym("trunc"), sym("i32"), [sym("call"), "rt_pal_map_os_errno", sym("ev")]]
              ]
            ]
          ],
          [sym("ret"), 0n]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_pal_getsockname",
      [[sym("fd"), sym("i64")], [sym("addr"), sym("i64")], [sym("addrlen_ptr"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("s"), sym("i64"), [sym("call"), "rt_win_sock_of", sym("fd")]]],
        [sym("if"), [sym("=="), sym("s"), -1n], [sym("ret"), -88n]],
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
                  [sym("call-ext-raw"), "getsockname", 0n, sym("s"), sym("addr"), sym("addrlen_ptr")]
                ]
              ]
            ]
          ],
          [sym("if"), [sym("<"), sym("rc"), 0n], [sym("ret"), [sym("call"), "rt_win_wsa_neg_errno"]]],
          [sym("call-void"), "rt_win_sa_out", sym("addr")],
          [sym("ret"), 0n]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_pal_getpeername",
      [[sym("fd"), sym("i64")], [sym("addr"), sym("i64")], [sym("addrlen_ptr"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("s"), sym("i64"), [sym("call"), "rt_win_sock_of", sym("fd")]]],
        [sym("if"), [sym("=="), sym("s"), -1n], [sym("ret"), -88n]],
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
                  [sym("call-ext-raw"), "getpeername", 0n, sym("s"), sym("addr"), sym("addrlen_ptr")]
                ]
              ]
            ]
          ],
          [sym("if"), [sym("<"), sym("rc"), 0n], [sym("ret"), [sym("call"), "rt_win_wsa_neg_errno"]]],
          [sym("call-void"), "rt_win_sa_out", sym("addr")],
          [sym("ret"), 0n]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_pal_shutdown",
      [[sym("fd"), sym("i64")], [sym("how"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("s"), sym("i64"), [sym("call"), "rt_win_sock_of", sym("fd")]]],
        [sym("if"), [sym("=="), sym("s"), -1n], [sym("ret"), -88n]],
        [
          sym("let"),
          [
            [
              sym("rc"),
              sym("i64"),
              [
                sym("sext"),
                sym("i64"),
                [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "shutdown", 0n, sym("s"), sym("how")]]
              ]
            ]
          ],
          [
            sym("if"),
            [sym("<"), sym("rc"), 0n],
            [sym("ret"), [sym("call"), "rt_win_wsa_neg_errno"]],
            [sym("ret"), 0n]
          ]
        ]
      ]
    ]
  ];
}

/** Translate poll event masks and poll Win32 sockets. */
// local
function xaAirRtPalWinPoll(): unknown {
  return [
    [
      sym("routine"),
      "rt_win_poll_rev",
      [[sym("w"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("let"),
        [[sym("r"), sym("i64"), 0n]],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("w"), 768n], 0n],
          [sym("set!"), sym("r"), [sym("or"), sym("r"), 1n]]
        ],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("w"), 1024n], 0n],
          [sym("set!"), sym("r"), [sym("or"), sym("r"), 2n]]
        ],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("w"), 48n], 0n],
          [sym("set!"), sym("r"), [sym("or"), sym("r"), 4n]]
        ],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("w"), 1n], 0n],
          [sym("set!"), sym("r"), [sym("or"), sym("r"), 8n]]
        ],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("w"), 2n], 0n],
          [sym("set!"), sym("r"), [sym("or"), sym("r"), 16n]]
        ],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("w"), 4n], 0n],
          [sym("set!"), sym("r"), [sym("or"), sym("r"), 32n]]
        ],
        [sym("ret"), sym("r")]
      ]
    ],
    [
      sym("routine"),
      "rt_pal_poll",
      [[sym("fds"), sym("i64")], [sym("nfds"), sym("i64")], [sym("timeout_ms"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [sym("or"), [sym("<"), sym("nfds"), 0n], [sym(">"), sym("nfds"), 64n]],
        [sym("ret"), -22n]
      ],
      [
        sym("let"),
        [
          [sym("wp"), sym("ptr"), [sym("alloca"), 1024n]],
          [sym("i"), sym("i64"), 0n],
          [sym("nsock"), sym("i64"), 0n],
          [sym("nready"), sym("i64"), 0n]
        ],
        [
          sym("while"),
          [sym("<"), sym("i"), sym("nfds")],
          [
            sym("let*"),
            [
              [sym("lp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("fds"), [sym("*"), sym("i"), 8n]]]],
              [sym("fd"), sym("i64"), [sym("sext"), sym("i64"), [sym("load"), sym("i32"), sym("lp"), 0n]]],
              [sym("ev"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i16"), sym("lp"), 4n]]],
              [
                sym("wq"),
                sym("ptr"),
                [sym("i64->ptr"), [sym("+"), [sym("ptr->i64"), sym("wp")], [sym("*"), sym("i"), 16n]]]
              ]
            ],
            [sym("store"), sym("i16"), sym("lp"), 6n, [sym("trunc"), sym("i16"), 0n]],
            [sym("store"), sym("i64"), sym("wq"), 0n, -1n],
            [sym("store"), sym("i16"), sym("wq"), 8n, [sym("trunc"), sym("i16"), 0n]],
            [sym("store"), sym("i16"), sym("wq"), 10n, [sym("trunc"), sym("i16"), 0n]],
            [
              sym("if"),
              [sym(">="), sym("fd"), 0n],
              [
                sym("let"),
                [[sym("k"), sym("i64"), [sym("call"), "rt_win_fd_kind", sym("fd")]]],
                [
                  sym("if"),
                  [sym("=="), sym("k"), 2n],
                  [
                    sym("let"),
                    [[sym("wev"), sym("i64"), 0n]],
                    [
                      sym("if"),
                      [sym("!="), [sym("and"), sym("ev"), 1n], 0n],
                      [sym("set!"), sym("wev"), [sym("or"), sym("wev"), 256n]]
                    ],
                    [
                      sym("if"),
                      [sym("!="), [sym("and"), sym("ev"), 4n], 0n],
                      [sym("set!"), sym("wev"), [sym("or"), sym("wev"), 16n]]
                    ],
                    [sym("store"), sym("i64"), sym("wq"), 0n, [sym("call"), "rt_win_fd_to_handle", sym("fd")]],
                    [sym("store"), sym("i16"), sym("wq"), 8n, [sym("trunc"), sym("i16"), sym("wev")]],
                    [sym("set!"), sym("nsock"), [sym("+"), sym("nsock"), 1n]]
                  ],
                  [
                    sym("if"),
                    [sym("=="), sym("k"), 0n],
                    [
                      sym("progn"),
                      [sym("store"), sym("i16"), sym("lp"), 6n, [sym("trunc"), sym("i16"), 32n]],
                      [sym("set!"), sym("nready"), [sym("+"), sym("nready"), 1n]]
                    ],
                    [
                      sym("let"),
                      [[sym("rv"), sym("i64"), [sym("and"), sym("ev"), 5n]]],
                      [
                        sym("if"),
                        [sym("!="), sym("rv"), 0n],
                        [
                          sym("progn"),
                          [sym("store"), sym("i16"), sym("lp"), 6n, [sym("trunc"), sym("i16"), sym("rv")]],
                          [sym("set!"), sym("nready"), [sym("+"), sym("nready"), 1n]]
                        ]
                      ]
                    ]
                  ]
                ]
              ]
            ]
          ],
          [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
        ],
        [
          sym("if"),
          [sym("=="), sym("nsock"), 0n],
          [
            sym("progn"),
            [
              sym("if"),
              [sym("=="), sym("nready"), 0n],
              [
                sym("if"),
                [sym(">"), sym("timeout_ms"), 0n],
                [sym("call-ext-raw-void"), "Sleep", 0n, sym("timeout_ms")],
                [sym("if"), [sym("<"), sym("timeout_ms"), 0n], [sym("call-ext-raw-void"), "Sleep", 0n, 4294967295n]]
              ]
            ],
            [sym("ret"), sym("nready")]
          ]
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
                  [
                    sym("call-ext-raw"),
                    "WSAPoll",
                    0n,
                    [sym("ptr->i64"), sym("wp")],
                    sym("nfds"),
                    [sym("if"), [sym(">"), sym("nready"), 0n], 0n, sym("timeout_ms")]
                  ]
                ]
              ]
            ]
          ],
          [sym("if"), [sym("<"), sym("rc"), 0n], [sym("ret"), [sym("call"), "rt_win_wsa_neg_errno"]]],
          [sym("set!"), sym("i"), 0n],
          [
            sym("while"),
            [sym("<"), sym("i"), sym("nfds")],
            [
              sym("let"),
              [
                [
                  sym("wq"),
                  sym("ptr"),
                  [sym("i64->ptr"), [sym("+"), [sym("ptr->i64"), sym("wp")], [sym("*"), sym("i"), 16n]]]
                ]
              ],
              [
                sym("if"),
                [sym("!="), [sym("load"), sym("i64"), sym("wq"), 0n], -1n],
                [
                  sym("let"),
                  [
                    [
                      sym("lr"),
                      sym("i64"),
                      [
                        sym("call"),
                        "rt_win_poll_rev",
                        [sym("zext"), sym("i64"), [sym("load"), sym("i16"), sym("wq"), 10n]]
                      ]
                    ]
                  ],
                  [
                    sym("if"),
                    [sym("!="), sym("lr"), 0n],
                    [
                      sym("progn"),
                      [
                        sym("store"),
                        sym("i16"),
                        [sym("i64->ptr"), [sym("+"), sym("fds"), [sym("*"), sym("i"), 8n]]],
                        6n,
                        [sym("trunc"), sym("i16"), sym("lr")]
                      ],
                      [sym("set!"), sym("nready"), [sym("+"), sym("nready"), 1n]]
                    ]
                  ]
                ]
              ]
            ],
            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
          ],
          [sym("ret"), sym("nready")]
        ]
      ]
    ]
  ];
}

/** Bridge the legacy Linux syscall surface or report unsupported calls. */
// local
function xaAirRtPalWinCompat(): unknown {
  return [
    [
      sym("routine"),
      "rt_pal_sys_mmap",
      [
        [sym("addr"), sym("i64")],
        [sym("sz"), sym("i64")],
        [sym("prot"), sym("i64")],
        [sym("flags"), sym("i64")],
        [sym("fd"), sym("i64")],
        [sym("off"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [sym("!="), [sym("and"), sym("flags"), 32n], 0n],
        [sym("ret"), [sym("call"), "rt_pal_mmap_anon", sym("sz")]]
      ],
      [sym("ret"), -38n]
    ],
    [
      sym("routine"),
      "rt_pal_sys_openat",
      [
        [sym("dirfd"), sym("i64")],
        [sym("path"), sym("i64")],
        [sym("lfl"), sym("i64")],
        [sym("mode"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("pf"), sym("i64"), [sym("and"), sym("lfl"), 3n]]],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("lfl"), 64n], 0n],
          [sym("set!"), sym("pf"), [sym("or"), sym("pf"), 4n]]
        ],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("lfl"), 512n], 0n],
          [sym("set!"), sym("pf"), [sym("or"), sym("pf"), 8n]]
        ],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("lfl"), 1024n], 0n],
          [sym("set!"), sym("pf"), [sym("or"), sym("pf"), 16n]]
        ],
        [sym("ret"), [sym("call"), "rt_pal_open", sym("path"), sym("pf"), sym("mode")]]
      ]
    ],
    [
      sym("routine"),
      "rt_pal_sys_getrandom",
      [[sym("buf"), sym("i64")], [sym("n"), sym("i64")], [sym("flags"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("ret"), [sym("call"), "rt_pal_getrandom", sym("buf"), sym("n")]]
    ],
    [
      sym("routine"),
      "rt_win_ft_sum_ns",
      [[sym("kp"), sym("i64")], [sym("up"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("ret"),
        [
          sym("*"),
          [
            sym("+"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("kp")], 0n],
            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("up")], 0n]
          ],
          100n
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_pal_sys_clock_gettime",
      [[sym("clk"), sym("i64")], [sym("ts_i"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("ns"), sym("i64"), 0n], [sym("fb"), sym("ptr"), [sym("alloca"), 32n]]],
        [
          sym("if"),
          [sym("or"), [sym("=="), sym("clk"), 0n], [sym("=="), sym("clk"), 5n]],
          [
            sym("progn"),
            [sym("call-ext-raw-void"), "GetSystemTimePreciseAsFileTime", 0n, [sym("ptr->i64"), sym("fb")]],
            [
              sym("set!"),
              sym("ns"),
              [sym("*"), [sym("-"), [sym("load"), sym("i64"), sym("fb"), 0n], 116444736000000000n], 100n]
            ]
          ],
          [
            sym("if"),
            [
              sym("or"),
              [sym("=="), sym("clk"), 1n],
              [sym("=="), sym("clk"), 4n],
              [sym("=="), sym("clk"), 6n],
              [sym("=="), sym("clk"), 7n]
            ],
            [sym("set!"), sym("ns"), [sym("call"), "rt_pal_clock_ns"]],
            [
              sym("if"),
              [sym("or"), [sym("=="), sym("clk"), 2n], [sym("=="), sym("clk"), 3n]],
              [
                sym("let*"),
                [
                  [sym("hp"), sym("i64"), [sym("if"), [sym("=="), sym("clk"), 2n], -1n, -2n]],
                  [sym("b"), sym("i64"), [sym("ptr->i64"), sym("fb")]],
                  [
                    sym("ok"),
                    sym("i64"),
                    [
                      sym("if"),
                      [sym("=="), sym("clk"), 2n],
                      [
                        sym("zext"),
                        sym("i64"),
                        [
                          sym("trunc"),
                          sym("i32"),
                          [
                            sym("call-ext-raw"),
                            "GetProcessTimes",
                            0n,
                            sym("hp"),
                            sym("b"),
                            [sym("+"), sym("b"), 8n],
                            [sym("+"), sym("b"), 16n],
                            [sym("+"), sym("b"), 24n]
                          ]
                        ]
                      ],
                      [
                        sym("zext"),
                        sym("i64"),
                        [
                          sym("trunc"),
                          sym("i32"),
                          [
                            sym("call-ext-raw"),
                            "GetThreadTimes",
                            0n,
                            sym("hp"),
                            sym("b"),
                            [sym("+"), sym("b"), 8n],
                            [sym("+"), sym("b"), 16n],
                            [sym("+"), sym("b"), 24n]
                          ]
                        ]
                      ]
                    ]
                  ]
                ],
                [sym("if"), [sym("=="), sym("ok"), 0n], [sym("ret"), [sym("call"), "rt_pal_neg_errno"]]],
                [
                  sym("set!"),
                  sym("ns"),
                  [sym("call"), "rt_win_ft_sum_ns", [sym("+"), sym("b"), 16n], [sym("+"), sym("b"), 24n]]
                ]
              ],
              [sym("ret"), -22n]
            ]
          ]
        ],
        [
          sym("let"),
          [[sym("tsp"), sym("ptr"), [sym("i64->ptr"), sym("ts_i")]]],
          [sym("store"), sym("i64"), sym("tsp"), 0n, [sym("sdiv"), sym("ns"), 1000000000n]],
          [sym("store"), sym("i64"), sym("tsp"), 8n, [sym("srem"), sym("ns"), 1000000000n]]
        ],
        [sym("ret"), 0n]
      ]
    ],
    [
      sym("routine"),
      "rt_pal_sys_nanosleep",
      [[sym("req"), sym("i64")], [sym("rem"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("rp"), sym("ptr"), [sym("i64->ptr"), sym("req")]],
          [
            sym("ns"),
            sym("i64"),
            [
              sym("+"),
              [sym("*"), [sym("load"), sym("i64"), sym("rp"), 0n], 1000000000n],
              [sym("load"), sym("i64"), sym("rp"), 8n]
            ]
          ]
        ],
        [sym("ret"), [sym("call"), "rt_pal_nanosleep", sym("ns")]]
      ]
    ],
    [
      sym("routine"),
      "rt_pal_sys_futex",
      [
        [sym("addr"), sym("i64")],
        [sym("op"), sym("i64")],
        [sym("val"), sym("i64")],
        [sym("ts_i"), sym("i64")],
        [sym("u2"), sym("i64")],
        [sym("v3"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("cmd"), sym("i64"), [sym("and"), sym("op"), 127n]]],
        [
          sym("if"),
          [sym("=="), sym("cmd"), 0n],
          [
            sym("let"),
            [[sym("tns"), sym("i64"), -1n]],
            [
              sym("if"),
              [sym("!="), sym("ts_i"), 0n],
              [
                sym("let*"),
                [
                  [sym("tp"), sym("ptr"), [sym("i64->ptr"), sym("ts_i")]],
                  [sym("sec"), sym("i64"), [sym("load"), sym("i64"), sym("tp"), 0n]],
                  [sym("nsec"), sym("i64"), [sym("load"), sym("i64"), sym("tp"), 8n]]
                ],
                [
                  sym("if"),
                  [
                    sym("or"),
                    [sym("<"), sym("sec"), 0n],
                    [sym("<"), sym("nsec"), 0n],
                    [sym(">="), sym("nsec"), 1000000000n]
                  ],
                  [sym("ret"), -22n]
                ],
                [
                  sym("set!"),
                  sym("tns"),
                  [
                    sym("if"),
                    [
                      sym("or"),
                      [sym(">"), sym("sec"), 9223372036n],
                      [sym("and"), [sym("=="), sym("sec"), 9223372036n], [sym(">"), sym("nsec"), 854775807n]]
                    ],
                    9223372036854775807n,
                    [sym("+"), [sym("*"), sym("sec"), 1000000000n], sym("nsec")]
                  ]
                ]
              ]
            ],
            [sym("ret"), [sym("call"), "rt_pal_futex_wait", sym("addr"), sym("val"), sym("tns")]]
          ]
        ],
        [
          sym("if"),
          [sym("=="), sym("cmd"), 1n],
          [sym("ret"), [sym("call"), "rt_pal_futex_wake", sym("addr"), sym("val")]]
        ],
        [sym("ret"), -38n]
      ]
    ],
    [
      sym("routine"),
      "rt_pal_sys_fcntl",
      [[sym("fd"), sym("i64")], [sym("cmd"), sym("i64")], [sym("arg"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("ret"), -38n]
    ],
    [
      sym("routine"),
      "rt_pal_sys_accept4",
      [
        [sym("fd"), sym("i64")],
        [sym("addr"), sym("i64")],
        [sym("addrlen"), sym("i64")],
        [sym("flags"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("ret"), [sym("call"), "rt_pal_accept", sym("fd"), sym("addr"), sym("addrlen"), sym("flags")]]
    ],
    [
      sym("routine"),
      "rt_pal_sys_ppoll",
      [
        [sym("fds"), sym("i64")],
        [sym("nfds"), sym("i64")],
        [sym("ts_i"), sym("i64")],
        [sym("sm"), sym("i64")],
        [sym("ssz"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("ms"), sym("i64"), -1n]],
        [
          sym("if"),
          [sym("!="), sym("ts_i"), 0n],
          [
            sym("let"),
            [[sym("tp"), sym("ptr"), [sym("i64->ptr"), sym("ts_i")]]],
            [
              sym("set!"),
              sym("ms"),
              [
                sym("+"),
                [sym("*"), [sym("load"), sym("i64"), sym("tp"), 0n], 1000n],
                [sym("sdiv"), [sym("load"), sym("i64"), sym("tp"), 8n], 1000000n]
              ]
            ]
          ]
        ],
        [sym("ret"), [sym("call"), "rt_pal_poll", sym("fds"), sym("nfds"), sym("ms")]]
      ]
    ],
    [
      sym("routine"),
      "rt_pal_sys_pipe2",
      [[sym("fds"), sym("i64")], [sym("flags"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("ret"), -38n]
    ],
    [
      sym("routine"),
      "rt_pal_sys_mkdirat",
      [[sym("dirfd"), sym("i64")], [sym("path"), sym("i64")], [sym("mode"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("ret"), [sym("call"), "rt_pal_mkdir", sym("path"), sym("mode")]]
    ],
    [
      sym("routine"),
      "rt_pal_sys_unlinkat",
      [[sym("dirfd"), sym("i64")], [sym("path"), sym("i64")], [sym("flags"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("ret"), [sym("call"), "rt_pal_unlink", sym("path")]]
    ],
    [
      sym("routine"),
      "rt_pal_sys_renameat",
      [
        [sym("d1"), sym("i64")],
        [sym("src"), sym("i64")],
        [sym("d2"), sym("i64")],
        [sym("dst"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("ret"), [sym("call"), "rt_pal_rename", sym("src"), sym("dst")]]
    ],
    [
      sym("routine"),
      "rt_pal_sys_readlinkat",
      [
        [sym("dirfd"), sym("i64")],
        [sym("path"), sym("i64")],
        [sym("buf"), sym("i64")],
        [sym("buflen"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("ret"), -38n]
    ],
    [
      sym("routine"),
      "rt_pal_sys_fchmod",
      [[sym("fd"), sym("i64")], [sym("mode"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("ret"), -38n]
    ],
    [
      sym("routine"),
      "rt_pal_sys_fchmodat",
      [
        [sym("dirfd"), sym("i64")],
        [sym("path"), sym("i64")],
        [sym("mode"), sym("i64")],
        [sym("flags"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("ret"), -38n]
    ],
    [
      sym("routine"),
      "rt_pal_sys_wait4",
      [
        [sym("pid"), sym("i64")],
        [sym("st_ptr"), sym("i64")],
        [sym("opts"), sym("i64")],
        [sym("ru"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("ret"), -38n]
    ],
    [
      sym("routine"),
      "rt_pal_sys_kill",
      [[sym("pid"), sym("i64")], [sym("sig"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("ret"), -38n]
    ],
    [
      sym("routine"),
      "rt_pal_sys_dup3",
      [[sym("oldfd"), sym("i64")], [sym("newfd"), sym("i64")], [sym("flags"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("ret"), -38n]
    ],
    [
      sym("routine"),
      "rt_pal_sys_ioctl",
      [[sym("fd"), sym("i64")], [sym("req"), sym("i64")], [sym("arg"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("ret"), -38n]
    ],
    [
      sym("routine"),
      "rt_pal_sys_sigaction",
      [
        [sym("sig"), sym("i64")],
        [sym("act"), sym("i64")],
        [sym("oldact"), sym("i64")],
        [sym("sigsetsize"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("ret"), -38n]
    ],
    [
      sym("routine"),
      "rt_pal_sys_prlimit64",
      [
        [sym("pid"), sym("i64")],
        [sym("res"), sym("i64")],
        [sym("newlim"), sym("i64")],
        [sym("oldlim"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("ret"), -38n]
    ],
    [
      sym("routine"),
      "rt_pal_sys_getrlimit",
      [[sym("res"), sym("i64")], [sym("rlim"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("ret"), -38n]
    ],
    [
      sym("routine"),
      "rt_pal_sys_statx",
      [
        [sym("dirfd"), sym("i64")],
        [sym("path"), sym("i64")],
        [sym("flags"), sym("i64")],
        [sym("mask"), sym("i64")],
        [sym("out_buf"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("ret"), -38n]
    ],
    [
      sym("routine"),
      "rt_pal_sys_fstatat",
      [
        [sym("dirfd"), sym("i64")],
        [sym("path"), sym("i64")],
        [sym("out_buf"), sym("i64")],
        [sym("flags"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("ret"), -38n]
    ]
  ];
}

/** Initialize library TLS and attach caller threads under the lifecycle lock. */
// local
function xaAirRtPalWinInitAndAttach(): unknown {
  return [
    [
      sym("routine"),
      "rt_lib_ensure_init_locked",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("let"),
        [
          [
            sym("st"),
            sym("i64"),
            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_init_state"]], 0n]
          ]
        ],
        [sym("if"), [sym("=="), sym("st"), 1n], [sym("ret"), 0n]],
        [sym("if"), [sym("!="), sym("st"), 0n], [sym("ret"), -1n]]
      ],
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
            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_init_state"]], 0n, -1n],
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
            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_init_state"]], 0n, -1n],
            [sym("ret"), -1n]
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
              [sym("call-void"), "rt_lib_tc_free", sym("itc")],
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
              [sym("call-void"), "rt_lib_free_perm_slabs"],
              [sym("call-void"), "rt_pal_futex_table_destroy"],
              [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_init_state"]], 0n, -1n],
              [sym("ret"), -1n]
            ]
          ]
        ],
        [sym("call-void"), "rt_lib_tc_free", sym("itc")]
      ],
      [
        sym("let"),
        [
          [
            sym("tidx"),
            sym("i64"),
            [sym("zext"), sym("i64"), [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "TlsAlloc", 0n]]]
          ]
        ],
        [
          sym("if"),
          [sym("=="), sym("tidx"), 4294967295n],
          [
            sym("progn"),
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
            [sym("call-void"), "rt_pal_futex_table_destroy"],
            [sym("call-void"), "rt_lib_free_perm_slabs"],
            [
              sym("call-void"),
              "rt_lib_set_init_err",
              [sym("+"), [sym("-"), [sym("val->i64"), [sym("data"), "rt_d_lib_init_fail"]], 2n], 16n]
            ],
            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_init_state"]], 0n, -1n],
            [sym("ret"), -1n]
          ]
        ],
        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_tc_key"]], 0n, sym("tidx")]
      ],
      [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_const_frozen"]], 0n, 1n],
      [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_multicore_active"]], 0n, 1n],
      [
        sym("store"),
        sym("i8"),
        [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_init_errbuf"]],
        0n,
        [sym("trunc"), sym("i8"), 0n]
      ],
      [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_init_state"]], 0n, 1n],
      [sym("ret"), 0n]
    ],
    [
      sym("routine"),
      "rt_lib_init",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [sym("call-void"), "rt_lib_lock_acquire"],
      [
        sym("let"),
        [[sym("rc"), sym("i64"), [sym("call"), "rt_lib_ensure_init_locked"]]],
        [sym("call-void"), "rt_lib_lock_release"],
        [sym("ret"), sym("rc")]
      ]
    ],
    [
      sym("routine"),
      "rt_lib_attach_tc_slow",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("no-tc")],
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
          [sym("=="), sym("st"), 0n],
          [
            sym("let"),
            [[sym("irc"), sym("i64"), [sym("call"), "rt_lib_ensure_init_locked"]]],
            [
              sym("if"),
              [sym("!="), sym("irc"), 0n],
              [sym("progn"), [sym("call-void"), "rt_lib_lock_release"], [sym("ret"), 0n]]
            ]
          ],
          [
            sym("if"),
            [sym("!="), sym("st"), 1n],
            [
              sym("progn"),
              [
                sym("if"),
                [sym("=="), sym("st"), -2n],
                [
                  sym("call-void"),
                  "rt_lib_set_init_err",
                  [sym("+"), [sym("-"), [sym("val->i64"), [sym("data"), "rt_d_lib_shutdown_msg"]], 2n], 16n]
                ]
              ],
              [sym("call-void"), "rt_lib_lock_release"],
              [sym("ret"), 0n]
            ]
          ]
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
          [sym("tc0"), sym("i64"), [sym("call-ext-raw"), "TlsGetValue", 0n, sym("key")]]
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
                sym("ok"),
                sym("i64"),
                [
                  sym("zext"),
                  sym("i64"),
                  [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "TlsSetValue", 0n, sym("key"), sym("tc")]]
                ]
              ]
            ],
            [
              sym("if"),
              [sym("=="), sym("ok"), 0n],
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
    ],
    [
      sym("routine"),
      "rt_lib_attach_tc",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("no-tc")],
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
            [sym("tc"), sym("i64"), [sym("call-ext-raw"), "TlsGetValue", 0n, sym("key")]]
          ],
          [sym("if"), [sym("!="), sym("tc"), 0n], [sym("ret"), sym("tc")]]
        ]
      ],
      [sym("tailcall"), "rt_lib_attach_tc_slow"]
    ]
  ];
}

/** Detach threads, tear down library TLS, and report the last error. */
// local
function xaAirRtPalWinShutdownAndError(): unknown {
  return [
    [
      sym("routine"),
      "rt_lib_thread_detach",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("no-tc")],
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
          [sym("tc"), sym("i64"), [sym("call-ext-raw"), "TlsGetValue", 0n, sym("key")]]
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
            [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 70072n]], 0n], 0n]
          ],
          [sym("progn"), [sym("call-void"), "rt_lib_lock_release"], [sym("ret"), -1n]]
        ],
        [
          sym("let"),
          [
            [
              sym("ok"),
              sym("i64"),
              [
                sym("zext"),
                sym("i64"),
                [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "TlsSetValue", 0n, sym("key"), 0n]]
              ]
            ]
          ],
          [
            sym("if"),
            [sym("=="), sym("ok"), 0n],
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
    ],
    [
      sym("routine"),
      "rt_lib_shutdown",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("no-tc")],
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
          [sym("!="), sym("st"), 1n],
          [
            sym("progn"),
            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_init_state"]], 0n, -2n],
            [sym("call-void"), "rt_lib_lock_release"],
            [sym("ret"), 0n]
          ]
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
          [sym("call-ext-raw-void"), "TlsFree", 0n, sym("key")]
        ],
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
        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_const_frozen"]], 0n, 0n],
        [sym("call-void"), "rt_lib_free_perm_slabs"],
        [sym("call-void"), "rt_pal_futex_table_destroy"],
        [sym("call-void"), "rt_lib_lock_release"],
        [sym("ret"), 0n]
      ]
    ],
    [
      sym("routine"),
      "rt_lib_last_error",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("no-tc")],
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
          [sym("set!"), sym("res"), 0n],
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
                [sym("tc"), sym("i64"), [sym("call-ext-raw"), "TlsGetValue", 0n, sym("key")]]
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
  ];
}

/** Return Win32 PAL (routine ...) overrides for x86-64-pc-windows-msvc. */
export function xaAirRtPalWinRoutines(): unknown {
  const __th_1 = xaAirRtPalWinShutdownAndError();
  const __th_2 = xaAppendFast(xaAirRtPalWinInitAndAttach(), __th_1);
  const __th_3 = xaAppendFast(xaAirRtPalWinCompat(), __th_2);
  const __th_4 = xaAppendFast(xaAirRtPalWinPoll(), __th_3);
  const __th_5 = xaAppendFast(xaAirRtPalWinSocketOptions(), __th_4);
  const __th_6 = xaAppendFast(xaAirRtPalWinSocketIo(), __th_5);
  const __th_7 = xaAppendFast(xaAirRtPalWinSocketHelpers(), __th_6);
  const __th_8 = xaAppendFast(xaAirRtPalWinFutex(), __th_7);
  const __th_9 = xaAppendFast(xaAirRtPalWinProcessAndThreads(), __th_8);
  const __th_10 = xaAppendFast(xaAirRtPalWinPathsAndFlags(), __th_9);
  const __th_11 = xaAppendFast(xaAirRtPalWinFdIo(), __th_10);
  const __th_12 = xaAppendFast(xaAirRtPalWinFdTable(), __th_11);
  return xaAppendFast(xaAirRtPalWinCore(), __th_12);
}

/**
 * Return the deduplicated Win32 symbols the Windows PAL overrides import (every call-ext target): the extra legitimate
 * external references of a Windows relocatable object.
 */
export function xaAirRtPalWinImportNames(): unknown {
  return xaAirRtPalExtNamesLoop(xaAirRtPalWinRoutines(), null);
}

