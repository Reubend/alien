# [Alien pure view (python) | 16 fns, 0 structs | 0 effectful]
# Alien semantics helpers used below
class _AlSym:  # an Alien symbol: interned by name, so == / is / case compare symbols by name (never equal to a string)
    __slots__ = ("name",)
    def __init__(self, name): self.name = name
    def __repr__(self): return self.name
_al_syms = {}
def sym(s): return _al_syms.setdefault(s, _AlSym(s))

# Return static (data ...) forms for the Win32 PAL (all Win32 PAL state lives inside rt_pal_futex_table).
def xa_air_rt_pal_win_data():
    return None

# Normalize Win32 errors and provide virtual memory wrappers.
# local
def xa_air_rt_pal_win_core():
    return [
        [
            sym("routine"),
            "rt_pal_init_fsgsbase",
            None,
            sym("->"),
            None,
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [
                sym("let*"),
                [
                    [sym("buf"), sym("ptr"), [sym("alloca"), 8]],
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
                                    0,
                                    [sym("+"), [sym("val->i64"), [sym("data"), "rt_d_pal_no_avx2"]], 14],
                                    [sym("ptr->i64"), sym("buf")],
                                    4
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
                                [sym("=="), sym("n_avx"), 1],
                                [sym("=="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("buf"), 0]], 49]
                            ],
                            1,
                            0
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
                                    0,
                                    [sym("+"), [sym("val->i64"), [sym("data"), "rt_d_pal_no_fma3"]], 14],
                                    [sym("ptr->i64"), sym("buf")],
                                    4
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
                                [sym("=="), sym("n_fma"), 1],
                                [sym("=="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("buf"), 0]], 49]
                            ],
                            1,
                            0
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
                                    0,
                                    [sym("+"), [sym("val->i64"), [sym("data"), "rt_d_pal_no_sse42"]], 14],
                                    [sym("ptr->i64"), sym("buf")],
                                    4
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
                                [sym("=="), sym("n_sse"), 1],
                                [sym("=="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("buf"), 0]], 49]
                            ],
                            1,
                            0
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [sym("!="), sym("no_sse"), 0],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_has_sse42"]], 0, 2],
                    [
                        sym("if"),
                        [sym("!="), sym("no_avx"), 0],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_has_sse42"]], 0, 8]
                    ]
                ],
                [
                    sym("if"),
                    [sym("and"), [sym("=="), sym("no_avx"), 0], [sym("=="), sym("no_fma"), 0]],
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
                                                0,
                                                [sym("+"), [sym("val->i64"), [sym("data"), "rt_d_pal_no_avx512"]], 14],
                                                [sym("ptr->i64"), sym("buf")],
                                                4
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
                                        [sym("=="), sym("n_512"), 1],
                                        [sym("=="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("buf"), 0]], 49]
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
                                        0,
                                        [sym("+"), [sym("val->i64"), [sym("data"), "rt_d_pal_no_sse41"]], 14],
                                        [sym("ptr->i64"), sym("buf")],
                                        4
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
                                [sym("=="), sym("n_s41"), 1],
                                [sym("=="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("buf"), 0]], 49]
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
            [sym("if"), [sym("=="), sym("e"), 0], [sym("ret"), 0]],
            [sym("if"), [sym("or"), [sym("=="), sym("e"), 2], [sym("=="), sym("e"), 3]], [sym("ret"), 2]],
            [sym("if"), [sym("=="), sym("e"), 4], [sym("ret"), 24]],
            [sym("if"), [sym("or"), [sym("=="), sym("e"), 5], [sym("=="), sym("e"), 32]], [sym("ret"), 13]],
            [sym("if"), [sym("=="), sym("e"), 6], [sym("ret"), 9]],
            [sym("if"), [sym("or"), [sym("=="), sym("e"), 8], [sym("=="), sym("e"), 14]], [sym("ret"), 12]],
            [sym("if"), [sym("=="), sym("e"), 87], [sym("ret"), 22]],
            [sym("if"), [sym("or"), [sym("=="), sym("e"), 80], [sym("=="), sym("e"), 183]], [sym("ret"), 17]],
            [sym("if"), [sym("or"), [sym("=="), sym("e"), 109], [sym("=="), sym("e"), 232]], [sym("ret"), 32]],
            [sym("if"), [sym("=="), sym("e"), 112], [sym("ret"), 28]],
            [sym("if"), [sym("or"), [sym("=="), sym("e"), 122], [sym("=="), sym("e"), 206]], [sym("ret"), 34]],
            [sym("if"), [sym("=="), sym("e"), 145], [sym("ret"), 39]],
            [sym("if"), [sym("=="), sym("e"), 267], [sym("ret"), 20]],
            [
                sym("if"),
                [sym("or"), [sym("=="), sym("e"), 258], [sym("=="), sym("e"), 1460], [sym("=="), sym("e"), 10060]],
                [sym("ret"), 110]
            ],
            [sym("if"), [sym("=="), sym("e"), 10004], [sym("ret"), 4]],
            [sym("if"), [sym("=="), sym("e"), 10009], [sym("ret"), 9]],
            [sym("if"), [sym("=="), sym("e"), 10013], [sym("ret"), 13]],
            [sym("if"), [sym("=="), sym("e"), 10014], [sym("ret"), 14]],
            [sym("if"), [sym("=="), sym("e"), 10022], [sym("ret"), 22]],
            [sym("if"), [sym("=="), sym("e"), 10024], [sym("ret"), 24]],
            [sym("if"), [sym("=="), sym("e"), 10035], [sym("ret"), 11]],
            [sym("if"), [sym("=="), sym("e"), 10036], [sym("ret"), 115]],
            [sym("if"), [sym("=="), sym("e"), 10037], [sym("ret"), 114]],
            [sym("if"), [sym("=="), sym("e"), 10038], [sym("ret"), 88]],
            [sym("if"), [sym("=="), sym("e"), 10040], [sym("ret"), 90]],
            [sym("if"), [sym("=="), sym("e"), 10042], [sym("ret"), 92]],
            [sym("if"), [sym("=="), sym("e"), 10047], [sym("ret"), 97]],
            [sym("if"), [sym("=="), sym("e"), 10048], [sym("ret"), 98]],
            [sym("if"), [sym("=="), sym("e"), 10049], [sym("ret"), 99]],
            [sym("if"), [sym("=="), sym("e"), 10051], [sym("ret"), 101]],
            [sym("if"), [sym("=="), sym("e"), 10053], [sym("ret"), 103]],
            [sym("if"), [sym("=="), sym("e"), 10054], [sym("ret"), 104]],
            [sym("if"), [sym("=="), sym("e"), 10055], [sym("ret"), 105]],
            [sym("if"), [sym("=="), sym("e"), 10056], [sym("ret"), 106]],
            [sym("if"), [sym("=="), sym("e"), 10057], [sym("ret"), 107]],
            [sym("if"), [sym("=="), sym("e"), 10058], [sym("ret"), 32]],
            [sym("if"), [sym("=="), sym("e"), 10061], [sym("ret"), 111]],
            [sym("if"), [sym("=="), sym("e"), 10065], [sym("ret"), 113]],
            [sym("ret"), 5]
        ],
        [
            sym("routine"),
            "rt_pal_neg_errno",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [
                        sym("e"),
                        sym("i64"),
                        [sym("zext"), sym("i64"), [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "GetLastError", 0]]]
                    ]
                ],
                [sym("ret"), [sym("-"), 0, [sym("call"), "rt_pal_map_os_errno", sym("e")]]]
            ]
        ],
        [
            sym("routine"),
            "rt_pal_neg_errno_raw",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [
                sym("let"),
                [
                    [
                        sym("e"),
                        sym("i64"),
                        [sym("zext"), sym("i64"), [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "GetLastError", 0]]]
                    ]
                ],
                [sym("ret"), [sym("-"), 0, [sym("call"), "rt_pal_map_os_errno", sym("e")]]]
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
                [[sym("p"), sym("i64"), [sym("call-ext-raw"), "VirtualAlloc", 0, 0, sym("sz"), 12288, 4]]],
                [sym("if"), [sym("=="), sym("p"), 0], [sym("ret"), -12], [sym("ret"), sym("p")]]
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
                [[sym("p"), sym("i64"), [sym("call-ext-raw"), "VirtualAlloc", 0, 0, sym("sz"), 12288, 4]]],
                [sym("if"), [sym("=="), sym("p"), 0], [sym("ret"), -12], [sym("ret"), sym("p")]]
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
                            [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "VirtualFree", 0, sym("addr"), 0, 32768]]
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("ok"), 0],
                    [sym("ret"), [sym("call"), "rt_pal_neg_errno"]],
                    [sym("ret"), 0]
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
                            [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "VirtualFree", 0, sym("addr"), 0, 32768]]
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("ok"), 0],
                    [sym("ret"), [sym("call"), "rt_pal_neg_errno_raw"]],
                    [sym("ret"), 0]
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
                [[sym("p"), sym("i64"), [sym("and"), sym("prot"), 7]]],
                [sym("if"), [sym("=="), sym("p"), 0], [sym("ret"), 1]],
                [sym("if"), [sym("=="), sym("p"), 1], [sym("ret"), 2]],
                [sym("if"), [sym("or"), [sym("=="), sym("p"), 2], [sym("=="), sym("p"), 3]], [sym("ret"), 4]],
                [sym("if"), [sym("=="), sym("p"), 4], [sym("ret"), 16]],
                [sym("if"), [sym("=="), sym("p"), 5], [sym("ret"), 32]],
                [sym("ret"), 64]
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
                    [sym("oldp"), sym("ptr"), [sym("alloca"), 8]]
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
                                        0,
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
                        [sym("=="), sym("ok"), 0],
                        [sym("ret"), [sym("call"), "rt_pal_neg_errno"]],
                        [sym("ret"), 0]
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
            [sym("ret"), -38]
        ],
        [
            sym("routine"),
            "rt_pal_jit_wx",
            [[sym("write_p"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [sym("ret")]
        ]
    ]

# Store native handles and sockets behind PAL descriptors.
# local
def xa_air_rt_pal_win_fd_table():
    return [
        [
            sym("routine"),
            "rt_win_fdt",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [
                sym("let*"),
                [
                    [
                        sym("sp"),
                        sym("ptr"),
                        [sym("i64->ptr"), [sym("+"), [sym("sym-addr"), "rt_pal_futex_table"], 1568]]
                    ],
                    [sym("cur"), sym("i64"), [sym("load-acq"), sym("i64"), sym("sp"), 0]]
                ],
                [sym("if"), [sym("!="), sym("cur"), 0], [sym("ret"), sym("cur")]],
                [
                    sym("let"),
                    [[sym("nt"), sym("i64"), [sym("call-ext-raw"), "VirtualAlloc", 0, 0, 65536, 12288, 4]]],
                    [sym("if"), [sym("=="), sym("nt"), 0], [sym("ret"), 0]],
                    [
                        sym("let-mv"),
                        [[sym("old"), sym("i64")], [sym("ok"), sym("b1")]],
                        [sym("cas"), sym("i64"), sym("sp"), 0, 0, sym("nt")],
                        [sym("if"), sym("ok"), [sym("ret"), sym("nt")]],
                        [sym("call-ext-raw-void"), "VirtualFree", 0, sym("nt"), 0, 32768],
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
                [[sym("ft"), sym("i64"), [sym("call"), "rt_win_fdt"]], [sym("i"), sym("i64"), 3]],
                [sym("if"), [sym("=="), sym("ft"), 0], [sym("ret"), -12]],
                [
                    sym("while"),
                    [sym("<"), sym("i"), 4096],
                    [
                        sym("let"),
                        [
                            [
                                sym("kp"),
                                sym("ptr"),
                                [sym("i64->ptr"), [sym("+"), sym("ft"), [sym("+"), [sym("shl"), sym("i"), 4], 8]]]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("=="), [sym("load-acq"), sym("i64"), sym("kp"), 0], 0],
                            [
                                sym("let-mv"),
                                [[sym("old"), sym("i64")], [sym("ok"), sym("b1")]],
                                [sym("cas"), sym("i64"), sym("kp"), 0, 0, -1],
                                [
                                    sym("if"),
                                    sym("ok"),
                                    [
                                        sym("progn"),
                                        [
                                            sym("store"),
                                            sym("i64"),
                                            [sym("i64->ptr"), [sym("+"), sym("ft"), [sym("shl"), sym("i"), 4]]],
                                            0,
                                            sym("h")
                                        ],
                                        [sym("store-rel"), sym("i64"), sym("kp"), 0, sym("kind")],
                                        [sym("ret"), sym("i")]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                ],
                [sym("ret"), -24]
            ]
        ],
        [
            sym("routine"),
            "rt_win_fd_kind",
            [[sym("fd"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [sym("if"), [sym("and"), [sym(">="), sym("fd"), 0], [sym("<"), sym("fd"), 3]], [sym("ret"), 1]],
            [sym("if"), [sym("or"), [sym("<"), sym("fd"), 3], [sym(">="), sym("fd"), 4096]], [sym("ret"), 0]],
            [
                sym("let"),
                [
                    [
                        sym("ft"),
                        sym("i64"),
                        [
                            sym("load-acq"),
                            sym("i64"),
                            [sym("i64->ptr"), [sym("+"), [sym("sym-addr"), "rt_pal_futex_table"], 1568]],
                            0
                        ]
                    ]
                ],
                [sym("if"), [sym("=="), sym("ft"), 0], [sym("ret"), 0]],
                [
                    sym("let"),
                    [
                        [
                            sym("k"),
                            sym("i64"),
                            [
                                sym("load-acq"),
                                sym("i64"),
                                [sym("i64->ptr"), [sym("+"), sym("ft"), [sym("+"), [sym("shl"), sym("fd"), 4], 8]]],
                                0
                            ]
                        ]
                    ],
                    [sym("if"), [sym("<"), sym("k"), 0], [sym("ret"), 0], [sym("ret"), sym("k")]]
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
            [sym("if"), [sym("=="), sym("fd"), 0], [sym("ret"), [sym("call-ext-raw"), "GetStdHandle", 0, -10]]],
            [sym("if"), [sym("=="), sym("fd"), 1], [sym("ret"), [sym("call-ext-raw"), "GetStdHandle", 0, -11]]],
            [sym("if"), [sym("=="), sym("fd"), 2], [sym("ret"), [sym("call-ext-raw"), "GetStdHandle", 0, -12]]],
            [sym("if"), [sym("=="), [sym("call"), "rt_win_fd_kind", sym("fd")], 0], [sym("ret"), -1]],
            [
                sym("let"),
                [
                    [
                        sym("ft"),
                        sym("i64"),
                        [
                            sym("load-acq"),
                            sym("i64"),
                            [sym("i64->ptr"), [sym("+"), [sym("sym-addr"), "rt_pal_futex_table"], 1568]],
                            0
                        ]
                    ]
                ],
                [
                    sym("ret"),
                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("ft"), [sym("shl"), sym("fd"), 4]]], 0]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_win_fd_release",
            [[sym("fd"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [sym("if"), [sym("or"), [sym("<"), sym("fd"), 3], [sym(">="), sym("fd"), 4096]], [sym("ret")]],
            [
                sym("let"),
                [
                    [
                        sym("ft"),
                        sym("i64"),
                        [
                            sym("load-acq"),
                            sym("i64"),
                            [sym("i64->ptr"), [sym("+"), [sym("sym-addr"), "rt_pal_futex_table"], 1568]],
                            0
                        ]
                    ]
                ],
                [sym("if"), [sym("=="), sym("ft"), 0], [sym("ret")]],
                [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), [sym("+"), sym("ft"), [sym("shl"), sym("fd"), 4]]],
                    0,
                    0
                ],
                [
                    sym("store-rel"),
                    sym("i64"),
                    [sym("i64->ptr"), [sym("+"), sym("ft"), [sym("+"), [sym("shl"), sym("fd"), 4], 8]]],
                    0,
                    0
                ],
                [sym("ret")]
            ]
        ]
    ]

# Open, close, read, write, and stat Win32 files and console handles.
# local
def xa_air_rt_pal_win_fd_io():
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
                    [sym("amode"), sym("i64"), [sym("and"), sym("pal_flags"), 3]],
                    [sym("access"), sym("i64"), 2147483648],
                    [sym("disp"), sym("i64"), 3],
                    [sym("kind"), sym("i64"), 1]
                ],
                [sym("if"), [sym("=="), sym("amode"), 1], [sym("set!"), sym("access"), 1073741824]],
                [sym("if"), [sym("=="), sym("amode"), 2], [sym("set!"), sym("access"), 3221225472]],
                [
                    sym("let"),
                    [
                        [sym("creat"), sym("i64"), [sym("and"), sym("pal_flags"), 4]],
                        [sym("trunc_f"), sym("i64"), [sym("and"), sym("pal_flags"), 8]]
                    ],
                    [
                        sym("if"),
                        [sym("!="), [sym("and"), sym("pal_flags"), 16], 0],
                        [
                            sym("if"),
                            [sym("=="), sym("trunc_f"), 0],
                            [
                                sym("set!"),
                                sym("access"),
                                [sym("or"), [sym("if"), [sym("=="), sym("amode"), 2], 2147483648, 0], 1048580]
                            ],
                            [sym("set!"), sym("kind"), 3]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("and"), [sym("!="), sym("creat"), 0], [sym("!="), sym("trunc_f"), 0]],
                        [sym("set!"), sym("disp"), 2],
                        [
                            sym("if"),
                            [sym("!="), sym("creat"), 0],
                            [sym("set!"), sym("disp"), 4],
                            [sym("if"), [sym("!="), sym("trunc_f"), 0], [sym("set!"), sym("disp"), 5]]
                        ]
                    ]
                ],
                [
                    sym("let"),
                    [
                        [
                            sym("h"),
                            sym("i64"),
                            [sym("call-ext-raw"), "CreateFileA", 0, sym("path"), sym("access"), 7, 0, sym("disp"), 128, 0]
                        ]
                    ],
                    [sym("if"), [sym("=="), sym("h"), -1], [sym("ret"), [sym("call"), "rt_pal_neg_errno"]]],
                    [
                        sym("let"),
                        [[sym("fd"), sym("i64"), [sym("call"), "rt_win_fd_alloc", sym("h"), sym("kind")]]],
                        [sym("if"), [sym("<"), sym("fd"), 0], [sym("call-ext-raw-void"), "CloseHandle", 0, sym("h")]],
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
                [sym("and"), [sym(">="), sym("fd"), 0], [sym("<"), sym("fd"), 3]],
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
                                    [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "CloseHandle", 0, sym("h")]]
                                ]
                            ]
                        ],
                        [sym("if"), [sym("=="), sym("ok"), 0], [sym("ret"), [sym("call"), "rt_pal_neg_errno"]]],
                        [sym("ret"), 0]
                    ]
                ]
            ],
            [sym("if"), [sym("or"), [sym("<"), sym("fd"), 3], [sym(">="), sym("fd"), 4096]], [sym("ret"), -9]],
            [
                sym("let"),
                [
                    [
                        sym("ft"),
                        sym("i64"),
                        [
                            sym("load-acq"),
                            sym("i64"),
                            [sym("i64->ptr"), [sym("+"), [sym("sym-addr"), "rt_pal_futex_table"], 1568]],
                            0
                        ]
                    ]
                ],
                [sym("if"), [sym("=="), sym("ft"), 0], [sym("ret"), -9]],
                [
                    sym("let*"),
                    [
                        [
                            sym("kp"),
                            sym("ptr"),
                            [sym("i64->ptr"), [sym("+"), sym("ft"), [sym("+"), [sym("shl"), sym("fd"), 4], 8]]]
                        ],
                        [sym("k"), sym("i64"), [sym("load-acq"), sym("i64"), sym("kp"), 0]]
                    ],
                    [sym("if"), [sym("<="), sym("k"), 0], [sym("ret"), -9]],
                    [
                        sym("let-mv"),
                        [[sym("old"), sym("i64")], [sym("ok_cas"), sym("b1")]],
                        [sym("cas"), sym("i64"), sym("kp"), 0, sym("k"), -1],
                        [sym("if"), [sym("not"), sym("ok_cas")], [sym("ret"), -9]]
                    ],
                    [
                        sym("let"),
                        [
                            [
                                sym("h"),
                                sym("i64"),
                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("ft"), [sym("shl"), sym("fd"), 4]]], 0]
                            ],
                            [sym("res"), sym("i64"), 0]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("k"), 2],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("rc"),
                                        sym("i64"),
                                        [
                                            sym("sext"),
                                            sym("i64"),
                                            [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "closesocket", 0, sym("h")]]
                                        ]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("!="), sym("rc"), 0],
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
                                            [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "CloseHandle", 0, sym("h")]]
                                        ]
                                    ]
                                ],
                                [sym("if"), [sym("=="), sym("ok"), 0], [sym("set!"), sym("res"), [sym("call"), "rt_pal_neg_errno"]]]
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
            [sym("if"), [sym("<"), sym("n"), 0], [sym("ret"), -22]],
            [
                sym("let"),
                [[sym("k"), sym("i64"), [sym("call"), "rt_win_fd_kind", sym("fd")]]],
                [sym("if"), [sym("=="), sym("k"), 0], [sym("ret"), -9]],
                [
                    sym("if"),
                    [sym("=="), sym("k"), 2],
                    [sym("ret"), [sym("call"), "rt_pal_recvfrom", sym("fd"), sym("buf"), sym("n"), 0, 0, 0]]
                ],
                [
                    sym("let"),
                    [
                        [sym("h"), sym("i64"), [sym("call"), "rt_win_fd_to_handle", sym("fd")]],
                        [sym("nr"), sym("ptr"), [sym("alloca"), 8]],
                        [sym("cnt"), sym("i64"), sym("n")]
                    ],
                    [sym("if"), [sym(">"), sym("cnt"), 2147483647], [sym("set!"), sym("cnt"), 2147483647]],
                    [sym("store"), sym("i64"), sym("nr"), 0, 0],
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
                                            0,
                                            sym("h"),
                                            sym("buf"),
                                            sym("cnt"),
                                            [sym("ptr->i64"), sym("nr")],
                                            0
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("ok"), 0],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("e"),
                                        sym("i64"),
                                        [sym("zext"), sym("i64"), [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "GetLastError", 0]]]
                                    ]
                                ],
                                [sym("if"), [sym("=="), sym("e"), 109], [sym("ret"), 0]],
                                [sym("ret"), [sym("-"), 0, [sym("call"), "rt_pal_map_os_errno", sym("e")]]]
                            ]
                        ],
                        [sym("ret"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("nr"), 0]]]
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
            [sym("if"), [sym("<"), sym("n"), 0], [sym("ret"), -22]],
            [
                sym("let"),
                [[sym("k"), sym("i64"), [sym("call"), "rt_win_fd_kind", sym("fd")]]],
                [sym("if"), [sym("=="), sym("k"), 0], [sym("ret"), -9]],
                [
                    sym("if"),
                    [sym("=="), sym("k"), 2],
                    [sym("ret"), [sym("call"), "rt_pal_sendto", sym("fd"), sym("buf"), sym("n"), 0, 0, 0]]
                ],
                [
                    sym("let"),
                    [
                        [sym("h"), sym("i64"), [sym("call"), "rt_win_fd_to_handle", sym("fd")]],
                        [sym("nw"), sym("ptr"), [sym("alloca"), 8]],
                        [sym("cnt"), sym("i64"), sym("n")]
                    ],
                    [
                        sym("if"),
                        [sym("=="), sym("k"), 3],
                        [
                            sym("let"),
                            [
                                [
                                    sym("sk"),
                                    sym("i64"),
                                    [
                                        sym("zext"),
                                        sym("i64"),
                                        [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "SetFilePointerEx", 0, sym("h"), 0, 0, 2]]
                                    ]
                                ]
                            ],
                            [sym("if"), [sym("=="), sym("sk"), 0], [sym("ret"), [sym("call"), "rt_pal_neg_errno"]]]
                        ]
                    ],
                    [sym("if"), [sym(">"), sym("cnt"), 2147483647], [sym("set!"), sym("cnt"), 2147483647]],
                    [sym("store"), sym("i64"), sym("nw"), 0, 0],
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
                                            0,
                                            sym("h"),
                                            sym("buf"),
                                            sym("cnt"),
                                            [sym("ptr->i64"), sym("nw")],
                                            0
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        [sym("if"), [sym("=="), sym("ok"), 0], [sym("ret"), [sym("call"), "rt_pal_neg_errno"]]],
                        [sym("ret"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("nw"), 0]]]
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
                [[sym("fad"), sym("ptr"), [sym("alloca"), 40]]],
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
                                    [sym("call-ext-raw"), "GetFileAttributesExA", 0, sym("path"), 0, [sym("ptr->i64"), sym("fad")]]
                                ]
                            ]
                        ]
                    ],
                    [sym("if"), [sym("=="), sym("ok"), 0], [sym("ret"), [sym("call"), "rt_pal_neg_errno"]]],
                    [
                        sym("let*"),
                        [
                            [sym("attrs"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("fad"), 0]]],
                            [sym("sz_hi"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("fad"), 28]]],
                            [sym("sz_lo"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("fad"), 32]]],
                            [sym("sz"), sym("i64"), [sym("or"), [sym("shl"), sym("sz_hi"), 32], sym("sz_lo")]],
                            [sym("ft_lo"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("fad"), 20]]],
                            [sym("ft_hi"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("fad"), 24]]],
                            [sym("ft"), sym("i64"), [sym("or"), [sym("shl"), sym("ft_hi"), 32], sym("ft_lo")]],
                            [sym("unix_100ns"), sym("i64"), [sym("-"), sym("ft"), 116444736000000000]],
                            [sym("mtime_ns"), sym("i64"), [sym("*"), sym("unix_100ns"), 100]],
                            [sym("mode"), sym("i64"), [sym("if"), [sym("!="), [sym("and"), sym("attrs"), 16], 0], 16877, 33188]],
                            [sym("op"), sym("ptr"), [sym("i64->ptr"), sym("out_i")]]
                        ],
                        [sym("store"), sym("i64"), sym("op"), 0, sym("sz")],
                        [sym("store"), sym("i64"), sym("op"), 8, sym("mode")],
                        [sym("store"), sym("i64"), sym("op"), 16, sym("mtime_ns")],
                        [sym("ret"), 0]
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
            [sym("if"), [sym("=="), [sym("call"), "rt_win_fd_kind", sym("fd")], 0], [sym("ret"), -9]],
            [
                sym("let"),
                [
                    [sym("h"), sym("i64"), [sym("call"), "rt_win_fd_to_handle", sym("fd")]],
                    [sym("szp"), sym("ptr"), [sym("alloca"), 8]]
                ],
                [sym("store"), sym("i64"), sym("szp"), 0, 0],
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
                                    [sym("call-ext-raw"), "GetFileSizeEx", 0, sym("h"), [sym("ptr->i64"), sym("szp")]]
                                ]
                            ]
                        ]
                    ],
                    [sym("if"), [sym("=="), sym("ok"), 0], [sym("ret"), [sym("call"), "rt_pal_neg_errno"]]],
                    [
                        sym("let"),
                        [[sym("op"), sym("ptr"), [sym("i64->ptr"), sym("out_i")]]],
                        [sym("store"), sym("i64"), sym("op"), 0, [sym("load"), sym("i64"), sym("szp"), 0]],
                        [sym("store"), sym("i64"), sym("op"), 8, 33188],
                        [sym("store"), sym("i64"), sym("op"), 16, 0],
                        [sym("ret"), 0]
                    ]
                ]
            ]
        ]
    ]

# Wrap Windows path operations and descriptor flags; stub unsupported calls.
# local
def xa_air_rt_pal_win_paths_and_flags():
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
                            [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "CreateDirectoryA", 0, sym("path"), 0]]
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("ok"), 0],
                    [sym("ret"), [sym("call"), "rt_pal_neg_errno"]],
                    [sym("ret"), 0]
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
                            [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "DeleteFileA", 0, sym("path")]]
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("ok"), 0],
                    [sym("ret"), [sym("call"), "rt_pal_neg_errno"]],
                    [sym("ret"), 0]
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
                            [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "MoveFileExA", 0, sym("src"), sym("dst"), 1]]
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("ok"), 0],
                    [sym("ret"), [sym("call"), "rt_pal_neg_errno"]],
                    [sym("ret"), 0]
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
                                [sym("call-ext-raw"), "GetCurrentDirectoryA", 0, sym("buflen"), sym("buf")]
                            ]
                        ]
                    ]
                ],
                [sym("if"), [sym("=="), sym("n"), 0], [sym("ret"), [sym("call"), "rt_pal_neg_errno"]]],
                [sym("if"), [sym(">="), sym("n"), sym("buflen")], [sym("ret"), -34]],
                [sym("ret"), [sym("+"), sym("n"), 1]]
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
                                [sym("call-ext-raw"), "GetModuleFileNameA", 0, 0, sym("buf"), sym("buflen")]
                            ]
                        ]
                    ]
                ],
                [sym("if"), [sym("=="), sym("n"), 0], [sym("ret"), [sym("call"), "rt_pal_neg_errno"]]],
                [sym("if"), [sym(">="), sym("n"), sym("buflen")], [sym("ret"), -34]],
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
            [sym("ret"), -38]
        ],
        [
            sym("routine"),
            "rt_pal_chmod",
            [[sym("path"), sym("i64")], [sym("mode"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("ret"), -38]
        ],
        [
            sym("routine"),
            "rt_pal_fcntl_cloexec",
            [[sym("fd"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("ret"), 0]
        ],
        [
            sym("routine"),
            "rt_pal_pipe",
            [[sym("fds_ptr"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("ret"), -38]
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
            [sym("ret"), -38]
        ],
        [
            sym("routine"),
            "rt_pal_fcntl_nonblock",
            [[sym("fd"), sym("i64")], [sym("on"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("if"), [sym("!="), [sym("call"), "rt_win_fd_kind", sym("fd")], 2], [sym("ret"), -38]],
            [
                sym("let"),
                [[sym("argp"), sym("ptr"), [sym("alloca"), 8]]],
                [sym("store"), sym("i64"), sym("argp"), 0, [sym("if"), [sym("!="), sym("on"), 0], 1, 0]],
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
                                        0,
                                        [sym("call"), "rt_win_fd_to_handle", sym("fd")],
                                        2147772030,
                                        [sym("ptr->i64"), sym("argp")]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("!="), sym("rc"), 0],
                        [sym("ret"), [sym("call"), "rt_win_wsa_neg_errno"]],
                        [sym("ret"), 0]
                    ]
                ]
            ]
        ]
    ]

# Provide clocks, RNG, process operations, and thread stack bounds.
# local
def xa_air_rt_pal_win_process_and_threads():
    return [
        [
            sym("routine"),
            "rt_pal_clock_ns",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [
                        sym("fp"),
                        sym("ptr"),
                        [sym("i64->ptr"), [sym("+"), [sym("sym-addr"), "rt_pal_futex_table"], 1032]]
                    ],
                    [sym("freq"), sym("i64"), [sym("load"), sym("i64"), sym("fp"), 0]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("freq"), 0],
                    [
                        sym("let"),
                        [[sym("fbuf"), sym("ptr"), [sym("alloca"), 8]]],
                        [sym("call-ext-raw-void"), "QueryPerformanceFrequency", 0, [sym("ptr->i64"), sym("fbuf")]],
                        [sym("set!"), sym("freq"), [sym("load"), sym("i64"), sym("fbuf"), 0]],
                        [sym("if"), [sym("<="), sym("freq"), 0], [sym("set!"), sym("freq"), 10000000]],
                        [sym("store"), sym("i64"), sym("fp"), 0, sym("freq")]
                    ]
                ],
                [
                    sym("let"),
                    [[sym("cbuf"), sym("ptr"), [sym("alloca"), 8]]],
                    [sym("call-ext-raw-void"), "QueryPerformanceCounter", 0, [sym("ptr->i64"), sym("cbuf")]],
                    [
                        sym("let*"),
                        [
                            [sym("cnt"), sym("i64"), [sym("load"), sym("i64"), sym("cbuf"), 0]],
                            [sym("sec"), sym("i64"), [sym("sdiv"), sym("cnt"), sym("freq")]],
                            [sym("rem"), sym("i64"), [sym("srem"), sym("cnt"), sym("freq")]]
                        ],
                        [
                            sym("ret"),
                            [
                                sym("+"),
                                [sym("*"), sym("sec"), 1000000000],
                                [sym("sdiv"), [sym("*"), sym("rem"), 1000000000], sym("freq")]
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
                [sym("<="), sym("ns"), 0],
                [sym("progn"), [sym("call-ext-raw-void"), "Sleep", 0, 0], [sym("ret"), 0]]
            ],
            [
                sym("let"),
                [[sym("ms"), sym("i64"), [sym("sdiv"), sym("ns"), 1000000]]],
                [sym("if"), [sym("=="), sym("ms"), 0], [sym("set!"), sym("ms"), 1]],
                [
                    sym("while"),
                    [sym(">"), sym("ms"), 0],
                    [
                        sym("let"),
                        [[sym("chunk"), sym("i64"), [sym("if"), [sym(">"), sym("ms"), 2147483647], 2147483647, sym("ms")]]],
                        [sym("call-ext-raw-void"), "Sleep", 0, sym("chunk")],
                        [sym("set!"), sym("ms"), [sym("-"), sym("ms"), sym("chunk")]]
                    ]
                ],
                [sym("ret"), 0]
            ]
        ],
        [
            sym("routine"),
            "rt_pal_getrandom",
            [[sym("buf"), sym("i64")], [sym("n"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("if"), [sym("<"), sym("n"), 0], [sym("ret"), -22]],
            [
                sym("let"),
                [[sym("off"), sym("i64"), 0]],
                [
                    sym("while"),
                    [sym("<"), sym("off"), sym("n")],
                    [
                        sym("let*"),
                        [
                            [sym("rem"), sym("i64"), [sym("-"), sym("n"), sym("off")]],
                            [sym("chunk"), sym("i64"), [sym("if"), [sym(">"), sym("rem"), 2147483647], 2147483647, sym("rem")]],
                            [
                                sym("st"),
                                sym("i64"),
                                [
                                    sym("zext"),
                                    sym("i64"),
                                    [
                                        sym("trunc"),
                                        sym("i32"),
                                        [sym("call-ext-raw"), "BCryptGenRandom", 0, 0, [sym("+"), sym("buf"), sym("off")], sym("chunk"), 2]
                                    ]
                                ]
                            ]
                        ],
                        [sym("if"), [sym("!="), sym("st"), 0], [sym("ret"), -5]],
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
            None,
            [sym("attrs"), sym("noguard")],
            [sym("call-ext-raw-void"), "ExitProcess", 0, sym("code")],
            [sym("ret")]
        ],
        [
            sym("routine"),
            "rt_pal_tid",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("ret"),
                [
                    sym("zext"),
                    sym("i64"),
                    [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "GetCurrentThreadId", 0]]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_pal_sched_yield",
            None,
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [sym("call-ext-raw-void"), "SwitchToThread", 0],
            [sym("ret")]
        ],
        [
            sym("routine"),
            "rt_pal_stack_limit",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("lo"), sym("ptr"), [sym("alloca"), 8]], [sym("hi"), sym("ptr"), [sym("alloca"), 8]]],
                [sym("store"), sym("i64"), sym("lo"), 0, 0],
                [
                    sym("call-ext-raw-void"),
                    "GetCurrentThreadStackLimits",
                    0,
                    [sym("ptr->i64"), sym("lo")],
                    [sym("ptr->i64"), sym("hi")]
                ],
                [
                    sym("let"),
                    [[sym("v"), sym("i64"), [sym("load"), sym("i64"), sym("lo"), 0]]],
                    [sym("if"), [sym("=="), sym("v"), 0], [sym("ret"), 0], [sym("ret"), [sym("+"), sym("v"), 65536]]]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_pal_stack_limit_raw",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [
                sym("let"),
                [[sym("lo"), sym("ptr"), [sym("alloca"), 8]], [sym("hi"), sym("ptr"), [sym("alloca"), 8]]],
                [sym("store"), sym("i64"), sym("lo"), 0, 0],
                [
                    sym("call-ext-raw-void"),
                    "GetCurrentThreadStackLimits",
                    0,
                    [sym("ptr->i64"), sym("lo")],
                    [sym("ptr->i64"), sym("hi")]
                ],
                [
                    sym("let"),
                    [[sym("v"), sym("i64"), [sym("load"), sym("i64"), sym("lo"), 0]]],
                    [sym("if"), [sym("=="), sym("v"), 0], [sym("ret"), 0], [sym("ret"), [sym("+"), sym("v"), 65536]]]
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
            [sym("ret"), -38]
        ],
        [
            sym("routine"),
            "rt_pal_thread_handle",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("ret"),
                [
                    sym("zext"),
                    sym("i64"),
                    [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "GetCurrentThreadId", 0]]
                ]
            ]
        ]
    ]

# Provide Win32 futex waits and wakes using SRW locks and condition variables.
# local
def xa_air_rt_pal_win_futex():
    return [
        [
            sym("routine"),
            "rt_pal_futex_table_init",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [sym("ret"), 0]
        ],
        [
            sym("routine"),
            "rt_pal_futex_table_destroy",
            None,
            sym("->"),
            None,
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
            [sym("if"), [sym("<"), sym("timeout_ns"), -1], [sym("ret"), -22]],
            [
                sym("let*"),
                [
                    [sym("tbl"), sym("i64"), [sym("sym-addr"), "rt_pal_futex_table"]],
                    [
                        sym("b"),
                        sym("i64"),
                        [sym("and"), [sym("xor"), [sym("shr"), sym("addr"), 3], [sym("shr"), sym("addr"), 11]], 63]
                    ],
                    [sym("srw"), sym("i64"), [sym("+"), sym("tbl"), [sym("*"), sym("b"), 8]]],
                    [sym("cv"), sym("i64"), [sym("+"), [sym("+"), sym("tbl"), 512], [sym("*"), sym("b"), 8]]],
                    [
                        sym("wc"),
                        sym("ptr"),
                        [sym("i64->ptr"), [sym("+"), [sym("+"), sym("tbl"), 2048], [sym("*"), sym("b"), 8]]]
                    ]
                ],
                [sym("call-ext-raw-void"), "AcquireSRWLockExclusive", 0, sym("srw")],
                [
                    sym("let"),
                    [
                        [
                            sym("cur"),
                            sym("i64"),
                            [sym("zext"), sym("i64"), [sym("load-acq"), sym("i32"), [sym("i64->ptr"), sym("addr")], 0]]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("!="), sym("cur"), [sym("and"), sym("expected"), 4294967295]],
                        [
                            sym("progn"),
                            [sym("call-ext-raw-void"), "ReleaseSRWLockExclusive", 0, sym("srw")],
                            [sym("ret"), -11]
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("timeout_ns"), 0],
                    [
                        sym("progn"),
                        [sym("call-ext-raw-void"), "ReleaseSRWLockExclusive", 0, sym("srw")],
                        [sym("ret"), -110]
                    ]
                ],
                [
                    sym("let"),
                    [[sym("tms"), sym("i64"), 4294967295]],
                    [
                        sym("if"),
                        [sym(">"), sym("timeout_ns"), 0],
                        [
                            sym("if"),
                            [sym(">"), sym("timeout_ns"), 4294967294000000],
                            [sym("set!"), sym("tms"), 4294967294],
                            [sym("set!"), sym("tms"), [sym("sdiv"), [sym("+"), sym("timeout_ns"), 999999], 1000000]]
                        ]
                    ],
                    [sym("store"), sym("i64"), sym("wc"), 0, [sym("+"), [sym("load"), sym("i64"), sym("wc"), 0], 1]],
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
                                        [sym("call-ext-raw"), "SleepConditionVariableSRW", 0, sym("cv"), sym("srw"), sym("tms"), 0]
                                    ]
                                ]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("ok"), 0],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("e"),
                                        sym("i64"),
                                        [sym("zext"), sym("i64"), [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "GetLastError", 0]]]
                                    ]
                                ],
                                [sym("store"), sym("i64"), sym("wc"), 0, [sym("-"), [sym("load"), sym("i64"), sym("wc"), 0], 1]],
                                [sym("call-ext-raw-void"), "ReleaseSRWLockExclusive", 0, sym("srw")],
                                [sym("if"), [sym("=="), sym("e"), 1460], [sym("ret"), -110]],
                                [sym("ret"), [sym("-"), 0, [sym("call"), "rt_pal_map_os_errno", sym("e")]]]
                            ]
                        ],
                        [sym("store"), sym("i64"), sym("wc"), 0, [sym("-"), [sym("load"), sym("i64"), sym("wc"), 0], 1]],
                        [sym("call-ext-raw-void"), "ReleaseSRWLockExclusive", 0, sym("srw")],
                        [sym("ret"), 0]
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
            [sym("if"), [sym("<="), sym("count"), 0], [sym("ret"), 0]],
            [
                sym("let*"),
                [
                    [sym("tbl"), sym("i64"), [sym("sym-addr"), "rt_pal_futex_table"]],
                    [
                        sym("b"),
                        sym("i64"),
                        [sym("and"), [sym("xor"), [sym("shr"), sym("addr"), 3], [sym("shr"), sym("addr"), 11]], 63]
                    ],
                    [sym("srw"), sym("i64"), [sym("+"), sym("tbl"), [sym("*"), sym("b"), 8]]],
                    [sym("cv"), sym("i64"), [sym("+"), [sym("+"), sym("tbl"), 512], [sym("*"), sym("b"), 8]]],
                    [
                        sym("wc"),
                        sym("ptr"),
                        [sym("i64->ptr"), [sym("+"), [sym("+"), sym("tbl"), 2048], [sym("*"), sym("b"), 8]]]
                    ]
                ],
                [sym("call-ext-raw-void"), "AcquireSRWLockExclusive", 0, sym("srw")],
                [
                    sym("let"),
                    [[sym("w"), sym("i64"), [sym("load"), sym("i64"), sym("wc"), 0]]],
                    [
                        sym("if"),
                        [sym(">"), sym("w"), 0],
                        [sym("call-ext-raw-void"), "WakeAllConditionVariable", 0, sym("cv")]
                    ],
                    [sym("call-ext-raw-void"), "ReleaseSRWLockExclusive", 0, sym("srw")],
                    [sym("if"), [sym("<"), sym("w"), sym("count")], [sym("ret"), sym("w")], [sym("ret"), sym("count")]]
                ]
            ]
        ]
    ]

# Initialize Winsock and translate PAL socket handles, addresses, and flags.
# local
def xa_air_rt_pal_win_socket_helpers():
    return [
        [
            sym("routine"),
            "rt_win_wsa_ensure",
            None,
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("tbl"), sym("i64"), [sym("sym-addr"), "rt_pal_futex_table"]],
                    [sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("tbl"), 1040]]]
                ],
                [
                    sym("if"),
                    [sym("=="), [sym("load-acq"), sym("i64"), sym("sp"), 0], 0],
                    [
                        sym("let*"),
                        [
                            [sym("wsa"), sym("ptr"), [sym("alloca"), 408]],
                            [
                                sym("rc"),
                                sym("i64"),
                                [
                                    sym("sext"),
                                    sym("i64"),
                                    [
                                        sym("trunc"),
                                        sym("i32"),
                                        [sym("call-ext-raw"), "WSAStartup", 0, 514, [sym("ptr->i64"), sym("wsa")]]
                                    ]
                                ]
                            ]
                        ],
                        [sym("if"), [sym("=="), sym("rc"), 0], [sym("store-rel"), sym("i64"), sym("sp"), 0, 1]]
                    ]
                ]
            ],
            [sym("ret")]
        ],
        [
            sym("routine"),
            "rt_win_wsa_neg_errno",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [
                        sym("e"),
                        sym("i64"),
                        [sym("zext"), sym("i64"), [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "WSAGetLastError", 0]]]
                    ]
                ],
                [sym("ret"), [sym("-"), 0, [sym("call"), "rt_pal_map_os_errno", sym("e")]]]
            ]
        ],
        [
            sym("routine"),
            "rt_win_sock_of",
            [[sym("fd"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [sym("if"), [sym("!="), [sym("call"), "rt_win_fd_kind", sym("fd")], 2], [sym("ret"), -1]],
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
                [sym("or"), [sym("=="), sym("addr"), 0], [sym("<"), sym("len"), 2], [sym(">"), sym("len"), 128]],
                [sym("ret"), sym("addr")]
            ],
            [sym("memcpy"), [sym("i64->ptr"), sym("tmp")], [sym("i64->ptr"), sym("addr")], sym("len")],
            [
                sym("if"),
                [
                    sym("=="),
                    [sym("zext"), sym("i64"), [sym("load"), sym("i16"), [sym("i64->ptr"), sym("tmp")], 0]],
                    10
                ],
                [sym("store"), sym("i16"), [sym("i64->ptr"), sym("tmp")], 0, [sym("trunc"), sym("i16"), 23]]
            ],
            [sym("ret"), sym("tmp")]
        ],
        [
            sym("routine"),
            "rt_win_sa_out",
            [[sym("addr"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [
                sym("if"),
                [sym("!="), sym("addr"), 0],
                [
                    sym("if"),
                    [
                        sym("=="),
                        [sym("zext"), sym("i64"), [sym("load"), sym("i16"), [sym("i64->ptr"), sym("addr")], 0]],
                        23
                    ],
                    [sym("store"), sym("i16"), [sym("i64->ptr"), sym("addr")], 0, [sym("trunc"), sym("i16"), 10]]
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
                [[sym("w"), sym("i64"), [sym("and"), sym("fl"), 3]]],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("fl"), 256], 0],
                    [sym("set!"), sym("w"), [sym("or"), sym("w"), 8]]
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
                [[sym("p"), sym("ptr"), [sym("alloca"), 16]]],
                [sym("store"), sym("i64"), sym("p"), 0, sym("s")],
                [sym("store"), sym("i16"), sym("p"), 8, [sym("trunc"), sym("i16"), sym("want")]],
                [sym("store"), sym("i16"), sym("p"), 10, [sym("trunc"), sym("i16"), 0]],
                [
                    sym("let"),
                    [
                        [
                            sym("rc"),
                            sym("i64"),
                            [
                                sym("sext"),
                                sym("i64"),
                                [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "WSAPoll", 0, [sym("ptr->i64"), sym("p")], 1, 0]]
                            ]
                        ]
                    ],
                    [sym("if"), [sym(">"), sym("rc"), 0], [sym("ret"), 1], [sym("ret"), 0]]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_win_sock_flags",
            [[sym("s"), sym("i64")], [sym("fl"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("!="), [sym("and"), sym("fl"), 2048], 0],
                [
                    sym("let"),
                    [[sym("argp"), sym("ptr"), [sym("alloca"), 8]]],
                    [sym("store"), sym("i64"), sym("argp"), 0, 1],
                    [sym("call-ext-raw-void"), "ioctlsocket", 0, sym("s"), 2147772030, [sym("ptr->i64"), sym("argp")]]
                ]
            ],
            [sym("ret")]
        ]
    ]

# Provide Winsock connection setup and datagram I/O.
# local
def xa_air_rt_pal_win_socket_io():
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
                    [sym("wd"), sym("i64"), [sym("if"), [sym("=="), sym("domain"), 10], 23, sym("domain")]],
                    [
                        sym("s"),
                        sym("i64"),
                        [sym("call-ext-raw"), "socket", 0, sym("wd"), [sym("and"), sym("stype"), 15], sym("proto")]
                    ]
                ],
                [sym("if"), [sym("=="), sym("s"), -1], [sym("ret"), [sym("call"), "rt_win_wsa_neg_errno"]]],
                [sym("call-void"), "rt_win_sock_flags", sym("s"), sym("stype")],
                [
                    sym("let"),
                    [[sym("fd"), sym("i64"), [sym("call"), "rt_win_fd_alloc", sym("s"), 2]]],
                    [sym("if"), [sym("<"), sym("fd"), 0], [sym("call-ext-raw-void"), "closesocket", 0, sym("s")]],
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
                    [sym("tmp"), sym("ptr"), [sym("alloca"), 128]]
                ],
                [sym("if"), [sym("=="), sym("s"), -1], [sym("ret"), -88]],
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
                                        0,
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
                        [sym("<"), sym("rc"), 0],
                        [sym("ret"), [sym("call"), "rt_win_wsa_neg_errno"]],
                        [sym("ret"), 0]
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
                [sym("if"), [sym("=="), sym("s"), -1], [sym("ret"), -88]],
                [
                    sym("let"),
                    [
                        [
                            sym("rc"),
                            sym("i64"),
                            [
                                sym("sext"),
                                sym("i64"),
                                [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "listen", 0, sym("s"), sym("backlog")]]
                            ]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("<"), sym("rc"), 0],
                        [sym("ret"), [sym("call"), "rt_win_wsa_neg_errno"]],
                        [sym("ret"), 0]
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
                [sym("if"), [sym("=="), sym("ls"), -1], [sym("ret"), -88]],
                [
                    sym("let"),
                    [
                        [
                            sym("s"),
                            sym("i64"),
                            [sym("call-ext-raw"), "accept", 0, sym("ls"), sym("addr"), sym("addrlen_ptr")]
                        ]
                    ],
                    [sym("if"), [sym("=="), sym("s"), -1], [sym("ret"), [sym("call"), "rt_win_wsa_neg_errno"]]],
                    [sym("call-void"), "rt_win_sa_out", sym("addr")],
                    [sym("call-void"), "rt_win_sock_flags", sym("s"), sym("flags")],
                    [
                        sym("let"),
                        [[sym("nfd"), sym("i64"), [sym("call"), "rt_win_fd_alloc", sym("s"), 2]]],
                        [sym("if"), [sym("<"), sym("nfd"), 0], [sym("call-ext-raw-void"), "closesocket", 0, sym("s")]],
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
                    [sym("tmp"), sym("ptr"), [sym("alloca"), 128]]
                ],
                [sym("if"), [sym("=="), sym("s"), -1], [sym("ret"), -88]],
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
                                        0,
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
                        [sym("<"), sym("rc"), 0],
                        [sym("ret"), [sym("call"), "rt_win_wsa_neg_errno"]],
                        [sym("ret"), 0]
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
            [sym("if"), [sym("<"), sym("n"), 0], [sym("ret"), -22]],
            [
                sym("let"),
                [
                    [sym("s"), sym("i64"), [sym("call"), "rt_win_sock_of", sym("fd")]],
                    [sym("tmp"), sym("ptr"), [sym("alloca"), 128]],
                    [sym("cnt"), sym("i64"), sym("n")]
                ],
                [sym("if"), [sym("=="), sym("s"), -1], [sym("ret"), -88]],
                [sym("if"), [sym(">"), sym("cnt"), 2147483647], [sym("set!"), sym("cnt"), 2147483647]],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("flags"), 64], 0],
                    [sym("if"), [sym("=="), [sym("call"), "rt_win_sock_ready", sym("s"), 16], 0], [sym("ret"), -11]]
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
                                        0,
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
                        [sym("<"), sym("rc"), 0],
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
            [sym("if"), [sym("<"), sym("n"), 0], [sym("ret"), -22]],
            [
                sym("let"),
                [
                    [sym("s"), sym("i64"), [sym("call"), "rt_win_sock_of", sym("fd")]],
                    [sym("cnt"), sym("i64"), sym("n")]
                ],
                [sym("if"), [sym("=="), sym("s"), -1], [sym("ret"), -88]],
                [sym("if"), [sym(">"), sym("cnt"), 2147483647], [sym("set!"), sym("cnt"), 2147483647]],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("flags"), 64], 0],
                    [sym("if"), [sym("=="), [sym("call"), "rt_win_sock_ready", sym("s"), 256], 0], [sym("ret"), -11]]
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
                                        0,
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
                    [sym("if"), [sym("<"), sym("rc"), 0], [sym("ret"), [sym("call"), "rt_win_wsa_neg_errno"]]],
                    [sym("call-void"), "rt_win_sa_out", sym("addr")],
                    [sym("ret"), sym("rc")]
                ]
            ]
        ]
    ]

# Translate socket options and provide option access and shutdown.
# local
def xa_air_rt_pal_win_socket_options():
    return [
        [
            sym("routine"),
            "rt_win_sol_opt",
            [[sym("opt"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [sym("if"), [sym("=="), sym("opt"), 2], [sym("ret"), 4]],
            [sym("if"), [sym("=="), sym("opt"), 3], [sym("ret"), 4104]],
            [sym("if"), [sym("=="), sym("opt"), 4], [sym("ret"), 4103]],
            [sym("if"), [sym("=="), sym("opt"), 6], [sym("ret"), 32]],
            [sym("if"), [sym("=="), sym("opt"), 7], [sym("ret"), 4097]],
            [sym("if"), [sym("=="), sym("opt"), 8], [sym("ret"), 4098]],
            [sym("if"), [sym("=="), sym("opt"), 9], [sym("ret"), 8]],
            [sym("if"), [sym("=="), sym("opt"), 13], [sym("ret"), 128]],
            [sym("if"), [sym("=="), sym("opt"), 20], [sym("ret"), 4102]],
            [sym("if"), [sym("=="), sym("opt"), 21], [sym("ret"), 4101]],
            [sym("ret"), -1]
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
                    [sym("tmp"), sym("ptr"), [sym("alloca"), 16]]
                ],
                [sym("if"), [sym("=="), sym("s"), -1], [sym("ret"), -88]],
                [
                    sym("if"),
                    [sym("=="), sym("level"), 1],
                    [
                        sym("progn"),
                        [sym("set!"), sym("wl"), 65535],
                        [sym("set!"), sym("wo"), [sym("call"), "rt_win_sol_opt", sym("optname")]],
                        [sym("if"), [sym("<"), sym("wo"), 0], [sym("ret"), -92]],
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym("or"), [sym("=="), sym("optname"), 20], [sym("=="), sym("optname"), 21]],
                                [sym(">="), sym("optlen"), 16]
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
                                            [sym("*"), [sym("load"), sym("i64"), sym("tv"), 0], 1000],
                                            [sym("sdiv"), [sym("load"), sym("i64"), sym("tv"), 8], 1000]
                                        ]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("and"), [sym("=="), sym("ms"), 0], [sym(">"), [sym("load"), sym("i64"), sym("tv"), 8], 0]],
                                    [sym("set!"), sym("ms"), 1]
                                ],
                                [sym("store"), sym("i32"), sym("tmp"), 0, [sym("trunc"), sym("i32"), sym("ms")]],
                                [sym("set!"), sym("vp"), [sym("ptr->i64"), sym("tmp")]],
                                [sym("set!"), sym("vl"), 4]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("and"), [sym("=="), sym("optname"), 13], [sym(">="), sym("optlen"), 8]],
                            [
                                sym("let"),
                                [[sym("lp"), sym("ptr"), [sym("i64->ptr"), sym("optval")]]],
                                [
                                    sym("store"),
                                    sym("i16"),
                                    sym("tmp"),
                                    0,
                                    [sym("trunc"), sym("i16"), [sym("load"), sym("i32"), sym("lp"), 0]]
                                ],
                                [
                                    sym("store"),
                                    sym("i16"),
                                    sym("tmp"),
                                    2,
                                    [sym("trunc"), sym("i16"), [sym("load"), sym("i32"), sym("lp"), 4]]
                                ],
                                [sym("set!"), sym("vp"), [sym("ptr->i64"), sym("tmp")]],
                                [sym("set!"), sym("vl"), 4]
                            ]
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [sym("and"), [sym("=="), sym("level"), 41], [sym("=="), sym("optname"), 26]],
                    [sym("set!"), sym("wo"), 27]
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
                                    [sym("call-ext-raw"), "setsockopt", 0, sym("s"), sym("wl"), sym("wo"), sym("vp"), sym("vl")]
                                ]
                            ]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("<"), sym("rc"), 0],
                        [sym("ret"), [sym("call"), "rt_win_wsa_neg_errno"]],
                        [sym("ret"), 0]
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
                [sym("if"), [sym("=="), sym("s"), -1], [sym("ret"), -88]],
                [
                    sym("if"),
                    [sym("=="), sym("level"), 1],
                    [
                        sym("progn"),
                        [sym("set!"), sym("wl"), 65535],
                        [sym("set!"), sym("wo"), [sym("call"), "rt_win_sol_opt", sym("optname")]],
                        [sym("if"), [sym("<"), sym("wo"), 0], [sym("ret"), -92]]
                    ]
                ],
                [
                    sym("if"),
                    [sym("and"), [sym("=="), sym("level"), 41], [sym("=="), sym("optname"), 26]],
                    [sym("set!"), sym("wo"), 27]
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
                    [sym("if"), [sym("<"), sym("rc"), 0], [sym("ret"), [sym("call"), "rt_win_wsa_neg_errno"]]],
                    [
                        sym("if"),
                        [sym("and"), [sym("=="), sym("level"), 1], [sym("=="), sym("optname"), 4]],
                        [
                            sym("let"),
                            [
                                [
                                    sym("ev"),
                                    sym("i64"),
                                    [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("optval")], 0]]
                                ]
                            ],
                            [
                                sym("store"),
                                sym("i32"),
                                [sym("i64->ptr"), sym("optval")],
                                0,
                                [sym("trunc"), sym("i32"), [sym("call"), "rt_pal_map_os_errno", sym("ev")]]
                            ]
                        ]
                    ],
                    [sym("ret"), 0]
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
                [sym("if"), [sym("=="), sym("s"), -1], [sym("ret"), -88]],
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
                                    [sym("call-ext-raw"), "getsockname", 0, sym("s"), sym("addr"), sym("addrlen_ptr")]
                                ]
                            ]
                        ]
                    ],
                    [sym("if"), [sym("<"), sym("rc"), 0], [sym("ret"), [sym("call"), "rt_win_wsa_neg_errno"]]],
                    [sym("call-void"), "rt_win_sa_out", sym("addr")],
                    [sym("ret"), 0]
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
                [sym("if"), [sym("=="), sym("s"), -1], [sym("ret"), -88]],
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
                                    [sym("call-ext-raw"), "getpeername", 0, sym("s"), sym("addr"), sym("addrlen_ptr")]
                                ]
                            ]
                        ]
                    ],
                    [sym("if"), [sym("<"), sym("rc"), 0], [sym("ret"), [sym("call"), "rt_win_wsa_neg_errno"]]],
                    [sym("call-void"), "rt_win_sa_out", sym("addr")],
                    [sym("ret"), 0]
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
                [sym("if"), [sym("=="), sym("s"), -1], [sym("ret"), -88]],
                [
                    sym("let"),
                    [
                        [
                            sym("rc"),
                            sym("i64"),
                            [
                                sym("sext"),
                                sym("i64"),
                                [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "shutdown", 0, sym("s"), sym("how")]]
                            ]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("<"), sym("rc"), 0],
                        [sym("ret"), [sym("call"), "rt_win_wsa_neg_errno"]],
                        [sym("ret"), 0]
                    ]
                ]
            ]
        ]
    ]

# Translate poll event masks and poll Win32 sockets.
# local
def xa_air_rt_pal_win_poll():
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
                [[sym("r"), sym("i64"), 0]],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("w"), 768], 0],
                    [sym("set!"), sym("r"), [sym("or"), sym("r"), 1]]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("w"), 1024], 0],
                    [sym("set!"), sym("r"), [sym("or"), sym("r"), 2]]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("w"), 48], 0],
                    [sym("set!"), sym("r"), [sym("or"), sym("r"), 4]]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("w"), 1], 0],
                    [sym("set!"), sym("r"), [sym("or"), sym("r"), 8]]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("w"), 2], 0],
                    [sym("set!"), sym("r"), [sym("or"), sym("r"), 16]]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("w"), 4], 0],
                    [sym("set!"), sym("r"), [sym("or"), sym("r"), 32]]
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
            [sym("if"), [sym("or"), [sym("<"), sym("nfds"), 0], [sym(">"), sym("nfds"), 64]], [sym("ret"), -22]],
            [
                sym("let"),
                [
                    [sym("wp"), sym("ptr"), [sym("alloca"), 1024]],
                    [sym("i"), sym("i64"), 0],
                    [sym("nsock"), sym("i64"), 0],
                    [sym("nready"), sym("i64"), 0]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("i"), sym("nfds")],
                    [
                        sym("let*"),
                        [
                            [sym("lp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("fds"), [sym("*"), sym("i"), 8]]]],
                            [sym("fd"), sym("i64"), [sym("sext"), sym("i64"), [sym("load"), sym("i32"), sym("lp"), 0]]],
                            [sym("ev"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i16"), sym("lp"), 4]]],
                            [
                                sym("wq"),
                                sym("ptr"),
                                [sym("i64->ptr"), [sym("+"), [sym("ptr->i64"), sym("wp")], [sym("*"), sym("i"), 16]]]
                            ]
                        ],
                        [sym("store"), sym("i16"), sym("lp"), 6, [sym("trunc"), sym("i16"), 0]],
                        [sym("store"), sym("i64"), sym("wq"), 0, -1],
                        [sym("store"), sym("i16"), sym("wq"), 8, [sym("trunc"), sym("i16"), 0]],
                        [sym("store"), sym("i16"), sym("wq"), 10, [sym("trunc"), sym("i16"), 0]],
                        [
                            sym("if"),
                            [sym(">="), sym("fd"), 0],
                            [
                                sym("let"),
                                [[sym("k"), sym("i64"), [sym("call"), "rt_win_fd_kind", sym("fd")]]],
                                [
                                    sym("if"),
                                    [sym("=="), sym("k"), 2],
                                    [
                                        sym("let"),
                                        [[sym("wev"), sym("i64"), 0]],
                                        [
                                            sym("if"),
                                            [sym("!="), [sym("and"), sym("ev"), 1], 0],
                                            [sym("set!"), sym("wev"), [sym("or"), sym("wev"), 256]]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("!="), [sym("and"), sym("ev"), 4], 0],
                                            [sym("set!"), sym("wev"), [sym("or"), sym("wev"), 16]]
                                        ],
                                        [sym("store"), sym("i64"), sym("wq"), 0, [sym("call"), "rt_win_fd_to_handle", sym("fd")]],
                                        [sym("store"), sym("i16"), sym("wq"), 8, [sym("trunc"), sym("i16"), sym("wev")]],
                                        [sym("set!"), sym("nsock"), [sym("+"), sym("nsock"), 1]]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("=="), sym("k"), 0],
                                        [
                                            sym("progn"),
                                            [sym("store"), sym("i16"), sym("lp"), 6, [sym("trunc"), sym("i16"), 32]],
                                            [sym("set!"), sym("nready"), [sym("+"), sym("nready"), 1]]
                                        ],
                                        [
                                            sym("let"),
                                            [[sym("rv"), sym("i64"), [sym("and"), sym("ev"), 5]]],
                                            [
                                                sym("if"),
                                                [sym("!="), sym("rv"), 0],
                                                [
                                                    sym("progn"),
                                                    [sym("store"), sym("i16"), sym("lp"), 6, [sym("trunc"), sym("i16"), sym("rv")]],
                                                    [sym("set!"), sym("nready"), [sym("+"), sym("nready"), 1]]
                                                ]
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("nsock"), 0],
                    [
                        sym("progn"),
                        [
                            sym("if"),
                            [sym("=="), sym("nready"), 0],
                            [
                                sym("if"),
                                [sym(">"), sym("timeout_ms"), 0],
                                [sym("call-ext-raw-void"), "Sleep", 0, sym("timeout_ms")],
                                [sym("if"), [sym("<"), sym("timeout_ms"), 0], [sym("call-ext-raw-void"), "Sleep", 0, 4294967295]]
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
                                        0,
                                        [sym("ptr->i64"), sym("wp")],
                                        sym("nfds"),
                                        [sym("if"), [sym(">"), sym("nready"), 0], 0, sym("timeout_ms")]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    [sym("if"), [sym("<"), sym("rc"), 0], [sym("ret"), [sym("call"), "rt_win_wsa_neg_errno"]]],
                    [sym("set!"), sym("i"), 0],
                    [
                        sym("while"),
                        [sym("<"), sym("i"), sym("nfds")],
                        [
                            sym("let"),
                            [
                                [
                                    sym("wq"),
                                    sym("ptr"),
                                    [sym("i64->ptr"), [sym("+"), [sym("ptr->i64"), sym("wp")], [sym("*"), sym("i"), 16]]]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("!="), [sym("load"), sym("i64"), sym("wq"), 0], -1],
                                [
                                    sym("let"),
                                    [
                                        [
                                            sym("lr"),
                                            sym("i64"),
                                            [
                                                sym("call"),
                                                "rt_win_poll_rev",
                                                [sym("zext"), sym("i64"), [sym("load"), sym("i16"), sym("wq"), 10]]
                                            ]
                                        ]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("!="), sym("lr"), 0],
                                        [
                                            sym("progn"),
                                            [
                                                sym("store"),
                                                sym("i16"),
                                                [sym("i64->ptr"), [sym("+"), sym("fds"), [sym("*"), sym("i"), 8]]],
                                                6,
                                                [sym("trunc"), sym("i16"), sym("lr")]
                                            ],
                                            [sym("set!"), sym("nready"), [sym("+"), sym("nready"), 1]]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                    ],
                    [sym("ret"), sym("nready")]
                ]
            ]
        ]
    ]

# Bridge the legacy Linux syscall surface or report unsupported calls.
# local
def xa_air_rt_pal_win_compat():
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
                [sym("!="), [sym("and"), sym("flags"), 32], 0],
                [sym("ret"), [sym("call"), "rt_pal_mmap_anon", sym("sz")]]
            ],
            [sym("ret"), -38]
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
                [[sym("pf"), sym("i64"), [sym("and"), sym("lfl"), 3]]],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("lfl"), 64], 0],
                    [sym("set!"), sym("pf"), [sym("or"), sym("pf"), 4]]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("lfl"), 512], 0],
                    [sym("set!"), sym("pf"), [sym("or"), sym("pf"), 8]]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("lfl"), 1024], 0],
                    [sym("set!"), sym("pf"), [sym("or"), sym("pf"), 16]]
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
                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("kp")], 0],
                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("up")], 0]
                    ],
                    100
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
                [[sym("ns"), sym("i64"), 0], [sym("fb"), sym("ptr"), [sym("alloca"), 32]]],
                [
                    sym("if"),
                    [sym("or"), [sym("=="), sym("clk"), 0], [sym("=="), sym("clk"), 5]],
                    [
                        sym("progn"),
                        [sym("call-ext-raw-void"), "GetSystemTimePreciseAsFileTime", 0, [sym("ptr->i64"), sym("fb")]],
                        [
                            sym("set!"),
                            sym("ns"),
                            [sym("*"), [sym("-"), [sym("load"), sym("i64"), sym("fb"), 0], 116444736000000000], 100]
                        ]
                    ],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("=="), sym("clk"), 1],
                            [sym("=="), sym("clk"), 4],
                            [sym("=="), sym("clk"), 6],
                            [sym("=="), sym("clk"), 7]
                        ],
                        [sym("set!"), sym("ns"), [sym("call"), "rt_pal_clock_ns"]],
                        [
                            sym("if"),
                            [sym("or"), [sym("=="), sym("clk"), 2], [sym("=="), sym("clk"), 3]],
                            [
                                sym("let*"),
                                [
                                    [sym("hp"), sym("i64"), [sym("if"), [sym("=="), sym("clk"), 2], -1, -2]],
                                    [sym("b"), sym("i64"), [sym("ptr->i64"), sym("fb")]],
                                    [
                                        sym("ok"),
                                        sym("i64"),
                                        [
                                            sym("if"),
                                            [sym("=="), sym("clk"), 2],
                                            [
                                                sym("zext"),
                                                sym("i64"),
                                                [
                                                    sym("trunc"),
                                                    sym("i32"),
                                                    [
                                                        sym("call-ext-raw"),
                                                        "GetProcessTimes",
                                                        0,
                                                        sym("hp"),
                                                        sym("b"),
                                                        [sym("+"), sym("b"), 8],
                                                        [sym("+"), sym("b"), 16],
                                                        [sym("+"), sym("b"), 24]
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
                                                        0,
                                                        sym("hp"),
                                                        sym("b"),
                                                        [sym("+"), sym("b"), 8],
                                                        [sym("+"), sym("b"), 16],
                                                        [sym("+"), sym("b"), 24]
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ]
                                ],
                                [sym("if"), [sym("=="), sym("ok"), 0], [sym("ret"), [sym("call"), "rt_pal_neg_errno"]]],
                                [
                                    sym("set!"),
                                    sym("ns"),
                                    [sym("call"), "rt_win_ft_sum_ns", [sym("+"), sym("b"), 16], [sym("+"), sym("b"), 24]]
                                ]
                            ],
                            [sym("ret"), -22]
                        ]
                    ]
                ],
                [
                    sym("let"),
                    [[sym("tsp"), sym("ptr"), [sym("i64->ptr"), sym("ts_i")]]],
                    [sym("store"), sym("i64"), sym("tsp"), 0, [sym("sdiv"), sym("ns"), 1000000000]],
                    [sym("store"), sym("i64"), sym("tsp"), 8, [sym("srem"), sym("ns"), 1000000000]]
                ],
                [sym("ret"), 0]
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
                            [sym("*"), [sym("load"), sym("i64"), sym("rp"), 0], 1000000000],
                            [sym("load"), sym("i64"), sym("rp"), 8]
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
                [[sym("cmd"), sym("i64"), [sym("and"), sym("op"), 127]]],
                [
                    sym("if"),
                    [sym("=="), sym("cmd"), 0],
                    [
                        sym("let"),
                        [[sym("tns"), sym("i64"), -1]],
                        [
                            sym("if"),
                            [sym("!="), sym("ts_i"), 0],
                            [
                                sym("let*"),
                                [
                                    [sym("tp"), sym("ptr"), [sym("i64->ptr"), sym("ts_i")]],
                                    [sym("sec"), sym("i64"), [sym("load"), sym("i64"), sym("tp"), 0]],
                                    [sym("nsec"), sym("i64"), [sym("load"), sym("i64"), sym("tp"), 8]]
                                ],
                                [
                                    sym("if"),
                                    [
                                        sym("or"),
                                        [sym("<"), sym("sec"), 0],
                                        [sym("<"), sym("nsec"), 0],
                                        [sym(">="), sym("nsec"), 1000000000]
                                    ],
                                    [sym("ret"), -22]
                                ],
                                [
                                    sym("set!"),
                                    sym("tns"),
                                    [
                                        sym("if"),
                                        [
                                            sym("or"),
                                            [sym(">"), sym("sec"), 9223372036],
                                            [sym("and"), [sym("=="), sym("sec"), 9223372036], [sym(">"), sym("nsec"), 854775807]]
                                        ],
                                        9223372036854775807,
                                        [sym("+"), [sym("*"), sym("sec"), 1000000000], sym("nsec")]
                                    ]
                                ]
                            ]
                        ],
                        [sym("ret"), [sym("call"), "rt_pal_futex_wait", sym("addr"), sym("val"), sym("tns")]]
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("cmd"), 1],
                    [sym("ret"), [sym("call"), "rt_pal_futex_wake", sym("addr"), sym("val")]]
                ],
                [sym("ret"), -38]
            ]
        ],
        [
            sym("routine"),
            "rt_pal_sys_fcntl",
            [[sym("fd"), sym("i64")], [sym("cmd"), sym("i64")], [sym("arg"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("ret"), -38]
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
                [[sym("ms"), sym("i64"), -1]],
                [
                    sym("if"),
                    [sym("!="), sym("ts_i"), 0],
                    [
                        sym("let"),
                        [[sym("tp"), sym("ptr"), [sym("i64->ptr"), sym("ts_i")]]],
                        [
                            sym("set!"),
                            sym("ms"),
                            [
                                sym("+"),
                                [sym("*"), [sym("load"), sym("i64"), sym("tp"), 0], 1000],
                                [sym("sdiv"), [sym("load"), sym("i64"), sym("tp"), 8], 1000000]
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
            [sym("ret"), -38]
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
            [sym("ret"), -38]
        ],
        [
            sym("routine"),
            "rt_pal_sys_fchmod",
            [[sym("fd"), sym("i64")], [sym("mode"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("ret"), -38]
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
            [sym("ret"), -38]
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
            [sym("ret"), -38]
        ],
        [
            sym("routine"),
            "rt_pal_sys_kill",
            [[sym("pid"), sym("i64")], [sym("sig"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("ret"), -38]
        ],
        [
            sym("routine"),
            "rt_pal_sys_dup3",
            [[sym("oldfd"), sym("i64")], [sym("newfd"), sym("i64")], [sym("flags"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("ret"), -38]
        ],
        [
            sym("routine"),
            "rt_pal_sys_ioctl",
            [[sym("fd"), sym("i64")], [sym("req"), sym("i64")], [sym("arg"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("ret"), -38]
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
            [sym("ret"), -38]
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
            [sym("ret"), -38]
        ],
        [
            sym("routine"),
            "rt_pal_sys_getrlimit",
            [[sym("res"), sym("i64")], [sym("rlim"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("ret"), -38]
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
            [sym("ret"), -38]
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
            [sym("ret"), -38]
        ]
    ]

# Initialize library TLS and attach caller threads under the lifecycle lock.
# local
def xa_air_rt_pal_win_init_and_attach():
    return [
        [
            sym("routine"),
            "rt_lib_ensure_init_locked",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [
                sym("let"),
                [
                    [
                        sym("st"),
                        sym("i64"),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_init_state"]], 0]
                    ]
                ],
                [sym("if"), [sym("=="), sym("st"), 1], [sym("ret"), 0]],
                [sym("if"), [sym("!="), sym("st"), 0], [sym("ret"), -1]]
            ],
            [
                sym("let"),
                [[sym("frc"), sym("i64"), [sym("call"), "rt_pal_futex_table_init"]]],
                [
                    sym("if"),
                    [sym("!="), sym("frc"), 0],
                    [
                        sym("progn"),
                        [
                            sym("call-void"),
                            "rt_lib_set_init_err",
                            [sym("+"), [sym("-"), [sym("val->i64"), [sym("data"), "rt_d_lib_init_fail"]], 2], 16]
                        ],
                        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_init_state"]], 0, -1],
                        [sym("ret"), -1]
                    ]
                ]
            ],
            [
                sym("let"),
                [[sym("itc"), sym("i64"), [sym("call"), "rt_lib_alloc_tc_raw", 1]]],
                [
                    sym("if"),
                    [sym("=="), sym("itc"), 0],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_pal_futex_table_destroy"],
                        [
                            sym("call-void"),
                            "rt_lib_set_init_err",
                            [sym("+"), [sym("-"), [sym("val->i64"), [sym("data"), "rt_d_lib_init_fail"]], 2], 16]
                        ],
                        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_init_state"]], 0, -1],
                        [sym("ret"), -1]
                    ]
                ],
                [
                    sym("let"),
                    [[sym("irc"), sym("i64"), [sym("call"), "rt_lib_run_init_on_tc", sym("itc")]]],
                    [
                        sym("if"),
                        [sym("!="), sym("irc"), 0],
                        [
                            sym("progn"),
                            [
                                sym("if"),
                                [
                                    sym("!="),
                                    [
                                        sym("zext"),
                                        sym("i64"),
                                        [sym("load"), sym("i8"), [sym("i64->ptr"), [sym("+"), sym("itc"), 65536]], 0]
                                    ],
                                    0
                                ],
                                [sym("call-void"), "rt_lib_set_init_err", [sym("+"), sym("itc"), 65536]],
                                [
                                    sym("call-void"),
                                    "rt_lib_set_init_err",
                                    [sym("+"), [sym("-"), [sym("val->i64"), [sym("data"), "rt_d_lib_init_fail"]], 2], 16]
                                ]
                            ],
                            [sym("call-void"), "rt_lib_tc_free", sym("itc")],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("sb"),
                                        sym("i64"),
                                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_sym_buckets"]], 0]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("!="), sym("sb"), 0],
                                    [
                                        sym("progn"),
                                        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_sym_buckets"]], 0, 0],
                                        [sym("call-void"), "rt_pal_munmap_raw", sym("sb"), 135168]
                                    ]
                                ]
                            ],
                            [sym("call-void"), "rt_lib_free_perm_slabs"],
                            [sym("call-void"), "rt_pal_futex_table_destroy"],
                            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_init_state"]], 0, -1],
                            [sym("ret"), -1]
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
                        [sym("zext"), sym("i64"), [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "TlsAlloc", 0]]]
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("tidx"), 4294967295],
                    [
                        sym("progn"),
                        [
                            sym("let"),
                            [
                                [
                                    sym("sb"),
                                    sym("i64"),
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_sym_buckets"]], 0]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("!="), sym("sb"), 0],
                                [
                                    sym("progn"),
                                    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_sym_buckets"]], 0, 0],
                                    [sym("call-void"), "rt_pal_munmap_raw", sym("sb"), 135168]
                                ]
                            ]
                        ],
                        [sym("call-void"), "rt_pal_futex_table_destroy"],
                        [sym("call-void"), "rt_lib_free_perm_slabs"],
                        [
                            sym("call-void"),
                            "rt_lib_set_init_err",
                            [sym("+"), [sym("-"), [sym("val->i64"), [sym("data"), "rt_d_lib_init_fail"]], 2], 16]
                        ],
                        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_init_state"]], 0, -1],
                        [sym("ret"), -1]
                    ]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_tc_key"]], 0, sym("tidx")]
            ],
            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_const_frozen"]], 0, 1],
            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_multicore_active"]], 0, 1],
            [
                sym("store"),
                sym("i8"),
                [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_init_errbuf"]],
                0,
                [sym("trunc"), sym("i8"), 0]
            ],
            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_init_state"]], 0, 1],
            [sym("ret"), 0]
        ],
        [
            sym("routine"),
            "rt_lib_init",
            None,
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
            None,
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
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_init_state"]], 0]
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("st"), 0],
                    [
                        sym("let"),
                        [[sym("irc"), sym("i64"), [sym("call"), "rt_lib_ensure_init_locked"]]],
                        [
                            sym("if"),
                            [sym("!="), sym("irc"), 0],
                            [sym("progn"), [sym("call-void"), "rt_lib_lock_release"], [sym("ret"), 0]]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("!="), sym("st"), 1],
                        [
                            sym("progn"),
                            [
                                sym("if"),
                                [sym("=="), sym("st"), -2],
                                [
                                    sym("call-void"),
                                    "rt_lib_set_init_err",
                                    [sym("+"), [sym("-"), [sym("val->i64"), [sym("data"), "rt_d_lib_shutdown_msg"]], 2], 16]
                                ]
                            ],
                            [sym("call-void"), "rt_lib_lock_release"],
                            [sym("ret"), 0]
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
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_tc_key"]], 0]
                    ],
                    [sym("tc0"), sym("i64"), [sym("call-ext-raw"), "TlsGetValue", 0, sym("key")]]
                ],
                [
                    sym("if"),
                    [sym("!="), sym("tc0"), 0],
                    [sym("progn"), [sym("call-void"), "rt_lib_lock_release"], [sym("ret"), sym("tc0")]]
                ],
                [
                    sym("let"),
                    [[sym("tc"), sym("i64"), [sym("call"), "rt_lib_alloc_tc_raw", 1]]],
                    [
                        sym("if"),
                        [sym("=="), sym("tc"), 0],
                        [
                            sym("progn"),
                            [
                                sym("call-void"),
                                "rt_lib_set_init_err",
                                [sym("+"), [sym("-"), [sym("val->i64"), [sym("data"), "rt_d_lib_attach_fail"]], 2], 16]
                            ],
                            [sym("call-void"), "rt_lib_lock_release"],
                            [sym("ret"), 0]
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
                                    [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "TlsSetValue", 0, sym("key"), sym("tc")]]
                                ]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("ok"), 0],
                            [
                                sym("progn"),
                                [sym("call-void"), "rt_lib_tc_free", sym("tc")],
                                [
                                    sym("call-void"),
                                    "rt_lib_set_init_err",
                                    [sym("+"), [sym("-"), [sym("val->i64"), [sym("data"), "rt_d_lib_attach_fail"]], 2], 16]
                                ],
                                [sym("call-void"), "rt_lib_lock_release"],
                                [sym("ret"), 0]
                            ]
                        ]
                    ],
                    [
                        sym("let"),
                        [[sym("cp"), sym("ptr"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_tc_count"]]]],
                        [sym("store"), sym("i64"), sym("cp"), 0, [sym("+"), [sym("load"), sym("i64"), sym("cp"), 0], 1]]
                    ],
                    [sym("call-void"), "rt_lib_lock_release"],
                    [sym("ret"), sym("tc")]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_lib_attach_tc",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [
                sym("if"),
                [
                    sym("=="),
                    [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_init_state"]], 0],
                    1
                ],
                [
                    sym("let*"),
                    [
                        [
                            sym("key"),
                            sym("i64"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_tc_key"]], 0]
                        ],
                        [sym("tc"), sym("i64"), [sym("call-ext-raw"), "TlsGetValue", 0, sym("key")]]
                    ],
                    [sym("if"), [sym("!="), sym("tc"), 0], [sym("ret"), sym("tc")]]
                ]
            ],
            [sym("tailcall"), "rt_lib_attach_tc_slow"]
        ]
    ]

# Detach threads, tear down library TLS, and report the last error.
# local
def xa_air_rt_pal_win_shutdown_and_error():
    return [
        [
            sym("routine"),
            "rt_lib_thread_detach",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [sym("call-void"), "rt_lib_lock_acquire"],
            [
                sym("if"),
                [
                    sym("!="),
                    [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_init_state"]], 0],
                    1
                ],
                [sym("progn"), [sym("call-void"), "rt_lib_lock_release"], [sym("ret"), 0]]
            ],
            [
                sym("let*"),
                [
                    [
                        sym("key"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_tc_key"]], 0]
                    ],
                    [sym("tc"), sym("i64"), [sym("call-ext-raw"), "TlsGetValue", 0, sym("key")]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("tc"), 0],
                    [sym("progn"), [sym("call-void"), "rt_lib_lock_release"], [sym("ret"), 0]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 70040]], 0], 0],
                        [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 70072]], 0], 0]
                    ],
                    [sym("progn"), [sym("call-void"), "rt_lib_lock_release"], [sym("ret"), -1]]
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
                                [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "TlsSetValue", 0, sym("key"), 0]]
                            ]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("=="), sym("ok"), 0],
                        [sym("progn"), [sym("call-void"), "rt_lib_lock_release"], [sym("ret"), -1]]
                    ]
                ],
                [sym("call-void"), "rt_lib_lock_release"],
                [sym("call-void"), "rt_lib_tc_free", sym("tc")],
                [sym("call-void"), "rt_lib_lock_acquire"],
                [
                    sym("let*"),
                    [
                        [sym("cp"), sym("ptr"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_tc_count"]]],
                        [sym("c"), sym("i64"), [sym("load"), sym("i64"), sym("cp"), 0]]
                    ],
                    [
                        sym("if"),
                        [sym(">"), sym("c"), 0],
                        [sym("store"), sym("i64"), sym("cp"), 0, [sym("-"), sym("c"), 1]]
                    ]
                ],
                [sym("call-void"), "rt_lib_lock_release"],
                [sym("ret"), 0]
            ]
        ],
        [
            sym("routine"),
            "rt_lib_shutdown",
            None,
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
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_init_state"]], 0]
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("st"), -2],
                    [sym("progn"), [sym("call-void"), "rt_lib_lock_release"], [sym("ret"), 0]]
                ],
                [
                    sym("if"),
                    [sym("!="), sym("st"), 1],
                    [
                        sym("progn"),
                        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_init_state"]], 0, -2],
                        [sym("call-void"), "rt_lib_lock_release"],
                        [sym("ret"), 0]
                    ]
                ],
                [
                    sym("if"),
                    [
                        sym("!="),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_tc_count"]], 0],
                        0
                    ],
                    [sym("progn"), [sym("call-void"), "rt_lib_lock_release"], [sym("ret"), -1]]
                ],
                [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_init_state"]], 0, -2],
                [
                    sym("let"),
                    [
                        [
                            sym("key"),
                            sym("i64"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_tc_key"]], 0]
                        ]
                    ],
                    [sym("call-ext-raw-void"), "TlsFree", 0, sym("key")]
                ],
                [
                    sym("let"),
                    [
                        [
                            sym("sb"),
                            sym("i64"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_sym_buckets"]], 0]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("!="), sym("sb"), 0],
                        [
                            sym("progn"),
                            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_sym_buckets"]], 0, 0],
                            [sym("call-void"), "rt_pal_munmap_raw", sym("sb"), 135168]
                        ]
                    ]
                ],
                [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_const_frozen"]], 0, 0],
                [sym("call-void"), "rt_lib_free_perm_slabs"],
                [sym("call-void"), "rt_pal_futex_table_destroy"],
                [sym("call-void"), "rt_lib_lock_release"],
                [sym("ret"), 0]
            ]
        ],
        [
            sym("routine"),
            "rt_lib_last_error",
            None,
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
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_init_state"]], 0]
                    ],
                    [sym("res"), sym("i64"), 0]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("st"), 0],
                    [sym("set!"), sym("res"), 0],
                    [
                        sym("if"),
                        [sym("!="), sym("st"), 1],
                        [
                            sym("let"),
                            [[sym("eb"), sym("i64"), [sym("sym-addr"), "rt_lib_init_errbuf"]]],
                            [
                                sym("if"),
                                [sym("!="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("eb")], 0]], 0],
                                [sym("set!"), sym("res"), sym("eb")]
                            ]
                        ],
                        [
                            sym("let*"),
                            [
                                [
                                    sym("key"),
                                    sym("i64"),
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_tc_key"]], 0]
                                ],
                                [sym("tc"), sym("i64"), [sym("call-ext-raw"), "TlsGetValue", 0, sym("key")]]
                            ],
                            [
                                sym("if"),
                                [sym("=="), sym("tc"), 0],
                                [
                                    sym("let"),
                                    [[sym("eb"), sym("i64"), [sym("sym-addr"), "rt_lib_init_errbuf"]]],
                                    [
                                        sym("if"),
                                        [sym("!="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("eb")], 0]], 0],
                                        [sym("set!"), sym("res"), sym("eb")]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 70048]], 0], 0],
                                    [sym("set!"), sym("res"), [sym("+"), sym("tc"), 65536]]
                                ]
                            ]
                        ]
                    ]
                ],
                [sym("call-void"), "rt_lib_lock_release"],
                [sym("ret"), sym("res")]
            ]
        ]
    ]

# Return Win32 PAL (routine ...) overrides for x86-64-pc-windows-msvc.
def xa_air_rt_pal_win_routines():
    __th_1 = xa_air_rt_pal_win_shutdown_and_error()
    __th_2 = xa_append_fast(xa_air_rt_pal_win_init_and_attach(), __th_1)
    __th_3 = xa_append_fast(xa_air_rt_pal_win_compat(), __th_2)
    __th_4 = xa_append_fast(xa_air_rt_pal_win_poll(), __th_3)
    __th_5 = xa_append_fast(xa_air_rt_pal_win_socket_options(), __th_4)
    __th_6 = xa_append_fast(xa_air_rt_pal_win_socket_io(), __th_5)
    __th_7 = xa_append_fast(xa_air_rt_pal_win_socket_helpers(), __th_6)
    __th_8 = xa_append_fast(xa_air_rt_pal_win_futex(), __th_7)
    __th_9 = xa_append_fast(xa_air_rt_pal_win_process_and_threads(), __th_8)
    __th_10 = xa_append_fast(xa_air_rt_pal_win_paths_and_flags(), __th_9)
    __th_11 = xa_append_fast(xa_air_rt_pal_win_fd_io(), __th_10)
    __th_12 = xa_append_fast(xa_air_rt_pal_win_fd_table(), __th_11)
    return xa_append_fast(xa_air_rt_pal_win_core(), __th_12)

# Return the deduplicated Win32 symbols the Windows PAL overrides import (every call-ext target): the extra legitimate
# external references of a Windows relocatable object.
def xa_air_rt_pal_win_import_names():
    return xa_air_rt_pal_ext_names_loop(xa_air_rt_pal_win_routines(), None)

