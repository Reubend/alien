# [Alien pure view (python) | 28 fns, 0 structs | 0 effectful]
# Alien semantics helpers used below
class _AlSym:  # an Alien symbol: interned by name, so == / is / case compare symbols by name (never equal to a string)
    __slots__ = ("name",)
    def __init__(self, name): self.name = name
    def __repr__(self): return self.name
_al_syms = {}
def sym(s): return _al_syms.setdefault(s, _AlSym(s))

# Emit the nofollow lstat helper and Unix-domain listen.
# local
def xa_acr_reactor_unix_listen_routines():
    return [[sym("routine"), "rt_acr_ux_lstat", [[sym("cpath"), sym("i64")], [sym("out_i"), sym("i64")]], sym("->"), [sym("i64")], [sym("attrs"), sym("noguard")], [
        sym("impl"),
        [
            sym("android"),
            [
                sym("let"),
                [[sym("buf"), sym("ptr"), [sym("alloca"), 256]]],
                [sym("memset"), sym("buf"), 0, 256],
                [
                    sym("let"),
                    [
                        [
                            sym("rc"),
                            sym("i64"),
                            [sym("sys"), sym("newfstatat"), -100, sym("cpath"), [sym("ptr->i64"), sym("buf")], 256]
                        ]
                    ],
                    [sym("if"), [sym("!="), sym("rc"), 0], [sym("ret"), sym("rc")]],
                    [
                        sym("let*"),
                        [
                            [sym("st_dev"), sym("i64"), [sym("load"), sym("i64"), sym("buf"), 0]],
                            [
                                sym("maj"),
                                sym("i64"),
                                [
                                    sym("or"),
                                    [sym("and"), [sym("shr"), sym("st_dev"), 8], 4095],
                                    [sym("and"), [sym("shr"), sym("st_dev"), 32], 4294963200]
                                ]
                            ],
                            [
                                sym("min"),
                                sym("i64"),
                                [
                                    sym("or"),
                                    [sym("and"), sym("st_dev"), 255],
                                    [sym("and"), [sym("shr"), sym("st_dev"), 12], 4294967040]
                                ]
                            ],
                            [
                                sym("mode"),
                                sym("i64"),
                                [
                                    sym("if"),
                                    [sym("=="), [sym("arch-id")], 0],
                                    [sym("and"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("buf"), 24]], 4294967295],
                                    [sym("and"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("buf"), 16]], 4294967295]
                                ]
                            ]
                        ],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("out_i")], 0, sym("mode")],
                        [
                            sym("store"),
                            sym("i64"),
                            [sym("i64->ptr"), sym("out_i")],
                            24,
                            [sym("load"), sym("i64"), sym("buf"), 8]
                        ],
                        [
                            sym("store"),
                            sym("i64"),
                            [sym("i64->ptr"), sym("out_i")],
                            32,
                            [sym("or"), [sym("shl"), sym("maj"), 32], sym("min")]
                        ],
                        [sym("ret"), 0]
                    ]
                ]
            ]
        ],
        [
            sym("portable"),
            [
                sym("let"),
                [[sym("buf"), sym("ptr"), [sym("alloca"), 256]]],
                [sym("memset"), sym("buf"), 0, 256],
                [
                    sym("let"),
                    [
                        [
                            sym("rc"),
                            sym("i64"),
                            [sym("sys"), sym("statx"), -100, sym("cpath"), 2304, 2047, [sym("ptr->i64"), sym("buf")]]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("=="), sym("rc"), 0],
                        [
                            sym("progn"),
                            [
                                sym("store"),
                                sym("i64"),
                                [sym("i64->ptr"), sym("out_i")],
                                0,
                                [sym("and"), [sym("zext"), sym("i64"), [sym("load"), sym("i16"), sym("buf"), 28]], 65535]
                            ],
                            [
                                sym("store"),
                                sym("i64"),
                                [sym("i64->ptr"), sym("out_i")],
                                24,
                                [sym("load"), sym("i64"), sym("buf"), 32]
                            ],
                            [
                                sym("store"),
                                sym("i64"),
                                [sym("i64->ptr"), sym("out_i")],
                                32,
                                [
                                    sym("or"),
                                    [sym("shl"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("buf"), 136]], 32],
                                    [sym("and"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("buf"), 140]], 4294967295]
                                ]
                            ],
                            [sym("ret"), 0]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("or"), [sym("=="), sym("rc"), -38], [sym("=="), sym("rc"), -1]],
                        [
                            sym("progn"),
                            [sym("memset"), sym("buf"), 0, 256],
                            [
                                sym("set!"),
                                sym("rc"),
                                [sym("sys"), sym("newfstatat"), -100, sym("cpath"), [sym("ptr->i64"), sym("buf")], 256]
                            ],
                            [
                                sym("if"),
                                [sym("=="), sym("rc"), 0],
                                [
                                    sym("let*"),
                                    [
                                        [sym("st_dev"), sym("i64"), [sym("load"), sym("i64"), sym("buf"), 0]],
                                        [
                                            sym("maj"),
                                            sym("i64"),
                                            [
                                                sym("or"),
                                                [sym("and"), [sym("shr"), sym("st_dev"), 8], 4095],
                                                [sym("and"), [sym("shr"), sym("st_dev"), 32], 4294963200]
                                            ]
                                        ],
                                        [
                                            sym("min"),
                                            sym("i64"),
                                            [
                                                sym("or"),
                                                [sym("and"), sym("st_dev"), 255],
                                                [sym("and"), [sym("shr"), sym("st_dev"), 12], 4294967040]
                                            ]
                                        ],
                                        [
                                            sym("mode"),
                                            sym("i64"),
                                            [
                                                sym("if"),
                                                [sym("=="), [sym("arch-id")], 0],
                                                [sym("and"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("buf"), 24]], 4294967295],
                                                [sym("and"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("buf"), 16]], 4294967295]
                                            ]
                                        ]
                                    ],
                                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("out_i")], 0, sym("mode")],
                                    [
                                        sym("store"),
                                        sym("i64"),
                                        [sym("i64->ptr"), sym("out_i")],
                                        24,
                                        [sym("load"), sym("i64"), sym("buf"), 8]
                                    ],
                                    [
                                        sym("store"),
                                        sym("i64"),
                                        [sym("i64->ptr"), sym("out_i")],
                                        32,
                                        [sym("or"), [sym("shl"), sym("maj"), 32], sym("min")]
                                    ],
                                    [sym("ret"), 0]
                                ]
                            ]
                        ]
                    ],
                    [sym("ret"), sym("rc")]
                ]
            ]
        ]
    ]], [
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
                [sym("!="), [sym("and"), sym("w"), 7], 2],
                [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [None]]]
            ],
            [
                sym("let"),
                [[sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 2]], 8]]],
                [
                    sym("if"),
                    [sym("or"), [sym("<"), sym("slen"), 1], [sym(">"), sym("slen"), 107]],
                    [sym("ret"), [None]]
                ],
                [sym("call-void"), "rt_w1s_str_check_no_nul", sym("path")],
                [
                    sym("let"),
                    [[sym("sfd"), sym("i64"), [sym("sys"), sym("socket"), 1, 526337, 0]]],
                    [sym("if"), [sym("<"), sym("sfd"), 0], [sym("ret"), [None]]],
                    [
                        sym("if"),
                        [sym("u>="), sym("sfd"), 4096],
                        [sym("progn"), [sym("sys-void"), sym("close"), sym("sfd")], [sym("ret"), [None]]]
                    ],
                    [
                        sym("let"),
                        [
                            [sym("sa"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 112]]],
                            [sym("st_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 48]]]
                        ],
                        [sym("call-void"), "rt_w1s_fill_sockaddr", sym("sa"), sym("path")],
                        [
                            sym("let"),
                            [[sym("path_cstr"), sym("i64"), [sym("+"), sym("sa"), 2]]],
                            [
                                sym("if"),
                                [sym("<"), [sym("sys"), sym("bind"), sym("sfd"), sym("sa"), 110], 0],
                                [sym("progn"), [sym("sys-void"), sym("close"), sym("sfd")], [sym("ret"), [None]]]
                            ],
                            [
                                sym("if"),
                                [sym("<"), [sym("call"), "rt_acr_ux_lstat", sym("path_cstr"), sym("st_i")], 0],
                                [sym("progn"), [sym("sys-void"), sym("close"), sym("sfd")], [sym("ret"), [None]]]
                            ],
                            [
                                sym("let*"),
                                [
                                    [sym("mode"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st_i")], 0]],
                                    [sym("ino"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st_i")], 24]],
                                    [sym("dev"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st_i")], 32]]
                                ],
                                [
                                    sym("if"),
                                    [sym("!="), [sym("and"), sym("mode"), 61440], 49152],
                                    [sym("progn"), [sym("sys-void"), sym("close"), sym("sfd")], [sym("ret"), [None]]]
                                ],
                                [
                                    sym("if"),
                                    [
                                        sym("or"),
                                        [sym("<"), [sym("sys"), sym("fchmodat"), -100, sym("path_cstr"), 384, 0], 0],
                                        [sym("<"), [sym("sys"), sym("listen"), sym("sfd"), 128], 0]
                                    ],
                                    [
                                        sym("progn"),
                                        [
                                            sym("if"),
                                            [sym("=="), [sym("call"), "rt_acr_ux_lstat", sym("path_cstr"), sym("st_i")], 0],
                                            [
                                                sym("let"),
                                                [
                                                    [sym("cur_mode"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st_i")], 0]],
                                                    [sym("cur_ino"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st_i")], 24]],
                                                    [sym("cur_dev"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st_i")], 32]]
                                                ],
                                                [
                                                    sym("if"),
                                                    [
                                                        sym("and"),
                                                        [sym("=="), [sym("and"), sym("cur_mode"), 61440], 49152],
                                                        [sym("=="), sym("cur_ino"), sym("ino")],
                                                        [sym("=="), sym("cur_dev"), sym("dev")]
                                                    ],
                                                    [sym("sys-void"), sym("unlinkat"), -100, sym("path_cstr"), 0]
                                                ]
                                            ]
                                        ],
                                        [sym("sys-void"), sym("close"), sym("sfd")],
                                        [sym("ret"), [None]]
                                    ]
                                ],
                                [
                                    sym("let"),
                                    [[sym("pub"), sym("val"), [sym("call"), "rt_w1s_ux_fd_publish", sym("sfd")]]],
                                    [
                                        sym("if"),
                                        [sym("=="), [sym("val->i64"), sym("pub")], 7],
                                        [
                                            sym("if"),
                                            [sym("=="), [sym("call"), "rt_acr_ux_lstat", sym("path_cstr"), sym("st_i")], 0],
                                            [
                                                sym("let"),
                                                [
                                                    [sym("cur_mode"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st_i")], 0]],
                                                    [sym("cur_ino"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st_i")], 24]],
                                                    [sym("cur_dev"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st_i")], 32]]
                                                ],
                                                [
                                                    sym("if"),
                                                    [
                                                        sym("and"),
                                                        [sym("=="), [sym("and"), sym("cur_mode"), 61440], 49152],
                                                        [sym("=="), sym("cur_ino"), sym("ino")],
                                                        [sym("=="), sym("cur_dev"), sym("dev")]
                                                    ],
                                                    [sym("sys-void"), sym("unlinkat"), -100, sym("path_cstr"), 0]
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
    ]]

# Emit Unix-domain connect and accept.
# local
def xa_acr_reactor_unix_connect_routines():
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
                    [sym("!="), [sym("and"), sym("w"), 7], 2],
                    [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [None]]]
                ],
                [
                    sym("let"),
                    [[sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 2]], 8]]],
                    [
                        sym("if"),
                        [sym("or"), [sym("<"), sym("slen"), 1], [sym(">"), sym("slen"), 107]],
                        [sym("ret"), [None]]
                    ],
                    [sym("call-void"), "rt_w1s_str_check_no_nul", sym("path")],
                    [
                        sym("let"),
                        [[sym("sfd"), sym("i64"), [sym("sys"), sym("socket"), 1, 526337, 0]]],
                        [sym("if"), [sym("<"), sym("sfd"), 0], [sym("ret"), [None]]],
                        [
                            sym("if"),
                            [sym("u>="), sym("sfd"), 4096],
                            [sym("progn"), [sym("sys-void"), sym("close"), sym("sfd")], [sym("ret"), [None]]]
                        ],
                        [
                            sym("let"),
                            [[sym("sa"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 112]]], [sym("retries"), sym("i64"), 0]],
                            [sym("call-void"), "rt_w1s_fill_sockaddr", sym("sa"), sym("path")],
                            [
                                sym("while"),
                                [sym("=="), 1, 1],
                                [
                                    sym("let"),
                                    [[sym("rc"), sym("i64"), [sym("sys"), sym("connect"), sym("sfd"), sym("sa"), 110]]],
                                    [sym("if"), [sym("=="), sym("rc"), 0], [sym("break")]],
                                    [sym("if"), [sym("=="), sym("rc"), -4], [sym("continue")]],
                                    [
                                        sym("if"),
                                        [sym("=="), sym("rc"), -115],
                                        [
                                            sym("let"),
                                            [[sym("ev"), sym("i64"), [sym("call"), "rt_acr_reactor_wait_fd", sym("sfd"), 4, -1]]],
                                            [
                                                sym("if"),
                                                [sym("<="), sym("ev"), 0],
                                                [sym("progn"), [sym("sys-void"), sym("close"), sym("sfd")], [sym("ret"), [None]]]
                                            ],
                                            [
                                                sym("let"),
                                                [[sym("so_err"), sym("ptr"), [sym("alloca"), 8]], [sym("optlen"), sym("ptr"), [sym("alloca"), 8]]],
                                                [sym("store"), sym("i32"), sym("so_err"), 0, [sym("trunc"), sym("i32"), 0]],
                                                [sym("store"), sym("i32"), sym("optlen"), 0, [sym("trunc"), sym("i32"), 4]],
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
                                                                    [sym("call"), "rt_pal_getsockopt", sym("sfd"), 1, 4, [sym("ptr->i64"), sym("so_err")], [sym("ptr->i64"), sym("optlen")]],
                                                                    0
                                                                ],
                                                                [sym("!="), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("so_err"), 0]], 0]
                                                            ],
                                                            [sym("progn"), [sym("sys-void"), sym("close"), sym("sfd")], [sym("ret"), [None]]]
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
                                                                    [sym("sys"), sym("getsockopt"), sym("sfd"), 1, 4, [sym("ptr->i64"), sym("so_err")], [sym("ptr->i64"), sym("optlen")]],
                                                                    0
                                                                ],
                                                                [sym("!="), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("so_err"), 0]], 0]
                                                            ],
                                                            [sym("progn"), [sym("sys-void"), sym("close"), sym("sfd")], [sym("ret"), [None]]]
                                                        ]
                                                    ]
                                                ],
                                                [sym("break")]
                                            ]
                                        ]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("=="), sym("rc"), -11],
                                        [
                                            sym("progn"),
                                            [sym("set!"), sym("retries"), [sym("+"), sym("retries"), 1]],
                                            [
                                                sym("if"),
                                                [sym(">"), sym("retries"), 500],
                                                [sym("progn"), [sym("sys-void"), sym("close"), sym("sfd")], [sym("ret"), [None]]]
                                            ],
                                            [sym("call"), "rt_acr_reactor_wait_fd", sym("sfd"), 4, 10],
                                            [sym("continue")]
                                        ]
                                    ],
                                    [sym("sys-void"), sym("close"), sym("sfd")],
                                    [sym("ret"), [None]]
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
                    [sym("!="), [sym("and"), sym("hw"), 7], 0],
                    [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [None]]]
                ],
                [
                    sym("let"),
                    [[sym("lfd"), sym("i64"), [sym("call"), "rt_w1s_ux_fd_get", [sym("sar"), sym("hw"), 3], 0]]],
                    [sym("if"), [sym("<"), sym("lfd"), 0], [sym("ret"), [None]]],
                    [
                        sym("let"),
                        [[sym("cfd"), sym("i64"), -1]],
                        [
                            sym("while"),
                            [sym("=="), 1, 1],
                            [sym("set!"), sym("cfd"), [sym("sys"), sym("accept4"), sym("lfd"), 0, 0, 526336]],
                            [sym("if"), [sym("=="), sym("cfd"), -4], [sym("continue")]],
                            [
                                sym("if"),
                                [sym("=="), sym("cfd"), -11],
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
                                                1,
                                                -1,
                                                [sym("or"), [sym("shl"), 1, 62], [sym("+"), [sym("sar"), sym("hw"), 3], 1]]
                                            ]
                                        ]
                                    ],
                                    [sym("if"), [sym(">"), sym("ev"), 0], [sym("continue")]],
                                    [sym("set!"), sym("cfd"), -1],
                                    [sym("break")]
                                ]
                            ],
                            [sym("break")]
                        ],
                        [sym("call-void"), "rt_acr_reactor_del_fd", sym("lfd"), 1],
                        [sym("sys-void"), sym("close"), sym("lfd")],
                        [sym("if"), [sym("<"), sym("cfd"), 0], [sym("ret"), [None]]],
                        [sym("tailcall"), "rt_w1s_ux_fd_publish", sym("cfd")]
                    ]
                ]
            ]
        ]
    ]

# Emit the shared non-blocking Unix-domain line reader.
# local
def xa_acr_reactor_unix_read_routines():
    return [[sym("routine"), "rt_acr_ux_read_line_impl", [[sym("h"), sym("val")], [sym("max_b"), sym("i64")], [sym("tmo_ms"), sym("i64")]], sym("->"), [sym("val")], [sym("call-void"), "rt_w1s_ux_sb_chk"], [sym("let"), [[sym("hw"), sym("i64"), [sym("val->i64"), sym("h")]]], [
        sym("if"),
        [sym("!="), [sym("and"), sym("hw"), 7], 0],
        [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [None]]]
    ], [sym("let"), [[sym("fd"), sym("i64"), [sym("call"), "rt_w1s_ux_fd_get", [sym("sar"), sym("hw"), 3], 0]]], [sym("if"), [sym("<"), sym("fd"), 0], [sym("ret"), [None]]], [sym("let"), [[sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]], [sym("deadline"), sym("i64"), -1]], [
        sym("store"),
        sym("i64"),
        [sym("i64->ptr"), [sym("+"), sym("tc"), 65520]],
        0,
        [sym("+"), sym("fd"), 1]
    ], [
        sym("if"),
        [sym(">="), sym("tmo_ms"), 0],
        [
            sym("let"),
            [[sym("now"), sym("i64"), [sym("call"), "rt_acr_now_ns"]]],
            [
                sym("if"),
                [sym("<"), sym("now"), 0],
                [
                    sym("progn"),
                    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 65520]], 0, 0],
                    [sym("sys-void"), sym("close"), sym("fd")],
                    [sym("ret"), [None]]
                ]
            ],
            [
                sym("let-mv"),
                [[sym("dl"), sym("i64")], [sym("ovf"), sym("b1")]],
                [sym("add-ovf"), sym("now"), [sym("*"), sym("tmo_ms"), 1000000]],
                [
                    sym("if"),
                    sym("ovf"),
                    [
                        sym("progn"),
                        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 65520]], 0, 0],
                        [sym("sys-void"), sym("close"), sym("fd")],
                        [sym("ret"), [None]]
                    ]
                ],
                [sym("set!"), sym("deadline"), sym("dl")]
            ]
        ]
    ], [sym("let*"), [
        [
            sym("cap"),
            sym("i64"),
            [sym("if"), [sym(">="), sym("tmo_ms"), 0], [sym("+"), sym("max_b"), 1], sym("max_b")]
        ],
        [sym("buf"), sym("i64"), [sym("call"), "rt_w1s_mmap_anon", sym("cap"), 1]]
    ], [
        sym("if"),
        [sym("<="), sym("buf"), 0],
        [
            sym("progn"),
            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 65520]], 0, 0],
            [sym("sys-void"), sym("close"), sym("fd")],
            [sym("ret"), [None]]
        ]
    ], [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 88]], 0, sym("buf")], [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 312]], 0, sym("cap")], [sym("let"), [
        [sym("n"), sym("i64"), 0],
        [sym("got"), sym("i64"), 0],
        [sym("failed"), sym("i64"), 0],
        [sym("peek_buf"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 4096]]]
    ], [
        sym("while"),
        [sym("=="), 1, 1],
        [
            sym("if"),
            [sym(">="), sym("deadline"), 0],
            [
                sym("let"),
                [[sym("left"), sym("i64"), [sym("-"), sym("deadline"), [sym("call"), "rt_acr_now_ns"]]]],
                [
                    sym("if"),
                    [sym("<="), sym("left"), 0],
                    [sym("progn"), [sym("set!"), sym("failed"), 1], [sym("break")]]
                ]
            ]
        ],
        [
            sym("if"),
            [sym("u>="), sym("n"), sym("cap")],
            [sym("progn"), [sym("set!"), sym("failed"), 1], [sym("break")]]
        ],
        [
            sym("let*"),
            [
                [sym("rem_cap"), sym("i64"), [sym("-"), sym("cap"), sym("n")]],
                [sym("want"), sym("i64"), [sym("if"), [sym(">"), sym("rem_cap"), 4096], 4096, sym("rem_cap")]],
                [
                    sym("rc"),
                    sym("i64"),
                    [sym("sys"), sym("recvfrom"), sym("fd"), sym("peek_buf"), sym("want"), 66, 0, 0]
                ]
            ],
            [sym("if"), [sym("=="), sym("rc"), -4], [sym("continue")]],
            [
                sym("if"),
                [sym("=="), sym("rc"), -11],
                [
                    sym("let"),
                    [[sym("wms"), sym("i64"), -1]],
                    [
                        sym("if"),
                        [sym(">="), sym("deadline"), 0],
                        [
                            sym("let"),
                            [[sym("left"), sym("i64"), [sym("-"), sym("deadline"), [sym("call"), "rt_acr_now_ns"]]]],
                            [
                                sym("if"),
                                [sym("<="), sym("left"), 0],
                                [sym("progn"), [sym("set!"), sym("failed"), 1], [sym("break")]]
                            ],
                            [sym("set!"), sym("wms"), [sym("sdiv"), [sym("+"), sym("left"), 999999], 1000000]],
                            [sym("if"), [sym("<"), sym("wms"), 1], [sym("set!"), sym("wms"), 1]]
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
                                    1,
                                    sym("wms"),
                                    [sym("or"), [sym("shl"), 1, 62], [sym("+"), [sym("sar"), sym("hw"), 3], 1]]
                                ]
                            ]
                        ],
                        [sym("if"), [sym(">"), sym("ev"), 0], [sym("continue")]],
                        [sym("set!"), sym("failed"), 1],
                        [sym("break")]
                    ]
                ]
            ],
            [
                sym("if"),
                [sym("<"), sym("rc"), 0],
                [sym("progn"), [sym("set!"), sym("failed"), 1], [sym("break")]]
            ],
            [
                sym("if"),
                [sym("=="), sym("rc"), 0],
                [
                    sym("progn"),
                    [sym("if"), [sym(">="), sym("deadline"), 0], [sym("set!"), sym("failed"), 1]],
                    [sym("break")]
                ]
            ],
            [
                sym("let"),
                [[sym("j"), sym("i64"), 0], [sym("found_nl"), sym("i64"), 0]],
                [
                    sym("while"),
                    [sym("<"), sym("j"), sym("rc")],
                    [
                        sym("if"),
                        [
                            sym("=="),
                            [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("peek_buf")], sym("j")]],
                            10
                        ],
                        [sym("progn"), [sym("set!"), sym("found_nl"), 1], [sym("break")]]
                    ],
                    [sym("set!"), sym("j"), [sym("+"), sym("j"), 1]]
                ],
                [
                    sym("let"),
                    [
                        [
                            sym("consume"),
                            sym("i64"),
                            [sym("if"), [sym("!="), sym("found_nl"), 0], [sym("+"), sym("j"), 1], sym("rc")]
                        ],
                        [sym("off"), sym("i64"), 0],
                        [sym("c_err"), sym("i64"), 0]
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
                                        64,
                                        0,
                                        0
                                    ]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("=="), sym("crc"), -4],
                                [
                                    sym("progn"),
                                    [
                                        sym("if"),
                                        [sym("and"), [sym(">="), sym("deadline"), 0], [sym("<="), [sym("-"), sym("deadline"), [sym("call"), "rt_acr_now_ns"]], 0]],
                                        [sym("progn"), [sym("set!"), sym("c_err"), 1], [sym("break")]]
                                    ],
                                    [sym("continue")]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("=="), sym("crc"), -11],
                                [
                                    sym("let"),
                                    [[sym("wms"), sym("i64"), -1]],
                                    [
                                        sym("if"),
                                        [sym(">="), sym("deadline"), 0],
                                        [sym("let"), [[sym("left"), sym("i64"), [sym("-"), sym("deadline"), [sym("call"), "rt_acr_now_ns"]]]], [sym("if"), [sym("<="), sym("left"), 0], [sym("progn"), [sym("set!"), sym("c_err"), 1], [sym("break")]]], [sym("set!"), sym("wms"), [sym("sdiv"), [sym("+"), sym("left"), 999999], 1000000]], [sym("if"), [sym("<"), sym("wms"), 1], [sym("set!"), sym("wms"), 1]]]
                                    ],
                                    [
                                        sym("let"),
                                        [[sym("ev"), sym("i64"), [sym("call"), "rt_acr_reactor_wait_fd_key", sym("fd"), 1, sym("wms"), [sym("or"), [sym("shl"), 1, 62], [sym("+"), [sym("sar"), sym("hw"), 3], 1]]]]],
                                        [sym("if"), [sym(">"), sym("ev"), 0], [sym("continue")]],
                                        [sym("set!"), sym("c_err"), 1],
                                        [sym("break")]
                                    ]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("<="), sym("crc"), 0],
                                [sym("progn"), [sym("set!"), sym("c_err"), 1], [sym("break")]]
                            ],
                            [sym("set!"), sym("off"), [sym("+"), sym("off"), sym("crc")]]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("!="), sym("c_err"), 0],
                        [sym("progn"), [sym("set!"), sym("failed"), 1], [sym("break")]]
                    ],
                    [sym("set!"), sym("got"), 1],
                    [
                        sym("if"),
                        [sym("!="), sym("found_nl"), 0],
                        [sym("progn"), [sym("set!"), sym("n"), [sym("+"), sym("n"), sym("j")]], [sym("break")]]
                    ],
                    [sym("set!"), sym("n"), [sym("+"), sym("n"), sym("consume")]]
                ]
            ]
        ]
    ], [sym("call-void"), "rt_acr_reactor_del_fd", sym("fd"), 1], [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 65520]], 0, 0], [sym("sys-void"), sym("close"), sym("fd")], [
        sym("if"),
        [sym("or"), [sym("!="), sym("failed"), 0], [sym("=="), sym("got"), 0]],
        [
            sym("progn"),
            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 88]], 0, 0],
            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 312]], 0, 0],
            [sym("sys-void"), sym("munmap"), sym("buf"), sym("cap")],
            [sym("ret"), [None]]
        ]
    ], [
        sym("if"),
        [
            sym("and"),
            [sym(">"), sym("n"), 0],
            [
                sym("=="),
                [
                    sym("zext"),
                    sym("i64"),
                    [sym("load"), sym("i8"), [sym("i64->ptr"), sym("buf")], [sym("-"), sym("n"), 1]]
                ],
                13
            ]
        ],
        [sym("set!"), sym("n"), [sym("-"), sym("n"), 1]]
    ], [
        sym("let"),
        [[sym("s"), sym("val"), [sym("call"), "rt_w1s_str_from_buf", sym("buf"), sym("n")]]],
        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 88]], 0, 0],
        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 312]], 0, 0],
        [sym("sys-void"), sym("munmap"), sym("buf"), sym("cap")],
        [sym("ret"), sym("s")]
    ]]]]]]]]

# Emit the line-read entry points, the shared writer, write entry points and close.
# local
def xa_acr_reactor_unix_write_routines():
    return [
        [
            sym("routine"),
            "rt_acr_unix_read_line",
            [[sym("h"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("tailcall"), "rt_acr_ux_read_line_impl", sym("h"), 16777216, -1]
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
                    [sym("or"), [sym("!="), [sym("and"), sym("mw"), 7], 0], [sym("!="), [sym("and"), sym("tw"), 7], 0]],
                    [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [None]]]
                ],
                [
                    sym("let"),
                    [
                        [sym("mb"), sym("i64"), [sym("sar"), sym("mw"), 3]],
                        [sym("tm"), sym("i64"), [sym("sar"), sym("tw"), 3]]
                    ],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("<"), sym("mb"), 1],
                            [sym(">"), sym("mb"), 16777216],
                            [sym("<"), sym("tm"), 1],
                            [sym(">"), sym("tm"), 60000]
                        ],
                        [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [None]]]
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
                    [sym("!="), [sym("and"), sym("hw"), 7], 0],
                    [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [None]]]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("sw"), 7], 2],
                    [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [None]]]
                ],
                [
                    sym("let"),
                    [[sym("fd"), sym("i64"), [sym("call"), "rt_w1s_ux_fd_get", [sym("sar"), sym("hw"), 3], 0]]],
                    [sym("if"), [sym("<"), sym("fd"), 0], [sym("ret"), [None]]],
                    [
                        sym("let"),
                        [[sym("deadline"), sym("i64"), -1]],
                        [
                            sym("if"),
                            [sym(">="), sym("tmo_ms"), 0],
                            [
                                sym("let"),
                                [[sym("now"), sym("i64"), [sym("call"), "rt_acr_now_ns"]]],
                                [
                                    sym("if"),
                                    [sym("<"), sym("now"), 0],
                                    [sym("progn"), [sym("sys-void"), sym("close"), sym("fd")], [sym("ret"), [None]]]
                                ],
                                [
                                    sym("let-mv"),
                                    [[sym("dl"), sym("i64")], [sym("ovf"), sym("b1")]],
                                    [sym("add-ovf"), sym("now"), [sym("*"), sym("tmo_ms"), 1000000]],
                                    [
                                        sym("if"),
                                        sym("ovf"),
                                        [sym("progn"), [sym("sys-void"), sym("close"), sym("fd")], [sym("ret"), [None]]]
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
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("s")], 2]], 8]
                                ],
                                [sym("off"), sym("i64"), 0],
                                [sym("ok"), sym("i64"), 1]
                            ],
                            [
                                sym("while"),
                                [sym("<"), sym("off"), sym("slen")],
                                [
                                    sym("if"),
                                    [sym(">="), sym("deadline"), 0],
                                    [
                                        sym("if"),
                                        [sym("<="), [sym("-"), sym("deadline"), [sym("call"), "rt_acr_now_ns"]], 0],
                                        [sym("progn"), [sym("set!"), sym("ok"), 0], [sym("break")]]
                                    ]
                                ],
                                [
                                    sym("let*"),
                                    [
                                        [
                                            sym("p"),
                                            sym("i64"),
                                            [sym("+"), [sym("+"), [sym("-"), [sym("val->i64"), sym("s")], 2], 16], sym("off")]
                                        ],
                                        [
                                            sym("rc"),
                                            sym("i64"),
                                            [sym("sys"), sym("sendto"), sym("fd"), sym("p"), [sym("-"), sym("slen"), sym("off")], 16448, 0, 0]
                                        ]
                                    ],
                                    [sym("if"), [sym("=="), sym("rc"), -4], [sym("continue")]],
                                    [
                                        sym("if"),
                                        [sym("=="), sym("rc"), -11],
                                        [
                                            sym("let"),
                                            [[sym("wms"), sym("i64"), -1]],
                                            [
                                                sym("if"),
                                                [sym(">="), sym("deadline"), 0],
                                                [
                                                    sym("let"),
                                                    [[sym("left"), sym("i64"), [sym("-"), sym("deadline"), [sym("call"), "rt_acr_now_ns"]]]],
                                                    [
                                                        sym("if"),
                                                        [sym("<="), sym("left"), 0],
                                                        [sym("progn"), [sym("set!"), sym("ok"), 0], [sym("break")]]
                                                    ],
                                                    [sym("set!"), sym("wms"), [sym("sdiv"), [sym("+"), sym("left"), 999999], 1000000]],
                                                    [sym("if"), [sym("<"), sym("wms"), 1], [sym("set!"), sym("wms"), 1]]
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
                                                            4,
                                                            sym("wms"),
                                                            [sym("or"), [sym("shl"), 1, 62], [sym("+"), [sym("sar"), sym("hw"), 3], 1]]
                                                        ]
                                                    ]
                                                ],
                                                [sym("if"), [sym(">"), sym("ev"), 0], [sym("continue")]],
                                                [sym("set!"), sym("ok"), 0],
                                                [sym("break")]
                                            ]
                                        ]
                                    ],
                                    [sym("if"), [sym("<="), sym("rc"), 0], [sym("progn"), [sym("set!"), sym("ok"), 0], [sym("break")]]],
                                    [sym("set!"), sym("off"), [sym("+"), sym("off"), sym("rc")]]
                                ]
                            ],
                            [sym("call-void"), "rt_acr_reactor_del_fd", sym("fd"), 1],
                            [sym("sys-void"), sym("close"), sym("fd")],
                            [sym("ret"), [sym("if"), [sym("!="), sym("ok"), 0], [sym("true")], [None]]]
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
            [sym("tailcall"), "rt_acr_ux_write_impl", sym("h"), sym("s"), -1]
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
                    [sym("!="), [sym("and"), sym("tw"), 7], 0],
                    [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [None]]]
                ],
                [
                    sym("let"),
                    [[sym("tm"), sym("i64"), [sym("sar"), sym("tw"), 3]]],
                    [
                        sym("if"),
                        [sym("or"), [sym("<"), sym("tm"), 1], [sym(">"), sym("tm"), 60000]],
                        [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [None]]]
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
                    [sym("!="), [sym("and"), sym("hw"), 7], 0],
                    [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [None]]]
                ],
                [
                    sym("let*"),
                    [
                        [sym("uh"), sym("i64"), [sym("sar"), sym("hw"), 3]],
                        [sym("fd"), sym("i64"), [sym("call"), "rt_w1s_ux_fd_get", sym("uh"), 1]]
                    ],
                    [sym("if"), [sym("<"), sym("fd"), 0], [sym("ret"), [None]]],
                    [sym("sys-void"), sym("shutdown"), sym("fd"), 2],
                    [
                        sym("call-void"),
                        "rt_acr_reactor_cancel_key",
                        [sym("or"), [sym("shl"), 1, 62], [sym("+"), sym("uh"), 1]]
                    ],
                    [sym("call-void"), "rt_acr_reactor_del_fd", sym("fd"), 1],
                    [sym("sys-void"), sym("close"), sym("fd")],
                    [sym("ret"), [sym("true")]]
                ]
            ]
        ]
    ]

# Return Alien-S v2 routines for all 8 non-blocking green-actor unix-* builtins.
def xa_acr_reactor_unix_routines():
    return xa_acr_reactor_concat(
        [
            xa_acr_reactor_unix_listen_routines(),
            xa_acr_reactor_unix_connect_routines(),
            xa_acr_reactor_unix_read_routines(),
            xa_acr_reactor_unix_write_routines()
        ]
    )

# Emit the owned handle table lock, publication, slot lookup and liveness checks.
# local
def xa_acr_reactor_tcp_table_routines():
    return [[
        sym("routine"),
        "rt_acr_tcp_fd_lock_ptr",
        [[sym("h"), sym("i64")]],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard")],
        [
            sym("ret"),
            [sym("+"), [sym("sym-addr"), "acr_tcp_fd_locks"], [sym("shl"), [sym("and"), sym("h"), 63], 6]]
        ]
    ], [
        sym("routine"),
        "rt_acr_tcp_fd_publish",
        [[sym("fd"), sym("i64")]],
        sym("->"),
        [sym("val")],
        [sym("attrs"), sym("noguard")],
        [sym("tailcall"), "rt_acr_tcp_fd_publish_kind", sym("fd"), 0]
    ], [
        sym("routine"),
        "rt_acr_tcp_fd_publish_stream",
        [[sym("fd"), sym("i64")]],
        sym("->"),
        [sym("val")],
        [sym("attrs"), sym("noguard")],
        [sym("tailcall"), "rt_acr_tcp_fd_publish_kind", sym("fd"), 1]
    ], [sym("routine"), "rt_acr_tcp_fd_publish_kind", [[sym("fd"), sym("i64")], [sym("kind"), sym("i64")]], sym("->"), [sym("val")], [sym("attrs"), sym("noguard")], [
        sym("if"),
        [sym("or"), [sym("<"), sym("fd"), 0], [sym("u>="), sym("fd"), 1048576]],
        [
            sym("progn"),
            [sym("if"), [sym(">="), sym("fd"), 0], [sym("sys-void"), sym("close"), sym("fd")]],
            [sym("ret"), [None]]
        ]
    ], [
        sym("let"),
        [
            [sym("init_lk"), sym("i64"), [sym("sym-addr"), "acr_tcp_fd_lock"]],
            [sym("tp"), sym("i64"), [sym("sym-addr"), "acr_tcp_fd_tbl"]]
        ],
        [sym("call-void"), "rt_spin_lock", sym("init_lk")],
        [
            sym("let"),
            [[sym("tbl"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tp")], 0]]],
            [
                sym("if"),
                [sym("=="), sym("tbl"), 0],
                [
                    sym("progn"),
                    [sym("set!"), sym("tbl"), [sym("sys"), sym("mmap"), 0, 67108864, 3, 16418, -1, 0]],
                    [
                        sym("if"),
                        [sym("or"), [sym("<="), sym("tbl"), 0], [sym("u>"), sym("tbl"), -4096]],
                        [
                            sym("progn"),
                            [sym("call-void"), "rt_spin_unlock", sym("init_lk")],
                            [sym("sys-void"), sym("close"), sym("fd")],
                            [sym("ret"), [None]]
                        ]
                    ],
                    [
                        sym("impl"),
                        [sym("linux-kernel"), [sym("call"), "rt_acr_madvise", sym("tbl"), 67108864, 15]],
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
                                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_opt_sbworker"]], 0],
                                        0
                                    ],
                                    [sym("!="), [sym("tc-load"), sym("sandbox")], 2],
                                    [sym("=="), [sym("call"), "rt_acr_sys_membarrier", 16, 0], 0]
                                ],
                                [
                                    sym("let"),
                                    [[sym("pins"), sym("i64"), [sym("sys"), sym("mmap"), 0, 16384, 3, 34, -1, 0]]],
                                    [
                                        sym("if"),
                                        [sym("and"), [sym(">"), sym("pins"), 0], [sym("u<="), sym("pins"), -4096]],
                                        [
                                            sym("progn"),
                                            [
                                                sym("store-rel"),
                                                sym("i64"),
                                                [sym("i64->ptr"), [sym("sym-addr"), "acr_tcp_fd_pins_raw"]],
                                                0,
                                                sym("pins")
                                            ],
                                            [
                                                sym("store-rel"),
                                                sym("i64"),
                                                [sym("i64->ptr"), [sym("sym-addr"), "acr_tcp_fd_pins"]],
                                                0,
                                                sym("pins")
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("tp")], 0, sym("tbl")]
                ]
            ],
            [sym("call-void"), "rt_spin_unlock", sym("init_lk")],
            [
                sym("let"),
                [
                    [sym("start"), sym("i64"), [sym("and"), sym("fd"), 1048575]],
                    [sym("step"), sym("i64"), 0],
                    [sym("h"), sym("i64"), -1]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("step"), 1048576],
                    [
                        sym("let*"),
                        [
                            [sym("i"), sym("i64"), [sym("and"), [sym("+"), sym("start"), sym("step")], 1048575]],
                            [sym("ep"), sym("i64"), [sym("+"), sym("tbl"), [sym("shl"), sym("i"), 6]]]
                        ],
                        [
                            sym("if"),
                            [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("ep")], 8], 0],
                            [
                                sym("let"),
                                [[sym("lk"), sym("i64"), [sym("call"), "rt_acr_tcp_fd_lock_ptr", sym("i")]]],
                                [sym("call-void"), "rt_spin_lock", sym("lk")],
                                [
                                    sym("if"),
                                    [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ep")], 8], 0],
                                    [
                                        sym("let"),
                                        [
                                            [
                                                sym("gen"),
                                                sym("i64"),
                                                [
                                                    sym("and"),
                                                    [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ep")], 0], 1],
                                                    1099511627775
                                                ]
                                            ],
                                            [sym("hip"), sym("ptr"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tcp_fd_hi"]]],
                                            [sym("want_hi"), sym("i64"), [sym("+"), sym("i"), 1]]
                                        ],
                                        [sym("if"), [sym("=="), sym("gen"), 0], [sym("set!"), sym("gen"), 1]],
                                        [
                                            sym("while"),
                                            [sym("<"), [sym("load-acq"), sym("i64"), sym("hip"), 0], sym("want_hi")],
                                            [
                                                sym("let"),
                                                [[sym("cur_hi"), sym("i64"), [sym("load-acq"), sym("i64"), sym("hip"), 0]]],
                                                [sym("if"), [sym(">="), sym("cur_hi"), sym("want_hi")], [sym("break")]],
                                                [
                                                    sym("let-mv"),
                                                    [[sym("_oh"), sym("i64")], [sym("ok_h"), sym("b1")]],
                                                    [sym("cas"), sym("i64"), sym("hip"), 0, sym("cur_hi"), sym("want_hi")],
                                                    [sym("if"), sym("ok_h"), [sym("break")]]
                                                ]
                                            ]
                                        ],
                                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ep")], 0, sym("gen")],
                                        [sym("call-void"), "rt_acr_upb_spill_drop", sym("ep")],
                                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ep")], 16, 0],
                                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ep")], 24, sym("kind")],
                                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ep")], 48, 0],
                                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ep")], 56, 0],
                                        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("ep")], 8, [sym("+"), sym("fd"), 1]],
                                        [sym("set!"), sym("h"), [sym("or"), sym("i"), [sym("shl"), sym("gen"), 20]]]
                                    ]
                                ],
                                [sym("call-void"), "rt_spin_unlock", sym("lk")]
                            ]
                        ]
                    ],
                    [sym("if"), [sym(">="), sym("h"), 0], [sym("break")]],
                    [sym("set!"), sym("step"), [sym("+"), sym("step"), 1]]
                ],
                [
                    sym("if"),
                    [sym("<"), sym("h"), 0],
                    [sym("progn"), [sym("sys-void"), sym("close"), sym("fd")], [sym("ret"), [None]]]
                ],
                [sym("ret"), [sym("fix-word"), [sym("shl"), sym("h"), 3]]]
            ]
        ]
    ]], [
        sym("routine"),
        "rt_acr_tcp_fd_slot_locked",
        [[sym("h"), sym("i64")]],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard")],
        [
            sym("if"),
            [sym("or"), [sym("<"), sym("h"), 1048576], [sym("u>="), sym("h"), 1152921504606846976]],
            [sym("ret"), 0]
        ],
        [
            sym("let"),
            [
                [
                    sym("tbl"),
                    sym("i64"),
                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tcp_fd_tbl"]], 0]
                ]
            ],
            [sym("if"), [sym("=="), sym("tbl"), 0], [sym("ret"), 0]],
            [
                sym("let*"),
                [
                    [sym("ep"), sym("i64"), [sym("+"), sym("tbl"), [sym("shl"), [sym("and"), sym("h"), 1048575], 6]]],
                    [sym("st"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ep")], 8]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("=="), [sym("and"), sym("st"), 2097151], 0],
                        [sym("!="), [sym("and"), sym("st"), 2097152], 0],
                        [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ep")], 0], [sym("shr"), sym("h"), 20]]
                    ],
                    [sym("ret"), 0]
                ],
                [sym("ret"), sym("ep")]
            ]
        ]
    ], [
        sym("routine"),
        "rt_acr_tcp_fd_live_p",
        [[sym("h"), sym("i64")]],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard")],
        [
            sym("if"),
            [sym("or"), [sym("<"), sym("h"), 1048576], [sym("u>="), sym("h"), 1152921504606846976]],
            [sym("ret"), 0]
        ],
        [
            sym("let"),
            [
                [
                    sym("tbl"),
                    sym("i64"),
                    [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tcp_fd_tbl"]], 0]
                ]
            ],
            [sym("if"), [sym("=="), sym("tbl"), 0], [sym("ret"), 0]],
            [
                sym("let*"),
                [
                    [sym("ep"), sym("i64"), [sym("+"), sym("tbl"), [sym("shl"), [sym("and"), sym("h"), 1048575], 6]]],
                    [sym("st"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("ep")], 8]],
                    [sym("gen"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("ep")], 0]]
                ],
                [
                    sym("ret"),
                    [
                        sym("if"),
                        [
                            sym("and"),
                            [sym("!="), [sym("and"), sym("st"), 2097151], 0],
                            [sym("=="), [sym("and"), sym("st"), 2097152], 0],
                            [sym("=="), sym("gen"), [sym("shr"), sym("h"), 20]]
                        ],
                        1,
                        0
                    ]
                ]
            ]
        ]
    ]]

# Emit asymmetric-barrier per-worker hazard unpin helper.
# local
def xa_acr_reactor_tcp_pin_routines():
    return [
        [
            sym("routine"),
            "rt_acr_tcp_fd_unpin_cur",
            None,
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [
                        sym("pins"),
                        sym("i64"),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tcp_fd_pins_raw"]], 0]
                    ]
                ],
                [
                    sym("if"),
                    [sym("!="), sym("pins"), 0],
                    [
                        sym("let"),
                        [
                            [
                                sym("cw"),
                                sym("i64"),
                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 122896]], 0]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("!="), sym("cw"), 0],
                            [
                                sym("store-rel"),
                                sym("i64"),
                                [
                                    sym("i64->ptr"),
                                    [
                                        sym("+"),
                                        sym("pins"),
                                        [sym("shl"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cw")], 72], 6]
                                    ]
                                ],
                                0,
                                0
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Emit handle reference get and take routines.
# local
def xa_acr_reactor_tcp_ref_routines():
    return [[sym("routine"), "rt_acr_tcp_fd_get", [[sym("h"), sym("i64")]], sym("->"), [sym("i64")], [sym("attrs"), sym("noguard")], [
        sym("if"),
        [sym("or"), [sym("<"), sym("h"), 1048576], [sym("u>="), sym("h"), 1152921504606846976]],
        [sym("ret"), -1]
    ], [
        sym("let"),
        [
            [
                sym("tbl"),
                sym("i64"),
                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tcp_fd_tbl"]], 0]
            ]
        ],
        [sym("if"), [sym("=="), sym("tbl"), 0], [sym("ret"), -1]],
        [
            sym("let"),
            [
                [sym("ep"), sym("i64"), [sym("+"), sym("tbl"), [sym("shl"), [sym("and"), sym("h"), 1048575], 6]]],
                [sym("want_gen"), sym("i64"), [sym("shr"), sym("h"), 20]],
                [sym("fd_res"), sym("i64"), -1],
                [sym("done"), sym("i64"), 0]
            ],
            [
                sym("while"),
                [sym("=="), sym("done"), 0],
                [
                    sym("let"),
                    [[sym("st"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("ep")], 8]]],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("=="), [sym("and"), sym("st"), 2097151], 0],
                            [sym("!="), [sym("and"), sym("st"), 2097152], 0],
                            [sym(">="), [sym("and"), [sym("shr"), sym("st"), 23], 268435455], 268435454]
                        ],
                        [sym("ret"), -1]
                    ],
                    [
                        sym("if"),
                        [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("ep")], 0], sym("want_gen")],
                        [sym("ret"), -1]
                    ],
                    [
                        sym("let"),
                        [[sym("nxt"), sym("i64"), [sym("+"), sym("st"), 8388608]]],
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym("=="), [sym("and"), sym("st"), 4194304], 0],
                                [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ep")], 24], 1],
                                [
                                    sym("!="),
                                    [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tcp_fd_pins"]], 0],
                                    0
                                ]
                            ],
                            [
                                sym("let"),
                                [[sym("bc"), sym("i64"), [sym("and"), [sym("shr"), sym("st"), 51], 7]]],
                                [
                                    sym("if"),
                                    [sym("<"), sym("bc"), 4],
                                    [sym("set!"), sym("nxt"), [sym("+"), sym("nxt"), 2251799813685248]],
                                    [
                                        sym("let"),
                                        [
                                            [
                                                sym("cw_p"),
                                                sym("i64"),
                                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 122896]], 0]
                                            ]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("!="), sym("cw_p"), 0],
                                            [
                                                sym("let*"),
                                                [
                                                    [
                                                        sym("ow"),
                                                        sym("i64"),
                                                        [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cw_p")], 72], 1]
                                                    ],
                                                    [sym("rfd"), sym("i64"), [sym("-"), [sym("and"), sym("st"), 2097151], 1]],
                                                    [
                                                        sym("fdst_p"),
                                                        sym("i64"),
                                                        [
                                                            sym("if"),
                                                            [sym("u<"), sym("rfd"), 1048576],
                                                            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_fdst"]], 0],
                                                            0
                                                        ]
                                                    ],
                                                    [
                                                        sym("cell"),
                                                        sym("i64"),
                                                        [
                                                            sym("if"),
                                                            [sym("!="), sym("fdst_p"), 0],
                                                            [sym("and"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("+"), [sym("+"), sym("fdst_p"), 16], [sym("shl"), sym("rfd"), 6]]], 0], 65535],
                                                            0
                                                        ]
                                                    ]
                                                ],
                                                [
                                                    sym("if"),
                                                    [sym("and"), [sym(">"), sym("ow"), 0], [sym("<="), sym("ow"), 256]],
                                                    [
                                                        sym("if"),
                                                        [
                                                            sym("or"),
                                                            [sym("=="), sym("cell"), sym("ow")],
                                                            [sym("and"), [sym("=="), sym("cell"), 0], [sym(">="), sym("bc"), 5]]
                                                        ],
                                                        [
                                                            sym("set!"),
                                                            sym("nxt"),
                                                            [sym("or"), sym("nxt"), [sym("or"), 4194304, [sym("shl"), sym("ow"), 54]]]
                                                        ],
                                                        [
                                                            sym("if"),
                                                            [sym("and"), [sym("=="), sym("cell"), 0], [sym("<"), sym("bc"), 5]],
                                                            [sym("set!"), sym("nxt"), [sym("+"), sym("nxt"), 2251799813685248]]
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
                            [sym("cas"), sym("i64"), [sym("i64->ptr"), sym("ep")], 8, sym("st"), sym("nxt")],
                            [
                                sym("if"),
                                sym("ok"),
                                [
                                    sym("let"),
                                    [[sym("g2"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("ep")], 0]]],
                                    [
                                        sym("if"),
                                        [sym("=="), sym("g2"), sym("want_gen")],
                                        [
                                            sym("progn"),
                                            [sym("set!"), sym("fd_res"), [sym("-"), [sym("and"), sym("st"), 2097151], 1]],
                                            [sym("set!"), sym("done"), 1]
                                        ],
                                        [
                                            sym("progn"),
                                            [
                                                sym("call-void"),
                                                "rt_acr_tcp_fd_put",
                                                [sym("or"), [sym("and"), sym("h"), 1048575], [sym("shl"), sym("g2"), 20]]
                                            ],
                                            [sym("ret"), -1]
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
    ]], [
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
                    [sym("ep"), sym("i64"), 0],
                    [sym("fd_res"), sym("i64"), -1],
                    [sym("was_pinned"), sym("i64"), 0],
                    [sym("done"), sym("i64"), 0]
                ],
                [
                    sym("while"),
                    [sym("=="), sym("done"), 0],
                    [sym("set!"), sym("ep"), [sym("call"), "rt_acr_tcp_fd_slot_locked", sym("h")]],
                    [
                        sym("if"),
                        [sym("=="), sym("ep"), 0],
                        [sym("progn"), [sym("call-void"), "rt_spin_unlock", sym("lk")], [sym("ret"), -1]]
                    ],
                    [
                        sym("let"),
                        [[sym("st"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("ep")], 8]]],
                        [
                            sym("let-mv"),
                            [[sym("seen"), sym("i64")], [sym("ok"), sym("b1")]],
                            [
                                sym("cas"),
                                sym("i64"),
                                [sym("i64->ptr"), sym("ep")],
                                8,
                                sym("st"),
                                [sym("+"), [sym("or"), sym("st"), 2097152], 8388608]
                            ],
                            [
                                sym("if"),
                                sym("ok"),
                                [
                                    sym("progn"),
                                    [
                                        sym("if"),
                                        [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ep")], 24], 2],
                                        [sym("call-void"), "rt_acr_upb_spill_drop", sym("ep")]
                                    ],
                                    [
                                        sym("set!"),
                                        sym("was_pinned"),
                                        [
                                            sym("if"),
                                            [sym("!="), [sym("and"), sym("st"), 4194304], 0],
                                            [sym("and"), [sym("shr"), sym("st"), 54], 511],
                                            0
                                        ]
                                    ],
                                    [sym("set!"), sym("fd_res"), [sym("-"), [sym("and"), sym("st"), 2097151], 1]],
                                    [sym("set!"), sym("done"), 1]
                                ]
                            ]
                        ]
                    ]
                ],
                [sym("call-void"), "rt_spin_unlock", sym("lk")],
                [
                    sym("if"),
                    [sym("and"), [sym(">"), sym("was_pinned"), 0], [sym("<="), sym("was_pinned"), 256]],
                    [
                        sym("let*"),
                        [
                            [
                                sym("cw_c"),
                                sym("i64"),
                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 122896]], 0]
                            ],
                            [
                                sym("my_ow"),
                                sym("i64"),
                                [
                                    sym("if"),
                                    [sym("!="), sym("cw_c"), 0],
                                    [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cw_c")], 72], 1],
                                    0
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
                                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tcp_fd_pins_raw"]], 0]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("!="), sym("pins"), 0],
                                    [
                                        sym("progn"),
                                        [
                                            sym("if"),
                                            [sym("<"), [sym("call"), "rt_acr_sys_membarrier", 8, 0], 0],
                                            [
                                                sym("let"),
                                                [[sym("ts"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 16]]]],
                                                [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tcp_fd_pins"]], 0, 0],
                                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ts")], 0, 0],
                                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ts")], 8, 1000000],
                                                [sym("sys-void"), sym("nanosleep"), sym("ts"), 0]
                                            ]
                                        ],
                                        [
                                            sym("let"),
                                            [
                                                [sym("ps"), sym("i64"), [sym("+"), sym("pins"), [sym("shl"), [sym("-"), sym("was_pinned"), 1], 6]]],
                                                [sym("sp"), sym("i64"), 0]
                                            ],
                                            [
                                                sym("while"),
                                                [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("ps")], 0], sym("h")],
                                                [sym("set!"), sym("sp"), [sym("+"), sym("sp"), 1]],
                                                [
                                                    sym("if"),
                                                    [sym(">="), sym("sp"), 1024],
                                                    [sym("progn"), [sym("sys-void"), sym("sched_yield")], [sym("set!"), sym("sp"), 0]],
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
    ]]

# Emit handle reference release (split cold closing path from fast register-only CAS) and deadline helper.
# local
def xa_acr_reactor_tcp_put_routines():
    return [
        [
            sym("routine"),
            "rt_acr_tcp_fd_put_close",
            [[sym("h"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [
                        sym("tbl"),
                        sym("i64"),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tcp_fd_tbl"]], 0]
                    ],
                    [sym("ep"), sym("i64"), [sym("+"), sym("tbl"), [sym("shl"), [sym("and"), sym("h"), 1048575], 6]]],
                    [sym("want_gen"), sym("i64"), [sym("shr"), sym("h"), 20]],
                    [sym("lk"), sym("i64"), [sym("call"), "rt_acr_tcp_fd_lock_ptr", sym("h")]],
                    [sym("done"), sym("i64"), 0]
                ],
                [
                    sym("while"),
                    [sym("=="), sym("done"), 0],
                    [
                        sym("let"),
                        [
                            [sym("cfd"), sym("i64"), -1],
                            [
                                sym("dgram"),
                                sym("i64"),
                                [sym("if"), [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ep")], 24], 2], 1, 0]
                            ]
                        ],
                        [sym("call-void"), "rt_spin_lock", sym("lk")],
                        [
                            sym("let*"),
                            [
                                [sym("st2"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("ep")], 8]],
                                [sym("refs2"), sym("i64"), [sym("and"), [sym("shr"), sym("st2"), 23], 268435455]]
                            ],
                            [
                                sym("if"),
                                [
                                    sym("or"),
                                    [sym("=="), [sym("and"), sym("st2"), 2097151], 0],
                                    [sym("=="), sym("refs2"), 0],
                                    [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ep")], 0], sym("want_gen")]
                                ],
                                [sym("set!"), sym("done"), 1],
                                [
                                    sym("if"),
                                    [sym("and"), [sym("!="), [sym("and"), sym("st2"), 2097152], 0], [sym("=="), sym("refs2"), 1]],
                                    [
                                        sym("let-mv"),
                                        [[sym("seen"), sym("i64")], [sym("ok"), sym("b1")]],
                                        [sym("cas"), sym("i64"), [sym("i64->ptr"), sym("ep")], 8, sym("st2"), 0],
                                        [
                                            sym("if"),
                                            sym("ok"),
                                            [
                                                sym("progn"),
                                                [sym("call-void"), "rt_acr_upb_spill_drop", sym("ep")],
                                                [sym("set!"), sym("cfd"), [sym("-"), [sym("and"), sym("st2"), 2097151], 1]],
                                                [sym("set!"), sym("done"), 1]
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
                                            8,
                                            sym("st2"),
                                            [sym("-"), sym("st2"), 8388608]
                                        ],
                                        [sym("if"), sym("ok"), [sym("set!"), sym("done"), 1]]
                                    ]
                                ]
                            ]
                        ],
                        [sym("call-void"), "rt_spin_unlock", sym("lk")],
                        [
                            sym("if"),
                            [sym(">="), sym("cfd"), 0],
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
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("or"), [sym("<"), sym("h"), 1048576], [sym("u>="), sym("h"), 1152921504606846976]],
                [sym("ret")]
            ],
            [
                sym("let"),
                [
                    [
                        sym("tbl"),
                        sym("i64"),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tcp_fd_tbl"]], 0]
                    ]
                ],
                [sym("if"), [sym("=="), sym("tbl"), 0], [sym("ret")]],
                [
                    sym("let"),
                    [
                        [sym("ep"), sym("i64"), [sym("+"), sym("tbl"), [sym("shl"), [sym("and"), sym("h"), 1048575], 6]]],
                        [sym("want_gen"), sym("i64"), [sym("shr"), sym("h"), 20]]
                    ],
                    [
                        sym("while"),
                        [sym("=="), 1, 1],
                        [
                            sym("let*"),
                            [
                                [sym("st"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("ep")], 8]],
                                [sym("refs"), sym("i64"), [sym("and"), [sym("shr"), sym("st"), 23], 268435455]]
                            ],
                            [
                                sym("if"),
                                [
                                    sym("or"),
                                    [sym("=="), [sym("and"), sym("st"), 2097151], 0],
                                    [sym("=="), sym("refs"), 0],
                                    [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("ep")], 0], sym("want_gen")]
                                ],
                                [sym("ret")]
                            ],
                            [
                                sym("if"),
                                [sym("and"), [sym("!="), [sym("and"), sym("st"), 2097152], 0], [sym("=="), sym("refs"), 1]],
                                [sym("tailcall"), "rt_acr_tcp_fd_put_close", sym("h")]
                            ],
                            [
                                sym("let-mv"),
                                [[sym("seen"), sym("i64")], [sym("ok"), sym("b1")]],
                                [sym("cas"), sym("i64"), [sym("i64->ptr"), sym("ep")], 8, sym("st"), [sym("-"), sym("st"), 8388608]],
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
                [sym("if"), [sym("<"), sym("now"), 0], [sym("ret"), -1, -1]],
                [
                    sym("let"),
                    [
                        [
                            sym("dl0"),
                            sym("i64"),
                            [
                                sym("if"),
                                [sym("<"), sym("deadline"), 0],
                                [
                                    sym("+"),
                                    sym("now"),
                                    [sym("*"), [sym("if"), [sym(">"), sym("tmo_ms"), 86400000], 86400000, sym("tmo_ms")], 1000000]
                                ],
                                sym("deadline")
                            ]
                        ]
                    ],
                    [
                        sym("let"),
                        [[sym("left"), sym("i64"), [sym("-"), sym("dl0"), sym("now")]]],
                        [sym("if"), [sym("<="), sym("left"), 0], [sym("ret"), -1, -1]],
                        [
                            sym("let"),
                            [[sym("wms"), sym("i64"), [sym("sdiv"), [sym("+"), sym("left"), 999999], 1000000]]],
                            [
                                sym("ret"),
                                sym("dl0"),
                                [sym("+"), sym("now"), [sym("*"), [sym("if"), [sym("<"), sym("wms"), 1], 1, sym("wms")], 1000000]]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Emit the owner-epoch CAS that lib/acr_tls.aln uses to reject stale or handed-off TLS connection states.
# local
def xa_acr_reactor_tcp_owner_routines():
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
            [sym("call-void"), "rt_w1s_chk_cap", 8],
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
                    [sym("!="), [sym("and"), [sym("or"), [sym("or"), sym("fw"), sym("ew")], sym("nw")], 7], 0],
                    [sym("ret"), [None]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("lw"), 8],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym(">"), sym("ew"), -16],
                            [
                                sym("and"),
                                [sym("!="), sym("nw"), -8],
                                [sym("or"), [sym(">"), sym("nw"), -16], [sym("!="), sym("nw"), [sym("-"), sym("ew"), 8]]]
                            ]
                        ],
                        [sym("ret"), [None]]
                    ],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("and"), [sym("!="), sym("lw"), 0], [sym("!="), sym("lw"), 16]],
                            [sym("<"), sym("ew"), 0],
                            [
                                sym("and"),
                                [sym("!="), sym("nw"), -8],
                                [sym("not"), [sym("and"), [sym("=="), sym("lw"), 0], [sym("=="), sym("nw"), -16]]],
                                [sym("or"), [sym("<"), sym("nw"), 0], [sym("!="), sym("nw"), [sym("+"), sym("ew"), 8]]]
                            ]
                        ],
                        [sym("ret"), [None]]
                    ]
                ],
                [
                    sym("let*"),
                    [
                        [sym("th"), sym("i64"), [sym("sar"), sym("fw"), 3]],
                        [sym("fd"), sym("i64"), [sym("call"), "rt_acr_tcp_fd_get", sym("th")]]
                    ],
                    [sym("if"), [sym("<"), sym("fd"), 0], [sym("ret"), [None]]],
                    [
                        sym("let*"),
                        [
                            [
                                sym("ep"),
                                sym("i64"),
                                [
                                    sym("+"),
                                    [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tcp_fd_tbl"]], 0],
                                    [sym("shl"), [sym("and"), sym("th"), 1048575], 6]
                                ]
                            ],
                            [sym("at"), sym("i64"), [sym("+"), sym("ep"), [sym("if"), [sym("=="), sym("lw"), 16], 56, 48]]]
                        ],
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym("=="), sym("lw"), 16],
                                [sym(">"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("ep")], 48], -16]
                            ],
                            [sym("progn"), [sym("call-void"), "rt_acr_tcp_fd_put", sym("th")], [sym("ret"), [None]]]
                        ],
                        [
                            sym("let-mv"),
                            [[sym("seen"), sym("i64")], [sym("ok"), sym("b1")]],
                            [sym("cas"), sym("i64"), [sym("i64->ptr"), sym("at")], 0, sym("ew"), sym("nw")],
                            [sym("call-void"), "rt_acr_tcp_fd_put", sym("th")],
                            [sym("ret"), [sym("if"), sym("ok"), [sym("true")], [None]]]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Emit the connect wait and IPv4 listen variants.
# local
def xa_acr_reactor_tcp_listen_routines():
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
                    [sym("so_err"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8]]],
                    [sym("optlen"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8]]],
                    [sym("pfd"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8]]],
                    [sym("ts"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 16]]]
                ],
                [
                    sym("while"),
                    [sym("=="), 1, 1],
                    [
                        sym("let"),
                        [[sym("wms"), sym("i64"), -1]],
                        [sym("if"), [sym("=="), sym("tmo_ms"), 0], [sym("ret"), 0]],
                        [
                            sym("if"),
                            [sym(">"), sym("tmo_ms"), 0],
                            [
                                sym("let"),
                                [[sym("left"), sym("i64"), [sym("-"), sym("deadline"), [sym("call"), "rt_acr_now_ns"]]]],
                                [sym("if"), [sym("<="), sym("left"), 0], [sym("ret"), 0]],
                                [sym("set!"), sym("wms"), [sym("sdiv"), [sym("+"), sym("left"), 999999], 1000000]],
                                [sym("if"), [sym("<"), sym("wms"), 1], [sym("set!"), sym("wms"), 1]]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("<="), [sym("call"), "rt_acr_reactor_wait_fd", sym("fd"), 4, sym("wms")], 0],
                            [sym("ret"), 0]
                        ],
                        [sym("store"), sym("i32"), [sym("i64->ptr"), sym("so_err")], 0, [sym("trunc"), sym("i32"), 0]],
                        [sym("store"), sym("i32"), [sym("i64->ptr"), sym("optlen")], 0, [sym("trunc"), sym("i32"), 4]],
                        [
                            sym("impl"),
                            [
                                sym("apple"),
                                [
                                    sym("if"),
                                    [
                                        sym("or"),
                                        [sym("<"), [sym("call"), "rt_pal_getsockopt", sym("fd"), 1, 4, sym("so_err"), sym("optlen")], 0],
                                        [
                                            sym("!="),
                                            [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("so_err")], 0]],
                                            0
                                        ]
                                    ],
                                    [sym("ret"), 0]
                                ]
                            ],
                            [
                                sym("portable"),
                                [
                                    sym("if"),
                                    [
                                        sym("or"),
                                        [sym("<"), [sym("sys"), sym("getsockopt"), sym("fd"), 1, 4, sym("so_err"), sym("optlen")], 0],
                                        [
                                            sym("!="),
                                            [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("so_err")], 0]],
                                            0
                                        ]
                                    ],
                                    [sym("ret"), 0]
                                ]
                            ]
                        ],
                        [sym("store"), sym("i32"), [sym("i64->ptr"), sym("pfd")], 0, [sym("trunc"), sym("i32"), sym("fd")]],
                        [sym("store"), sym("i16"), [sym("i64->ptr"), sym("pfd")], 4, [sym("trunc"), sym("i16"), 4]],
                        [sym("store"), sym("i16"), [sym("i64->ptr"), sym("pfd")], 6, [sym("trunc"), sym("i16"), 0]],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ts")], 0, 0],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ts")], 8, 0],
                        [
                            sym("if"),
                            [sym(">"), [sym("sys"), sym("ppoll"), sym("pfd"), 1, sym("ts"), 0, 8], 0],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("rev"),
                                        sym("i64"),
                                        [sym("zext"), sym("i64"), [sym("load"), sym("i16"), [sym("i64->ptr"), sym("pfd")], 6]]
                                    ]
                                ],
                                [sym("if"), [sym("!="), [sym("and"), sym("rev"), 24], 0], [sym("ret"), 0]],
                                [sym("if"), [sym("!="), [sym("and"), sym("rev"), 4], 0], [sym("ret"), 1]]
                            ]
                        ]
                    ]
                ],
                [sym("ret"), 0]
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
                    [sym("sa_out_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 32]]],
                    [sym("alen_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8]]]
                ],
                [sym("memset"), [sym("i64->ptr"), sym("sa_out_i")], 0, 32],
                [
                    sym("store"),
                    sym("i32"),
                    [sym("i64->ptr"), sym("alen_i")],
                    0,
                    [sym("trunc"), sym("i32"), sym("salen")]
                ],
                [
                    sym("if"),
                    [sym("<"), [sym("call"), "rt_acr_sys_getsockname", sym("lfd"), sym("sa_out_i"), sym("alen_i")], 0],
                    [sym("progn"), [sym("sys-void"), sym("close"), sym("lfd")], [sym("ret"), [None]]]
                ],
                [
                    sym("let*"),
                    [
                        [
                            sym("hi"),
                            sym("i64"),
                            [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("sa_out_i")], 2]]
                        ],
                        [
                            sym("lo"),
                            sym("i64"),
                            [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("sa_out_i")], 3]]
                        ],
                        [sym("bport"), sym("i64"), [sym("or"), [sym("shl"), sym("hi"), 8], sym("lo")]],
                        [sym("pub"), sym("val"), [sym("call"), "rt_acr_tcp_fd_publish", sym("lfd")]]
                    ],
                    [sym("if"), [sym("=="), [sym("val->i64"), sym("pub")], 7], [sym("ret"), [None]]],
                    [sym("tailcall"), "rt_b_cons", sym("pub"), [sym("fix-word"), [sym("shl"), sym("bport"), 3]]]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_tcp_listen",
            [[sym("port_val"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("call-void"), "rt_w1s_chk_cap", 8],
            [
                sym("let"),
                [[sym("pw"), sym("i64"), [sym("val->i64"), sym("port_val")]]],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("pw"), 7], 0],
                    [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [None]]]
                ],
                [
                    sym("let*"),
                    [
                        [sym("raw_p"), sym("i64"), [sym("sar"), sym("pw"), 3]],
                        [sym("bind_ip"), sym("i64"), [sym("if"), [sym("<"), sym("raw_p"), 0], 0, 16777343]],
                        [
                            sym("port"),
                            sym("i64"),
                            [sym("if"), [sym("<"), sym("raw_p"), 0], [sym("-"), 0, sym("raw_p")], sym("raw_p")]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("or"), [sym("<"), sym("port"), 0], [sym(">"), sym("port"), 65535]],
                        [sym("ret"), [None]]
                    ],
                    [
                        sym("let"),
                        [[sym("lfd"), sym("i64"), [sym("sys"), sym("socket"), 2, 526337, 0]]],
                        [sym("if"), [sym("<"), sym("lfd"), 0], [sym("ret"), [None]]],
                        [
                            sym("let"),
                            [
                                [sym("one_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8]]],
                                [sym("sa_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 16]]]
                            ],
                            [sym("store"), sym("i32"), [sym("i64->ptr"), sym("one_i")], 0, [sym("trunc"), sym("i32"), 1]],
                            [sym("sys-void"), sym("setsockopt"), sym("lfd"), 1, 2, sym("one_i"), 4],
                            [sym("memset"), [sym("i64->ptr"), sym("sa_i")], 0, 16],
                            [sym("store"), sym("i16"), [sym("i64->ptr"), sym("sa_i")], 0, [sym("trunc"), sym("i16"), 2]],
                            [
                                sym("store"),
                                sym("i8"),
                                [sym("i64->ptr"), sym("sa_i")],
                                2,
                                [sym("trunc"), sym("i8"), [sym("and"), [sym("shr"), sym("port"), 8], 255]]
                            ],
                            [
                                sym("store"),
                                sym("i8"),
                                [sym("i64->ptr"), sym("sa_i")],
                                3,
                                [sym("trunc"), sym("i8"), [sym("and"), sym("port"), 255]]
                            ],
                            [
                                sym("store"),
                                sym("i32"),
                                [sym("i64->ptr"), sym("sa_i")],
                                4,
                                [sym("trunc"), sym("i32"), sym("bind_ip")]
                            ],
                            [
                                sym("if"),
                                [sym("<"), [sym("sys"), sym("bind"), sym("lfd"), sym("sa_i"), 16], 0],
                                [sym("progn"), [sym("sys-void"), sym("close"), sym("lfd")], [sym("ret"), [None]]]
                            ],
                            [
                                sym("if"),
                                [sym("<"), [sym("sys"), sym("listen"), sym("lfd"), 4096], 0],
                                [sym("progn"), [sym("sys-void"), sym("close"), sym("lfd")], [sym("ret"), [None]]]
                            ],
                            [sym("tailcall"), "rt_acr_tcp_listen_publish", sym("lfd"), 16]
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
            [sym("call-void"), "rt_w1s_chk_cap", 8],
            [
                sym("let"),
                [[sym("pw"), sym("i64"), [sym("val->i64"), sym("port_val")]]],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("pw"), 7], 0],
                    [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [None]]]
                ],
                [
                    sym("let*"),
                    [
                        [sym("raw_p"), sym("i64"), [sym("sar"), sym("pw"), 3]],
                        [sym("bind_ip"), sym("i64"), [sym("if"), [sym("<"), sym("raw_p"), 0], 0, 16777343]],
                        [
                            sym("port"),
                            sym("i64"),
                            [sym("if"), [sym("<"), sym("raw_p"), 0], [sym("-"), 0, sym("raw_p")], sym("raw_p")]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("or"), [sym("<"), sym("port"), 0], [sym(">"), sym("port"), 65535]],
                        [sym("ret"), [None]]
                    ],
                    [
                        sym("let"),
                        [[sym("lfd"), sym("i64"), [sym("sys"), sym("socket"), 2, 526337, 0]]],
                        [sym("if"), [sym("<"), sym("lfd"), 0], [sym("ret"), [None]]],
                        [
                            sym("let"),
                            [
                                [sym("one_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8]]],
                                [sym("sa_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 16]]]
                            ],
                            [sym("store"), sym("i32"), [sym("i64->ptr"), sym("one_i")], 0, [sym("trunc"), sym("i32"), 1]],
                            [sym("sys-void"), sym("setsockopt"), sym("lfd"), 1, 2, sym("one_i"), 4],
                            [
                                sym("if"),
                                [sym("<"), [sym("sys"), sym("setsockopt"), sym("lfd"), 1, 15, sym("one_i"), 4], 0],
                                [sym("progn"), [sym("sys-void"), sym("close"), sym("lfd")], [sym("ret"), [None]]]
                            ],
                            [sym("memset"), [sym("i64->ptr"), sym("sa_i")], 0, 16],
                            [sym("store"), sym("i16"), [sym("i64->ptr"), sym("sa_i")], 0, [sym("trunc"), sym("i16"), 2]],
                            [
                                sym("store"),
                                sym("i8"),
                                [sym("i64->ptr"), sym("sa_i")],
                                2,
                                [sym("trunc"), sym("i8"), [sym("and"), [sym("shr"), sym("port"), 8], 255]]
                            ],
                            [
                                sym("store"),
                                sym("i8"),
                                [sym("i64->ptr"), sym("sa_i")],
                                3,
                                [sym("trunc"), sym("i8"), [sym("and"), sym("port"), 255]]
                            ],
                            [
                                sym("store"),
                                sym("i32"),
                                [sym("i64->ptr"), sym("sa_i")],
                                4,
                                [sym("trunc"), sym("i32"), sym("bind_ip")]
                            ],
                            [
                                sym("if"),
                                [sym("<"), [sym("sys"), sym("bind"), sym("lfd"), sym("sa_i"), 16], 0],
                                [sym("progn"), [sym("sys-void"), sym("close"), sym("lfd")], [sym("ret"), [None]]]
                            ],
                            [
                                sym("if"),
                                [sym("<"), [sym("sys"), sym("listen"), sym("lfd"), 4096], 0],
                                [sym("progn"), [sym("sys-void"), sym("close"), sym("lfd")], [sym("ret"), [None]]]
                            ],
                            [sym("tailcall"), "rt_acr_tcp_listen_publish", sym("lfd"), 16]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Emit IPv6 reuseport listen, accept, connect and the read entry point.
# local
def xa_acr_reactor_tcp_accept_routines():
    return [
        [
            sym("routine"),
            "rt_acr_tcp6_listen_reuseport",
            [[sym("port_val"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("call-void"), "rt_w1s_chk_cap", 8],
            [
                sym("let"),
                [[sym("pw"), sym("i64"), [sym("val->i64"), sym("port_val")]]],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("pw"), 7], 0],
                    [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [None]]]
                ],
                [
                    sym("let*"),
                    [
                        [sym("raw_p"), sym("i64"), [sym("sar"), sym("pw"), 3]],
                        [sym("loopback"), sym("i64"), [sym("if"), [sym("<"), sym("raw_p"), 0], 0, 1]],
                        [
                            sym("port"),
                            sym("i64"),
                            [sym("if"), [sym("<"), sym("raw_p"), 0], [sym("-"), 0, sym("raw_p")], sym("raw_p")]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("or"), [sym("<"), sym("port"), 0], [sym(">"), sym("port"), 65535]],
                        [sym("ret"), [None]]
                    ],
                    [
                        sym("let"),
                        [[sym("lfd"), sym("i64"), [sym("sys"), sym("socket"), 10, 526337, 0]]],
                        [sym("if"), [sym("<"), sym("lfd"), 0], [sym("ret"), [None]]],
                        [
                            sym("let"),
                            [
                                [sym("one_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8]]],
                                [sym("sa_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 32]]]
                            ],
                            [sym("store"), sym("i32"), [sym("i64->ptr"), sym("one_i")], 0, [sym("trunc"), sym("i32"), 1]],
                            [sym("sys-void"), sym("setsockopt"), sym("lfd"), 1, 2, sym("one_i"), 4],
                            [
                                sym("if"),
                                [sym("<"), [sym("sys"), sym("setsockopt"), sym("lfd"), 1, 15, sym("one_i"), 4], 0],
                                [sym("progn"), [sym("sys-void"), sym("close"), sym("lfd")], [sym("ret"), [None]]]
                            ],
                            [sym("memset"), [sym("i64->ptr"), sym("sa_i")], 0, 28],
                            [sym("store"), sym("i16"), [sym("i64->ptr"), sym("sa_i")], 0, [sym("trunc"), sym("i16"), 10]],
                            [
                                sym("store"),
                                sym("i8"),
                                [sym("i64->ptr"), sym("sa_i")],
                                2,
                                [sym("trunc"), sym("i8"), [sym("and"), [sym("shr"), sym("port"), 8], 255]]
                            ],
                            [
                                sym("store"),
                                sym("i8"),
                                [sym("i64->ptr"), sym("sa_i")],
                                3,
                                [sym("trunc"), sym("i8"), [sym("and"), sym("port"), 255]]
                            ],
                            [
                                sym("if"),
                                [sym("!="), sym("loopback"), 0],
                                [sym("store"), sym("i8"), [sym("i64->ptr"), sym("sa_i")], 23, [sym("trunc"), sym("i8"), 1]]
                            ],
                            [
                                sym("if"),
                                [sym("<"), [sym("sys"), sym("bind"), sym("lfd"), sym("sa_i"), 28], 0],
                                [sym("progn"), [sym("sys-void"), sym("close"), sym("lfd")], [sym("ret"), [None]]]
                            ],
                            [
                                sym("if"),
                                [sym("<"), [sym("sys"), sym("listen"), sym("lfd"), 4096], 0],
                                [sym("progn"), [sym("sys-void"), sym("close"), sym("lfd")], [sym("ret"), [None]]]
                            ],
                            [sym("tailcall"), "rt_acr_tcp_listen_publish", sym("lfd"), 28]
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
            [sym("call-void"), "rt_w1s_chk_cap", 8],
            [
                sym("let"),
                [
                    [sym("lw"), sym("i64"), [sym("val->i64"), sym("lfd_val")]],
                    [sym("tw"), sym("i64"), [sym("val->i64"), sym("timeout_ms_val")]]
                ],
                [
                    sym("if"),
                    [sym("or"), [sym("!="), [sym("and"), sym("lw"), 7], 0], [sym("!="), [sym("and"), sym("tw"), 7], 0]],
                    [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [None]]]
                ],
                [
                    sym("let*"),
                    [
                        [sym("lh"), sym("i64"), [sym("sar"), sym("lw"), 3]],
                        [sym("lfd"), sym("i64"), [sym("call"), "rt_acr_tcp_fd_get", sym("lh")]],
                        [sym("tmo_ms"), sym("i64"), [sym("sar"), sym("tw"), 3]],
                        [sym("dp"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8]]]
                    ],
                    [sym("if"), [sym("<"), sym("lfd"), 0], [sym("ret"), [None]]],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("dp")], 0, -1],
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
                            [sym("=="), sym("cfd"), -1000],
                            [
                                sym("set!"),
                                sym("cfd"),
                                [
                                    sym("call"),
                                    "rt_acr_tcp_accept_poll",
                                    sym("lh"),
                                    sym("lfd"),
                                    sym("tmo_ms"),
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dp")], 0]
                                ]
                            ]
                        ],
                        [sym("call-void"), "rt_acr_tcp_fd_put", sym("lh")],
                        [sym("if"), [sym("<"), sym("cfd"), 0], [sym("ret"), [None]]],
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
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 122888]], 0]
                    ]
                ],
                [
                    sym("while"),
                    [sym("=="), 1, 1],
                    [
                        sym("if"),
                        [
                            sym("and"),
                            [sym("!="), sym("act"), 0],
                            [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("act")], 192], 2]
                        ],
                        [sym("ret"), -4]
                    ],
                    [sym("if"), [sym("=="), [sym("call"), "rt_acr_tcp_fd_live_p", sym("lh")], 0], [sym("ret"), -9]],
                    [
                        sym("let"),
                        [[sym("saved"), sym("i64"), [sym("call"), "rt_acr_upb_accept_saved", sym("lh"), -1]]],
                        [
                            sym("if"),
                            [sym(">="), sym("saved"), 0],
                            [
                                sym("tailcall"),
                                "rt_acr_upb_accept_result",
                                sym("act"),
                                sym("lh"),
                                sym("lfd"),
                                [sym("+"), sym("saved"), 1]
                            ]
                        ]
                    ],
                    [
                        sym("let*"),
                        [
                            [
                                sym("epp"),
                                sym("i64"),
                                [sym("if"), [sym("=="), sym("tmo_ms"), 0], 0, [sym("call"), "rt_acr_reactor_fdep_ptr", sym("lfd")]]
                            ],
                            [
                                sym("tok"),
                                sym("i64"),
                                [
                                    sym("if"),
                                    [sym("u<"), sym("lfd"), 1048576],
                                    [
                                        sym("+"),
                                        [
                                            sym("if"),
                                            [sym("=="), sym("epp"), 0],
                                            0,
                                            [sym("zext"), sym("i64"), [sym("load-acq"), sym("i32"), [sym("i64->ptr"), sym("epp")], 0]]
                                        ],
                                        1
                                    ],
                                    0
                                ]
                            ],
                            [sym("rc"), sym("i64"), [sym("sys"), sym("accept4"), sym("lfd"), 0, 0, 526336]],
                            [sym("wdl"), sym("i64"), -1]
                        ],
                        [sym("if"), [sym("=="), sym("rc"), -4], [sym("continue")]],
                        [
                            sym("if"),
                            [sym("or"), [sym("!="), sym("rc"), -11], [sym("=="), sym("tmo_ms"), 0]],
                            [sym("ret"), sym("rc")]
                        ],
                        [
                            sym("if"),
                            [sym(">"), sym("tmo_ms"), 0],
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
                                [sym("and"), [sym(">"), sym("tmo_ms"), 0], [sym("<"), sym("wdl"), 0]],
                                [
                                    sym("<="),
                                    [
                                        sym("call"),
                                        "rt_acr_reactor_wait_fd_tok",
                                        sym("lfd"),
                                        1,
                                        sym("wdl"),
                                        [sym("+"), sym("lh"), 1],
                                        sym("tok")
                                    ],
                                    0
                                ]
                            ],
                            [sym("ret"), -11]
                        ]
                    ]
                ],
                [sym("ret"), -11]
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
                [[sym("one_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8]]]],
                [sym("store"), sym("i32"), [sym("i64->ptr"), sym("one_i")], 0, [sym("trunc"), sym("i32"), 1]],
                [sym("sys-void"), sym("setsockopt"), sym("cfd"), 6, 1, sym("one_i"), 4],
                [sym("tailcall"), "rt_acr_tcp_fd_publish_stream", sym("cfd")]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_tcp_connect",
            [[sym("host_str"), sym("val")], [sym("port_val"), sym("val")], [sym("timeout_ms_val"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("call-void"), "rt_w1s_chk_cap", 8],
            [
                sym("let"),
                [
                    [sym("hw"), sym("i64"), [sym("val->i64"), sym("host_str")]],
                    [sym("pw"), sym("i64"), [sym("val->i64"), sym("port_val")]],
                    [sym("tw"), sym("i64"), [sym("val->i64"), sym("timeout_ms_val")]]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("hw"), 7], 2],
                    [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [None]]]
                ],
                [
                    sym("if"),
                    [sym("or"), [sym("!="), [sym("and"), sym("pw"), 7], 0], [sym("!="), [sym("and"), sym("tw"), 7], 0]],
                    [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [None]]]
                ],
                [
                    sym("let*"),
                    [
                        [sym("ho"), sym("i64"), [sym("-"), sym("hw"), 2]],
                        [sym("hlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ho")], 8]],
                        [sym("port"), sym("i64"), [sym("sar"), sym("pw"), 3]],
                        [sym("tmo_ms"), sym("i64"), [sym("sar"), sym("tw"), 3]]
                    ],
                    [
                        sym("if"),
                        [sym("or"), [sym("<"), sym("port"), 1], [sym(">"), sym("port"), 65535]],
                        [sym("ret"), [None]]
                    ],
                    [
                        sym("let"),
                        [[sym("ip"), sym("i64"), [sym("call"), "rt_w2p_parse_ipv4", [sym("+"), sym("ho"), 16], sym("hlen")]]],
                        [sym("if"), [sym("<"), sym("ip"), 0], [sym("ret"), [None]]],
                        [
                            sym("let"),
                            [[sym("fd"), sym("i64"), [sym("sys"), sym("socket"), 2, 526337, 0]]],
                            [sym("if"), [sym("<"), sym("fd"), 0], [sym("ret"), [None]]],
                            [
                                sym("let"),
                                [
                                    [sym("one_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8]]],
                                    [sym("sa_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 16]]],
                                    [sym("deadline"), sym("i64"), -1]
                                ],
                                [sym("store"), sym("i32"), [sym("i64->ptr"), sym("one_i")], 0, [sym("trunc"), sym("i32"), 1]],
                                [sym("sys-void"), sym("setsockopt"), sym("fd"), 6, 1, sym("one_i"), 4],
                                [sym("memset"), [sym("i64->ptr"), sym("sa_i")], 0, 16],
                                [sym("store"), sym("i16"), [sym("i64->ptr"), sym("sa_i")], 0, [sym("trunc"), sym("i16"), 2]],
                                [
                                    sym("store"),
                                    sym("i8"),
                                    [sym("i64->ptr"), sym("sa_i")],
                                    2,
                                    [sym("trunc"), sym("i8"), [sym("and"), [sym("shr"), sym("port"), 8], 255]]
                                ],
                                [
                                    sym("store"),
                                    sym("i8"),
                                    [sym("i64->ptr"), sym("sa_i")],
                                    3,
                                    [sym("trunc"), sym("i8"), [sym("and"), sym("port"), 255]]
                                ],
                                [sym("store"), sym("i32"), [sym("i64->ptr"), sym("sa_i")], 4, [sym("trunc"), sym("i32"), sym("ip")]],
                                [
                                    sym("if"),
                                    [sym(">"), sym("tmo_ms"), 0],
                                    [
                                        sym("let"),
                                        [[sym("now"), sym("i64"), [sym("call"), "rt_acr_now_ns"]]],
                                        [
                                            sym("if"),
                                            [sym("<"), sym("now"), 0],
                                            [sym("progn"), [sym("sys-void"), sym("close"), sym("fd")], [sym("ret"), [None]]]
                                        ],
                                        [
                                            sym("let"),
                                            [[sym("tc"), sym("i64"), [sym("if"), [sym(">"), sym("tmo_ms"), 86400000], 86400000, sym("tmo_ms")]]],
                                            [sym("set!"), sym("deadline"), [sym("+"), sym("now"), [sym("*"), sym("tc"), 1000000]]]
                                        ]
                                    ]
                                ],
                                [
                                    sym("let"),
                                    [[sym("rc"), sym("i64"), [sym("sys"), sym("connect"), sym("fd"), sym("sa_i"), 16]]],
                                    [sym("if"), [sym("=="), sym("rc"), 0], [sym("tailcall"), "rt_acr_tcp_fd_publish_stream", sym("fd")]],
                                    [
                                        sym("if"),
                                        [sym("or"), [sym("=="), sym("rc"), -115], [sym("=="), sym("rc"), -114], [sym("=="), sym("rc"), -4]],
                                        [
                                            sym("progn"),
                                            [
                                                sym("if"),
                                                [sym("=="), [sym("call"), "rt_acr_connect_wait", sym("fd"), sym("tmo_ms"), sym("deadline")], 0],
                                                [sym("progn"), [sym("sys-void"), sym("close"), sym("fd")], [sym("ret"), [None]]]
                                            ],
                                            [sym("tailcall"), "rt_acr_tcp_fd_publish_stream", sym("fd")]
                                        ]
                                    ],
                                    [sym("sys-void"), sym("close"), sym("fd")],
                                    [sym("ret"), [None]]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Emit the TCP read entry point with direct worker-pinned fast dispatch.
# local
def xa_acr_reactor_tcp_read_entry_routines():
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
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 122896]], 0]
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("cw"), 0],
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
                        [sym("=="), [sym("and"), [sym("or"), [sym("or"), sym("fw"), sym("mw")], sym("tw")], 7], 0],
                        [
                            sym("let"),
                            [
                                [sym("max_b"), sym("i64"), [sym("sar"), sym("mw"), 3]],
                                [sym("th"), sym("i64"), [sym("sar"), sym("fw"), 3]]
                            ],
                            [
                                sym("if"),
                                [
                                    sym("and"),
                                    [sym(">"), sym("max_b"), 0],
                                    [sym("<="), sym("max_b"), 65536],
                                    [sym(">="), sym("th"), 1048576],
                                    [sym("u<"), sym("th"), 1152921504606846976],
                                    [
                                        sym("=="),
                                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_uring_pbuf_on"]], 0],
                                        0
                                    ]
                                ],
                                [
                                    sym("let"),
                                    [
                                        [
                                            sym("pins"),
                                            sym("i64"),
                                            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tcp_fd_pins"]], 0]
                                        ],
                                        [
                                            sym("tbl_p"),
                                            sym("i64"),
                                            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tcp_fd_tbl"]], 0]
                                        ]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("and"), [sym("!="), sym("pins"), 0], [sym("!="), sym("tbl_p"), 0]],
                                        [
                                            sym("let"),
                                            [
                                                [
                                                    sym("st0"),
                                                    sym("i64"),
                                                    [
                                                        sym("load-acq"),
                                                        sym("i64"),
                                                        [sym("i64->ptr"), [sym("+"), sym("tbl_p"), [sym("shl"), [sym("and"), sym("th"), 1048575], 6]]],
                                                        8
                                                    ]
                                                ]
                                            ],
                                            [
                                                sym("if"),
                                                [
                                                    sym("and"),
                                                    [sym("!="), [sym("and"), sym("st0"), 4194304], 0],
                                                    [
                                                        sym("=="),
                                                        [sym("and"), [sym("shr"), sym("st0"), 54], 511],
                                                        [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cw")], 72], 1]
                                                    ]
                                                ],
                                                [
                                                    sym("progn"),
                                                    [
                                                        sym("if"),
                                                        [
                                                            sym("and"),
                                                            [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                                                            [sym("=="), [sym("and"), [sym("tc-load"), sym("caps-mask")], 8], 0]
                                                        ],
                                                        [sym("tailcall"), "rt_w2p_sb_cap_err_val"]
                                                    ],
                                                    [
                                                        sym("tailcall"),
                                                        "rt_acr_tcp_read_pinned",
                                                        sym("th"),
                                                        sym("max_b"),
                                                        [sym("sar"), sym("tw"), 3],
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
                    0
                ]
            ]
        ]
    ]

# Emit TCP write, sendfile entry and transfer liveness and deadline helpers.
# local
def xa_acr_reactor_tcp_write_routines():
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
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("data_str")], 2]], 8]
                    ],
                    [sym("deadline"), sym("i64"), -1],
                    [sym("off"), sym("i64"), sym("off0")],
                    [sym("ok"), sym("i64"), 1]
                ],
                [sym("if"), [sym("<"), sym("fd"), 0], [sym("ret"), [None]]],
                [
                    sym("if"),
                    [sym("=="), sym("off"), 0],
                    [
                        sym("let"),
                        [
                            [
                                sym("u"),
                                sym("val"),
                                [sym("call"), "rt_acr_upb_write", sym("th"), sym("fd"), sym("data_str"), sym("tmo_ms")]
                            ]
                        ],
                        [sym("if"), [sym("!="), [sym("val->i64"), sym("u")], -8], [sym("ret"), sym("u")]]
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
                                [sym("+"), [sym("+"), [sym("-"), [sym("val->i64"), sym("data_str")], 2], 16], sym("off")]
                            ],
                            [
                                sym("rc"),
                                sym("i64"),
                                [sym("sys"), sym("sendto"), sym("fd"), sym("p"), [sym("-"), sym("slen"), sym("off")], 16448, 0, 0]
                            ]
                        ],
                        [sym("if"), [sym("=="), sym("rc"), -4], [sym("continue")]],
                        [
                            sym("if"),
                            [sym("=="), sym("rc"), -11],
                            [
                                sym("let"),
                                [[sym("wdl"), sym("i64"), -1]],
                                [
                                    sym("if"),
                                    [sym("=="), sym("tmo_ms"), 0],
                                    [sym("progn"), [sym("set!"), sym("ok"), 0], [sym("break")]]
                                ],
                                [
                                    sym("if"),
                                    [sym(">"), sym("tmo_ms"), 0],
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
                                    [sym("and"), [sym(">"), sym("tmo_ms"), 0], [sym("<"), sym("wdl"), 0]],
                                    [sym("progn"), [sym("set!"), sym("ok"), 0], [sym("break")]]
                                ],
                                [
                                    sym("if"),
                                    [
                                        sym("<="),
                                        [sym("call"), "rt_acr_reactor_wait_fd_dl", sym("fd"), 4, sym("wdl"), [sym("+"), sym("th"), 1]],
                                        0
                                    ],
                                    [sym("progn"), [sym("set!"), sym("ok"), 0], [sym("break")]]
                                ],
                                [sym("continue")]
                            ]
                        ],
                        [sym("if"), [sym("<="), sym("rc"), 0], [sym("progn"), [sym("set!"), sym("ok"), 0], [sym("break")]]],
                        [sym("set!"), sym("off"), [sym("+"), sym("off"), sym("rc")]]
                    ]
                ],
                [sym("call-void"), "rt_acr_tcp_fd_put", sym("th")],
                [
                    sym("ret"),
                    [sym("if"), [sym("!="), sym("ok"), 0], [sym("fix-word"), [sym("shl"), sym("off"), 3]], [None]]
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
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tcp_fd_tbl"]], 0]
                    ]
                ],
                [sym("if"), [sym("=="), sym("tbl"), 0], [sym("ret"), [None]]],
                [
                    sym("let*"),
                    [
                        [sym("wid"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cw")], 72]],
                        [sym("ep"), sym("i64"), [sym("+"), sym("tbl"), [sym("shl"), [sym("and"), sym("th"), 1048575], 6]]],
                        [sym("ps"), sym("i64"), [sym("+"), sym("pins"), [sym("shl"), sym("wid"), 6]]]
                    ],
                    [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("ps")], 0, sym("th")],
                    [
                        sym("let"),
                        [[sym("st"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("ep")], 8]]],
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym("!="), [sym("and"), sym("st"), 2097151], 0],
                                [sym("=="), [sym("and"), sym("st"), 6291456], 4194304],
                                [sym("=="), [sym("and"), [sym("shr"), sym("st"), 54], 511], [sym("+"), sym("wid"), 1]],
                                [
                                    sym("=="),
                                    [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("ep")], 0],
                                    [sym("shr"), sym("th"), 20]
                                ],
                                [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("ep")], 40], 0]
                            ],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("slen"),
                                        sym("i64"),
                                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("data_str")], 2]], 8]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("=="), sym("slen"), 0],
                                    [
                                        sym("progn"),
                                        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("ps")], 0, 0],
                                        [sym("ret"), [sym("fix-word"), 0]]
                                    ]
                                ],
                                [
                                    sym("let"),
                                    [
                                        [sym("fd"), sym("i64"), [sym("-"), [sym("and"), sym("st"), 2097151], 1]],
                                        [sym("rc"), sym("i64"), -4]
                                    ],
                                    [
                                        sym("while"),
                                        [sym("=="), sym("rc"), -4],
                                        [
                                            sym("set!"),
                                            sym("rc"),
                                            [
                                                sym("sys"),
                                                sym("sendto"),
                                                sym("fd"),
                                                [sym("+"), [sym("-"), [sym("val->i64"), sym("data_str")], 2], 16],
                                                sym("slen"),
                                                16448,
                                                0,
                                                0
                                            ]
                                        ]
                                    ],
                                    [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("ps")], 0, 0],
                                    [
                                        sym("if"),
                                        [sym("=="), sym("rc"), sym("slen")],
                                        [sym("ret"), [sym("fix-word"), [sym("shl"), sym("rc"), 3]]]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("=="), sym("rc"), -11],
                                        [
                                            sym("if"),
                                            [sym("=="), sym("tmo_ms"), 0],
                                            [sym("ret"), [None]],
                                            [sym("tailcall"), "rt_acr_tcp_write_slow", sym("th"), sym("data_str"), sym("tmo_ms"), 0]
                                        ]
                                    ],
                                    [
                                        sym("if"),
                                        [sym(">"), sym("rc"), 0],
                                        [sym("tailcall"), "rt_acr_tcp_write_slow", sym("th"), sym("data_str"), sym("tmo_ms"), sym("rc")]
                                    ],
                                    [sym("ret"), [None]]
                                ]
                            ],
                            [
                                sym("progn"),
                                [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("ps")], 0, 0],
                                [sym("tailcall"), "rt_acr_tcp_write_slow", sym("th"), sym("data_str"), sym("tmo_ms"), 0]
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
                [sym("=="), sym("kind"), 0],
                [sym("call-void"), "rt_err_not_num"],
                [sym("call-void"), "rt_err_not_str"]
            ],
            [sym("ret"), [None]]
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
                    [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                    [sym("=="), [sym("and"), [sym("tc-load"), sym("caps-mask")], 8], 0]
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
                    [sym("or"), [sym("!="), [sym("and"), sym("fw"), 7], 0], [sym("!="), [sym("and"), sym("tw"), 7], 0]],
                    [sym("tailcall"), "rt_acr_tcp_write_err", 0]
                ],
                [
                    sym("if"),
                    [sym("=="), [sym("and"), sym("dw"), 7], 5],
                    [sym("tailcall"), "rt_acr_tcp_xfer", sym("fd_val"), sym("data_str"), sym("timeout_ms_val"), 0]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("dw"), 7], 2],
                    [sym("tailcall"), "rt_acr_tcp_write_err", 1]
                ],
                [
                    sym("let*"),
                    [
                        [sym("th"), sym("i64"), [sym("sar"), sym("fw"), 3]],
                        [sym("tmo_ms"), sym("i64"), [sym("sar"), sym("tw"), 3]],
                        [
                            sym("pins"),
                            sym("i64"),
                            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tcp_fd_pins"]], 0]
                        ],
                        [
                            sym("cw"),
                            sym("i64"),
                            [
                                sym("if"),
                                [sym("!="), sym("pins"), 0],
                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 122896]], 0],
                                0
                            ]
                        ],
                        [
                            sym("on"),
                            sym("i64"),
                            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_uring_pbuf_on"]], 0]
                        ],
                        [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("dw"), 2]], 8]]
                    ],
                    [
                        sym("if"),
                        [
                            sym("and"),
                            [sym("!="), sym("cw"), 0],
                            [sym(">="), sym("th"), 1048576],
                            [sym("u<"), sym("th"), 1152921504606846976],
                            [
                                sym("or"),
                                [sym("=="), sym("on"), 0],
                                [
                                    sym("and"),
                                    [sym("=="), [sym("and"), sym("on"), 65536], 0],
                                    [sym("<="), sym("slen"), 65536],
                                    [
                                        sym("or"),
                                        [sym("<"), sym("slen"), 16384],
                                        [
                                            sym("=="),
                                            [
                                                sym("and"),
                                                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_uring_p3_ok"]], 0],
                                                4
                                            ],
                                            0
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
                    [sym("tailcall"), "rt_acr_tcp_write_slow", sym("th"), sym("data_str"), sym("tmo_ms"), 0]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_tcp_sendfile",
            [[sym("fd_val"), sym("val")], [sym("spec"), sym("val")], [sym("timeout_ms_val"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("call-void"), "rt_w1s_chk_cap", 8],
            [sym("call-void"), "rt_w1s_chk_cap", 2],
            [
                sym("let"),
                [
                    [sym("fw"), sym("i64"), [sym("val->i64"), sym("fd_val")]],
                    [sym("sw"), sym("i64"), [sym("val->i64"), sym("spec")]],
                    [sym("tw"), sym("i64"), [sym("val->i64"), sym("timeout_ms_val")]]
                ],
                [
                    sym("if"),
                    [sym("or"), [sym("!="), [sym("and"), sym("fw"), 7], 0], [sym("!="), [sym("and"), sym("tw"), 7], 0]],
                    [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [None]]]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("sw"), 7], 5],
                    [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [None]]]
                ],
                [sym("tailcall"), "rt_acr_tcp_xfer", sym("fd_val"), sym("spec"), sym("timeout_ms_val"), 1]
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
                [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("act")], 192], 2],
                [sym("ret"), 0]
            ],
            [sym("if"), [sym("<"), sym("deadline"), 0], [sym("ret"), 1]],
            [
                sym("let"),
                [[sym("now"), sym("i64"), [sym("call"), "rt_acr_now_ns"]]],
                [
                    sym("ret"),
                    [sym("if"), [sym("or"), [sym("<"), sym("now"), 0], [sym(">="), sym("now"), sym("deadline")]], 0, 1]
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
            [sym("if"), [sym("<="), sym("tmo_ms"), 0], [sym("ret"), -1]],
            [
                sym("let"),
                [[sym("now"), sym("i64"), [sym("call"), "rt_acr_now_ns"]]],
                [sym("if"), [sym("<"), sym("now"), 0], [sym("ret"), 0]],
                [
                    sym("ret"),
                    [
                        sym("+"),
                        sym("now"),
                        [sym("*"), [sym("if"), [sym(">"), sym("tmo_ms"), 86400000], 86400000, sym("tmo_ms")], 1000000]
                    ]
                ]
            ]
        ]
    ]

# Emit the shared non-blocking transfer loop.
# local
def xa_acr_reactor_tcp_xfer_routines():
    return [[sym("routine"), "rt_acr_tcp_xfer", [
        [sym("fd_val"), sym("val")],
        [sym("spec"), sym("val")],
        [sym("timeout_ms_val"), sym("val")],
        [sym("allow_file"), sym("i64")]
    ], sym("->"), [sym("val")], [sym("let*"), [
        [sym("fw"), sym("i64"), [sym("val->i64"), sym("fd_val")]],
        [sym("sw"), sym("i64"), [sym("val->i64"), sym("spec")]],
        [sym("tw"), sym("i64"), [sym("val->i64"), sym("timeout_ms_val")]],
        [sym("so"), sym("i64"), [sym("-"), sym("sw"), 5]]
    ], [
        sym("if"),
        [
            sym("or"),
            [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("so")], 0], 248], 104],
            [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("so")], 8], 5]
        ],
        [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [None]]]
    ], [sym("let"), [
        [sym("e0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("so")], 16]],
        [sym("e1"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("so")], 24]],
        [sym("e2"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("so")], 32]],
        [sym("e3"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("so")], 40]],
        [sym("e4"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("so")], 48]]
    ], [
        sym("if"),
        [
            sym("or"),
            [sym("!="), [sym("and"), sym("e0"), 7], 0],
            [sym("!="), [sym("and"), sym("e1"), 7], 2],
            [sym("!="), [sym("and"), sym("e2"), 7], 0],
            [sym("!="), [sym("and"), sym("e3"), 7], 0],
            [sym("!="), [sym("and"), sym("e4"), 7], 2]
        ],
        [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [None]]]
    ], [sym("let"), [
        [sym("op"), sym("i64"), [sym("sar"), sym("e0"), 3]],
        [sym("th"), sym("i64"), [sym("sar"), sym("fw"), 3]],
        [sym("tmo_ms"), sym("i64"), [sym("sar"), sym("tw"), 3]],
        [sym("a"), sym("i64"), [sym("sar"), sym("e2"), 3]],
        [sym("b"), sym("i64"), [sym("sar"), sym("e3"), 3]]
    ], [
        sym("if"),
        [sym("!="), [sym("if"), [sym("=="), sym("op"), 1], 1, 0], sym("allow_file")],
        [sym("ret"), [None]]
    ], [
        sym("if"),
        [sym("=="), sym("op"), 3],
        [sym("ret"), [sym("fix-word"), [sym("shl"), [sym("call"), "rt_acr_uring_probe"], 3]]]
    ], [
        sym("if"),
        [sym("=="), sym("op"), 4],
        [sym("ret"), [sym("fix-word"), [sym("shl"), [sym("call"), "rt_acr_uring_shards"], 3]]]
    ], [
        sym("if"),
        [sym("=="), sym("op"), 5],
        [sym("ret"), [sym("fix-word"), [sym("shl"), [sym("call"), "rt_acr_upb_test_stat", sym("a")], 3]]]
    ], [
        sym("if"),
        [sym("=="), sym("op"), 6],
        [
            sym("let"),
            [[sym("fd"), sym("i64"), [sym("call"), "rt_acr_tcp_fd_get", sym("th")]]],
            [sym("if"), [sym("<"), sym("fd"), 0], [sym("ret"), [None]]],
            [
                sym("let"),
                [[sym("rc"), sym("i64"), [sym("sys"), sym("shutdown"), sym("fd"), 1]]],
                [sym("call-void"), "rt_acr_tcp_fd_put", sym("th")],
                [sym("ret"), [sym("if"), [sym("<"), sym("rc"), 0], [None], [sym("fix-word"), 0]]]
            ]
        ]
    ], [
        sym("if"),
        [sym("=="), sym("op"), 1],
        [
            sym("progn"),
            [sym("call-void"), "rt_w1s_chk_cap", 2],
            [
                sym("let*"),
                [
                    [
                        sym("po"),
                        sym("i64"),
                        [
                            sym("-"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("spec")], 5]], 24],
                            2
                        ]
                    ],
                    [sym("plen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("po")], 8]],
                    [sym("pstack"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 4096]]]
                ],
                [
                    sym("if"),
                    [sym("or"), [sym("<"), sym("a"), 0], [sym("<="), sym("plen"), 0], [sym(">="), sym("plen"), 4096]],
                    [sym("ret"), [sym("fix-word"), -8]]
                ],
                [
                    sym("let-mv"),
                    [[sym("cpath"), sym("i64")], [sym("_pcap"), sym("i64")]],
                    [sym("call"), "rt_acr_dio_detach_cstr", [sym("+"), sym("po"), 16], sym("plen"), sym("pstack")],
                    [sym("if"), [sym("=="), sym("cpath"), 0], [sym("ret"), [sym("fix-word"), -8]]],
                    [
                        sym("let*"),
                        [
                            [sym("deadline"), sym("i64"), [sym("call"), "rt_acr_xfer_deadline", sym("tmo_ms")]],
                            [sym("act"), sym("i64"), [sym("call"), "rt_acr_current_actor"]],
                            [sym("fd"), sym("i64"), [sym("call"), "rt_acr_tcp_fd_get", sym("th")]]
                        ],
                        [sym("if"), [sym("<"), sym("fd"), 0], [sym("ret"), [None]]],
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
                                                [sym("-"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("spec")], 5]], 48], 2]
                                            ],
                                            8
                                        ]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("<"), sym("ffd"), 0],
                                    [
                                        sym("progn"),
                                        [sym("call-void"), "rt_acr_tcp_fd_put", sym("th")],
                                        [sym("ret"), [sym("fix-word"), -8]]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym(">="), [sym("+"), sym("rem"), sym("xlen")], 1152921504606846976],
                                    [
                                        sym("progn"),
                                        [sym("sys-void"), sym("close"), sym("ffd")],
                                        [sym("call-void"), "rt_acr_tcp_fd_put", sym("th")],
                                        [sym("ret"), [sym("fix-word"), -8]]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("=="), [sym("call"), "rt_acr_xfer_live", sym("act"), sym("deadline")], 0],
                                    [
                                        sym("progn"),
                                        [sym("sys-void"), sym("close"), sym("ffd")],
                                        [sym("call-void"), "rt_acr_tcp_fd_put", sym("th")],
                                        [sym("ret"), [None]]
                                    ]
                                ],
                                [
                                    sym("let"),
                                    [[sym("off"), sym("i64"), 0], [sym("ok"), sym("i64"), 1]],
                                    [
                                        sym("while"),
                                        [sym("<"), sym("off"), sym("xlen")],
                                        [
                                            sym("if"),
                                            [sym("=="), [sym("call"), "rt_acr_xfer_live", sym("act"), sym("deadline")], 0],
                                            [sym("progn"), [sym("set!"), sym("ok"), 0], [sym("break")]]
                                        ],
                                        [
                                            sym("let*"),
                                            [
                                                [sym("xs"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("spec")], 5]], 48]],
                                                [sym("p"), sym("i64"), [sym("+"), [sym("+"), [sym("-"), sym("xs"), 2], 16], sym("off")]],
                                                [sym("left"), sym("i64"), [sym("-"), sym("xlen"), sym("off")]],
                                                [sym("chunk"), sym("i64"), [sym("if"), [sym(">"), sym("left"), 262144], 262144, sym("left")]],
                                                [sym("rc"), sym("i64"), [sym("sys"), sym("sendto"), sym("fd"), sym("p"), sym("chunk"), [sym("if"), [sym("or"), [sym(">"), sym("rem"), 0], [sym("<"), sym("chunk"), sym("left")]], 49216, 16448], 0, 0]]
                                            ],
                                            [sym("if"), [sym("=="), sym("rc"), -4], [sym("continue")]],
                                            [
                                                sym("if"),
                                                [sym("=="), sym("rc"), -11],
                                                [sym("progn"), [sym("if"), [sym("=="), sym("tmo_ms"), 0], [sym("progn"), [sym("set!"), sym("ok"), 0], [sym("break")]]], [sym("let-mv"), [[sym("wr"), sym("i64")], [sym("d2"), sym("i64")]], [sym("call"), "rt_acr_reactor_wait_op", sym("fd"), 4, sym("deadline"), sym("tmo_ms"), [sym("+"), sym("th"), 1], 0], [sym("set!"), sym("deadline"), sym("d2")], [sym("if"), [sym("<="), sym("wr"), 0], [sym("progn"), [sym("set!"), sym("ok"), 0], [sym("break")]]]], [sym("continue")]]
                                            ],
                                            [sym("if"), [sym("<="), sym("rc"), 0], [sym("progn"), [sym("set!"), sym("ok"), 0], [sym("break")]]],
                                            [sym("set!"), sym("off"), [sym("+"), sym("off"), sym("rc")]]
                                        ]
                                    ],
                                    [
                                        sym("let"),
                                        [[sym("stp"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 16]]]],
                                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("stp")], 0, sym("a")],
                                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("stp")], 8, sym("deadline")],
                                        [
                                            sym("let"),
                                            [[sym("sent"), sym("i64"), [sym("if"), [sym("!="), sym("ok"), 0], [sym("call"), "rt_acr_tcp_sendfile_impl", sym("th"), sym("fd"), sym("ffd"), sym("rem"), sym("tmo_ms"), sym("stp")], -1]]],
                                            [sym("sys-void"), sym("close"), sym("ffd")],
                                            [sym("call-void"), "rt_acr_tcp_fd_put", sym("th")],
                                            [
                                                sym("ret"),
                                                [sym("if"), [sym("<"), sym("sent"), 0], [None], [sym("fix-word"), [sym("shl"), [sym("+"), sym("off"), sym("sent")], 3]]]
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
    ], [
        sym("if"),
        [sym("=="), sym("op"), 2],
        [
            sym("let"),
            [[sym("fd"), sym("i64"), [sym("call"), "rt_acr_tcp_fd_get", sym("th")]]],
            [sym("if"), [sym("<"), sym("fd"), 0], [sym("ret"), [None]]],
            [
                sym("let"),
                [
                    [
                        sym("sfd"),
                        sym("i64"),
                        [sym("if"), [sym("=="), sym("a"), sym("th")], -1, [sym("call"), "rt_acr_tcp_fd_get", sym("a")]]
                    ]
                ],
                [
                    sym("if"),
                    [sym("<"), sym("sfd"), 0],
                    [sym("progn"), [sym("call-void"), "rt_acr_tcp_fd_put", sym("th")], [sym("ret"), [None]]]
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
                        [sym("if"), [sym("<"), sym("tot"), 0], [None], [sym("fix-word"), [sym("shl"), sym("tot"), 3]]]
                    ]
                ]
            ]
        ]
    ], [sym("ret"), [None]]]]]]]

# Emit sendfile file opening and transfer, the ring probe and TCP close.
# local
def xa_acr_reactor_tcp_sendfile_routines():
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
                    [sym("nofollow"), sym("i64"), [sym("if"), [sym("=="), [sym("arch-id")], 0], 131072, 32768]],
                    [
                        sym("oflags"),
                        sym("i64"),
                        [
                            sym("or"),
                            526336,
                            [sym("if"), [sym("=="), [sym("tc-load"), sym("sandbox")], 2], sym("nofollow"), 0]
                        ]
                    ],
                    [sym("ffd"), sym("i64"), [sym("sys"), sym("openat"), -100, sym("cpath"), sym("oflags"), 0]]
                ],
                [sym("if"), [sym("<"), sym("ffd"), 0], [sym("ret"), -1, 0]],
                [
                    sym("let*"),
                    [
                        [sym("st_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 48]]],
                        [sym("src"), sym("i64"), [sym("call"), "rt_acr_dio_stat_fd", sym("ffd"), sym("st_i")]],
                        [
                            sym("mode"),
                            sym("i64"),
                            [
                                sym("if"),
                                [sym("<"), sym("src"), 0],
                                0,
                                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st_i")], 0]
                            ]
                        ],
                        [
                            sym("fsize"),
                            sym("i64"),
                            [
                                sym("if"),
                                [sym("<"), sym("src"), 0],
                                0,
                                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st_i")], 8]
                            ]
                        ]
                    ],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("<"), sym("src"), 0],
                            [sym("!="), [sym("and"), sym("mode"), 61440], 32768],
                            [sym("<"), sym("fsize"), 0],
                            [sym(">="), sym("fsize"), 1152921504606846976],
                            [sym(">"), sym("off"), sym("fsize")],
                            [
                                sym("and"),
                                [sym(">="), sym("cnt"), 0],
                                [sym(">"), sym("cnt"), [sym("-"), sym("fsize"), sym("off")]]
                            ]
                        ],
                        [sym("progn"), [sym("sys-void"), sym("close"), sym("ffd")], [sym("ret"), -1, 0]]
                    ],
                    [
                        sym("ret"),
                        sym("ffd"),
                        [sym("if"), [sym("<"), sym("cnt"), 0], [sym("-"), sym("fsize"), sym("off")], sym("cnt")]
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
                    [sym("tot"), sym("i64"), 0],
                    [sym("deadline"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("stp")], 8]],
                    [sym("ok"), sym("i64"), 1]
                ],
                [
                    sym("while"),
                    [sym(">"), sym("rem"), 0],
                    [
                        sym("if"),
                        [sym("=="), [sym("call"), "rt_acr_xfer_live", sym("act"), sym("deadline")], 0],
                        [sym("progn"), [sym("set!"), sym("ok"), 0], [sym("break")]]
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
                                    [sym("if"), [sym(">"), sym("rem"), 1048576], 1048576, sym("rem")]
                                ]
                            ]
                        ],
                        [sym("if"), [sym("=="), sym("rc"), -4], [sym("continue")]],
                        [
                            sym("if"),
                            [sym("=="), sym("rc"), -11],
                            [
                                sym("progn"),
                                [
                                    sym("if"),
                                    [sym("=="), sym("tmo_ms"), 0],
                                    [sym("progn"), [sym("set!"), sym("ok"), 0], [sym("break")]]
                                ],
                                [
                                    sym("let-mv"),
                                    [[sym("wr"), sym("i64")], [sym("d2"), sym("i64")]],
                                    [
                                        sym("call"),
                                        "rt_acr_reactor_wait_op",
                                        sym("fd"),
                                        4,
                                        sym("deadline"),
                                        sym("tmo_ms"),
                                        [sym("+"), sym("th"), 1],
                                        0
                                    ],
                                    [sym("set!"), sym("deadline"), sym("d2")],
                                    [sym("if"), [sym("<="), sym("wr"), 0], [sym("progn"), [sym("set!"), sym("ok"), 0], [sym("break")]]]
                                ],
                                [sym("continue")]
                            ]
                        ],
                        [sym("if"), [sym("=="), sym("rc"), 0], [sym("break")]],
                        [sym("if"), [sym("<"), sym("rc"), 0], [sym("progn"), [sym("set!"), sym("ok"), 0], [sym("break")]]],
                        [sym("set!"), sym("tot"), [sym("+"), sym("tot"), sym("rc")]],
                        [sym("set!"), sym("rem"), [sym("-"), sym("rem"), sym("rc")]]
                    ]
                ],
                [
                    sym("if"),
                    [
                        sym("and"),
                        [sym("!="), sym("ok"), 0],
                        [sym("=="), [sym("call"), "rt_acr_xfer_live", sym("act"), sym("deadline")], 0]
                    ],
                    [sym("set!"), sym("ok"), 0]
                ],
                [sym("ret"), [sym("if"), [sym("!="), sym("ok"), 0], sym("tot"), -1]]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_uring_probe",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [sym("android"), [sym("ret"), -38]],
                [
                    sym("portable"),
                    [
                        sym("let"),
                        [[sym("params"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 128]]], [sym("i"), sym("i64"), 0]],
                        [
                            sym("while"),
                            [sym("<"), sym("i"), 128],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("params"), sym("i")]], 0, 0],
                            [sym("set!"), sym("i"), [sym("+"), sym("i"), 8]]
                        ],
                        [
                            sym("let"),
                            [[sym("rfd"), sym("i64"), [sym("call"), "rt_acr_sys_io_uring_setup", 4, sym("params")]]],
                            [sym("if"), [sym("<"), sym("rfd"), 0], [sym("ret"), sym("rfd")]],
                            [sym("sys-void"), sym("close"), sym("rfd")],
                            [
                                sym("ret"),
                                [
                                    sym("or"),
                                    1,
                                    [
                                        sym("if"),
                                        [
                                            sym("=="),
                                            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_inited"]], 0],
                                            0
                                        ],
                                        0,
                                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_uring_p3_ok"]], 0]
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
            [sym("call-void"), "rt_w1s_chk_cap", 8],
            [
                sym("let"),
                [[sym("fw"), sym("i64"), [sym("val->i64"), sym("fd_val")]]],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("fw"), 7], 0],
                    [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [None]]]
                ],
                [
                    sym("let*"),
                    [
                        [sym("th"), sym("i64"), [sym("sar"), sym("fw"), 3]],
                        [sym("fd"), sym("i64"), [sym("call"), "rt_acr_tcp_fd_take", sym("th")]]
                    ],
                    [sym("if"), [sym("<"), sym("fd"), 0], [sym("ret"), [None]]],
                    [sym("call-void"), "rt_acr_reactor_cancel_key_fd", [sym("+"), sym("th"), 1], sym("fd")],
                    [
                        sym("if"),
                        [sym("!="), [sym("call"), "rt_acr_upb_accept_close", sym("th"), sym("fd")], 0],
                        [sym("ret"), [sym("true")]]
                    ],
                    [sym("sys-void"), sym("shutdown"), sym("fd"), 2],
                    [sym("call-void"), "rt_acr_tcp_fd_put", sym("th")],
                    [sym("ret"), [sym("true")]]
                ]
            ]
        ]
    ]

# Return Alien-S v2 routines for the owned TCP handle table and all 6 non-blocking IPv4 TCP primitives.
def xa_acr_reactor_tcp_routines():
    return xa_acr_reactor_concat(
        [
            xa_acr_reactor_tcp_table_routines(),
            xa_acr_reactor_tcp_pin_routines(),
            xa_acr_reactor_tcp_ref_routines(),
            xa_acr_reactor_tcp_put_routines(),
            xa_acr_reactor_tcp_owner_routines(),
            xa_acr_reactor_tcp_listen_routines(),
            xa_acr_reactor_tcp_accept_routines(),
            xa_acr_reactor_tcp_read_entry_routines(),
            xa_acr_reactor_tcp_write_routines(),
            xa_acr_reactor_tcp_xfer_routines(),
            xa_acr_reactor_tcp_sendfile_routines()
        ]
    )

# Emit the IPv6 literal parser.
# local
def xa_acr_reactor_v6_parse_routines():
    return [[sym("routine"), "rt_acr_parse_ipv6", [[sym("s_ptr"), sym("i64")], [sym("slen"), sym("i64")], [sym("out16"), sym("i64")]], sym("->"), [sym("i64")], [sym("attrs"), sym("noguard")], [
        sym("if"),
        [sym("=="), sym("slen"), 9],
        [
            sym("let"),
            [
                [sym("lc"), sym("i64"), [sym("val->i64"), [sym("data"), "acr_d_reactor_localhost"]]],
                [sym("eq_p"), sym("i64"), 1],
                [sym("k"), sym("i64"), 0]
            ],
            [
                sym("while"),
                [sym("<"), sym("k"), 9],
                [
                    sym("if"),
                    [
                        sym("!="),
                        [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("s_ptr")], sym("k")]],
                        [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("lc")], sym("k")]]
                    ],
                    [sym("progn"), [sym("set!"), sym("eq_p"), 0], [sym("break")]]
                ],
                [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]
            ],
            [
                sym("if"),
                [sym("!="), sym("eq_p"), 0],
                [
                    sym("progn"),
                    [sym("memset"), [sym("i64->ptr"), sym("out16")], 0, 16],
                    [sym("store"), sym("i8"), [sym("i64->ptr"), sym("out16")], 15, [sym("trunc"), sym("i8"), 1]],
                    [sym("ret"), 1]
                ]
            ]
        ]
    ], [sym("if"), [sym("or"), [sym("<"), sym("slen"), 2], [sym(">"), sym("slen"), 45]], [sym("ret"), 0]], [
        sym("let"),
        [
            [sym("groups"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 16]]],
            [sym("ng"), sym("i64"), 0],
            [sym("dc_idx"), sym("i64"), -1],
            [sym("pos"), sym("i64"), 0]
        ],
        [sym("memset"), [sym("i64->ptr"), sym("groups")], 0, 16],
        [
            sym("if"),
            [
                sym("=="),
                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("s_ptr")], 0]],
                58
            ],
            [
                sym("progn"),
                [
                    sym("if"),
                    [
                        sym("!="),
                        [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("s_ptr")], 1]],
                        58
                    ],
                    [sym("ret"), 0]
                ],
                [sym("set!"), sym("dc_idx"), 0],
                [sym("set!"), sym("pos"), 2]
            ]
        ],
        [
            sym("while"),
            [sym("<"), sym("pos"), sym("slen")],
            [sym("if"), [sym(">="), sym("ng"), 8], [sym("ret"), 0]],
            [
                sym("let"),
                [[sym("gstart"), sym("i64"), sym("pos")], [sym("gval"), sym("i64"), 0], [sym("nd"), sym("i64"), 0]],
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
                            [sym("d"), sym("i64"), -1]
                        ],
                        [
                            sym("if"),
                            [sym("and"), [sym(">="), sym("c"), 48], [sym("<="), sym("c"), 57]],
                            [sym("set!"), sym("d"), [sym("-"), sym("c"), 48]],
                            [
                                sym("if"),
                                [sym("and"), [sym(">="), sym("c"), 97], [sym("<="), sym("c"), 102]],
                                [sym("set!"), sym("d"), [sym("-"), sym("c"), 87]],
                                [
                                    sym("if"),
                                    [sym("and"), [sym(">="), sym("c"), 65], [sym("<="), sym("c"), 70]],
                                    [sym("set!"), sym("d"), [sym("-"), sym("c"), 55]]
                                ]
                            ]
                        ],
                        [sym("if"), [sym("<"), sym("d"), 0], [sym("break")]],
                        [sym("set!"), sym("gval"), [sym("or"), [sym("shl"), sym("gval"), 4], sym("d")]],
                        [sym("set!"), sym("nd"), [sym("+"), sym("nd"), 1]],
                        [sym("if"), [sym(">"), sym("nd"), 4], [sym("ret"), 0]],
                        [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 1]]
                    ]
                ],
                [sym("if"), [sym("=="), sym("nd"), 0], [sym("ret"), 0]],
                [
                    sym("if"),
                    [
                        sym("and"),
                        [sym("<"), sym("pos"), sym("slen")],
                        [
                            sym("=="),
                            [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("s_ptr")], sym("pos")]],
                            46
                        ]
                    ],
                    [
                        sym("progn"),
                        [
                            sym("if"),
                            [
                                sym("or"),
                                [sym("and"), [sym("=="), sym("ng"), 0], [sym("<"), sym("dc_idx"), 0]],
                                [sym(">"), sym("ng"), 6]
                            ],
                            [sym("ret"), 0]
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
                            [sym("if"), [sym("<"), sym("ip4"), 0], [sym("ret"), 0]],
                            [
                                sym("store"),
                                sym("i8"),
                                [sym("i64->ptr"), sym("groups")],
                                [sym("*"), sym("ng"), 2],
                                [sym("trunc"), sym("i8"), [sym("and"), sym("ip4"), 255]]
                            ],
                            [
                                sym("store"),
                                sym("i8"),
                                [sym("i64->ptr"), sym("groups")],
                                [sym("+"), [sym("*"), sym("ng"), 2], 1],
                                [sym("trunc"), sym("i8"), [sym("and"), [sym("shr"), sym("ip4"), 8], 255]]
                            ],
                            [
                                sym("store"),
                                sym("i8"),
                                [sym("i64->ptr"), sym("groups")],
                                [sym("+"), [sym("*"), sym("ng"), 2], 2],
                                [sym("trunc"), sym("i8"), [sym("and"), [sym("shr"), sym("ip4"), 16], 255]]
                            ],
                            [
                                sym("store"),
                                sym("i8"),
                                [sym("i64->ptr"), sym("groups")],
                                [sym("+"), [sym("*"), sym("ng"), 2], 3],
                                [sym("trunc"), sym("i8"), [sym("and"), [sym("shr"), sym("ip4"), 24], 255]]
                            ],
                            [sym("set!"), sym("ng"), [sym("+"), sym("ng"), 2]],
                            [sym("set!"), sym("pos"), sym("slen")],
                            [sym("break")]
                        ]
                    ]
                ],
                [
                    sym("store"),
                    sym("i8"),
                    [sym("i64->ptr"), sym("groups")],
                    [sym("*"), sym("ng"), 2],
                    [sym("trunc"), sym("i8"), [sym("and"), [sym("shr"), sym("gval"), 8], 255]]
                ],
                [
                    sym("store"),
                    sym("i8"),
                    [sym("i64->ptr"), sym("groups")],
                    [sym("+"), [sym("*"), sym("ng"), 2], 1],
                    [sym("trunc"), sym("i8"), [sym("and"), sym("gval"), 255]]
                ],
                [sym("set!"), sym("ng"), [sym("+"), sym("ng"), 1]],
                [sym("if"), [sym("=="), sym("pos"), sym("slen")], [sym("break")]],
                [
                    sym("if"),
                    [
                        sym("!="),
                        [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("s_ptr")], sym("pos")]],
                        58
                    ],
                    [sym("ret"), 0]
                ],
                [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 1]],
                [sym("if"), [sym("=="), sym("pos"), sym("slen")], [sym("ret"), 0]],
                [
                    sym("if"),
                    [
                        sym("=="),
                        [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("s_ptr")], sym("pos")]],
                        58
                    ],
                    [
                        sym("progn"),
                        [sym("if"), [sym(">="), sym("dc_idx"), 0], [sym("ret"), 0]],
                        [sym("set!"), sym("dc_idx"), sym("ng")],
                        [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 1]],
                        [sym("if"), [sym("=="), sym("pos"), sym("slen")], [sym("break")]]
                    ]
                ]
            ]
        ],
        [sym("memset"), [sym("i64->ptr"), sym("out16")], 0, 16],
        [
            sym("if"),
            [sym("<"), sym("dc_idx"), 0],
            [
                sym("progn"),
                [sym("if"), [sym("!="), sym("ng"), 8], [sym("ret"), 0]],
                [
                    sym("let"),
                    [[sym("i"), sym("i64"), 0]],
                    [
                        sym("while"),
                        [sym("<"), sym("i"), 16],
                        [
                            sym("store"),
                            sym("i8"),
                            [sym("i64->ptr"), sym("out16")],
                            sym("i"),
                            [sym("load"), sym("i8"), [sym("i64->ptr"), sym("groups")], sym("i")]
                        ],
                        [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                    ]
                ],
                [sym("ret"), 1]
            ],
            [
                sym("progn"),
                [sym("if"), [sym(">="), sym("ng"), 8], [sym("ret"), 0]],
                [
                    sym("let"),
                    [
                        [sym("head_b"), sym("i64"), [sym("*"), sym("dc_idx"), 2]],
                        [sym("zero_b"), sym("i64"), [sym("*"), [sym("-"), 8, sym("ng")], 2]],
                        [sym("tail_b"), sym("i64"), [sym("*"), [sym("-"), sym("ng"), sym("dc_idx")], 2]],
                        [sym("i"), sym("i64"), 0]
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
                        [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                    ],
                    [sym("set!"), sym("i"), 0],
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
                        [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                    ],
                    [sym("ret"), 1]
                ]
            ]
        ]
    ]]]

# Emit IPv4/IPv6 address formatting and IPv6 TCP listen.
# local
def xa_acr_reactor_v6_fmt_routines():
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
                    [sym("buf"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 24]]],
                    [sym("pos"), sym("i64"), 0],
                    [sym("oct"), sym("i64"), 0]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("oct"), 4],
                    [
                        sym("if"),
                        [sym(">"), sym("oct"), 0],
                        [
                            sym("progn"),
                            [sym("store"), sym("i8"), [sym("i64->ptr"), sym("buf")], sym("pos"), [sym("trunc"), sym("i8"), 46]],
                            [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 1]]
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
                            [sym(">="), sym("v"), 100],
                            [
                                sym("let*"),
                                [
                                    [sym("d0"), sym("i64"), [sym("sdiv"), sym("v"), 100]],
                                    [sym("r0"), sym("i64"), [sym("-"), sym("v"), [sym("*"), sym("d0"), 100]]],
                                    [sym("d1"), sym("i64"), [sym("sdiv"), sym("r0"), 10]],
                                    [sym("d2"), sym("i64"), [sym("-"), sym("r0"), [sym("*"), sym("d1"), 10]]]
                                ],
                                [
                                    sym("store"),
                                    sym("i8"),
                                    [sym("i64->ptr"), sym("buf")],
                                    sym("pos"),
                                    [sym("trunc"), sym("i8"), [sym("+"), 48, sym("d0")]]
                                ],
                                [
                                    sym("store"),
                                    sym("i8"),
                                    [sym("i64->ptr"), sym("buf")],
                                    [sym("+"), sym("pos"), 1],
                                    [sym("trunc"), sym("i8"), [sym("+"), 48, sym("d1")]]
                                ],
                                [
                                    sym("store"),
                                    sym("i8"),
                                    [sym("i64->ptr"), sym("buf")],
                                    [sym("+"), sym("pos"), 2],
                                    [sym("trunc"), sym("i8"), [sym("+"), 48, sym("d2")]]
                                ],
                                [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 3]]
                            ],
                            [
                                sym("if"),
                                [sym(">="), sym("v"), 10],
                                [
                                    sym("let*"),
                                    [
                                        [sym("d1"), sym("i64"), [sym("sdiv"), sym("v"), 10]],
                                        [sym("d2"), sym("i64"), [sym("-"), sym("v"), [sym("*"), sym("d1"), 10]]]
                                    ],
                                    [
                                        sym("store"),
                                        sym("i8"),
                                        [sym("i64->ptr"), sym("buf")],
                                        sym("pos"),
                                        [sym("trunc"), sym("i8"), [sym("+"), 48, sym("d1")]]
                                    ],
                                    [
                                        sym("store"),
                                        sym("i8"),
                                        [sym("i64->ptr"), sym("buf")],
                                        [sym("+"), sym("pos"), 1],
                                        [sym("trunc"), sym("i8"), [sym("+"), 48, sym("d2")]]
                                    ],
                                    [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 2]]
                                ],
                                [
                                    sym("progn"),
                                    [
                                        sym("store"),
                                        sym("i8"),
                                        [sym("i64->ptr"), sym("buf")],
                                        sym("pos"),
                                        [sym("trunc"), sym("i8"), [sym("+"), 48, sym("v")]]
                                    ],
                                    [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 1]]
                                ]
                            ]
                        ]
                    ],
                    [sym("set!"), sym("oct"), [sym("+"), sym("oct"), 1]]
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
                    [sym("ws"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 64]]],
                    [sym("buf"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 48]]],
                    [sym("i"), sym("i64"), 0],
                    [sym("best_pos"), sym("i64"), -1],
                    [sym("best_len"), sym("i64"), 0],
                    [sym("cur_pos"), sym("i64"), -1],
                    [sym("cur_len"), sym("i64"), 0]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("i"), 8],
                    [
                        sym("let*"),
                        [
                            [
                                sym("hi"),
                                sym("i64"),
                                [
                                    sym("zext"),
                                    sym("i64"),
                                    [sym("load"), sym("i8"), [sym("i64->ptr"), sym("addr16")], [sym("*"), sym("i"), 2]]
                                ]
                            ],
                            [
                                sym("lo"),
                                sym("i64"),
                                [
                                    sym("zext"),
                                    sym("i64"),
                                    [sym("load"), sym("i8"), [sym("i64->ptr"), sym("addr16")], [sym("+"), [sym("*"), sym("i"), 2], 1]]
                                ]
                            ],
                            [sym("w"), sym("i64"), [sym("or"), [sym("shl"), sym("hi"), 8], sym("lo")]]
                        ],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ws")], [sym("*"), sym("i"), 8], sym("w")],
                        [
                            sym("if"),
                            [sym("=="), sym("w"), 0],
                            [
                                sym("progn"),
                                [sym("if"), [sym("<"), sym("cur_pos"), 0], [sym("set!"), sym("cur_pos"), sym("i")]],
                                [sym("set!"), sym("cur_len"), [sym("+"), sym("cur_len"), 1]],
                                [
                                    sym("if"),
                                    [sym("and"), [sym(">="), sym("cur_len"), 2], [sym(">"), sym("cur_len"), sym("best_len")]],
                                    [
                                        sym("progn"),
                                        [sym("set!"), sym("best_pos"), sym("cur_pos")],
                                        [sym("set!"), sym("best_len"), sym("cur_len")]
                                    ]
                                ]
                            ],
                            [sym("progn"), [sym("set!"), sym("cur_pos"), -1], [sym("set!"), sym("cur_len"), 0]]
                        ]
                    ],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                ],
                [
                    sym("let"),
                    [[sym("pos"), sym("i64"), 0]],
                    [sym("set!"), sym("i"), 0],
                    [
                        sym("while"),
                        [sym("<"), sym("i"), 8],
                        [
                            sym("if"),
                            [sym("and"), [sym(">="), sym("best_len"), 2], [sym("=="), sym("i"), sym("best_pos")]],
                            [
                                sym("progn"),
                                [sym("store"), sym("i8"), [sym("i64->ptr"), sym("buf")], sym("pos"), [sym("trunc"), sym("i8"), 58]],
                                [
                                    sym("store"),
                                    sym("i8"),
                                    [sym("i64->ptr"), sym("buf")],
                                    [sym("+"), sym("pos"), 1],
                                    [sym("trunc"), sym("i8"), 58]
                                ],
                                [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 2]],
                                [sym("set!"), sym("i"), [sym("+"), sym("i"), sym("best_len")]],
                                [sym("continue")]
                            ]
                        ],
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym(">"), sym("i"), 0],
                                [
                                    sym("not"),
                                    [
                                        sym("and"),
                                        [sym(">="), sym("best_len"), 2],
                                        [sym("=="), sym("i"), [sym("+"), sym("best_pos"), sym("best_len")]]
                                    ]
                                ]
                            ],
                            [
                                sym("progn"),
                                [sym("store"), sym("i8"), [sym("i64->ptr"), sym("buf")], sym("pos"), [sym("trunc"), sym("i8"), 58]],
                                [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 1]]
                            ]
                        ],
                        [
                            sym("let"),
                            [
                                [
                                    sym("w"),
                                    sym("i64"),
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ws")], [sym("*"), sym("i"), 8]]
                                ],
                                [sym("started"), sym("i64"), 0],
                                [sym("sh"), sym("i64"), 12]
                            ],
                            [
                                sym("while"),
                                [sym(">="), sym("sh"), 0],
                                [
                                    sym("let"),
                                    [[sym("nib"), sym("i64"), [sym("and"), [sym("shr"), sym("w"), sym("sh")], 15]]],
                                    [
                                        sym("if"),
                                        [sym("or"), [sym("!="), sym("nib"), 0], [sym("!="), sym("started"), 0], [sym("=="), sym("sh"), 0]],
                                        [
                                            sym("let"),
                                            [
                                                [
                                                    sym("ch"),
                                                    sym("i64"),
                                                    [sym("if"), [sym("<"), sym("nib"), 10], [sym("+"), 48, sym("nib")], [sym("+"), 87, sym("nib")]]
                                                ]
                                            ],
                                            [
                                                sym("store"),
                                                sym("i8"),
                                                [sym("i64->ptr"), sym("buf")],
                                                sym("pos"),
                                                [sym("trunc"), sym("i8"), sym("ch")]
                                            ],
                                            [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 1]],
                                            [sym("set!"), sym("started"), 1]
                                        ]
                                    ]
                                ],
                                [sym("set!"), sym("sh"), [sym("-"), sym("sh"), 4]]
                            ]
                        ],
                        [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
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
            [sym("call-void"), "rt_w1s_chk_cap", 8],
            [
                sym("let"),
                [[sym("pw"), sym("i64"), [sym("val->i64"), sym("port_val")]]],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("pw"), 7], 0],
                    [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [None]]]
                ],
                [
                    sym("let*"),
                    [
                        [sym("raw_p"), sym("i64"), [sym("sar"), sym("pw"), 3]],
                        [sym("loopback"), sym("i64"), [sym("if"), [sym("<"), sym("raw_p"), 0], 0, 1]],
                        [
                            sym("port"),
                            sym("i64"),
                            [sym("if"), [sym("<"), sym("raw_p"), 0], [sym("-"), 0, sym("raw_p")], sym("raw_p")]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("or"), [sym("<"), sym("port"), 0], [sym(">"), sym("port"), 65535]],
                        [sym("ret"), [None]]
                    ],
                    [
                        sym("let"),
                        [[sym("lfd"), sym("i64"), [sym("sys"), sym("socket"), 10, 526337, 0]]],
                        [sym("if"), [sym("<"), sym("lfd"), 0], [sym("ret"), [None]]],
                        [
                            sym("let"),
                            [
                                [sym("one_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8]]],
                                [sym("sa_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 32]]]
                            ],
                            [sym("store"), sym("i32"), [sym("i64->ptr"), sym("one_i")], 0, [sym("trunc"), sym("i32"), 1]],
                            [sym("sys-void"), sym("setsockopt"), sym("lfd"), 1, 2, sym("one_i"), 4],
                            [sym("memset"), [sym("i64->ptr"), sym("sa_i")], 0, 28],
                            [sym("store"), sym("i16"), [sym("i64->ptr"), sym("sa_i")], 0, [sym("trunc"), sym("i16"), 10]],
                            [
                                sym("store"),
                                sym("i8"),
                                [sym("i64->ptr"), sym("sa_i")],
                                2,
                                [sym("trunc"), sym("i8"), [sym("and"), [sym("shr"), sym("port"), 8], 255]]
                            ],
                            [
                                sym("store"),
                                sym("i8"),
                                [sym("i64->ptr"), sym("sa_i")],
                                3,
                                [sym("trunc"), sym("i8"), [sym("and"), sym("port"), 255]]
                            ],
                            [
                                sym("if"),
                                [sym("!="), sym("loopback"), 0],
                                [sym("store"), sym("i8"), [sym("i64->ptr"), sym("sa_i")], 23, [sym("trunc"), sym("i8"), 1]]
                            ],
                            [
                                sym("if"),
                                [sym("<"), [sym("sys"), sym("bind"), sym("lfd"), sym("sa_i"), 28], 0],
                                [sym("progn"), [sym("sys-void"), sym("close"), sym("lfd")], [sym("ret"), [None]]]
                            ],
                            [
                                sym("if"),
                                [sym("<"), [sym("sys"), sym("listen"), sym("lfd"), 4096], 0],
                                [sym("progn"), [sym("sys-void"), sym("close"), sym("lfd")], [sym("ret"), [None]]]
                            ],
                            [sym("tailcall"), "rt_acr_tcp_listen_publish", sym("lfd"), 28]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Emit IPv6 TCP connect and UDP bind.
# local
def xa_acr_reactor_v6_udp_bind_routines():
    return [[
        sym("routine"),
        "rt_acr_tcp6_connect",
        [[sym("host_str"), sym("val")], [sym("port_val"), sym("val")], [sym("timeout_ms_val"), sym("val")]],
        sym("->"),
        [sym("val")],
        [sym("call-void"), "rt_w1s_chk_cap", 8],
        [
            sym("let"),
            [
                [sym("hw"), sym("i64"), [sym("val->i64"), sym("host_str")]],
                [sym("pw"), sym("i64"), [sym("val->i64"), sym("port_val")]],
                [sym("tw"), sym("i64"), [sym("val->i64"), sym("timeout_ms_val")]]
            ],
            [
                sym("if"),
                [sym("!="), [sym("and"), sym("hw"), 7], 2],
                [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [None]]]
            ],
            [
                sym("if"),
                [sym("or"), [sym("!="), [sym("and"), sym("pw"), 7], 0], [sym("!="), [sym("and"), sym("tw"), 7], 0]],
                [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [None]]]
            ],
            [
                sym("let*"),
                [
                    [sym("ho"), sym("i64"), [sym("-"), sym("hw"), 2]],
                    [sym("hlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ho")], 8]],
                    [sym("port"), sym("i64"), [sym("sar"), sym("pw"), 3]],
                    [sym("tmo_ms"), sym("i64"), [sym("sar"), sym("tw"), 3]]
                ],
                [
                    sym("if"),
                    [sym("or"), [sym("<"), sym("port"), 1], [sym(">"), sym("port"), 65535]],
                    [sym("ret"), [None]]
                ],
                [
                    sym("let"),
                    [[sym("sa_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 32]]]],
                    [sym("memset"), [sym("i64->ptr"), sym("sa_i")], 0, 28],
                    [
                        sym("if"),
                        [
                            sym("=="),
                            [
                                sym("call"),
                                "rt_acr_parse_ipv6",
                                [sym("+"), sym("ho"), 16],
                                sym("hlen"),
                                [sym("+"), sym("sa_i"), 8]
                            ],
                            0
                        ],
                        [sym("ret"), [None]]
                    ],
                    [
                        sym("let"),
                        [[sym("fd"), sym("i64"), [sym("sys"), sym("socket"), 10, 526337, 0]]],
                        [sym("if"), [sym("<"), sym("fd"), 0], [sym("ret"), [None]]],
                        [
                            sym("let"),
                            [
                                [sym("one_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8]]],
                                [sym("deadline"), sym("i64"), -1]
                            ],
                            [sym("store"), sym("i32"), [sym("i64->ptr"), sym("one_i")], 0, [sym("trunc"), sym("i32"), 1]],
                            [sym("sys-void"), sym("setsockopt"), sym("fd"), 6, 1, sym("one_i"), 4],
                            [sym("store"), sym("i16"), [sym("i64->ptr"), sym("sa_i")], 0, [sym("trunc"), sym("i16"), 10]],
                            [
                                sym("store"),
                                sym("i8"),
                                [sym("i64->ptr"), sym("sa_i")],
                                2,
                                [sym("trunc"), sym("i8"), [sym("and"), [sym("shr"), sym("port"), 8], 255]]
                            ],
                            [
                                sym("store"),
                                sym("i8"),
                                [sym("i64->ptr"), sym("sa_i")],
                                3,
                                [sym("trunc"), sym("i8"), [sym("and"), sym("port"), 255]]
                            ],
                            [
                                sym("if"),
                                [sym(">"), sym("tmo_ms"), 0],
                                [
                                    sym("let"),
                                    [[sym("now"), sym("i64"), [sym("call"), "rt_acr_now_ns"]]],
                                    [
                                        sym("if"),
                                        [sym("<"), sym("now"), 0],
                                        [sym("progn"), [sym("sys-void"), sym("close"), sym("fd")], [sym("ret"), [None]]]
                                    ],
                                    [
                                        sym("let"),
                                        [[sym("tc"), sym("i64"), [sym("if"), [sym(">"), sym("tmo_ms"), 86400000], 86400000, sym("tmo_ms")]]],
                                        [sym("set!"), sym("deadline"), [sym("+"), sym("now"), [sym("*"), sym("tc"), 1000000]]]
                                    ]
                                ]
                            ],
                            [
                                sym("let"),
                                [[sym("rc"), sym("i64"), [sym("sys"), sym("connect"), sym("fd"), sym("sa_i"), 28]]],
                                [sym("if"), [sym("=="), sym("rc"), 0], [sym("tailcall"), "rt_acr_tcp_fd_publish_stream", sym("fd")]],
                                [
                                    sym("if"),
                                    [sym("or"), [sym("=="), sym("rc"), -115], [sym("=="), sym("rc"), -114], [sym("=="), sym("rc"), -4]],
                                    [
                                        sym("progn"),
                                        [
                                            sym("if"),
                                            [sym("=="), [sym("call"), "rt_acr_connect_wait", sym("fd"), sym("tmo_ms"), sym("deadline")], 0],
                                            [sym("progn"), [sym("sys-void"), sym("close"), sym("fd")], [sym("ret"), [None]]]
                                        ],
                                        [sym("tailcall"), "rt_acr_tcp_fd_publish_stream", sym("fd")]
                                    ]
                                ],
                                [sym("sys-void"), sym("close"), sym("fd")],
                                [sym("ret"), [None]]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ], [
        sym("routine"),
        "rt_acr_udp_bind",
        [[sym("host_str"), sym("val")], [sym("port_val"), sym("val")]],
        sym("->"),
        [sym("val")],
        [sym("call-void"), "rt_w1s_chk_cap", 8],
        [
            sym("let"),
            [
                [sym("hw"), sym("i64"), [sym("val->i64"), sym("host_str")]],
                [sym("pw"), sym("i64"), [sym("val->i64"), sym("port_val")]]
            ],
            [
                sym("if"),
                [sym("!="), [sym("and"), sym("hw"), 7], 2],
                [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [None]]]
            ],
            [
                sym("if"),
                [sym("!="), [sym("and"), sym("pw"), 7], 0],
                [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [None]]]
            ],
            [
                sym("let*"),
                [
                    [sym("ho"), sym("i64"), [sym("-"), sym("hw"), 2]],
                    [sym("hlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ho")], 8]],
                    [sym("port"), sym("i64"), [sym("sar"), sym("pw"), 3]]
                ],
                [
                    sym("if"),
                    [sym("or"), [sym("<"), sym("port"), 0], [sym(">"), sym("port"), 65535]],
                    [sym("ret"), [None]]
                ],
                [
                    sym("let"),
                    [
                        [sym("sa_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 32]]],
                        [sym("sa_out_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 32]]],
                        [sym("alen_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8]]],
                        [sym("af"), sym("i64"), 0],
                        [sym("salen"), sym("i64"), 0]
                    ],
                    [sym("memset"), [sym("i64->ptr"), sym("sa_i")], 0, 28],
                    [
                        sym("if"),
                        [sym("=="), sym("hlen"), 0],
                        [
                            sym("progn"),
                            [sym("set!"), sym("af"), 2],
                            [sym("set!"), sym("salen"), 16],
                            [sym("store"), sym("i16"), [sym("i64->ptr"), sym("sa_i")], 0, [sym("trunc"), sym("i16"), 2]],
                            [
                                sym("store"),
                                sym("i8"),
                                [sym("i64->ptr"), sym("sa_i")],
                                2,
                                [sym("trunc"), sym("i8"), [sym("and"), [sym("shr"), sym("port"), 8], 255]]
                            ],
                            [
                                sym("store"),
                                sym("i8"),
                                [sym("i64->ptr"), sym("sa_i")],
                                3,
                                [sym("trunc"), sym("i8"), [sym("and"), sym("port"), 255]]
                            ],
                            [sym("store"), sym("i32"), [sym("i64->ptr"), sym("sa_i")], 4, [sym("trunc"), sym("i32"), 0]]
                        ],
                        [
                            sym("let"),
                            [[sym("ip4"), sym("i64"), [sym("call"), "rt_w2p_parse_ipv4", [sym("+"), sym("ho"), 16], sym("hlen")]]],
                            [
                                sym("if"),
                                [sym(">="), sym("ip4"), 0],
                                [
                                    sym("progn"),
                                    [sym("set!"), sym("af"), 2],
                                    [sym("set!"), sym("salen"), 16],
                                    [sym("store"), sym("i16"), [sym("i64->ptr"), sym("sa_i")], 0, [sym("trunc"), sym("i16"), 2]],
                                    [
                                        sym("store"),
                                        sym("i8"),
                                        [sym("i64->ptr"), sym("sa_i")],
                                        2,
                                        [sym("trunc"), sym("i8"), [sym("and"), [sym("shr"), sym("port"), 8], 255]]
                                    ],
                                    [
                                        sym("store"),
                                        sym("i8"),
                                        [sym("i64->ptr"), sym("sa_i")],
                                        3,
                                        [sym("trunc"), sym("i8"), [sym("and"), sym("port"), 255]]
                                    ],
                                    [
                                        sym("store"),
                                        sym("i32"),
                                        [sym("i64->ptr"), sym("sa_i")],
                                        4,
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
                                            [sym("+"), sym("ho"), 16],
                                            sym("hlen"),
                                            [sym("+"), sym("sa_i"), 8]
                                        ],
                                        0
                                    ],
                                    [
                                        sym("progn"),
                                        [sym("set!"), sym("af"), 10],
                                        [sym("set!"), sym("salen"), 28],
                                        [sym("store"), sym("i16"), [sym("i64->ptr"), sym("sa_i")], 0, [sym("trunc"), sym("i16"), 10]],
                                        [
                                            sym("store"),
                                            sym("i8"),
                                            [sym("i64->ptr"), sym("sa_i")],
                                            2,
                                            [sym("trunc"), sym("i8"), [sym("and"), [sym("shr"), sym("port"), 8], 255]]
                                        ],
                                        [
                                            sym("store"),
                                            sym("i8"),
                                            [sym("i64->ptr"), sym("sa_i")],
                                            3,
                                            [sym("trunc"), sym("i8"), [sym("and"), sym("port"), 255]]
                                        ]
                                    ],
                                    [sym("ret"), [None]]
                                ]
                            ]
                        ]
                    ],
                    [
                        sym("let"),
                        [[sym("fd"), sym("i64"), [sym("sys"), sym("socket"), sym("af"), 526338, 0]]],
                        [sym("if"), [sym("<"), sym("fd"), 0], [sym("ret"), [None]]],
                        [
                            sym("if"),
                            [sym("<"), [sym("sys"), sym("bind"), sym("fd"), sym("sa_i"), sym("salen")], 0],
                            [sym("progn"), [sym("sys-void"), sym("close"), sym("fd")], [sym("ret"), [None]]]
                        ],
                        [sym("memset"), [sym("i64->ptr"), sym("sa_out_i")], 0, 28],
                        [sym("store"), sym("i32"), [sym("i64->ptr"), sym("alen_i")], 0, [sym("trunc"), sym("i32"), 28]],
                        [
                            sym("if"),
                            [sym("<"), [sym("call"), "rt_acr_sys_getsockname", sym("fd"), sym("sa_out_i"), sym("alen_i")], 0],
                            [sym("progn"), [sym("sys-void"), sym("close"), sym("fd")], [sym("ret"), [None]]]
                        ],
                        [
                            sym("let*"),
                            [
                                [
                                    sym("hi"),
                                    sym("i64"),
                                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("sa_out_i")], 2]]
                                ],
                                [
                                    sym("lo"),
                                    sym("i64"),
                                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("sa_out_i")], 3]]
                                ],
                                [sym("bport"), sym("i64"), [sym("or"), [sym("shl"), sym("hi"), 8], sym("lo")]],
                                [sym("pub"), sym("val"), [sym("call"), "rt_acr_tcp_fd_publish_kind", sym("fd"), 2]]
                            ],
                            [sym("if"), [sym("=="), [sym("val->i64"), sym("pub")], 7], [sym("ret"), [None]]],
                            [sym("tailcall"), "rt_b_cons", sym("pub"), [sym("fix-word"), [sym("shl"), sym("bport"), 3]]]
                        ]
                    ]
                ]
            ]
        ]
    ]]

# Emit the UDP FIFO copy, drain and page reclaim shared by recvfrom and recvmmsg.
def xa_acr_reactor_udp_fifo_routines():
    return [
        [
            sym("routine"),
            "rt_acr_udp_copy_msg",
            [[sym("src"), sym("ptr")], [sym("p"), sym("ptr")], [sym("maxb"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("iov"), sym("ptr"), [sym("i64->ptr"), [sym("load"), sym("i64"), sym("p"), 16]]],
                    [sym("n"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("src"), 8]]],
                    [sym("k"), sym("i64"), [sym("if"), [sym("<"), sym("n"), sym("maxb")], sym("n"), sym("maxb")]]
                ],
                [
                    sym("memcpy"),
                    [sym("i64->ptr"), [sym("load"), sym("i64"), sym("p"), 0]],
                    [sym("i64->ptr"), [sym("+"), [sym("ptr->i64"), sym("src")], 16]],
                    [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("src"), 0]]
                ],
                [
                    sym("if"),
                    [sym(">"), sym("k"), 0],
                    [
                        sym("memcpy"),
                        [sym("i64->ptr"), [sym("load"), sym("i64"), sym("iov"), 0]],
                        [sym("i64->ptr"), [sym("+"), [sym("ptr->i64"), sym("src")], 44]],
                        sym("k")
                    ]
                ],
                [sym("store"), sym("i32"), sym("p"), 56, [sym("trunc"), sym("i32"), sym("k")]]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_udp_reclaim",
            [[sym("a"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [
                        sym("hi"),
                        sym("i64"),
                        [sym("+"), [sym("+"), sym("a"), 4096], [sym("load"), sym("i64"), [sym("i64->ptr"), sym("a")], 88]]
                    ],
                    [sym("pg"), sym("i64"), [sym("call"), "rt_acr_pagesz"]]
                ],
                [sym("if"), [sym("=="), sym("pg"), 0], [sym("ret")]],
                [
                    sym("let"),
                    [
                        [
                            sym("lo"),
                            sym("i64"),
                            [
                                sym("and"),
                                [sym("+"), [sym("+"), sym("a"), 4096], [sym("-"), sym("pg"), 1]],
                                [sym("-"), 0, sym("pg")]
                            ]
                        ]
                    ],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("<="), sym("hi"), sym("lo")],
                            [sym("=="), [sym("call"), "rt_acr_madvise", sym("lo"), [sym("-"), sym("hi"), sym("lo")], 4], 0]
                        ],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("a")], 88, 0]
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
                    [sym("head"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("a")], 40]],
                    [sym("tail"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("a")], 48]],
                    [sym("i"), sym("i64"), 0]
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
                                    [sym("+"), [sym("+"), sym("a"), 4096], [sym("*"), [sym("and"), sym("head"), 63], 69632]]
                                ]
                            ],
                            [sym("p"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("mvec"), [sym("shl"), sym("i"), 6]]]]
                        ],
                        [sym("call-void"), "rt_acr_udp_copy_msg", sym("src"), sym("p"), sym("maxb")]
                    ],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]],
                    [sym("set!"), sym("head"), [sym("+"), sym("head"), 1]]
                ],
                [
                    sym("if"),
                    [sym("and"), [sym(">"), sym("i"), 0], [sym("=="), sym("head"), sym("tail")]],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_acr_udp_reclaim", sym("a")],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("a")], 40, 0],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("a")], 48, 0]
                    ],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("a")], 40, sym("head")]
                ],
                [sym("ret"), sym("i")]
            ]
        ]
    ]

# Emit UDP multishot receive routing, parking and retirement handoff.
def xa_acr_reactor_udp_mshot_routines():
    return [[sym("routine"), "rt_acr_udp_mshot_recv", [
        [sym("th"), sym("i64")],
        [sym("fd"), sym("i64")],
        [sym("mvec"), sym("i64")],
        [sym("cnt"), sym("i64")],
        [sym("maxb"), sym("i64")],
        [sym("tmo"), sym("i64")]
    ], sym("->"), [sym("i64"), sym("i64")], [sym("attrs"), sym("noguard")], [sym("let"), [
        [
            sym("ep"),
            sym("i64"),
            [
                sym("+"),
                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tcp_fd_tbl"]], 0],
                [sym("shl"), [sym("and"), sym("th"), 1048575], 6]
            ]
        ]
    ], [
        sym("if"),
        [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ep")], 24], 2],
        [sym("ret"), -1000, -1]
    ], [
        sym("if"),
        [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("ep")], 16], 0],
        [
            sym("ret"),
            [sym("call"), "rt_acr_udp_spill_take", sym("th"), sym("ep"), sym("mvec"), sym("cnt"), sym("maxb")],
            -1
        ]
    ], [
        sym("if"),
        [
            sym("=="),
            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_inited"]], 0],
            0
        ],
        [
            sym("if"),
            [
                sym("=="),
                [
                    sym("call"),
                    "rt_acr_parse_env_u64",
                    [sym("val->i64"), [sym("data"), "acr_d_env_uring"]],
                    19,
                    0,
                    0,
                    1
                ],
                0
            ],
            [sym("ret"), -1000, -1],
            [sym("call-void"), "rt_acr_reactor_ensure"]
        ]
    ], [
        sym("if"),
        [
            sym("=="),
            [
                sym("and"),
                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_uring_p3_ok"]], 0],
                2
            ],
            0
        ],
        [sym("ret"), -1000, -1]
    ], [sym("let"), [
        [sym("deadline"), sym("i64"), -1],
        [sym("w"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 208]]],
        [sym("polled"), sym("i64"), 0]
    ], [
        sym("while"),
        [sym("=="), 1, 1],
        [
            sym("let*"),
            [
                [sym("sb"), sym("i64"), [sym("call"), "rt_acr_reactor_lock_route", sym("fd"), 1]],
                [
                    sym("r"),
                    sym("i64"),
                    [
                        sym("if"),
                        [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 64], 0],
                        0,
                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 48]
                    ]
                ],
                [
                    sym("a"),
                    sym("i64"),
                    [sym("if"), [sym("=="), sym("r"), 0], 0, [sym("call"), "rt_acr_udp_state", sym("r"), sym("fd")]]
                ]
            ],
            [
                sym("if"),
                [sym("=="), [sym("call"), "rt_acr_tcp_fd_live_p", sym("th")], 0],
                [sym("progn"), [sym("call-void"), "rt_spin_unlock", sym("sb")], [sym("ret"), -9, sym("deadline")]]
            ],
            [
                sym("if"),
                [
                    sym("or"),
                    [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("ep")], 16], 0],
                    [sym("=="), sym("r"), 0],
                    [sym("=="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 240], 8192], 0]
                ],
                [
                    sym("progn"),
                    [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("ep")], 16, 1],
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
                [sym("and"), [sym("=="), sym("a"), 0], [sym("!="), sym("tmo"), 0]],
                [
                    sym("progn"),
                    [sym("set!"), sym("a"), [sym("call"), "rt_acr_udp_new", sym("r"), sym("fd"), sym("th")]],
                    [
                        sym("if"),
                        [sym("=="), sym("a"), 0],
                        [
                            sym("progn"),
                            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("ep")], 16, 1],
                            [sym("call-void"), "rt_spin_unlock", sym("sb")],
                            [sym("ret"), -1000, sym("deadline")]
                        ]
                    ]
                ]
            ],
            [
                sym("if"),
                [
                    sym("and"),
                    [sym("!="), sym("a"), 0],
                    [
                        sym("!="),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("a")], 40],
                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("a")], 48]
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
                    [sym("=="), sym("a"), 0],
                    [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("a")], 24], 0]
                ],
                [
                    sym("let"),
                    [
                        [
                            sym("f"),
                            sym("i64"),
                            [sym("if"), [sym("=="), sym("a"), 0], 0, [sym("load"), sym("i64"), [sym("i64->ptr"), sym("a")], 32]]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("!="), [sym("and"), sym("f"), 8], 0],
                        [
                            sym("progn"),
                            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("ep")], 16, 1],
                            [sym("call-void"), "rt_spin_unlock", sym("sb")],
                            [sym("ret"), -1000, sym("deadline")]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("or"), [sym("=="), sym("tmo"), 0], [sym("!="), [sym("and"), sym("f"), 16], 0]],
                        [
                            sym("let"),
                            [
                                [
                                    sym("n"),
                                    sym("i64"),
                                    [sym("call"), "rt_acr_sys_recvmmsg", sym("fd"), sym("mvec"), sym("cnt"), 64, 0]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("=="), sym("n"), -4],
                                [sym("progn"), [sym("call-void"), "rt_spin_unlock", sym("sb")], [sym("continue")]]
                            ],
                            [
                                sym("if"),
                                [sym("or"), [sym("=="), sym("tmo"), 0], [sym("!="), sym("n"), -11]],
                                [
                                    sym("progn"),
                                    [sym("call-void"), "rt_spin_unlock", sym("sb")],
                                    [
                                        sym("ret"),
                                        [sym("if"), [sym("or"), [sym(">"), sym("n"), 0], [sym("=="), sym("n"), -11]], sym("n"), -1000],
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
                [sym("=="), sym("tmo"), 0],
                [
                    sym("progn"),
                    [sym("call-void"), "rt_spin_unlock", sym("sb")],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("!="), sym("polled"), 0],
                            [sym("=="), [sym("call"), "rt_acr_uring_local_p", sym("sb")], 0]
                        ],
                        [sym("ret"), -11, sym("deadline")]
                    ],
                    [sym("set!"), sym("polled"), 1],
                    [
                        sym("call-void"),
                        "rt_acr_reactor_poll_shard",
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 122896]], 0],
                        0,
                        0,
                        0,
                        0
                    ],
                    [sym("continue")]
                ]
            ],
            [
                sym("if"),
                [sym("=="), [sym("call"), "rt_acr_udp_arm", sym("sb"), sym("r"), sym("a"), sym("fd")], 0],
                [
                    sym("progn"),
                    [sym("call-void"), "rt_spin_unlock", sym("sb")],
                    [sym("ret"), -1000, sym("deadline")]
                ]
            ],
            [
                sym("let"),
                [[sym("dl"), sym("i64"), 0]],
                [
                    sym("if"),
                    [sym(">"), sym("tmo"), 0],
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
                    [sym("<"), sym("dl"), 0],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_acr_udp_wait_cancelled", sym("sb"), sym("fd")],
                        [sym("call-void"), "rt_spin_unlock", sym("sb")],
                        [sym("ret"), -11, sym("deadline")]
                    ]
                ],
                [sym("call-void"), "rt_acr_upb_fill", sym("w"), sym("fd"), sym("th"), 27, 0, sym("dl")],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 112, 8],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 168, sym("maxb")],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 184, sym("mvec")],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 192, sym("cnt")],
                [
                    sym("let*"),
                    [
                        [sym("rc"), sym("i64"), [sym("call"), "rt_acr_upb_park", sym("sb"), sym("w"), 0]],
                        [sym("filled"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 176]]
                    ],
                    [sym("if"), [sym(">"), sym("filled"), 0], [sym("ret"), sym("filled"), sym("deadline")]],
                    [
                        sym("if"),
                        [sym("and"), [sym("<="), sym("rc"), 0], [sym("!="), sym("rc"), -1000]],
                        [sym("ret"), sym("rc"), sym("deadline")]
                    ]
                ]
            ]
        ]
    ], [sym("ret"), -11, sym("deadline")]]]], [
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
            [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("ep")], 32], 0],
            [sym("ret"), -1000]
        ],
        [
            sym("let*"),
            [
                [sym("lk"), sym("i64"), [sym("call"), "rt_acr_tcp_fd_lock_ptr", sym("th")]],
                [sym("n"), sym("i64"), 0]
            ],
            [sym("call-void"), "rt_spin_lock", sym("lk")],
            [
                sym("let"),
                [[sym("a"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ep")], 32]]],
                [
                    sym("if"),
                    [sym("!="), sym("a"), 0],
                    [
                        sym("set!"),
                        sym("n"),
                        [sym("call"), "rt_acr_udp_pop", sym("a"), sym("mvec"), sym("cnt"), sym("maxb")]
                    ]
                ]
            ],
            [sym("call-void"), "rt_spin_unlock", sym("lk")],
            [sym("ret"), [sym("if"), [sym("=="), sym("n"), 0], -1000, sym("n")]]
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
            [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("a")], 24], 0],
            [sym("ret"), 1]
        ],
        [
            sym("let"),
            [[sym("id"), sym("i64"), [sym("call"), "rt_acr_upb_token_locked", sym("r"), sym("fd"), 1]]],
            [sym("if"), [sym("=="), sym("id"), 0], [sym("ret"), 0]],
            [
                sym("if"),
                [sym("=="), [sym("call"), "rt_acr_uring_enqueue_locked", sym("r"), sym("id"), 0], 0],
                [sym("ret"), 0]
            ],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("a")], 24, sym("id")],
            [
                sym("if"),
                [sym("=="), [sym("call"), "rt_acr_uring_local_p", sym("sb")], 0],
                [sym("call-void"), "rt_acr_uring_kick", sym("sb")]
            ],
            [sym("ret"), 1]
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
                [sym("m"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 64]]],
                [sym("iov"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 16]]]
            ],
            [sym("memset"), [sym("i64->ptr"), sym("m")], 0, 64],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("m")], 0, sym("sa")],
            [sym("store"), sym("i32"), [sym("i64->ptr"), sym("m")], 8, [sym("trunc"), sym("i32"), 32]],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("m")], 16, sym("iov")],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("m")], 24, 1],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("iov")], 0, sym("buf")],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("iov")], 8, sym("maxb")],
            [
                sym("let-mv"),
                [[sym("rc"), sym("i64")], [sym("dl"), sym("i64")]],
                [sym("call"), "rt_acr_udp_mshot_recv", sym("th"), sym("fd"), sym("m"), 1, sym("maxb"), sym("tmo")],
                [
                    sym("ret"),
                    [
                        sym("if"),
                        [sym(">"), sym("rc"), 0],
                        [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("m")], 56]],
                        [sym("if"), [sym("=="), sym("rc"), 0], -11, sym("rc")]
                    ],
                    sym("dl")
                ]
            ]
        ]
    ]]

# Emit UDP send, receive and close.
# local
def xa_acr_reactor_v6_udp_io_routines():
    return [[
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
        [sym("call-void"), "rt_w1s_chk_cap", 8],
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
                    [sym("!="), [sym("and"), sym("fw"), 7], 0],
                    [sym("!="), [sym("and"), sym("pw"), 7], 0],
                    [sym("!="), [sym("and"), sym("tw"), 7], 0]
                ],
                [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [None]]]
            ],
            [
                sym("if"),
                [sym("or"), [sym("!="), [sym("and"), sym("hw"), 7], 2], [sym("!="), [sym("and"), sym("dw"), 7], 2]],
                [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [None]]]
            ],
            [
                sym("let*"),
                [
                    [sym("ho"), sym("i64"), [sym("-"), sym("hw"), 2]],
                    [sym("hlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ho")], 8]],
                    [sym("port"), sym("i64"), [sym("sar"), sym("pw"), 3]],
                    [sym("tmo_ms"), sym("i64"), [sym("sar"), sym("tw"), 3]]
                ],
                [
                    sym("if"),
                    [sym("or"), [sym("<"), sym("port"), 1], [sym(">"), sym("port"), 65535]],
                    [sym("ret"), [None]]
                ],
                [
                    sym("let"),
                    [[sym("sa_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 32]]], [sym("salen"), sym("i64"), 0]],
                    [sym("memset"), [sym("i64->ptr"), sym("sa_i")], 0, 28],
                    [
                        sym("let"),
                        [[sym("ip4"), sym("i64"), [sym("call"), "rt_w2p_parse_ipv4", [sym("+"), sym("ho"), 16], sym("hlen")]]],
                        [
                            sym("if"),
                            [sym(">="), sym("ip4"), 0],
                            [
                                sym("progn"),
                                [sym("set!"), sym("salen"), 16],
                                [sym("store"), sym("i16"), [sym("i64->ptr"), sym("sa_i")], 0, [sym("trunc"), sym("i16"), 2]],
                                [
                                    sym("store"),
                                    sym("i8"),
                                    [sym("i64->ptr"), sym("sa_i")],
                                    2,
                                    [sym("trunc"), sym("i8"), [sym("and"), [sym("shr"), sym("port"), 8], 255]]
                                ],
                                [
                                    sym("store"),
                                    sym("i8"),
                                    [sym("i64->ptr"), sym("sa_i")],
                                    3,
                                    [sym("trunc"), sym("i8"), [sym("and"), sym("port"), 255]]
                                ],
                                [
                                    sym("store"),
                                    sym("i32"),
                                    [sym("i64->ptr"), sym("sa_i")],
                                    4,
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
                                        [sym("+"), sym("ho"), 16],
                                        sym("hlen"),
                                        [sym("+"), sym("sa_i"), 8]
                                    ],
                                    0
                                ],
                                [
                                    sym("progn"),
                                    [sym("set!"), sym("salen"), 28],
                                    [sym("store"), sym("i16"), [sym("i64->ptr"), sym("sa_i")], 0, [sym("trunc"), sym("i16"), 10]],
                                    [
                                        sym("store"),
                                        sym("i8"),
                                        [sym("i64->ptr"), sym("sa_i")],
                                        2,
                                        [sym("trunc"), sym("i8"), [sym("and"), [sym("shr"), sym("port"), 8], 255]]
                                    ],
                                    [
                                        sym("store"),
                                        sym("i8"),
                                        [sym("i64->ptr"), sym("sa_i")],
                                        3,
                                        [sym("trunc"), sym("i8"), [sym("and"), sym("port"), 255]]
                                    ]
                                ],
                                [sym("ret"), [None]]
                            ]
                        ]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("th"), sym("i64"), [sym("sar"), sym("fw"), 3]],
                            [sym("fd"), sym("i64"), [sym("call"), "rt_acr_tcp_fd_get", sym("th")]],
                            [sym("deadline"), sym("i64"), -1],
                            [sym("rc"), sym("i64"), -1]
                        ],
                        [sym("if"), [sym("<"), sym("fd"), 0], [sym("ret"), [None]]],
                        [
                            sym("while"),
                            [sym("=="), 1, 1],
                            [
                                sym("let*"),
                                [
                                    [sym("doff"), sym("i64"), [sym("-"), [sym("val->i64"), sym("data_str")], 2]],
                                    [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("doff")], 8]]
                                ],
                                [
                                    sym("set!"),
                                    sym("rc"),
                                    [
                                        sym("sys"),
                                        sym("sendto"),
                                        sym("fd"),
                                        [sym("+"), sym("doff"), 16],
                                        sym("slen"),
                                        16448,
                                        sym("sa_i"),
                                        sym("salen")
                                    ]
                                ]
                            ],
                            [sym("if"), [sym("=="), sym("rc"), -4], [sym("continue")]],
                            [sym("if"), [sym("!="), sym("rc"), -11], [sym("break")]],
                            [sym("if"), [sym("=="), sym("tmo_ms"), 0], [sym("break")]],
                            [
                                sym("let"),
                                [[sym("wdl"), sym("i64"), -1]],
                                [
                                    sym("if"),
                                    [sym(">"), sym("tmo_ms"), 0],
                                    [
                                        sym("let-mv"),
                                        [[sym("d2"), sym("i64")], [sym("w2"), sym("i64")]],
                                        [sym("call"), "rt_acr_net_wait_dl", sym("deadline"), sym("tmo_ms")],
                                        [sym("set!"), sym("deadline"), sym("d2")],
                                        [sym("set!"), sym("wdl"), sym("w2")]
                                    ]
                                ],
                                [sym("if"), [sym("and"), [sym(">"), sym("tmo_ms"), 0], [sym("<"), sym("wdl"), 0]], [sym("break")]],
                                [
                                    sym("if"),
                                    [
                                        sym("<="),
                                        [sym("call"), "rt_acr_reactor_wait_fd_dl", sym("fd"), 4, sym("wdl"), [sym("+"), sym("th"), 1]],
                                        0
                                    ],
                                    [sym("break")]
                                ]
                            ]
                        ],
                        [sym("call-void"), "rt_acr_tcp_fd_put", sym("th")],
                        [
                            sym("ret"),
                            [sym("if"), [sym("<"), sym("rc"), 0], [None], [sym("fix-word"), [sym("shl"), sym("rc"), 3]]]
                        ]
                    ]
                ]
            ]
        ]
    ], [sym("routine"), "rt_acr_udp_recv_from", [
        [sym("fd_val"), sym("val")],
        [sym("max_bytes_val"), sym("val")],
        [sym("timeout_ms_val"), sym("val")]
    ], sym("->"), [sym("val")], [sym("call-void"), "rt_w1s_chk_cap", 8], [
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
                [sym("!="), [sym("and"), sym("fw"), 7], 0],
                [sym("!="), [sym("and"), sym("mw"), 7], 0],
                [sym("!="), [sym("and"), sym("tw"), 7], 0]
            ],
            [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [None]]]
        ],
        [
            sym("let"),
            [
                [sym("max_b"), sym("i64"), [sym("sar"), sym("mw"), 3]],
                [sym("tmo_ms"), sym("i64"), [sym("sar"), sym("tw"), 3]]
            ],
            [
                sym("if"),
                [sym("or"), [sym("<"), sym("max_b"), 0], [sym(">"), sym("max_b"), 16777216]],
                [sym("ret"), [None]]
            ],
            [
                sym("let*"),
                [
                    [sym("th"), sym("i64"), [sym("sar"), sym("fw"), 3]],
                    [sym("fd"), sym("i64"), [sym("call"), "rt_acr_tcp_fd_get", sym("th")]]
                ],
                [sym("if"), [sym("<"), sym("fd"), 0], [sym("ret"), [None]]],
                [
                    sym("let"),
                    [
                        [sym("sbuf"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 4096]]],
                        [sym("sa_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 128]]],
                        [sym("alen_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8]]],
                        [sym("buf"), sym("i64"), 0],
                        [sym("mcap"), sym("i64"), 0],
                        [sym("deadline"), sym("i64"), -1],
                        [sym("rc"), sym("i64"), -1]
                    ],
                    [sym("memset"), [sym("i64->ptr"), sym("sa_i")], 0, 128],
                    [
                        sym("if"),
                        [sym("<="), sym("max_b"), 4096],
                        [sym("set!"), sym("buf"), sym("sbuf")],
                        [
                            sym("let*"),
                            [
                                [sym("cap"), sym("i64"), [sym("and"), [sym("+"), sym("max_b"), 4095], -4096]],
                                [sym("m"), sym("i64"), [sym("sys"), sym("mmap"), 0, sym("cap"), 3, 34, -1, 0]]
                            ],
                            [
                                sym("if"),
                                [sym("or"), [sym("<="), sym("m"), 0], [sym("u>"), sym("m"), -4096]],
                                [sym("progn"), [sym("call-void"), "rt_acr_tcp_fd_put", sym("th")], [sym("ret"), [None]]]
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
                        [sym("=="), sym("rc"), -1000],
                        [sym("memset"), [sym("i64->ptr"), sym("sa_i")], 0, 128],
                        [sym("store"), sym("i32"), [sym("i64->ptr"), sym("alen_i")], 0, [sym("trunc"), sym("i32"), 128]],
                        [
                            sym("set!"),
                            sym("rc"),
                            [sym("sys"), sym("recvfrom"), sym("fd"), sym("buf"), sym("max_b"), 64, sym("sa_i"), sym("alen_i")]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("rc"), -4],
                            [sym("progn"), [sym("set!"), sym("rc"), -1000], [sym("continue")]]
                        ],
                        [sym("if"), [sym("!="), sym("rc"), -11], [sym("break")]],
                        [sym("if"), [sym("=="), sym("tmo_ms"), 0], [sym("break")]],
                        [
                            sym("let"),
                            [[sym("wdl"), sym("i64"), -1]],
                            [
                                sym("if"),
                                [sym(">"), sym("tmo_ms"), 0],
                                [
                                    sym("let-mv"),
                                    [[sym("d2"), sym("i64")], [sym("w2"), sym("i64")]],
                                    [sym("call"), "rt_acr_net_wait_dl", sym("deadline"), sym("tmo_ms")],
                                    [sym("set!"), sym("deadline"), sym("d2")],
                                    [sym("set!"), sym("wdl"), sym("w2")]
                                ]
                            ],
                            [sym("if"), [sym("and"), [sym(">"), sym("tmo_ms"), 0], [sym("<"), sym("wdl"), 0]], [sym("break")]],
                            [
                                sym("if"),
                                [
                                    sym("<="),
                                    [sym("call"), "rt_acr_reactor_wait_fd_dl", sym("fd"), 1, sym("wdl"), [sym("+"), sym("th"), 1]],
                                    0
                                ],
                                [sym("break")]
                            ]
                        ],
                        [sym("set!"), sym("rc"), -1000]
                    ],
                    [sym("call-void"), "rt_acr_tcp_fd_put", sym("th")],
                    [
                        sym("if"),
                        [sym("<"), sym("rc"), 0],
                        [
                            sym("progn"),
                            [sym("if"), [sym(">"), sym("mcap"), 0], [sym("sys-void"), sym("munmap"), sym("buf"), sym("mcap")]],
                            [sym("ret"), [None]]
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
                                    [sym("=="), sym("rc"), 0],
                                    [sym("data"), "acr_d_reactor_empty"],
                                    [sym("call"), "rt_w1s_str_from_buf", sym("buf"), sym("rc")]
                                ]
                            ]
                        ],
                        [sym("if"), [sym(">"), sym("mcap"), 0], [sym("sys-void"), sym("munmap"), sym("buf"), sym("mcap")]],
                        [
                            sym("let*"),
                            [
                                [
                                    sym("fam"),
                                    sym("i64"),
                                    [
                                        sym("and"),
                                        [sym("zext"), sym("i64"), [sym("load"), sym("i16"), [sym("i64->ptr"), sym("sa_i")], 0]],
                                        65535
                                    ]
                                ],
                                [
                                    sym("phi"),
                                    sym("i64"),
                                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("sa_i")], 2]]
                                ],
                                [
                                    sym("plo"),
                                    sym("i64"),
                                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("sa_i")], 3]]
                                ],
                                [sym("pport"), sym("i64"), [sym("or"), [sym("shl"), sym("phi"), 8], sym("plo")]],
                                [
                                    sym("peer_ip"),
                                    sym("val"),
                                    [
                                        sym("if"),
                                        [sym("=="), sym("fam"), 2],
                                        [sym("call"), "rt_acr_fmt_ipv4", [sym("+"), sym("sa_i"), 4]],
                                        [
                                            sym("if"),
                                            [sym("=="), sym("fam"), 10],
                                            [sym("call"), "rt_acr_fmt_ipv6", [sym("+"), sym("sa_i"), 8]],
                                            [sym("data"), "acr_d_reactor_empty"]
                                        ]
                                    ]
                                ],
                                [
                                    sym("l2"),
                                    sym("val"),
                                    [sym("call"), "rt_b_cons", [sym("fix-word"), [sym("shl"), sym("pport"), 3]], [None]]
                                ],
                                [sym("l1"), sym("val"), [sym("call"), "rt_b_cons", sym("peer_ip"), sym("l2")]]
                            ],
                            [sym("tailcall"), "rt_b_cons", sym("payload"), sym("l1")]
                        ]
                    ]
                ]
            ]
        ]
    ]], [
        sym("routine"),
        "rt_acr_udp_close",
        [[sym("fd_val"), sym("val")]],
        sym("->"),
        [sym("val")],
        [sym("tailcall"), "rt_acr_tcp_close", sym("fd_val")]
    ]]

# Emit batched UDP receive routine using Linux recvmmsg(2) with non-blocking recvfrom fallback.
# local
def xa_acr_reactor_v6_udp_recv_batch_routine():
    return [[sym("routine"), "rt_acr_udp_recv_batch", [
        [sym("fd_val"), sym("val")],
        [sym("max_bytes_val"), sym("val")],
        [sym("max_count_val"), sym("val")],
        [sym("timeout_ms_val"), sym("val")]
    ], sym("->"), [sym("val")], [sym("call-void"), "rt_w1s_chk_cap", 8], [sym("let"), [
        [sym("fw"), sym("i64"), [sym("val->i64"), sym("fd_val")]],
        [sym("mw"), sym("i64"), [sym("val->i64"), sym("max_bytes_val")]],
        [sym("cw"), sym("i64"), [sym("val->i64"), sym("max_count_val")]],
        [sym("tw"), sym("i64"), [sym("val->i64"), sym("timeout_ms_val")]]
    ], [
        sym("if"),
        [
            sym("or"),
            [sym("!="), [sym("and"), sym("fw"), 7], 0],
            [sym("!="), [sym("and"), sym("mw"), 7], 0],
            [sym("!="), [sym("and"), sym("cw"), 7], 0],
            [sym("!="), [sym("and"), sym("tw"), 7], 0]
        ],
        [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [None]]]
    ], [sym("let"), [
        [sym("max_b"), sym("i64"), [sym("sar"), sym("mw"), 3]],
        [sym("cnt"), sym("i64"), [sym("sar"), sym("cw"), 3]],
        [sym("tmo_ms"), sym("i64"), [sym("sar"), sym("tw"), 3]]
    ], [
        sym("if"),
        [
            sym("or"),
            [sym("<"), sym("max_b"), 0],
            [sym(">"), sym("max_b"), 65536],
            [sym("<="), sym("cnt"), 0]
        ],
        [sym("ret"), [None]]
    ], [sym("if"), [sym(">"), sym("cnt"), 64], [sym("set!"), sym("cnt"), 64]], [sym("let*"), [
        [sym("th"), sym("i64"), [sym("sar"), sym("fw"), 3]],
        [sym("fd"), sym("i64"), [sym("call"), "rt_acr_tcp_fd_get", sym("th")]]
    ], [sym("if"), [sym("<"), sym("fd"), 0], [sym("ret"), [None]]], [sym("let*"), [
        [sym("stride"), sym("i64"), [sym("and"), [sym("+"), sym("max_b"), 7], -8]],
        [sym("mvec_sz"), sym("i64"), [sym("shl"), sym("cnt"), 6]],
        [sym("iov_sz"), sym("i64"), [sym("shl"), sym("cnt"), 4]],
        [sym("sa_sz"), sym("i64"), [sym("shl"), sym("cnt"), 5]],
        [
            sym("tot"),
            sym("i64"),
            [
                sym("+"),
                [sym("+"), [sym("+"), sym("mvec_sz"), sym("iov_sz")], sym("sa_sz")],
                [sym("*"), sym("cnt"), [sym("if"), [sym(">"), sym("stride"), 0], sym("stride"), 8]]
            ]
        ],
        [
            sym("cap"),
            sym("i64"),
            [
                sym("if"),
                [sym("<="), sym("tot"), 69632],
                69632,
                [sym("and"), [sym("+"), sym("tot"), 4095], -4096]
            ]
        ],
        [sym("slab"), sym("i64"), 0]
    ], [
        sym("if"),
        [sym("=="), sym("cap"), 69632],
        [
            sym("let"),
            [[sym("cbase"), sym("i64"), [sym("sym-addr"), "acr_udp_batch_cache"]], [sym("s"), sym("i64"), 0]],
            [
                sym("while"),
                [sym("and"), [sym("<"), sym("s"), 4], [sym("=="), sym("slab"), 0]],
                [
                    sym("let"),
                    [
                        [
                            sym("p"),
                            sym("i64"),
                            [
                                sym("xchg"),
                                sym("i64"),
                                [sym("i64->ptr"), [sym("+"), sym("cbase"), [sym("shl"), sym("s"), 3]]],
                                0,
                                0
                            ]
                        ]
                    ],
                    [sym("if"), [sym("!="), sym("p"), 0], [sym("set!"), sym("slab"), sym("p")]]
                ],
                [sym("set!"), sym("s"), [sym("+"), sym("s"), 1]]
            ]
        ]
    ], [
        sym("if"),
        [sym("=="), sym("slab"), 0],
        [sym("set!"), sym("slab"), [sym("sys"), sym("mmap"), 0, sym("cap"), 3, 34, -1, 0]]
    ], [
        sym("if"),
        [sym("or"), [sym("<="), sym("slab"), 0], [sym("u>"), sym("slab"), -4096]],
        [sym("progn"), [sym("call-void"), "rt_acr_tcp_fd_put", sym("th")], [sym("ret"), [None]]]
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
            [sym("bstride"), sym("i64"), [sym("if"), [sym(">"), sym("stride"), 0], sym("stride"), 8]],
            [sym("alen_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8]]],
            [sym("deadline"), sym("i64"), -1],
            [sym("rc"), sym("i64"), -1],
            [sym("i"), sym("i64"), 0],
            [sym("try_mshot"), sym("i64"), 1]
        ],
        [
            sym("while"),
            [sym("=="), 1, 1],
            [sym("memset"), [sym("i64->ptr"), sym("mvec")], 0, sym("mvec_sz")],
            [sym("memset"), [sym("i64->ptr"), sym("sas")], 0, sym("sa_sz")],
            [sym("set!"), sym("i"), 0],
            [
                sym("while"),
                [sym("<"), sym("i"), sym("cnt")],
                [
                    sym("let"),
                    [
                        [sym("mp"), sym("i64"), [sym("+"), sym("mvec"), [sym("shl"), sym("i"), 6]]],
                        [sym("ip"), sym("i64"), [sym("+"), sym("iovs"), [sym("shl"), sym("i"), 4]]]
                    ],
                    [
                        sym("store"),
                        sym("i64"),
                        [sym("i64->ptr"), sym("ip")],
                        0,
                        [sym("+"), sym("bufs"), [sym("*"), sym("i"), sym("bstride")]]
                    ],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ip")], 8, sym("max_b")],
                    [
                        sym("store"),
                        sym("i64"),
                        [sym("i64->ptr"), sym("mp")],
                        0,
                        [sym("+"), sym("sas"), [sym("shl"), sym("i"), 5]]
                    ],
                    [sym("store"), sym("i32"), [sym("i64->ptr"), sym("mp")], 8, [sym("trunc"), sym("i32"), 32]],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("mp")], 16, sym("ip")],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("mp")], 24, 1]
                ],
                [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
            ],
            [
                sym("if"),
                [sym("!="), sym("try_mshot"), 0],
                [
                    sym("progn"),
                    [sym("set!"), sym("try_mshot"), 0],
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
                    [sym("if"), [sym("!="), sym("rc"), -1000], [sym("break")]]
                ]
            ],
            [
                sym("set!"),
                sym("rc"),
                [sym("call"), "rt_acr_sys_recvmmsg", sym("fd"), sym("mvec"), sym("cnt"), 64, 0]
            ],
            [
                sym("if"),
                [sym("=="), sym("rc"), -38],
                [
                    sym("let"),
                    [[sym("k"), sym("i64"), 0]],
                    [sym("set!"), sym("rc"), 0],
                    [
                        sym("while"),
                        [sym("<"), sym("k"), sym("cnt")],
                        [sym("store"), sym("i32"), [sym("i64->ptr"), sym("alen_i")], 0, [sym("trunc"), sym("i32"), 32]],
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
                                        64,
                                        [sym("+"), sym("sas"), [sym("shl"), sym("k"), 5]],
                                        sym("alen_i")
                                    ]
                                ]
                            ],
                            [sym("if"), [sym("=="), sym("r"), -4], [sym("continue")]],
                            [
                                sym("if"),
                                [sym("<"), sym("r"), 0],
                                [
                                    sym("progn"),
                                    [sym("if"), [sym("=="), sym("k"), 0], [sym("set!"), sym("rc"), sym("r")]],
                                    [sym("break")]
                                ]
                            ],
                            [
                                sym("store"),
                                sym("i32"),
                                [sym("i64->ptr"), [sym("+"), sym("mvec"), [sym("shl"), sym("k"), 6]]],
                                56,
                                [sym("trunc"), sym("i32"), sym("r")]
                            ],
                            [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]],
                            [sym("set!"), sym("rc"), sym("k")]
                        ]
                    ]
                ]
            ],
            [sym("if"), [sym("=="), sym("rc"), -4], [sym("continue")]],
            [sym("if"), [sym("!="), sym("rc"), -11], [sym("break")]],
            [sym("if"), [sym("=="), sym("tmo_ms"), 0], [sym("break")]],
            [
                sym("let"),
                [[sym("wdl"), sym("i64"), -1]],
                [
                    sym("if"),
                    [sym(">"), sym("tmo_ms"), 0],
                    [
                        sym("let-mv"),
                        [[sym("d2"), sym("i64")], [sym("w2"), sym("i64")]],
                        [sym("call"), "rt_acr_net_wait_dl", sym("deadline"), sym("tmo_ms")],
                        [sym("set!"), sym("deadline"), sym("d2")],
                        [sym("set!"), sym("wdl"), sym("w2")]
                    ]
                ],
                [sym("if"), [sym("and"), [sym(">"), sym("tmo_ms"), 0], [sym("<"), sym("wdl"), 0]], [sym("break")]],
                [
                    sym("if"),
                    [
                        sym("<="),
                        [sym("call"), "rt_acr_reactor_wait_fd_dl", sym("fd"), 1, sym("wdl"), [sym("+"), sym("th"), 1]],
                        0
                    ],
                    [sym("break")]
                ]
            ]
        ],
        [sym("call-void"), "rt_acr_tcp_fd_put", sym("th")],
        [
            sym("if"),
            [sym("<="), sym("rc"), 0],
            [
                sym("progn"),
                [
                    sym("let"),
                    [[sym("kept"), sym("i64"), 0]],
                    [
                        sym("if"),
                        [sym("=="), sym("cap"), 69632],
                        [
                            sym("let"),
                            [[sym("cbase"), sym("i64"), [sym("sym-addr"), "acr_udp_batch_cache"]], [sym("s"), sym("i64"), 0]],
                            [
                                sym("while"),
                                [sym("and"), [sym("<"), sym("s"), 4], [sym("=="), sym("kept"), 0]],
                                [
                                    sym("let-mv"),
                                    [[sym("_o"), sym("i64")], [sym("ok"), sym("b1")]],
                                    [
                                        sym("cas"),
                                        sym("i64"),
                                        [sym("i64->ptr"), [sym("+"), sym("cbase"), [sym("shl"), sym("s"), 3]]],
                                        0,
                                        0,
                                        sym("slab")
                                    ],
                                    [sym("if"), sym("ok"), [sym("set!"), sym("kept"), 1]]
                                ],
                                [sym("set!"), sym("s"), [sym("+"), sym("s"), 1]]
                            ]
                        ]
                    ],
                    [sym("if"), [sym("=="), sym("kept"), 0], [sym("sys-void"), sym("munmap"), sym("slab"), sym("cap")]]
                ],
                [sym("ret"), [None]]
            ]
        ],
        [
            sym("let"),
            [[sym("acc"), sym("val"), [None]], [sym("j"), sym("i64"), [sym("-"), sym("rc"), 1]]],
            [
                sym("while"),
                [sym(">="), sym("j"), 0],
                [
                    sym("let*"),
                    [
                        [
                            sym("n"),
                            sym("i64"),
                            [
                                sym("zext"),
                                sym("i64"),
                                [sym("load"), sym("i32"), [sym("i64->ptr"), [sym("+"), sym("mvec"), [sym("shl"), sym("j"), 6]]], 56]
                            ]
                        ],
                        [
                            sym("payload"),
                            sym("val"),
                            [
                                sym("if"),
                                [sym("=="), sym("n"), 0],
                                [sym("data"), "acr_d_reactor_empty"],
                                [
                                    sym("call"),
                                    "rt_w1s_str_from_buf",
                                    [sym("+"), sym("bufs"), [sym("*"), sym("j"), sym("bstride")]],
                                    sym("n")
                                ]
                            ]
                        ],
                        [sym("sa"), sym("i64"), [sym("+"), sym("sas"), [sym("shl"), sym("j"), 5]]],
                        [
                            sym("fam"),
                            sym("i64"),
                            [
                                sym("and"),
                                [sym("zext"), sym("i64"), [sym("load"), sym("i16"), [sym("i64->ptr"), sym("sa")], 0]],
                                65535
                            ]
                        ],
                        [
                            sym("pport"),
                            sym("i64"),
                            [
                                sym("or"),
                                [
                                    sym("shl"),
                                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("sa")], 2]],
                                    8
                                ],
                                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("sa")], 3]]
                            ]
                        ],
                        [
                            sym("peer_ip"),
                            sym("val"),
                            [
                                sym("if"),
                                [sym("=="), sym("fam"), 2],
                                [sym("call"), "rt_acr_fmt_ipv4", [sym("+"), sym("sa"), 4]],
                                [
                                    sym("if"),
                                    [sym("=="), sym("fam"), 10],
                                    [sym("call"), "rt_acr_fmt_ipv6", [sym("+"), sym("sa"), 8]],
                                    [sym("data"), "acr_d_reactor_empty"]
                                ]
                            ]
                        ],
                        [
                            sym("l2"),
                            sym("val"),
                            [sym("call"), "rt_b_cons", [sym("fix-word"), [sym("shl"), sym("pport"), 3]], [None]]
                        ],
                        [sym("l1"), sym("val"), [sym("call"), "rt_b_cons", sym("peer_ip"), sym("l2")]],
                        [sym("item"), sym("val"), [sym("call"), "rt_b_cons", sym("payload"), sym("l1")]]
                    ],
                    [sym("set!"), sym("acc"), [sym("call"), "rt_b_cons", sym("item"), sym("acc")]]
                ],
                [sym("set!"), sym("j"), [sym("-"), sym("j"), 1]]
            ],
            [
                sym("let"),
                [[sym("kept"), sym("i64"), 0]],
                [
                    sym("if"),
                    [sym("=="), sym("cap"), 69632],
                    [
                        sym("let"),
                        [[sym("cbase"), sym("i64"), [sym("sym-addr"), "acr_udp_batch_cache"]], [sym("s"), sym("i64"), 0]],
                        [
                            sym("while"),
                            [sym("and"), [sym("<"), sym("s"), 4], [sym("=="), sym("kept"), 0]],
                            [
                                sym("let-mv"),
                                [[sym("_o"), sym("i64")], [sym("ok"), sym("b1")]],
                                [
                                    sym("cas"),
                                    sym("i64"),
                                    [sym("i64->ptr"), [sym("+"), sym("cbase"), [sym("shl"), sym("s"), 3]]],
                                    0,
                                    0,
                                    sym("slab")
                                ],
                                [sym("if"), sym("ok"), [sym("set!"), sym("kept"), 1]]
                            ],
                            [sym("set!"), sym("s"), [sym("+"), sym("s"), 1]]
                        ]
                    ]
                ],
                [sym("if"), [sym("=="), sym("kept"), 0], [sym("sys-void"), sym("munmap"), sym("slab"), sym("cap")]]
            ],
            [sym("ret"), sym("acc")]
        ]
    ]]]]]]]

# Emit batched UDP send routine using Linux sendmmsg(2) with non-blocking sendto fallback.
# local
def xa_acr_reactor_v6_udp_send_batch_routine():
    return [[sym("routine"), "rt_acr_udp_send_batch", [
        [sym("fd_val"), sym("val")],
        [sym("host_str"), sym("val")],
        [sym("port_val"), sym("val")],
        [sym("pkts_val"), sym("val")],
        [sym("timeout_ms_val"), sym("val")]
    ], sym("->"), [sym("val")], [sym("call-void"), "rt_w1s_chk_cap", 8], [sym("let"), [
        [sym("fw"), sym("i64"), [sym("val->i64"), sym("fd_val")]],
        [sym("hw"), sym("i64"), [sym("val->i64"), sym("host_str")]],
        [sym("pw"), sym("i64"), [sym("val->i64"), sym("port_val")]],
        [sym("tw"), sym("i64"), [sym("val->i64"), sym("timeout_ms_val")]]
    ], [
        sym("if"),
        [
            sym("or"),
            [sym("!="), [sym("and"), sym("fw"), 7], 0],
            [sym("!="), [sym("and"), sym("pw"), 7], 0],
            [sym("!="), [sym("and"), sym("tw"), 7], 0]
        ],
        [
            sym("progn"),
            [sym("call-void"), "rt_err_not_num"],
            [sym("ret"), [sym("fix-word"), [sym("shl"), -1, 3]]]
        ]
    ], [
        sym("if"),
        [sym("!="), [sym("and"), sym("hw"), 7], 2],
        [
            sym("progn"),
            [sym("call-void"), "rt_err_not_str"],
            [sym("ret"), [sym("fix-word"), [sym("shl"), -1, 3]]]
        ]
    ], [sym("let*"), [
        [sym("ho"), sym("i64"), [sym("-"), sym("hw"), 2]],
        [sym("hlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ho")], 8]],
        [sym("port"), sym("i64"), [sym("sar"), sym("pw"), 3]],
        [sym("tmo_ms"), sym("i64"), [sym("sar"), sym("tw"), 3]]
    ], [
        sym("if"),
        [sym("or"), [sym("<"), sym("port"), 1], [sym(">"), sym("port"), 65535]],
        [sym("ret"), [sym("fix-word"), [sym("shl"), -1, 3]]]
    ], [sym("let"), [[sym("sa_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 32]]], [sym("salen"), sym("i64"), 0]], [sym("memset"), [sym("i64->ptr"), sym("sa_i")], 0, 28], [
        sym("let"),
        [[sym("ip4"), sym("i64"), [sym("call"), "rt_w2p_parse_ipv4", [sym("+"), sym("ho"), 16], sym("hlen")]]],
        [
            sym("if"),
            [sym(">="), sym("ip4"), 0],
            [
                sym("progn"),
                [sym("set!"), sym("salen"), 16],
                [sym("store"), sym("i16"), [sym("i64->ptr"), sym("sa_i")], 0, [sym("trunc"), sym("i16"), 2]],
                [
                    sym("store"),
                    sym("i8"),
                    [sym("i64->ptr"), sym("sa_i")],
                    2,
                    [sym("trunc"), sym("i8"), [sym("and"), [sym("shr"), sym("port"), 8], 255]]
                ],
                [
                    sym("store"),
                    sym("i8"),
                    [sym("i64->ptr"), sym("sa_i")],
                    3,
                    [sym("trunc"), sym("i8"), [sym("and"), sym("port"), 255]]
                ],
                [
                    sym("store"),
                    sym("i32"),
                    [sym("i64->ptr"), sym("sa_i")],
                    4,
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
                        [sym("+"), sym("ho"), 16],
                        sym("hlen"),
                        [sym("+"), sym("sa_i"), 8]
                    ],
                    0
                ],
                [
                    sym("progn"),
                    [sym("set!"), sym("salen"), 28],
                    [sym("store"), sym("i16"), [sym("i64->ptr"), sym("sa_i")], 0, [sym("trunc"), sym("i16"), 10]],
                    [
                        sym("store"),
                        sym("i8"),
                        [sym("i64->ptr"), sym("sa_i")],
                        2,
                        [sym("trunc"), sym("i8"), [sym("and"), [sym("shr"), sym("port"), 8], 255]]
                    ],
                    [
                        sym("store"),
                        sym("i8"),
                        [sym("i64->ptr"), sym("sa_i")],
                        3,
                        [sym("trunc"), sym("i8"), [sym("and"), sym("port"), 255]]
                    ]
                ],
                [sym("ret"), [sym("fix-word"), [sym("shl"), -1, 3]]]
            ]
        ]
    ], [
        sym("let*"),
        [
            [sym("th"), sym("i64"), [sym("sar"), sym("fw"), 3]],
            [sym("fd"), sym("i64"), [sym("call"), "rt_acr_tcp_fd_get", sym("th")]]
        ],
        [sym("if"), [sym("<"), sym("fd"), 0], [sym("ret"), [sym("fix-word"), [sym("shl"), -1, 3]]]],
        [
            sym("let"),
            [
                [sym("mvec"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 2048]]],
                [sym("iovs"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 512]]],
                [sym("cur"), sym("val"), sym("pkts_val")],
                [sym("total"), sym("i64"), 0],
                [sym("deadline"), sym("i64"), -1]
            ],
            [
                sym("while"),
                [sym("=="), [sym("and"), [sym("val->i64"), sym("cur")], 7], 1],
                [
                    sym("let"),
                    [[sym("scan"), sym("val"), sym("cur")], [sym("cnt"), sym("i64"), 0]],
                    [sym("memset"), [sym("i64->ptr"), sym("mvec")], 0, 2048],
                    [
                        sym("while"),
                        [
                            sym("and"),
                            [sym("<"), sym("cnt"), 32],
                            [sym("=="), [sym("and"), [sym("val->i64"), sym("scan")], 7], 1]
                        ],
                        [
                            sym("let*"),
                            [
                                [sym("cell"), sym("i64"), [sym("-"), [sym("val->i64"), sym("scan")], 1]],
                                [sym("hd"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("cell")], 8]],
                                [sym("hw2"), sym("i64"), [sym("val->i64"), sym("hd")]]
                            ],
                            [sym("if"), [sym("!="), [sym("and"), sym("hw2"), 7], 2], [sym("break")]],
                            [
                                sym("let"),
                                [
                                    [sym("doff"), sym("i64"), [sym("-"), sym("hw2"), 2]],
                                    [sym("mp"), sym("i64"), [sym("+"), sym("mvec"), [sym("shl"), sym("cnt"), 6]]],
                                    [sym("ip"), sym("i64"), [sym("+"), sym("iovs"), [sym("shl"), sym("cnt"), 4]]]
                                ],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ip")], 0, [sym("+"), sym("doff"), 16]],
                                [
                                    sym("store"),
                                    sym("i64"),
                                    [sym("i64->ptr"), sym("ip")],
                                    8,
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("doff")], 8]
                                ],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("mp")], 0, sym("sa_i")],
                                [
                                    sym("store"),
                                    sym("i32"),
                                    [sym("i64->ptr"), sym("mp")],
                                    8,
                                    [sym("trunc"), sym("i32"), sym("salen")]
                                ],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("mp")], 16, sym("ip")],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("mp")], 24, 1]
                            ],
                            [sym("set!"), sym("scan"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("cell")], 16]],
                            [sym("set!"), sym("cnt"), [sym("+"), sym("cnt"), 1]]
                        ]
                    ],
                    [sym("if"), [sym("=="), sym("cnt"), 0], [sym("break")]],
                    [
                        sym("let"),
                        [
                            [
                                sym("rc"),
                                sym("i64"),
                                [sym("call"), "rt_acr_sys_sendmmsg", sym("fd"), sym("mvec"), sym("cnt"), 16448]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("rc"), -38],
                            [
                                sym("let"),
                                [[sym("k"), sym("i64"), 0]],
                                [sym("set!"), sym("rc"), 0],
                                [
                                    sym("while"),
                                    [sym("<"), sym("k"), sym("cnt")],
                                    [
                                        sym("let*"),
                                        [
                                            [sym("ip"), sym("i64"), [sym("+"), sym("iovs"), [sym("shl"), sym("k"), 4]]],
                                            [
                                                sym("r"),
                                                sym("i64"),
                                                [sym("sys"), sym("sendto"), sym("fd"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ip")], 0], [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ip")], 8], 16448, sym("sa_i"), sym("salen")]
                                            ]
                                        ],
                                        [sym("if"), [sym("=="), sym("r"), -4], [sym("continue")]],
                                        [
                                            sym("if"),
                                            [sym("<"), sym("r"), 0],
                                            [
                                                sym("progn"),
                                                [sym("if"), [sym("=="), sym("k"), 0], [sym("set!"), sym("rc"), sym("r")]],
                                                [sym("break")]
                                            ]
                                        ],
                                        [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]],
                                        [sym("set!"), sym("rc"), sym("k")]
                                    ]
                                ]
                            ]
                        ],
                        [sym("if"), [sym("=="), sym("rc"), -4], [sym("continue")]],
                        [
                            sym("if"),
                            [sym("=="), sym("rc"), -11],
                            [
                                sym("progn"),
                                [sym("if"), [sym("=="), sym("tmo_ms"), 0], [sym("break")]],
                                [
                                    sym("let"),
                                    [[sym("wdl"), sym("i64"), -1]],
                                    [
                                        sym("if"),
                                        [sym(">"), sym("tmo_ms"), 0],
                                        [
                                            sym("let-mv"),
                                            [[sym("d2"), sym("i64")], [sym("w2"), sym("i64")]],
                                            [sym("call"), "rt_acr_net_wait_dl", sym("deadline"), sym("tmo_ms")],
                                            [sym("set!"), sym("deadline"), sym("d2")],
                                            [sym("set!"), sym("wdl"), sym("w2")]
                                        ]
                                    ],
                                    [sym("if"), [sym("and"), [sym(">"), sym("tmo_ms"), 0], [sym("<"), sym("wdl"), 0]], [sym("break")]],
                                    [
                                        sym("if"),
                                        [
                                            sym("<="),
                                            [sym("call"), "rt_acr_reactor_wait_fd_dl", sym("fd"), 4, sym("wdl"), [sym("+"), sym("th"), 1]],
                                            0
                                        ],
                                        [sym("break")]
                                    ]
                                ],
                                [sym("continue")]
                            ]
                        ],
                        [sym("if"), [sym("<="), sym("rc"), 0], [sym("break")]],
                        [sym("set!"), sym("total"), [sym("+"), sym("total"), sym("rc")]],
                        [
                            sym("let"),
                            [[sym("adv"), sym("i64"), 0]],
                            [
                                sym("while"),
                                [sym("<"), sym("adv"), sym("rc")],
                                [
                                    sym("set!"),
                                    sym("cur"),
                                    [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cur")], 1]], 16]
                                ],
                                [sym("set!"), sym("adv"), [sym("+"), sym("adv"), 1]]
                            ]
                        ]
                    ]
                ]
            ],
            [sym("call-void"), "rt_acr_tcp_fd_put", sym("th")],
            [sym("ret"), [sym("fix-word"), [sym("shl"), sym("total"), 3]]]
        ]
    ]]]]]]

# Emit Linux UDP_GRO setsockopt and UDP_SEGMENT (GSO) sendmsg routines with negative-errno fallback.
# local
def xa_acr_reactor_v6_udp_gso_routines():
    return [[
        sym("routine"),
        "rt_acr_udp_set_gro",
        [[sym("fd_val"), sym("val")], [sym("enable_val"), sym("val")]],
        sym("->"),
        [sym("val")],
        [sym("call-void"), "rt_w1s_chk_cap", 8],
        [
            sym("let"),
            [[sym("fw"), sym("i64"), [sym("val->i64"), sym("fd_val")]]],
            [
                sym("if"),
                [sym("!="), [sym("and"), sym("fw"), 7], 0],
                [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [None]]]
            ],
            [
                sym("let*"),
                [
                    [sym("th"), sym("i64"), [sym("sar"), sym("fw"), 3]],
                    [sym("fd"), sym("i64"), [sym("call"), "rt_acr_tcp_fd_get", sym("th")]]
                ],
                [sym("if"), [sym("<"), sym("fd"), 0], [sym("ret"), [None]]],
                [
                    sym("let"),
                    [[sym("opt_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8]]]],
                    [
                        sym("store"),
                        sym("i32"),
                        [sym("i64->ptr"), sym("opt_i")],
                        0,
                        [sym("trunc"), sym("i32"), [sym("if"), [sym("=="), [sym("val->i64"), sym("enable_val")], 7], 0, 1]]
                    ],
                    [
                        sym("let"),
                        [[sym("rc"), sym("i64"), [sym("sys"), sym("setsockopt"), sym("fd"), 17, 104, sym("opt_i"), 4]]],
                        [sym("call-void"), "rt_acr_tcp_fd_put", sym("th")],
                        [sym("ret"), [sym("if"), [sym("=="), sym("rc"), 0], [sym("true")], [None]]]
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
    ], sym("->"), [sym("val")], [sym("call-void"), "rt_w1s_chk_cap", 8], [sym("let"), [
        [sym("fw"), sym("i64"), [sym("val->i64"), sym("fd_val")]],
        [sym("hw"), sym("i64"), [sym("val->i64"), sym("host_str")]],
        [sym("pw"), sym("i64"), [sym("val->i64"), sym("port_val")]],
        [sym("dw"), sym("i64"), [sym("val->i64"), sym("data_str")]],
        [sym("sw"), sym("i64"), [sym("val->i64"), sym("seg_val")]],
        [sym("tw"), sym("i64"), [sym("val->i64"), sym("timeout_ms_val")]]
    ], [
        sym("if"),
        [
            sym("or"),
            [sym("!="), [sym("and"), sym("fw"), 7], 0],
            [sym("!="), [sym("and"), sym("pw"), 7], 0],
            [sym("!="), [sym("and"), sym("sw"), 7], 0],
            [sym("!="), [sym("and"), sym("tw"), 7], 0]
        ],
        [
            sym("progn"),
            [sym("call-void"), "rt_err_not_num"],
            [sym("ret"), [sym("fix-word"), [sym("shl"), -1, 3]]]
        ]
    ], [
        sym("if"),
        [sym("or"), [sym("!="), [sym("and"), sym("hw"), 7], 2], [sym("!="), [sym("and"), sym("dw"), 7], 2]],
        [
            sym("progn"),
            [sym("call-void"), "rt_err_not_str"],
            [sym("ret"), [sym("fix-word"), [sym("shl"), -1, 3]]]
        ]
    ], [
        sym("let*"),
        [
            [sym("ho"), sym("i64"), [sym("-"), sym("hw"), 2]],
            [sym("hlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ho")], 8]],
            [sym("port"), sym("i64"), [sym("sar"), sym("pw"), 3]],
            [sym("seg_sz"), sym("i64"), [sym("sar"), sym("sw"), 3]],
            [sym("tmo_ms"), sym("i64"), [sym("sar"), sym("tw"), 3]]
        ],
        [
            sym("if"),
            [
                sym("or"),
                [sym("<"), sym("port"), 1],
                [sym(">"), sym("port"), 65535],
                [sym("<"), sym("seg_sz"), 1],
                [sym(">"), sym("seg_sz"), 65507]
            ],
            [sym("ret"), [sym("fix-word"), [sym("shl"), -22, 3]]]
        ],
        [
            sym("let"),
            [[sym("sa_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 32]]], [sym("salen"), sym("i64"), 0]],
            [sym("memset"), [sym("i64->ptr"), sym("sa_i")], 0, 28],
            [
                sym("let"),
                [[sym("ip4"), sym("i64"), [sym("call"), "rt_w2p_parse_ipv4", [sym("+"), sym("ho"), 16], sym("hlen")]]],
                [
                    sym("if"),
                    [sym(">="), sym("ip4"), 0],
                    [
                        sym("progn"),
                        [sym("set!"), sym("salen"), 16],
                        [sym("store"), sym("i16"), [sym("i64->ptr"), sym("sa_i")], 0, [sym("trunc"), sym("i16"), 2]],
                        [
                            sym("store"),
                            sym("i8"),
                            [sym("i64->ptr"), sym("sa_i")],
                            2,
                            [sym("trunc"), sym("i8"), [sym("and"), [sym("shr"), sym("port"), 8], 255]]
                        ],
                        [
                            sym("store"),
                            sym("i8"),
                            [sym("i64->ptr"), sym("sa_i")],
                            3,
                            [sym("trunc"), sym("i8"), [sym("and"), sym("port"), 255]]
                        ],
                        [
                            sym("store"),
                            sym("i32"),
                            [sym("i64->ptr"), sym("sa_i")],
                            4,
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
                                [sym("+"), sym("ho"), 16],
                                sym("hlen"),
                                [sym("+"), sym("sa_i"), 8]
                            ],
                            0
                        ],
                        [
                            sym("progn"),
                            [sym("set!"), sym("salen"), 28],
                            [sym("store"), sym("i16"), [sym("i64->ptr"), sym("sa_i")], 0, [sym("trunc"), sym("i16"), 10]],
                            [
                                sym("store"),
                                sym("i8"),
                                [sym("i64->ptr"), sym("sa_i")],
                                2,
                                [sym("trunc"), sym("i8"), [sym("and"), [sym("shr"), sym("port"), 8], 255]]
                            ],
                            [
                                sym("store"),
                                sym("i8"),
                                [sym("i64->ptr"), sym("sa_i")],
                                3,
                                [sym("trunc"), sym("i8"), [sym("and"), sym("port"), 255]]
                            ]
                        ],
                        [sym("ret"), [sym("fix-word"), [sym("shl"), -22, 3]]]
                    ]
                ]
            ],
            [
                sym("let*"),
                [
                    [sym("th"), sym("i64"), [sym("sar"), sym("fw"), 3]],
                    [sym("fd"), sym("i64"), [sym("call"), "rt_acr_tcp_fd_get", sym("th")]]
                ],
                [sym("if"), [sym("<"), sym("fd"), 0], [sym("ret"), [sym("fix-word"), [sym("shl"), -9, 3]]]],
                [
                    sym("let"),
                    [
                        [sym("mh"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 64]]],
                        [sym("iov"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 16]]],
                        [sym("cmsg"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 32]]],
                        [sym("deadline"), sym("i64"), -1],
                        [sym("rc"), sym("i64"), -1]
                    ],
                    [
                        sym("while"),
                        [sym("=="), 1, 1],
                        [
                            sym("let*"),
                            [
                                [sym("doff"), sym("i64"), [sym("-"), [sym("val->i64"), sym("data_str")], 2]],
                                [sym("dlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("doff")], 8]]
                            ],
                            [
                                sym("if"),
                                [sym("<="), sym("dlen"), 0],
                                [sym("progn"), [sym("set!"), sym("rc"), 0], [sym("break")]]
                            ],
                            [sym("memset"), [sym("i64->ptr"), sym("mh")], 0, 56],
                            [sym("memset"), [sym("i64->ptr"), sym("cmsg")], 0, 24],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("iov")], 0, [sym("+"), sym("doff"), 16]],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("iov")], 8, sym("dlen")],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cmsg")], 0, 18],
                            [sym("store"), sym("i32"), [sym("i64->ptr"), sym("cmsg")], 8, [sym("trunc"), sym("i32"), 17]],
                            [sym("store"), sym("i32"), [sym("i64->ptr"), sym("cmsg")], 12, [sym("trunc"), sym("i32"), 103]],
                            [
                                sym("store"),
                                sym("i16"),
                                [sym("i64->ptr"), sym("cmsg")],
                                16,
                                [sym("trunc"), sym("i16"), sym("seg_sz")]
                            ],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("mh")], 0, sym("sa_i")],
                            [
                                sym("store"),
                                sym("i32"),
                                [sym("i64->ptr"), sym("mh")],
                                8,
                                [sym("trunc"), sym("i32"), sym("salen")]
                            ],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("mh")], 16, sym("iov")],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("mh")], 24, 1],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("mh")], 32, sym("cmsg")],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("mh")], 40, 24],
                            [sym("set!"), sym("rc"), [sym("call"), "rt_acr_sys_sendmsg", sym("fd"), sym("mh"), 16448]]
                        ],
                        [sym("if"), [sym("=="), sym("rc"), -4], [sym("continue")]],
                        [sym("if"), [sym("!="), sym("rc"), -11], [sym("break")]],
                        [sym("if"), [sym("=="), sym("tmo_ms"), 0], [sym("break")]],
                        [
                            sym("let"),
                            [[sym("wdl"), sym("i64"), -1]],
                            [
                                sym("if"),
                                [sym(">"), sym("tmo_ms"), 0],
                                [
                                    sym("let-mv"),
                                    [[sym("d2"), sym("i64")], [sym("w2"), sym("i64")]],
                                    [sym("call"), "rt_acr_net_wait_dl", sym("deadline"), sym("tmo_ms")],
                                    [sym("set!"), sym("deadline"), sym("d2")],
                                    [sym("set!"), sym("wdl"), sym("w2")]
                                ]
                            ],
                            [sym("if"), [sym("and"), [sym(">"), sym("tmo_ms"), 0], [sym("<"), sym("wdl"), 0]], [sym("break")]],
                            [
                                sym("if"),
                                [
                                    sym("<="),
                                    [sym("call"), "rt_acr_reactor_wait_fd_dl", sym("fd"), 4, sym("wdl"), [sym("+"), sym("th"), 1]],
                                    0
                                ],
                                [sym("break")]
                            ]
                        ]
                    ],
                    [sym("call-void"), "rt_acr_tcp_fd_put", sym("th")],
                    [sym("ret"), [sym("fix-word"), [sym("shl"), sym("rc"), 3]]]
                ]
            ]
        ]
    ]]]]

# Emit Linux UDP_GRO recvmsg routine and segment-splitting helper sharing the 64 KiB slab cache.
# local
def xa_acr_reactor_v6_udp_gro_routines():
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
                        [sym("zext"), sym("i64"), [sym("load"), sym("i16"), [sym("i64->ptr"), sym("sa")], 0]],
                        65535
                    ]
                ],
                [
                    sym("pport"),
                    sym("i64"),
                    [
                        sym("or"),
                        [
                            sym("shl"),
                            [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("sa")], 2]],
                            8
                        ],
                        [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("sa")], 3]]
                    ]
                ],
                [
                    sym("peer_ip"),
                    sym("val"),
                    [
                        sym("if"),
                        [sym("=="), sym("fam"), 2],
                        [sym("call"), "rt_acr_fmt_ipv4", [sym("+"), sym("sa"), 4]],
                        [
                            sym("if"),
                            [sym("=="), sym("fam"), 10],
                            [sym("call"), "rt_acr_fmt_ipv6", [sym("+"), sym("sa"), 8]],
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
                        [sym("call"), "rt_b_cons", [sym("fix-word"), [sym("shl"), sym("pport"), 3]], [None]]
                    ]
                ],
                [
                    sym("seg"),
                    sym("i64"),
                    [
                        sym("if"),
                        [sym("and"), [sym(">"), sym("gso"), 0], [sym("<"), sym("gso"), sym("n")]],
                        sym("gso"),
                        sym("n")
                    ]
                ],
                [
                    sym("nsegs"),
                    sym("i64"),
                    [sym("sdiv"), [sym("+"), sym("n"), [sym("-"), sym("seg"), 1]], sym("seg")]
                ],
                [sym("idx"), sym("i64"), [sym("-"), sym("nsegs"), 1]],
                [sym("acc"), sym("val"), [None]]
            ],
            [
                sym("while"),
                [sym(">="), sym("idx"), 0],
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
                                [sym("=="), sym("slen"), 0],
                                [sym("data"), "acr_d_reactor_empty"],
                                [sym("call"), "rt_w1s_str_from_buf", [sym("+"), sym("buf"), sym("off")], sym("slen")]
                            ]
                        ],
                        [sym("item"), sym("val"), [sym("call"), "rt_b_cons", sym("payload"), sym("tail")]]
                    ],
                    [sym("set!"), sym("acc"), [sym("call"), "rt_b_cons", sym("item"), sym("acc")]]
                ],
                [sym("set!"), sym("idx"), [sym("-"), sym("idx"), 1]]
            ],
            [sym("ret"), sym("acc")]
        ]
    ], [sym("routine"), "rt_acr_udp_recv_gro", [
        [sym("fd_val"), sym("val")],
        [sym("max_bytes_val"), sym("val")],
        [sym("timeout_ms_val"), sym("val")]
    ], sym("->"), [sym("val")], [sym("call-void"), "rt_w1s_chk_cap", 8], [sym("let"), [
        [sym("fw"), sym("i64"), [sym("val->i64"), sym("fd_val")]],
        [sym("mw"), sym("i64"), [sym("val->i64"), sym("max_bytes_val")]],
        [sym("tw"), sym("i64"), [sym("val->i64"), sym("timeout_ms_val")]]
    ], [
        sym("if"),
        [
            sym("or"),
            [sym("!="), [sym("and"), sym("fw"), 7], 0],
            [sym("!="), [sym("and"), sym("mw"), 7], 0],
            [sym("!="), [sym("and"), sym("tw"), 7], 0]
        ],
        [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [None]]]
    ], [sym("let"), [
        [sym("max_b"), sym("i64"), [sym("sar"), sym("mw"), 3]],
        [sym("tmo_ms"), sym("i64"), [sym("sar"), sym("tw"), 3]]
    ], [
        sym("if"),
        [sym("or"), [sym("<="), sym("max_b"), 0], [sym(">"), sym("max_b"), 65535]],
        [sym("set!"), sym("max_b"), [sym("if"), [sym("<="), sym("max_b"), 0], 0, 65535]]
    ], [sym("if"), [sym("=="), sym("max_b"), 0], [sym("ret"), [None]]], [sym("let*"), [
        [sym("th"), sym("i64"), [sym("sar"), sym("fw"), 3]],
        [sym("fd"), sym("i64"), [sym("call"), "rt_acr_tcp_fd_get", sym("th")]]
    ], [sym("if"), [sym("<"), sym("fd"), 0], [sym("ret"), [None]]], [sym("let"), [
        [sym("slab"), sym("i64"), 0],
        [sym("cbase"), sym("i64"), [sym("sym-addr"), "acr_udp_batch_cache"]],
        [sym("s"), sym("i64"), 0]
    ], [
        sym("while"),
        [sym("and"), [sym("<"), sym("s"), 4], [sym("=="), sym("slab"), 0]],
        [
            sym("let"),
            [
                [
                    sym("p"),
                    sym("i64"),
                    [
                        sym("xchg"),
                        sym("i64"),
                        [sym("i64->ptr"), [sym("+"), sym("cbase"), [sym("shl"), sym("s"), 3]]],
                        0,
                        0
                    ]
                ]
            ],
            [sym("if"), [sym("!="), sym("p"), 0], [sym("set!"), sym("slab"), sym("p")]]
        ],
        [sym("set!"), sym("s"), [sym("+"), sym("s"), 1]]
    ], [
        sym("if"),
        [sym("=="), sym("slab"), 0],
        [sym("set!"), sym("slab"), [sym("sys"), sym("mmap"), 0, 69632, 3, 34, -1, 0]]
    ], [
        sym("if"),
        [sym("or"), [sym("<="), sym("slab"), 0], [sym("u>"), sym("slab"), -4096]],
        [sym("progn"), [sym("call-void"), "rt_acr_tcp_fd_put", sym("th")], [sym("ret"), [None]]]
    ], [
        sym("let"),
        [
            [sym("mh"), sym("i64"), sym("slab")],
            [sym("iov"), sym("i64"), [sym("+"), sym("slab"), 64]],
            [sym("sa"), sym("i64"), [sym("+"), sym("slab"), 80]],
            [sym("cmsg"), sym("i64"), [sym("+"), sym("slab"), 112]],
            [sym("buf"), sym("i64"), [sym("+"), sym("slab"), 256]],
            [sym("alen_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8]]],
            [sym("deadline"), sym("i64"), -1],
            [sym("rc"), sym("i64"), -1]
        ],
        [
            sym("while"),
            [sym("=="), 1, 1],
            [sym("memset"), [sym("i64->ptr"), sym("mh")], 0, 56],
            [sym("memset"), [sym("i64->ptr"), sym("sa")], 0, 32],
            [sym("memset"), [sym("i64->ptr"), sym("cmsg")], 0, 128],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("iov")], 0, sym("buf")],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("iov")], 8, sym("max_b")],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("mh")], 0, sym("sa")],
            [sym("store"), sym("i32"), [sym("i64->ptr"), sym("mh")], 8, [sym("trunc"), sym("i32"), 32]],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("mh")], 16, sym("iov")],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("mh")], 24, 1],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("mh")], 32, sym("cmsg")],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("mh")], 40, 128],
            [sym("set!"), sym("rc"), [sym("call"), "rt_acr_sys_recvmsg", sym("fd"), sym("mh"), 64]],
            [
                sym("if"),
                [sym("=="), sym("rc"), -38],
                [
                    sym("progn"),
                    [sym("store"), sym("i32"), [sym("i64->ptr"), sym("alen_i")], 0, [sym("trunc"), sym("i32"), 32]],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("mh")], 40, 0],
                    [
                        sym("set!"),
                        sym("rc"),
                        [sym("sys"), sym("recvfrom"), sym("fd"), sym("buf"), sym("max_b"), 64, sym("sa"), sym("alen_i")]
                    ]
                ]
            ],
            [sym("if"), [sym("=="), sym("rc"), -4], [sym("continue")]],
            [sym("if"), [sym("!="), sym("rc"), -11], [sym("break")]],
            [sym("if"), [sym("=="), sym("tmo_ms"), 0], [sym("break")]],
            [
                sym("let"),
                [[sym("wdl"), sym("i64"), -1]],
                [
                    sym("if"),
                    [sym(">"), sym("tmo_ms"), 0],
                    [
                        sym("let-mv"),
                        [[sym("d2"), sym("i64")], [sym("w2"), sym("i64")]],
                        [sym("call"), "rt_acr_net_wait_dl", sym("deadline"), sym("tmo_ms")],
                        [sym("set!"), sym("deadline"), sym("d2")],
                        [sym("set!"), sym("wdl"), sym("w2")]
                    ]
                ],
                [sym("if"), [sym("and"), [sym(">"), sym("tmo_ms"), 0], [sym("<"), sym("wdl"), 0]], [sym("break")]],
                [
                    sym("if"),
                    [
                        sym("<="),
                        [sym("call"), "rt_acr_reactor_wait_fd_dl", sym("fd"), 1, sym("wdl"), [sym("+"), sym("th"), 1]],
                        0
                    ],
                    [sym("break")]
                ]
            ]
        ],
        [sym("call-void"), "rt_acr_tcp_fd_put", sym("th")],
        [
            sym("let"),
            [[sym("res"), sym("val"), [None]]],
            [
                sym("if"),
                [sym(">"), sym("rc"), 0],
                [
                    sym("let"),
                    [
                        [sym("clen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("mh")], 40]],
                        [
                            sym("mflags"),
                            sym("i64"),
                            [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("mh")], 48]]
                        ],
                        [sym("pos"), sym("i64"), 0],
                        [sym("gso"), sym("i64"), 0],
                        [sym("eff_rc"), sym("i64"), sym("rc")]
                    ],
                    [sym("if"), [sym(">"), sym("clen"), 128], [sym("set!"), sym("clen"), 128]],
                    [
                        sym("while"),
                        [sym("<="), [sym("+"), sym("pos"), 16], sym("clen")],
                        [
                            sym("let"),
                            [
                                [
                                    sym("cl"),
                                    sym("i64"),
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cmsg"), sym("pos")]], 0]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("or"), [sym("<"), sym("cl"), 16], [sym(">"), [sym("+"), sym("pos"), sym("cl")], sym("clen")]],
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
                                            [sym("load"), sym("i32"), [sym("i64->ptr"), [sym("+"), sym("cmsg"), sym("pos")]], 8]
                                        ]
                                    ],
                                    [
                                        sym("typ"),
                                        sym("i64"),
                                        [
                                            sym("zext"),
                                            sym("i64"),
                                            [sym("load"), sym("i32"), [sym("i64->ptr"), [sym("+"), sym("cmsg"), sym("pos")]], 12]
                                        ]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("and"), [sym("=="), sym("lvl"), 17], [sym("=="), sym("typ"), 104], [sym(">="), sym("cl"), 18]],
                                    [
                                        sym("set!"),
                                        sym("gso"),
                                        [
                                            sym("and"),
                                            [sym("zext"), sym("i64"), [sym("load"), sym("i16"), [sym("i64->ptr"), [sym("+"), sym("cmsg"), sym("pos")]], 16]],
                                            65535
                                        ]
                                    ]
                                ]
                            ],
                            [sym("set!"), sym("pos"), [sym("+"), sym("pos"), [sym("and"), [sym("+"), sym("cl"), 7], -8]]]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("!="), [sym("and"), sym("mflags"), 32], 0],
                        [
                            sym("set!"),
                            sym("eff_rc"),
                            [
                                sym("if"),
                                [sym(">"), sym("gso"), 0],
                                [sym("*"), [sym("sdiv"), sym("rc"), sym("gso")], sym("gso")],
                                0
                            ]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym(">"), sym("eff_rc"), 0],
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
                [[sym("kept"), sym("i64"), 0], [sym("k"), sym("i64"), 0]],
                [
                    sym("while"),
                    [sym("and"), [sym("<"), sym("k"), 4], [sym("=="), sym("kept"), 0]],
                    [
                        sym("let-mv"),
                        [[sym("_o"), sym("i64")], [sym("ok"), sym("b1")]],
                        [
                            sym("cas"),
                            sym("i64"),
                            [sym("i64->ptr"), [sym("+"), sym("cbase"), [sym("shl"), sym("k"), 3]]],
                            0,
                            0,
                            sym("slab")
                        ],
                        [sym("if"), sym("ok"), [sym("set!"), sym("kept"), 1]]
                    ],
                    [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]
                ],
                [sym("if"), [sym("=="), sym("kept"), 0], [sym("sys-void"), sym("munmap"), sym("slab"), 69632]]
            ],
            [sym("ret"), sym("res")]
        ]
    ]]]]]]]

# Return Alien-S v2 routines for IPv6 parsing/formatting, IPv6 TCP, and non-blocking UDP.
def xa_acr_reactor_v6_udp_routines():
    return xa_acr_reactor_concat(
        [
            xa_acr_reactor_v6_parse_routines(),
            xa_acr_reactor_v6_fmt_routines(),
            xa_acr_reactor_v6_udp_bind_routines(),
            xa_acr_reactor_v6_udp_io_routines(),
            xa_acr_reactor_v6_udp_recv_batch_routine(),
            xa_acr_reactor_v6_udp_send_batch_routine(),
            xa_acr_reactor_v6_udp_gso_routines(),
            xa_acr_reactor_v6_udp_gro_routines()
        ]
    )

