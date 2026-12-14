// [Alien pure view (rust) | 16 fns, 0 structs | 0 effectful]

/// Return static (data ...) forms for the Win32 PAL (all Win32 PAL state lives inside rt_pal_futex_table).
pub fn xa_air_rt_pal_win_data() -> Val {
    None
}

/// Normalize Win32 errors and provide virtual memory wrappers.
// local
fn xa_air_rt_pal_win_core() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_pal_init_fsgsbase",
            None,
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("buf"), sym("ptr"), vec![sym("alloca"), 8]],
                    vec![
                        sym("n_avx"),
                        sym("i64"),
                        vec![
                            sym("zext"),
                            sym("i64"),
                            vec![
                                sym("trunc"),
                                sym("i32"),
                                vec![
                                    sym("call-ext-raw"),
                                    "GetEnvironmentVariableA",
                                    0,
                                    vec![sym("+"), vec![sym("val->i64"), vec![sym("data"), "rt_d_pal_no_avx2"]], 14],
                                    vec![sym("ptr->i64"), sym("buf")],
                                    4
                                ]
                            ]
                        ]
                    ],
                    vec![
                        sym("no_avx"),
                        sym("i64"),
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("=="), sym("n_avx"), 1],
                                vec![sym("=="), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("buf"), 0]], 49]
                            ],
                            1,
                            0
                        ]
                    ],
                    vec![
                        sym("n_fma"),
                        sym("i64"),
                        vec![
                            sym("zext"),
                            sym("i64"),
                            vec![
                                sym("trunc"),
                                sym("i32"),
                                vec![
                                    sym("call-ext-raw"),
                                    "GetEnvironmentVariableA",
                                    0,
                                    vec![sym("+"), vec![sym("val->i64"), vec![sym("data"), "rt_d_pal_no_fma3"]], 14],
                                    vec![sym("ptr->i64"), sym("buf")],
                                    4
                                ]
                            ]
                        ]
                    ],
                    vec![
                        sym("no_fma"),
                        sym("i64"),
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("=="), sym("n_fma"), 1],
                                vec![sym("=="), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("buf"), 0]], 49]
                            ],
                            1,
                            0
                        ]
                    ],
                    vec![
                        sym("n_sse"),
                        sym("i64"),
                        vec![
                            sym("zext"),
                            sym("i64"),
                            vec![
                                sym("trunc"),
                                sym("i32"),
                                vec![
                                    sym("call-ext-raw"),
                                    "GetEnvironmentVariableA",
                                    0,
                                    vec![sym("+"), vec![sym("val->i64"), vec![sym("data"), "rt_d_pal_no_sse42"]], 14],
                                    vec![sym("ptr->i64"), sym("buf")],
                                    4
                                ]
                            ]
                        ]
                    ],
                    vec![
                        sym("no_sse"),
                        sym("i64"),
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("=="), sym("n_sse"), 1],
                                vec![sym("=="), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("buf"), 0]], 49]
                            ],
                            1,
                            0
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("no_sse"), 0],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_has_sse42"]], 0, 2],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("no_avx"), 0],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_has_sse42"]], 0, 8]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("and"), vec![sym("=="), sym("no_avx"), 0], vec![sym("=="), sym("no_fma"), 0]],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_x64_detect_avx2_fma"],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("n_512"),
                                    sym("i64"),
                                    vec![
                                        sym("zext"),
                                        sym("i64"),
                                        vec![
                                            sym("trunc"),
                                            sym("i32"),
                                            vec![
                                                sym("call-ext-raw"),
                                                "GetEnvironmentVariableA",
                                                0,
                                                vec![sym("+"), vec![sym("val->i64"), vec![sym("data"), "rt_d_pal_no_avx512"]], 14],
                                                vec![sym("ptr->i64"), sym("buf")],
                                                4
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("not"),
                                    vec![
                                        sym("and"),
                                        vec![sym("=="), sym("n_512"), 1],
                                        vec![sym("=="), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("buf"), 0]], 49]
                                    ]
                                ],
                                vec![sym("call-void"), "rt_x64_detect_avx512vl_dq"]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("n_s41"),
                            sym("i64"),
                            vec![
                                sym("zext"),
                                sym("i64"),
                                vec![
                                    sym("trunc"),
                                    sym("i32"),
                                    vec![
                                        sym("call-ext-raw"),
                                        "GetEnvironmentVariableA",
                                        0,
                                        vec![sym("+"), vec![sym("val->i64"), vec![sym("data"), "rt_d_pal_no_sse41"]], 14],
                                        vec![sym("ptr->i64"), sym("buf")],
                                        4
                                    ]
                                ]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("not"),
                            vec![
                                sym("and"),
                                vec![sym("=="), sym("n_s41"), 1],
                                vec![sym("=="), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("buf"), 0]], 49]
                            ]
                        ],
                        vec![sym("call-void"), "rt_x64_detect_sse41"]
                    ]
                ],
                vec![sym("ret")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_map_os_errno",
            vec![vec![sym("e"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![sym("if"), vec![sym("=="), sym("e"), 0], vec![sym("ret"), 0]],
            vec![
                sym("if"),
                vec![sym("or"), vec![sym("=="), sym("e"), 2], vec![sym("=="), sym("e"), 3]],
                vec![sym("ret"), 2]
            ],
            vec![sym("if"), vec![sym("=="), sym("e"), 4], vec![sym("ret"), 24]],
            vec![
                sym("if"),
                vec![sym("or"), vec![sym("=="), sym("e"), 5], vec![sym("=="), sym("e"), 32]],
                vec![sym("ret"), 13]
            ],
            vec![sym("if"), vec![sym("=="), sym("e"), 6], vec![sym("ret"), 9]],
            vec![
                sym("if"),
                vec![sym("or"), vec![sym("=="), sym("e"), 8], vec![sym("=="), sym("e"), 14]],
                vec![sym("ret"), 12]
            ],
            vec![sym("if"), vec![sym("=="), sym("e"), 87], vec![sym("ret"), 22]],
            vec![
                sym("if"),
                vec![sym("or"), vec![sym("=="), sym("e"), 80], vec![sym("=="), sym("e"), 183]],
                vec![sym("ret"), 17]
            ],
            vec![
                sym("if"),
                vec![sym("or"), vec![sym("=="), sym("e"), 109], vec![sym("=="), sym("e"), 232]],
                vec![sym("ret"), 32]
            ],
            vec![sym("if"), vec![sym("=="), sym("e"), 112], vec![sym("ret"), 28]],
            vec![
                sym("if"),
                vec![sym("or"), vec![sym("=="), sym("e"), 122], vec![sym("=="), sym("e"), 206]],
                vec![sym("ret"), 34]
            ],
            vec![sym("if"), vec![sym("=="), sym("e"), 145], vec![sym("ret"), 39]],
            vec![sym("if"), vec![sym("=="), sym("e"), 267], vec![sym("ret"), 20]],
            vec![
                sym("if"),
                vec![
                    sym("or"),
                    vec![sym("=="), sym("e"), 258],
                    vec![sym("=="), sym("e"), 1460],
                    vec![sym("=="), sym("e"), 10060]
                ],
                vec![sym("ret"), 110]
            ],
            vec![sym("if"), vec![sym("=="), sym("e"), 10004], vec![sym("ret"), 4]],
            vec![sym("if"), vec![sym("=="), sym("e"), 10009], vec![sym("ret"), 9]],
            vec![sym("if"), vec![sym("=="), sym("e"), 10013], vec![sym("ret"), 13]],
            vec![sym("if"), vec![sym("=="), sym("e"), 10014], vec![sym("ret"), 14]],
            vec![sym("if"), vec![sym("=="), sym("e"), 10022], vec![sym("ret"), 22]],
            vec![sym("if"), vec![sym("=="), sym("e"), 10024], vec![sym("ret"), 24]],
            vec![sym("if"), vec![sym("=="), sym("e"), 10035], vec![sym("ret"), 11]],
            vec![sym("if"), vec![sym("=="), sym("e"), 10036], vec![sym("ret"), 115]],
            vec![sym("if"), vec![sym("=="), sym("e"), 10037], vec![sym("ret"), 114]],
            vec![sym("if"), vec![sym("=="), sym("e"), 10038], vec![sym("ret"), 88]],
            vec![sym("if"), vec![sym("=="), sym("e"), 10040], vec![sym("ret"), 90]],
            vec![sym("if"), vec![sym("=="), sym("e"), 10042], vec![sym("ret"), 92]],
            vec![sym("if"), vec![sym("=="), sym("e"), 10047], vec![sym("ret"), 97]],
            vec![sym("if"), vec![sym("=="), sym("e"), 10048], vec![sym("ret"), 98]],
            vec![sym("if"), vec![sym("=="), sym("e"), 10049], vec![sym("ret"), 99]],
            vec![sym("if"), vec![sym("=="), sym("e"), 10051], vec![sym("ret"), 101]],
            vec![sym("if"), vec![sym("=="), sym("e"), 10053], vec![sym("ret"), 103]],
            vec![sym("if"), vec![sym("=="), sym("e"), 10054], vec![sym("ret"), 104]],
            vec![sym("if"), vec![sym("=="), sym("e"), 10055], vec![sym("ret"), 105]],
            vec![sym("if"), vec![sym("=="), sym("e"), 10056], vec![sym("ret"), 106]],
            vec![sym("if"), vec![sym("=="), sym("e"), 10057], vec![sym("ret"), 107]],
            vec![sym("if"), vec![sym("=="), sym("e"), 10058], vec![sym("ret"), 32]],
            vec![sym("if"), vec![sym("=="), sym("e"), 10061], vec![sym("ret"), 111]],
            vec![sym("if"), vec![sym("=="), sym("e"), 10065], vec![sym("ret"), 113]],
            vec![sym("ret"), 5]
        ],
        vec![
            sym("routine"),
            "rt_pal_neg_errno",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("e"),
                        sym("i64"),
                        vec![
                            sym("zext"),
                            sym("i64"),
                            vec![sym("trunc"), sym("i32"), vec![sym("call-ext-raw"), "GetLastError", 0]]
                        ]
                    ]
                ],
                vec![sym("ret"), vec![sym("-"), 0, vec![sym("call"), "rt_pal_map_os_errno", sym("e")]]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_neg_errno_raw",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("e"),
                        sym("i64"),
                        vec![
                            sym("zext"),
                            sym("i64"),
                            vec![sym("trunc"), sym("i32"), vec![sym("call-ext-raw"), "GetLastError", 0]]
                        ]
                    ]
                ],
                vec![sym("ret"), vec![sym("-"), 0, vec![sym("call"), "rt_pal_map_os_errno", sym("e")]]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_mmap_anon",
            vec![vec![sym("sz"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("p"), sym("i64"), vec![sym("call-ext-raw"), "VirtualAlloc", 0, 0, sym("sz"), 12288, 4]]],
                vec![sym("if"), vec![sym("=="), sym("p"), 0], vec![sym("ret"), -12], vec![sym("ret"), sym("p")]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_mmap_anon_raw",
            vec![vec![sym("sz"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("let"),
                vec![vec![sym("p"), sym("i64"), vec![sym("call-ext-raw"), "VirtualAlloc", 0, 0, sym("sz"), 12288, 4]]],
                vec![sym("if"), vec![sym("=="), sym("p"), 0], vec![sym("ret"), -12], vec![sym("ret"), sym("p")]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_munmap",
            vec![vec![sym("addr"), sym("i64")], vec![sym("sz"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("ok"),
                        sym("i64"),
                        vec![
                            sym("zext"),
                            sym("i64"),
                            vec![sym("trunc"), sym("i32"), vec![sym("call-ext-raw"), "VirtualFree", 0, sym("addr"), 0, 32768]]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("ok"), 0],
                    vec![sym("ret"), vec![sym("call"), "rt_pal_neg_errno"]],
                    vec![sym("ret"), 0]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_munmap_raw",
            vec![vec![sym("addr"), sym("i64")], vec![sym("sz"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("ok"),
                        sym("i64"),
                        vec![
                            sym("zext"),
                            sym("i64"),
                            vec![sym("trunc"), sym("i32"), vec![sym("call-ext-raw"), "VirtualFree", 0, sym("addr"), 0, 32768]]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("ok"), 0],
                    vec![sym("ret"), vec![sym("call"), "rt_pal_neg_errno_raw"]],
                    vec![sym("ret"), 0]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_win_prot",
            vec![vec![sym("prot"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("let"),
                vec![vec![sym("p"), sym("i64"), vec![sym("and"), sym("prot"), 7]]],
                vec![sym("if"), vec![sym("=="), sym("p"), 0], vec![sym("ret"), 1]],
                vec![sym("if"), vec![sym("=="), sym("p"), 1], vec![sym("ret"), 2]],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("=="), sym("p"), 2], vec![sym("=="), sym("p"), 3]],
                    vec![sym("ret"), 4]
                ],
                vec![sym("if"), vec![sym("=="), sym("p"), 4], vec![sym("ret"), 16]],
                vec![sym("if"), vec![sym("=="), sym("p"), 5], vec![sym("ret"), 32]],
                vec![sym("ret"), 64]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_mprotect",
            vec![vec![sym("addr"), sym("i64")], vec![sym("sz"), sym("i64")], vec![sym("prot"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("wp"), sym("i64"), vec![sym("call"), "rt_pal_win_prot", sym("prot")]],
                    vec![sym("oldp"), sym("ptr"), vec![sym("alloca"), 8]]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("ok"),
                            sym("i64"),
                            vec![
                                sym("zext"),
                                sym("i64"),
                                vec![
                                    sym("trunc"),
                                    sym("i32"),
                                    vec![
                                        sym("call-ext-raw"),
                                        "VirtualProtect",
                                        0,
                                        sym("addr"),
                                        sym("sz"),
                                        sym("wp"),
                                        vec![sym("ptr->i64"), sym("oldp")]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("ok"), 0],
                        vec![sym("ret"), vec![sym("call"), "rt_pal_neg_errno"]],
                        vec![sym("ret"), 0]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_mmap_file_ro",
            vec![vec![sym("fd"), sym("i64")], vec![sym("sz"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("ret"), -38]
        ],
        vec![
            sym("routine"),
            "rt_pal_jit_wx",
            vec![vec![sym("write_p"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![sym("ret")]
        ]
    ]
}

/// Store native handles and sockets behind PAL descriptors.
// local
fn xa_air_rt_pal_win_fd_table() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_win_fdt",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("sp"),
                        sym("ptr"),
                        vec![sym("i64->ptr"), vec![sym("+"), vec![sym("sym-addr"), "rt_pal_futex_table"], 1568]]
                    ],
                    vec![sym("cur"), sym("i64"), vec![sym("load-acq"), sym("i64"), sym("sp"), 0]]
                ],
                vec![sym("if"), vec![sym("!="), sym("cur"), 0], vec![sym("ret"), sym("cur")]],
                vec![
                    sym("let"),
                    vec![vec![sym("nt"), sym("i64"), vec![sym("call-ext-raw"), "VirtualAlloc", 0, 0, 65536, 12288, 4]]],
                    vec![sym("if"), vec![sym("=="), sym("nt"), 0], vec![sym("ret"), 0]],
                    vec![
                        sym("let-mv"),
                        vec![vec![sym("old"), sym("i64")], vec![sym("ok"), sym("b1")]],
                        vec![sym("cas"), sym("i64"), sym("sp"), 0, 0, sym("nt")],
                        vec![sym("if"), sym("ok"), vec![sym("ret"), sym("nt")]],
                        vec![sym("call-ext-raw-void"), "VirtualFree", 0, sym("nt"), 0, 32768],
                        vec![sym("ret"), sym("old")]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_win_fd_alloc",
            vec![vec![sym("h"), sym("i64")], vec![sym("kind"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("let"),
                vec![vec![sym("ft"), sym("i64"), vec![sym("call"), "rt_win_fdt"]], vec![sym("i"), sym("i64"), 3]],
                vec![sym("if"), vec![sym("=="), sym("ft"), 0], vec![sym("ret"), -12]],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("i"), 4096],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("kp"),
                                sym("ptr"),
                                vec![sym("i64->ptr"), vec![sym("+"), sym("ft"), vec![sym("+"), vec![sym("shl"), sym("i"), 4], 8]]]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), vec![sym("load-acq"), sym("i64"), sym("kp"), 0], 0],
                            vec![
                                sym("let-mv"),
                                vec![vec![sym("old"), sym("i64")], vec![sym("ok"), sym("b1")]],
                                vec![sym("cas"), sym("i64"), sym("kp"), 0, 0, -1],
                                vec![
                                    sym("if"),
                                    sym("ok"),
                                    vec![
                                        sym("progn"),
                                        vec![
                                            sym("store"),
                                            sym("i64"),
                                            vec![sym("i64->ptr"), vec![sym("+"), sym("ft"), vec![sym("shl"), sym("i"), 4]]],
                                            0,
                                            sym("h")
                                        ],
                                        vec![sym("store-rel"), sym("i64"), sym("kp"), 0, sym("kind")],
                                        vec![sym("ret"), sym("i")]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                ],
                vec![sym("ret"), -24]
            ]
        ],
        vec![
            sym("routine"),
            "rt_win_fd_kind",
            vec![vec![sym("fd"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("if"),
                vec![sym("and"), vec![sym(">="), sym("fd"), 0], vec![sym("<"), sym("fd"), 3]],
                vec![sym("ret"), 1]
            ],
            vec![
                sym("if"),
                vec![sym("or"), vec![sym("<"), sym("fd"), 3], vec![sym(">="), sym("fd"), 4096]],
                vec![sym("ret"), 0]
            ],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("ft"),
                        sym("i64"),
                        vec![
                            sym("load-acq"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("+"), vec![sym("sym-addr"), "rt_pal_futex_table"], 1568]],
                            0
                        ]
                    ]
                ],
                vec![sym("if"), vec![sym("=="), sym("ft"), 0], vec![sym("ret"), 0]],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("k"),
                            sym("i64"),
                            vec![
                                sym("load-acq"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("+"), sym("ft"), vec![sym("+"), vec![sym("shl"), sym("fd"), 4], 8]]],
                                0
                            ]
                        ]
                    ],
                    vec![sym("if"), vec![sym("<"), sym("k"), 0], vec![sym("ret"), 0], vec![sym("ret"), sym("k")]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_win_fd_to_handle",
            vec![vec![sym("fd"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("if"),
                vec![sym("=="), sym("fd"), 0],
                vec![sym("ret"), vec![sym("call-ext-raw"), "GetStdHandle", 0, -10]]
            ],
            vec![
                sym("if"),
                vec![sym("=="), sym("fd"), 1],
                vec![sym("ret"), vec![sym("call-ext-raw"), "GetStdHandle", 0, -11]]
            ],
            vec![
                sym("if"),
                vec![sym("=="), sym("fd"), 2],
                vec![sym("ret"), vec![sym("call-ext-raw"), "GetStdHandle", 0, -12]]
            ],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("call"), "rt_win_fd_kind", sym("fd")], 0],
                vec![sym("ret"), -1]
            ],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("ft"),
                        sym("i64"),
                        vec![
                            sym("load-acq"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("+"), vec![sym("sym-addr"), "rt_pal_futex_table"], 1568]],
                            0
                        ]
                    ]
                ],
                vec![
                    sym("ret"),
                    vec![
                        sym("load"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("+"), sym("ft"), vec![sym("shl"), sym("fd"), 4]]],
                        0
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_win_fd_release",
            vec![vec![sym("fd"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("if"),
                vec![sym("or"), vec![sym("<"), sym("fd"), 3], vec![sym(">="), sym("fd"), 4096]],
                vec![sym("ret")]
            ],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("ft"),
                        sym("i64"),
                        vec![
                            sym("load-acq"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("+"), vec![sym("sym-addr"), "rt_pal_futex_table"], 1568]],
                            0
                        ]
                    ]
                ],
                vec![sym("if"), vec![sym("=="), sym("ft"), 0], vec![sym("ret")]],
                vec![
                    sym("store"),
                    sym("i64"),
                    vec![sym("i64->ptr"), vec![sym("+"), sym("ft"), vec![sym("shl"), sym("fd"), 4]]],
                    0,
                    0
                ],
                vec![
                    sym("store-rel"),
                    sym("i64"),
                    vec![sym("i64->ptr"), vec![sym("+"), sym("ft"), vec![sym("+"), vec![sym("shl"), sym("fd"), 4], 8]]],
                    0,
                    0
                ],
                vec![sym("ret")]
            ]
        ]
    ]
}

/// Open, close, read, write, and stat Win32 files and console handles.
// local
fn xa_air_rt_pal_win_fd_io() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_pal_open",
            vec![
                vec![sym("path"), sym("i64")],
                vec![sym("pal_flags"), sym("i64")],
                vec![sym("mode"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("amode"), sym("i64"), vec![sym("and"), sym("pal_flags"), 3]],
                    vec![sym("access"), sym("i64"), 2147483648],
                    vec![sym("disp"), sym("i64"), 3],
                    vec![sym("kind"), sym("i64"), 1]
                ],
                vec![sym("if"), vec![sym("=="), sym("amode"), 1], vec![sym("set!"), sym("access"), 1073741824]],
                vec![sym("if"), vec![sym("=="), sym("amode"), 2], vec![sym("set!"), sym("access"), 3221225472]],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("creat"), sym("i64"), vec![sym("and"), sym("pal_flags"), 4]],
                        vec![sym("trunc_f"), sym("i64"), vec![sym("and"), sym("pal_flags"), 8]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("and"), sym("pal_flags"), 16], 0],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("trunc_f"), 0],
                            vec![
                                sym("set!"),
                                sym("access"),
                                vec![sym("or"), vec![sym("if"), vec![sym("=="), sym("amode"), 2], 2147483648, 0], 1048580]
                            ],
                            vec![sym("set!"), sym("kind"), 3]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("and"), vec![sym("!="), sym("creat"), 0], vec![sym("!="), sym("trunc_f"), 0]],
                        vec![sym("set!"), sym("disp"), 2],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("creat"), 0],
                            vec![sym("set!"), sym("disp"), 4],
                            vec![sym("if"), vec![sym("!="), sym("trunc_f"), 0], vec![sym("set!"), sym("disp"), 5]]
                        ]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("h"),
                            sym("i64"),
                            vec![sym("call-ext-raw"), "CreateFileA", 0, sym("path"), sym("access"), 7, 0, sym("disp"), 128, 0]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("h"), -1],
                        vec![sym("ret"), vec![sym("call"), "rt_pal_neg_errno"]]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("fd"), sym("i64"), vec![sym("call"), "rt_win_fd_alloc", sym("h"), sym("kind")]]],
                        vec![
                            sym("if"),
                            vec![sym("<"), sym("fd"), 0],
                            vec![sym("call-ext-raw-void"), "CloseHandle", 0, sym("h")]
                        ],
                        vec![sym("ret"), sym("fd")]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_close",
            vec![vec![sym("fd"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("and"), vec![sym(">="), sym("fd"), 0], vec![sym("<"), sym("fd"), 3]],
                vec![
                    sym("let"),
                    vec![vec![sym("h"), sym("i64"), vec![sym("call"), "rt_win_fd_to_handle", sym("fd")]]],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("ok"),
                                sym("i64"),
                                vec![
                                    sym("zext"),
                                    sym("i64"),
                                    vec![sym("trunc"), sym("i32"), vec![sym("call-ext-raw"), "CloseHandle", 0, sym("h")]]
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("ok"), 0],
                            vec![sym("ret"), vec![sym("call"), "rt_pal_neg_errno"]]
                        ],
                        vec![sym("ret"), 0]
                    ]
                ]
            ],
            vec![
                sym("if"),
                vec![sym("or"), vec![sym("<"), sym("fd"), 3], vec![sym(">="), sym("fd"), 4096]],
                vec![sym("ret"), -9]
            ],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("ft"),
                        sym("i64"),
                        vec![
                            sym("load-acq"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("+"), vec![sym("sym-addr"), "rt_pal_futex_table"], 1568]],
                            0
                        ]
                    ]
                ],
                vec![sym("if"), vec![sym("=="), sym("ft"), 0], vec![sym("ret"), -9]],
                vec![
                    sym("let*"),
                    vec![
                        vec![
                            sym("kp"),
                            sym("ptr"),
                            vec![sym("i64->ptr"), vec![sym("+"), sym("ft"), vec![sym("+"), vec![sym("shl"), sym("fd"), 4], 8]]]
                        ],
                        vec![sym("k"), sym("i64"), vec![sym("load-acq"), sym("i64"), sym("kp"), 0]]
                    ],
                    vec![sym("if"), vec![sym("<="), sym("k"), 0], vec![sym("ret"), -9]],
                    vec![
                        sym("let-mv"),
                        vec![vec![sym("old"), sym("i64")], vec![sym("ok_cas"), sym("b1")]],
                        vec![sym("cas"), sym("i64"), sym("kp"), 0, sym("k"), -1],
                        vec![sym("if"), vec![sym("not"), sym("ok_cas")], vec![sym("ret"), -9]]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("h"),
                                sym("i64"),
                                vec![
                                    sym("load"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), vec![sym("+"), sym("ft"), vec![sym("shl"), sym("fd"), 4]]],
                                    0
                                ]
                            ],
                            vec![sym("res"), sym("i64"), 0]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("k"), 2],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("rc"),
                                        sym("i64"),
                                        vec![
                                            sym("sext"),
                                            sym("i64"),
                                            vec![sym("trunc"), sym("i32"), vec![sym("call-ext-raw"), "closesocket", 0, sym("h")]]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), sym("rc"), 0],
                                    vec![sym("set!"), sym("res"), vec![sym("call"), "rt_win_wsa_neg_errno"]]
                                ]
                            ],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("ok"),
                                        sym("i64"),
                                        vec![
                                            sym("zext"),
                                            sym("i64"),
                                            vec![sym("trunc"), sym("i32"), vec![sym("call-ext-raw"), "CloseHandle", 0, sym("h")]]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("ok"), 0],
                                    vec![sym("set!"), sym("res"), vec![sym("call"), "rt_pal_neg_errno"]]
                                ]
                            ]
                        ],
                        vec![sym("call-void"), "rt_win_fd_release", sym("fd")],
                        vec![sym("ret"), sym("res")]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_read",
            vec![vec![sym("fd"), sym("i64")], vec![sym("buf"), sym("i64")], vec![sym("n"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("if"), vec![sym("<"), sym("n"), 0], vec![sym("ret"), -22]],
            vec![
                sym("let"),
                vec![vec![sym("k"), sym("i64"), vec![sym("call"), "rt_win_fd_kind", sym("fd")]]],
                vec![sym("if"), vec![sym("=="), sym("k"), 0], vec![sym("ret"), -9]],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("k"), 2],
                    vec![sym("ret"), vec![sym("call"), "rt_pal_recvfrom", sym("fd"), sym("buf"), sym("n"), 0, 0, 0]]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("h"), sym("i64"), vec![sym("call"), "rt_win_fd_to_handle", sym("fd")]],
                        vec![sym("nr"), sym("ptr"), vec![sym("alloca"), 8]],
                        vec![sym("cnt"), sym("i64"), sym("n")]
                    ],
                    vec![sym("if"), vec![sym(">"), sym("cnt"), 2147483647], vec![sym("set!"), sym("cnt"), 2147483647]],
                    vec![sym("store"), sym("i64"), sym("nr"), 0, 0],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("ok"),
                                sym("i64"),
                                vec![
                                    sym("zext"),
                                    sym("i64"),
                                    vec![
                                        sym("trunc"),
                                        sym("i32"),
                                        vec![
                                            sym("call-ext-raw"),
                                            "ReadFile",
                                            0,
                                            sym("h"),
                                            sym("buf"),
                                            sym("cnt"),
                                            vec![sym("ptr->i64"), sym("nr")],
                                            0
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("ok"), 0],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("e"),
                                        sym("i64"),
                                        vec![
                                            sym("zext"),
                                            sym("i64"),
                                            vec![sym("trunc"), sym("i32"), vec![sym("call-ext-raw"), "GetLastError", 0]]
                                        ]
                                    ]
                                ],
                                vec![sym("if"), vec![sym("=="), sym("e"), 109], vec![sym("ret"), 0]],
                                vec![sym("ret"), vec![sym("-"), 0, vec![sym("call"), "rt_pal_map_os_errno", sym("e")]]]
                            ]
                        ],
                        vec![sym("ret"), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("nr"), 0]]]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_write",
            vec![vec![sym("fd"), sym("i64")], vec![sym("buf"), sym("i64")], vec![sym("n"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("if"), vec![sym("<"), sym("n"), 0], vec![sym("ret"), -22]],
            vec![
                sym("let"),
                vec![vec![sym("k"), sym("i64"), vec![sym("call"), "rt_win_fd_kind", sym("fd")]]],
                vec![sym("if"), vec![sym("=="), sym("k"), 0], vec![sym("ret"), -9]],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("k"), 2],
                    vec![sym("ret"), vec![sym("call"), "rt_pal_sendto", sym("fd"), sym("buf"), sym("n"), 0, 0, 0]]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("h"), sym("i64"), vec![sym("call"), "rt_win_fd_to_handle", sym("fd")]],
                        vec![sym("nw"), sym("ptr"), vec![sym("alloca"), 8]],
                        vec![sym("cnt"), sym("i64"), sym("n")]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("k"), 3],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("sk"),
                                    sym("i64"),
                                    vec![
                                        sym("zext"),
                                        sym("i64"),
                                        vec![sym("trunc"), sym("i32"), vec![sym("call-ext-raw"), "SetFilePointerEx", 0, sym("h"), 0, 0, 2]]
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("sk"), 0],
                                vec![sym("ret"), vec![sym("call"), "rt_pal_neg_errno"]]
                            ]
                        ]
                    ],
                    vec![sym("if"), vec![sym(">"), sym("cnt"), 2147483647], vec![sym("set!"), sym("cnt"), 2147483647]],
                    vec![sym("store"), sym("i64"), sym("nw"), 0, 0],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("ok"),
                                sym("i64"),
                                vec![
                                    sym("zext"),
                                    sym("i64"),
                                    vec![
                                        sym("trunc"),
                                        sym("i32"),
                                        vec![
                                            sym("call-ext-raw"),
                                            "WriteFile",
                                            0,
                                            sym("h"),
                                            sym("buf"),
                                            sym("cnt"),
                                            vec![sym("ptr->i64"), sym("nw")],
                                            0
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("ok"), 0],
                            vec![sym("ret"), vec![sym("call"), "rt_pal_neg_errno"]]
                        ],
                        vec![sym("ret"), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("nw"), 0]]]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_stat",
            vec![
                vec![sym("path"), sym("i64")],
                vec![sym("nofollow"), sym("i64")],
                vec![sym("out_i"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("fad"), sym("ptr"), vec![sym("alloca"), 40]]],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("ok"),
                            sym("i64"),
                            vec![
                                sym("zext"),
                                sym("i64"),
                                vec![
                                    sym("trunc"),
                                    sym("i32"),
                                    vec![
                                        sym("call-ext-raw"),
                                        "GetFileAttributesExA",
                                        0,
                                        sym("path"),
                                        0,
                                        vec![sym("ptr->i64"), sym("fad")]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("ok"), 0],
                        vec![sym("ret"), vec![sym("call"), "rt_pal_neg_errno"]]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("attrs"),
                                sym("i64"),
                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("fad"), 0]]
                            ],
                            vec![
                                sym("sz_hi"),
                                sym("i64"),
                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("fad"), 28]]
                            ],
                            vec![
                                sym("sz_lo"),
                                sym("i64"),
                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("fad"), 32]]
                            ],
                            vec![sym("sz"), sym("i64"), vec![sym("or"), vec![sym("shl"), sym("sz_hi"), 32], sym("sz_lo")]],
                            vec![
                                sym("ft_lo"),
                                sym("i64"),
                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("fad"), 20]]
                            ],
                            vec![
                                sym("ft_hi"),
                                sym("i64"),
                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("fad"), 24]]
                            ],
                            vec![sym("ft"), sym("i64"), vec![sym("or"), vec![sym("shl"), sym("ft_hi"), 32], sym("ft_lo")]],
                            vec![sym("unix_100ns"), sym("i64"), vec![sym("-"), sym("ft"), 116444736000000000]],
                            vec![sym("mtime_ns"), sym("i64"), vec![sym("*"), sym("unix_100ns"), 100]],
                            vec![
                                sym("mode"),
                                sym("i64"),
                                vec![sym("if"), vec![sym("!="), vec![sym("and"), sym("attrs"), 16], 0], 16877, 33188]
                            ],
                            vec![sym("op"), sym("ptr"), vec![sym("i64->ptr"), sym("out_i")]]
                        ],
                        vec![sym("store"), sym("i64"), sym("op"), 0, sym("sz")],
                        vec![sym("store"), sym("i64"), sym("op"), 8, sym("mode")],
                        vec![sym("store"), sym("i64"), sym("op"), 16, sym("mtime_ns")],
                        vec![sym("ret"), 0]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_fstat",
            vec![vec![sym("fd"), sym("i64")], vec![sym("out_i"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("call"), "rt_win_fd_kind", sym("fd")], 0],
                vec![sym("ret"), -9]
            ],
            vec![
                sym("let"),
                vec![
                    vec![sym("h"), sym("i64"), vec![sym("call"), "rt_win_fd_to_handle", sym("fd")]],
                    vec![sym("szp"), sym("ptr"), vec![sym("alloca"), 8]]
                ],
                vec![sym("store"), sym("i64"), sym("szp"), 0, 0],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("ok"),
                            sym("i64"),
                            vec![
                                sym("zext"),
                                sym("i64"),
                                vec![
                                    sym("trunc"),
                                    sym("i32"),
                                    vec![sym("call-ext-raw"), "GetFileSizeEx", 0, sym("h"), vec![sym("ptr->i64"), sym("szp")]]
                                ]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("ok"), 0],
                        vec![sym("ret"), vec![sym("call"), "rt_pal_neg_errno"]]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("op"), sym("ptr"), vec![sym("i64->ptr"), sym("out_i")]]],
                        vec![sym("store"), sym("i64"), sym("op"), 0, vec![sym("load"), sym("i64"), sym("szp"), 0]],
                        vec![sym("store"), sym("i64"), sym("op"), 8, 33188],
                        vec![sym("store"), sym("i64"), sym("op"), 16, 0],
                        vec![sym("ret"), 0]
                    ]
                ]
            ]
        ]
    ]
}

/// Wrap Windows path operations and descriptor flags; stub unsupported calls.
// local
fn xa_air_rt_pal_win_paths_and_flags() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_pal_mkdir",
            vec![vec![sym("path"), sym("i64")], vec![sym("mode"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("ok"),
                        sym("i64"),
                        vec![
                            sym("zext"),
                            sym("i64"),
                            vec![sym("trunc"), sym("i32"), vec![sym("call-ext-raw"), "CreateDirectoryA", 0, sym("path"), 0]]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("ok"), 0],
                    vec![sym("ret"), vec![sym("call"), "rt_pal_neg_errno"]],
                    vec![sym("ret"), 0]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_unlink",
            vec![vec![sym("path"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("ok"),
                        sym("i64"),
                        vec![
                            sym("zext"),
                            sym("i64"),
                            vec![sym("trunc"), sym("i32"), vec![sym("call-ext-raw"), "DeleteFileA", 0, sym("path")]]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("ok"), 0],
                    vec![sym("ret"), vec![sym("call"), "rt_pal_neg_errno"]],
                    vec![sym("ret"), 0]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_rename",
            vec![vec![sym("src"), sym("i64")], vec![sym("dst"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("ok"),
                        sym("i64"),
                        vec![
                            sym("zext"),
                            sym("i64"),
                            vec![
                                sym("trunc"),
                                sym("i32"),
                                vec![sym("call-ext-raw"), "MoveFileExA", 0, sym("src"), sym("dst"), 1]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("ok"), 0],
                    vec![sym("ret"), vec![sym("call"), "rt_pal_neg_errno"]],
                    vec![sym("ret"), 0]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_getcwd",
            vec![vec![sym("buf"), sym("i64")], vec![sym("buflen"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("n"),
                        sym("i64"),
                        vec![
                            sym("zext"),
                            sym("i64"),
                            vec![
                                sym("trunc"),
                                sym("i32"),
                                vec![sym("call-ext-raw"), "GetCurrentDirectoryA", 0, sym("buflen"), sym("buf")]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("n"), 0],
                    vec![sym("ret"), vec![sym("call"), "rt_pal_neg_errno"]]
                ],
                vec![sym("if"), vec![sym(">="), sym("n"), sym("buflen")], vec![sym("ret"), -34]],
                vec![sym("ret"), vec![sym("+"), sym("n"), 1]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_self_exe",
            vec![vec![sym("buf"), sym("i64")], vec![sym("buflen"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("n"),
                        sym("i64"),
                        vec![
                            sym("zext"),
                            sym("i64"),
                            vec![
                                sym("trunc"),
                                sym("i32"),
                                vec![sym("call-ext-raw"), "GetModuleFileNameA", 0, 0, sym("buf"), sym("buflen")]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("n"), 0],
                    vec![sym("ret"), vec![sym("call"), "rt_pal_neg_errno"]]
                ],
                vec![sym("if"), vec![sym(">="), sym("n"), sym("buflen")], vec![sym("ret"), -34]],
                vec![sym("ret"), sym("n")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_readlink",
            vec![vec![sym("path"), sym("i64")], vec![sym("buf"), sym("i64")], vec![sym("buflen"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("ret"), -38]
        ],
        vec![
            sym("routine"),
            "rt_pal_chmod",
            vec![vec![sym("path"), sym("i64")], vec![sym("mode"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("ret"), -38]
        ],
        vec![
            sym("routine"),
            "rt_pal_fcntl_cloexec",
            vec![vec![sym("fd"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("ret"), 0]
        ],
        vec![
            sym("routine"),
            "rt_pal_pipe",
            vec![vec![sym("fds_ptr"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("ret"), -38]
        ],
        vec![
            sym("routine"),
            "rt_pal_posix_spawn",
            vec![
                vec![sym("pid_out"), sym("i64")],
                vec![sym("path"), sym("i64")],
                vec![sym("file_actions"), sym("i64")],
                vec![sym("attrp"), sym("i64")],
                vec![sym("argv"), sym("i64")],
                vec![sym("envp"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("ret"), -38]
        ],
        vec![
            sym("routine"),
            "rt_pal_fcntl_nonblock",
            vec![vec![sym("fd"), sym("i64")], vec![sym("on"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("!="), vec![sym("call"), "rt_win_fd_kind", sym("fd")], 2],
                vec![sym("ret"), -38]
            ],
            vec![
                sym("let"),
                vec![vec![sym("argp"), sym("ptr"), vec![sym("alloca"), 8]]],
                vec![sym("store"), sym("i64"), sym("argp"), 0, vec![sym("if"), vec![sym("!="), sym("on"), 0], 1, 0]],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("rc"),
                            sym("i64"),
                            vec![
                                sym("sext"),
                                sym("i64"),
                                vec![
                                    sym("trunc"),
                                    sym("i32"),
                                    vec![
                                        sym("call-ext-raw"),
                                        "ioctlsocket",
                                        0,
                                        vec![sym("call"), "rt_win_fd_to_handle", sym("fd")],
                                        2147772030,
                                        vec![sym("ptr->i64"), sym("argp")]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("rc"), 0],
                        vec![sym("ret"), vec![sym("call"), "rt_win_wsa_neg_errno"]],
                        vec![sym("ret"), 0]
                    ]
                ]
            ]
        ]
    ]
}

/// Provide clocks, RNG, process operations, and thread stack bounds.
// local
fn xa_air_rt_pal_win_process_and_threads() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_pal_clock_ns",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("fp"),
                        sym("ptr"),
                        vec![sym("i64->ptr"), vec![sym("+"), vec![sym("sym-addr"), "rt_pal_futex_table"], 1032]]
                    ],
                    vec![sym("freq"), sym("i64"), vec![sym("load"), sym("i64"), sym("fp"), 0]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("freq"), 0],
                    vec![
                        sym("let"),
                        vec![vec![sym("fbuf"), sym("ptr"), vec![sym("alloca"), 8]]],
                        vec![sym("call-ext-raw-void"), "QueryPerformanceFrequency", 0, vec![sym("ptr->i64"), sym("fbuf")]],
                        vec![sym("set!"), sym("freq"), vec![sym("load"), sym("i64"), sym("fbuf"), 0]],
                        vec![sym("if"), vec![sym("<="), sym("freq"), 0], vec![sym("set!"), sym("freq"), 10000000]],
                        vec![sym("store"), sym("i64"), sym("fp"), 0, sym("freq")]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("cbuf"), sym("ptr"), vec![sym("alloca"), 8]]],
                    vec![sym("call-ext-raw-void"), "QueryPerformanceCounter", 0, vec![sym("ptr->i64"), sym("cbuf")]],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("cnt"), sym("i64"), vec![sym("load"), sym("i64"), sym("cbuf"), 0]],
                            vec![sym("sec"), sym("i64"), vec![sym("sdiv"), sym("cnt"), sym("freq")]],
                            vec![sym("rem"), sym("i64"), vec![sym("srem"), sym("cnt"), sym("freq")]]
                        ],
                        vec![
                            sym("ret"),
                            vec![
                                sym("+"),
                                vec![sym("*"), sym("sec"), 1000000000],
                                vec![sym("sdiv"), vec![sym("*"), sym("rem"), 1000000000], sym("freq")]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_nanosleep",
            vec![vec![sym("ns"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("<="), sym("ns"), 0],
                vec![sym("progn"), vec![sym("call-ext-raw-void"), "Sleep", 0, 0], vec![sym("ret"), 0]]
            ],
            vec![
                sym("let"),
                vec![vec![sym("ms"), sym("i64"), vec![sym("sdiv"), sym("ns"), 1000000]]],
                vec![sym("if"), vec![sym("=="), sym("ms"), 0], vec![sym("set!"), sym("ms"), 1]],
                vec![
                    sym("while"),
                    vec![sym(">"), sym("ms"), 0],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("chunk"),
                                sym("i64"),
                                vec![sym("if"), vec![sym(">"), sym("ms"), 2147483647], 2147483647, sym("ms")]
                            ]
                        ],
                        vec![sym("call-ext-raw-void"), "Sleep", 0, sym("chunk")],
                        vec![sym("set!"), sym("ms"), vec![sym("-"), sym("ms"), sym("chunk")]]
                    ]
                ],
                vec![sym("ret"), 0]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_getrandom",
            vec![vec![sym("buf"), sym("i64")], vec![sym("n"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("if"), vec![sym("<"), sym("n"), 0], vec![sym("ret"), -22]],
            vec![
                sym("let"),
                vec![vec![sym("off"), sym("i64"), 0]],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("off"), sym("n")],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("rem"), sym("i64"), vec![sym("-"), sym("n"), sym("off")]],
                            vec![
                                sym("chunk"),
                                sym("i64"),
                                vec![sym("if"), vec![sym(">"), sym("rem"), 2147483647], 2147483647, sym("rem")]
                            ],
                            vec![
                                sym("st"),
                                sym("i64"),
                                vec![
                                    sym("zext"),
                                    sym("i64"),
                                    vec![
                                        sym("trunc"),
                                        sym("i32"),
                                        vec![
                                            sym("call-ext-raw"),
                                            "BCryptGenRandom",
                                            0,
                                            0,
                                            vec![sym("+"), sym("buf"), sym("off")],
                                            sym("chunk"),
                                            2
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        vec![sym("if"), vec![sym("!="), sym("st"), 0], vec![sym("ret"), -5]],
                        vec![sym("set!"), sym("off"), vec![sym("+"), sym("off"), sym("chunk")]]
                    ]
                ],
                vec![sym("ret"), sym("n")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_exit",
            vec![vec![sym("code"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![sym("call-ext-raw-void"), "ExitProcess", 0, sym("code")],
            vec![sym("ret")]
        ],
        vec![
            sym("routine"),
            "rt_pal_tid",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("ret"),
                vec![
                    sym("zext"),
                    sym("i64"),
                    vec![sym("trunc"), sym("i32"), vec![sym("call-ext-raw"), "GetCurrentThreadId", 0]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_sched_yield",
            None,
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![sym("call-ext-raw-void"), "SwitchToThread", 0],
            vec![sym("ret")]
        ],
        vec![
            sym("routine"),
            "rt_pal_stack_limit",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("lo"), sym("ptr"), vec![sym("alloca"), 8]],
                    vec![sym("hi"), sym("ptr"), vec![sym("alloca"), 8]]
                ],
                vec![sym("store"), sym("i64"), sym("lo"), 0, 0],
                vec![
                    sym("call-ext-raw-void"),
                    "GetCurrentThreadStackLimits",
                    0,
                    vec![sym("ptr->i64"), sym("lo")],
                    vec![sym("ptr->i64"), sym("hi")]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("v"), sym("i64"), vec![sym("load"), sym("i64"), sym("lo"), 0]]],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("v"), 0],
                        vec![sym("ret"), 0],
                        vec![sym("ret"), vec![sym("+"), sym("v"), 65536]]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_stack_limit_raw",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("let"),
                vec![
                    vec![sym("lo"), sym("ptr"), vec![sym("alloca"), 8]],
                    vec![sym("hi"), sym("ptr"), vec![sym("alloca"), 8]]
                ],
                vec![sym("store"), sym("i64"), sym("lo"), 0, 0],
                vec![
                    sym("call-ext-raw-void"),
                    "GetCurrentThreadStackLimits",
                    0,
                    vec![sym("ptr->i64"), sym("lo")],
                    vec![sym("ptr->i64"), sym("hi")]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("v"), sym("i64"), vec![sym("load"), sym("i64"), sym("lo"), 0]]],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("v"), 0],
                        vec![sym("ret"), 0],
                        vec![sym("ret"), vec![sym("+"), sym("v"), 65536]]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_spawn_thread",
            vec![
                vec![sym("entry"), sym("i64")],
                vec![sym("arg"), sym("i64")],
                vec![sym("sbase"), sym("i64")],
                vec![sym("ssz"), sym("i64")],
                vec![sym("tc"), sym("i64")],
                vec![sym("counted"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("ret"), -38]
        ],
        vec![
            sym("routine"),
            "rt_pal_thread_handle",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("ret"),
                vec![
                    sym("zext"),
                    sym("i64"),
                    vec![sym("trunc"), sym("i32"), vec![sym("call-ext-raw"), "GetCurrentThreadId", 0]]
                ]
            ]
        ]
    ]
}

/// Provide Win32 futex waits and wakes using SRW locks and condition variables.
// local
fn xa_air_rt_pal_win_futex() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_pal_futex_table_init",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![sym("ret"), 0]
        ],
        vec![
            sym("routine"),
            "rt_pal_futex_table_destroy",
            None,
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![sym("ret")]
        ],
        vec![
            sym("routine"),
            "rt_pal_futex_wait",
            vec![
                vec![sym("addr"), sym("i64")],
                vec![sym("expected"), sym("i64")],
                vec![sym("timeout_ns"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("if"), vec![sym("<"), sym("timeout_ns"), -1], vec![sym("ret"), -22]],
            vec![
                sym("let*"),
                vec![
                    vec![sym("tbl"), sym("i64"), vec![sym("sym-addr"), "rt_pal_futex_table"]],
                    vec![
                        sym("b"),
                        sym("i64"),
                        vec![
                            sym("and"),
                            vec![sym("xor"), vec![sym("shr"), sym("addr"), 3], vec![sym("shr"), sym("addr"), 11]],
                            63
                        ]
                    ],
                    vec![sym("srw"), sym("i64"), vec![sym("+"), sym("tbl"), vec![sym("*"), sym("b"), 8]]],
                    vec![
                        sym("cv"),
                        sym("i64"),
                        vec![sym("+"), vec![sym("+"), sym("tbl"), 512], vec![sym("*"), sym("b"), 8]]
                    ],
                    vec![
                        sym("wc"),
                        sym("ptr"),
                        vec![sym("i64->ptr"), vec![sym("+"), vec![sym("+"), sym("tbl"), 2048], vec![sym("*"), sym("b"), 8]]]
                    ]
                ],
                vec![sym("call-ext-raw-void"), "AcquireSRWLockExclusive", 0, sym("srw")],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("cur"),
                            sym("i64"),
                            vec![
                                sym("zext"),
                                sym("i64"),
                                vec![sym("load-acq"), sym("i32"), vec![sym("i64->ptr"), sym("addr")], 0]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("cur"), vec![sym("and"), sym("expected"), 4294967295]],
                        vec![
                            sym("progn"),
                            vec![sym("call-ext-raw-void"), "ReleaseSRWLockExclusive", 0, sym("srw")],
                            vec![sym("ret"), -11]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("timeout_ns"), 0],
                    vec![
                        sym("progn"),
                        vec![sym("call-ext-raw-void"), "ReleaseSRWLockExclusive", 0, sym("srw")],
                        vec![sym("ret"), -110]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("tms"), sym("i64"), 4294967295]],
                    vec![
                        sym("if"),
                        vec![sym(">"), sym("timeout_ns"), 0],
                        vec![
                            sym("if"),
                            vec![sym(">"), sym("timeout_ns"), 4294967294000000],
                            vec![sym("set!"), sym("tms"), 4294967294],
                            vec![sym("set!"), sym("tms"), vec![sym("sdiv"), vec![sym("+"), sym("timeout_ns"), 999999], 1000000]]
                        ]
                    ],
                    vec![
                        sym("store"),
                        sym("i64"),
                        sym("wc"),
                        0,
                        vec![sym("+"), vec![sym("load"), sym("i64"), sym("wc"), 0], 1]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("ok"),
                                sym("i64"),
                                vec![
                                    sym("zext"),
                                    sym("i64"),
                                    vec![
                                        sym("trunc"),
                                        sym("i32"),
                                        vec![sym("call-ext-raw"), "SleepConditionVariableSRW", 0, sym("cv"), sym("srw"), sym("tms"), 0]
                                    ]
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("ok"), 0],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("e"),
                                        sym("i64"),
                                        vec![
                                            sym("zext"),
                                            sym("i64"),
                                            vec![sym("trunc"), sym("i32"), vec![sym("call-ext-raw"), "GetLastError", 0]]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    sym("wc"),
                                    0,
                                    vec![sym("-"), vec![sym("load"), sym("i64"), sym("wc"), 0], 1]
                                ],
                                vec![sym("call-ext-raw-void"), "ReleaseSRWLockExclusive", 0, sym("srw")],
                                vec![sym("if"), vec![sym("=="), sym("e"), 1460], vec![sym("ret"), -110]],
                                vec![sym("ret"), vec![sym("-"), 0, vec![sym("call"), "rt_pal_map_os_errno", sym("e")]]]
                            ]
                        ],
                        vec![
                            sym("store"),
                            sym("i64"),
                            sym("wc"),
                            0,
                            vec![sym("-"), vec![sym("load"), sym("i64"), sym("wc"), 0], 1]
                        ],
                        vec![sym("call-ext-raw-void"), "ReleaseSRWLockExclusive", 0, sym("srw")],
                        vec![sym("ret"), 0]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_futex_wake",
            vec![vec![sym("addr"), sym("i64")], vec![sym("count"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("if"), vec![sym("<="), sym("count"), 0], vec![sym("ret"), 0]],
            vec![
                sym("let*"),
                vec![
                    vec![sym("tbl"), sym("i64"), vec![sym("sym-addr"), "rt_pal_futex_table"]],
                    vec![
                        sym("b"),
                        sym("i64"),
                        vec![
                            sym("and"),
                            vec![sym("xor"), vec![sym("shr"), sym("addr"), 3], vec![sym("shr"), sym("addr"), 11]],
                            63
                        ]
                    ],
                    vec![sym("srw"), sym("i64"), vec![sym("+"), sym("tbl"), vec![sym("*"), sym("b"), 8]]],
                    vec![
                        sym("cv"),
                        sym("i64"),
                        vec![sym("+"), vec![sym("+"), sym("tbl"), 512], vec![sym("*"), sym("b"), 8]]
                    ],
                    vec![
                        sym("wc"),
                        sym("ptr"),
                        vec![sym("i64->ptr"), vec![sym("+"), vec![sym("+"), sym("tbl"), 2048], vec![sym("*"), sym("b"), 8]]]
                    ]
                ],
                vec![sym("call-ext-raw-void"), "AcquireSRWLockExclusive", 0, sym("srw")],
                vec![
                    sym("let"),
                    vec![vec![sym("w"), sym("i64"), vec![sym("load"), sym("i64"), sym("wc"), 0]]],
                    vec![
                        sym("if"),
                        vec![sym(">"), sym("w"), 0],
                        vec![sym("call-ext-raw-void"), "WakeAllConditionVariable", 0, sym("cv")]
                    ],
                    vec![sym("call-ext-raw-void"), "ReleaseSRWLockExclusive", 0, sym("srw")],
                    vec![
                        sym("if"),
                        vec![sym("<"), sym("w"), sym("count")],
                        vec![sym("ret"), sym("w")],
                        vec![sym("ret"), sym("count")]
                    ]
                ]
            ]
        ]
    ]
}

/// Initialize Winsock and translate PAL socket handles, addresses, and flags.
// local
fn xa_air_rt_pal_win_socket_helpers() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_win_wsa_ensure",
            None,
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("tbl"), sym("i64"), vec![sym("sym-addr"), "rt_pal_futex_table"]],
                    vec![sym("sp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("tbl"), 1040]]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("load-acq"), sym("i64"), sym("sp"), 0], 0],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("wsa"), sym("ptr"), vec![sym("alloca"), 408]],
                            vec![
                                sym("rc"),
                                sym("i64"),
                                vec![
                                    sym("sext"),
                                    sym("i64"),
                                    vec![
                                        sym("trunc"),
                                        sym("i32"),
                                        vec![sym("call-ext-raw"), "WSAStartup", 0, 514, vec![sym("ptr->i64"), sym("wsa")]]
                                    ]
                                ]
                            ]
                        ],
                        vec![sym("if"), vec![sym("=="), sym("rc"), 0], vec![sym("store-rel"), sym("i64"), sym("sp"), 0, 1]]
                    ]
                ]
            ],
            vec![sym("ret")]
        ],
        vec![
            sym("routine"),
            "rt_win_wsa_neg_errno",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("e"),
                        sym("i64"),
                        vec![
                            sym("zext"),
                            sym("i64"),
                            vec![sym("trunc"), sym("i32"), vec![sym("call-ext-raw"), "WSAGetLastError", 0]]
                        ]
                    ]
                ],
                vec![sym("ret"), vec![sym("-"), 0, vec![sym("call"), "rt_pal_map_os_errno", sym("e")]]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_win_sock_of",
            vec![vec![sym("fd"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("if"),
                vec![sym("!="), vec![sym("call"), "rt_win_fd_kind", sym("fd")], 2],
                vec![sym("ret"), -1]
            ],
            vec![sym("ret"), vec![sym("call"), "rt_win_fd_to_handle", sym("fd")]]
        ],
        vec![
            sym("routine"),
            "rt_win_sa_in",
            vec![vec![sym("addr"), sym("i64")], vec![sym("len"), sym("i64")], vec![sym("tmp"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("if"),
                vec![
                    sym("or"),
                    vec![sym("=="), sym("addr"), 0],
                    vec![sym("<"), sym("len"), 2],
                    vec![sym(">"), sym("len"), 128]
                ],
                vec![sym("ret"), sym("addr")]
            ],
            vec![
                sym("memcpy"),
                vec![sym("i64->ptr"), sym("tmp")],
                vec![sym("i64->ptr"), sym("addr")],
                sym("len")
            ],
            vec![
                sym("if"),
                vec![
                    sym("=="),
                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i16"), vec![sym("i64->ptr"), sym("tmp")], 0]],
                    10
                ],
                vec![
                    sym("store"),
                    sym("i16"),
                    vec![sym("i64->ptr"), sym("tmp")],
                    0,
                    vec![sym("trunc"), sym("i16"), 23]
                ]
            ],
            vec![sym("ret"), sym("tmp")]
        ],
        vec![
            sym("routine"),
            "rt_win_sa_out",
            vec![vec![sym("addr"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("if"),
                vec![sym("!="), sym("addr"), 0],
                vec![
                    sym("if"),
                    vec![
                        sym("=="),
                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i16"), vec![sym("i64->ptr"), sym("addr")], 0]],
                        23
                    ],
                    vec![
                        sym("store"),
                        sym("i16"),
                        vec![sym("i64->ptr"), sym("addr")],
                        0,
                        vec![sym("trunc"), sym("i16"), 10]
                    ]
                ]
            ],
            vec![sym("ret")]
        ],
        vec![
            sym("routine"),
            "rt_win_msg_flags",
            vec![vec![sym("fl"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("let"),
                vec![vec![sym("w"), sym("i64"), vec![sym("and"), sym("fl"), 3]]],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("fl"), 256], 0],
                    vec![sym("set!"), sym("w"), vec![sym("or"), sym("w"), 8]]
                ],
                vec![sym("ret"), sym("w")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_win_sock_ready",
            vec![vec![sym("s"), sym("i64")], vec![sym("want"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("p"), sym("ptr"), vec![sym("alloca"), 16]]],
                vec![sym("store"), sym("i64"), sym("p"), 0, sym("s")],
                vec![sym("store"), sym("i16"), sym("p"), 8, vec![sym("trunc"), sym("i16"), sym("want")]],
                vec![sym("store"), sym("i16"), sym("p"), 10, vec![sym("trunc"), sym("i16"), 0]],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("rc"),
                            sym("i64"),
                            vec![
                                sym("sext"),
                                sym("i64"),
                                vec![
                                    sym("trunc"),
                                    sym("i32"),
                                    vec![sym("call-ext-raw"), "WSAPoll", 0, vec![sym("ptr->i64"), sym("p")], 1, 0]
                                ]
                            ]
                        ]
                    ],
                    vec![sym("if"), vec![sym(">"), sym("rc"), 0], vec![sym("ret"), 1], vec![sym("ret"), 0]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_win_sock_flags",
            vec![vec![sym("s"), sym("i64")], vec![sym("fl"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("!="), vec![sym("and"), sym("fl"), 2048], 0],
                vec![
                    sym("let"),
                    vec![vec![sym("argp"), sym("ptr"), vec![sym("alloca"), 8]]],
                    vec![sym("store"), sym("i64"), sym("argp"), 0, 1],
                    vec![
                        sym("call-ext-raw-void"),
                        "ioctlsocket",
                        0,
                        sym("s"),
                        2147772030,
                        vec![sym("ptr->i64"), sym("argp")]
                    ]
                ]
            ],
            vec![sym("ret")]
        ]
    ]
}

/// Provide Winsock connection setup and datagram I/O.
// local
fn xa_air_rt_pal_win_socket_io() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_pal_socket",
            vec![
                vec![sym("domain"), sym("i64")],
                vec![sym("stype"), sym("i64")],
                vec![sym("proto"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("call-void"), "rt_win_wsa_ensure"],
            vec![
                sym("let*"),
                vec![
                    vec![sym("wd"), sym("i64"), vec![sym("if"), vec![sym("=="), sym("domain"), 10], 23, sym("domain")]],
                    vec![
                        sym("s"),
                        sym("i64"),
                        vec![sym("call-ext-raw"), "socket", 0, sym("wd"), vec![sym("and"), sym("stype"), 15], sym("proto")]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("s"), -1],
                    vec![sym("ret"), vec![sym("call"), "rt_win_wsa_neg_errno"]]
                ],
                vec![sym("call-void"), "rt_win_sock_flags", sym("s"), sym("stype")],
                vec![
                    sym("let"),
                    vec![vec![sym("fd"), sym("i64"), vec![sym("call"), "rt_win_fd_alloc", sym("s"), 2]]],
                    vec![
                        sym("if"),
                        vec![sym("<"), sym("fd"), 0],
                        vec![sym("call-ext-raw-void"), "closesocket", 0, sym("s")]
                    ],
                    vec![sym("ret"), sym("fd")]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_bind",
            vec![vec![sym("fd"), sym("i64")], vec![sym("addr"), sym("i64")], vec![sym("addrlen"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("s"), sym("i64"), vec![sym("call"), "rt_win_sock_of", sym("fd")]],
                    vec![sym("tmp"), sym("ptr"), vec![sym("alloca"), 128]]
                ],
                vec![sym("if"), vec![sym("=="), sym("s"), -1], vec![sym("ret"), -88]],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("rc"),
                            sym("i64"),
                            vec![
                                sym("sext"),
                                sym("i64"),
                                vec![
                                    sym("trunc"),
                                    sym("i32"),
                                    vec![
                                        sym("call-ext-raw"),
                                        "bind",
                                        0,
                                        sym("s"),
                                        vec![sym("call"), "rt_win_sa_in", sym("addr"), sym("addrlen"), vec![sym("ptr->i64"), sym("tmp")]],
                                        sym("addrlen")
                                    ]
                                ]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("<"), sym("rc"), 0],
                        vec![sym("ret"), vec![sym("call"), "rt_win_wsa_neg_errno"]],
                        vec![sym("ret"), 0]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_listen",
            vec![vec![sym("fd"), sym("i64")], vec![sym("backlog"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("s"), sym("i64"), vec![sym("call"), "rt_win_sock_of", sym("fd")]]],
                vec![sym("if"), vec![sym("=="), sym("s"), -1], vec![sym("ret"), -88]],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("rc"),
                            sym("i64"),
                            vec![
                                sym("sext"),
                                sym("i64"),
                                vec![sym("trunc"), sym("i32"), vec![sym("call-ext-raw"), "listen", 0, sym("s"), sym("backlog")]]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("<"), sym("rc"), 0],
                        vec![sym("ret"), vec![sym("call"), "rt_win_wsa_neg_errno"]],
                        vec![sym("ret"), 0]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_accept",
            vec![
                vec![sym("fd"), sym("i64")],
                vec![sym("addr"), sym("i64")],
                vec![sym("addrlen_ptr"), sym("i64")],
                vec![sym("flags"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("ls"), sym("i64"), vec![sym("call"), "rt_win_sock_of", sym("fd")]]],
                vec![sym("if"), vec![sym("=="), sym("ls"), -1], vec![sym("ret"), -88]],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("s"),
                            sym("i64"),
                            vec![sym("call-ext-raw"), "accept", 0, sym("ls"), sym("addr"), sym("addrlen_ptr")]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("s"), -1],
                        vec![sym("ret"), vec![sym("call"), "rt_win_wsa_neg_errno"]]
                    ],
                    vec![sym("call-void"), "rt_win_sa_out", sym("addr")],
                    vec![sym("call-void"), "rt_win_sock_flags", sym("s"), sym("flags")],
                    vec![
                        sym("let"),
                        vec![vec![sym("nfd"), sym("i64"), vec![sym("call"), "rt_win_fd_alloc", sym("s"), 2]]],
                        vec![
                            sym("if"),
                            vec![sym("<"), sym("nfd"), 0],
                            vec![sym("call-ext-raw-void"), "closesocket", 0, sym("s")]
                        ],
                        vec![sym("ret"), sym("nfd")]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_connect",
            vec![vec![sym("fd"), sym("i64")], vec![sym("addr"), sym("i64")], vec![sym("addrlen"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("s"), sym("i64"), vec![sym("call"), "rt_win_sock_of", sym("fd")]],
                    vec![sym("tmp"), sym("ptr"), vec![sym("alloca"), 128]]
                ],
                vec![sym("if"), vec![sym("=="), sym("s"), -1], vec![sym("ret"), -88]],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("rc"),
                            sym("i64"),
                            vec![
                                sym("sext"),
                                sym("i64"),
                                vec![
                                    sym("trunc"),
                                    sym("i32"),
                                    vec![
                                        sym("call-ext-raw"),
                                        "connect",
                                        0,
                                        sym("s"),
                                        vec![sym("call"), "rt_win_sa_in", sym("addr"), sym("addrlen"), vec![sym("ptr->i64"), sym("tmp")]],
                                        sym("addrlen")
                                    ]
                                ]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("<"), sym("rc"), 0],
                        vec![sym("ret"), vec![sym("call"), "rt_win_wsa_neg_errno"]],
                        vec![sym("ret"), 0]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_sendto",
            vec![
                vec![sym("fd"), sym("i64")],
                vec![sym("buf"), sym("i64")],
                vec![sym("n"), sym("i64")],
                vec![sym("flags"), sym("i64")],
                vec![sym("addr"), sym("i64")],
                vec![sym("addrlen"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("if"), vec![sym("<"), sym("n"), 0], vec![sym("ret"), -22]],
            vec![
                sym("let"),
                vec![
                    vec![sym("s"), sym("i64"), vec![sym("call"), "rt_win_sock_of", sym("fd")]],
                    vec![sym("tmp"), sym("ptr"), vec![sym("alloca"), 128]],
                    vec![sym("cnt"), sym("i64"), sym("n")]
                ],
                vec![sym("if"), vec![sym("=="), sym("s"), -1], vec![sym("ret"), -88]],
                vec![sym("if"), vec![sym(">"), sym("cnt"), 2147483647], vec![sym("set!"), sym("cnt"), 2147483647]],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("flags"), 64], 0],
                    vec![
                        sym("if"),
                        vec![sym("=="), vec![sym("call"), "rt_win_sock_ready", sym("s"), 16], 0],
                        vec![sym("ret"), -11]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("rc"),
                            sym("i64"),
                            vec![
                                sym("sext"),
                                sym("i64"),
                                vec![
                                    sym("trunc"),
                                    sym("i32"),
                                    vec![
                                        sym("call-ext-raw"),
                                        "sendto",
                                        0,
                                        sym("s"),
                                        sym("buf"),
                                        sym("cnt"),
                                        vec![sym("call"), "rt_win_msg_flags", sym("flags")],
                                        vec![sym("call"), "rt_win_sa_in", sym("addr"), sym("addrlen"), vec![sym("ptr->i64"), sym("tmp")]],
                                        sym("addrlen")
                                    ]
                                ]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("<"), sym("rc"), 0],
                        vec![sym("ret"), vec![sym("call"), "rt_win_wsa_neg_errno"]],
                        vec![sym("ret"), sym("rc")]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_recvfrom",
            vec![
                vec![sym("fd"), sym("i64")],
                vec![sym("buf"), sym("i64")],
                vec![sym("n"), sym("i64")],
                vec![sym("flags"), sym("i64")],
                vec![sym("addr"), sym("i64")],
                vec![sym("addrlen_ptr"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("if"), vec![sym("<"), sym("n"), 0], vec![sym("ret"), -22]],
            vec![
                sym("let"),
                vec![
                    vec![sym("s"), sym("i64"), vec![sym("call"), "rt_win_sock_of", sym("fd")]],
                    vec![sym("cnt"), sym("i64"), sym("n")]
                ],
                vec![sym("if"), vec![sym("=="), sym("s"), -1], vec![sym("ret"), -88]],
                vec![sym("if"), vec![sym(">"), sym("cnt"), 2147483647], vec![sym("set!"), sym("cnt"), 2147483647]],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("flags"), 64], 0],
                    vec![
                        sym("if"),
                        vec![sym("=="), vec![sym("call"), "rt_win_sock_ready", sym("s"), 256], 0],
                        vec![sym("ret"), -11]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("rc"),
                            sym("i64"),
                            vec![
                                sym("sext"),
                                sym("i64"),
                                vec![
                                    sym("trunc"),
                                    sym("i32"),
                                    vec![
                                        sym("call-ext-raw"),
                                        "recvfrom",
                                        0,
                                        sym("s"),
                                        sym("buf"),
                                        sym("cnt"),
                                        vec![sym("call"), "rt_win_msg_flags", sym("flags")],
                                        sym("addr"),
                                        sym("addrlen_ptr")
                                    ]
                                ]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("<"), sym("rc"), 0],
                        vec![sym("ret"), vec![sym("call"), "rt_win_wsa_neg_errno"]]
                    ],
                    vec![sym("call-void"), "rt_win_sa_out", sym("addr")],
                    vec![sym("ret"), sym("rc")]
                ]
            ]
        ]
    ]
}

/// Translate socket options and provide option access and shutdown.
// local
fn xa_air_rt_pal_win_socket_options() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_win_sol_opt",
            vec![vec![sym("opt"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![sym("if"), vec![sym("=="), sym("opt"), 2], vec![sym("ret"), 4]],
            vec![sym("if"), vec![sym("=="), sym("opt"), 3], vec![sym("ret"), 4104]],
            vec![sym("if"), vec![sym("=="), sym("opt"), 4], vec![sym("ret"), 4103]],
            vec![sym("if"), vec![sym("=="), sym("opt"), 6], vec![sym("ret"), 32]],
            vec![sym("if"), vec![sym("=="), sym("opt"), 7], vec![sym("ret"), 4097]],
            vec![sym("if"), vec![sym("=="), sym("opt"), 8], vec![sym("ret"), 4098]],
            vec![sym("if"), vec![sym("=="), sym("opt"), 9], vec![sym("ret"), 8]],
            vec![sym("if"), vec![sym("=="), sym("opt"), 13], vec![sym("ret"), 128]],
            vec![sym("if"), vec![sym("=="), sym("opt"), 20], vec![sym("ret"), 4102]],
            vec![sym("if"), vec![sym("=="), sym("opt"), 21], vec![sym("ret"), 4101]],
            vec![sym("ret"), -1]
        ],
        vec![
            sym("routine"),
            "rt_pal_setsockopt",
            vec![
                vec![sym("fd"), sym("i64")],
                vec![sym("level"), sym("i64")],
                vec![sym("optname"), sym("i64")],
                vec![sym("optval"), sym("i64")],
                vec![sym("optlen"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("s"), sym("i64"), vec![sym("call"), "rt_win_sock_of", sym("fd")]],
                    vec![sym("wl"), sym("i64"), sym("level")],
                    vec![sym("wo"), sym("i64"), sym("optname")],
                    vec![sym("vp"), sym("i64"), sym("optval")],
                    vec![sym("vl"), sym("i64"), sym("optlen")],
                    vec![sym("tmp"), sym("ptr"), vec![sym("alloca"), 16]]
                ],
                vec![sym("if"), vec![sym("=="), sym("s"), -1], vec![sym("ret"), -88]],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("level"), 1],
                    vec![
                        sym("progn"),
                        vec![sym("set!"), sym("wl"), 65535],
                        vec![sym("set!"), sym("wo"), vec![sym("call"), "rt_win_sol_opt", sym("optname")]],
                        vec![sym("if"), vec![sym("<"), sym("wo"), 0], vec![sym("ret"), -92]],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("or"), vec![sym("=="), sym("optname"), 20], vec![sym("=="), sym("optname"), 21]],
                                vec![sym(">="), sym("optlen"), 16]
                            ],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("tv"), sym("ptr"), vec![sym("i64->ptr"), sym("optval")]],
                                    vec![
                                        sym("ms"),
                                        sym("i64"),
                                        vec![
                                            sym("+"),
                                            vec![sym("*"), vec![sym("load"), sym("i64"), sym("tv"), 0], 1000],
                                            vec![sym("sdiv"), vec![sym("load"), sym("i64"), sym("tv"), 8], 1000]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("and"),
                                        vec![sym("=="), sym("ms"), 0],
                                        vec![sym(">"), vec![sym("load"), sym("i64"), sym("tv"), 8], 0]
                                    ],
                                    vec![sym("set!"), sym("ms"), 1]
                                ],
                                vec![sym("store"), sym("i32"), sym("tmp"), 0, vec![sym("trunc"), sym("i32"), sym("ms")]],
                                vec![sym("set!"), sym("vp"), vec![sym("ptr->i64"), sym("tmp")]],
                                vec![sym("set!"), sym("vl"), 4]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("and"), vec![sym("=="), sym("optname"), 13], vec![sym(">="), sym("optlen"), 8]],
                            vec![
                                sym("let"),
                                vec![vec![sym("lp"), sym("ptr"), vec![sym("i64->ptr"), sym("optval")]]],
                                vec![
                                    sym("store"),
                                    sym("i16"),
                                    sym("tmp"),
                                    0,
                                    vec![sym("trunc"), sym("i16"), vec![sym("load"), sym("i32"), sym("lp"), 0]]
                                ],
                                vec![
                                    sym("store"),
                                    sym("i16"),
                                    sym("tmp"),
                                    2,
                                    vec![sym("trunc"), sym("i16"), vec![sym("load"), sym("i32"), sym("lp"), 4]]
                                ],
                                vec![sym("set!"), sym("vp"), vec![sym("ptr->i64"), sym("tmp")]],
                                vec![sym("set!"), sym("vl"), 4]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("and"), vec![sym("=="), sym("level"), 41], vec![sym("=="), sym("optname"), 26]],
                    vec![sym("set!"), sym("wo"), 27]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("rc"),
                            sym("i64"),
                            vec![
                                sym("sext"),
                                sym("i64"),
                                vec![
                                    sym("trunc"),
                                    sym("i32"),
                                    vec![sym("call-ext-raw"), "setsockopt", 0, sym("s"), sym("wl"), sym("wo"), sym("vp"), sym("vl")]
                                ]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("<"), sym("rc"), 0],
                        vec![sym("ret"), vec![sym("call"), "rt_win_wsa_neg_errno"]],
                        vec![sym("ret"), 0]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_getsockopt",
            vec![
                vec![sym("fd"), sym("i64")],
                vec![sym("level"), sym("i64")],
                vec![sym("optname"), sym("i64")],
                vec![sym("optval"), sym("i64")],
                vec![sym("optlen_ptr"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("s"), sym("i64"), vec![sym("call"), "rt_win_sock_of", sym("fd")]],
                    vec![sym("wl"), sym("i64"), sym("level")],
                    vec![sym("wo"), sym("i64"), sym("optname")]
                ],
                vec![sym("if"), vec![sym("=="), sym("s"), -1], vec![sym("ret"), -88]],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("level"), 1],
                    vec![
                        sym("progn"),
                        vec![sym("set!"), sym("wl"), 65535],
                        vec![sym("set!"), sym("wo"), vec![sym("call"), "rt_win_sol_opt", sym("optname")]],
                        vec![sym("if"), vec![sym("<"), sym("wo"), 0], vec![sym("ret"), -92]]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("and"), vec![sym("=="), sym("level"), 41], vec![sym("=="), sym("optname"), 26]],
                    vec![sym("set!"), sym("wo"), 27]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("rc"),
                            sym("i64"),
                            vec![
                                sym("sext"),
                                sym("i64"),
                                vec![
                                    sym("trunc"),
                                    sym("i32"),
                                    vec![
                                        sym("call-ext-raw"),
                                        "getsockopt",
                                        0,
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
                    vec![
                        sym("if"),
                        vec![sym("<"), sym("rc"), 0],
                        vec![sym("ret"), vec![sym("call"), "rt_win_wsa_neg_errno"]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("and"), vec![sym("=="), sym("level"), 1], vec![sym("=="), sym("optname"), 4]],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("ev"),
                                    sym("i64"),
                                    vec![
                                        sym("zext"),
                                        sym("i64"),
                                        vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("optval")], 0]
                                    ]
                                ]
                            ],
                            vec![
                                sym("store"),
                                sym("i32"),
                                vec![sym("i64->ptr"), sym("optval")],
                                0,
                                vec![sym("trunc"), sym("i32"), vec![sym("call"), "rt_pal_map_os_errno", sym("ev")]]
                            ]
                        ]
                    ],
                    vec![sym("ret"), 0]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_getsockname",
            vec![
                vec![sym("fd"), sym("i64")],
                vec![sym("addr"), sym("i64")],
                vec![sym("addrlen_ptr"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("s"), sym("i64"), vec![sym("call"), "rt_win_sock_of", sym("fd")]]],
                vec![sym("if"), vec![sym("=="), sym("s"), -1], vec![sym("ret"), -88]],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("rc"),
                            sym("i64"),
                            vec![
                                sym("sext"),
                                sym("i64"),
                                vec![
                                    sym("trunc"),
                                    sym("i32"),
                                    vec![sym("call-ext-raw"), "getsockname", 0, sym("s"), sym("addr"), sym("addrlen_ptr")]
                                ]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("<"), sym("rc"), 0],
                        vec![sym("ret"), vec![sym("call"), "rt_win_wsa_neg_errno"]]
                    ],
                    vec![sym("call-void"), "rt_win_sa_out", sym("addr")],
                    vec![sym("ret"), 0]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_getpeername",
            vec![
                vec![sym("fd"), sym("i64")],
                vec![sym("addr"), sym("i64")],
                vec![sym("addrlen_ptr"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("s"), sym("i64"), vec![sym("call"), "rt_win_sock_of", sym("fd")]]],
                vec![sym("if"), vec![sym("=="), sym("s"), -1], vec![sym("ret"), -88]],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("rc"),
                            sym("i64"),
                            vec![
                                sym("sext"),
                                sym("i64"),
                                vec![
                                    sym("trunc"),
                                    sym("i32"),
                                    vec![sym("call-ext-raw"), "getpeername", 0, sym("s"), sym("addr"), sym("addrlen_ptr")]
                                ]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("<"), sym("rc"), 0],
                        vec![sym("ret"), vec![sym("call"), "rt_win_wsa_neg_errno"]]
                    ],
                    vec![sym("call-void"), "rt_win_sa_out", sym("addr")],
                    vec![sym("ret"), 0]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_shutdown",
            vec![vec![sym("fd"), sym("i64")], vec![sym("how"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("s"), sym("i64"), vec![sym("call"), "rt_win_sock_of", sym("fd")]]],
                vec![sym("if"), vec![sym("=="), sym("s"), -1], vec![sym("ret"), -88]],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("rc"),
                            sym("i64"),
                            vec![
                                sym("sext"),
                                sym("i64"),
                                vec![sym("trunc"), sym("i32"), vec![sym("call-ext-raw"), "shutdown", 0, sym("s"), sym("how")]]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("<"), sym("rc"), 0],
                        vec![sym("ret"), vec![sym("call"), "rt_win_wsa_neg_errno"]],
                        vec![sym("ret"), 0]
                    ]
                ]
            ]
        ]
    ]
}

/// Translate poll event masks and poll Win32 sockets.
// local
fn xa_air_rt_pal_win_poll() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_win_poll_rev",
            vec![vec![sym("w"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("let"),
                vec![vec![sym("r"), sym("i64"), 0]],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("w"), 768], 0],
                    vec![sym("set!"), sym("r"), vec![sym("or"), sym("r"), 1]]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("w"), 1024], 0],
                    vec![sym("set!"), sym("r"), vec![sym("or"), sym("r"), 2]]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("w"), 48], 0],
                    vec![sym("set!"), sym("r"), vec![sym("or"), sym("r"), 4]]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("w"), 1], 0],
                    vec![sym("set!"), sym("r"), vec![sym("or"), sym("r"), 8]]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("w"), 2], 0],
                    vec![sym("set!"), sym("r"), vec![sym("or"), sym("r"), 16]]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("w"), 4], 0],
                    vec![sym("set!"), sym("r"), vec![sym("or"), sym("r"), 32]]
                ],
                vec![sym("ret"), sym("r")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_poll",
            vec![
                vec![sym("fds"), sym("i64")],
                vec![sym("nfds"), sym("i64")],
                vec![sym("timeout_ms"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("or"), vec![sym("<"), sym("nfds"), 0], vec![sym(">"), sym("nfds"), 64]],
                vec![sym("ret"), -22]
            ],
            vec![
                sym("let"),
                vec![
                    vec![sym("wp"), sym("ptr"), vec![sym("alloca"), 1024]],
                    vec![sym("i"), sym("i64"), 0],
                    vec![sym("nsock"), sym("i64"), 0],
                    vec![sym("nready"), sym("i64"), 0]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("i"), sym("nfds")],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("lp"),
                                sym("ptr"),
                                vec![sym("i64->ptr"), vec![sym("+"), sym("fds"), vec![sym("*"), sym("i"), 8]]]
                            ],
                            vec![
                                sym("fd"),
                                sym("i64"),
                                vec![sym("sext"), sym("i64"), vec![sym("load"), sym("i32"), sym("lp"), 0]]
                            ],
                            vec![
                                sym("ev"),
                                sym("i64"),
                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i16"), sym("lp"), 4]]
                            ],
                            vec![
                                sym("wq"),
                                sym("ptr"),
                                vec![
                                    sym("i64->ptr"),
                                    vec![sym("+"), vec![sym("ptr->i64"), sym("wp")], vec![sym("*"), sym("i"), 16]]
                                ]
                            ]
                        ],
                        vec![sym("store"), sym("i16"), sym("lp"), 6, vec![sym("trunc"), sym("i16"), 0]],
                        vec![sym("store"), sym("i64"), sym("wq"), 0, -1],
                        vec![sym("store"), sym("i16"), sym("wq"), 8, vec![sym("trunc"), sym("i16"), 0]],
                        vec![sym("store"), sym("i16"), sym("wq"), 10, vec![sym("trunc"), sym("i16"), 0]],
                        vec![
                            sym("if"),
                            vec![sym(">="), sym("fd"), 0],
                            vec![
                                sym("let"),
                                vec![vec![sym("k"), sym("i64"), vec![sym("call"), "rt_win_fd_kind", sym("fd")]]],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("k"), 2],
                                    vec![
                                        sym("let"),
                                        vec![vec![sym("wev"), sym("i64"), 0]],
                                        vec![
                                            sym("if"),
                                            vec![sym("!="), vec![sym("and"), sym("ev"), 1], 0],
                                            vec![sym("set!"), sym("wev"), vec![sym("or"), sym("wev"), 256]]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("!="), vec![sym("and"), sym("ev"), 4], 0],
                                            vec![sym("set!"), sym("wev"), vec![sym("or"), sym("wev"), 16]]
                                        ],
                                        vec![sym("store"), sym("i64"), sym("wq"), 0, vec![sym("call"), "rt_win_fd_to_handle", sym("fd")]],
                                        vec![sym("store"), sym("i16"), sym("wq"), 8, vec![sym("trunc"), sym("i16"), sym("wev")]],
                                        vec![sym("set!"), sym("nsock"), vec![sym("+"), sym("nsock"), 1]]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), sym("k"), 0],
                                        vec![
                                            sym("progn"),
                                            vec![sym("store"), sym("i16"), sym("lp"), 6, vec![sym("trunc"), sym("i16"), 32]],
                                            vec![sym("set!"), sym("nready"), vec![sym("+"), sym("nready"), 1]]
                                        ],
                                        vec![
                                            sym("let"),
                                            vec![vec![sym("rv"), sym("i64"), vec![sym("and"), sym("ev"), 5]]],
                                            vec![
                                                sym("if"),
                                                vec![sym("!="), sym("rv"), 0],
                                                vec![
                                                    sym("progn"),
                                                    vec![sym("store"), sym("i16"), sym("lp"), 6, vec![sym("trunc"), sym("i16"), sym("rv")]],
                                                    vec![sym("set!"), sym("nready"), vec![sym("+"), sym("nready"), 1]]
                                                ]
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("nsock"), 0],
                    vec![
                        sym("progn"),
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("nready"), 0],
                            vec![
                                sym("if"),
                                vec![sym(">"), sym("timeout_ms"), 0],
                                vec![sym("call-ext-raw-void"), "Sleep", 0, sym("timeout_ms")],
                                vec![
                                    sym("if"),
                                    vec![sym("<"), sym("timeout_ms"), 0],
                                    vec![sym("call-ext-raw-void"), "Sleep", 0, 4294967295]
                                ]
                            ]
                        ],
                        vec![sym("ret"), sym("nready")]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("rc"),
                            sym("i64"),
                            vec![
                                sym("sext"),
                                sym("i64"),
                                vec![
                                    sym("trunc"),
                                    sym("i32"),
                                    vec![
                                        sym("call-ext-raw"),
                                        "WSAPoll",
                                        0,
                                        vec![sym("ptr->i64"), sym("wp")],
                                        sym("nfds"),
                                        vec![sym("if"), vec![sym(">"), sym("nready"), 0], 0, sym("timeout_ms")]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("<"), sym("rc"), 0],
                        vec![sym("ret"), vec![sym("call"), "rt_win_wsa_neg_errno"]]
                    ],
                    vec![sym("set!"), sym("i"), 0],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("i"), sym("nfds")],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("wq"),
                                    sym("ptr"),
                                    vec![
                                        sym("i64->ptr"),
                                        vec![sym("+"), vec![sym("ptr->i64"), sym("wp")], vec![sym("*"), sym("i"), 16]]
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("!="), vec![sym("load"), sym("i64"), sym("wq"), 0], -1],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("lr"),
                                            sym("i64"),
                                            vec![
                                                sym("call"),
                                                "rt_win_poll_rev",
                                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i16"), sym("wq"), 10]]
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), sym("lr"), 0],
                                        vec![
                                            sym("progn"),
                                            vec![
                                                sym("store"),
                                                sym("i16"),
                                                vec![sym("i64->ptr"), vec![sym("+"), sym("fds"), vec![sym("*"), sym("i"), 8]]],
                                                6,
                                                vec![sym("trunc"), sym("i16"), sym("lr")]
                                            ],
                                            vec![sym("set!"), sym("nready"), vec![sym("+"), sym("nready"), 1]]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                    ],
                    vec![sym("ret"), sym("nready")]
                ]
            ]
        ]
    ]
}

/// Bridge the legacy Linux syscall surface or report unsupported calls.
// local
fn xa_air_rt_pal_win_compat() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_pal_sys_mmap",
            vec![
                vec![sym("addr"), sym("i64")],
                vec![sym("sz"), sym("i64")],
                vec![sym("prot"), sym("i64")],
                vec![sym("flags"), sym("i64")],
                vec![sym("fd"), sym("i64")],
                vec![sym("off"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("!="), vec![sym("and"), sym("flags"), 32], 0],
                vec![sym("ret"), vec![sym("call"), "rt_pal_mmap_anon", sym("sz")]]
            ],
            vec![sym("ret"), -38]
        ],
        vec![
            sym("routine"),
            "rt_pal_sys_openat",
            vec![
                vec![sym("dirfd"), sym("i64")],
                vec![sym("path"), sym("i64")],
                vec![sym("lfl"), sym("i64")],
                vec![sym("mode"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("pf"), sym("i64"), vec![sym("and"), sym("lfl"), 3]]],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("lfl"), 64], 0],
                    vec![sym("set!"), sym("pf"), vec![sym("or"), sym("pf"), 4]]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("lfl"), 512], 0],
                    vec![sym("set!"), sym("pf"), vec![sym("or"), sym("pf"), 8]]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("lfl"), 1024], 0],
                    vec![sym("set!"), sym("pf"), vec![sym("or"), sym("pf"), 16]]
                ],
                vec![sym("ret"), vec![sym("call"), "rt_pal_open", sym("path"), sym("pf"), sym("mode")]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_sys_getrandom",
            vec![vec![sym("buf"), sym("i64")], vec![sym("n"), sym("i64")], vec![sym("flags"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("ret"), vec![sym("call"), "rt_pal_getrandom", sym("buf"), sym("n")]]
        ],
        vec![
            sym("routine"),
            "rt_win_ft_sum_ns",
            vec![vec![sym("kp"), sym("i64")], vec![sym("up"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("ret"),
                vec![
                    sym("*"),
                    vec![
                        sym("+"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("kp")], 0],
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("up")], 0]
                    ],
                    100
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_sys_clock_gettime",
            vec![vec![sym("clk"), sym("i64")], vec![sym("ts_i"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("ns"), sym("i64"), 0], vec![sym("fb"), sym("ptr"), vec![sym("alloca"), 32]]],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("=="), sym("clk"), 0], vec![sym("=="), sym("clk"), 5]],
                    vec![
                        sym("progn"),
                        vec![
                            sym("call-ext-raw-void"),
                            "GetSystemTimePreciseAsFileTime",
                            0,
                            vec![sym("ptr->i64"), sym("fb")]
                        ],
                        vec![
                            sym("set!"),
                            sym("ns"),
                            vec![sym("*"), vec![sym("-"), vec![sym("load"), sym("i64"), sym("fb"), 0], 116444736000000000], 100]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("=="), sym("clk"), 1],
                            vec![sym("=="), sym("clk"), 4],
                            vec![sym("=="), sym("clk"), 6],
                            vec![sym("=="), sym("clk"), 7]
                        ],
                        vec![sym("set!"), sym("ns"), vec![sym("call"), "rt_pal_clock_ns"]],
                        vec![
                            sym("if"),
                            vec![sym("or"), vec![sym("=="), sym("clk"), 2], vec![sym("=="), sym("clk"), 3]],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("hp"), sym("i64"), vec![sym("if"), vec![sym("=="), sym("clk"), 2], -1, -2]],
                                    vec![sym("b"), sym("i64"), vec![sym("ptr->i64"), sym("fb")]],
                                    vec![
                                        sym("ok"),
                                        sym("i64"),
                                        vec![
                                            sym("if"),
                                            vec![sym("=="), sym("clk"), 2],
                                            vec![
                                                sym("zext"),
                                                sym("i64"),
                                                vec![
                                                    sym("trunc"),
                                                    sym("i32"),
                                                    vec![
                                                        sym("call-ext-raw"),
                                                        "GetProcessTimes",
                                                        0,
                                                        sym("hp"),
                                                        sym("b"),
                                                        vec![sym("+"), sym("b"), 8],
                                                        vec![sym("+"), sym("b"), 16],
                                                        vec![sym("+"), sym("b"), 24]
                                                    ]
                                                ]
                                            ],
                                            vec![
                                                sym("zext"),
                                                sym("i64"),
                                                vec![
                                                    sym("trunc"),
                                                    sym("i32"),
                                                    vec![
                                                        sym("call-ext-raw"),
                                                        "GetThreadTimes",
                                                        0,
                                                        sym("hp"),
                                                        sym("b"),
                                                        vec![sym("+"), sym("b"), 8],
                                                        vec![sym("+"), sym("b"), 16],
                                                        vec![sym("+"), sym("b"), 24]
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("ok"), 0],
                                    vec![sym("ret"), vec![sym("call"), "rt_pal_neg_errno"]]
                                ],
                                vec![
                                    sym("set!"),
                                    sym("ns"),
                                    vec![sym("call"), "rt_win_ft_sum_ns", vec![sym("+"), sym("b"), 16], vec![sym("+"), sym("b"), 24]]
                                ]
                            ],
                            vec![sym("ret"), -22]
                        ]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("tsp"), sym("ptr"), vec![sym("i64->ptr"), sym("ts_i")]]],
                    vec![sym("store"), sym("i64"), sym("tsp"), 0, vec![sym("sdiv"), sym("ns"), 1000000000]],
                    vec![sym("store"), sym("i64"), sym("tsp"), 8, vec![sym("srem"), sym("ns"), 1000000000]]
                ],
                vec![sym("ret"), 0]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_sys_nanosleep",
            vec![vec![sym("req"), sym("i64")], vec![sym("rem"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("rp"), sym("ptr"), vec![sym("i64->ptr"), sym("req")]],
                    vec![
                        sym("ns"),
                        sym("i64"),
                        vec![
                            sym("+"),
                            vec![sym("*"), vec![sym("load"), sym("i64"), sym("rp"), 0], 1000000000],
                            vec![sym("load"), sym("i64"), sym("rp"), 8]
                        ]
                    ]
                ],
                vec![sym("ret"), vec![sym("call"), "rt_pal_nanosleep", sym("ns")]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_sys_futex",
            vec![
                vec![sym("addr"), sym("i64")],
                vec![sym("op"), sym("i64")],
                vec![sym("val"), sym("i64")],
                vec![sym("ts_i"), sym("i64")],
                vec![sym("u2"), sym("i64")],
                vec![sym("v3"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("cmd"), sym("i64"), vec![sym("and"), sym("op"), 127]]],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("cmd"), 0],
                    vec![
                        sym("let"),
                        vec![vec![sym("tns"), sym("i64"), -1]],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("ts_i"), 0],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("tp"), sym("ptr"), vec![sym("i64->ptr"), sym("ts_i")]],
                                    vec![sym("sec"), sym("i64"), vec![sym("load"), sym("i64"), sym("tp"), 0]],
                                    vec![sym("nsec"), sym("i64"), vec![sym("load"), sym("i64"), sym("tp"), 8]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("or"),
                                        vec![sym("<"), sym("sec"), 0],
                                        vec![sym("<"), sym("nsec"), 0],
                                        vec![sym(">="), sym("nsec"), 1000000000]
                                    ],
                                    vec![sym("ret"), -22]
                                ],
                                vec![
                                    sym("set!"),
                                    sym("tns"),
                                    vec![
                                        sym("if"),
                                        vec![
                                            sym("or"),
                                            vec![sym(">"), sym("sec"), 9223372036],
                                            vec![sym("and"), vec![sym("=="), sym("sec"), 9223372036], vec![sym(">"), sym("nsec"), 854775807]]
                                        ],
                                        9223372036854775807,
                                        vec![sym("+"), vec![sym("*"), sym("sec"), 1000000000], sym("nsec")]
                                    ]
                                ]
                            ]
                        ],
                        vec![sym("ret"), vec![sym("call"), "rt_pal_futex_wait", sym("addr"), sym("val"), sym("tns")]]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("cmd"), 1],
                    vec![sym("ret"), vec![sym("call"), "rt_pal_futex_wake", sym("addr"), sym("val")]]
                ],
                vec![sym("ret"), -38]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_sys_fcntl",
            vec![vec![sym("fd"), sym("i64")], vec![sym("cmd"), sym("i64")], vec![sym("arg"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("ret"), -38]
        ],
        vec![
            sym("routine"),
            "rt_pal_sys_accept4",
            vec![
                vec![sym("fd"), sym("i64")],
                vec![sym("addr"), sym("i64")],
                vec![sym("addrlen"), sym("i64")],
                vec![sym("flags"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("ret"),
                vec![sym("call"), "rt_pal_accept", sym("fd"), sym("addr"), sym("addrlen"), sym("flags")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_sys_ppoll",
            vec![
                vec![sym("fds"), sym("i64")],
                vec![sym("nfds"), sym("i64")],
                vec![sym("ts_i"), sym("i64")],
                vec![sym("sm"), sym("i64")],
                vec![sym("ssz"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("ms"), sym("i64"), -1]],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("ts_i"), 0],
                    vec![
                        sym("let"),
                        vec![vec![sym("tp"), sym("ptr"), vec![sym("i64->ptr"), sym("ts_i")]]],
                        vec![
                            sym("set!"),
                            sym("ms"),
                            vec![
                                sym("+"),
                                vec![sym("*"), vec![sym("load"), sym("i64"), sym("tp"), 0], 1000],
                                vec![sym("sdiv"), vec![sym("load"), sym("i64"), sym("tp"), 8], 1000000]
                            ]
                        ]
                    ]
                ],
                vec![sym("ret"), vec![sym("call"), "rt_pal_poll", sym("fds"), sym("nfds"), sym("ms")]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_sys_pipe2",
            vec![vec![sym("fds"), sym("i64")], vec![sym("flags"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("ret"), -38]
        ],
        vec![
            sym("routine"),
            "rt_pal_sys_mkdirat",
            vec![vec![sym("dirfd"), sym("i64")], vec![sym("path"), sym("i64")], vec![sym("mode"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("ret"), vec![sym("call"), "rt_pal_mkdir", sym("path"), sym("mode")]]
        ],
        vec![
            sym("routine"),
            "rt_pal_sys_unlinkat",
            vec![vec![sym("dirfd"), sym("i64")], vec![sym("path"), sym("i64")], vec![sym("flags"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("ret"), vec![sym("call"), "rt_pal_unlink", sym("path")]]
        ],
        vec![
            sym("routine"),
            "rt_pal_sys_renameat",
            vec![
                vec![sym("d1"), sym("i64")],
                vec![sym("src"), sym("i64")],
                vec![sym("d2"), sym("i64")],
                vec![sym("dst"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("ret"), vec![sym("call"), "rt_pal_rename", sym("src"), sym("dst")]]
        ],
        vec![
            sym("routine"),
            "rt_pal_sys_readlinkat",
            vec![
                vec![sym("dirfd"), sym("i64")],
                vec![sym("path"), sym("i64")],
                vec![sym("buf"), sym("i64")],
                vec![sym("buflen"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("ret"), -38]
        ],
        vec![
            sym("routine"),
            "rt_pal_sys_fchmod",
            vec![vec![sym("fd"), sym("i64")], vec![sym("mode"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("ret"), -38]
        ],
        vec![
            sym("routine"),
            "rt_pal_sys_fchmodat",
            vec![
                vec![sym("dirfd"), sym("i64")],
                vec![sym("path"), sym("i64")],
                vec![sym("mode"), sym("i64")],
                vec![sym("flags"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("ret"), -38]
        ],
        vec![
            sym("routine"),
            "rt_pal_sys_wait4",
            vec![
                vec![sym("pid"), sym("i64")],
                vec![sym("st_ptr"), sym("i64")],
                vec![sym("opts"), sym("i64")],
                vec![sym("ru"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("ret"), -38]
        ],
        vec![
            sym("routine"),
            "rt_pal_sys_kill",
            vec![vec![sym("pid"), sym("i64")], vec![sym("sig"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("ret"), -38]
        ],
        vec![
            sym("routine"),
            "rt_pal_sys_dup3",
            vec![vec![sym("oldfd"), sym("i64")], vec![sym("newfd"), sym("i64")], vec![sym("flags"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("ret"), -38]
        ],
        vec![
            sym("routine"),
            "rt_pal_sys_ioctl",
            vec![vec![sym("fd"), sym("i64")], vec![sym("req"), sym("i64")], vec![sym("arg"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("ret"), -38]
        ],
        vec![
            sym("routine"),
            "rt_pal_sys_sigaction",
            vec![
                vec![sym("sig"), sym("i64")],
                vec![sym("act"), sym("i64")],
                vec![sym("oldact"), sym("i64")],
                vec![sym("sigsetsize"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("ret"), -38]
        ],
        vec![
            sym("routine"),
            "rt_pal_sys_prlimit64",
            vec![
                vec![sym("pid"), sym("i64")],
                vec![sym("res"), sym("i64")],
                vec![sym("newlim"), sym("i64")],
                vec![sym("oldlim"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("ret"), -38]
        ],
        vec![
            sym("routine"),
            "rt_pal_sys_getrlimit",
            vec![vec![sym("res"), sym("i64")], vec![sym("rlim"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("ret"), -38]
        ],
        vec![
            sym("routine"),
            "rt_pal_sys_statx",
            vec![
                vec![sym("dirfd"), sym("i64")],
                vec![sym("path"), sym("i64")],
                vec![sym("flags"), sym("i64")],
                vec![sym("mask"), sym("i64")],
                vec![sym("out_buf"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("ret"), -38]
        ],
        vec![
            sym("routine"),
            "rt_pal_sys_fstatat",
            vec![
                vec![sym("dirfd"), sym("i64")],
                vec![sym("path"), sym("i64")],
                vec![sym("out_buf"), sym("i64")],
                vec![sym("flags"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("ret"), -38]
        ]
    ]
}

/// Initialize library TLS and attach caller threads under the lifecycle lock.
// local
fn xa_air_rt_pal_win_init_and_attach() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_lib_ensure_init_locked",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("st"),
                        sym("i64"),
                        vec![
                            sym("load-acq"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_lib_init_state"]],
                            0
                        ]
                    ]
                ],
                vec![sym("if"), vec![sym("=="), sym("st"), 1], vec![sym("ret"), 0]],
                vec![sym("if"), vec![sym("!="), sym("st"), 0], vec![sym("ret"), -1]]
            ],
            vec![
                sym("let"),
                vec![vec![sym("frc"), sym("i64"), vec![sym("call"), "rt_pal_futex_table_init"]]],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("frc"), 0],
                    vec![
                        sym("progn"),
                        vec![
                            sym("call-void"),
                            "rt_lib_set_init_err",
                            vec![
                                sym("+"),
                                vec![sym("-"), vec![sym("val->i64"), vec![sym("data"), "rt_d_lib_init_fail"]], 2],
                                16
                            ]
                        ],
                        vec![
                            sym("store-rel"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_lib_init_state"]],
                            0,
                            -1
                        ],
                        vec![sym("ret"), -1]
                    ]
                ]
            ],
            vec![
                sym("let"),
                vec![vec![sym("itc"), sym("i64"), vec![sym("call"), "rt_lib_alloc_tc_raw", 1]]],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("itc"), 0],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_pal_futex_table_destroy"],
                        vec![
                            sym("call-void"),
                            "rt_lib_set_init_err",
                            vec![
                                sym("+"),
                                vec![sym("-"), vec![sym("val->i64"), vec![sym("data"), "rt_d_lib_init_fail"]], 2],
                                16
                            ]
                        ],
                        vec![
                            sym("store-rel"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_lib_init_state"]],
                            0,
                            -1
                        ],
                        vec![sym("ret"), -1]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("irc"), sym("i64"), vec![sym("call"), "rt_lib_run_init_on_tc", sym("itc")]]],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("irc"), 0],
                        vec![
                            sym("progn"),
                            vec![
                                sym("if"),
                                vec![
                                    sym("!="),
                                    vec![
                                        sym("zext"),
                                        sym("i64"),
                                        vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), vec![sym("+"), sym("itc"), 65536]], 0]
                                    ],
                                    0
                                ],
                                vec![sym("call-void"), "rt_lib_set_init_err", vec![sym("+"), sym("itc"), 65536]],
                                vec![
                                    sym("call-void"),
                                    "rt_lib_set_init_err",
                                    vec![
                                        sym("+"),
                                        vec![sym("-"), vec![sym("val->i64"), vec![sym("data"), "rt_d_lib_init_fail"]], 2],
                                        16
                                    ]
                                ]
                            ],
                            vec![sym("call-void"), "rt_lib_tc_free", sym("itc")],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("sb"),
                                        sym("i64"),
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_sym_buckets"]], 0]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), sym("sb"), 0],
                                    vec![
                                        sym("progn"),
                                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_sym_buckets"]], 0, 0],
                                        vec![sym("call-void"), "rt_pal_munmap_raw", sym("sb"), 135168]
                                    ]
                                ]
                            ],
                            vec![sym("call-void"), "rt_lib_free_perm_slabs"],
                            vec![sym("call-void"), "rt_pal_futex_table_destroy"],
                            vec![
                                sym("store-rel"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_lib_init_state"]],
                                0,
                                -1
                            ],
                            vec![sym("ret"), -1]
                        ]
                    ]
                ],
                vec![sym("call-void"), "rt_lib_tc_free", sym("itc")]
            ],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("tidx"),
                        sym("i64"),
                        vec![
                            sym("zext"),
                            sym("i64"),
                            vec![sym("trunc"), sym("i32"), vec![sym("call-ext-raw"), "TlsAlloc", 0]]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("tidx"), 4294967295],
                    vec![
                        sym("progn"),
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("sb"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_sym_buckets"]], 0]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("sb"), 0],
                                vec![
                                    sym("progn"),
                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_sym_buckets"]], 0, 0],
                                    vec![sym("call-void"), "rt_pal_munmap_raw", sym("sb"), 135168]
                                ]
                            ]
                        ],
                        vec![sym("call-void"), "rt_pal_futex_table_destroy"],
                        vec![sym("call-void"), "rt_lib_free_perm_slabs"],
                        vec![
                            sym("call-void"),
                            "rt_lib_set_init_err",
                            vec![
                                sym("+"),
                                vec![sym("-"), vec![sym("val->i64"), vec![sym("data"), "rt_d_lib_init_fail"]], 2],
                                16
                            ]
                        ],
                        vec![
                            sym("store-rel"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_lib_init_state"]],
                            0,
                            -1
                        ],
                        vec![sym("ret"), -1]
                    ]
                ],
                vec![
                    sym("store"),
                    sym("i64"),
                    vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_lib_tc_key"]],
                    0,
                    sym("tidx")
                ]
            ],
            vec![
                sym("store-rel"),
                sym("i64"),
                vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_const_frozen"]],
                0,
                1
            ],
            vec![
                sym("store-rel"),
                sym("i64"),
                vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_multicore_active"]],
                0,
                1
            ],
            vec![
                sym("store"),
                sym("i8"),
                vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_lib_init_errbuf"]],
                0,
                vec![sym("trunc"), sym("i8"), 0]
            ],
            vec![
                sym("store-rel"),
                sym("i64"),
                vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_lib_init_state"]],
                0,
                1
            ],
            vec![sym("ret"), 0]
        ],
        vec![
            sym("routine"),
            "rt_lib_init",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![sym("call-void"), "rt_lib_lock_acquire"],
            vec![
                sym("let"),
                vec![vec![sym("rc"), sym("i64"), vec![sym("call"), "rt_lib_ensure_init_locked"]]],
                vec![sym("call-void"), "rt_lib_lock_release"],
                vec![sym("ret"), sym("rc")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_lib_attach_tc_slow",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![sym("call-void"), "rt_lib_lock_acquire"],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("st"),
                        sym("i64"),
                        vec![
                            sym("load-acq"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_lib_init_state"]],
                            0
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("st"), 0],
                    vec![
                        sym("let"),
                        vec![vec![sym("irc"), sym("i64"), vec![sym("call"), "rt_lib_ensure_init_locked"]]],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("irc"), 0],
                            vec![sym("progn"), vec![sym("call-void"), "rt_lib_lock_release"], vec![sym("ret"), 0]]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("st"), 1],
                        vec![
                            sym("progn"),
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("st"), -2],
                                vec![
                                    sym("call-void"),
                                    "rt_lib_set_init_err",
                                    vec![
                                        sym("+"),
                                        vec![sym("-"), vec![sym("val->i64"), vec![sym("data"), "rt_d_lib_shutdown_msg"]], 2],
                                        16
                                    ]
                                ]
                            ],
                            vec![sym("call-void"), "rt_lib_lock_release"],
                            vec![sym("ret"), 0]
                        ]
                    ]
                ]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("key"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_lib_tc_key"]], 0]
                    ],
                    vec![sym("tc0"), sym("i64"), vec![sym("call-ext-raw"), "TlsGetValue", 0, sym("key")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("tc0"), 0],
                    vec![sym("progn"), vec![sym("call-void"), "rt_lib_lock_release"], vec![sym("ret"), sym("tc0")]]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("tc"), sym("i64"), vec![sym("call"), "rt_lib_alloc_tc_raw", 1]]],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("tc"), 0],
                        vec![
                            sym("progn"),
                            vec![
                                sym("call-void"),
                                "rt_lib_set_init_err",
                                vec![
                                    sym("+"),
                                    vec![sym("-"), vec![sym("val->i64"), vec![sym("data"), "rt_d_lib_attach_fail"]], 2],
                                    16
                                ]
                            ],
                            vec![sym("call-void"), "rt_lib_lock_release"],
                            vec![sym("ret"), 0]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("ok"),
                                sym("i64"),
                                vec![
                                    sym("zext"),
                                    sym("i64"),
                                    vec![sym("trunc"), sym("i32"), vec![sym("call-ext-raw"), "TlsSetValue", 0, sym("key"), sym("tc")]]
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("ok"), 0],
                            vec![
                                sym("progn"),
                                vec![sym("call-void"), "rt_lib_tc_free", sym("tc")],
                                vec![
                                    sym("call-void"),
                                    "rt_lib_set_init_err",
                                    vec![
                                        sym("+"),
                                        vec![sym("-"), vec![sym("val->i64"), vec![sym("data"), "rt_d_lib_attach_fail"]], 2],
                                        16
                                    ]
                                ],
                                vec![sym("call-void"), "rt_lib_lock_release"],
                                vec![sym("ret"), 0]
                            ]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("cp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_lib_tc_count"]]]],
                        vec![
                            sym("store"),
                            sym("i64"),
                            sym("cp"),
                            0,
                            vec![sym("+"), vec![sym("load"), sym("i64"), sym("cp"), 0], 1]
                        ]
                    ],
                    vec![sym("call-void"), "rt_lib_lock_release"],
                    vec![sym("ret"), sym("tc")]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_lib_attach_tc",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("if"),
                vec![
                    sym("=="),
                    vec![
                        sym("load-acq"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_lib_init_state"]],
                        0
                    ],
                    1
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![
                            sym("key"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_lib_tc_key"]], 0]
                        ],
                        vec![sym("tc"), sym("i64"), vec![sym("call-ext-raw"), "TlsGetValue", 0, sym("key")]]
                    ],
                    vec![sym("if"), vec![sym("!="), sym("tc"), 0], vec![sym("ret"), sym("tc")]]
                ]
            ],
            vec![sym("tailcall"), "rt_lib_attach_tc_slow"]
        ]
    ]
}

/// Detach threads, tear down library TLS, and report the last error.
// local
fn xa_air_rt_pal_win_shutdown_and_error() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_lib_thread_detach",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![sym("call-void"), "rt_lib_lock_acquire"],
            vec![
                sym("if"),
                vec![
                    sym("!="),
                    vec![
                        sym("load-acq"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_lib_init_state"]],
                        0
                    ],
                    1
                ],
                vec![sym("progn"), vec![sym("call-void"), "rt_lib_lock_release"], vec![sym("ret"), 0]]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("key"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_lib_tc_key"]], 0]
                    ],
                    vec![sym("tc"), sym("i64"), vec![sym("call-ext-raw"), "TlsGetValue", 0, sym("key")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("tc"), 0],
                    vec![sym("progn"), vec![sym("call-void"), "rt_lib_lock_release"], vec![sym("ret"), 0]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![
                            sym("!="),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 70040]], 0],
                            0
                        ],
                        vec![
                            sym("!="),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 70072]], 0],
                            0
                        ]
                    ],
                    vec![sym("progn"), vec![sym("call-void"), "rt_lib_lock_release"], vec![sym("ret"), -1]]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("ok"),
                            sym("i64"),
                            vec![
                                sym("zext"),
                                sym("i64"),
                                vec![sym("trunc"), sym("i32"), vec![sym("call-ext-raw"), "TlsSetValue", 0, sym("key"), 0]]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("ok"), 0],
                        vec![sym("progn"), vec![sym("call-void"), "rt_lib_lock_release"], vec![sym("ret"), -1]]
                    ]
                ],
                vec![sym("call-void"), "rt_lib_lock_release"],
                vec![sym("call-void"), "rt_lib_tc_free", sym("tc")],
                vec![sym("call-void"), "rt_lib_lock_acquire"],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("cp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_lib_tc_count"]]],
                        vec![sym("c"), sym("i64"), vec![sym("load"), sym("i64"), sym("cp"), 0]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym(">"), sym("c"), 0],
                        vec![sym("store"), sym("i64"), sym("cp"), 0, vec![sym("-"), sym("c"), 1]]
                    ]
                ],
                vec![sym("call-void"), "rt_lib_lock_release"],
                vec![sym("ret"), 0]
            ]
        ],
        vec![
            sym("routine"),
            "rt_lib_shutdown",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![sym("call-void"), "rt_lib_lock_acquire"],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("st"),
                        sym("i64"),
                        vec![
                            sym("load-acq"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_lib_init_state"]],
                            0
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("st"), -2],
                    vec![sym("progn"), vec![sym("call-void"), "rt_lib_lock_release"], vec![sym("ret"), 0]]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("st"), 1],
                    vec![
                        sym("progn"),
                        vec![
                            sym("store-rel"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_lib_init_state"]],
                            0,
                            -2
                        ],
                        vec![sym("call-void"), "rt_lib_lock_release"],
                        vec![sym("ret"), 0]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("!="),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_lib_tc_count"]], 0],
                        0
                    ],
                    vec![sym("progn"), vec![sym("call-void"), "rt_lib_lock_release"], vec![sym("ret"), -1]]
                ],
                vec![
                    sym("store-rel"),
                    sym("i64"),
                    vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_lib_init_state"]],
                    0,
                    -2
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("key"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_lib_tc_key"]], 0]
                        ]
                    ],
                    vec![sym("call-ext-raw-void"), "TlsFree", 0, sym("key")]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("sb"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_sym_buckets"]], 0]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("sb"), 0],
                        vec![
                            sym("progn"),
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_sym_buckets"]], 0, 0],
                            vec![sym("call-void"), "rt_pal_munmap_raw", sym("sb"), 135168]
                        ]
                    ]
                ],
                vec![
                    sym("store-rel"),
                    sym("i64"),
                    vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_const_frozen"]],
                    0,
                    0
                ],
                vec![sym("call-void"), "rt_lib_free_perm_slabs"],
                vec![sym("call-void"), "rt_pal_futex_table_destroy"],
                vec![sym("call-void"), "rt_lib_lock_release"],
                vec![sym("ret"), 0]
            ]
        ],
        vec![
            sym("routine"),
            "rt_lib_last_error",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![sym("call-void"), "rt_lib_lock_acquire"],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("st"),
                        sym("i64"),
                        vec![
                            sym("load-acq"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_lib_init_state"]],
                            0
                        ]
                    ],
                    vec![sym("res"), sym("i64"), 0]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("st"), 0],
                    vec![sym("set!"), sym("res"), 0],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("st"), 1],
                        vec![
                            sym("let"),
                            vec![vec![sym("eb"), sym("i64"), vec![sym("sym-addr"), "rt_lib_init_errbuf"]]],
                            vec![
                                sym("if"),
                                vec![
                                    sym("!="),
                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("eb")], 0]],
                                    0
                                ],
                                vec![sym("set!"), sym("res"), sym("eb")]
                            ]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![
                                    sym("key"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_lib_tc_key"]], 0]
                                ],
                                vec![sym("tc"), sym("i64"), vec![sym("call-ext-raw"), "TlsGetValue", 0, sym("key")]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("tc"), 0],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("eb"), sym("i64"), vec![sym("sym-addr"), "rt_lib_init_errbuf"]]],
                                    vec![
                                        sym("if"),
                                        vec![
                                            sym("!="),
                                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("eb")], 0]],
                                            0
                                        ],
                                        vec![sym("set!"), sym("res"), sym("eb")]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("!="),
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 70048]], 0],
                                        0
                                    ],
                                    vec![sym("set!"), sym("res"), vec![sym("+"), sym("tc"), 65536]]
                                ]
                            ]
                        ]
                    ]
                ],
                vec![sym("call-void"), "rt_lib_lock_release"],
                vec![sym("ret"), sym("res")]
            ]
        ]
    ]
}

/// Return Win32 PAL (routine ...) overrides for x86-64-pc-windows-msvc.
pub fn xa_air_rt_pal_win_routines() -> Val {
    let __th_1 = xa_air_rt_pal_win_shutdown_and_error();
    let __th_2 = xa_append_fast(xa_air_rt_pal_win_init_and_attach(), __th_1);
    let __th_3 = xa_append_fast(xa_air_rt_pal_win_compat(), __th_2);
    let __th_4 = xa_append_fast(xa_air_rt_pal_win_poll(), __th_3);
    let __th_5 = xa_append_fast(xa_air_rt_pal_win_socket_options(), __th_4);
    let __th_6 = xa_append_fast(xa_air_rt_pal_win_socket_io(), __th_5);
    let __th_7 = xa_append_fast(xa_air_rt_pal_win_socket_helpers(), __th_6);
    let __th_8 = xa_append_fast(xa_air_rt_pal_win_futex(), __th_7);
    let __th_9 = xa_append_fast(xa_air_rt_pal_win_process_and_threads(), __th_8);
    let __th_10 = xa_append_fast(xa_air_rt_pal_win_paths_and_flags(), __th_9);
    let __th_11 = xa_append_fast(xa_air_rt_pal_win_fd_io(), __th_10);
    let __th_12 = xa_append_fast(xa_air_rt_pal_win_fd_table(), __th_11);
    xa_append_fast(xa_air_rt_pal_win_core(), __th_12)
}

/// Return the deduplicated Win32 symbols the Windows PAL overrides import (every call-ext target): the extra legitimate
/// external references of a Windows relocatable object.
pub fn xa_air_rt_pal_win_import_names() -> Val {
    xa_air_rt_pal_ext_names_loop(xa_air_rt_pal_win_routines(), None)
}

