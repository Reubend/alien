// [Alien pure view (rust) | 28 fns, 0 structs | 0 effectful]

/// Emit the nofollow lstat helper and Unix-domain listen.
// local
fn xa_acr_reactor_unix_listen_routines() -> Val {
    vec![vec![sym("routine"), "rt_acr_ux_lstat", vec![vec![sym("cpath"), sym("i64")], vec![sym("out_i"), sym("i64")]], sym("->"), vec![sym("i64")], vec![sym("attrs"), sym("noguard")], vec![
        sym("impl"),
        vec![
            sym("android"),
            vec![
                sym("let"),
                vec![vec![sym("buf"), sym("ptr"), vec![sym("alloca"), 256]]],
                vec![sym("memset"), sym("buf"), 0, 256],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("rc"),
                            sym("i64"),
                            vec![sym("sys"), sym("newfstatat"), -100, sym("cpath"), vec![sym("ptr->i64"), sym("buf")], 256]
                        ]
                    ],
                    vec![sym("if"), vec![sym("!="), sym("rc"), 0], vec![sym("ret"), sym("rc")]],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("st_dev"), sym("i64"), vec![sym("load"), sym("i64"), sym("buf"), 0]],
                            vec![
                                sym("maj"),
                                sym("i64"),
                                vec![
                                    sym("or"),
                                    vec![sym("and"), vec![sym("shr"), sym("st_dev"), 8], 4095],
                                    vec![sym("and"), vec![sym("shr"), sym("st_dev"), 32], 4294963200]
                                ]
                            ],
                            vec![
                                sym("min"),
                                sym("i64"),
                                vec![
                                    sym("or"),
                                    vec![sym("and"), sym("st_dev"), 255],
                                    vec![sym("and"), vec![sym("shr"), sym("st_dev"), 12], 4294967040]
                                ]
                            ],
                            vec![
                                sym("mode"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    vec![sym("=="), vec![sym("arch-id")], 0],
                                    vec![
                                        sym("and"),
                                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("buf"), 24]],
                                        4294967295
                                    ],
                                    vec![
                                        sym("and"),
                                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("buf"), 16]],
                                        4294967295
                                    ]
                                ]
                            ]
                        ],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("out_i")], 0, sym("mode")],
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![sym("i64->ptr"), sym("out_i")],
                            24,
                            vec![sym("load"), sym("i64"), sym("buf"), 8]
                        ],
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![sym("i64->ptr"), sym("out_i")],
                            32,
                            vec![sym("or"), vec![sym("shl"), sym("maj"), 32], sym("min")]
                        ],
                        vec![sym("ret"), 0]
                    ]
                ]
            ]
        ],
        vec![
            sym("portable"),
            vec![
                sym("let"),
                vec![vec![sym("buf"), sym("ptr"), vec![sym("alloca"), 256]]],
                vec![sym("memset"), sym("buf"), 0, 256],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("rc"),
                            sym("i64"),
                            vec![sym("sys"), sym("statx"), -100, sym("cpath"), 2304, 2047, vec![sym("ptr->i64"), sym("buf")]]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("rc"), 0],
                        vec![
                            sym("progn"),
                            vec![
                                sym("store"),
                                sym("i64"),
                                vec![sym("i64->ptr"), sym("out_i")],
                                0,
                                vec![
                                    sym("and"),
                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i16"), sym("buf"), 28]],
                                    65535
                                ]
                            ],
                            vec![
                                sym("store"),
                                sym("i64"),
                                vec![sym("i64->ptr"), sym("out_i")],
                                24,
                                vec![sym("load"), sym("i64"), sym("buf"), 32]
                            ],
                            vec![
                                sym("store"),
                                sym("i64"),
                                vec![sym("i64->ptr"), sym("out_i")],
                                32,
                                vec![
                                    sym("or"),
                                    vec![sym("shl"), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("buf"), 136]], 32],
                                    vec![
                                        sym("and"),
                                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("buf"), 140]],
                                        4294967295
                                    ]
                                ]
                            ],
                            vec![sym("ret"), 0]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("or"), vec![sym("=="), sym("rc"), -38], vec![sym("=="), sym("rc"), -1]],
                        vec![
                            sym("progn"),
                            vec![sym("memset"), sym("buf"), 0, 256],
                            vec![
                                sym("set!"),
                                sym("rc"),
                                vec![sym("sys"), sym("newfstatat"), -100, sym("cpath"), vec![sym("ptr->i64"), sym("buf")], 256]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("rc"), 0],
                                vec![
                                    sym("let*"),
                                    vec![
                                        vec![sym("st_dev"), sym("i64"), vec![sym("load"), sym("i64"), sym("buf"), 0]],
                                        vec![
                                            sym("maj"),
                                            sym("i64"),
                                            vec![
                                                sym("or"),
                                                vec![sym("and"), vec![sym("shr"), sym("st_dev"), 8], 4095],
                                                vec![sym("and"), vec![sym("shr"), sym("st_dev"), 32], 4294963200]
                                            ]
                                        ],
                                        vec![
                                            sym("min"),
                                            sym("i64"),
                                            vec![
                                                sym("or"),
                                                vec![sym("and"), sym("st_dev"), 255],
                                                vec![sym("and"), vec![sym("shr"), sym("st_dev"), 12], 4294967040]
                                            ]
                                        ],
                                        vec![
                                            sym("mode"),
                                            sym("i64"),
                                            vec![
                                                sym("if"),
                                                vec![sym("=="), vec![sym("arch-id")], 0],
                                                vec![
                                                    sym("and"),
                                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("buf"), 24]],
                                                    4294967295
                                                ],
                                                vec![
                                                    sym("and"),
                                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("buf"), 16]],
                                                    4294967295
                                                ]
                                            ]
                                        ]
                                    ],
                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("out_i")], 0, sym("mode")],
                                    vec![
                                        sym("store"),
                                        sym("i64"),
                                        vec![sym("i64->ptr"), sym("out_i")],
                                        24,
                                        vec![sym("load"), sym("i64"), sym("buf"), 8]
                                    ],
                                    vec![
                                        sym("store"),
                                        sym("i64"),
                                        vec![sym("i64->ptr"), sym("out_i")],
                                        32,
                                        vec![sym("or"), vec![sym("shl"), sym("maj"), 32], sym("min")]
                                    ],
                                    vec![sym("ret"), 0]
                                ]
                            ]
                        ]
                    ],
                    vec![sym("ret"), sym("rc")]
                ]
            ]
        ]
    ]], vec![sym("routine"), "rt_acr_unix_listen", vec![vec![sym("path"), sym("val")]], sym("->"), vec![sym("val")], vec![sym("call-void"), "rt_w1s_ux_sb_chk"], vec![
        sym("let"),
        vec![vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("path")]]],
        vec![
            sym("if"),
            vec![sym("!="), vec![sym("and"), sym("w"), 7], 2],
            vec![sym("progn"), vec![sym("call-void"), "rt_err_not_str"], vec![sym("ret"), vec![None]]]
        ],
        vec![
            sym("let"),
            vec![
                vec![
                    sym("slen"),
                    sym("i64"),
                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("w"), 2]], 8]
                ]
            ],
            vec![
                sym("if"),
                vec![sym("or"), vec![sym("<"), sym("slen"), 1], vec![sym(">"), sym("slen"), 107]],
                vec![sym("ret"), vec![None]]
            ],
            vec![sym("call-void"), "rt_w1s_str_check_no_nul", sym("path")],
            vec![
                sym("let"),
                vec![vec![sym("sfd"), sym("i64"), vec![sym("sys"), sym("socket"), 1, 526337, 0]]],
                vec![sym("if"), vec![sym("<"), sym("sfd"), 0], vec![sym("ret"), vec![None]]],
                vec![
                    sym("if"),
                    vec![sym("u>="), sym("sfd"), 4096],
                    vec![sym("progn"), vec![sym("sys-void"), sym("close"), sym("sfd")], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("sa"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 112]]],
                        vec![sym("st_i"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 48]]]
                    ],
                    vec![sym("call-void"), "rt_w1s_fill_sockaddr", sym("sa"), sym("path")],
                    vec![
                        sym("let"),
                        vec![vec![sym("path_cstr"), sym("i64"), vec![sym("+"), sym("sa"), 2]]],
                        vec![
                            sym("if"),
                            vec![sym("<"), vec![sym("sys"), sym("bind"), sym("sfd"), sym("sa"), 110], 0],
                            vec![sym("progn"), vec![sym("sys-void"), sym("close"), sym("sfd")], vec![sym("ret"), vec![None]]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("<"), vec![sym("call"), "rt_acr_ux_lstat", sym("path_cstr"), sym("st_i")], 0],
                            vec![sym("progn"), vec![sym("sys-void"), sym("close"), sym("sfd")], vec![sym("ret"), vec![None]]]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("mode"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("st_i")], 0]],
                                vec![sym("ino"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("st_i")], 24]],
                                vec![sym("dev"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("st_i")], 32]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("!="), vec![sym("and"), sym("mode"), 61440], 49152],
                                vec![sym("progn"), vec![sym("sys-void"), sym("close"), sym("sfd")], vec![sym("ret"), vec![None]]]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("or"),
                                    vec![sym("<"), vec![sym("sys"), sym("fchmodat"), -100, sym("path_cstr"), 384, 0], 0],
                                    vec![sym("<"), vec![sym("sys"), sym("listen"), sym("sfd"), 128], 0]
                                ],
                                vec![
                                    sym("progn"),
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), vec![sym("call"), "rt_acr_ux_lstat", sym("path_cstr"), sym("st_i")], 0],
                                        vec![
                                            sym("let"),
                                            vec![
                                                vec![
                                                    sym("cur_mode"),
                                                    sym("i64"),
                                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("st_i")], 0]
                                                ],
                                                vec![
                                                    sym("cur_ino"),
                                                    sym("i64"),
                                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("st_i")], 24]
                                                ],
                                                vec![
                                                    sym("cur_dev"),
                                                    sym("i64"),
                                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("st_i")], 32]
                                                ]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![
                                                    sym("and"),
                                                    vec![sym("=="), vec![sym("and"), sym("cur_mode"), 61440], 49152],
                                                    vec![sym("=="), sym("cur_ino"), sym("ino")],
                                                    vec![sym("=="), sym("cur_dev"), sym("dev")]
                                                ],
                                                vec![sym("sys-void"), sym("unlinkat"), -100, sym("path_cstr"), 0]
                                            ]
                                        ]
                                    ],
                                    vec![sym("sys-void"), sym("close"), sym("sfd")],
                                    vec![sym("ret"), vec![None]]
                                ]
                            ],
                            vec![
                                sym("let"),
                                vec![vec![sym("pub"), sym("val"), vec![sym("call"), "rt_w1s_ux_fd_publish", sym("sfd")]]],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), vec![sym("val->i64"), sym("pub")], 7],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), vec![sym("call"), "rt_acr_ux_lstat", sym("path_cstr"), sym("st_i")], 0],
                                        vec![
                                            sym("let"),
                                            vec![
                                                vec![
                                                    sym("cur_mode"),
                                                    sym("i64"),
                                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("st_i")], 0]
                                                ],
                                                vec![
                                                    sym("cur_ino"),
                                                    sym("i64"),
                                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("st_i")], 24]
                                                ],
                                                vec![
                                                    sym("cur_dev"),
                                                    sym("i64"),
                                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("st_i")], 32]
                                                ]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![
                                                    sym("and"),
                                                    vec![sym("=="), vec![sym("and"), sym("cur_mode"), 61440], 49152],
                                                    vec![sym("=="), sym("cur_ino"), sym("ino")],
                                                    vec![sym("=="), sym("cur_dev"), sym("dev")]
                                                ],
                                                vec![sym("sys-void"), sym("unlinkat"), -100, sym("path_cstr"), 0]
                                            ]
                                        ]
                                    ]
                                ],
                                vec![sym("ret"), sym("pub")]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]]]
}

/// Emit Unix-domain connect and accept.
// local
fn xa_acr_reactor_unix_connect_routines() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_acr_unix_connect",
            vec![vec![sym("path"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("call-void"), "rt_w1s_ux_sb_chk"],
            vec![
                sym("let"),
                vec![vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("path")]]],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("w"), 7], 2],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_str"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("slen"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("w"), 2]], 8]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("or"), vec![sym("<"), sym("slen"), 1], vec![sym(">"), sym("slen"), 107]],
                        vec![sym("ret"), vec![None]]
                    ],
                    vec![sym("call-void"), "rt_w1s_str_check_no_nul", sym("path")],
                    vec![
                        sym("let"),
                        vec![vec![sym("sfd"), sym("i64"), vec![sym("sys"), sym("socket"), 1, 526337, 0]]],
                        vec![sym("if"), vec![sym("<"), sym("sfd"), 0], vec![sym("ret"), vec![None]]],
                        vec![
                            sym("if"),
                            vec![sym("u>="), sym("sfd"), 4096],
                            vec![sym("progn"), vec![sym("sys-void"), sym("close"), sym("sfd")], vec![sym("ret"), vec![None]]]
                        ],
                        vec![
                            sym("let"),
                            vec![
                                vec![sym("sa"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 112]]],
                                vec![sym("retries"), sym("i64"), 0]
                            ],
                            vec![sym("call-void"), "rt_w1s_fill_sockaddr", sym("sa"), sym("path")],
                            vec![
                                sym("while"),
                                vec![sym("=="), 1, 1],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("rc"), sym("i64"), vec![sym("sys"), sym("connect"), sym("sfd"), sym("sa"), 110]]],
                                    vec![sym("if"), vec![sym("=="), sym("rc"), 0], vec![sym("break")]],
                                    vec![sym("if"), vec![sym("=="), sym("rc"), -4], vec![sym("continue")]],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), sym("rc"), -115],
                                        vec![
                                            sym("let"),
                                            vec![vec![sym("ev"), sym("i64"), vec![sym("call"), "rt_acr_reactor_wait_fd", sym("sfd"), 4, -1]]],
                                            vec![
                                                sym("if"),
                                                vec![sym("<="), sym("ev"), 0],
                                                vec![sym("progn"), vec![sym("sys-void"), sym("close"), sym("sfd")], vec![sym("ret"), vec![None]]]
                                            ],
                                            vec![
                                                sym("let"),
                                                vec![
                                                    vec![sym("so_err"), sym("ptr"), vec![sym("alloca"), 8]],
                                                    vec![sym("optlen"), sym("ptr"), vec![sym("alloca"), 8]]
                                                ],
                                                vec![sym("store"), sym("i32"), sym("so_err"), 0, vec![sym("trunc"), sym("i32"), 0]],
                                                vec![sym("store"), sym("i32"), sym("optlen"), 0, vec![sym("trunc"), sym("i32"), 4]],
                                                vec![
                                                    sym("impl"),
                                                    vec![
                                                        sym("apple"),
                                                        vec![
                                                            sym("if"),
                                                            vec![
                                                                sym("or"),
                                                                vec![
                                                                    sym("<"),
                                                                    vec![sym("call"), "rt_pal_getsockopt", sym("sfd"), 1, 4, vec![sym("ptr->i64"), sym("so_err")], vec![sym("ptr->i64"), sym("optlen")]],
                                                                    0
                                                                ],
                                                                vec![sym("!="), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("so_err"), 0]], 0]
                                                            ],
                                                            vec![sym("progn"), vec![sym("sys-void"), sym("close"), sym("sfd")], vec![sym("ret"), vec![None]]]
                                                        ]
                                                    ],
                                                    vec![
                                                        sym("portable"),
                                                        vec![
                                                            sym("if"),
                                                            vec![
                                                                sym("or"),
                                                                vec![
                                                                    sym("<"),
                                                                    vec![sym("sys"), sym("getsockopt"), sym("sfd"), 1, 4, vec![sym("ptr->i64"), sym("so_err")], vec![sym("ptr->i64"), sym("optlen")]],
                                                                    0
                                                                ],
                                                                vec![sym("!="), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("so_err"), 0]], 0]
                                                            ],
                                                            vec![sym("progn"), vec![sym("sys-void"), sym("close"), sym("sfd")], vec![sym("ret"), vec![None]]]
                                                        ]
                                                    ]
                                                ],
                                                vec![sym("break")]
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), sym("rc"), -11],
                                        vec![
                                            sym("progn"),
                                            vec![sym("set!"), sym("retries"), vec![sym("+"), sym("retries"), 1]],
                                            vec![
                                                sym("if"),
                                                vec![sym(">"), sym("retries"), 500],
                                                vec![sym("progn"), vec![sym("sys-void"), sym("close"), sym("sfd")], vec![sym("ret"), vec![None]]]
                                            ],
                                            vec![sym("call"), "rt_acr_reactor_wait_fd", sym("sfd"), 4, 10],
                                            vec![sym("continue")]
                                        ]
                                    ],
                                    vec![sym("sys-void"), sym("close"), sym("sfd")],
                                    vec![sym("ret"), vec![None]]
                                ]
                            ],
                            vec![sym("tailcall"), "rt_w1s_ux_fd_publish", sym("sfd")]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_unix_accept",
            vec![vec![sym("h"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("call-void"), "rt_w1s_ux_sb_chk"],
            vec![
                sym("let"),
                vec![vec![sym("hw"), sym("i64"), vec![sym("val->i64"), sym("h")]]],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("hw"), 7], 0],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("lfd"),
                            sym("i64"),
                            vec![sym("call"), "rt_w1s_ux_fd_get", vec![sym("sar"), sym("hw"), 3], 0]
                        ]
                    ],
                    vec![sym("if"), vec![sym("<"), sym("lfd"), 0], vec![sym("ret"), vec![None]]],
                    vec![
                        sym("let"),
                        vec![vec![sym("cfd"), sym("i64"), -1]],
                        vec![
                            sym("while"),
                            vec![sym("=="), 1, 1],
                            vec![sym("set!"), sym("cfd"), vec![sym("sys"), sym("accept4"), sym("lfd"), 0, 0, 526336]],
                            vec![sym("if"), vec![sym("=="), sym("cfd"), -4], vec![sym("continue")]],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("cfd"), -11],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("ev"),
                                            sym("i64"),
                                            vec![
                                                sym("call"),
                                                "rt_acr_reactor_wait_fd_key",
                                                sym("lfd"),
                                                1,
                                                -1,
                                                vec![sym("or"), vec![sym("shl"), 1, 62], vec![sym("+"), vec![sym("sar"), sym("hw"), 3], 1]]
                                            ]
                                        ]
                                    ],
                                    vec![sym("if"), vec![sym(">"), sym("ev"), 0], vec![sym("continue")]],
                                    vec![sym("set!"), sym("cfd"), -1],
                                    vec![sym("break")]
                                ]
                            ],
                            vec![sym("break")]
                        ],
                        vec![sym("call-void"), "rt_acr_reactor_del_fd", sym("lfd"), 1],
                        vec![sym("sys-void"), sym("close"), sym("lfd")],
                        vec![sym("if"), vec![sym("<"), sym("cfd"), 0], vec![sym("ret"), vec![None]]],
                        vec![sym("tailcall"), "rt_w1s_ux_fd_publish", sym("cfd")]
                    ]
                ]
            ]
        ]
    ]
}

/// Emit the shared non-blocking Unix-domain line reader.
// local
fn xa_acr_reactor_unix_read_routines() -> Val {
    vec![vec![sym("routine"), "rt_acr_ux_read_line_impl", vec![vec![sym("h"), sym("val")], vec![sym("max_b"), sym("i64")], vec![sym("tmo_ms"), sym("i64")]], sym("->"), vec![sym("val")], vec![sym("call-void"), "rt_w1s_ux_sb_chk"], vec![sym("let"), vec![vec![sym("hw"), sym("i64"), vec![sym("val->i64"), sym("h")]]], vec![
        sym("if"),
        vec![sym("!="), vec![sym("and"), sym("hw"), 7], 0],
        vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), vec![None]]]
    ], vec![sym("let"), vec![
        vec![
            sym("fd"),
            sym("i64"),
            vec![sym("call"), "rt_w1s_ux_fd_get", vec![sym("sar"), sym("hw"), 3], 0]
        ]
    ], vec![sym("if"), vec![sym("<"), sym("fd"), 0], vec![sym("ret"), vec![None]]], vec![sym("let"), vec![
        vec![sym("tc"), sym("i64"), vec![sym("tc-load"), sym("base")]],
        vec![sym("deadline"), sym("i64"), -1]
    ], vec![
        sym("store"),
        sym("i64"),
        vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 65520]],
        0,
        vec![sym("+"), sym("fd"), 1]
    ], vec![
        sym("if"),
        vec![sym(">="), sym("tmo_ms"), 0],
        vec![
            sym("let"),
            vec![vec![sym("now"), sym("i64"), vec![sym("call"), "rt_acr_now_ns"]]],
            vec![
                sym("if"),
                vec![sym("<"), sym("now"), 0],
                vec![
                    sym("progn"),
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 65520]], 0, 0],
                    vec![sym("sys-void"), sym("close"), sym("fd")],
                    vec![sym("ret"), vec![None]]
                ]
            ],
            vec![
                sym("let-mv"),
                vec![vec![sym("dl"), sym("i64")], vec![sym("ovf"), sym("b1")]],
                vec![sym("add-ovf"), sym("now"), vec![sym("*"), sym("tmo_ms"), 1000000]],
                vec![
                    sym("if"),
                    sym("ovf"),
                    vec![
                        sym("progn"),
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 65520]], 0, 0],
                        vec![sym("sys-void"), sym("close"), sym("fd")],
                        vec![sym("ret"), vec![None]]
                    ]
                ],
                vec![sym("set!"), sym("deadline"), sym("dl")]
            ]
        ]
    ], vec![sym("let*"), vec![
        vec![
            sym("cap"),
            sym("i64"),
            vec![sym("if"), vec![sym(">="), sym("tmo_ms"), 0], vec![sym("+"), sym("max_b"), 1], sym("max_b")]
        ],
        vec![sym("buf"), sym("i64"), vec![sym("call"), "rt_w1s_mmap_anon", sym("cap"), 1]]
    ], vec![
        sym("if"),
        vec![sym("<="), sym("buf"), 0],
        vec![
            sym("progn"),
            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 65520]], 0, 0],
            vec![sym("sys-void"), sym("close"), sym("fd")],
            vec![sym("ret"), vec![None]]
        ]
    ], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 88]], 0, sym("buf")], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 312]], 0, sym("cap")], vec![sym("let"), vec![
        vec![sym("n"), sym("i64"), 0],
        vec![sym("got"), sym("i64"), 0],
        vec![sym("failed"), sym("i64"), 0],
        vec![sym("peek_buf"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 4096]]]
    ], vec![
        sym("while"),
        vec![sym("=="), 1, 1],
        vec![
            sym("if"),
            vec![sym(">="), sym("deadline"), 0],
            vec![
                sym("let"),
                vec![vec![sym("left"), sym("i64"), vec![sym("-"), sym("deadline"), vec![sym("call"), "rt_acr_now_ns"]]]],
                vec![
                    sym("if"),
                    vec![sym("<="), sym("left"), 0],
                    vec![sym("progn"), vec![sym("set!"), sym("failed"), 1], vec![sym("break")]]
                ]
            ]
        ],
        vec![
            sym("if"),
            vec![sym("u>="), sym("n"), sym("cap")],
            vec![sym("progn"), vec![sym("set!"), sym("failed"), 1], vec![sym("break")]]
        ],
        vec![
            sym("let*"),
            vec![
                vec![sym("rem_cap"), sym("i64"), vec![sym("-"), sym("cap"), sym("n")]],
                vec![
                    sym("want"),
                    sym("i64"),
                    vec![sym("if"), vec![sym(">"), sym("rem_cap"), 4096], 4096, sym("rem_cap")]
                ],
                vec![
                    sym("rc"),
                    sym("i64"),
                    vec![sym("sys"), sym("recvfrom"), sym("fd"), sym("peek_buf"), sym("want"), 66, 0, 0]
                ]
            ],
            vec![sym("if"), vec![sym("=="), sym("rc"), -4], vec![sym("continue")]],
            vec![
                sym("if"),
                vec![sym("=="), sym("rc"), -11],
                vec![
                    sym("let"),
                    vec![vec![sym("wms"), sym("i64"), -1]],
                    vec![
                        sym("if"),
                        vec![sym(">="), sym("deadline"), 0],
                        vec![
                            sym("let"),
                            vec![vec![sym("left"), sym("i64"), vec![sym("-"), sym("deadline"), vec![sym("call"), "rt_acr_now_ns"]]]],
                            vec![
                                sym("if"),
                                vec![sym("<="), sym("left"), 0],
                                vec![sym("progn"), vec![sym("set!"), sym("failed"), 1], vec![sym("break")]]
                            ],
                            vec![sym("set!"), sym("wms"), vec![sym("sdiv"), vec![sym("+"), sym("left"), 999999], 1000000]],
                            vec![sym("if"), vec![sym("<"), sym("wms"), 1], vec![sym("set!"), sym("wms"), 1]]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("ev"),
                                sym("i64"),
                                vec![
                                    sym("call"),
                                    "rt_acr_reactor_wait_fd_key",
                                    sym("fd"),
                                    1,
                                    sym("wms"),
                                    vec![sym("or"), vec![sym("shl"), 1, 62], vec![sym("+"), vec![sym("sar"), sym("hw"), 3], 1]]
                                ]
                            ]
                        ],
                        vec![sym("if"), vec![sym(">"), sym("ev"), 0], vec![sym("continue")]],
                        vec![sym("set!"), sym("failed"), 1],
                        vec![sym("break")]
                    ]
                ]
            ],
            vec![
                sym("if"),
                vec![sym("<"), sym("rc"), 0],
                vec![sym("progn"), vec![sym("set!"), sym("failed"), 1], vec![sym("break")]]
            ],
            vec![
                sym("if"),
                vec![sym("=="), sym("rc"), 0],
                vec![
                    sym("progn"),
                    vec![sym("if"), vec![sym(">="), sym("deadline"), 0], vec![sym("set!"), sym("failed"), 1]],
                    vec![sym("break")]
                ]
            ],
            vec![
                sym("let"),
                vec![vec![sym("j"), sym("i64"), 0], vec![sym("found_nl"), sym("i64"), 0]],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("j"), sym("rc")],
                    vec![
                        sym("if"),
                        vec![
                            sym("=="),
                            vec![
                                sym("zext"),
                                sym("i64"),
                                vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("peek_buf")], sym("j")]
                            ],
                            10
                        ],
                        vec![sym("progn"), vec![sym("set!"), sym("found_nl"), 1], vec![sym("break")]]
                    ],
                    vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 1]]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("consume"),
                            sym("i64"),
                            vec![sym("if"), vec![sym("!="), sym("found_nl"), 0], vec![sym("+"), sym("j"), 1], sym("rc")]
                        ],
                        vec![sym("off"), sym("i64"), 0],
                        vec![sym("c_err"), sym("i64"), 0]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("off"), sym("consume")],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("crc"),
                                    sym("i64"),
                                    vec![
                                        sym("sys"),
                                        sym("recvfrom"),
                                        sym("fd"),
                                        vec![sym("+"), vec![sym("+"), sym("buf"), sym("n")], sym("off")],
                                        vec![sym("-"), sym("consume"), sym("off")],
                                        64,
                                        0,
                                        0
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("crc"), -4],
                                vec![
                                    sym("progn"),
                                    vec![
                                        sym("if"),
                                        vec![sym("and"), vec![sym(">="), sym("deadline"), 0], vec![sym("<="), vec![sym("-"), sym("deadline"), vec![sym("call"), "rt_acr_now_ns"]], 0]],
                                        vec![sym("progn"), vec![sym("set!"), sym("c_err"), 1], vec![sym("break")]]
                                    ],
                                    vec![sym("continue")]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("crc"), -11],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("wms"), sym("i64"), -1]],
                                    vec![
                                        sym("if"),
                                        vec![sym(">="), sym("deadline"), 0],
                                        vec![sym("let"), vec![vec![sym("left"), sym("i64"), vec![sym("-"), sym("deadline"), vec![sym("call"), "rt_acr_now_ns"]]]], vec![sym("if"), vec![sym("<="), sym("left"), 0], vec![sym("progn"), vec![sym("set!"), sym("c_err"), 1], vec![sym("break")]]], vec![sym("set!"), sym("wms"), vec![sym("sdiv"), vec![sym("+"), sym("left"), 999999], 1000000]], vec![sym("if"), vec![sym("<"), sym("wms"), 1], vec![sym("set!"), sym("wms"), 1]]]
                                    ],
                                    vec![
                                        sym("let"),
                                        vec![vec![sym("ev"), sym("i64"), vec![sym("call"), "rt_acr_reactor_wait_fd_key", sym("fd"), 1, sym("wms"), vec![sym("or"), vec![sym("shl"), 1, 62], vec![sym("+"), vec![sym("sar"), sym("hw"), 3], 1]]]]],
                                        vec![sym("if"), vec![sym(">"), sym("ev"), 0], vec![sym("continue")]],
                                        vec![sym("set!"), sym("c_err"), 1],
                                        vec![sym("break")]
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("<="), sym("crc"), 0],
                                vec![sym("progn"), vec![sym("set!"), sym("c_err"), 1], vec![sym("break")]]
                            ],
                            vec![sym("set!"), sym("off"), vec![sym("+"), sym("off"), sym("crc")]]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("c_err"), 0],
                        vec![sym("progn"), vec![sym("set!"), sym("failed"), 1], vec![sym("break")]]
                    ],
                    vec![sym("set!"), sym("got"), 1],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("found_nl"), 0],
                        vec![
                            sym("progn"),
                            vec![sym("set!"), sym("n"), vec![sym("+"), sym("n"), sym("j")]],
                            vec![sym("break")]
                        ]
                    ],
                    vec![sym("set!"), sym("n"), vec![sym("+"), sym("n"), sym("consume")]]
                ]
            ]
        ]
    ], vec![sym("call-void"), "rt_acr_reactor_del_fd", sym("fd"), 1], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 65520]], 0, 0], vec![sym("sys-void"), sym("close"), sym("fd")], vec![
        sym("if"),
        vec![sym("or"), vec![sym("!="), sym("failed"), 0], vec![sym("=="), sym("got"), 0]],
        vec![
            sym("progn"),
            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 88]], 0, 0],
            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 312]], 0, 0],
            vec![sym("sys-void"), sym("munmap"), sym("buf"), sym("cap")],
            vec![sym("ret"), vec![None]]
        ]
    ], vec![
        sym("if"),
        vec![
            sym("and"),
            vec![sym(">"), sym("n"), 0],
            vec![
                sym("=="),
                vec![
                    sym("zext"),
                    sym("i64"),
                    vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("buf")], vec![sym("-"), sym("n"), 1]]
                ],
                13
            ]
        ],
        vec![sym("set!"), sym("n"), vec![sym("-"), sym("n"), 1]]
    ], vec![
        sym("let"),
        vec![vec![sym("s"), sym("val"), vec![sym("call"), "rt_w1s_str_from_buf", sym("buf"), sym("n")]]],
        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 88]], 0, 0],
        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 312]], 0, 0],
        vec![sym("sys-void"), sym("munmap"), sym("buf"), sym("cap")],
        vec![sym("ret"), sym("s")]
    ]]]]]]]]
}

/// Emit the line-read entry points, the shared writer, write entry points and close.
// local
fn xa_acr_reactor_unix_write_routines() -> Val {
    vec![vec![
        sym("routine"),
        "rt_acr_unix_read_line",
        vec![vec![sym("h"), sym("val")]],
        sym("->"),
        vec![sym("val")],
        vec![sym("tailcall"), "rt_acr_ux_read_line_impl", sym("h"), 16777216, -1]
    ], vec![
        sym("routine"),
        "rt_acr_unix_read_line_bounded",
        vec![
            vec![sym("h"), sym("val")],
            vec![sym("max_bytes"), sym("val")],
            vec![sym("timeout_ms"), sym("val")]
        ],
        sym("->"),
        vec![sym("val")],
        vec![sym("call-void"), "rt_w1s_ux_sb_chk"],
        vec![
            sym("let"),
            vec![
                vec![sym("mw"), sym("i64"), vec![sym("val->i64"), sym("max_bytes")]],
                vec![sym("tw"), sym("i64"), vec![sym("val->i64"), sym("timeout_ms")]]
            ],
            vec![
                sym("if"),
                vec![
                    sym("or"),
                    vec![sym("!="), vec![sym("and"), sym("mw"), 7], 0],
                    vec![sym("!="), vec![sym("and"), sym("tw"), 7], 0]
                ],
                vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), vec![None]]]
            ],
            vec![
                sym("let"),
                vec![
                    vec![sym("mb"), sym("i64"), vec![sym("sar"), sym("mw"), 3]],
                    vec![sym("tm"), sym("i64"), vec![sym("sar"), sym("tw"), 3]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("<"), sym("mb"), 1],
                        vec![sym(">"), sym("mb"), 16777216],
                        vec![sym("<"), sym("tm"), 1],
                        vec![sym(">"), sym("tm"), 60000]
                    ],
                    vec![sym("progn"), vec![sym("call-void"), "rt_prim_oob"], vec![sym("ret"), vec![None]]]
                ],
                vec![sym("tailcall"), "rt_acr_ux_read_line_impl", sym("h"), sym("mb"), sym("tm")]
            ]
        ]
    ], vec![
        sym("routine"),
        "rt_acr_ux_write_impl",
        vec![vec![sym("h"), sym("val")], vec![sym("s"), sym("val")], vec![sym("tmo_ms"), sym("i64")]],
        sym("->"),
        vec![sym("val")],
        vec![
            sym("let"),
            vec![
                vec![sym("hw"), sym("i64"), vec![sym("val->i64"), sym("h")]],
                vec![sym("sw"), sym("i64"), vec![sym("val->i64"), sym("s")]]
            ],
            vec![
                sym("if"),
                vec![sym("!="), vec![sym("and"), sym("hw"), 7], 0],
                vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), vec![None]]]
            ],
            vec![
                sym("if"),
                vec![sym("!="), vec![sym("and"), sym("sw"), 7], 2],
                vec![sym("progn"), vec![sym("call-void"), "rt_err_not_str"], vec![sym("ret"), vec![None]]]
            ],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("fd"),
                        sym("i64"),
                        vec![sym("call"), "rt_w1s_ux_fd_get", vec![sym("sar"), sym("hw"), 3], 0]
                    ]
                ],
                vec![sym("if"), vec![sym("<"), sym("fd"), 0], vec![sym("ret"), vec![None]]],
                vec![
                    sym("let"),
                    vec![vec![sym("deadline"), sym("i64"), -1]],
                    vec![
                        sym("if"),
                        vec![sym(">="), sym("tmo_ms"), 0],
                        vec![
                            sym("let"),
                            vec![vec![sym("now"), sym("i64"), vec![sym("call"), "rt_acr_now_ns"]]],
                            vec![
                                sym("if"),
                                vec![sym("<"), sym("now"), 0],
                                vec![sym("progn"), vec![sym("sys-void"), sym("close"), sym("fd")], vec![sym("ret"), vec![None]]]
                            ],
                            vec![
                                sym("let-mv"),
                                vec![vec![sym("dl"), sym("i64")], vec![sym("ovf"), sym("b1")]],
                                vec![sym("add-ovf"), sym("now"), vec![sym("*"), sym("tmo_ms"), 1000000]],
                                vec![
                                    sym("if"),
                                    sym("ovf"),
                                    vec![sym("progn"), vec![sym("sys-void"), sym("close"), sym("fd")], vec![sym("ret"), vec![None]]]
                                ],
                                vec![sym("set!"), sym("deadline"), sym("dl")]
                            ]
                        ]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("slen"),
                                sym("i64"),
                                vec![
                                    sym("load"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("s")], 2]],
                                    8
                                ]
                            ],
                            vec![sym("off"), sym("i64"), 0],
                            vec![sym("ok"), sym("i64"), 1]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("off"), sym("slen")],
                            vec![
                                sym("if"),
                                vec![sym(">="), sym("deadline"), 0],
                                vec![
                                    sym("if"),
                                    vec![sym("<="), vec![sym("-"), sym("deadline"), vec![sym("call"), "rt_acr_now_ns"]], 0],
                                    vec![sym("progn"), vec![sym("set!"), sym("ok"), 0], vec![sym("break")]]
                                ]
                            ],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![
                                        sym("p"),
                                        sym("i64"),
                                        vec![sym("+"), vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("s")], 2], 16], sym("off")]
                                    ],
                                    vec![
                                        sym("rc"),
                                        sym("i64"),
                                        vec![
                                            sym("sys"),
                                            sym("sendto"),
                                            sym("fd"),
                                            sym("p"),
                                            vec![sym("-"), sym("slen"), sym("off")],
                                            16448,
                                            0,
                                            0
                                        ]
                                    ]
                                ],
                                vec![sym("if"), vec![sym("=="), sym("rc"), -4], vec![sym("continue")]],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("rc"), -11],
                                    vec![
                                        sym("let"),
                                        vec![vec![sym("wms"), sym("i64"), -1]],
                                        vec![
                                            sym("if"),
                                            vec![sym(">="), sym("deadline"), 0],
                                            vec![
                                                sym("let"),
                                                vec![vec![sym("left"), sym("i64"), vec![sym("-"), sym("deadline"), vec![sym("call"), "rt_acr_now_ns"]]]],
                                                vec![
                                                    sym("if"),
                                                    vec![sym("<="), sym("left"), 0],
                                                    vec![sym("progn"), vec![sym("set!"), sym("ok"), 0], vec![sym("break")]]
                                                ],
                                                vec![sym("set!"), sym("wms"), vec![sym("sdiv"), vec![sym("+"), sym("left"), 999999], 1000000]],
                                                vec![sym("if"), vec![sym("<"), sym("wms"), 1], vec![sym("set!"), sym("wms"), 1]]
                                            ]
                                        ],
                                        vec![
                                            sym("let"),
                                            vec![
                                                vec![
                                                    sym("ev"),
                                                    sym("i64"),
                                                    vec![
                                                        sym("call"),
                                                        "rt_acr_reactor_wait_fd_key",
                                                        sym("fd"),
                                                        4,
                                                        sym("wms"),
                                                        vec![sym("or"), vec![sym("shl"), 1, 62], vec![sym("+"), vec![sym("sar"), sym("hw"), 3], 1]]
                                                    ]
                                                ]
                                            ],
                                            vec![sym("if"), vec![sym(">"), sym("ev"), 0], vec![sym("continue")]],
                                            vec![sym("set!"), sym("ok"), 0],
                                            vec![sym("break")]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("<="), sym("rc"), 0],
                                    vec![sym("progn"), vec![sym("set!"), sym("ok"), 0], vec![sym("break")]]
                                ],
                                vec![sym("set!"), sym("off"), vec![sym("+"), sym("off"), sym("rc")]]
                            ]
                        ],
                        vec![sym("call-void"), "rt_acr_reactor_del_fd", sym("fd"), 1],
                        vec![sym("sys-void"), sym("close"), sym("fd")],
                        vec![sym("ret"), vec![sym("if"), vec![sym("!="), sym("ok"), 0], vec![sym("true")], vec![None]]]
                    ]
                ]
            ]
        ]
    ], vec![
        sym("routine"),
        "rt_acr_unix_write",
        vec![vec![sym("h"), sym("val")], vec![sym("s"), sym("val")]],
        sym("->"),
        vec![sym("val")],
        vec![sym("call-void"), "rt_w1s_ux_sb_chk"],
        vec![sym("tailcall"), "rt_acr_ux_write_impl", sym("h"), sym("s"), -1]
    ], vec![
        sym("routine"),
        "rt_acr_unix_write_bounded",
        vec![vec![sym("h"), sym("val")], vec![sym("s"), sym("val")], vec![sym("timeout_ms"), sym("val")]],
        sym("->"),
        vec![sym("val")],
        vec![sym("call-void"), "rt_w1s_ux_sb_chk"],
        vec![
            sym("let"),
            vec![vec![sym("tw"), sym("i64"), vec![sym("val->i64"), sym("timeout_ms")]]],
            vec![
                sym("if"),
                vec![sym("!="), vec![sym("and"), sym("tw"), 7], 0],
                vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), vec![None]]]
            ],
            vec![
                sym("let"),
                vec![vec![sym("tm"), sym("i64"), vec![sym("sar"), sym("tw"), 3]]],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("<"), sym("tm"), 1], vec![sym(">"), sym("tm"), 60000]],
                    vec![sym("progn"), vec![sym("call-void"), "rt_prim_oob"], vec![sym("ret"), vec![None]]]
                ],
                vec![sym("tailcall"), "rt_acr_ux_write_impl", sym("h"), sym("s"), sym("tm")]
            ]
        ]
    ], vec![
        sym("routine"),
        "rt_acr_unix_close",
        vec![vec![sym("h"), sym("val")]],
        sym("->"),
        vec![sym("val")],
        vec![sym("call-void"), "rt_w1s_ux_sb_chk"],
        vec![
            sym("let"),
            vec![vec![sym("hw"), sym("i64"), vec![sym("val->i64"), sym("h")]]],
            vec![
                sym("if"),
                vec![sym("!="), vec![sym("and"), sym("hw"), 7], 0],
                vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), vec![None]]]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("uh"), sym("i64"), vec![sym("sar"), sym("hw"), 3]],
                    vec![sym("fd"), sym("i64"), vec![sym("call"), "rt_w1s_ux_fd_get", sym("uh"), 1]]
                ],
                vec![sym("if"), vec![sym("<"), sym("fd"), 0], vec![sym("ret"), vec![None]]],
                vec![sym("sys-void"), sym("shutdown"), sym("fd"), 2],
                vec![
                    sym("call-void"),
                    "rt_acr_reactor_cancel_key",
                    vec![sym("or"), vec![sym("shl"), 1, 62], vec![sym("+"), sym("uh"), 1]]
                ],
                vec![sym("call-void"), "rt_acr_reactor_del_fd", sym("fd"), 1],
                vec![sym("sys-void"), sym("close"), sym("fd")],
                vec![sym("ret"), vec![sym("true")]]
            ]
        ]
    ]]
}

/// Return Alien-S v2 routines for all 8 non-blocking green-actor unix-* builtins.
pub fn xa_acr_reactor_unix_routines() -> Val {
    xa_acr_reactor_concat(
        vec![
            xa_acr_reactor_unix_listen_routines(),
            xa_acr_reactor_unix_connect_routines(),
            xa_acr_reactor_unix_read_routines(),
            xa_acr_reactor_unix_write_routines()
        ]
    )
}

/// Emit the owned handle table lock, publication, slot lookup and liveness checks.
// local
fn xa_acr_reactor_tcp_table_routines() -> Val {
    vec![vec![
        sym("routine"),
        "rt_acr_tcp_fd_lock_ptr",
        vec![vec![sym("h"), sym("i64")]],
        sym("->"),
        vec![sym("i64")],
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("ret"),
            vec![
                sym("+"),
                vec![sym("sym-addr"), "acr_tcp_fd_locks"],
                vec![sym("shl"), vec![sym("and"), sym("h"), 63], 6]
            ]
        ]
    ], vec![
        sym("routine"),
        "rt_acr_tcp_fd_publish",
        vec![vec![sym("fd"), sym("i64")]],
        sym("->"),
        vec![sym("val")],
        vec![sym("attrs"), sym("noguard")],
        vec![sym("tailcall"), "rt_acr_tcp_fd_publish_kind", sym("fd"), 0]
    ], vec![
        sym("routine"),
        "rt_acr_tcp_fd_publish_stream",
        vec![vec![sym("fd"), sym("i64")]],
        sym("->"),
        vec![sym("val")],
        vec![sym("attrs"), sym("noguard")],
        vec![sym("tailcall"), "rt_acr_tcp_fd_publish_kind", sym("fd"), 1]
    ], vec![sym("routine"), "rt_acr_tcp_fd_publish_kind", vec![vec![sym("fd"), sym("i64")], vec![sym("kind"), sym("i64")]], sym("->"), vec![sym("val")], vec![sym("attrs"), sym("noguard")], vec![
        sym("if"),
        vec![sym("or"), vec![sym("<"), sym("fd"), 0], vec![sym("u>="), sym("fd"), 1048576]],
        vec![
            sym("progn"),
            vec![sym("if"), vec![sym(">="), sym("fd"), 0], vec![sym("sys-void"), sym("close"), sym("fd")]],
            vec![sym("ret"), vec![None]]
        ]
    ], vec![sym("let"), vec![
        vec![sym("init_lk"), sym("i64"), vec![sym("sym-addr"), "acr_tcp_fd_lock"]],
        vec![sym("tp"), sym("i64"), vec![sym("sym-addr"), "acr_tcp_fd_tbl"]]
    ], vec![sym("call-void"), "rt_spin_lock", sym("init_lk")], vec![
        sym("let"),
        vec![vec![sym("tbl"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("tp")], 0]]],
        vec![
            sym("if"),
            vec![sym("=="), sym("tbl"), 0],
            vec![
                sym("progn"),
                vec![sym("set!"), sym("tbl"), vec![sym("sys"), sym("mmap"), 0, 67108864, 3, 16418, -1, 0]],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("<="), sym("tbl"), 0], vec![sym("u>"), sym("tbl"), -4096]],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_spin_unlock", sym("init_lk")],
                        vec![sym("sys-void"), sym("close"), sym("fd")],
                        vec![sym("ret"), vec![None]]
                    ]
                ],
                vec![
                    sym("impl"),
                    vec![sym("linux-kernel"), vec![sym("call"), "rt_acr_madvise", sym("tbl"), 67108864, 15]],
                    vec![sym("portable"), vec![sym("progn")]]
                ],
                vec![
                    sym("impl"),
                    vec![sym("apple"), vec![sym("progn")]],
                    vec![sym("android"), vec![sym("progn")]],
                    vec![sym("windows"), vec![sym("progn")]],
                    vec![
                        sym("portable"),
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![
                                    sym("=="),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_opt_sbworker"]], 0],
                                    0
                                ],
                                vec![sym("!="), vec![sym("tc-load"), sym("sandbox")], 2],
                                vec![sym("=="), vec![sym("call"), "rt_acr_sys_membarrier", 16, 0], 0]
                            ],
                            vec![
                                sym("let"),
                                vec![vec![sym("pins"), sym("i64"), vec![sym("sys"), sym("mmap"), 0, 16384, 3, 34, -1, 0]]],
                                vec![
                                    sym("if"),
                                    vec![sym("and"), vec![sym(">"), sym("pins"), 0], vec![sym("u<="), sym("pins"), -4096]],
                                    vec![
                                        sym("progn"),
                                        vec![
                                            sym("store-rel"),
                                            sym("i64"),
                                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_tcp_fd_pins_raw"]],
                                            0,
                                            sym("pins")
                                        ],
                                        vec![
                                            sym("store-rel"),
                                            sym("i64"),
                                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_tcp_fd_pins"]],
                                            0,
                                            sym("pins")
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ],
                vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("tp")], 0, sym("tbl")]
            ]
        ],
        vec![sym("call-void"), "rt_spin_unlock", sym("init_lk")],
        vec![
            sym("let"),
            vec![
                vec![sym("start"), sym("i64"), vec![sym("and"), sym("fd"), 1048575]],
                vec![sym("step"), sym("i64"), 0],
                vec![sym("h"), sym("i64"), -1]
            ],
            vec![
                sym("while"),
                vec![sym("<"), sym("step"), 1048576],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("i"), sym("i64"), vec![sym("and"), vec![sym("+"), sym("start"), sym("step")], 1048575]],
                        vec![sym("ep"), sym("i64"), vec![sym("+"), sym("tbl"), vec![sym("shl"), sym("i"), 6]]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("ep")], 8], 0],
                        vec![
                            sym("let"),
                            vec![vec![sym("lk"), sym("i64"), vec![sym("call"), "rt_acr_tcp_fd_lock_ptr", sym("i")]]],
                            vec![sym("call-void"), "rt_spin_lock", sym("lk")],
                            vec![
                                sym("if"),
                                vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ep")], 8], 0],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("gen"),
                                            sym("i64"),
                                            vec![
                                                sym("and"),
                                                vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ep")], 0], 1],
                                                1099511627775
                                            ]
                                        ],
                                        vec![sym("hip"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_tcp_fd_hi"]]],
                                        vec![sym("want_hi"), sym("i64"), vec![sym("+"), sym("i"), 1]]
                                    ],
                                    vec![sym("if"), vec![sym("=="), sym("gen"), 0], vec![sym("set!"), sym("gen"), 1]],
                                    vec![
                                        sym("while"),
                                        vec![sym("<"), vec![sym("load-acq"), sym("i64"), sym("hip"), 0], sym("want_hi")],
                                        vec![
                                            sym("let"),
                                            vec![vec![sym("cur_hi"), sym("i64"), vec![sym("load-acq"), sym("i64"), sym("hip"), 0]]],
                                            vec![sym("if"), vec![sym(">="), sym("cur_hi"), sym("want_hi")], vec![sym("break")]],
                                            vec![
                                                sym("let-mv"),
                                                vec![vec![sym("_oh"), sym("i64")], vec![sym("ok_h"), sym("b1")]],
                                                vec![sym("cas"), sym("i64"), sym("hip"), 0, sym("cur_hi"), sym("want_hi")],
                                                vec![sym("if"), sym("ok_h"), vec![sym("break")]]
                                            ]
                                        ]
                                    ],
                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("ep")], 0, sym("gen")],
                                    vec![sym("call-void"), "rt_acr_upb_spill_drop", sym("ep")],
                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("ep")], 16, 0],
                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("ep")], 24, sym("kind")],
                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("ep")], 48, 0],
                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("ep")], 56, 0],
                                    vec![
                                        sym("store-rel"),
                                        sym("i64"),
                                        vec![sym("i64->ptr"), sym("ep")],
                                        8,
                                        vec![sym("+"), sym("fd"), 1]
                                    ],
                                    vec![sym("set!"), sym("h"), vec![sym("or"), sym("i"), vec![sym("shl"), sym("gen"), 20]]]
                                ]
                            ],
                            vec![sym("call-void"), "rt_spin_unlock", sym("lk")]
                        ]
                    ]
                ],
                vec![sym("if"), vec![sym(">="), sym("h"), 0], vec![sym("break")]],
                vec![sym("set!"), sym("step"), vec![sym("+"), sym("step"), 1]]
            ],
            vec![
                sym("if"),
                vec![sym("<"), sym("h"), 0],
                vec![sym("progn"), vec![sym("sys-void"), sym("close"), sym("fd")], vec![sym("ret"), vec![None]]]
            ],
            vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("h"), 3]]]
        ]
    ]]], vec![
        sym("routine"),
        "rt_acr_tcp_fd_slot_locked",
        vec![vec![sym("h"), sym("i64")]],
        sym("->"),
        vec![sym("i64")],
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("if"),
            vec![sym("or"), vec![sym("<"), sym("h"), 1048576], vec![sym("u>="), sym("h"), 1152921504606846976]],
            vec![sym("ret"), 0]
        ],
        vec![
            sym("let"),
            vec![
                vec![
                    sym("tbl"),
                    sym("i64"),
                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_tcp_fd_tbl"]], 0]
                ]
            ],
            vec![sym("if"), vec![sym("=="), sym("tbl"), 0], vec![sym("ret"), 0]],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("ep"),
                        sym("i64"),
                        vec![sym("+"), sym("tbl"), vec![sym("shl"), vec![sym("and"), sym("h"), 1048575], 6]]
                    ],
                    vec![sym("st"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ep")], 8]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("=="), vec![sym("and"), sym("st"), 2097151], 0],
                        vec![sym("!="), vec![sym("and"), sym("st"), 2097152], 0],
                        vec![
                            sym("!="),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ep")], 0],
                            vec![sym("shr"), sym("h"), 20]
                        ]
                    ],
                    vec![sym("ret"), 0]
                ],
                vec![sym("ret"), sym("ep")]
            ]
        ]
    ], vec![
        sym("routine"),
        "rt_acr_tcp_fd_live_p",
        vec![vec![sym("h"), sym("i64")]],
        sym("->"),
        vec![sym("i64")],
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("if"),
            vec![sym("or"), vec![sym("<"), sym("h"), 1048576], vec![sym("u>="), sym("h"), 1152921504606846976]],
            vec![sym("ret"), 0]
        ],
        vec![
            sym("let"),
            vec![
                vec![
                    sym("tbl"),
                    sym("i64"),
                    vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_tcp_fd_tbl"]], 0]
                ]
            ],
            vec![sym("if"), vec![sym("=="), sym("tbl"), 0], vec![sym("ret"), 0]],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("ep"),
                        sym("i64"),
                        vec![sym("+"), sym("tbl"), vec![sym("shl"), vec![sym("and"), sym("h"), 1048575], 6]]
                    ],
                    vec![sym("st"), sym("i64"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("ep")], 8]],
                    vec![sym("gen"), sym("i64"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("ep")], 0]]
                ],
                vec![
                    sym("ret"),
                    vec![
                        sym("if"),
                        vec![
                            sym("and"),
                            vec![sym("!="), vec![sym("and"), sym("st"), 2097151], 0],
                            vec![sym("=="), vec![sym("and"), sym("st"), 2097152], 0],
                            vec![sym("=="), sym("gen"), vec![sym("shr"), sym("h"), 20]]
                        ],
                        1,
                        0
                    ]
                ]
            ]
        ]
    ]]
}

/// Emit asymmetric-barrier per-worker hazard unpin helper.
// local
fn xa_acr_reactor_tcp_pin_routines() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_acr_tcp_fd_unpin_cur",
            None,
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("pins"),
                        sym("i64"),
                        vec![
                            sym("load-acq"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_tcp_fd_pins_raw"]],
                            0
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("pins"), 0],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("cw"),
                                sym("i64"),
                                vec![
                                    sym("load"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), vec![sym("+"), vec![sym("tc-load"), sym("base")], 122896]],
                                    0
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("cw"), 0],
                            vec![
                                sym("store-rel"),
                                sym("i64"),
                                vec![
                                    sym("i64->ptr"),
                                    vec![
                                        sym("+"),
                                        sym("pins"),
                                        vec![sym("shl"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cw")], 72], 6]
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
}

/// Emit handle reference get and take routines.
// local
fn xa_acr_reactor_tcp_ref_routines() -> Val {
    vec![vec![sym("routine"), "rt_acr_tcp_fd_get", vec![vec![sym("h"), sym("i64")]], sym("->"), vec![sym("i64")], vec![sym("attrs"), sym("noguard")], vec![
        sym("if"),
        vec![sym("or"), vec![sym("<"), sym("h"), 1048576], vec![sym("u>="), sym("h"), 1152921504606846976]],
        vec![sym("ret"), -1]
    ], vec![sym("let"), vec![
        vec![
            sym("tbl"),
            sym("i64"),
            vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_tcp_fd_tbl"]], 0]
        ]
    ], vec![sym("if"), vec![sym("=="), sym("tbl"), 0], vec![sym("ret"), -1]], vec![
        sym("let"),
        vec![
            vec![
                sym("ep"),
                sym("i64"),
                vec![sym("+"), sym("tbl"), vec![sym("shl"), vec![sym("and"), sym("h"), 1048575], 6]]
            ],
            vec![sym("want_gen"), sym("i64"), vec![sym("shr"), sym("h"), 20]],
            vec![sym("fd_res"), sym("i64"), -1],
            vec![sym("done"), sym("i64"), 0]
        ],
        vec![
            sym("while"),
            vec![sym("=="), sym("done"), 0],
            vec![
                sym("let"),
                vec![vec![sym("st"), sym("i64"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("ep")], 8]]],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("=="), vec![sym("and"), sym("st"), 2097151], 0],
                        vec![sym("!="), vec![sym("and"), sym("st"), 2097152], 0],
                        vec![sym(">="), vec![sym("and"), vec![sym("shr"), sym("st"), 23], 268435455], 268435454]
                    ],
                    vec![sym("ret"), -1]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("!="),
                        vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("ep")], 0],
                        sym("want_gen")
                    ],
                    vec![sym("ret"), -1]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("nxt"), sym("i64"), vec![sym("+"), sym("st"), 8388608]]],
                    vec![
                        sym("if"),
                        vec![
                            sym("and"),
                            vec![sym("=="), vec![sym("and"), sym("st"), 4194304], 0],
                            vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ep")], 24], 1],
                            vec![
                                sym("!="),
                                vec![
                                    sym("load-acq"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_tcp_fd_pins"]],
                                    0
                                ],
                                0
                            ]
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("bc"), sym("i64"), vec![sym("and"), vec![sym("shr"), sym("st"), 51], 7]]],
                            vec![
                                sym("if"),
                                vec![sym("<"), sym("bc"), 4],
                                vec![sym("set!"), sym("nxt"), vec![sym("+"), sym("nxt"), 2251799813685248]],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("cw_p"),
                                            sym("i64"),
                                            vec![
                                                sym("load"),
                                                sym("i64"),
                                                vec![sym("i64->ptr"), vec![sym("+"), vec![sym("tc-load"), sym("base")], 122896]],
                                                0
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), sym("cw_p"), 0],
                                        vec![
                                            sym("let*"),
                                            vec![
                                                vec![
                                                    sym("ow"),
                                                    sym("i64"),
                                                    vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cw_p")], 72], 1]
                                                ],
                                                vec![sym("rfd"), sym("i64"), vec![sym("-"), vec![sym("and"), sym("st"), 2097151], 1]],
                                                vec![
                                                    sym("fdst_p"),
                                                    sym("i64"),
                                                    vec![
                                                        sym("if"),
                                                        vec![sym("u<"), sym("rfd"), 1048576],
                                                        vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_reactor_fdst"]], 0],
                                                        0
                                                    ]
                                                ],
                                                vec![
                                                    sym("cell"),
                                                    sym("i64"),
                                                    vec![
                                                        sym("if"),
                                                        vec![sym("!="), sym("fdst_p"), 0],
                                                        vec![sym("and"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), vec![sym("+"), sym("fdst_p"), 16], vec![sym("shl"), sym("rfd"), 6]]], 0], 65535],
                                                        0
                                                    ]
                                                ]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![sym("and"), vec![sym(">"), sym("ow"), 0], vec![sym("<="), sym("ow"), 256]],
                                                vec![
                                                    sym("if"),
                                                    vec![
                                                        sym("or"),
                                                        vec![sym("=="), sym("cell"), sym("ow")],
                                                        vec![sym("and"), vec![sym("=="), sym("cell"), 0], vec![sym(">="), sym("bc"), 5]]
                                                    ],
                                                    vec![
                                                        sym("set!"),
                                                        sym("nxt"),
                                                        vec![sym("or"), sym("nxt"), vec![sym("or"), 4194304, vec![sym("shl"), sym("ow"), 54]]]
                                                    ],
                                                    vec![
                                                        sym("if"),
                                                        vec![sym("and"), vec![sym("=="), sym("cell"), 0], vec![sym("<"), sym("bc"), 5]],
                                                        vec![sym("set!"), sym("nxt"), vec![sym("+"), sym("nxt"), 2251799813685248]]
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    vec![
                        sym("let-mv"),
                        vec![vec![sym("seen"), sym("i64")], vec![sym("ok"), sym("b1")]],
                        vec![sym("cas"), sym("i64"), vec![sym("i64->ptr"), sym("ep")], 8, sym("st"), sym("nxt")],
                        vec![
                            sym("if"),
                            sym("ok"),
                            vec![
                                sym("let"),
                                vec![vec![sym("g2"), sym("i64"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("ep")], 0]]],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("g2"), sym("want_gen")],
                                    vec![
                                        sym("progn"),
                                        vec![sym("set!"), sym("fd_res"), vec![sym("-"), vec![sym("and"), sym("st"), 2097151], 1]],
                                        vec![sym("set!"), sym("done"), 1]
                                    ],
                                    vec![
                                        sym("progn"),
                                        vec![
                                            sym("call-void"),
                                            "rt_acr_tcp_fd_put",
                                            vec![sym("or"), vec![sym("and"), sym("h"), 1048575], vec![sym("shl"), sym("g2"), 20]]
                                        ],
                                        vec![sym("ret"), -1]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        vec![sym("ret"), sym("fd_res")]
    ]]], vec![
        sym("routine"),
        "rt_acr_tcp_fd_take",
        vec![vec![sym("h"), sym("i64")]],
        sym("->"),
        vec![sym("i64")],
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("let"),
            vec![vec![sym("lk"), sym("i64"), vec![sym("call"), "rt_acr_tcp_fd_lock_ptr", sym("h")]]],
            vec![sym("call-void"), "rt_spin_lock", sym("lk")],
            vec![
                sym("let"),
                vec![
                    vec![sym("ep"), sym("i64"), 0],
                    vec![sym("fd_res"), sym("i64"), -1],
                    vec![sym("was_pinned"), sym("i64"), 0],
                    vec![sym("done"), sym("i64"), 0]
                ],
                vec![
                    sym("while"),
                    vec![sym("=="), sym("done"), 0],
                    vec![sym("set!"), sym("ep"), vec![sym("call"), "rt_acr_tcp_fd_slot_locked", sym("h")]],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("ep"), 0],
                        vec![sym("progn"), vec![sym("call-void"), "rt_spin_unlock", sym("lk")], vec![sym("ret"), -1]]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("st"), sym("i64"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("ep")], 8]]],
                        vec![
                            sym("let-mv"),
                            vec![vec![sym("seen"), sym("i64")], vec![sym("ok"), sym("b1")]],
                            vec![
                                sym("cas"),
                                sym("i64"),
                                vec![sym("i64->ptr"), sym("ep")],
                                8,
                                sym("st"),
                                vec![sym("+"), vec![sym("or"), sym("st"), 2097152], 8388608]
                            ],
                            vec![
                                sym("if"),
                                sym("ok"),
                                vec![
                                    sym("progn"),
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ep")], 24], 2],
                                        vec![sym("call-void"), "rt_acr_upb_spill_drop", sym("ep")]
                                    ],
                                    vec![
                                        sym("set!"),
                                        sym("was_pinned"),
                                        vec![
                                            sym("if"),
                                            vec![sym("!="), vec![sym("and"), sym("st"), 4194304], 0],
                                            vec![sym("and"), vec![sym("shr"), sym("st"), 54], 511],
                                            0
                                        ]
                                    ],
                                    vec![sym("set!"), sym("fd_res"), vec![sym("-"), vec![sym("and"), sym("st"), 2097151], 1]],
                                    vec![sym("set!"), sym("done"), 1]
                                ]
                            ]
                        ]
                    ]
                ],
                vec![sym("call-void"), "rt_spin_unlock", sym("lk")],
                vec![
                    sym("if"),
                    vec![sym("and"), vec![sym(">"), sym("was_pinned"), 0], vec![sym("<="), sym("was_pinned"), 256]],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("cw_c"),
                                sym("i64"),
                                vec![
                                    sym("load"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), vec![sym("+"), vec![sym("tc-load"), sym("base")], 122896]],
                                    0
                                ]
                            ],
                            vec![
                                sym("my_ow"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    vec![sym("!="), sym("cw_c"), 0],
                                    vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cw_c")], 72], 1],
                                    0
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("was_pinned"), sym("my_ow")],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("pins"),
                                        sym("i64"),
                                        vec![
                                            sym("load-acq"),
                                            sym("i64"),
                                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_tcp_fd_pins_raw"]],
                                            0
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), sym("pins"), 0],
                                    vec![
                                        sym("progn"),
                                        vec![
                                            sym("if"),
                                            vec![sym("<"), vec![sym("call"), "rt_acr_sys_membarrier", 8, 0], 0],
                                            vec![
                                                sym("let"),
                                                vec![vec![sym("ts"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 16]]]],
                                                vec![
                                                    sym("store-rel"),
                                                    sym("i64"),
                                                    vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_tcp_fd_pins"]],
                                                    0,
                                                    0
                                                ],
                                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("ts")], 0, 0],
                                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("ts")], 8, 1000000],
                                                vec![sym("sys-void"), sym("nanosleep"), sym("ts"), 0]
                                            ]
                                        ],
                                        vec![
                                            sym("let"),
                                            vec![
                                                vec![
                                                    sym("ps"),
                                                    sym("i64"),
                                                    vec![sym("+"), sym("pins"), vec![sym("shl"), vec![sym("-"), sym("was_pinned"), 1], 6]]
                                                ],
                                                vec![sym("sp"), sym("i64"), 0]
                                            ],
                                            vec![
                                                sym("while"),
                                                vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("ps")], 0], sym("h")],
                                                vec![sym("set!"), sym("sp"), vec![sym("+"), sym("sp"), 1]],
                                                vec![
                                                    sym("if"),
                                                    vec![sym(">="), sym("sp"), 1024],
                                                    vec![sym("progn"), vec![sym("sys-void"), sym("sched_yield")], vec![sym("set!"), sym("sp"), 0]],
                                                    vec![sym("spin-hint")]
                                                ]
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ],
                vec![sym("ret"), sym("fd_res")]
            ]
        ]
    ]]
}

/// Emit handle reference release (split cold closing path from fast register-only CAS) and deadline helper.
// local
fn xa_acr_reactor_tcp_put_routines() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_acr_tcp_fd_put_close",
            vec![vec![sym("h"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("tbl"),
                        sym("i64"),
                        vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_tcp_fd_tbl"]], 0]
                    ],
                    vec![
                        sym("ep"),
                        sym("i64"),
                        vec![sym("+"), sym("tbl"), vec![sym("shl"), vec![sym("and"), sym("h"), 1048575], 6]]
                    ],
                    vec![sym("want_gen"), sym("i64"), vec![sym("shr"), sym("h"), 20]],
                    vec![sym("lk"), sym("i64"), vec![sym("call"), "rt_acr_tcp_fd_lock_ptr", sym("h")]],
                    vec![sym("done"), sym("i64"), 0]
                ],
                vec![
                    sym("while"),
                    vec![sym("=="), sym("done"), 0],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("cfd"), sym("i64"), -1],
                            vec![
                                sym("dgram"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ep")], 24], 2],
                                    1,
                                    0
                                ]
                            ]
                        ],
                        vec![sym("call-void"), "rt_spin_lock", sym("lk")],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("st2"), sym("i64"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("ep")], 8]],
                                vec![sym("refs2"), sym("i64"), vec![sym("and"), vec![sym("shr"), sym("st2"), 23], 268435455]]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("or"),
                                    vec![sym("=="), vec![sym("and"), sym("st2"), 2097151], 0],
                                    vec![sym("=="), sym("refs2"), 0],
                                    vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ep")], 0], sym("want_gen")]
                                ],
                                vec![sym("set!"), sym("done"), 1],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("and"),
                                        vec![sym("!="), vec![sym("and"), sym("st2"), 2097152], 0],
                                        vec![sym("=="), sym("refs2"), 1]
                                    ],
                                    vec![
                                        sym("let-mv"),
                                        vec![vec![sym("seen"), sym("i64")], vec![sym("ok"), sym("b1")]],
                                        vec![sym("cas"), sym("i64"), vec![sym("i64->ptr"), sym("ep")], 8, sym("st2"), 0],
                                        vec![
                                            sym("if"),
                                            sym("ok"),
                                            vec![
                                                sym("progn"),
                                                vec![sym("call-void"), "rt_acr_upb_spill_drop", sym("ep")],
                                                vec![sym("set!"), sym("cfd"), vec![sym("-"), vec![sym("and"), sym("st2"), 2097151], 1]],
                                                vec![sym("set!"), sym("done"), 1]
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("let-mv"),
                                        vec![vec![sym("seen"), sym("i64")], vec![sym("ok"), sym("b1")]],
                                        vec![
                                            sym("cas"),
                                            sym("i64"),
                                            vec![sym("i64->ptr"), sym("ep")],
                                            8,
                                            sym("st2"),
                                            vec![sym("-"), sym("st2"), 8388608]
                                        ],
                                        vec![sym("if"), sym("ok"), vec![sym("set!"), sym("done"), 1]]
                                    ]
                                ]
                            ]
                        ],
                        vec![sym("call-void"), "rt_spin_unlock", sym("lk")],
                        vec![
                            sym("if"),
                            vec![sym(">="), sym("cfd"), 0],
                            vec![
                                sym("progn"),
                                vec![sym("call-void"), "rt_acr_reactor_del_fd", sym("cfd"), sym("dgram")],
                                vec![sym("sys-void"), sym("close"), sym("cfd")]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_tcp_fd_put",
            vec![vec![sym("h"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("or"), vec![sym("<"), sym("h"), 1048576], vec![sym("u>="), sym("h"), 1152921504606846976]],
                vec![sym("ret")]
            ],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("tbl"),
                        sym("i64"),
                        vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_tcp_fd_tbl"]], 0]
                    ]
                ],
                vec![sym("if"), vec![sym("=="), sym("tbl"), 0], vec![sym("ret")]],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("ep"),
                            sym("i64"),
                            vec![sym("+"), sym("tbl"), vec![sym("shl"), vec![sym("and"), sym("h"), 1048575], 6]]
                        ],
                        vec![sym("want_gen"), sym("i64"), vec![sym("shr"), sym("h"), 20]]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("=="), 1, 1],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("st"), sym("i64"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("ep")], 8]],
                                vec![sym("refs"), sym("i64"), vec![sym("and"), vec![sym("shr"), sym("st"), 23], 268435455]]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("or"),
                                    vec![sym("=="), vec![sym("and"), sym("st"), 2097151], 0],
                                    vec![sym("=="), sym("refs"), 0],
                                    vec![
                                        sym("!="),
                                        vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("ep")], 0],
                                        sym("want_gen")
                                    ]
                                ],
                                vec![sym("ret")]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("and"),
                                    vec![sym("!="), vec![sym("and"), sym("st"), 2097152], 0],
                                    vec![sym("=="), sym("refs"), 1]
                                ],
                                vec![sym("tailcall"), "rt_acr_tcp_fd_put_close", sym("h")]
                            ],
                            vec![
                                sym("let-mv"),
                                vec![vec![sym("seen"), sym("i64")], vec![sym("ok"), sym("b1")]],
                                vec![
                                    sym("cas"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), sym("ep")],
                                    8,
                                    sym("st"),
                                    vec![sym("-"), sym("st"), 8388608]
                                ],
                                vec![sym("if"), sym("ok"), vec![sym("ret")]]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_net_wait_dl",
            vec![vec![sym("deadline"), sym("i64")], vec![sym("tmo_ms"), sym("i64")]],
            sym("->"),
            vec![sym("i64"), sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("now"), sym("i64"), vec![sym("call"), "rt_acr_now_ns"]]],
                vec![sym("if"), vec![sym("<"), sym("now"), 0], vec![sym("ret"), -1, -1]],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("dl0"),
                            sym("i64"),
                            vec![
                                sym("if"),
                                vec![sym("<"), sym("deadline"), 0],
                                vec![
                                    sym("+"),
                                    sym("now"),
                                    vec![
                                        sym("*"),
                                        vec![sym("if"), vec![sym(">"), sym("tmo_ms"), 86400000], 86400000, sym("tmo_ms")],
                                        1000000
                                    ]
                                ],
                                sym("deadline")
                            ]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("left"), sym("i64"), vec![sym("-"), sym("dl0"), sym("now")]]],
                        vec![sym("if"), vec![sym("<="), sym("left"), 0], vec![sym("ret"), -1, -1]],
                        vec![
                            sym("let"),
                            vec![vec![sym("wms"), sym("i64"), vec![sym("sdiv"), vec![sym("+"), sym("left"), 999999], 1000000]]],
                            vec![
                                sym("ret"),
                                sym("dl0"),
                                vec![
                                    sym("+"),
                                    sym("now"),
                                    vec![sym("*"), vec![sym("if"), vec![sym("<"), sym("wms"), 1], 1, sym("wms")], 1000000]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// Emit the owner-epoch CAS that lib/acr_tls.aln uses to reject stale or handed-off TLS connection states.
// local
fn xa_acr_reactor_tcp_owner_routines() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_acr_tcp_owner_cas",
            vec![
                vec![sym("fd_val"), sym("val")],
                vec![sym("lane_val"), sym("val")],
                vec![sym("expect_val"), sym("val")],
                vec![sym("new_val"), sym("val")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![sym("call-void"), "rt_w1s_chk_cap", 8],
            vec![
                sym("let"),
                vec![
                    vec![sym("fw"), sym("i64"), vec![sym("val->i64"), sym("fd_val")]],
                    vec![sym("lw"), sym("i64"), vec![sym("val->i64"), sym("lane_val")]],
                    vec![sym("ew"), sym("i64"), vec![sym("val->i64"), sym("expect_val")]],
                    vec![sym("nw"), sym("i64"), vec![sym("val->i64"), sym("new_val")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("!="),
                        vec![sym("and"), vec![sym("or"), vec![sym("or"), sym("fw"), sym("ew")], sym("nw")], 7],
                        0
                    ],
                    vec![sym("ret"), vec![None]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("lw"), 8],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym(">"), sym("ew"), -16],
                            vec![
                                sym("and"),
                                vec![sym("!="), sym("nw"), -8],
                                vec![
                                    sym("or"),
                                    vec![sym(">"), sym("nw"), -16],
                                    vec![sym("!="), sym("nw"), vec![sym("-"), sym("ew"), 8]]
                                ]
                            ]
                        ],
                        vec![sym("ret"), vec![None]]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("and"), vec![sym("!="), sym("lw"), 0], vec![sym("!="), sym("lw"), 16]],
                            vec![sym("<"), sym("ew"), 0],
                            vec![
                                sym("and"),
                                vec![sym("!="), sym("nw"), -8],
                                vec![sym("not"), vec![sym("and"), vec![sym("=="), sym("lw"), 0], vec![sym("=="), sym("nw"), -16]]],
                                vec![
                                    sym("or"),
                                    vec![sym("<"), sym("nw"), 0],
                                    vec![sym("!="), sym("nw"), vec![sym("+"), sym("ew"), 8]]
                                ]
                            ]
                        ],
                        vec![sym("ret"), vec![None]]
                    ]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("th"), sym("i64"), vec![sym("sar"), sym("fw"), 3]],
                        vec![sym("fd"), sym("i64"), vec![sym("call"), "rt_acr_tcp_fd_get", sym("th")]]
                    ],
                    vec![sym("if"), vec![sym("<"), sym("fd"), 0], vec![sym("ret"), vec![None]]],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("ep"),
                                sym("i64"),
                                vec![
                                    sym("+"),
                                    vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_tcp_fd_tbl"]], 0],
                                    vec![sym("shl"), vec![sym("and"), sym("th"), 1048575], 6]
                                ]
                            ],
                            vec![
                                sym("at"),
                                sym("i64"),
                                vec![sym("+"), sym("ep"), vec![sym("if"), vec![sym("=="), sym("lw"), 16], 56, 48]]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("=="), sym("lw"), 16],
                                vec![sym(">"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("ep")], 48], -16]
                            ],
                            vec![
                                sym("progn"),
                                vec![sym("call-void"), "rt_acr_tcp_fd_put", sym("th")],
                                vec![sym("ret"), vec![None]]
                            ]
                        ],
                        vec![
                            sym("let-mv"),
                            vec![vec![sym("seen"), sym("i64")], vec![sym("ok"), sym("b1")]],
                            vec![sym("cas"), sym("i64"), vec![sym("i64->ptr"), sym("at")], 0, sym("ew"), sym("nw")],
                            vec![sym("call-void"), "rt_acr_tcp_fd_put", sym("th")],
                            vec![sym("ret"), vec![sym("if"), sym("ok"), vec![sym("true")], vec![None]]]
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// Emit the connect wait and IPv4 listen variants.
// local
fn xa_acr_reactor_tcp_listen_routines() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_acr_connect_wait",
            vec![
                vec![sym("fd"), sym("i64")],
                vec![sym("tmo_ms"), sym("i64")],
                vec![sym("deadline"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("so_err"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 8]]],
                    vec![sym("optlen"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 8]]],
                    vec![sym("pfd"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 8]]],
                    vec![sym("ts"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 16]]]
                ],
                vec![
                    sym("while"),
                    vec![sym("=="), 1, 1],
                    vec![
                        sym("let"),
                        vec![vec![sym("wms"), sym("i64"), -1]],
                        vec![sym("if"), vec![sym("=="), sym("tmo_ms"), 0], vec![sym("ret"), 0]],
                        vec![
                            sym("if"),
                            vec![sym(">"), sym("tmo_ms"), 0],
                            vec![
                                sym("let"),
                                vec![vec![sym("left"), sym("i64"), vec![sym("-"), sym("deadline"), vec![sym("call"), "rt_acr_now_ns"]]]],
                                vec![sym("if"), vec![sym("<="), sym("left"), 0], vec![sym("ret"), 0]],
                                vec![sym("set!"), sym("wms"), vec![sym("sdiv"), vec![sym("+"), sym("left"), 999999], 1000000]],
                                vec![sym("if"), vec![sym("<"), sym("wms"), 1], vec![sym("set!"), sym("wms"), 1]]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("<="), vec![sym("call"), "rt_acr_reactor_wait_fd", sym("fd"), 4, sym("wms")], 0],
                            vec![sym("ret"), 0]
                        ],
                        vec![
                            sym("store"),
                            sym("i32"),
                            vec![sym("i64->ptr"), sym("so_err")],
                            0,
                            vec![sym("trunc"), sym("i32"), 0]
                        ],
                        vec![
                            sym("store"),
                            sym("i32"),
                            vec![sym("i64->ptr"), sym("optlen")],
                            0,
                            vec![sym("trunc"), sym("i32"), 4]
                        ],
                        vec![
                            sym("impl"),
                            vec![
                                sym("apple"),
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("or"),
                                        vec![
                                            sym("<"),
                                            vec![sym("call"), "rt_pal_getsockopt", sym("fd"), 1, 4, sym("so_err"), sym("optlen")],
                                            0
                                        ],
                                        vec![
                                            sym("!="),
                                            vec![
                                                sym("zext"),
                                                sym("i64"),
                                                vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("so_err")], 0]
                                            ],
                                            0
                                        ]
                                    ],
                                    vec![sym("ret"), 0]
                                ]
                            ],
                            vec![
                                sym("portable"),
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("or"),
                                        vec![
                                            sym("<"),
                                            vec![sym("sys"), sym("getsockopt"), sym("fd"), 1, 4, sym("so_err"), sym("optlen")],
                                            0
                                        ],
                                        vec![
                                            sym("!="),
                                            vec![
                                                sym("zext"),
                                                sym("i64"),
                                                vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("so_err")], 0]
                                            ],
                                            0
                                        ]
                                    ],
                                    vec![sym("ret"), 0]
                                ]
                            ]
                        ],
                        vec![
                            sym("store"),
                            sym("i32"),
                            vec![sym("i64->ptr"), sym("pfd")],
                            0,
                            vec![sym("trunc"), sym("i32"), sym("fd")]
                        ],
                        vec![
                            sym("store"),
                            sym("i16"),
                            vec![sym("i64->ptr"), sym("pfd")],
                            4,
                            vec![sym("trunc"), sym("i16"), 4]
                        ],
                        vec![
                            sym("store"),
                            sym("i16"),
                            vec![sym("i64->ptr"), sym("pfd")],
                            6,
                            vec![sym("trunc"), sym("i16"), 0]
                        ],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("ts")], 0, 0],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("ts")], 8, 0],
                        vec![
                            sym("if"),
                            vec![sym(">"), vec![sym("sys"), sym("ppoll"), sym("pfd"), 1, sym("ts"), 0, 8], 0],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("rev"),
                                        sym("i64"),
                                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i16"), vec![sym("i64->ptr"), sym("pfd")], 6]]
                                    ]
                                ],
                                vec![sym("if"), vec![sym("!="), vec![sym("and"), sym("rev"), 24], 0], vec![sym("ret"), 0]],
                                vec![sym("if"), vec![sym("!="), vec![sym("and"), sym("rev"), 4], 0], vec![sym("ret"), 1]]
                            ]
                        ]
                    ]
                ],
                vec![sym("ret"), 0]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_tcp_listen_publish",
            vec![vec![sym("lfd"), sym("i64")], vec![sym("salen"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let"),
                vec![
                    vec![sym("sa_out_i"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 32]]],
                    vec![sym("alen_i"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 8]]]
                ],
                vec![sym("memset"), vec![sym("i64->ptr"), sym("sa_out_i")], 0, 32],
                vec![
                    sym("store"),
                    sym("i32"),
                    vec![sym("i64->ptr"), sym("alen_i")],
                    0,
                    vec![sym("trunc"), sym("i32"), sym("salen")]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("<"),
                        vec![sym("call"), "rt_acr_sys_getsockname", sym("lfd"), sym("sa_out_i"), sym("alen_i")],
                        0
                    ],
                    vec![sym("progn"), vec![sym("sys-void"), sym("close"), sym("lfd")], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![
                            sym("hi"),
                            sym("i64"),
                            vec![
                                sym("zext"),
                                sym("i64"),
                                vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("sa_out_i")], 2]
                            ]
                        ],
                        vec![
                            sym("lo"),
                            sym("i64"),
                            vec![
                                sym("zext"),
                                sym("i64"),
                                vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("sa_out_i")], 3]
                            ]
                        ],
                        vec![sym("bport"), sym("i64"), vec![sym("or"), vec![sym("shl"), sym("hi"), 8], sym("lo")]],
                        vec![sym("pub"), sym("val"), vec![sym("call"), "rt_acr_tcp_fd_publish", sym("lfd")]]
                    ],
                    vec![sym("if"), vec![sym("=="), vec![sym("val->i64"), sym("pub")], 7], vec![sym("ret"), vec![None]]],
                    vec![
                        sym("tailcall"),
                        "rt_b_cons",
                        sym("pub"),
                        vec![sym("fix-word"), vec![sym("shl"), sym("bport"), 3]]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_tcp_listen",
            vec![vec![sym("port_val"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("call-void"), "rt_w1s_chk_cap", 8],
            vec![
                sym("let"),
                vec![vec![sym("pw"), sym("i64"), vec![sym("val->i64"), sym("port_val")]]],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("pw"), 7], 0],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("raw_p"), sym("i64"), vec![sym("sar"), sym("pw"), 3]],
                        vec![sym("bind_ip"), sym("i64"), vec![sym("if"), vec![sym("<"), sym("raw_p"), 0], 0, 16777343]],
                        vec![
                            sym("port"),
                            sym("i64"),
                            vec![sym("if"), vec![sym("<"), sym("raw_p"), 0], vec![sym("-"), 0, sym("raw_p")], sym("raw_p")]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("or"), vec![sym("<"), sym("port"), 0], vec![sym(">"), sym("port"), 65535]],
                        vec![sym("ret"), vec![None]]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("lfd"), sym("i64"), vec![sym("sys"), sym("socket"), 2, 526337, 0]]],
                        vec![sym("if"), vec![sym("<"), sym("lfd"), 0], vec![sym("ret"), vec![None]]],
                        vec![
                            sym("let"),
                            vec![
                                vec![sym("one_i"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 8]]],
                                vec![sym("sa_i"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 16]]]
                            ],
                            vec![
                                sym("store"),
                                sym("i32"),
                                vec![sym("i64->ptr"), sym("one_i")],
                                0,
                                vec![sym("trunc"), sym("i32"), 1]
                            ],
                            vec![sym("sys-void"), sym("setsockopt"), sym("lfd"), 1, 2, sym("one_i"), 4],
                            vec![sym("memset"), vec![sym("i64->ptr"), sym("sa_i")], 0, 16],
                            vec![
                                sym("store"),
                                sym("i16"),
                                vec![sym("i64->ptr"), sym("sa_i")],
                                0,
                                vec![sym("trunc"), sym("i16"), 2]
                            ],
                            vec![
                                sym("store"),
                                sym("i8"),
                                vec![sym("i64->ptr"), sym("sa_i")],
                                2,
                                vec![sym("trunc"), sym("i8"), vec![sym("and"), vec![sym("shr"), sym("port"), 8], 255]]
                            ],
                            vec![
                                sym("store"),
                                sym("i8"),
                                vec![sym("i64->ptr"), sym("sa_i")],
                                3,
                                vec![sym("trunc"), sym("i8"), vec![sym("and"), sym("port"), 255]]
                            ],
                            vec![
                                sym("store"),
                                sym("i32"),
                                vec![sym("i64->ptr"), sym("sa_i")],
                                4,
                                vec![sym("trunc"), sym("i32"), sym("bind_ip")]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("<"), vec![sym("sys"), sym("bind"), sym("lfd"), sym("sa_i"), 16], 0],
                                vec![sym("progn"), vec![sym("sys-void"), sym("close"), sym("lfd")], vec![sym("ret"), vec![None]]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("<"), vec![sym("sys"), sym("listen"), sym("lfd"), 4096], 0],
                                vec![sym("progn"), vec![sym("sys-void"), sym("close"), sym("lfd")], vec![sym("ret"), vec![None]]]
                            ],
                            vec![sym("tailcall"), "rt_acr_tcp_listen_publish", sym("lfd"), 16]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_tcp_listen_reuseport",
            vec![vec![sym("port_val"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("call-void"), "rt_w1s_chk_cap", 8],
            vec![
                sym("let"),
                vec![vec![sym("pw"), sym("i64"), vec![sym("val->i64"), sym("port_val")]]],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("pw"), 7], 0],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("raw_p"), sym("i64"), vec![sym("sar"), sym("pw"), 3]],
                        vec![sym("bind_ip"), sym("i64"), vec![sym("if"), vec![sym("<"), sym("raw_p"), 0], 0, 16777343]],
                        vec![
                            sym("port"),
                            sym("i64"),
                            vec![sym("if"), vec![sym("<"), sym("raw_p"), 0], vec![sym("-"), 0, sym("raw_p")], sym("raw_p")]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("or"), vec![sym("<"), sym("port"), 0], vec![sym(">"), sym("port"), 65535]],
                        vec![sym("ret"), vec![None]]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("lfd"), sym("i64"), vec![sym("sys"), sym("socket"), 2, 526337, 0]]],
                        vec![sym("if"), vec![sym("<"), sym("lfd"), 0], vec![sym("ret"), vec![None]]],
                        vec![
                            sym("let"),
                            vec![
                                vec![sym("one_i"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 8]]],
                                vec![sym("sa_i"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 16]]]
                            ],
                            vec![
                                sym("store"),
                                sym("i32"),
                                vec![sym("i64->ptr"), sym("one_i")],
                                0,
                                vec![sym("trunc"), sym("i32"), 1]
                            ],
                            vec![sym("sys-void"), sym("setsockopt"), sym("lfd"), 1, 2, sym("one_i"), 4],
                            vec![
                                sym("if"),
                                vec![sym("<"), vec![sym("sys"), sym("setsockopt"), sym("lfd"), 1, 15, sym("one_i"), 4], 0],
                                vec![sym("progn"), vec![sym("sys-void"), sym("close"), sym("lfd")], vec![sym("ret"), vec![None]]]
                            ],
                            vec![sym("memset"), vec![sym("i64->ptr"), sym("sa_i")], 0, 16],
                            vec![
                                sym("store"),
                                sym("i16"),
                                vec![sym("i64->ptr"), sym("sa_i")],
                                0,
                                vec![sym("trunc"), sym("i16"), 2]
                            ],
                            vec![
                                sym("store"),
                                sym("i8"),
                                vec![sym("i64->ptr"), sym("sa_i")],
                                2,
                                vec![sym("trunc"), sym("i8"), vec![sym("and"), vec![sym("shr"), sym("port"), 8], 255]]
                            ],
                            vec![
                                sym("store"),
                                sym("i8"),
                                vec![sym("i64->ptr"), sym("sa_i")],
                                3,
                                vec![sym("trunc"), sym("i8"), vec![sym("and"), sym("port"), 255]]
                            ],
                            vec![
                                sym("store"),
                                sym("i32"),
                                vec![sym("i64->ptr"), sym("sa_i")],
                                4,
                                vec![sym("trunc"), sym("i32"), sym("bind_ip")]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("<"), vec![sym("sys"), sym("bind"), sym("lfd"), sym("sa_i"), 16], 0],
                                vec![sym("progn"), vec![sym("sys-void"), sym("close"), sym("lfd")], vec![sym("ret"), vec![None]]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("<"), vec![sym("sys"), sym("listen"), sym("lfd"), 4096], 0],
                                vec![sym("progn"), vec![sym("sys-void"), sym("close"), sym("lfd")], vec![sym("ret"), vec![None]]]
                            ],
                            vec![sym("tailcall"), "rt_acr_tcp_listen_publish", sym("lfd"), 16]
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// Emit IPv6 reuseport listen, accept, connect and the read entry point.
// local
fn xa_acr_reactor_tcp_accept_routines() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_acr_tcp6_listen_reuseport",
            vec![vec![sym("port_val"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("call-void"), "rt_w1s_chk_cap", 8],
            vec![
                sym("let"),
                vec![vec![sym("pw"), sym("i64"), vec![sym("val->i64"), sym("port_val")]]],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("pw"), 7], 0],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("raw_p"), sym("i64"), vec![sym("sar"), sym("pw"), 3]],
                        vec![sym("loopback"), sym("i64"), vec![sym("if"), vec![sym("<"), sym("raw_p"), 0], 0, 1]],
                        vec![
                            sym("port"),
                            sym("i64"),
                            vec![sym("if"), vec![sym("<"), sym("raw_p"), 0], vec![sym("-"), 0, sym("raw_p")], sym("raw_p")]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("or"), vec![sym("<"), sym("port"), 0], vec![sym(">"), sym("port"), 65535]],
                        vec![sym("ret"), vec![None]]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("lfd"), sym("i64"), vec![sym("sys"), sym("socket"), 10, 526337, 0]]],
                        vec![sym("if"), vec![sym("<"), sym("lfd"), 0], vec![sym("ret"), vec![None]]],
                        vec![
                            sym("let"),
                            vec![
                                vec![sym("one_i"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 8]]],
                                vec![sym("sa_i"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 32]]]
                            ],
                            vec![
                                sym("store"),
                                sym("i32"),
                                vec![sym("i64->ptr"), sym("one_i")],
                                0,
                                vec![sym("trunc"), sym("i32"), 1]
                            ],
                            vec![sym("sys-void"), sym("setsockopt"), sym("lfd"), 1, 2, sym("one_i"), 4],
                            vec![
                                sym("if"),
                                vec![sym("<"), vec![sym("sys"), sym("setsockopt"), sym("lfd"), 1, 15, sym("one_i"), 4], 0],
                                vec![sym("progn"), vec![sym("sys-void"), sym("close"), sym("lfd")], vec![sym("ret"), vec![None]]]
                            ],
                            vec![sym("memset"), vec![sym("i64->ptr"), sym("sa_i")], 0, 28],
                            vec![
                                sym("store"),
                                sym("i16"),
                                vec![sym("i64->ptr"), sym("sa_i")],
                                0,
                                vec![sym("trunc"), sym("i16"), 10]
                            ],
                            vec![
                                sym("store"),
                                sym("i8"),
                                vec![sym("i64->ptr"), sym("sa_i")],
                                2,
                                vec![sym("trunc"), sym("i8"), vec![sym("and"), vec![sym("shr"), sym("port"), 8], 255]]
                            ],
                            vec![
                                sym("store"),
                                sym("i8"),
                                vec![sym("i64->ptr"), sym("sa_i")],
                                3,
                                vec![sym("trunc"), sym("i8"), vec![sym("and"), sym("port"), 255]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("loopback"), 0],
                                vec![
                                    sym("store"),
                                    sym("i8"),
                                    vec![sym("i64->ptr"), sym("sa_i")],
                                    23,
                                    vec![sym("trunc"), sym("i8"), 1]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("<"), vec![sym("sys"), sym("bind"), sym("lfd"), sym("sa_i"), 28], 0],
                                vec![sym("progn"), vec![sym("sys-void"), sym("close"), sym("lfd")], vec![sym("ret"), vec![None]]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("<"), vec![sym("sys"), sym("listen"), sym("lfd"), 4096], 0],
                                vec![sym("progn"), vec![sym("sys-void"), sym("close"), sym("lfd")], vec![sym("ret"), vec![None]]]
                            ],
                            vec![sym("tailcall"), "rt_acr_tcp_listen_publish", sym("lfd"), 28]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_tcp_accept",
            vec![vec![sym("lfd_val"), sym("val")], vec![sym("timeout_ms_val"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("call-void"), "rt_w1s_chk_cap", 8],
            vec![
                sym("let"),
                vec![
                    vec![sym("lw"), sym("i64"), vec![sym("val->i64"), sym("lfd_val")]],
                    vec![sym("tw"), sym("i64"), vec![sym("val->i64"), sym("timeout_ms_val")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("and"), sym("lw"), 7], 0],
                        vec![sym("!="), vec![sym("and"), sym("tw"), 7], 0]
                    ],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("lh"), sym("i64"), vec![sym("sar"), sym("lw"), 3]],
                        vec![sym("lfd"), sym("i64"), vec![sym("call"), "rt_acr_tcp_fd_get", sym("lh")]],
                        vec![sym("tmo_ms"), sym("i64"), vec![sym("sar"), sym("tw"), 3]],
                        vec![sym("dp"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 8]]]
                    ],
                    vec![sym("if"), vec![sym("<"), sym("lfd"), 0], vec![sym("ret"), vec![None]]],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("dp")], 0, -1],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("cfd"),
                                sym("i64"),
                                vec![sym("call"), "rt_acr_upb_accept", sym("lh"), sym("lfd"), sym("tmo_ms"), sym("dp")]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("cfd"), -1000],
                            vec![
                                sym("set!"),
                                sym("cfd"),
                                vec![
                                    sym("call"),
                                    "rt_acr_tcp_accept_poll",
                                    sym("lh"),
                                    sym("lfd"),
                                    sym("tmo_ms"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("dp")], 0]
                                ]
                            ]
                        ],
                        vec![sym("call-void"), "rt_acr_tcp_fd_put", sym("lh")],
                        vec![sym("if"), vec![sym("<"), sym("cfd"), 0], vec![sym("ret"), vec![None]]],
                        vec![sym("tailcall"), "rt_acr_tcp_accept_publish", sym("cfd")]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_tcp_accept_poll",
            vec![
                vec![sym("lh"), sym("i64")],
                vec![sym("lfd"), sym("i64")],
                vec![sym("tmo_ms"), sym("i64")],
                vec![sym("dl"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("deadline"), sym("i64"), sym("dl")],
                    vec![
                        sym("act"),
                        sym("i64"),
                        vec![
                            sym("load"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("+"), vec![sym("tc-load"), sym("base")], 122888]],
                            0
                        ]
                    ]
                ],
                vec![
                    sym("while"),
                    vec![sym("=="), 1, 1],
                    vec![
                        sym("if"),
                        vec![
                            sym("and"),
                            vec![sym("!="), sym("act"), 0],
                            vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 192], 2]
                        ],
                        vec![sym("ret"), -4]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), vec![sym("call"), "rt_acr_tcp_fd_live_p", sym("lh")], 0],
                        vec![sym("ret"), -9]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("saved"), sym("i64"), vec![sym("call"), "rt_acr_upb_accept_saved", sym("lh"), -1]]],
                        vec![
                            sym("if"),
                            vec![sym(">="), sym("saved"), 0],
                            vec![
                                sym("tailcall"),
                                "rt_acr_upb_accept_result",
                                sym("act"),
                                sym("lh"),
                                sym("lfd"),
                                vec![sym("+"), sym("saved"), 1]
                            ]
                        ]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("epp"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("tmo_ms"), 0],
                                    0,
                                    vec![sym("call"), "rt_acr_reactor_fdep_ptr", sym("lfd")]
                                ]
                            ],
                            vec![
                                sym("tok"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    vec![sym("u<"), sym("lfd"), 1048576],
                                    vec![
                                        sym("+"),
                                        vec![
                                            sym("if"),
                                            vec![sym("=="), sym("epp"), 0],
                                            0,
                                            vec![
                                                sym("zext"),
                                                sym("i64"),
                                                vec![sym("load-acq"), sym("i32"), vec![sym("i64->ptr"), sym("epp")], 0]
                                            ]
                                        ],
                                        1
                                    ],
                                    0
                                ]
                            ],
                            vec![sym("rc"), sym("i64"), vec![sym("sys"), sym("accept4"), sym("lfd"), 0, 0, 526336]],
                            vec![sym("wdl"), sym("i64"), -1]
                        ],
                        vec![sym("if"), vec![sym("=="), sym("rc"), -4], vec![sym("continue")]],
                        vec![
                            sym("if"),
                            vec![sym("or"), vec![sym("!="), sym("rc"), -11], vec![sym("=="), sym("tmo_ms"), 0]],
                            vec![sym("ret"), sym("rc")]
                        ],
                        vec![
                            sym("if"),
                            vec![sym(">"), sym("tmo_ms"), 0],
                            vec![
                                sym("let-mv"),
                                vec![vec![sym("d2"), sym("i64")], vec![sym("w2"), sym("i64")]],
                                vec![sym("call"), "rt_acr_net_wait_dl", sym("deadline"), sym("tmo_ms")],
                                vec![sym("set!"), sym("deadline"), sym("d2")],
                                vec![sym("set!"), sym("wdl"), sym("w2")]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("and"), vec![sym(">"), sym("tmo_ms"), 0], vec![sym("<"), sym("wdl"), 0]],
                                vec![
                                    sym("<="),
                                    vec![
                                        sym("call"),
                                        "rt_acr_reactor_wait_fd_tok",
                                        sym("lfd"),
                                        1,
                                        sym("wdl"),
                                        vec![sym("+"), sym("lh"), 1],
                                        sym("tok")
                                    ],
                                    0
                                ]
                            ],
                            vec![sym("ret"), -11]
                        ]
                    ]
                ],
                vec![sym("ret"), -11]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_tcp_accept_publish",
            vec![vec![sym("cfd"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("one_i"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 8]]]],
                vec![
                    sym("store"),
                    sym("i32"),
                    vec![sym("i64->ptr"), sym("one_i")],
                    0,
                    vec![sym("trunc"), sym("i32"), 1]
                ],
                vec![sym("sys-void"), sym("setsockopt"), sym("cfd"), 6, 1, sym("one_i"), 4],
                vec![sym("tailcall"), "rt_acr_tcp_fd_publish_stream", sym("cfd")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_tcp_connect",
            vec![
                vec![sym("host_str"), sym("val")],
                vec![sym("port_val"), sym("val")],
                vec![sym("timeout_ms_val"), sym("val")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![sym("call-void"), "rt_w1s_chk_cap", 8],
            vec![
                sym("let"),
                vec![
                    vec![sym("hw"), sym("i64"), vec![sym("val->i64"), sym("host_str")]],
                    vec![sym("pw"), sym("i64"), vec![sym("val->i64"), sym("port_val")]],
                    vec![sym("tw"), sym("i64"), vec![sym("val->i64"), sym("timeout_ms_val")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("hw"), 7], 2],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_str"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("and"), sym("pw"), 7], 0],
                        vec![sym("!="), vec![sym("and"), sym("tw"), 7], 0]
                    ],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("ho"), sym("i64"), vec![sym("-"), sym("hw"), 2]],
                        vec![sym("hlen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ho")], 8]],
                        vec![sym("port"), sym("i64"), vec![sym("sar"), sym("pw"), 3]],
                        vec![sym("tmo_ms"), sym("i64"), vec![sym("sar"), sym("tw"), 3]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("or"), vec![sym("<"), sym("port"), 1], vec![sym(">"), sym("port"), 65535]],
                        vec![sym("ret"), vec![None]]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("ip"),
                                sym("i64"),
                                vec![sym("call"), "rt_w2p_parse_ipv4", vec![sym("+"), sym("ho"), 16], sym("hlen")]
                            ]
                        ],
                        vec![sym("if"), vec![sym("<"), sym("ip"), 0], vec![sym("ret"), vec![None]]],
                        vec![
                            sym("let"),
                            vec![vec![sym("fd"), sym("i64"), vec![sym("sys"), sym("socket"), 2, 526337, 0]]],
                            vec![sym("if"), vec![sym("<"), sym("fd"), 0], vec![sym("ret"), vec![None]]],
                            vec![
                                sym("let"),
                                vec![
                                    vec![sym("one_i"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 8]]],
                                    vec![sym("sa_i"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 16]]],
                                    vec![sym("deadline"), sym("i64"), -1]
                                ],
                                vec![
                                    sym("store"),
                                    sym("i32"),
                                    vec![sym("i64->ptr"), sym("one_i")],
                                    0,
                                    vec![sym("trunc"), sym("i32"), 1]
                                ],
                                vec![sym("sys-void"), sym("setsockopt"), sym("fd"), 6, 1, sym("one_i"), 4],
                                vec![sym("memset"), vec![sym("i64->ptr"), sym("sa_i")], 0, 16],
                                vec![
                                    sym("store"),
                                    sym("i16"),
                                    vec![sym("i64->ptr"), sym("sa_i")],
                                    0,
                                    vec![sym("trunc"), sym("i16"), 2]
                                ],
                                vec![
                                    sym("store"),
                                    sym("i8"),
                                    vec![sym("i64->ptr"), sym("sa_i")],
                                    2,
                                    vec![sym("trunc"), sym("i8"), vec![sym("and"), vec![sym("shr"), sym("port"), 8], 255]]
                                ],
                                vec![
                                    sym("store"),
                                    sym("i8"),
                                    vec![sym("i64->ptr"), sym("sa_i")],
                                    3,
                                    vec![sym("trunc"), sym("i8"), vec![sym("and"), sym("port"), 255]]
                                ],
                                vec![
                                    sym("store"),
                                    sym("i32"),
                                    vec![sym("i64->ptr"), sym("sa_i")],
                                    4,
                                    vec![sym("trunc"), sym("i32"), sym("ip")]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym(">"), sym("tmo_ms"), 0],
                                    vec![
                                        sym("let"),
                                        vec![vec![sym("now"), sym("i64"), vec![sym("call"), "rt_acr_now_ns"]]],
                                        vec![
                                            sym("if"),
                                            vec![sym("<"), sym("now"), 0],
                                            vec![sym("progn"), vec![sym("sys-void"), sym("close"), sym("fd")], vec![sym("ret"), vec![None]]]
                                        ],
                                        vec![
                                            sym("let"),
                                            vec![
                                                vec![
                                                    sym("tc"),
                                                    sym("i64"),
                                                    vec![sym("if"), vec![sym(">"), sym("tmo_ms"), 86400000], 86400000, sym("tmo_ms")]
                                                ]
                                            ],
                                            vec![sym("set!"), sym("deadline"), vec![sym("+"), sym("now"), vec![sym("*"), sym("tc"), 1000000]]]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("rc"), sym("i64"), vec![sym("sys"), sym("connect"), sym("fd"), sym("sa_i"), 16]]],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), sym("rc"), 0],
                                        vec![sym("tailcall"), "rt_acr_tcp_fd_publish_stream", sym("fd")]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![
                                            sym("or"),
                                            vec![sym("=="), sym("rc"), -115],
                                            vec![sym("=="), sym("rc"), -114],
                                            vec![sym("=="), sym("rc"), -4]
                                        ],
                                        vec![
                                            sym("progn"),
                                            vec![
                                                sym("if"),
                                                vec![
                                                    sym("=="),
                                                    vec![sym("call"), "rt_acr_connect_wait", sym("fd"), sym("tmo_ms"), sym("deadline")],
                                                    0
                                                ],
                                                vec![sym("progn"), vec![sym("sys-void"), sym("close"), sym("fd")], vec![sym("ret"), vec![None]]]
                                            ],
                                            vec![sym("tailcall"), "rt_acr_tcp_fd_publish_stream", sym("fd")]
                                        ]
                                    ],
                                    vec![sym("sys-void"), sym("close"), sym("fd")],
                                    vec![sym("ret"), vec![None]]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// Emit the TCP read entry point with direct worker-pinned fast dispatch.
// local
fn xa_acr_reactor_tcp_read_entry_routines() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_acr_tcp_read",
            vec![
                vec![sym("fd_val"), sym("val")],
                vec![sym("max_bytes_val"), sym("val")],
                vec![sym("timeout_ms_val"), sym("val")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("cw"),
                        sym("i64"),
                        vec![
                            sym("load"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("+"), vec![sym("tc-load"), sym("base")], 122896]],
                            0
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("cw"), 0],
                    vec![
                        sym("tailcall"),
                        "rt_acr_tcp_read_stk",
                        sym("fd_val"),
                        sym("max_bytes_val"),
                        sym("timeout_ms_val")
                    ]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("fw"), sym("i64"), vec![sym("val->i64"), sym("fd_val")]],
                        vec![sym("mw"), sym("i64"), vec![sym("val->i64"), sym("max_bytes_val")]],
                        vec![sym("tw"), sym("i64"), vec![sym("val->i64"), sym("timeout_ms_val")]]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("=="),
                            vec![sym("and"), vec![sym("or"), vec![sym("or"), sym("fw"), sym("mw")], sym("tw")], 7],
                            0
                        ],
                        vec![
                            sym("let"),
                            vec![
                                vec![sym("max_b"), sym("i64"), vec![sym("sar"), sym("mw"), 3]],
                                vec![sym("th"), sym("i64"), vec![sym("sar"), sym("fw"), 3]]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("and"),
                                    vec![sym(">"), sym("max_b"), 0],
                                    vec![sym("<="), sym("max_b"), 65536],
                                    vec![sym(">="), sym("th"), 1048576],
                                    vec![sym("u<"), sym("th"), 1152921504606846976],
                                    vec![
                                        sym("=="),
                                        vec![
                                            sym("load-acq"),
                                            sym("i64"),
                                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_uring_pbuf_on"]],
                                            0
                                        ],
                                        0
                                    ]
                                ],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("pins"),
                                            sym("i64"),
                                            vec![
                                                sym("load-acq"),
                                                sym("i64"),
                                                vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_tcp_fd_pins"]],
                                                0
                                            ]
                                        ],
                                        vec![
                                            sym("tbl_p"),
                                            sym("i64"),
                                            vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_tcp_fd_tbl"]], 0]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("and"), vec![sym("!="), sym("pins"), 0], vec![sym("!="), sym("tbl_p"), 0]],
                                        vec![
                                            sym("let"),
                                            vec![
                                                vec![
                                                    sym("st0"),
                                                    sym("i64"),
                                                    vec![
                                                        sym("load-acq"),
                                                        sym("i64"),
                                                        vec![
                                                            sym("i64->ptr"),
                                                            vec![sym("+"), sym("tbl_p"), vec![sym("shl"), vec![sym("and"), sym("th"), 1048575], 6]]
                                                        ],
                                                        8
                                                    ]
                                                ]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![
                                                    sym("and"),
                                                    vec![sym("!="), vec![sym("and"), sym("st0"), 4194304], 0],
                                                    vec![
                                                        sym("=="),
                                                        vec![sym("and"), vec![sym("shr"), sym("st0"), 54], 511],
                                                        vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cw")], 72], 1]
                                                    ]
                                                ],
                                                vec![
                                                    sym("progn"),
                                                    vec![
                                                        sym("if"),
                                                        vec![
                                                            sym("and"),
                                                            vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                                                            vec![sym("=="), vec![sym("and"), vec![sym("tc-load"), sym("caps-mask")], 8], 0]
                                                        ],
                                                        vec![sym("tailcall"), "rt_w2p_sb_cap_err_val"]
                                                    ],
                                                    vec![
                                                        sym("tailcall"),
                                                        "rt_acr_tcp_read_pinned",
                                                        sym("th"),
                                                        sym("max_b"),
                                                        vec![sym("sar"), sym("tw"), 3],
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
                vec![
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
}

/// Emit TCP write, sendfile entry and transfer liveness and deadline helpers.
// local
fn xa_acr_reactor_tcp_write_routines() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_acr_tcp_write_slow",
            vec![
                vec![sym("th"), sym("i64")],
                vec![sym("data_str"), sym("val")],
                vec![sym("tmo_ms"), sym("i64")],
                vec![sym("off0"), sym("i64")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("fd"), sym("i64"), vec![sym("call"), "rt_acr_tcp_fd_get", sym("th")]],
                    vec![
                        sym("slen"),
                        sym("i64"),
                        vec![
                            sym("load"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("data_str")], 2]],
                            8
                        ]
                    ],
                    vec![sym("deadline"), sym("i64"), -1],
                    vec![sym("off"), sym("i64"), sym("off0")],
                    vec![sym("ok"), sym("i64"), 1]
                ],
                vec![sym("if"), vec![sym("<"), sym("fd"), 0], vec![sym("ret"), vec![None]]],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("off"), 0],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("u"),
                                sym("val"),
                                vec![sym("call"), "rt_acr_upb_write", sym("th"), sym("fd"), sym("data_str"), sym("tmo_ms")]
                            ]
                        ],
                        vec![sym("if"), vec![sym("!="), vec![sym("val->i64"), sym("u")], -8], vec![sym("ret"), sym("u")]]
                    ]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("off"), sym("slen")],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("p"),
                                sym("i64"),
                                vec![
                                    sym("+"),
                                    vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("data_str")], 2], 16],
                                    sym("off")
                                ]
                            ],
                            vec![
                                sym("rc"),
                                sym("i64"),
                                vec![
                                    sym("sys"),
                                    sym("sendto"),
                                    sym("fd"),
                                    sym("p"),
                                    vec![sym("-"), sym("slen"), sym("off")],
                                    16448,
                                    0,
                                    0
                                ]
                            ]
                        ],
                        vec![sym("if"), vec![sym("=="), sym("rc"), -4], vec![sym("continue")]],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("rc"), -11],
                            vec![
                                sym("let"),
                                vec![vec![sym("wdl"), sym("i64"), -1]],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("tmo_ms"), 0],
                                    vec![sym("progn"), vec![sym("set!"), sym("ok"), 0], vec![sym("break")]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym(">"), sym("tmo_ms"), 0],
                                    vec![
                                        sym("let-mv"),
                                        vec![vec![sym("d2"), sym("i64")], vec![sym("w2"), sym("i64")]],
                                        vec![sym("call"), "rt_acr_net_wait_dl", sym("deadline"), sym("tmo_ms")],
                                        vec![sym("set!"), sym("deadline"), sym("d2")],
                                        vec![sym("set!"), sym("wdl"), sym("w2")]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("and"), vec![sym(">"), sym("tmo_ms"), 0], vec![sym("<"), sym("wdl"), 0]],
                                    vec![sym("progn"), vec![sym("set!"), sym("ok"), 0], vec![sym("break")]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("<="),
                                        vec![
                                            sym("call"),
                                            "rt_acr_reactor_wait_fd_dl",
                                            sym("fd"),
                                            4,
                                            sym("wdl"),
                                            vec![sym("+"), sym("th"), 1]
                                        ],
                                        0
                                    ],
                                    vec![sym("progn"), vec![sym("set!"), sym("ok"), 0], vec![sym("break")]]
                                ],
                                vec![sym("continue")]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("<="), sym("rc"), 0],
                            vec![sym("progn"), vec![sym("set!"), sym("ok"), 0], vec![sym("break")]]
                        ],
                        vec![sym("set!"), sym("off"), vec![sym("+"), sym("off"), sym("rc")]]
                    ]
                ],
                vec![sym("call-void"), "rt_acr_tcp_fd_put", sym("th")],
                vec![
                    sym("ret"),
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("ok"), 0],
                        vec![sym("fix-word"), vec![sym("shl"), sym("off"), 3]],
                        vec![None]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_tcp_write_pinned",
            vec![
                vec![sym("th"), sym("i64")],
                vec![sym("data_str"), sym("val")],
                vec![sym("tmo_ms"), sym("i64")],
                vec![sym("pins"), sym("i64")],
                vec![sym("cw"), sym("i64")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("tbl"),
                        sym("i64"),
                        vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_tcp_fd_tbl"]], 0]
                    ]
                ],
                vec![sym("if"), vec![sym("=="), sym("tbl"), 0], vec![sym("ret"), vec![None]]],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("wid"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cw")], 72]],
                        vec![
                            sym("ep"),
                            sym("i64"),
                            vec![sym("+"), sym("tbl"), vec![sym("shl"), vec![sym("and"), sym("th"), 1048575], 6]]
                        ],
                        vec![sym("ps"), sym("i64"), vec![sym("+"), sym("pins"), vec![sym("shl"), sym("wid"), 6]]]
                    ],
                    vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("ps")], 0, sym("th")],
                    vec![
                        sym("let"),
                        vec![vec![sym("st"), sym("i64"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("ep")], 8]]],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("!="), vec![sym("and"), sym("st"), 2097151], 0],
                                vec![sym("=="), vec![sym("and"), sym("st"), 6291456], 4194304],
                                vec![
                                    sym("=="),
                                    vec![sym("and"), vec![sym("shr"), sym("st"), 54], 511],
                                    vec![sym("+"), sym("wid"), 1]
                                ],
                                vec![
                                    sym("=="),
                                    vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("ep")], 0],
                                    vec![sym("shr"), sym("th"), 20]
                                ],
                                vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("ep")], 40], 0]
                            ],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("slen"),
                                        sym("i64"),
                                        vec![
                                            sym("load"),
                                            sym("i64"),
                                            vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("data_str")], 2]],
                                            8
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("slen"), 0],
                                    vec![
                                        sym("progn"),
                                        vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("ps")], 0, 0],
                                        vec![sym("ret"), vec![sym("fix-word"), 0]]
                                    ]
                                ],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![sym("fd"), sym("i64"), vec![sym("-"), vec![sym("and"), sym("st"), 2097151], 1]],
                                        vec![sym("rc"), sym("i64"), -4]
                                    ],
                                    vec![
                                        sym("while"),
                                        vec![sym("=="), sym("rc"), -4],
                                        vec![
                                            sym("set!"),
                                            sym("rc"),
                                            vec![
                                                sym("sys"),
                                                sym("sendto"),
                                                sym("fd"),
                                                vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("data_str")], 2], 16],
                                                sym("slen"),
                                                16448,
                                                0,
                                                0
                                            ]
                                        ]
                                    ],
                                    vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("ps")], 0, 0],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), sym("rc"), sym("slen")],
                                        vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("rc"), 3]]]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), sym("rc"), -11],
                                        vec![
                                            sym("if"),
                                            vec![sym("=="), sym("tmo_ms"), 0],
                                            vec![sym("ret"), vec![None]],
                                            vec![sym("tailcall"), "rt_acr_tcp_write_slow", sym("th"), sym("data_str"), sym("tmo_ms"), 0]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym(">"), sym("rc"), 0],
                                        vec![sym("tailcall"), "rt_acr_tcp_write_slow", sym("th"), sym("data_str"), sym("tmo_ms"), sym("rc")]
                                    ],
                                    vec![sym("ret"), vec![None]]
                                ]
                            ],
                            vec![
                                sym("progn"),
                                vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("ps")], 0, 0],
                                vec![sym("tailcall"), "rt_acr_tcp_write_slow", sym("th"), sym("data_str"), sym("tmo_ms"), 0]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_tcp_write_err",
            vec![vec![sym("kind"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("=="), sym("kind"), 0],
                vec![sym("call-void"), "rt_err_not_num"],
                vec![sym("call-void"), "rt_err_not_str"]
            ],
            vec![sym("ret"), vec![None]]
        ],
        vec![
            sym("routine"),
            "rt_acr_tcp_write",
            vec![
                vec![sym("fd_val"), sym("val")],
                vec![sym("data_str"), sym("val")],
                vec![sym("timeout_ms_val"), sym("val")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![
                    sym("and"),
                    vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                    vec![sym("=="), vec![sym("and"), vec![sym("tc-load"), sym("caps-mask")], 8], 0]
                ],
                vec![sym("tailcall"), "rt_w2p_sb_cap_err_val"]
            ],
            vec![
                sym("let"),
                vec![
                    vec![sym("fw"), sym("i64"), vec![sym("val->i64"), sym("fd_val")]],
                    vec![sym("dw"), sym("i64"), vec![sym("val->i64"), sym("data_str")]],
                    vec![sym("tw"), sym("i64"), vec![sym("val->i64"), sym("timeout_ms_val")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("and"), sym("fw"), 7], 0],
                        vec![sym("!="), vec![sym("and"), sym("tw"), 7], 0]
                    ],
                    vec![sym("tailcall"), "rt_acr_tcp_write_err", 0]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("and"), sym("dw"), 7], 5],
                    vec![sym("tailcall"), "rt_acr_tcp_xfer", sym("fd_val"), sym("data_str"), sym("timeout_ms_val"), 0]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("dw"), 7], 2],
                    vec![sym("tailcall"), "rt_acr_tcp_write_err", 1]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("th"), sym("i64"), vec![sym("sar"), sym("fw"), 3]],
                        vec![sym("tmo_ms"), sym("i64"), vec![sym("sar"), sym("tw"), 3]],
                        vec![
                            sym("pins"),
                            sym("i64"),
                            vec![
                                sym("load-acq"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_tcp_fd_pins"]],
                                0
                            ]
                        ],
                        vec![
                            sym("cw"),
                            sym("i64"),
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("pins"), 0],
                                vec![
                                    sym("load"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), vec![sym("+"), vec![sym("tc-load"), sym("base")], 122896]],
                                    0
                                ],
                                0
                            ]
                        ],
                        vec![
                            sym("on"),
                            sym("i64"),
                            vec![
                                sym("load-acq"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_uring_pbuf_on"]],
                                0
                            ]
                        ],
                        vec![
                            sym("slen"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("dw"), 2]], 8]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("and"),
                            vec![sym("!="), sym("cw"), 0],
                            vec![sym(">="), sym("th"), 1048576],
                            vec![sym("u<"), sym("th"), 1152921504606846976],
                            vec![
                                sym("or"),
                                vec![sym("=="), sym("on"), 0],
                                vec![
                                    sym("and"),
                                    vec![sym("=="), vec![sym("and"), sym("on"), 65536], 0],
                                    vec![sym("<="), sym("slen"), 65536],
                                    vec![
                                        sym("or"),
                                        vec![sym("<"), sym("slen"), 16384],
                                        vec![
                                            sym("=="),
                                            vec![
                                                sym("and"),
                                                vec![
                                                    sym("load-acq"),
                                                    sym("i64"),
                                                    vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_uring_p3_ok"]],
                                                    0
                                                ],
                                                4
                                            ],
                                            0
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        vec![
                            sym("tailcall"),
                            "rt_acr_tcp_write_pinned",
                            sym("th"),
                            sym("data_str"),
                            sym("tmo_ms"),
                            sym("pins"),
                            sym("cw")
                        ]
                    ],
                    vec![sym("tailcall"), "rt_acr_tcp_write_slow", sym("th"), sym("data_str"), sym("tmo_ms"), 0]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_tcp_sendfile",
            vec![
                vec![sym("fd_val"), sym("val")],
                vec![sym("spec"), sym("val")],
                vec![sym("timeout_ms_val"), sym("val")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![sym("call-void"), "rt_w1s_chk_cap", 8],
            vec![sym("call-void"), "rt_w1s_chk_cap", 2],
            vec![
                sym("let"),
                vec![
                    vec![sym("fw"), sym("i64"), vec![sym("val->i64"), sym("fd_val")]],
                    vec![sym("sw"), sym("i64"), vec![sym("val->i64"), sym("spec")]],
                    vec![sym("tw"), sym("i64"), vec![sym("val->i64"), sym("timeout_ms_val")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("and"), sym("fw"), 7], 0],
                        vec![sym("!="), vec![sym("and"), sym("tw"), 7], 0]
                    ],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("sw"), 7], 5],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_str"], vec![sym("ret"), vec![None]]]
                ],
                vec![sym("tailcall"), "rt_acr_tcp_xfer", sym("fd_val"), sym("spec"), sym("timeout_ms_val"), 1]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_xfer_live",
            vec![vec![sym("act"), sym("i64")], vec![sym("deadline"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 192], 2],
                vec![sym("ret"), 0]
            ],
            vec![sym("if"), vec![sym("<"), sym("deadline"), 0], vec![sym("ret"), 1]],
            vec![
                sym("let"),
                vec![vec![sym("now"), sym("i64"), vec![sym("call"), "rt_acr_now_ns"]]],
                vec![
                    sym("ret"),
                    vec![
                        sym("if"),
                        vec![sym("or"), vec![sym("<"), sym("now"), 0], vec![sym(">="), sym("now"), sym("deadline")]],
                        0,
                        1
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_xfer_deadline",
            vec![vec![sym("tmo_ms"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("if"), vec![sym("<="), sym("tmo_ms"), 0], vec![sym("ret"), -1]],
            vec![
                sym("let"),
                vec![vec![sym("now"), sym("i64"), vec![sym("call"), "rt_acr_now_ns"]]],
                vec![sym("if"), vec![sym("<"), sym("now"), 0], vec![sym("ret"), 0]],
                vec![
                    sym("ret"),
                    vec![
                        sym("+"),
                        sym("now"),
                        vec![
                            sym("*"),
                            vec![sym("if"), vec![sym(">"), sym("tmo_ms"), 86400000], 86400000, sym("tmo_ms")],
                            1000000
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// Emit the shared non-blocking transfer loop.
// local
fn xa_acr_reactor_tcp_xfer_routines() -> Val {
    vec![vec![sym("routine"), "rt_acr_tcp_xfer", vec![
        vec![sym("fd_val"), sym("val")],
        vec![sym("spec"), sym("val")],
        vec![sym("timeout_ms_val"), sym("val")],
        vec![sym("allow_file"), sym("i64")]
    ], sym("->"), vec![sym("val")], vec![sym("let*"), vec![
        vec![sym("fw"), sym("i64"), vec![sym("val->i64"), sym("fd_val")]],
        vec![sym("sw"), sym("i64"), vec![sym("val->i64"), sym("spec")]],
        vec![sym("tw"), sym("i64"), vec![sym("val->i64"), sym("timeout_ms_val")]],
        vec![sym("so"), sym("i64"), vec![sym("-"), sym("sw"), 5]]
    ], vec![
        sym("if"),
        vec![
            sym("or"),
            vec![
                sym("!="),
                vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("so")], 0], 248],
                104
            ],
            vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("so")], 8], 5]
        ],
        vec![sym("progn"), vec![sym("call-void"), "rt_err_not_str"], vec![sym("ret"), vec![None]]]
    ], vec![sym("let"), vec![
        vec![sym("e0"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("so")], 16]],
        vec![sym("e1"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("so")], 24]],
        vec![sym("e2"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("so")], 32]],
        vec![sym("e3"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("so")], 40]],
        vec![sym("e4"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("so")], 48]]
    ], vec![
        sym("if"),
        vec![
            sym("or"),
            vec![sym("!="), vec![sym("and"), sym("e0"), 7], 0],
            vec![sym("!="), vec![sym("and"), sym("e1"), 7], 2],
            vec![sym("!="), vec![sym("and"), sym("e2"), 7], 0],
            vec![sym("!="), vec![sym("and"), sym("e3"), 7], 0],
            vec![sym("!="), vec![sym("and"), sym("e4"), 7], 2]
        ],
        vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), vec![None]]]
    ], vec![sym("let"), vec![
        vec![sym("op"), sym("i64"), vec![sym("sar"), sym("e0"), 3]],
        vec![sym("th"), sym("i64"), vec![sym("sar"), sym("fw"), 3]],
        vec![sym("tmo_ms"), sym("i64"), vec![sym("sar"), sym("tw"), 3]],
        vec![sym("a"), sym("i64"), vec![sym("sar"), sym("e2"), 3]],
        vec![sym("b"), sym("i64"), vec![sym("sar"), sym("e3"), 3]]
    ], vec![
        sym("if"),
        vec![sym("!="), vec![sym("if"), vec![sym("=="), sym("op"), 1], 1, 0], sym("allow_file")],
        vec![sym("ret"), vec![None]]
    ], vec![
        sym("if"),
        vec![sym("=="), sym("op"), 3],
        vec![
            sym("ret"),
            vec![sym("fix-word"), vec![sym("shl"), vec![sym("call"), "rt_acr_uring_probe"], 3]]
        ]
    ], vec![
        sym("if"),
        vec![sym("=="), sym("op"), 4],
        vec![
            sym("ret"),
            vec![sym("fix-word"), vec![sym("shl"), vec![sym("call"), "rt_acr_uring_shards"], 3]]
        ]
    ], vec![
        sym("if"),
        vec![sym("=="), sym("op"), 5],
        vec![
            sym("ret"),
            vec![sym("fix-word"), vec![sym("shl"), vec![sym("call"), "rt_acr_upb_test_stat", sym("a")], 3]]
        ]
    ], vec![
        sym("if"),
        vec![sym("=="), sym("op"), 6],
        vec![
            sym("let"),
            vec![vec![sym("fd"), sym("i64"), vec![sym("call"), "rt_acr_tcp_fd_get", sym("th")]]],
            vec![sym("if"), vec![sym("<"), sym("fd"), 0], vec![sym("ret"), vec![None]]],
            vec![
                sym("let"),
                vec![vec![sym("rc"), sym("i64"), vec![sym("sys"), sym("shutdown"), sym("fd"), 1]]],
                vec![sym("call-void"), "rt_acr_tcp_fd_put", sym("th")],
                vec![
                    sym("ret"),
                    vec![sym("if"), vec![sym("<"), sym("rc"), 0], vec![None], vec![sym("fix-word"), 0]]
                ]
            ]
        ]
    ], vec![sym("if"), vec![sym("=="), sym("op"), 1], vec![sym("progn"), vec![sym("call-void"), "rt_w1s_chk_cap", 2], vec![
        sym("let*"),
        vec![
            vec![
                sym("po"),
                sym("i64"),
                vec![
                    sym("-"),
                    vec![
                        sym("load"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("spec")], 5]],
                        24
                    ],
                    2
                ]
            ],
            vec![sym("plen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("po")], 8]],
            vec![sym("pstack"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 4096]]]
        ],
        vec![
            sym("if"),
            vec![
                sym("or"),
                vec![sym("<"), sym("a"), 0],
                vec![sym("<="), sym("plen"), 0],
                vec![sym(">="), sym("plen"), 4096]
            ],
            vec![sym("ret"), vec![sym("fix-word"), -8]]
        ],
        vec![
            sym("let-mv"),
            vec![vec![sym("cpath"), sym("i64")], vec![sym("_pcap"), sym("i64")]],
            vec![
                sym("call"),
                "rt_acr_dio_detach_cstr",
                vec![sym("+"), sym("po"), 16],
                sym("plen"),
                sym("pstack")
            ],
            vec![sym("if"), vec![sym("=="), sym("cpath"), 0], vec![sym("ret"), vec![sym("fix-word"), -8]]],
            vec![
                sym("let*"),
                vec![
                    vec![sym("deadline"), sym("i64"), vec![sym("call"), "rt_acr_xfer_deadline", sym("tmo_ms")]],
                    vec![sym("act"), sym("i64"), vec![sym("call"), "rt_acr_current_actor"]],
                    vec![sym("fd"), sym("i64"), vec![sym("call"), "rt_acr_tcp_fd_get", sym("th")]]
                ],
                vec![sym("if"), vec![sym("<"), sym("fd"), 0], vec![sym("ret"), vec![None]]],
                vec![
                    sym("let-mv"),
                    vec![vec![sym("ffd"), sym("i64")], vec![sym("rem"), sym("i64")]],
                    vec![sym("call"), "rt_acr_tcp_file_open", sym("cpath"), sym("a"), sym("b")],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("xlen"),
                                sym("i64"),
                                vec![
                                    sym("load"),
                                    sym("i64"),
                                    vec![
                                        sym("i64->ptr"),
                                        vec![sym("-"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("spec")], 5]], 48], 2]
                                    ],
                                    8
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("<"), sym("ffd"), 0],
                            vec![
                                sym("progn"),
                                vec![sym("call-void"), "rt_acr_tcp_fd_put", sym("th")],
                                vec![sym("ret"), vec![sym("fix-word"), -8]]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym(">="), vec![sym("+"), sym("rem"), sym("xlen")], 1152921504606846976],
                            vec![
                                sym("progn"),
                                vec![sym("sys-void"), sym("close"), sym("ffd")],
                                vec![sym("call-void"), "rt_acr_tcp_fd_put", sym("th")],
                                vec![sym("ret"), vec![sym("fix-word"), -8]]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), vec![sym("call"), "rt_acr_xfer_live", sym("act"), sym("deadline")], 0],
                            vec![
                                sym("progn"),
                                vec![sym("sys-void"), sym("close"), sym("ffd")],
                                vec![sym("call-void"), "rt_acr_tcp_fd_put", sym("th")],
                                vec![sym("ret"), vec![None]]
                            ]
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("off"), sym("i64"), 0], vec![sym("ok"), sym("i64"), 1]],
                            vec![
                                sym("while"),
                                vec![sym("<"), sym("off"), sym("xlen")],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), vec![sym("call"), "rt_acr_xfer_live", sym("act"), sym("deadline")], 0],
                                    vec![sym("progn"), vec![sym("set!"), sym("ok"), 0], vec![sym("break")]]
                                ],
                                vec![
                                    sym("let*"),
                                    vec![
                                        vec![sym("xs"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("spec")], 5]], 48]],
                                        vec![sym("p"), sym("i64"), vec![sym("+"), vec![sym("+"), vec![sym("-"), sym("xs"), 2], 16], sym("off")]],
                                        vec![sym("left"), sym("i64"), vec![sym("-"), sym("xlen"), sym("off")]],
                                        vec![sym("chunk"), sym("i64"), vec![sym("if"), vec![sym(">"), sym("left"), 262144], 262144, sym("left")]],
                                        vec![sym("rc"), sym("i64"), vec![sym("sys"), sym("sendto"), sym("fd"), sym("p"), sym("chunk"), vec![sym("if"), vec![sym("or"), vec![sym(">"), sym("rem"), 0], vec![sym("<"), sym("chunk"), sym("left")]], 49216, 16448], 0, 0]]
                                    ],
                                    vec![sym("if"), vec![sym("=="), sym("rc"), -4], vec![sym("continue")]],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), sym("rc"), -11],
                                        vec![sym("progn"), vec![sym("if"), vec![sym("=="), sym("tmo_ms"), 0], vec![sym("progn"), vec![sym("set!"), sym("ok"), 0], vec![sym("break")]]], vec![sym("let-mv"), vec![vec![sym("wr"), sym("i64")], vec![sym("d2"), sym("i64")]], vec![sym("call"), "rt_acr_reactor_wait_op", sym("fd"), 4, sym("deadline"), sym("tmo_ms"), vec![sym("+"), sym("th"), 1], 0], vec![sym("set!"), sym("deadline"), sym("d2")], vec![sym("if"), vec![sym("<="), sym("wr"), 0], vec![sym("progn"), vec![sym("set!"), sym("ok"), 0], vec![sym("break")]]]], vec![sym("continue")]]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("<="), sym("rc"), 0],
                                        vec![sym("progn"), vec![sym("set!"), sym("ok"), 0], vec![sym("break")]]
                                    ],
                                    vec![sym("set!"), sym("off"), vec![sym("+"), sym("off"), sym("rc")]]
                                ]
                            ],
                            vec![
                                sym("let"),
                                vec![vec![sym("stp"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 16]]]],
                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("stp")], 0, sym("a")],
                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("stp")], 8, sym("deadline")],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("sent"), sym("i64"), vec![sym("if"), vec![sym("!="), sym("ok"), 0], vec![sym("call"), "rt_acr_tcp_sendfile_impl", sym("th"), sym("fd"), sym("ffd"), sym("rem"), sym("tmo_ms"), sym("stp")], -1]]],
                                    vec![sym("sys-void"), sym("close"), sym("ffd")],
                                    vec![sym("call-void"), "rt_acr_tcp_fd_put", sym("th")],
                                    vec![
                                        sym("ret"),
                                        vec![sym("if"), vec![sym("<"), sym("sent"), 0], vec![None], vec![sym("fix-word"), vec![sym("shl"), vec![sym("+"), sym("off"), sym("sent")], 3]]]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]]], vec![
        sym("if"),
        vec![sym("=="), sym("op"), 2],
        vec![
            sym("let"),
            vec![vec![sym("fd"), sym("i64"), vec![sym("call"), "rt_acr_tcp_fd_get", sym("th")]]],
            vec![sym("if"), vec![sym("<"), sym("fd"), 0], vec![sym("ret"), vec![None]]],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("sfd"),
                        sym("i64"),
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("a"), sym("th")],
                            -1,
                            vec![sym("call"), "rt_acr_tcp_fd_get", sym("a")]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("<"), sym("sfd"), 0],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_acr_tcp_fd_put", sym("th")],
                        vec![sym("ret"), vec![None]]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("tot"),
                            sym("i64"),
                            vec![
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
                    vec![sym("call-void"), "rt_acr_tcp_fd_put", sym("a")],
                    vec![sym("call-void"), "rt_acr_tcp_fd_put", sym("th")],
                    vec![
                        sym("ret"),
                        vec![
                            sym("if"),
                            vec![sym("<"), sym("tot"), 0],
                            vec![None],
                            vec![sym("fix-word"), vec![sym("shl"), sym("tot"), 3]]
                        ]
                    ]
                ]
            ]
        ]
    ], vec![sym("ret"), vec![None]]]]]]]
}

/// Emit sendfile file opening and transfer, the ring probe and TCP close.
// local
fn xa_acr_reactor_tcp_sendfile_routines() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_acr_tcp_file_open",
            vec![vec![sym("cpath"), sym("i64")], vec![sym("off"), sym("i64")], vec![sym("cnt"), sym("i64")]],
            sym("->"),
            vec![sym("i64"), sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("nofollow"),
                        sym("i64"),
                        vec![sym("if"), vec![sym("=="), vec![sym("arch-id")], 0], 131072, 32768]
                    ],
                    vec![
                        sym("oflags"),
                        sym("i64"),
                        vec![
                            sym("or"),
                            526336,
                            vec![sym("if"), vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2], sym("nofollow"), 0]
                        ]
                    ],
                    vec![sym("ffd"), sym("i64"), vec![sym("sys"), sym("openat"), -100, sym("cpath"), sym("oflags"), 0]]
                ],
                vec![sym("if"), vec![sym("<"), sym("ffd"), 0], vec![sym("ret"), -1, 0]],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("st_i"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 48]]],
                        vec![sym("src"), sym("i64"), vec![sym("call"), "rt_acr_dio_stat_fd", sym("ffd"), sym("st_i")]],
                        vec![
                            sym("mode"),
                            sym("i64"),
                            vec![
                                sym("if"),
                                vec![sym("<"), sym("src"), 0],
                                0,
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("st_i")], 0]
                            ]
                        ],
                        vec![
                            sym("fsize"),
                            sym("i64"),
                            vec![
                                sym("if"),
                                vec![sym("<"), sym("src"), 0],
                                0,
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("st_i")], 8]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("<"), sym("src"), 0],
                            vec![sym("!="), vec![sym("and"), sym("mode"), 61440], 32768],
                            vec![sym("<"), sym("fsize"), 0],
                            vec![sym(">="), sym("fsize"), 1152921504606846976],
                            vec![sym(">"), sym("off"), sym("fsize")],
                            vec![
                                sym("and"),
                                vec![sym(">="), sym("cnt"), 0],
                                vec![sym(">"), sym("cnt"), vec![sym("-"), sym("fsize"), sym("off")]]
                            ]
                        ],
                        vec![sym("progn"), vec![sym("sys-void"), sym("close"), sym("ffd")], vec![sym("ret"), -1, 0]]
                    ],
                    vec![
                        sym("ret"),
                        sym("ffd"),
                        vec![sym("if"), vec![sym("<"), sym("cnt"), 0], vec![sym("-"), sym("fsize"), sym("off")], sym("cnt")]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_tcp_sendfile_impl",
            vec![
                vec![sym("th"), sym("i64")],
                vec![sym("fd"), sym("i64")],
                vec![sym("ffd"), sym("i64")],
                vec![sym("rem0"), sym("i64")],
                vec![sym("tmo_ms"), sym("i64")],
                vec![sym("stp"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("offp"), sym("i64"), sym("stp")],
                    vec![sym("act"), sym("i64"), vec![sym("call"), "rt_acr_current_actor"]],
                    vec![sym("rem"), sym("i64"), sym("rem0")],
                    vec![sym("tot"), sym("i64"), 0],
                    vec![
                        sym("deadline"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("stp")], 8]
                    ],
                    vec![sym("ok"), sym("i64"), 1]
                ],
                vec![
                    sym("while"),
                    vec![sym(">"), sym("rem"), 0],
                    vec![
                        sym("if"),
                        vec![sym("=="), vec![sym("call"), "rt_acr_xfer_live", sym("act"), sym("deadline")], 0],
                        vec![sym("progn"), vec![sym("set!"), sym("ok"), 0], vec![sym("break")]]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("rc"),
                                sym("i64"),
                                vec![
                                    sym("call"),
                                    "rt_acr_sys_sendfile",
                                    sym("fd"),
                                    sym("ffd"),
                                    sym("offp"),
                                    vec![sym("if"), vec![sym(">"), sym("rem"), 1048576], 1048576, sym("rem")]
                                ]
                            ]
                        ],
                        vec![sym("if"), vec![sym("=="), sym("rc"), -4], vec![sym("continue")]],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("rc"), -11],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("tmo_ms"), 0],
                                    vec![sym("progn"), vec![sym("set!"), sym("ok"), 0], vec![sym("break")]]
                                ],
                                vec![
                                    sym("let-mv"),
                                    vec![vec![sym("wr"), sym("i64")], vec![sym("d2"), sym("i64")]],
                                    vec![
                                        sym("call"),
                                        "rt_acr_reactor_wait_op",
                                        sym("fd"),
                                        4,
                                        sym("deadline"),
                                        sym("tmo_ms"),
                                        vec![sym("+"), sym("th"), 1],
                                        0
                                    ],
                                    vec![sym("set!"), sym("deadline"), sym("d2")],
                                    vec![
                                        sym("if"),
                                        vec![sym("<="), sym("wr"), 0],
                                        vec![sym("progn"), vec![sym("set!"), sym("ok"), 0], vec![sym("break")]]
                                    ]
                                ],
                                vec![sym("continue")]
                            ]
                        ],
                        vec![sym("if"), vec![sym("=="), sym("rc"), 0], vec![sym("break")]],
                        vec![
                            sym("if"),
                            vec![sym("<"), sym("rc"), 0],
                            vec![sym("progn"), vec![sym("set!"), sym("ok"), 0], vec![sym("break")]]
                        ],
                        vec![sym("set!"), sym("tot"), vec![sym("+"), sym("tot"), sym("rc")]],
                        vec![sym("set!"), sym("rem"), vec![sym("-"), sym("rem"), sym("rc")]]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym("!="), sym("ok"), 0],
                        vec![sym("=="), vec![sym("call"), "rt_acr_xfer_live", sym("act"), sym("deadline")], 0]
                    ],
                    vec![sym("set!"), sym("ok"), 0]
                ],
                vec![sym("ret"), vec![sym("if"), vec![sym("!="), sym("ok"), 0], sym("tot"), -1]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_uring_probe",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![sym("android"), vec![sym("ret"), -38]],
                vec![
                    sym("portable"),
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("params"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 128]]],
                            vec![sym("i"), sym("i64"), 0]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("i"), 128],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("params"), sym("i")]], 0, 0],
                            vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 8]]
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("rfd"), sym("i64"), vec![sym("call"), "rt_acr_sys_io_uring_setup", 4, sym("params")]]],
                            vec![sym("if"), vec![sym("<"), sym("rfd"), 0], vec![sym("ret"), sym("rfd")]],
                            vec![sym("sys-void"), sym("close"), sym("rfd")],
                            vec![
                                sym("ret"),
                                vec![
                                    sym("or"),
                                    1,
                                    vec![
                                        sym("if"),
                                        vec![
                                            sym("=="),
                                            vec![
                                                sym("load-acq"),
                                                sym("i64"),
                                                vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_reactor_inited"]],
                                                0
                                            ],
                                            0
                                        ],
                                        0,
                                        vec![
                                            sym("load-acq"),
                                            sym("i64"),
                                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_uring_p3_ok"]],
                                            0
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_tcp_close",
            vec![vec![sym("fd_val"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("call-void"), "rt_w1s_chk_cap", 8],
            vec![
                sym("let"),
                vec![vec![sym("fw"), sym("i64"), vec![sym("val->i64"), sym("fd_val")]]],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("fw"), 7], 0],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("th"), sym("i64"), vec![sym("sar"), sym("fw"), 3]],
                        vec![sym("fd"), sym("i64"), vec![sym("call"), "rt_acr_tcp_fd_take", sym("th")]]
                    ],
                    vec![sym("if"), vec![sym("<"), sym("fd"), 0], vec![sym("ret"), vec![None]]],
                    vec![sym("call-void"), "rt_acr_reactor_cancel_key_fd", vec![sym("+"), sym("th"), 1], sym("fd")],
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("call"), "rt_acr_upb_accept_close", sym("th"), sym("fd")], 0],
                        vec![sym("ret"), vec![sym("true")]]
                    ],
                    vec![sym("sys-void"), sym("shutdown"), sym("fd"), 2],
                    vec![sym("call-void"), "rt_acr_tcp_fd_put", sym("th")],
                    vec![sym("ret"), vec![sym("true")]]
                ]
            ]
        ]
    ]
}

/// Return Alien-S v2 routines for the owned TCP handle table and all 6 non-blocking IPv4 TCP primitives.
pub fn xa_acr_reactor_tcp_routines() -> Val {
    xa_acr_reactor_concat(
        vec![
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
}

/// Emit the IPv6 literal parser.
// local
fn xa_acr_reactor_v6_parse_routines() -> Val {
    vec![vec![sym("routine"), "rt_acr_parse_ipv6", vec![vec![sym("s_ptr"), sym("i64")], vec![sym("slen"), sym("i64")], vec![sym("out16"), sym("i64")]], sym("->"), vec![sym("i64")], vec![sym("attrs"), sym("noguard")], vec![
        sym("if"),
        vec![sym("=="), sym("slen"), 9],
        vec![
            sym("let"),
            vec![
                vec![sym("lc"), sym("i64"), vec![sym("val->i64"), vec![sym("data"), "acr_d_reactor_localhost"]]],
                vec![sym("eq_p"), sym("i64"), 1],
                vec![sym("k"), sym("i64"), 0]
            ],
            vec![
                sym("while"),
                vec![sym("<"), sym("k"), 9],
                vec![
                    sym("if"),
                    vec![
                        sym("!="),
                        vec![
                            sym("zext"),
                            sym("i64"),
                            vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("s_ptr")], sym("k")]
                        ],
                        vec![
                            sym("zext"),
                            sym("i64"),
                            vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("lc")], sym("k")]
                        ]
                    ],
                    vec![sym("progn"), vec![sym("set!"), sym("eq_p"), 0], vec![sym("break")]]
                ],
                vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
            ],
            vec![
                sym("if"),
                vec![sym("!="), sym("eq_p"), 0],
                vec![
                    sym("progn"),
                    vec![sym("memset"), vec![sym("i64->ptr"), sym("out16")], 0, 16],
                    vec![
                        sym("store"),
                        sym("i8"),
                        vec![sym("i64->ptr"), sym("out16")],
                        15,
                        vec![sym("trunc"), sym("i8"), 1]
                    ],
                    vec![sym("ret"), 1]
                ]
            ]
        ]
    ], vec![
        sym("if"),
        vec![sym("or"), vec![sym("<"), sym("slen"), 2], vec![sym(">"), sym("slen"), 45]],
        vec![sym("ret"), 0]
    ], vec![
        sym("let"),
        vec![
            vec![sym("groups"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 16]]],
            vec![sym("ng"), sym("i64"), 0],
            vec![sym("dc_idx"), sym("i64"), -1],
            vec![sym("pos"), sym("i64"), 0]
        ],
        vec![sym("memset"), vec![sym("i64->ptr"), sym("groups")], 0, 16],
        vec![
            sym("if"),
            vec![
                sym("=="),
                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("s_ptr")], 0]],
                58
            ],
            vec![
                sym("progn"),
                vec![
                    sym("if"),
                    vec![
                        sym("!="),
                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("s_ptr")], 1]],
                        58
                    ],
                    vec![sym("ret"), 0]
                ],
                vec![sym("set!"), sym("dc_idx"), 0],
                vec![sym("set!"), sym("pos"), 2]
            ]
        ],
        vec![
            sym("while"),
            vec![sym("<"), sym("pos"), sym("slen")],
            vec![sym("if"), vec![sym(">="), sym("ng"), 8], vec![sym("ret"), 0]],
            vec![
                sym("let"),
                vec![
                    vec![sym("gstart"), sym("i64"), sym("pos")],
                    vec![sym("gval"), sym("i64"), 0],
                    vec![sym("nd"), sym("i64"), 0]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("pos"), sym("slen")],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("c"),
                                sym("i64"),
                                vec![
                                    sym("zext"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("s_ptr")], sym("pos")]
                                ]
                            ],
                            vec![sym("d"), sym("i64"), -1]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("and"), vec![sym(">="), sym("c"), 48], vec![sym("<="), sym("c"), 57]],
                            vec![sym("set!"), sym("d"), vec![sym("-"), sym("c"), 48]],
                            vec![
                                sym("if"),
                                vec![sym("and"), vec![sym(">="), sym("c"), 97], vec![sym("<="), sym("c"), 102]],
                                vec![sym("set!"), sym("d"), vec![sym("-"), sym("c"), 87]],
                                vec![
                                    sym("if"),
                                    vec![sym("and"), vec![sym(">="), sym("c"), 65], vec![sym("<="), sym("c"), 70]],
                                    vec![sym("set!"), sym("d"), vec![sym("-"), sym("c"), 55]]
                                ]
                            ]
                        ],
                        vec![sym("if"), vec![sym("<"), sym("d"), 0], vec![sym("break")]],
                        vec![sym("set!"), sym("gval"), vec![sym("or"), vec![sym("shl"), sym("gval"), 4], sym("d")]],
                        vec![sym("set!"), sym("nd"), vec![sym("+"), sym("nd"), 1]],
                        vec![sym("if"), vec![sym(">"), sym("nd"), 4], vec![sym("ret"), 0]],
                        vec![sym("set!"), sym("pos"), vec![sym("+"), sym("pos"), 1]]
                    ]
                ],
                vec![sym("if"), vec![sym("=="), sym("nd"), 0], vec![sym("ret"), 0]],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym("<"), sym("pos"), sym("slen")],
                        vec![
                            sym("=="),
                            vec![
                                sym("zext"),
                                sym("i64"),
                                vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("s_ptr")], sym("pos")]
                            ],
                            46
                        ]
                    ],
                    vec![
                        sym("progn"),
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("and"), vec![sym("=="), sym("ng"), 0], vec![sym("<"), sym("dc_idx"), 0]],
                                vec![sym(">"), sym("ng"), 6]
                            ],
                            vec![sym("ret"), 0]
                        ],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("ip4"),
                                    sym("i64"),
                                    vec![
                                        sym("call"),
                                        "rt_w2p_parse_ipv4",
                                        vec![sym("+"), sym("s_ptr"), sym("gstart")],
                                        vec![sym("-"), sym("slen"), sym("gstart")]
                                    ]
                                ]
                            ],
                            vec![sym("if"), vec![sym("<"), sym("ip4"), 0], vec![sym("ret"), 0]],
                            vec![
                                sym("store"),
                                sym("i8"),
                                vec![sym("i64->ptr"), sym("groups")],
                                vec![sym("*"), sym("ng"), 2],
                                vec![sym("trunc"), sym("i8"), vec![sym("and"), sym("ip4"), 255]]
                            ],
                            vec![
                                sym("store"),
                                sym("i8"),
                                vec![sym("i64->ptr"), sym("groups")],
                                vec![sym("+"), vec![sym("*"), sym("ng"), 2], 1],
                                vec![sym("trunc"), sym("i8"), vec![sym("and"), vec![sym("shr"), sym("ip4"), 8], 255]]
                            ],
                            vec![
                                sym("store"),
                                sym("i8"),
                                vec![sym("i64->ptr"), sym("groups")],
                                vec![sym("+"), vec![sym("*"), sym("ng"), 2], 2],
                                vec![sym("trunc"), sym("i8"), vec![sym("and"), vec![sym("shr"), sym("ip4"), 16], 255]]
                            ],
                            vec![
                                sym("store"),
                                sym("i8"),
                                vec![sym("i64->ptr"), sym("groups")],
                                vec![sym("+"), vec![sym("*"), sym("ng"), 2], 3],
                                vec![sym("trunc"), sym("i8"), vec![sym("and"), vec![sym("shr"), sym("ip4"), 24], 255]]
                            ],
                            vec![sym("set!"), sym("ng"), vec![sym("+"), sym("ng"), 2]],
                            vec![sym("set!"), sym("pos"), sym("slen")],
                            vec![sym("break")]
                        ]
                    ]
                ],
                vec![
                    sym("store"),
                    sym("i8"),
                    vec![sym("i64->ptr"), sym("groups")],
                    vec![sym("*"), sym("ng"), 2],
                    vec![sym("trunc"), sym("i8"), vec![sym("and"), vec![sym("shr"), sym("gval"), 8], 255]]
                ],
                vec![
                    sym("store"),
                    sym("i8"),
                    vec![sym("i64->ptr"), sym("groups")],
                    vec![sym("+"), vec![sym("*"), sym("ng"), 2], 1],
                    vec![sym("trunc"), sym("i8"), vec![sym("and"), sym("gval"), 255]]
                ],
                vec![sym("set!"), sym("ng"), vec![sym("+"), sym("ng"), 1]],
                vec![sym("if"), vec![sym("=="), sym("pos"), sym("slen")], vec![sym("break")]],
                vec![
                    sym("if"),
                    vec![
                        sym("!="),
                        vec![
                            sym("zext"),
                            sym("i64"),
                            vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("s_ptr")], sym("pos")]
                        ],
                        58
                    ],
                    vec![sym("ret"), 0]
                ],
                vec![sym("set!"), sym("pos"), vec![sym("+"), sym("pos"), 1]],
                vec![sym("if"), vec![sym("=="), sym("pos"), sym("slen")], vec![sym("ret"), 0]],
                vec![
                    sym("if"),
                    vec![
                        sym("=="),
                        vec![
                            sym("zext"),
                            sym("i64"),
                            vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("s_ptr")], sym("pos")]
                        ],
                        58
                    ],
                    vec![
                        sym("progn"),
                        vec![sym("if"), vec![sym(">="), sym("dc_idx"), 0], vec![sym("ret"), 0]],
                        vec![sym("set!"), sym("dc_idx"), sym("ng")],
                        vec![sym("set!"), sym("pos"), vec![sym("+"), sym("pos"), 1]],
                        vec![sym("if"), vec![sym("=="), sym("pos"), sym("slen")], vec![sym("break")]]
                    ]
                ]
            ]
        ],
        vec![sym("memset"), vec![sym("i64->ptr"), sym("out16")], 0, 16],
        vec![
            sym("if"),
            vec![sym("<"), sym("dc_idx"), 0],
            vec![
                sym("progn"),
                vec![sym("if"), vec![sym("!="), sym("ng"), 8], vec![sym("ret"), 0]],
                vec![
                    sym("let"),
                    vec![vec![sym("i"), sym("i64"), 0]],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("i"), 16],
                        vec![
                            sym("store"),
                            sym("i8"),
                            vec![sym("i64->ptr"), sym("out16")],
                            sym("i"),
                            vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("groups")], sym("i")]
                        ],
                        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                    ]
                ],
                vec![sym("ret"), 1]
            ],
            vec![
                sym("progn"),
                vec![sym("if"), vec![sym(">="), sym("ng"), 8], vec![sym("ret"), 0]],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("head_b"), sym("i64"), vec![sym("*"), sym("dc_idx"), 2]],
                        vec![sym("zero_b"), sym("i64"), vec![sym("*"), vec![sym("-"), 8, sym("ng")], 2]],
                        vec![sym("tail_b"), sym("i64"), vec![sym("*"), vec![sym("-"), sym("ng"), sym("dc_idx")], 2]],
                        vec![sym("i"), sym("i64"), 0]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("i"), sym("head_b")],
                        vec![
                            sym("store"),
                            sym("i8"),
                            vec![sym("i64->ptr"), sym("out16")],
                            sym("i"),
                            vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("groups")], sym("i")]
                        ],
                        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                    ],
                    vec![sym("set!"), sym("i"), 0],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("i"), sym("tail_b")],
                        vec![
                            sym("store"),
                            sym("i8"),
                            vec![sym("i64->ptr"), sym("out16")],
                            vec![sym("+"), vec![sym("+"), sym("head_b"), sym("zero_b")], sym("i")],
                            vec![
                                sym("load"),
                                sym("i8"),
                                vec![sym("i64->ptr"), sym("groups")],
                                vec![sym("+"), sym("head_b"), sym("i")]
                            ]
                        ],
                        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                    ],
                    vec![sym("ret"), 1]
                ]
            ]
        ]
    ]]]
}

/// Emit IPv4/IPv6 address formatting and IPv6 TCP listen.
// local
fn xa_acr_reactor_v6_fmt_routines() -> Val {
    vec![vec![
        sym("routine"),
        "rt_acr_fmt_ipv4",
        vec![vec![sym("ip_ptr"), sym("i64")]],
        sym("->"),
        vec![sym("val")],
        vec![
            sym("let"),
            vec![
                vec![sym("buf"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 24]]],
                vec![sym("pos"), sym("i64"), 0],
                vec![sym("oct"), sym("i64"), 0]
            ],
            vec![
                sym("while"),
                vec![sym("<"), sym("oct"), 4],
                vec![
                    sym("if"),
                    vec![sym(">"), sym("oct"), 0],
                    vec![
                        sym("progn"),
                        vec![
                            sym("store"),
                            sym("i8"),
                            vec![sym("i64->ptr"), sym("buf")],
                            sym("pos"),
                            vec![sym("trunc"), sym("i8"), 46]
                        ],
                        vec![sym("set!"), sym("pos"), vec![sym("+"), sym("pos"), 1]]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("v"),
                            sym("i64"),
                            vec![
                                sym("zext"),
                                sym("i64"),
                                vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("ip_ptr")], sym("oct")]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym(">="), sym("v"), 100],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("d0"), sym("i64"), vec![sym("sdiv"), sym("v"), 100]],
                                vec![sym("r0"), sym("i64"), vec![sym("-"), sym("v"), vec![sym("*"), sym("d0"), 100]]],
                                vec![sym("d1"), sym("i64"), vec![sym("sdiv"), sym("r0"), 10]],
                                vec![sym("d2"), sym("i64"), vec![sym("-"), sym("r0"), vec![sym("*"), sym("d1"), 10]]]
                            ],
                            vec![
                                sym("store"),
                                sym("i8"),
                                vec![sym("i64->ptr"), sym("buf")],
                                sym("pos"),
                                vec![sym("trunc"), sym("i8"), vec![sym("+"), 48, sym("d0")]]
                            ],
                            vec![
                                sym("store"),
                                sym("i8"),
                                vec![sym("i64->ptr"), sym("buf")],
                                vec![sym("+"), sym("pos"), 1],
                                vec![sym("trunc"), sym("i8"), vec![sym("+"), 48, sym("d1")]]
                            ],
                            vec![
                                sym("store"),
                                sym("i8"),
                                vec![sym("i64->ptr"), sym("buf")],
                                vec![sym("+"), sym("pos"), 2],
                                vec![sym("trunc"), sym("i8"), vec![sym("+"), 48, sym("d2")]]
                            ],
                            vec![sym("set!"), sym("pos"), vec![sym("+"), sym("pos"), 3]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym(">="), sym("v"), 10],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("d1"), sym("i64"), vec![sym("sdiv"), sym("v"), 10]],
                                    vec![sym("d2"), sym("i64"), vec![sym("-"), sym("v"), vec![sym("*"), sym("d1"), 10]]]
                                ],
                                vec![
                                    sym("store"),
                                    sym("i8"),
                                    vec![sym("i64->ptr"), sym("buf")],
                                    sym("pos"),
                                    vec![sym("trunc"), sym("i8"), vec![sym("+"), 48, sym("d1")]]
                                ],
                                vec![
                                    sym("store"),
                                    sym("i8"),
                                    vec![sym("i64->ptr"), sym("buf")],
                                    vec![sym("+"), sym("pos"), 1],
                                    vec![sym("trunc"), sym("i8"), vec![sym("+"), 48, sym("d2")]]
                                ],
                                vec![sym("set!"), sym("pos"), vec![sym("+"), sym("pos"), 2]]
                            ],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("store"),
                                    sym("i8"),
                                    vec![sym("i64->ptr"), sym("buf")],
                                    sym("pos"),
                                    vec![sym("trunc"), sym("i8"), vec![sym("+"), 48, sym("v")]]
                                ],
                                vec![sym("set!"), sym("pos"), vec![sym("+"), sym("pos"), 1]]
                            ]
                        ]
                    ]
                ],
                vec![sym("set!"), sym("oct"), vec![sym("+"), sym("oct"), 1]]
            ],
            vec![sym("ret"), vec![sym("call"), "rt_w1s_str_from_buf", sym("buf"), sym("pos")]]
        ]
    ], vec![
        sym("routine"),
        "rt_acr_fmt_ipv6",
        vec![vec![sym("addr16"), sym("i64")]],
        sym("->"),
        vec![sym("val")],
        vec![
            sym("let"),
            vec![
                vec![sym("ws"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 64]]],
                vec![sym("buf"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 48]]],
                vec![sym("i"), sym("i64"), 0],
                vec![sym("best_pos"), sym("i64"), -1],
                vec![sym("best_len"), sym("i64"), 0],
                vec![sym("cur_pos"), sym("i64"), -1],
                vec![sym("cur_len"), sym("i64"), 0]
            ],
            vec![
                sym("while"),
                vec![sym("<"), sym("i"), 8],
                vec![
                    sym("let*"),
                    vec![
                        vec![
                            sym("hi"),
                            sym("i64"),
                            vec![
                                sym("zext"),
                                sym("i64"),
                                vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("addr16")], vec![sym("*"), sym("i"), 2]]
                            ]
                        ],
                        vec![
                            sym("lo"),
                            sym("i64"),
                            vec![
                                sym("zext"),
                                sym("i64"),
                                vec![
                                    sym("load"),
                                    sym("i8"),
                                    vec![sym("i64->ptr"), sym("addr16")],
                                    vec![sym("+"), vec![sym("*"), sym("i"), 2], 1]
                                ]
                            ]
                        ],
                        vec![sym("w"), sym("i64"), vec![sym("or"), vec![sym("shl"), sym("hi"), 8], sym("lo")]]
                    ],
                    vec![
                        sym("store"),
                        sym("i64"),
                        vec![sym("i64->ptr"), sym("ws")],
                        vec![sym("*"), sym("i"), 8],
                        sym("w")
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("w"), 0],
                        vec![
                            sym("progn"),
                            vec![sym("if"), vec![sym("<"), sym("cur_pos"), 0], vec![sym("set!"), sym("cur_pos"), sym("i")]],
                            vec![sym("set!"), sym("cur_len"), vec![sym("+"), sym("cur_len"), 1]],
                            vec![
                                sym("if"),
                                vec![
                                    sym("and"),
                                    vec![sym(">="), sym("cur_len"), 2],
                                    vec![sym(">"), sym("cur_len"), sym("best_len")]
                                ],
                                vec![
                                    sym("progn"),
                                    vec![sym("set!"), sym("best_pos"), sym("cur_pos")],
                                    vec![sym("set!"), sym("best_len"), sym("cur_len")]
                                ]
                            ]
                        ],
                        vec![sym("progn"), vec![sym("set!"), sym("cur_pos"), -1], vec![sym("set!"), sym("cur_len"), 0]]
                    ]
                ],
                vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
            ],
            vec![
                sym("let"),
                vec![vec![sym("pos"), sym("i64"), 0]],
                vec![sym("set!"), sym("i"), 0],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("i"), 8],
                    vec![
                        sym("if"),
                        vec![sym("and"), vec![sym(">="), sym("best_len"), 2], vec![sym("=="), sym("i"), sym("best_pos")]],
                        vec![
                            sym("progn"),
                            vec![
                                sym("store"),
                                sym("i8"),
                                vec![sym("i64->ptr"), sym("buf")],
                                sym("pos"),
                                vec![sym("trunc"), sym("i8"), 58]
                            ],
                            vec![
                                sym("store"),
                                sym("i8"),
                                vec![sym("i64->ptr"), sym("buf")],
                                vec![sym("+"), sym("pos"), 1],
                                vec![sym("trunc"), sym("i8"), 58]
                            ],
                            vec![sym("set!"), sym("pos"), vec![sym("+"), sym("pos"), 2]],
                            vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), sym("best_len")]],
                            vec![sym("continue")]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("and"),
                            vec![sym(">"), sym("i"), 0],
                            vec![
                                sym("not"),
                                vec![
                                    sym("and"),
                                    vec![sym(">="), sym("best_len"), 2],
                                    vec![sym("=="), sym("i"), vec![sym("+"), sym("best_pos"), sym("best_len")]]
                                ]
                            ]
                        ],
                        vec![
                            sym("progn"),
                            vec![
                                sym("store"),
                                sym("i8"),
                                vec![sym("i64->ptr"), sym("buf")],
                                sym("pos"),
                                vec![sym("trunc"), sym("i8"), 58]
                            ],
                            vec![sym("set!"), sym("pos"), vec![sym("+"), sym("pos"), 1]]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("w"),
                                sym("i64"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ws")], vec![sym("*"), sym("i"), 8]]
                            ],
                            vec![sym("started"), sym("i64"), 0],
                            vec![sym("sh"), sym("i64"), 12]
                        ],
                        vec![
                            sym("while"),
                            vec![sym(">="), sym("sh"), 0],
                            vec![
                                sym("let"),
                                vec![vec![sym("nib"), sym("i64"), vec![sym("and"), vec![sym("shr"), sym("w"), sym("sh")], 15]]],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("or"),
                                        vec![sym("!="), sym("nib"), 0],
                                        vec![sym("!="), sym("started"), 0],
                                        vec![sym("=="), sym("sh"), 0]
                                    ],
                                    vec![
                                        sym("let"),
                                        vec![
                                            vec![
                                                sym("ch"),
                                                sym("i64"),
                                                vec![
                                                    sym("if"),
                                                    vec![sym("<"), sym("nib"), 10],
                                                    vec![sym("+"), 48, sym("nib")],
                                                    vec![sym("+"), 87, sym("nib")]
                                                ]
                                            ]
                                        ],
                                        vec![
                                            sym("store"),
                                            sym("i8"),
                                            vec![sym("i64->ptr"), sym("buf")],
                                            sym("pos"),
                                            vec![sym("trunc"), sym("i8"), sym("ch")]
                                        ],
                                        vec![sym("set!"), sym("pos"), vec![sym("+"), sym("pos"), 1]],
                                        vec![sym("set!"), sym("started"), 1]
                                    ]
                                ]
                            ],
                            vec![sym("set!"), sym("sh"), vec![sym("-"), sym("sh"), 4]]
                        ]
                    ],
                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                ],
                vec![sym("ret"), vec![sym("call"), "rt_w1s_str_from_buf", sym("buf"), sym("pos")]]
            ]
        ]
    ], vec![
        sym("routine"),
        "rt_acr_tcp6_listen",
        vec![vec![sym("port_val"), sym("val")]],
        sym("->"),
        vec![sym("val")],
        vec![sym("call-void"), "rt_w1s_chk_cap", 8],
        vec![
            sym("let"),
            vec![vec![sym("pw"), sym("i64"), vec![sym("val->i64"), sym("port_val")]]],
            vec![
                sym("if"),
                vec![sym("!="), vec![sym("and"), sym("pw"), 7], 0],
                vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), vec![None]]]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("raw_p"), sym("i64"), vec![sym("sar"), sym("pw"), 3]],
                    vec![sym("loopback"), sym("i64"), vec![sym("if"), vec![sym("<"), sym("raw_p"), 0], 0, 1]],
                    vec![
                        sym("port"),
                        sym("i64"),
                        vec![sym("if"), vec![sym("<"), sym("raw_p"), 0], vec![sym("-"), 0, sym("raw_p")], sym("raw_p")]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("<"), sym("port"), 0], vec![sym(">"), sym("port"), 65535]],
                    vec![sym("ret"), vec![None]]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("lfd"), sym("i64"), vec![sym("sys"), sym("socket"), 10, 526337, 0]]],
                    vec![sym("if"), vec![sym("<"), sym("lfd"), 0], vec![sym("ret"), vec![None]]],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("one_i"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 8]]],
                            vec![sym("sa_i"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 32]]]
                        ],
                        vec![
                            sym("store"),
                            sym("i32"),
                            vec![sym("i64->ptr"), sym("one_i")],
                            0,
                            vec![sym("trunc"), sym("i32"), 1]
                        ],
                        vec![sym("sys-void"), sym("setsockopt"), sym("lfd"), 1, 2, sym("one_i"), 4],
                        vec![sym("memset"), vec![sym("i64->ptr"), sym("sa_i")], 0, 28],
                        vec![
                            sym("store"),
                            sym("i16"),
                            vec![sym("i64->ptr"), sym("sa_i")],
                            0,
                            vec![sym("trunc"), sym("i16"), 10]
                        ],
                        vec![
                            sym("store"),
                            sym("i8"),
                            vec![sym("i64->ptr"), sym("sa_i")],
                            2,
                            vec![sym("trunc"), sym("i8"), vec![sym("and"), vec![sym("shr"), sym("port"), 8], 255]]
                        ],
                        vec![
                            sym("store"),
                            sym("i8"),
                            vec![sym("i64->ptr"), sym("sa_i")],
                            3,
                            vec![sym("trunc"), sym("i8"), vec![sym("and"), sym("port"), 255]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("loopback"), 0],
                            vec![
                                sym("store"),
                                sym("i8"),
                                vec![sym("i64->ptr"), sym("sa_i")],
                                23,
                                vec![sym("trunc"), sym("i8"), 1]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("<"), vec![sym("sys"), sym("bind"), sym("lfd"), sym("sa_i"), 28], 0],
                            vec![sym("progn"), vec![sym("sys-void"), sym("close"), sym("lfd")], vec![sym("ret"), vec![None]]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("<"), vec![sym("sys"), sym("listen"), sym("lfd"), 4096], 0],
                            vec![sym("progn"), vec![sym("sys-void"), sym("close"), sym("lfd")], vec![sym("ret"), vec![None]]]
                        ],
                        vec![sym("tailcall"), "rt_acr_tcp_listen_publish", sym("lfd"), 28]
                    ]
                ]
            ]
        ]
    ]]
}

/// Emit IPv6 TCP connect and UDP bind.
// local
fn xa_acr_reactor_v6_udp_bind_routines() -> Val {
    vec![vec![
        sym("routine"),
        "rt_acr_tcp6_connect",
        vec![
            vec![sym("host_str"), sym("val")],
            vec![sym("port_val"), sym("val")],
            vec![sym("timeout_ms_val"), sym("val")]
        ],
        sym("->"),
        vec![sym("val")],
        vec![sym("call-void"), "rt_w1s_chk_cap", 8],
        vec![
            sym("let"),
            vec![
                vec![sym("hw"), sym("i64"), vec![sym("val->i64"), sym("host_str")]],
                vec![sym("pw"), sym("i64"), vec![sym("val->i64"), sym("port_val")]],
                vec![sym("tw"), sym("i64"), vec![sym("val->i64"), sym("timeout_ms_val")]]
            ],
            vec![
                sym("if"),
                vec![sym("!="), vec![sym("and"), sym("hw"), 7], 2],
                vec![sym("progn"), vec![sym("call-void"), "rt_err_not_str"], vec![sym("ret"), vec![None]]]
            ],
            vec![
                sym("if"),
                vec![
                    sym("or"),
                    vec![sym("!="), vec![sym("and"), sym("pw"), 7], 0],
                    vec![sym("!="), vec![sym("and"), sym("tw"), 7], 0]
                ],
                vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), vec![None]]]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("ho"), sym("i64"), vec![sym("-"), sym("hw"), 2]],
                    vec![sym("hlen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ho")], 8]],
                    vec![sym("port"), sym("i64"), vec![sym("sar"), sym("pw"), 3]],
                    vec![sym("tmo_ms"), sym("i64"), vec![sym("sar"), sym("tw"), 3]]
                ],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("<"), sym("port"), 1], vec![sym(">"), sym("port"), 65535]],
                    vec![sym("ret"), vec![None]]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("sa_i"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 32]]]],
                    vec![sym("memset"), vec![sym("i64->ptr"), sym("sa_i")], 0, 28],
                    vec![
                        sym("if"),
                        vec![
                            sym("=="),
                            vec![
                                sym("call"),
                                "rt_acr_parse_ipv6",
                                vec![sym("+"), sym("ho"), 16],
                                sym("hlen"),
                                vec![sym("+"), sym("sa_i"), 8]
                            ],
                            0
                        ],
                        vec![sym("ret"), vec![None]]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("fd"), sym("i64"), vec![sym("sys"), sym("socket"), 10, 526337, 0]]],
                        vec![sym("if"), vec![sym("<"), sym("fd"), 0], vec![sym("ret"), vec![None]]],
                        vec![
                            sym("let"),
                            vec![
                                vec![sym("one_i"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 8]]],
                                vec![sym("deadline"), sym("i64"), -1]
                            ],
                            vec![
                                sym("store"),
                                sym("i32"),
                                vec![sym("i64->ptr"), sym("one_i")],
                                0,
                                vec![sym("trunc"), sym("i32"), 1]
                            ],
                            vec![sym("sys-void"), sym("setsockopt"), sym("fd"), 6, 1, sym("one_i"), 4],
                            vec![
                                sym("store"),
                                sym("i16"),
                                vec![sym("i64->ptr"), sym("sa_i")],
                                0,
                                vec![sym("trunc"), sym("i16"), 10]
                            ],
                            vec![
                                sym("store"),
                                sym("i8"),
                                vec![sym("i64->ptr"), sym("sa_i")],
                                2,
                                vec![sym("trunc"), sym("i8"), vec![sym("and"), vec![sym("shr"), sym("port"), 8], 255]]
                            ],
                            vec![
                                sym("store"),
                                sym("i8"),
                                vec![sym("i64->ptr"), sym("sa_i")],
                                3,
                                vec![sym("trunc"), sym("i8"), vec![sym("and"), sym("port"), 255]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym(">"), sym("tmo_ms"), 0],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("now"), sym("i64"), vec![sym("call"), "rt_acr_now_ns"]]],
                                    vec![
                                        sym("if"),
                                        vec![sym("<"), sym("now"), 0],
                                        vec![sym("progn"), vec![sym("sys-void"), sym("close"), sym("fd")], vec![sym("ret"), vec![None]]]
                                    ],
                                    vec![
                                        sym("let"),
                                        vec![
                                            vec![
                                                sym("tc"),
                                                sym("i64"),
                                                vec![sym("if"), vec![sym(">"), sym("tmo_ms"), 86400000], 86400000, sym("tmo_ms")]
                                            ]
                                        ],
                                        vec![sym("set!"), sym("deadline"), vec![sym("+"), sym("now"), vec![sym("*"), sym("tc"), 1000000]]]
                                    ]
                                ]
                            ],
                            vec![
                                sym("let"),
                                vec![vec![sym("rc"), sym("i64"), vec![sym("sys"), sym("connect"), sym("fd"), sym("sa_i"), 28]]],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("rc"), 0],
                                    vec![sym("tailcall"), "rt_acr_tcp_fd_publish_stream", sym("fd")]
                                ],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("or"),
                                        vec![sym("=="), sym("rc"), -115],
                                        vec![sym("=="), sym("rc"), -114],
                                        vec![sym("=="), sym("rc"), -4]
                                    ],
                                    vec![
                                        sym("progn"),
                                        vec![
                                            sym("if"),
                                            vec![
                                                sym("=="),
                                                vec![sym("call"), "rt_acr_connect_wait", sym("fd"), sym("tmo_ms"), sym("deadline")],
                                                0
                                            ],
                                            vec![sym("progn"), vec![sym("sys-void"), sym("close"), sym("fd")], vec![sym("ret"), vec![None]]]
                                        ],
                                        vec![sym("tailcall"), "rt_acr_tcp_fd_publish_stream", sym("fd")]
                                    ]
                                ],
                                vec![sym("sys-void"), sym("close"), sym("fd")],
                                vec![sym("ret"), vec![None]]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ], vec![sym("routine"), "rt_acr_udp_bind", vec![vec![sym("host_str"), sym("val")], vec![sym("port_val"), sym("val")]], sym("->"), vec![sym("val")], vec![sym("call-void"), "rt_w1s_chk_cap", 8], vec![sym("let"), vec![
        vec![sym("hw"), sym("i64"), vec![sym("val->i64"), sym("host_str")]],
        vec![sym("pw"), sym("i64"), vec![sym("val->i64"), sym("port_val")]]
    ], vec![
        sym("if"),
        vec![sym("!="), vec![sym("and"), sym("hw"), 7], 2],
        vec![sym("progn"), vec![sym("call-void"), "rt_err_not_str"], vec![sym("ret"), vec![None]]]
    ], vec![
        sym("if"),
        vec![sym("!="), vec![sym("and"), sym("pw"), 7], 0],
        vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), vec![None]]]
    ], vec![
        sym("let*"),
        vec![
            vec![sym("ho"), sym("i64"), vec![sym("-"), sym("hw"), 2]],
            vec![sym("hlen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ho")], 8]],
            vec![sym("port"), sym("i64"), vec![sym("sar"), sym("pw"), 3]]
        ],
        vec![
            sym("if"),
            vec![sym("or"), vec![sym("<"), sym("port"), 0], vec![sym(">"), sym("port"), 65535]],
            vec![sym("ret"), vec![None]]
        ],
        vec![
            sym("let"),
            vec![
                vec![sym("sa_i"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 32]]],
                vec![sym("sa_out_i"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 32]]],
                vec![sym("alen_i"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 8]]],
                vec![sym("af"), sym("i64"), 0],
                vec![sym("salen"), sym("i64"), 0]
            ],
            vec![sym("memset"), vec![sym("i64->ptr"), sym("sa_i")], 0, 28],
            vec![
                sym("if"),
                vec![sym("=="), sym("hlen"), 0],
                vec![
                    sym("progn"),
                    vec![sym("set!"), sym("af"), 2],
                    vec![sym("set!"), sym("salen"), 16],
                    vec![
                        sym("store"),
                        sym("i16"),
                        vec![sym("i64->ptr"), sym("sa_i")],
                        0,
                        vec![sym("trunc"), sym("i16"), 2]
                    ],
                    vec![
                        sym("store"),
                        sym("i8"),
                        vec![sym("i64->ptr"), sym("sa_i")],
                        2,
                        vec![sym("trunc"), sym("i8"), vec![sym("and"), vec![sym("shr"), sym("port"), 8], 255]]
                    ],
                    vec![
                        sym("store"),
                        sym("i8"),
                        vec![sym("i64->ptr"), sym("sa_i")],
                        3,
                        vec![sym("trunc"), sym("i8"), vec![sym("and"), sym("port"), 255]]
                    ],
                    vec![
                        sym("store"),
                        sym("i32"),
                        vec![sym("i64->ptr"), sym("sa_i")],
                        4,
                        vec![sym("trunc"), sym("i32"), 0]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("ip4"),
                            sym("i64"),
                            vec![sym("call"), "rt_w2p_parse_ipv4", vec![sym("+"), sym("ho"), 16], sym("hlen")]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym(">="), sym("ip4"), 0],
                        vec![
                            sym("progn"),
                            vec![sym("set!"), sym("af"), 2],
                            vec![sym("set!"), sym("salen"), 16],
                            vec![
                                sym("store"),
                                sym("i16"),
                                vec![sym("i64->ptr"), sym("sa_i")],
                                0,
                                vec![sym("trunc"), sym("i16"), 2]
                            ],
                            vec![
                                sym("store"),
                                sym("i8"),
                                vec![sym("i64->ptr"), sym("sa_i")],
                                2,
                                vec![sym("trunc"), sym("i8"), vec![sym("and"), vec![sym("shr"), sym("port"), 8], 255]]
                            ],
                            vec![
                                sym("store"),
                                sym("i8"),
                                vec![sym("i64->ptr"), sym("sa_i")],
                                3,
                                vec![sym("trunc"), sym("i8"), vec![sym("and"), sym("port"), 255]]
                            ],
                            vec![
                                sym("store"),
                                sym("i32"),
                                vec![sym("i64->ptr"), sym("sa_i")],
                                4,
                                vec![sym("trunc"), sym("i32"), sym("ip4")]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("!="),
                                vec![
                                    sym("call"),
                                    "rt_acr_parse_ipv6",
                                    vec![sym("+"), sym("ho"), 16],
                                    sym("hlen"),
                                    vec![sym("+"), sym("sa_i"), 8]
                                ],
                                0
                            ],
                            vec![
                                sym("progn"),
                                vec![sym("set!"), sym("af"), 10],
                                vec![sym("set!"), sym("salen"), 28],
                                vec![
                                    sym("store"),
                                    sym("i16"),
                                    vec![sym("i64->ptr"), sym("sa_i")],
                                    0,
                                    vec![sym("trunc"), sym("i16"), 10]
                                ],
                                vec![
                                    sym("store"),
                                    sym("i8"),
                                    vec![sym("i64->ptr"), sym("sa_i")],
                                    2,
                                    vec![sym("trunc"), sym("i8"), vec![sym("and"), vec![sym("shr"), sym("port"), 8], 255]]
                                ],
                                vec![
                                    sym("store"),
                                    sym("i8"),
                                    vec![sym("i64->ptr"), sym("sa_i")],
                                    3,
                                    vec![sym("trunc"), sym("i8"), vec![sym("and"), sym("port"), 255]]
                                ]
                            ],
                            vec![sym("ret"), vec![None]]
                        ]
                    ]
                ]
            ],
            vec![
                sym("let"),
                vec![vec![sym("fd"), sym("i64"), vec![sym("sys"), sym("socket"), sym("af"), 526338, 0]]],
                vec![sym("if"), vec![sym("<"), sym("fd"), 0], vec![sym("ret"), vec![None]]],
                vec![
                    sym("if"),
                    vec![sym("<"), vec![sym("sys"), sym("bind"), sym("fd"), sym("sa_i"), sym("salen")], 0],
                    vec![sym("progn"), vec![sym("sys-void"), sym("close"), sym("fd")], vec![sym("ret"), vec![None]]]
                ],
                vec![sym("memset"), vec![sym("i64->ptr"), sym("sa_out_i")], 0, 28],
                vec![
                    sym("store"),
                    sym("i32"),
                    vec![sym("i64->ptr"), sym("alen_i")],
                    0,
                    vec![sym("trunc"), sym("i32"), 28]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("<"),
                        vec![sym("call"), "rt_acr_sys_getsockname", sym("fd"), sym("sa_out_i"), sym("alen_i")],
                        0
                    ],
                    vec![sym("progn"), vec![sym("sys-void"), sym("close"), sym("fd")], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![
                            sym("hi"),
                            sym("i64"),
                            vec![
                                sym("zext"),
                                sym("i64"),
                                vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("sa_out_i")], 2]
                            ]
                        ],
                        vec![
                            sym("lo"),
                            sym("i64"),
                            vec![
                                sym("zext"),
                                sym("i64"),
                                vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("sa_out_i")], 3]
                            ]
                        ],
                        vec![sym("bport"), sym("i64"), vec![sym("or"), vec![sym("shl"), sym("hi"), 8], sym("lo")]],
                        vec![sym("pub"), sym("val"), vec![sym("call"), "rt_acr_tcp_fd_publish_kind", sym("fd"), 2]]
                    ],
                    vec![sym("if"), vec![sym("=="), vec![sym("val->i64"), sym("pub")], 7], vec![sym("ret"), vec![None]]],
                    vec![
                        sym("tailcall"),
                        "rt_b_cons",
                        sym("pub"),
                        vec![sym("fix-word"), vec![sym("shl"), sym("bport"), 3]]
                    ]
                ]
            ]
        ]
    ]]]]
}

/// Emit the UDP FIFO copy, drain and page reclaim shared by recvfrom and recvmmsg.
pub fn xa_acr_reactor_udp_fifo_routines() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_acr_udp_copy_msg",
            vec![vec![sym("src"), sym("ptr")], vec![sym("p"), sym("ptr")], vec![sym("maxb"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("iov"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("load"), sym("i64"), sym("p"), 16]]],
                    vec![
                        sym("n"),
                        sym("i64"),
                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("src"), 8]]
                    ],
                    vec![
                        sym("k"),
                        sym("i64"),
                        vec![sym("if"), vec![sym("<"), sym("n"), sym("maxb")], sym("n"), sym("maxb")]
                    ]
                ],
                vec![
                    sym("memcpy"),
                    vec![sym("i64->ptr"), vec![sym("load"), sym("i64"), sym("p"), 0]],
                    vec![sym("i64->ptr"), vec![sym("+"), vec![sym("ptr->i64"), sym("src")], 16]],
                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("src"), 0]]
                ],
                vec![
                    sym("if"),
                    vec![sym(">"), sym("k"), 0],
                    vec![
                        sym("memcpy"),
                        vec![sym("i64->ptr"), vec![sym("load"), sym("i64"), sym("iov"), 0]],
                        vec![sym("i64->ptr"), vec![sym("+"), vec![sym("ptr->i64"), sym("src")], 44]],
                        sym("k")
                    ]
                ],
                vec![sym("store"), sym("i32"), sym("p"), 56, vec![sym("trunc"), sym("i32"), sym("k")]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_udp_reclaim",
            vec![vec![sym("a"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("hi"),
                        sym("i64"),
                        vec![
                            sym("+"),
                            vec![sym("+"), sym("a"), 4096],
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 88]
                        ]
                    ],
                    vec![sym("pg"), sym("i64"), vec![sym("call"), "rt_acr_pagesz"]]
                ],
                vec![sym("if"), vec![sym("=="), sym("pg"), 0], vec![sym("ret")]],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("lo"),
                            sym("i64"),
                            vec![
                                sym("and"),
                                vec![sym("+"), vec![sym("+"), sym("a"), 4096], vec![sym("-"), sym("pg"), 1]],
                                vec![sym("-"), 0, sym("pg")]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("<="), sym("hi"), sym("lo")],
                            vec![
                                sym("=="),
                                vec![sym("call"), "rt_acr_madvise", sym("lo"), vec![sym("-"), sym("hi"), sym("lo")], 4],
                                0
                            ]
                        ],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 88, 0]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_udp_pop",
            vec![
                vec![sym("a"), sym("i64")],
                vec![sym("mvec"), sym("i64")],
                vec![sym("cnt"), sym("i64")],
                vec![sym("maxb"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("head"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 40]],
                    vec![sym("tail"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 48]],
                    vec![sym("i"), sym("i64"), 0]
                ],
                vec![
                    sym("while"),
                    vec![sym("and"), vec![sym("<"), sym("i"), sym("cnt")], vec![sym("!="), sym("head"), sym("tail")]],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("src"),
                                sym("ptr"),
                                vec![
                                    sym("i64->ptr"),
                                    vec![
                                        sym("+"),
                                        vec![sym("+"), sym("a"), 4096],
                                        vec![sym("*"), vec![sym("and"), sym("head"), 63], 69632]
                                    ]
                                ]
                            ],
                            vec![
                                sym("p"),
                                sym("ptr"),
                                vec![sym("i64->ptr"), vec![sym("+"), sym("mvec"), vec![sym("shl"), sym("i"), 6]]]
                            ]
                        ],
                        vec![sym("call-void"), "rt_acr_udp_copy_msg", sym("src"), sym("p"), sym("maxb")]
                    ],
                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]],
                    vec![sym("set!"), sym("head"), vec![sym("+"), sym("head"), 1]]
                ],
                vec![
                    sym("if"),
                    vec![sym("and"), vec![sym(">"), sym("i"), 0], vec![sym("=="), sym("head"), sym("tail")]],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_acr_udp_reclaim", sym("a")],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 40, 0],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 48, 0]
                    ],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 40, sym("head")]
                ],
                vec![sym("ret"), sym("i")]
            ]
        ]
    ]
}

/// Emit UDP multishot receive routing, parking and retirement handoff.
pub fn xa_acr_reactor_udp_mshot_routines() -> Val {
    vec![vec![sym("routine"), "rt_acr_udp_mshot_recv", vec![
        vec![sym("th"), sym("i64")],
        vec![sym("fd"), sym("i64")],
        vec![sym("mvec"), sym("i64")],
        vec![sym("cnt"), sym("i64")],
        vec![sym("maxb"), sym("i64")],
        vec![sym("tmo"), sym("i64")]
    ], sym("->"), vec![sym("i64"), sym("i64")], vec![sym("attrs"), sym("noguard")], vec![sym("let"), vec![
        vec![
            sym("ep"),
            sym("i64"),
            vec![
                sym("+"),
                vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_tcp_fd_tbl"]], 0],
                vec![sym("shl"), vec![sym("and"), sym("th"), 1048575], 6]
            ]
        ]
    ], vec![
        sym("if"),
        vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ep")], 24], 2],
        vec![sym("ret"), -1000, -1]
    ], vec![
        sym("if"),
        vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("ep")], 16], 0],
        vec![
            sym("ret"),
            vec![
                sym("call"),
                "rt_acr_udp_spill_take",
                sym("th"),
                sym("ep"),
                sym("mvec"),
                sym("cnt"),
                sym("maxb")
            ],
            -1
        ]
    ], vec![
        sym("if"),
        vec![
            sym("=="),
            vec![
                sym("load-acq"),
                sym("i64"),
                vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_reactor_inited"]],
                0
            ],
            0
        ],
        vec![
            sym("if"),
            vec![
                sym("=="),
                vec![
                    sym("call"),
                    "rt_acr_parse_env_u64",
                    vec![sym("val->i64"), vec![sym("data"), "acr_d_env_uring"]],
                    19,
                    0,
                    0,
                    1
                ],
                0
            ],
            vec![sym("ret"), -1000, -1],
            vec![sym("call-void"), "rt_acr_reactor_ensure"]
        ]
    ], vec![
        sym("if"),
        vec![
            sym("=="),
            vec![
                sym("and"),
                vec![
                    sym("load-acq"),
                    sym("i64"),
                    vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_uring_p3_ok"]],
                    0
                ],
                2
            ],
            0
        ],
        vec![sym("ret"), -1000, -1]
    ], vec![sym("let"), vec![
        vec![sym("deadline"), sym("i64"), -1],
        vec![sym("w"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 208]]],
        vec![sym("polled"), sym("i64"), 0]
    ], vec![sym("while"), vec![sym("=="), 1, 1], vec![
        sym("let*"),
        vec![
            vec![sym("sb"), sym("i64"), vec![sym("call"), "rt_acr_reactor_lock_route", sym("fd"), 1]],
            vec![
                sym("r"),
                sym("i64"),
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 64], 0],
                    0,
                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 48]
                ]
            ],
            vec![
                sym("a"),
                sym("i64"),
                vec![
                    sym("if"),
                    vec![sym("=="), sym("r"), 0],
                    0,
                    vec![sym("call"), "rt_acr_udp_state", sym("r"), sym("fd")]
                ]
            ]
        ],
        vec![
            sym("if"),
            vec![sym("=="), vec![sym("call"), "rt_acr_tcp_fd_live_p", sym("th")], 0],
            vec![
                sym("progn"),
                vec![sym("call-void"), "rt_spin_unlock", sym("sb")],
                vec![sym("ret"), -9, sym("deadline")]
            ]
        ],
        vec![
            sym("if"),
            vec![
                sym("or"),
                vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("ep")], 16], 0],
                vec![sym("=="), sym("r"), 0],
                vec![
                    sym("=="),
                    vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 240], 8192],
                    0
                ]
            ],
            vec![
                sym("progn"),
                vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("ep")], 16, 1],
                vec![sym("call-void"), "rt_spin_unlock", sym("sb")],
                vec![
                    sym("ret"),
                    vec![
                        sym("call"),
                        "rt_acr_udp_spill_take",
                        sym("th"),
                        sym("ep"),
                        sym("mvec"),
                        sym("cnt"),
                        sym("maxb")
                    ],
                    sym("deadline")
                ]
            ]
        ],
        vec![
            sym("if"),
            vec![sym("and"), vec![sym("=="), sym("a"), 0], vec![sym("!="), sym("tmo"), 0]],
            vec![
                sym("progn"),
                vec![sym("set!"), sym("a"), vec![sym("call"), "rt_acr_udp_new", sym("r"), sym("fd"), sym("th")]],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("a"), 0],
                    vec![
                        sym("progn"),
                        vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("ep")], 16, 1],
                        vec![sym("call-void"), "rt_spin_unlock", sym("sb")],
                        vec![sym("ret"), -1000, sym("deadline")]
                    ]
                ]
            ]
        ],
        vec![
            sym("if"),
            vec![
                sym("and"),
                vec![sym("!="), sym("a"), 0],
                vec![
                    sym("!="),
                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 40],
                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 48]
                ]
            ],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("n"),
                        sym("i64"),
                        vec![sym("call"), "rt_acr_udp_pop", sym("a"), sym("mvec"), sym("cnt"), sym("maxb")]
                    ]
                ],
                vec![sym("call-void"), "rt_spin_unlock", sym("sb")],
                vec![sym("ret"), sym("n"), sym("deadline")]
            ]
        ],
        vec![
            sym("if"),
            vec![
                sym("or"),
                vec![sym("=="), sym("a"), 0],
                vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 24], 0]
            ],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("f"),
                        sym("i64"),
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("a"), 0],
                            0,
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 32]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("f"), 8], 0],
                    vec![
                        sym("progn"),
                        vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("ep")], 16, 1],
                        vec![sym("call-void"), "rt_spin_unlock", sym("sb")],
                        vec![sym("ret"), -1000, sym("deadline")]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("=="), sym("tmo"), 0], vec![sym("!="), vec![sym("and"), sym("f"), 16], 0]],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("n"),
                                sym("i64"),
                                vec![sym("call"), "rt_acr_sys_recvmmsg", sym("fd"), sym("mvec"), sym("cnt"), 64, 0]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("n"), -4],
                            vec![sym("progn"), vec![sym("call-void"), "rt_spin_unlock", sym("sb")], vec![sym("continue")]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("or"), vec![sym("=="), sym("tmo"), 0], vec![sym("!="), sym("n"), -11]],
                            vec![
                                sym("progn"),
                                vec![sym("call-void"), "rt_spin_unlock", sym("sb")],
                                vec![
                                    sym("ret"),
                                    vec![
                                        sym("if"),
                                        vec![sym("or"), vec![sym(">"), sym("n"), 0], vec![sym("=="), sym("n"), -11]],
                                        sym("n"),
                                        -1000
                                    ],
                                    sym("deadline")
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("if"),
            vec![sym("=="), sym("tmo"), 0],
            vec![
                sym("progn"),
                vec![sym("call-void"), "rt_spin_unlock", sym("sb")],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), sym("polled"), 0],
                        vec![sym("=="), vec![sym("call"), "rt_acr_uring_local_p", sym("sb")], 0]
                    ],
                    vec![sym("ret"), -11, sym("deadline")]
                ],
                vec![sym("set!"), sym("polled"), 1],
                vec![
                    sym("call-void"),
                    "rt_acr_reactor_poll_shard",
                    vec![
                        sym("load"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("+"), vec![sym("tc-load"), sym("base")], 122896]],
                        0
                    ],
                    0,
                    0,
                    0,
                    0
                ],
                vec![sym("continue")]
            ]
        ],
        vec![
            sym("if"),
            vec![sym("=="), vec![sym("call"), "rt_acr_udp_arm", sym("sb"), sym("r"), sym("a"), sym("fd")], 0],
            vec![
                sym("progn"),
                vec![sym("call-void"), "rt_spin_unlock", sym("sb")],
                vec![sym("ret"), -1000, sym("deadline")]
            ]
        ],
        vec![
            sym("let"),
            vec![vec![sym("dl"), sym("i64"), 0]],
            vec![
                sym("if"),
                vec![sym(">"), sym("tmo"), 0],
                vec![
                    sym("let-mv"),
                    vec![vec![sym("d2"), sym("i64")], vec![sym("w2"), sym("i64")]],
                    vec![sym("call"), "rt_acr_net_wait_dl", sym("deadline"), sym("tmo")],
                    vec![sym("set!"), sym("deadline"), sym("d2")],
                    vec![sym("set!"), sym("dl"), sym("w2")]
                ]
            ],
            vec![
                sym("if"),
                vec![sym("<"), sym("dl"), 0],
                vec![
                    sym("progn"),
                    vec![sym("call-void"), "rt_acr_udp_wait_cancelled", sym("sb"), sym("fd")],
                    vec![sym("call-void"), "rt_spin_unlock", sym("sb")],
                    vec![sym("ret"), -11, sym("deadline")]
                ]
            ],
            vec![sym("call-void"), "rt_acr_upb_fill", sym("w"), sym("fd"), sym("th"), 27, 0, sym("dl")],
            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 112, 8],
            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 168, sym("maxb")],
            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 184, sym("mvec")],
            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 192, sym("cnt")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("rc"), sym("i64"), vec![sym("call"), "rt_acr_upb_park", sym("sb"), sym("w"), 0]],
                    vec![sym("filled"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 176]]
                ],
                vec![sym("if"), vec![sym(">"), sym("filled"), 0], vec![sym("ret"), sym("filled"), sym("deadline")]],
                vec![
                    sym("if"),
                    vec![sym("and"), vec![sym("<="), sym("rc"), 0], vec![sym("!="), sym("rc"), -1000]],
                    vec![sym("ret"), sym("rc"), sym("deadline")]
                ]
            ]
        ]
    ]], vec![sym("ret"), -11, sym("deadline")]]]], vec![
        sym("routine"),
        "rt_acr_udp_spill_take",
        vec![
            vec![sym("th"), sym("i64")],
            vec![sym("ep"), sym("i64")],
            vec![sym("mvec"), sym("i64")],
            vec![sym("cnt"), sym("i64")],
            vec![sym("maxb"), sym("i64")]
        ],
        sym("->"),
        vec![sym("i64")],
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("if"),
            vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("ep")], 32], 0],
            vec![sym("ret"), -1000]
        ],
        vec![
            sym("let*"),
            vec![
                vec![sym("lk"), sym("i64"), vec![sym("call"), "rt_acr_tcp_fd_lock_ptr", sym("th")]],
                vec![sym("n"), sym("i64"), 0]
            ],
            vec![sym("call-void"), "rt_spin_lock", sym("lk")],
            vec![
                sym("let"),
                vec![vec![sym("a"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ep")], 32]]],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("a"), 0],
                    vec![
                        sym("set!"),
                        sym("n"),
                        vec![sym("call"), "rt_acr_udp_pop", sym("a"), sym("mvec"), sym("cnt"), sym("maxb")]
                    ]
                ]
            ],
            vec![sym("call-void"), "rt_spin_unlock", sym("lk")],
            vec![sym("ret"), vec![sym("if"), vec![sym("=="), sym("n"), 0], -1000, sym("n")]]
        ]
    ], vec![
        sym("routine"),
        "rt_acr_udp_arm",
        vec![
            vec![sym("sb"), sym("i64")],
            vec![sym("r"), sym("i64")],
            vec![sym("a"), sym("i64")],
            vec![sym("fd"), sym("i64")]
        ],
        sym("->"),
        vec![sym("i64")],
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("if"),
            vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 24], 0],
            vec![sym("ret"), 1]
        ],
        vec![
            sym("let"),
            vec![vec![sym("id"), sym("i64"), vec![sym("call"), "rt_acr_upb_token_locked", sym("r"), sym("fd"), 1]]],
            vec![sym("if"), vec![sym("=="), sym("id"), 0], vec![sym("ret"), 0]],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("call"), "rt_acr_uring_enqueue_locked", sym("r"), sym("id"), 0], 0],
                vec![sym("ret"), 0]
            ],
            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 24, sym("id")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("call"), "rt_acr_uring_local_p", sym("sb")], 0],
                vec![sym("call-void"), "rt_acr_uring_kick", sym("sb")]
            ],
            vec![sym("ret"), 1]
        ]
    ], vec![
        sym("routine"),
        "rt_acr_udp_mshot_one",
        vec![
            vec![sym("th"), sym("i64")],
            vec![sym("fd"), sym("i64")],
            vec![sym("buf"), sym("i64")],
            vec![sym("sa"), sym("i64")],
            vec![sym("maxb"), sym("i64")],
            vec![sym("tmo"), sym("i64")]
        ],
        sym("->"),
        vec![sym("i64"), sym("i64")],
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("let"),
            vec![
                vec![sym("m"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 64]]],
                vec![sym("iov"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 16]]]
            ],
            vec![sym("memset"), vec![sym("i64->ptr"), sym("m")], 0, 64],
            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("m")], 0, sym("sa")],
            vec![
                sym("store"),
                sym("i32"),
                vec![sym("i64->ptr"), sym("m")],
                8,
                vec![sym("trunc"), sym("i32"), 32]
            ],
            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("m")], 16, sym("iov")],
            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("m")], 24, 1],
            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("iov")], 0, sym("buf")],
            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("iov")], 8, sym("maxb")],
            vec![
                sym("let-mv"),
                vec![vec![sym("rc"), sym("i64")], vec![sym("dl"), sym("i64")]],
                vec![
                    sym("call"),
                    "rt_acr_udp_mshot_recv",
                    sym("th"),
                    sym("fd"),
                    sym("m"),
                    1,
                    sym("maxb"),
                    sym("tmo")
                ],
                vec![
                    sym("ret"),
                    vec![
                        sym("if"),
                        vec![sym(">"), sym("rc"), 0],
                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("m")], 56]],
                        vec![sym("if"), vec![sym("=="), sym("rc"), 0], -11, sym("rc")]
                    ],
                    sym("dl")
                ]
            ]
        ]
    ]]
}

/// Emit UDP send, receive and close.
// local
fn xa_acr_reactor_v6_udp_io_routines() -> Val {
    vec![vec![sym("routine"), "rt_acr_udp_send_to", vec![
        vec![sym("fd_val"), sym("val")],
        vec![sym("host_str"), sym("val")],
        vec![sym("port_val"), sym("val")],
        vec![sym("data_str"), sym("val")],
        vec![sym("timeout_ms_val"), sym("val")]
    ], sym("->"), vec![sym("val")], vec![sym("call-void"), "rt_w1s_chk_cap", 8], vec![
        sym("let"),
        vec![
            vec![sym("fw"), sym("i64"), vec![sym("val->i64"), sym("fd_val")]],
            vec![sym("hw"), sym("i64"), vec![sym("val->i64"), sym("host_str")]],
            vec![sym("pw"), sym("i64"), vec![sym("val->i64"), sym("port_val")]],
            vec![sym("dw"), sym("i64"), vec![sym("val->i64"), sym("data_str")]],
            vec![sym("tw"), sym("i64"), vec![sym("val->i64"), sym("timeout_ms_val")]]
        ],
        vec![
            sym("if"),
            vec![
                sym("or"),
                vec![sym("!="), vec![sym("and"), sym("fw"), 7], 0],
                vec![sym("!="), vec![sym("and"), sym("pw"), 7], 0],
                vec![sym("!="), vec![sym("and"), sym("tw"), 7], 0]
            ],
            vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), vec![None]]]
        ],
        vec![
            sym("if"),
            vec![
                sym("or"),
                vec![sym("!="), vec![sym("and"), sym("hw"), 7], 2],
                vec![sym("!="), vec![sym("and"), sym("dw"), 7], 2]
            ],
            vec![sym("progn"), vec![sym("call-void"), "rt_err_not_str"], vec![sym("ret"), vec![None]]]
        ],
        vec![
            sym("let*"),
            vec![
                vec![sym("ho"), sym("i64"), vec![sym("-"), sym("hw"), 2]],
                vec![sym("hlen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ho")], 8]],
                vec![sym("port"), sym("i64"), vec![sym("sar"), sym("pw"), 3]],
                vec![sym("tmo_ms"), sym("i64"), vec![sym("sar"), sym("tw"), 3]]
            ],
            vec![
                sym("if"),
                vec![sym("or"), vec![sym("<"), sym("port"), 1], vec![sym(">"), sym("port"), 65535]],
                vec![sym("ret"), vec![None]]
            ],
            vec![
                sym("let"),
                vec![
                    vec![sym("sa_i"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 32]]],
                    vec![sym("salen"), sym("i64"), 0]
                ],
                vec![sym("memset"), vec![sym("i64->ptr"), sym("sa_i")], 0, 28],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("ip4"),
                            sym("i64"),
                            vec![sym("call"), "rt_w2p_parse_ipv4", vec![sym("+"), sym("ho"), 16], sym("hlen")]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym(">="), sym("ip4"), 0],
                        vec![
                            sym("progn"),
                            vec![sym("set!"), sym("salen"), 16],
                            vec![
                                sym("store"),
                                sym("i16"),
                                vec![sym("i64->ptr"), sym("sa_i")],
                                0,
                                vec![sym("trunc"), sym("i16"), 2]
                            ],
                            vec![
                                sym("store"),
                                sym("i8"),
                                vec![sym("i64->ptr"), sym("sa_i")],
                                2,
                                vec![sym("trunc"), sym("i8"), vec![sym("and"), vec![sym("shr"), sym("port"), 8], 255]]
                            ],
                            vec![
                                sym("store"),
                                sym("i8"),
                                vec![sym("i64->ptr"), sym("sa_i")],
                                3,
                                vec![sym("trunc"), sym("i8"), vec![sym("and"), sym("port"), 255]]
                            ],
                            vec![
                                sym("store"),
                                sym("i32"),
                                vec![sym("i64->ptr"), sym("sa_i")],
                                4,
                                vec![sym("trunc"), sym("i32"), sym("ip4")]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("!="),
                                vec![
                                    sym("call"),
                                    "rt_acr_parse_ipv6",
                                    vec![sym("+"), sym("ho"), 16],
                                    sym("hlen"),
                                    vec![sym("+"), sym("sa_i"), 8]
                                ],
                                0
                            ],
                            vec![
                                sym("progn"),
                                vec![sym("set!"), sym("salen"), 28],
                                vec![
                                    sym("store"),
                                    sym("i16"),
                                    vec![sym("i64->ptr"), sym("sa_i")],
                                    0,
                                    vec![sym("trunc"), sym("i16"), 10]
                                ],
                                vec![
                                    sym("store"),
                                    sym("i8"),
                                    vec![sym("i64->ptr"), sym("sa_i")],
                                    2,
                                    vec![sym("trunc"), sym("i8"), vec![sym("and"), vec![sym("shr"), sym("port"), 8], 255]]
                                ],
                                vec![
                                    sym("store"),
                                    sym("i8"),
                                    vec![sym("i64->ptr"), sym("sa_i")],
                                    3,
                                    vec![sym("trunc"), sym("i8"), vec![sym("and"), sym("port"), 255]]
                                ]
                            ],
                            vec![sym("ret"), vec![None]]
                        ]
                    ]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("th"), sym("i64"), vec![sym("sar"), sym("fw"), 3]],
                        vec![sym("fd"), sym("i64"), vec![sym("call"), "rt_acr_tcp_fd_get", sym("th")]],
                        vec![sym("deadline"), sym("i64"), -1],
                        vec![sym("rc"), sym("i64"), -1]
                    ],
                    vec![sym("if"), vec![sym("<"), sym("fd"), 0], vec![sym("ret"), vec![None]]],
                    vec![
                        sym("while"),
                        vec![sym("=="), 1, 1],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("doff"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("data_str")], 2]],
                                vec![sym("slen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("doff")], 8]]
                            ],
                            vec![
                                sym("set!"),
                                sym("rc"),
                                vec![
                                    sym("sys"),
                                    sym("sendto"),
                                    sym("fd"),
                                    vec![sym("+"), sym("doff"), 16],
                                    sym("slen"),
                                    16448,
                                    sym("sa_i"),
                                    sym("salen")
                                ]
                            ]
                        ],
                        vec![sym("if"), vec![sym("=="), sym("rc"), -4], vec![sym("continue")]],
                        vec![sym("if"), vec![sym("!="), sym("rc"), -11], vec![sym("break")]],
                        vec![sym("if"), vec![sym("=="), sym("tmo_ms"), 0], vec![sym("break")]],
                        vec![
                            sym("let"),
                            vec![vec![sym("wdl"), sym("i64"), -1]],
                            vec![
                                sym("if"),
                                vec![sym(">"), sym("tmo_ms"), 0],
                                vec![
                                    sym("let-mv"),
                                    vec![vec![sym("d2"), sym("i64")], vec![sym("w2"), sym("i64")]],
                                    vec![sym("call"), "rt_acr_net_wait_dl", sym("deadline"), sym("tmo_ms")],
                                    vec![sym("set!"), sym("deadline"), sym("d2")],
                                    vec![sym("set!"), sym("wdl"), sym("w2")]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("and"), vec![sym(">"), sym("tmo_ms"), 0], vec![sym("<"), sym("wdl"), 0]],
                                vec![sym("break")]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("<="),
                                    vec![
                                        sym("call"),
                                        "rt_acr_reactor_wait_fd_dl",
                                        sym("fd"),
                                        4,
                                        sym("wdl"),
                                        vec![sym("+"), sym("th"), 1]
                                    ],
                                    0
                                ],
                                vec![sym("break")]
                            ]
                        ]
                    ],
                    vec![sym("call-void"), "rt_acr_tcp_fd_put", sym("th")],
                    vec![
                        sym("ret"),
                        vec![
                            sym("if"),
                            vec![sym("<"), sym("rc"), 0],
                            vec![None],
                            vec![sym("fix-word"), vec![sym("shl"), sym("rc"), 3]]
                        ]
                    ]
                ]
            ]
        ]
    ]], vec![sym("routine"), "rt_acr_udp_recv_from", vec![
        vec![sym("fd_val"), sym("val")],
        vec![sym("max_bytes_val"), sym("val")],
        vec![sym("timeout_ms_val"), sym("val")]
    ], sym("->"), vec![sym("val")], vec![sym("call-void"), "rt_w1s_chk_cap", 8], vec![sym("let"), vec![
        vec![sym("fw"), sym("i64"), vec![sym("val->i64"), sym("fd_val")]],
        vec![sym("mw"), sym("i64"), vec![sym("val->i64"), sym("max_bytes_val")]],
        vec![sym("tw"), sym("i64"), vec![sym("val->i64"), sym("timeout_ms_val")]]
    ], vec![
        sym("if"),
        vec![
            sym("or"),
            vec![sym("!="), vec![sym("and"), sym("fw"), 7], 0],
            vec![sym("!="), vec![sym("and"), sym("mw"), 7], 0],
            vec![sym("!="), vec![sym("and"), sym("tw"), 7], 0]
        ],
        vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), vec![None]]]
    ], vec![sym("let"), vec![
        vec![sym("max_b"), sym("i64"), vec![sym("sar"), sym("mw"), 3]],
        vec![sym("tmo_ms"), sym("i64"), vec![sym("sar"), sym("tw"), 3]]
    ], vec![
        sym("if"),
        vec![sym("or"), vec![sym("<"), sym("max_b"), 0], vec![sym(">"), sym("max_b"), 16777216]],
        vec![sym("ret"), vec![None]]
    ], vec![
        sym("let*"),
        vec![
            vec![sym("th"), sym("i64"), vec![sym("sar"), sym("fw"), 3]],
            vec![sym("fd"), sym("i64"), vec![sym("call"), "rt_acr_tcp_fd_get", sym("th")]]
        ],
        vec![sym("if"), vec![sym("<"), sym("fd"), 0], vec![sym("ret"), vec![None]]],
        vec![
            sym("let"),
            vec![
                vec![sym("sbuf"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 4096]]],
                vec![sym("sa_i"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 128]]],
                vec![sym("alen_i"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 8]]],
                vec![sym("buf"), sym("i64"), 0],
                vec![sym("mcap"), sym("i64"), 0],
                vec![sym("deadline"), sym("i64"), -1],
                vec![sym("rc"), sym("i64"), -1]
            ],
            vec![sym("memset"), vec![sym("i64->ptr"), sym("sa_i")], 0, 128],
            vec![
                sym("if"),
                vec![sym("<="), sym("max_b"), 4096],
                vec![sym("set!"), sym("buf"), sym("sbuf")],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("cap"), sym("i64"), vec![sym("and"), vec![sym("+"), sym("max_b"), 4095], -4096]],
                        vec![sym("m"), sym("i64"), vec![sym("sys"), sym("mmap"), 0, sym("cap"), 3, 34, -1, 0]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("or"), vec![sym("<="), sym("m"), 0], vec![sym("u>"), sym("m"), -4096]],
                        vec![
                            sym("progn"),
                            vec![sym("call-void"), "rt_acr_tcp_fd_put", sym("th")],
                            vec![sym("ret"), vec![None]]
                        ]
                    ],
                    vec![sym("set!"), sym("buf"), sym("m")],
                    vec![sym("set!"), sym("mcap"), sym("cap")]
                ]
            ],
            vec![
                sym("let-mv"),
                vec![vec![sym("nr"), sym("i64")], vec![sym("dl"), sym("i64")]],
                vec![
                    sym("call"),
                    "rt_acr_udp_mshot_one",
                    sym("th"),
                    sym("fd"),
                    sym("buf"),
                    sym("sa_i"),
                    sym("max_b"),
                    sym("tmo_ms")
                ],
                vec![sym("set!"), sym("rc"), sym("nr")],
                vec![sym("set!"), sym("deadline"), sym("dl")]
            ],
            vec![
                sym("while"),
                vec![sym("=="), sym("rc"), -1000],
                vec![sym("memset"), vec![sym("i64->ptr"), sym("sa_i")], 0, 128],
                vec![
                    sym("store"),
                    sym("i32"),
                    vec![sym("i64->ptr"), sym("alen_i")],
                    0,
                    vec![sym("trunc"), sym("i32"), 128]
                ],
                vec![
                    sym("set!"),
                    sym("rc"),
                    vec![
                        sym("sys"),
                        sym("recvfrom"),
                        sym("fd"),
                        sym("buf"),
                        sym("max_b"),
                        64,
                        sym("sa_i"),
                        sym("alen_i")
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("rc"), -4],
                    vec![sym("progn"), vec![sym("set!"), sym("rc"), -1000], vec![sym("continue")]]
                ],
                vec![sym("if"), vec![sym("!="), sym("rc"), -11], vec![sym("break")]],
                vec![sym("if"), vec![sym("=="), sym("tmo_ms"), 0], vec![sym("break")]],
                vec![
                    sym("let"),
                    vec![vec![sym("wdl"), sym("i64"), -1]],
                    vec![
                        sym("if"),
                        vec![sym(">"), sym("tmo_ms"), 0],
                        vec![
                            sym("let-mv"),
                            vec![vec![sym("d2"), sym("i64")], vec![sym("w2"), sym("i64")]],
                            vec![sym("call"), "rt_acr_net_wait_dl", sym("deadline"), sym("tmo_ms")],
                            vec![sym("set!"), sym("deadline"), sym("d2")],
                            vec![sym("set!"), sym("wdl"), sym("w2")]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("and"), vec![sym(">"), sym("tmo_ms"), 0], vec![sym("<"), sym("wdl"), 0]],
                        vec![sym("break")]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("<="),
                            vec![
                                sym("call"),
                                "rt_acr_reactor_wait_fd_dl",
                                sym("fd"),
                                1,
                                sym("wdl"),
                                vec![sym("+"), sym("th"), 1]
                            ],
                            0
                        ],
                        vec![sym("break")]
                    ]
                ],
                vec![sym("set!"), sym("rc"), -1000]
            ],
            vec![sym("call-void"), "rt_acr_tcp_fd_put", sym("th")],
            vec![
                sym("if"),
                vec![sym("<"), sym("rc"), 0],
                vec![
                    sym("progn"),
                    vec![
                        sym("if"),
                        vec![sym(">"), sym("mcap"), 0],
                        vec![sym("sys-void"), sym("munmap"), sym("buf"), sym("mcap")]
                    ],
                    vec![sym("ret"), vec![None]]
                ]
            ],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("payload"),
                        sym("val"),
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("rc"), 0],
                            vec![sym("data"), "acr_d_reactor_empty"],
                            vec![sym("call"), "rt_w1s_str_from_buf", sym("buf"), sym("rc")]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym(">"), sym("mcap"), 0],
                    vec![sym("sys-void"), sym("munmap"), sym("buf"), sym("mcap")]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![
                            sym("fam"),
                            sym("i64"),
                            vec![
                                sym("and"),
                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i16"), vec![sym("i64->ptr"), sym("sa_i")], 0]],
                                65535
                            ]
                        ],
                        vec![
                            sym("phi"),
                            sym("i64"),
                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("sa_i")], 2]]
                        ],
                        vec![
                            sym("plo"),
                            sym("i64"),
                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("sa_i")], 3]]
                        ],
                        vec![sym("pport"), sym("i64"), vec![sym("or"), vec![sym("shl"), sym("phi"), 8], sym("plo")]],
                        vec![
                            sym("peer_ip"),
                            sym("val"),
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("fam"), 2],
                                vec![sym("call"), "rt_acr_fmt_ipv4", vec![sym("+"), sym("sa_i"), 4]],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("fam"), 10],
                                    vec![sym("call"), "rt_acr_fmt_ipv6", vec![sym("+"), sym("sa_i"), 8]],
                                    vec![sym("data"), "acr_d_reactor_empty"]
                                ]
                            ]
                        ],
                        vec![
                            sym("l2"),
                            sym("val"),
                            vec![sym("call"), "rt_b_cons", vec![sym("fix-word"), vec![sym("shl"), sym("pport"), 3]], vec![None]]
                        ],
                        vec![sym("l1"), sym("val"), vec![sym("call"), "rt_b_cons", sym("peer_ip"), sym("l2")]]
                    ],
                    vec![sym("tailcall"), "rt_b_cons", sym("payload"), sym("l1")]
                ]
            ]
        ]
    ]]]], vec![
        sym("routine"),
        "rt_acr_udp_close",
        vec![vec![sym("fd_val"), sym("val")]],
        sym("->"),
        vec![sym("val")],
        vec![sym("tailcall"), "rt_acr_tcp_close", sym("fd_val")]
    ]]
}

/// Emit batched UDP receive routine using Linux recvmmsg(2) with non-blocking recvfrom fallback.
// local
fn xa_acr_reactor_v6_udp_recv_batch_routine() -> Val {
    vec![vec![sym("routine"), "rt_acr_udp_recv_batch", vec![
        vec![sym("fd_val"), sym("val")],
        vec![sym("max_bytes_val"), sym("val")],
        vec![sym("max_count_val"), sym("val")],
        vec![sym("timeout_ms_val"), sym("val")]
    ], sym("->"), vec![sym("val")], vec![sym("call-void"), "rt_w1s_chk_cap", 8], vec![sym("let"), vec![
        vec![sym("fw"), sym("i64"), vec![sym("val->i64"), sym("fd_val")]],
        vec![sym("mw"), sym("i64"), vec![sym("val->i64"), sym("max_bytes_val")]],
        vec![sym("cw"), sym("i64"), vec![sym("val->i64"), sym("max_count_val")]],
        vec![sym("tw"), sym("i64"), vec![sym("val->i64"), sym("timeout_ms_val")]]
    ], vec![
        sym("if"),
        vec![
            sym("or"),
            vec![sym("!="), vec![sym("and"), sym("fw"), 7], 0],
            vec![sym("!="), vec![sym("and"), sym("mw"), 7], 0],
            vec![sym("!="), vec![sym("and"), sym("cw"), 7], 0],
            vec![sym("!="), vec![sym("and"), sym("tw"), 7], 0]
        ],
        vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), vec![None]]]
    ], vec![sym("let"), vec![
        vec![sym("max_b"), sym("i64"), vec![sym("sar"), sym("mw"), 3]],
        vec![sym("cnt"), sym("i64"), vec![sym("sar"), sym("cw"), 3]],
        vec![sym("tmo_ms"), sym("i64"), vec![sym("sar"), sym("tw"), 3]]
    ], vec![
        sym("if"),
        vec![
            sym("or"),
            vec![sym("<"), sym("max_b"), 0],
            vec![sym(">"), sym("max_b"), 65536],
            vec![sym("<="), sym("cnt"), 0]
        ],
        vec![sym("ret"), vec![None]]
    ], vec![sym("if"), vec![sym(">"), sym("cnt"), 64], vec![sym("set!"), sym("cnt"), 64]], vec![sym("let*"), vec![
        vec![sym("th"), sym("i64"), vec![sym("sar"), sym("fw"), 3]],
        vec![sym("fd"), sym("i64"), vec![sym("call"), "rt_acr_tcp_fd_get", sym("th")]]
    ], vec![sym("if"), vec![sym("<"), sym("fd"), 0], vec![sym("ret"), vec![None]]], vec![sym("let*"), vec![
        vec![sym("stride"), sym("i64"), vec![sym("and"), vec![sym("+"), sym("max_b"), 7], -8]],
        vec![sym("mvec_sz"), sym("i64"), vec![sym("shl"), sym("cnt"), 6]],
        vec![sym("iov_sz"), sym("i64"), vec![sym("shl"), sym("cnt"), 4]],
        vec![sym("sa_sz"), sym("i64"), vec![sym("shl"), sym("cnt"), 5]],
        vec![
            sym("tot"),
            sym("i64"),
            vec![
                sym("+"),
                vec![sym("+"), vec![sym("+"), sym("mvec_sz"), sym("iov_sz")], sym("sa_sz")],
                vec![sym("*"), sym("cnt"), vec![sym("if"), vec![sym(">"), sym("stride"), 0], sym("stride"), 8]]
            ]
        ],
        vec![
            sym("cap"),
            sym("i64"),
            vec![
                sym("if"),
                vec![sym("<="), sym("tot"), 69632],
                69632,
                vec![sym("and"), vec![sym("+"), sym("tot"), 4095], -4096]
            ]
        ],
        vec![sym("slab"), sym("i64"), 0]
    ], vec![
        sym("if"),
        vec![sym("=="), sym("cap"), 69632],
        vec![
            sym("let"),
            vec![
                vec![sym("cbase"), sym("i64"), vec![sym("sym-addr"), "acr_udp_batch_cache"]],
                vec![sym("s"), sym("i64"), 0]
            ],
            vec![
                sym("while"),
                vec![sym("and"), vec![sym("<"), sym("s"), 4], vec![sym("=="), sym("slab"), 0]],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("p"),
                            sym("i64"),
                            vec![
                                sym("xchg"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("+"), sym("cbase"), vec![sym("shl"), sym("s"), 3]]],
                                0,
                                0
                            ]
                        ]
                    ],
                    vec![sym("if"), vec![sym("!="), sym("p"), 0], vec![sym("set!"), sym("slab"), sym("p")]]
                ],
                vec![sym("set!"), sym("s"), vec![sym("+"), sym("s"), 1]]
            ]
        ]
    ], vec![
        sym("if"),
        vec![sym("=="), sym("slab"), 0],
        vec![sym("set!"), sym("slab"), vec![sym("sys"), sym("mmap"), 0, sym("cap"), 3, 34, -1, 0]]
    ], vec![
        sym("if"),
        vec![sym("or"), vec![sym("<="), sym("slab"), 0], vec![sym("u>"), sym("slab"), -4096]],
        vec![
            sym("progn"),
            vec![sym("call-void"), "rt_acr_tcp_fd_put", sym("th")],
            vec![sym("ret"), vec![None]]
        ]
    ], vec![
        sym("let"),
        vec![
            vec![sym("mvec"), sym("i64"), sym("slab")],
            vec![sym("iovs"), sym("i64"), vec![sym("+"), sym("slab"), sym("mvec_sz")]],
            vec![
                sym("sas"),
                sym("i64"),
                vec![sym("+"), vec![sym("+"), sym("slab"), sym("mvec_sz")], sym("iov_sz")]
            ],
            vec![
                sym("bufs"),
                sym("i64"),
                vec![
                    sym("+"),
                    vec![sym("+"), vec![sym("+"), sym("slab"), sym("mvec_sz")], sym("iov_sz")],
                    sym("sa_sz")
                ]
            ],
            vec![
                sym("bstride"),
                sym("i64"),
                vec![sym("if"), vec![sym(">"), sym("stride"), 0], sym("stride"), 8]
            ],
            vec![sym("alen_i"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 8]]],
            vec![sym("deadline"), sym("i64"), -1],
            vec![sym("rc"), sym("i64"), -1],
            vec![sym("i"), sym("i64"), 0],
            vec![sym("try_mshot"), sym("i64"), 1]
        ],
        vec![
            sym("while"),
            vec![sym("=="), 1, 1],
            vec![sym("memset"), vec![sym("i64->ptr"), sym("mvec")], 0, sym("mvec_sz")],
            vec![sym("memset"), vec![sym("i64->ptr"), sym("sas")], 0, sym("sa_sz")],
            vec![sym("set!"), sym("i"), 0],
            vec![
                sym("while"),
                vec![sym("<"), sym("i"), sym("cnt")],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("mp"), sym("i64"), vec![sym("+"), sym("mvec"), vec![sym("shl"), sym("i"), 6]]],
                        vec![sym("ip"), sym("i64"), vec![sym("+"), sym("iovs"), vec![sym("shl"), sym("i"), 4]]]
                    ],
                    vec![
                        sym("store"),
                        sym("i64"),
                        vec![sym("i64->ptr"), sym("ip")],
                        0,
                        vec![sym("+"), sym("bufs"), vec![sym("*"), sym("i"), sym("bstride")]]
                    ],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("ip")], 8, sym("max_b")],
                    vec![
                        sym("store"),
                        sym("i64"),
                        vec![sym("i64->ptr"), sym("mp")],
                        0,
                        vec![sym("+"), sym("sas"), vec![sym("shl"), sym("i"), 5]]
                    ],
                    vec![
                        sym("store"),
                        sym("i32"),
                        vec![sym("i64->ptr"), sym("mp")],
                        8,
                        vec![sym("trunc"), sym("i32"), 32]
                    ],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("mp")], 16, sym("ip")],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("mp")], 24, 1]
                ],
                vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
            ],
            vec![
                sym("if"),
                vec![sym("!="), sym("try_mshot"), 0],
                vec![
                    sym("progn"),
                    vec![sym("set!"), sym("try_mshot"), 0],
                    vec![
                        sym("let-mv"),
                        vec![vec![sym("nr"), sym("i64")], vec![sym("dl"), sym("i64")]],
                        vec![
                            sym("call"),
                            "rt_acr_udp_mshot_recv",
                            sym("th"),
                            sym("fd"),
                            sym("mvec"),
                            sym("cnt"),
                            sym("max_b"),
                            sym("tmo_ms")
                        ],
                        vec![sym("set!"), sym("rc"), sym("nr")],
                        vec![sym("set!"), sym("deadline"), sym("dl")]
                    ],
                    vec![sym("if"), vec![sym("!="), sym("rc"), -1000], vec![sym("break")]]
                ]
            ],
            vec![
                sym("set!"),
                sym("rc"),
                vec![sym("call"), "rt_acr_sys_recvmmsg", sym("fd"), sym("mvec"), sym("cnt"), 64, 0]
            ],
            vec![
                sym("if"),
                vec![sym("=="), sym("rc"), -38],
                vec![
                    sym("let"),
                    vec![vec![sym("k"), sym("i64"), 0]],
                    vec![sym("set!"), sym("rc"), 0],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("k"), sym("cnt")],
                        vec![
                            sym("store"),
                            sym("i32"),
                            vec![sym("i64->ptr"), sym("alen_i")],
                            0,
                            vec![sym("trunc"), sym("i32"), 32]
                        ],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("r"),
                                    sym("i64"),
                                    vec![
                                        sym("sys"),
                                        sym("recvfrom"),
                                        sym("fd"),
                                        vec![sym("+"), sym("bufs"), vec![sym("*"), sym("k"), sym("bstride")]],
                                        sym("max_b"),
                                        64,
                                        vec![sym("+"), sym("sas"), vec![sym("shl"), sym("k"), 5]],
                                        sym("alen_i")
                                    ]
                                ]
                            ],
                            vec![sym("if"), vec![sym("=="), sym("r"), -4], vec![sym("continue")]],
                            vec![
                                sym("if"),
                                vec![sym("<"), sym("r"), 0],
                                vec![
                                    sym("progn"),
                                    vec![sym("if"), vec![sym("=="), sym("k"), 0], vec![sym("set!"), sym("rc"), sym("r")]],
                                    vec![sym("break")]
                                ]
                            ],
                            vec![
                                sym("store"),
                                sym("i32"),
                                vec![sym("i64->ptr"), vec![sym("+"), sym("mvec"), vec![sym("shl"), sym("k"), 6]]],
                                56,
                                vec![sym("trunc"), sym("i32"), sym("r")]
                            ],
                            vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]],
                            vec![sym("set!"), sym("rc"), sym("k")]
                        ]
                    ]
                ]
            ],
            vec![sym("if"), vec![sym("=="), sym("rc"), -4], vec![sym("continue")]],
            vec![sym("if"), vec![sym("!="), sym("rc"), -11], vec![sym("break")]],
            vec![sym("if"), vec![sym("=="), sym("tmo_ms"), 0], vec![sym("break")]],
            vec![
                sym("let"),
                vec![vec![sym("wdl"), sym("i64"), -1]],
                vec![
                    sym("if"),
                    vec![sym(">"), sym("tmo_ms"), 0],
                    vec![
                        sym("let-mv"),
                        vec![vec![sym("d2"), sym("i64")], vec![sym("w2"), sym("i64")]],
                        vec![sym("call"), "rt_acr_net_wait_dl", sym("deadline"), sym("tmo_ms")],
                        vec![sym("set!"), sym("deadline"), sym("d2")],
                        vec![sym("set!"), sym("wdl"), sym("w2")]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("and"), vec![sym(">"), sym("tmo_ms"), 0], vec![sym("<"), sym("wdl"), 0]],
                    vec![sym("break")]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("<="),
                        vec![
                            sym("call"),
                            "rt_acr_reactor_wait_fd_dl",
                            sym("fd"),
                            1,
                            sym("wdl"),
                            vec![sym("+"), sym("th"), 1]
                        ],
                        0
                    ],
                    vec![sym("break")]
                ]
            ]
        ],
        vec![sym("call-void"), "rt_acr_tcp_fd_put", sym("th")],
        vec![
            sym("if"),
            vec![sym("<="), sym("rc"), 0],
            vec![
                sym("progn"),
                vec![
                    sym("let"),
                    vec![vec![sym("kept"), sym("i64"), 0]],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("cap"), 69632],
                        vec![
                            sym("let"),
                            vec![
                                vec![sym("cbase"), sym("i64"), vec![sym("sym-addr"), "acr_udp_batch_cache"]],
                                vec![sym("s"), sym("i64"), 0]
                            ],
                            vec![
                                sym("while"),
                                vec![sym("and"), vec![sym("<"), sym("s"), 4], vec![sym("=="), sym("kept"), 0]],
                                vec![
                                    sym("let-mv"),
                                    vec![vec![sym("_o"), sym("i64")], vec![sym("ok"), sym("b1")]],
                                    vec![
                                        sym("cas"),
                                        sym("i64"),
                                        vec![sym("i64->ptr"), vec![sym("+"), sym("cbase"), vec![sym("shl"), sym("s"), 3]]],
                                        0,
                                        0,
                                        sym("slab")
                                    ],
                                    vec![sym("if"), sym("ok"), vec![sym("set!"), sym("kept"), 1]]
                                ],
                                vec![sym("set!"), sym("s"), vec![sym("+"), sym("s"), 1]]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("kept"), 0],
                        vec![sym("sys-void"), sym("munmap"), sym("slab"), sym("cap")]
                    ]
                ],
                vec![sym("ret"), vec![None]]
            ]
        ],
        vec![
            sym("let"),
            vec![
                vec![sym("acc"), sym("val"), vec![None]],
                vec![sym("j"), sym("i64"), vec![sym("-"), sym("rc"), 1]]
            ],
            vec![
                sym("while"),
                vec![sym(">="), sym("j"), 0],
                vec![
                    sym("let*"),
                    vec![
                        vec![
                            sym("n"),
                            sym("i64"),
                            vec![
                                sym("zext"),
                                sym("i64"),
                                vec![
                                    sym("load"),
                                    sym("i32"),
                                    vec![sym("i64->ptr"), vec![sym("+"), sym("mvec"), vec![sym("shl"), sym("j"), 6]]],
                                    56
                                ]
                            ]
                        ],
                        vec![
                            sym("payload"),
                            sym("val"),
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("n"), 0],
                                vec![sym("data"), "acr_d_reactor_empty"],
                                vec![
                                    sym("call"),
                                    "rt_w1s_str_from_buf",
                                    vec![sym("+"), sym("bufs"), vec![sym("*"), sym("j"), sym("bstride")]],
                                    sym("n")
                                ]
                            ]
                        ],
                        vec![sym("sa"), sym("i64"), vec![sym("+"), sym("sas"), vec![sym("shl"), sym("j"), 5]]],
                        vec![
                            sym("fam"),
                            sym("i64"),
                            vec![
                                sym("and"),
                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i16"), vec![sym("i64->ptr"), sym("sa")], 0]],
                                65535
                            ]
                        ],
                        vec![
                            sym("pport"),
                            sym("i64"),
                            vec![
                                sym("or"),
                                vec![
                                    sym("shl"),
                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("sa")], 2]],
                                    8
                                ],
                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("sa")], 3]]
                            ]
                        ],
                        vec![
                            sym("peer_ip"),
                            sym("val"),
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("fam"), 2],
                                vec![sym("call"), "rt_acr_fmt_ipv4", vec![sym("+"), sym("sa"), 4]],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("fam"), 10],
                                    vec![sym("call"), "rt_acr_fmt_ipv6", vec![sym("+"), sym("sa"), 8]],
                                    vec![sym("data"), "acr_d_reactor_empty"]
                                ]
                            ]
                        ],
                        vec![
                            sym("l2"),
                            sym("val"),
                            vec![sym("call"), "rt_b_cons", vec![sym("fix-word"), vec![sym("shl"), sym("pport"), 3]], vec![None]]
                        ],
                        vec![sym("l1"), sym("val"), vec![sym("call"), "rt_b_cons", sym("peer_ip"), sym("l2")]],
                        vec![sym("item"), sym("val"), vec![sym("call"), "rt_b_cons", sym("payload"), sym("l1")]]
                    ],
                    vec![sym("set!"), sym("acc"), vec![sym("call"), "rt_b_cons", sym("item"), sym("acc")]]
                ],
                vec![sym("set!"), sym("j"), vec![sym("-"), sym("j"), 1]]
            ],
            vec![
                sym("let"),
                vec![vec![sym("kept"), sym("i64"), 0]],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("cap"), 69632],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("cbase"), sym("i64"), vec![sym("sym-addr"), "acr_udp_batch_cache"]],
                            vec![sym("s"), sym("i64"), 0]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("and"), vec![sym("<"), sym("s"), 4], vec![sym("=="), sym("kept"), 0]],
                            vec![
                                sym("let-mv"),
                                vec![vec![sym("_o"), sym("i64")], vec![sym("ok"), sym("b1")]],
                                vec![
                                    sym("cas"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), vec![sym("+"), sym("cbase"), vec![sym("shl"), sym("s"), 3]]],
                                    0,
                                    0,
                                    sym("slab")
                                ],
                                vec![sym("if"), sym("ok"), vec![sym("set!"), sym("kept"), 1]]
                            ],
                            vec![sym("set!"), sym("s"), vec![sym("+"), sym("s"), 1]]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("kept"), 0],
                    vec![sym("sys-void"), sym("munmap"), sym("slab"), sym("cap")]
                ]
            ],
            vec![sym("ret"), sym("acc")]
        ]
    ]]]]]]]
}

/// Emit batched UDP send routine using Linux sendmmsg(2) with non-blocking sendto fallback.
// local
fn xa_acr_reactor_v6_udp_send_batch_routine() -> Val {
    vec![vec![sym("routine"), "rt_acr_udp_send_batch", vec![
        vec![sym("fd_val"), sym("val")],
        vec![sym("host_str"), sym("val")],
        vec![sym("port_val"), sym("val")],
        vec![sym("pkts_val"), sym("val")],
        vec![sym("timeout_ms_val"), sym("val")]
    ], sym("->"), vec![sym("val")], vec![sym("call-void"), "rt_w1s_chk_cap", 8], vec![sym("let"), vec![
        vec![sym("fw"), sym("i64"), vec![sym("val->i64"), sym("fd_val")]],
        vec![sym("hw"), sym("i64"), vec![sym("val->i64"), sym("host_str")]],
        vec![sym("pw"), sym("i64"), vec![sym("val->i64"), sym("port_val")]],
        vec![sym("tw"), sym("i64"), vec![sym("val->i64"), sym("timeout_ms_val")]]
    ], vec![
        sym("if"),
        vec![
            sym("or"),
            vec![sym("!="), vec![sym("and"), sym("fw"), 7], 0],
            vec![sym("!="), vec![sym("and"), sym("pw"), 7], 0],
            vec![sym("!="), vec![sym("and"), sym("tw"), 7], 0]
        ],
        vec![
            sym("progn"),
            vec![sym("call-void"), "rt_err_not_num"],
            vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), -1, 3]]]
        ]
    ], vec![
        sym("if"),
        vec![sym("!="), vec![sym("and"), sym("hw"), 7], 2],
        vec![
            sym("progn"),
            vec![sym("call-void"), "rt_err_not_str"],
            vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), -1, 3]]]
        ]
    ], vec![sym("let*"), vec![
        vec![sym("ho"), sym("i64"), vec![sym("-"), sym("hw"), 2]],
        vec![sym("hlen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ho")], 8]],
        vec![sym("port"), sym("i64"), vec![sym("sar"), sym("pw"), 3]],
        vec![sym("tmo_ms"), sym("i64"), vec![sym("sar"), sym("tw"), 3]]
    ], vec![
        sym("if"),
        vec![sym("or"), vec![sym("<"), sym("port"), 1], vec![sym(">"), sym("port"), 65535]],
        vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), -1, 3]]]
    ], vec![sym("let"), vec![
        vec![sym("sa_i"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 32]]],
        vec![sym("salen"), sym("i64"), 0]
    ], vec![sym("memset"), vec![sym("i64->ptr"), sym("sa_i")], 0, 28], vec![
        sym("let"),
        vec![
            vec![
                sym("ip4"),
                sym("i64"),
                vec![sym("call"), "rt_w2p_parse_ipv4", vec![sym("+"), sym("ho"), 16], sym("hlen")]
            ]
        ],
        vec![
            sym("if"),
            vec![sym(">="), sym("ip4"), 0],
            vec![
                sym("progn"),
                vec![sym("set!"), sym("salen"), 16],
                vec![
                    sym("store"),
                    sym("i16"),
                    vec![sym("i64->ptr"), sym("sa_i")],
                    0,
                    vec![sym("trunc"), sym("i16"), 2]
                ],
                vec![
                    sym("store"),
                    sym("i8"),
                    vec![sym("i64->ptr"), sym("sa_i")],
                    2,
                    vec![sym("trunc"), sym("i8"), vec![sym("and"), vec![sym("shr"), sym("port"), 8], 255]]
                ],
                vec![
                    sym("store"),
                    sym("i8"),
                    vec![sym("i64->ptr"), sym("sa_i")],
                    3,
                    vec![sym("trunc"), sym("i8"), vec![sym("and"), sym("port"), 255]]
                ],
                vec![
                    sym("store"),
                    sym("i32"),
                    vec![sym("i64->ptr"), sym("sa_i")],
                    4,
                    vec![sym("trunc"), sym("i32"), sym("ip4")]
                ]
            ],
            vec![
                sym("if"),
                vec![
                    sym("!="),
                    vec![
                        sym("call"),
                        "rt_acr_parse_ipv6",
                        vec![sym("+"), sym("ho"), 16],
                        sym("hlen"),
                        vec![sym("+"), sym("sa_i"), 8]
                    ],
                    0
                ],
                vec![
                    sym("progn"),
                    vec![sym("set!"), sym("salen"), 28],
                    vec![
                        sym("store"),
                        sym("i16"),
                        vec![sym("i64->ptr"), sym("sa_i")],
                        0,
                        vec![sym("trunc"), sym("i16"), 10]
                    ],
                    vec![
                        sym("store"),
                        sym("i8"),
                        vec![sym("i64->ptr"), sym("sa_i")],
                        2,
                        vec![sym("trunc"), sym("i8"), vec![sym("and"), vec![sym("shr"), sym("port"), 8], 255]]
                    ],
                    vec![
                        sym("store"),
                        sym("i8"),
                        vec![sym("i64->ptr"), sym("sa_i")],
                        3,
                        vec![sym("trunc"), sym("i8"), vec![sym("and"), sym("port"), 255]]
                    ]
                ],
                vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), -1, 3]]]
            ]
        ]
    ], vec![sym("let*"), vec![
        vec![sym("th"), sym("i64"), vec![sym("sar"), sym("fw"), 3]],
        vec![sym("fd"), sym("i64"), vec![sym("call"), "rt_acr_tcp_fd_get", sym("th")]]
    ], vec![
        sym("if"),
        vec![sym("<"), sym("fd"), 0],
        vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), -1, 3]]]
    ], vec![
        sym("let"),
        vec![
            vec![sym("mvec"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 2048]]],
            vec![sym("iovs"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 512]]],
            vec![sym("cur"), sym("val"), sym("pkts_val")],
            vec![sym("total"), sym("i64"), 0],
            vec![sym("deadline"), sym("i64"), -1]
        ],
        vec![
            sym("while"),
            vec![sym("=="), vec![sym("and"), vec![sym("val->i64"), sym("cur")], 7], 1],
            vec![
                sym("let"),
                vec![vec![sym("scan"), sym("val"), sym("cur")], vec![sym("cnt"), sym("i64"), 0]],
                vec![sym("memset"), vec![sym("i64->ptr"), sym("mvec")], 0, 2048],
                vec![
                    sym("while"),
                    vec![
                        sym("and"),
                        vec![sym("<"), sym("cnt"), 32],
                        vec![sym("=="), vec![sym("and"), vec![sym("val->i64"), sym("scan")], 7], 1]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("cell"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("scan")], 1]],
                            vec![sym("hd"), sym("val"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("cell")], 8]],
                            vec![sym("hw2"), sym("i64"), vec![sym("val->i64"), sym("hd")]]
                        ],
                        vec![sym("if"), vec![sym("!="), vec![sym("and"), sym("hw2"), 7], 2], vec![sym("break")]],
                        vec![
                            sym("let"),
                            vec![
                                vec![sym("doff"), sym("i64"), vec![sym("-"), sym("hw2"), 2]],
                                vec![sym("mp"), sym("i64"), vec![sym("+"), sym("mvec"), vec![sym("shl"), sym("cnt"), 6]]],
                                vec![sym("ip"), sym("i64"), vec![sym("+"), sym("iovs"), vec![sym("shl"), sym("cnt"), 4]]]
                            ],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("ip")], 0, vec![sym("+"), sym("doff"), 16]],
                            vec![
                                sym("store"),
                                sym("i64"),
                                vec![sym("i64->ptr"), sym("ip")],
                                8,
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("doff")], 8]
                            ],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("mp")], 0, sym("sa_i")],
                            vec![
                                sym("store"),
                                sym("i32"),
                                vec![sym("i64->ptr"), sym("mp")],
                                8,
                                vec![sym("trunc"), sym("i32"), sym("salen")]
                            ],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("mp")], 16, sym("ip")],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("mp")], 24, 1]
                        ],
                        vec![
                            sym("set!"),
                            sym("scan"),
                            vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("cell")], 16]
                        ],
                        vec![sym("set!"), sym("cnt"), vec![sym("+"), sym("cnt"), 1]]
                    ]
                ],
                vec![sym("if"), vec![sym("=="), sym("cnt"), 0], vec![sym("break")]],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("rc"),
                            sym("i64"),
                            vec![sym("call"), "rt_acr_sys_sendmmsg", sym("fd"), sym("mvec"), sym("cnt"), 16448]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("rc"), -38],
                        vec![
                            sym("let"),
                            vec![vec![sym("k"), sym("i64"), 0]],
                            vec![sym("set!"), sym("rc"), 0],
                            vec![
                                sym("while"),
                                vec![sym("<"), sym("k"), sym("cnt")],
                                vec![
                                    sym("let*"),
                                    vec![
                                        vec![sym("ip"), sym("i64"), vec![sym("+"), sym("iovs"), vec![sym("shl"), sym("k"), 4]]],
                                        vec![
                                            sym("r"),
                                            sym("i64"),
                                            vec![sym("sys"), sym("sendto"), sym("fd"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ip")], 0], vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ip")], 8], 16448, sym("sa_i"), sym("salen")]
                                        ]
                                    ],
                                    vec![sym("if"), vec![sym("=="), sym("r"), -4], vec![sym("continue")]],
                                    vec![
                                        sym("if"),
                                        vec![sym("<"), sym("r"), 0],
                                        vec![
                                            sym("progn"),
                                            vec![sym("if"), vec![sym("=="), sym("k"), 0], vec![sym("set!"), sym("rc"), sym("r")]],
                                            vec![sym("break")]
                                        ]
                                    ],
                                    vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]],
                                    vec![sym("set!"), sym("rc"), sym("k")]
                                ]
                            ]
                        ]
                    ],
                    vec![sym("if"), vec![sym("=="), sym("rc"), -4], vec![sym("continue")]],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("rc"), -11],
                        vec![
                            sym("progn"),
                            vec![sym("if"), vec![sym("=="), sym("tmo_ms"), 0], vec![sym("break")]],
                            vec![
                                sym("let"),
                                vec![vec![sym("wdl"), sym("i64"), -1]],
                                vec![
                                    sym("if"),
                                    vec![sym(">"), sym("tmo_ms"), 0],
                                    vec![
                                        sym("let-mv"),
                                        vec![vec![sym("d2"), sym("i64")], vec![sym("w2"), sym("i64")]],
                                        vec![sym("call"), "rt_acr_net_wait_dl", sym("deadline"), sym("tmo_ms")],
                                        vec![sym("set!"), sym("deadline"), sym("d2")],
                                        vec![sym("set!"), sym("wdl"), sym("w2")]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("and"), vec![sym(">"), sym("tmo_ms"), 0], vec![sym("<"), sym("wdl"), 0]],
                                    vec![sym("break")]
                                ],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("<="),
                                        vec![
                                            sym("call"),
                                            "rt_acr_reactor_wait_fd_dl",
                                            sym("fd"),
                                            4,
                                            sym("wdl"),
                                            vec![sym("+"), sym("th"), 1]
                                        ],
                                        0
                                    ],
                                    vec![sym("break")]
                                ]
                            ],
                            vec![sym("continue")]
                        ]
                    ],
                    vec![sym("if"), vec![sym("<="), sym("rc"), 0], vec![sym("break")]],
                    vec![sym("set!"), sym("total"), vec![sym("+"), sym("total"), sym("rc")]],
                    vec![
                        sym("let"),
                        vec![vec![sym("adv"), sym("i64"), 0]],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("adv"), sym("rc")],
                            vec![
                                sym("set!"),
                                sym("cur"),
                                vec![
                                    sym("load"),
                                    sym("val"),
                                    vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("cur")], 1]],
                                    16
                                ]
                            ],
                            vec![sym("set!"), sym("adv"), vec![sym("+"), sym("adv"), 1]]
                        ]
                    ]
                ]
            ]
        ],
        vec![sym("call-void"), "rt_acr_tcp_fd_put", sym("th")],
        vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("total"), 3]]]
    ]]]]]]]
}

/// Emit Linux UDP_GRO setsockopt and UDP_SEGMENT (GSO) sendmsg routines with negative-errno fallback.
// local
fn xa_acr_reactor_v6_udp_gso_routines() -> Val {
    vec![vec![
        sym("routine"),
        "rt_acr_udp_set_gro",
        vec![vec![sym("fd_val"), sym("val")], vec![sym("enable_val"), sym("val")]],
        sym("->"),
        vec![sym("val")],
        vec![sym("call-void"), "rt_w1s_chk_cap", 8],
        vec![
            sym("let"),
            vec![vec![sym("fw"), sym("i64"), vec![sym("val->i64"), sym("fd_val")]]],
            vec![
                sym("if"),
                vec![sym("!="), vec![sym("and"), sym("fw"), 7], 0],
                vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), vec![None]]]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("th"), sym("i64"), vec![sym("sar"), sym("fw"), 3]],
                    vec![sym("fd"), sym("i64"), vec![sym("call"), "rt_acr_tcp_fd_get", sym("th")]]
                ],
                vec![sym("if"), vec![sym("<"), sym("fd"), 0], vec![sym("ret"), vec![None]]],
                vec![
                    sym("let"),
                    vec![vec![sym("opt_i"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 8]]]],
                    vec![
                        sym("store"),
                        sym("i32"),
                        vec![sym("i64->ptr"), sym("opt_i")],
                        0,
                        vec![
                            sym("trunc"),
                            sym("i32"),
                            vec![sym("if"), vec![sym("=="), vec![sym("val->i64"), sym("enable_val")], 7], 0, 1]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("rc"),
                                sym("i64"),
                                vec![sym("sys"), sym("setsockopt"), sym("fd"), 17, 104, sym("opt_i"), 4]
                            ]
                        ],
                        vec![sym("call-void"), "rt_acr_tcp_fd_put", sym("th")],
                        vec![sym("ret"), vec![sym("if"), vec![sym("=="), sym("rc"), 0], vec![sym("true")], vec![None]]]
                    ]
                ]
            ]
        ]
    ], vec![sym("routine"), "rt_acr_udp_send_gso", vec![
        vec![sym("fd_val"), sym("val")],
        vec![sym("host_str"), sym("val")],
        vec![sym("port_val"), sym("val")],
        vec![sym("data_str"), sym("val")],
        vec![sym("seg_val"), sym("val")],
        vec![sym("timeout_ms_val"), sym("val")]
    ], sym("->"), vec![sym("val")], vec![sym("call-void"), "rt_w1s_chk_cap", 8], vec![sym("let"), vec![
        vec![sym("fw"), sym("i64"), vec![sym("val->i64"), sym("fd_val")]],
        vec![sym("hw"), sym("i64"), vec![sym("val->i64"), sym("host_str")]],
        vec![sym("pw"), sym("i64"), vec![sym("val->i64"), sym("port_val")]],
        vec![sym("dw"), sym("i64"), vec![sym("val->i64"), sym("data_str")]],
        vec![sym("sw"), sym("i64"), vec![sym("val->i64"), sym("seg_val")]],
        vec![sym("tw"), sym("i64"), vec![sym("val->i64"), sym("timeout_ms_val")]]
    ], vec![
        sym("if"),
        vec![
            sym("or"),
            vec![sym("!="), vec![sym("and"), sym("fw"), 7], 0],
            vec![sym("!="), vec![sym("and"), sym("pw"), 7], 0],
            vec![sym("!="), vec![sym("and"), sym("sw"), 7], 0],
            vec![sym("!="), vec![sym("and"), sym("tw"), 7], 0]
        ],
        vec![
            sym("progn"),
            vec![sym("call-void"), "rt_err_not_num"],
            vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), -1, 3]]]
        ]
    ], vec![
        sym("if"),
        vec![
            sym("or"),
            vec![sym("!="), vec![sym("and"), sym("hw"), 7], 2],
            vec![sym("!="), vec![sym("and"), sym("dw"), 7], 2]
        ],
        vec![
            sym("progn"),
            vec![sym("call-void"), "rt_err_not_str"],
            vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), -1, 3]]]
        ]
    ], vec![sym("let*"), vec![
        vec![sym("ho"), sym("i64"), vec![sym("-"), sym("hw"), 2]],
        vec![sym("hlen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ho")], 8]],
        vec![sym("port"), sym("i64"), vec![sym("sar"), sym("pw"), 3]],
        vec![sym("seg_sz"), sym("i64"), vec![sym("sar"), sym("sw"), 3]],
        vec![sym("tmo_ms"), sym("i64"), vec![sym("sar"), sym("tw"), 3]]
    ], vec![
        sym("if"),
        vec![
            sym("or"),
            vec![sym("<"), sym("port"), 1],
            vec![sym(">"), sym("port"), 65535],
            vec![sym("<"), sym("seg_sz"), 1],
            vec![sym(">"), sym("seg_sz"), 65507]
        ],
        vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), -22, 3]]]
    ], vec![
        sym("let"),
        vec![
            vec![sym("sa_i"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 32]]],
            vec![sym("salen"), sym("i64"), 0]
        ],
        vec![sym("memset"), vec![sym("i64->ptr"), sym("sa_i")], 0, 28],
        vec![
            sym("let"),
            vec![
                vec![
                    sym("ip4"),
                    sym("i64"),
                    vec![sym("call"), "rt_w2p_parse_ipv4", vec![sym("+"), sym("ho"), 16], sym("hlen")]
                ]
            ],
            vec![
                sym("if"),
                vec![sym(">="), sym("ip4"), 0],
                vec![
                    sym("progn"),
                    vec![sym("set!"), sym("salen"), 16],
                    vec![
                        sym("store"),
                        sym("i16"),
                        vec![sym("i64->ptr"), sym("sa_i")],
                        0,
                        vec![sym("trunc"), sym("i16"), 2]
                    ],
                    vec![
                        sym("store"),
                        sym("i8"),
                        vec![sym("i64->ptr"), sym("sa_i")],
                        2,
                        vec![sym("trunc"), sym("i8"), vec![sym("and"), vec![sym("shr"), sym("port"), 8], 255]]
                    ],
                    vec![
                        sym("store"),
                        sym("i8"),
                        vec![sym("i64->ptr"), sym("sa_i")],
                        3,
                        vec![sym("trunc"), sym("i8"), vec![sym("and"), sym("port"), 255]]
                    ],
                    vec![
                        sym("store"),
                        sym("i32"),
                        vec![sym("i64->ptr"), sym("sa_i")],
                        4,
                        vec![sym("trunc"), sym("i32"), sym("ip4")]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("!="),
                        vec![
                            sym("call"),
                            "rt_acr_parse_ipv6",
                            vec![sym("+"), sym("ho"), 16],
                            sym("hlen"),
                            vec![sym("+"), sym("sa_i"), 8]
                        ],
                        0
                    ],
                    vec![
                        sym("progn"),
                        vec![sym("set!"), sym("salen"), 28],
                        vec![
                            sym("store"),
                            sym("i16"),
                            vec![sym("i64->ptr"), sym("sa_i")],
                            0,
                            vec![sym("trunc"), sym("i16"), 10]
                        ],
                        vec![
                            sym("store"),
                            sym("i8"),
                            vec![sym("i64->ptr"), sym("sa_i")],
                            2,
                            vec![sym("trunc"), sym("i8"), vec![sym("and"), vec![sym("shr"), sym("port"), 8], 255]]
                        ],
                        vec![
                            sym("store"),
                            sym("i8"),
                            vec![sym("i64->ptr"), sym("sa_i")],
                            3,
                            vec![sym("trunc"), sym("i8"), vec![sym("and"), sym("port"), 255]]
                        ]
                    ],
                    vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), -22, 3]]]
                ]
            ]
        ],
        vec![
            sym("let*"),
            vec![
                vec![sym("th"), sym("i64"), vec![sym("sar"), sym("fw"), 3]],
                vec![sym("fd"), sym("i64"), vec![sym("call"), "rt_acr_tcp_fd_get", sym("th")]]
            ],
            vec![
                sym("if"),
                vec![sym("<"), sym("fd"), 0],
                vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), -9, 3]]]
            ],
            vec![
                sym("let"),
                vec![
                    vec![sym("mh"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 64]]],
                    vec![sym("iov"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 16]]],
                    vec![sym("cmsg"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 32]]],
                    vec![sym("deadline"), sym("i64"), -1],
                    vec![sym("rc"), sym("i64"), -1]
                ],
                vec![
                    sym("while"),
                    vec![sym("=="), 1, 1],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("doff"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("data_str")], 2]],
                            vec![sym("dlen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("doff")], 8]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("<="), sym("dlen"), 0],
                            vec![sym("progn"), vec![sym("set!"), sym("rc"), 0], vec![sym("break")]]
                        ],
                        vec![sym("memset"), vec![sym("i64->ptr"), sym("mh")], 0, 56],
                        vec![sym("memset"), vec![sym("i64->ptr"), sym("cmsg")], 0, 24],
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![sym("i64->ptr"), sym("iov")],
                            0,
                            vec![sym("+"), sym("doff"), 16]
                        ],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("iov")], 8, sym("dlen")],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("cmsg")], 0, 18],
                        vec![
                            sym("store"),
                            sym("i32"),
                            vec![sym("i64->ptr"), sym("cmsg")],
                            8,
                            vec![sym("trunc"), sym("i32"), 17]
                        ],
                        vec![
                            sym("store"),
                            sym("i32"),
                            vec![sym("i64->ptr"), sym("cmsg")],
                            12,
                            vec![sym("trunc"), sym("i32"), 103]
                        ],
                        vec![
                            sym("store"),
                            sym("i16"),
                            vec![sym("i64->ptr"), sym("cmsg")],
                            16,
                            vec![sym("trunc"), sym("i16"), sym("seg_sz")]
                        ],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("mh")], 0, sym("sa_i")],
                        vec![
                            sym("store"),
                            sym("i32"),
                            vec![sym("i64->ptr"), sym("mh")],
                            8,
                            vec![sym("trunc"), sym("i32"), sym("salen")]
                        ],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("mh")], 16, sym("iov")],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("mh")], 24, 1],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("mh")], 32, sym("cmsg")],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("mh")], 40, 24],
                        vec![sym("set!"), sym("rc"), vec![sym("call"), "rt_acr_sys_sendmsg", sym("fd"), sym("mh"), 16448]]
                    ],
                    vec![sym("if"), vec![sym("=="), sym("rc"), -4], vec![sym("continue")]],
                    vec![sym("if"), vec![sym("!="), sym("rc"), -11], vec![sym("break")]],
                    vec![sym("if"), vec![sym("=="), sym("tmo_ms"), 0], vec![sym("break")]],
                    vec![
                        sym("let"),
                        vec![vec![sym("wdl"), sym("i64"), -1]],
                        vec![
                            sym("if"),
                            vec![sym(">"), sym("tmo_ms"), 0],
                            vec![
                                sym("let-mv"),
                                vec![vec![sym("d2"), sym("i64")], vec![sym("w2"), sym("i64")]],
                                vec![sym("call"), "rt_acr_net_wait_dl", sym("deadline"), sym("tmo_ms")],
                                vec![sym("set!"), sym("deadline"), sym("d2")],
                                vec![sym("set!"), sym("wdl"), sym("w2")]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("and"), vec![sym(">"), sym("tmo_ms"), 0], vec![sym("<"), sym("wdl"), 0]],
                            vec![sym("break")]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("<="),
                                vec![
                                    sym("call"),
                                    "rt_acr_reactor_wait_fd_dl",
                                    sym("fd"),
                                    4,
                                    sym("wdl"),
                                    vec![sym("+"), sym("th"), 1]
                                ],
                                0
                            ],
                            vec![sym("break")]
                        ]
                    ]
                ],
                vec![sym("call-void"), "rt_acr_tcp_fd_put", sym("th")],
                vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("rc"), 3]]]
            ]
        ]
    ]]]]]
}

/// Emit Linux UDP_GRO recvmsg routine and segment-splitting helper sharing the 64 KiB slab cache.
// local
fn xa_acr_reactor_v6_udp_gro_routines() -> Val {
    vec![vec![
        sym("routine"),
        "rt_acr_udp_gro_split",
        vec![
            vec![sym("buf"), sym("i64")],
            vec![sym("n"), sym("i64")],
            vec![sym("gso"), sym("i64")],
            vec![sym("sa"), sym("i64")]
        ],
        sym("->"),
        vec![sym("val")],
        vec![
            sym("let*"),
            vec![
                vec![
                    sym("fam"),
                    sym("i64"),
                    vec![
                        sym("and"),
                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i16"), vec![sym("i64->ptr"), sym("sa")], 0]],
                        65535
                    ]
                ],
                vec![
                    sym("pport"),
                    sym("i64"),
                    vec![
                        sym("or"),
                        vec![
                            sym("shl"),
                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("sa")], 2]],
                            8
                        ],
                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("sa")], 3]]
                    ]
                ],
                vec![
                    sym("peer_ip"),
                    sym("val"),
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("fam"), 2],
                        vec![sym("call"), "rt_acr_fmt_ipv4", vec![sym("+"), sym("sa"), 4]],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("fam"), 10],
                            vec![sym("call"), "rt_acr_fmt_ipv6", vec![sym("+"), sym("sa"), 8]],
                            vec![sym("data"), "acr_d_reactor_empty"]
                        ]
                    ]
                ],
                vec![
                    sym("tail"),
                    sym("val"),
                    vec![
                        sym("call"),
                        "rt_b_cons",
                        sym("peer_ip"),
                        vec![sym("call"), "rt_b_cons", vec![sym("fix-word"), vec![sym("shl"), sym("pport"), 3]], vec![None]]
                    ]
                ],
                vec![
                    sym("seg"),
                    sym("i64"),
                    vec![
                        sym("if"),
                        vec![sym("and"), vec![sym(">"), sym("gso"), 0], vec![sym("<"), sym("gso"), sym("n")]],
                        sym("gso"),
                        sym("n")
                    ]
                ],
                vec![
                    sym("nsegs"),
                    sym("i64"),
                    vec![sym("sdiv"), vec![sym("+"), sym("n"), vec![sym("-"), sym("seg"), 1]], sym("seg")]
                ],
                vec![sym("idx"), sym("i64"), vec![sym("-"), sym("nsegs"), 1]],
                vec![sym("acc"), sym("val"), vec![None]]
            ],
            vec![
                sym("while"),
                vec![sym(">="), sym("idx"), 0],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("off"), sym("i64"), vec![sym("*"), sym("idx"), sym("seg")]],
                        vec![sym("rem"), sym("i64"), vec![sym("-"), sym("n"), sym("off")]],
                        vec![
                            sym("slen"),
                            sym("i64"),
                            vec![sym("if"), vec![sym("<"), sym("rem"), sym("seg")], sym("rem"), sym("seg")]
                        ],
                        vec![
                            sym("payload"),
                            sym("val"),
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("slen"), 0],
                                vec![sym("data"), "acr_d_reactor_empty"],
                                vec![sym("call"), "rt_w1s_str_from_buf", vec![sym("+"), sym("buf"), sym("off")], sym("slen")]
                            ]
                        ],
                        vec![sym("item"), sym("val"), vec![sym("call"), "rt_b_cons", sym("payload"), sym("tail")]]
                    ],
                    vec![sym("set!"), sym("acc"), vec![sym("call"), "rt_b_cons", sym("item"), sym("acc")]]
                ],
                vec![sym("set!"), sym("idx"), vec![sym("-"), sym("idx"), 1]]
            ],
            vec![sym("ret"), sym("acc")]
        ]
    ], vec![sym("routine"), "rt_acr_udp_recv_gro", vec![
        vec![sym("fd_val"), sym("val")],
        vec![sym("max_bytes_val"), sym("val")],
        vec![sym("timeout_ms_val"), sym("val")]
    ], sym("->"), vec![sym("val")], vec![sym("call-void"), "rt_w1s_chk_cap", 8], vec![sym("let"), vec![
        vec![sym("fw"), sym("i64"), vec![sym("val->i64"), sym("fd_val")]],
        vec![sym("mw"), sym("i64"), vec![sym("val->i64"), sym("max_bytes_val")]],
        vec![sym("tw"), sym("i64"), vec![sym("val->i64"), sym("timeout_ms_val")]]
    ], vec![
        sym("if"),
        vec![
            sym("or"),
            vec![sym("!="), vec![sym("and"), sym("fw"), 7], 0],
            vec![sym("!="), vec![sym("and"), sym("mw"), 7], 0],
            vec![sym("!="), vec![sym("and"), sym("tw"), 7], 0]
        ],
        vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), vec![None]]]
    ], vec![sym("let"), vec![
        vec![sym("max_b"), sym("i64"), vec![sym("sar"), sym("mw"), 3]],
        vec![sym("tmo_ms"), sym("i64"), vec![sym("sar"), sym("tw"), 3]]
    ], vec![
        sym("if"),
        vec![sym("or"), vec![sym("<="), sym("max_b"), 0], vec![sym(">"), sym("max_b"), 65535]],
        vec![sym("set!"), sym("max_b"), vec![sym("if"), vec![sym("<="), sym("max_b"), 0], 0, 65535]]
    ], vec![sym("if"), vec![sym("=="), sym("max_b"), 0], vec![sym("ret"), vec![None]]], vec![sym("let*"), vec![
        vec![sym("th"), sym("i64"), vec![sym("sar"), sym("fw"), 3]],
        vec![sym("fd"), sym("i64"), vec![sym("call"), "rt_acr_tcp_fd_get", sym("th")]]
    ], vec![sym("if"), vec![sym("<"), sym("fd"), 0], vec![sym("ret"), vec![None]]], vec![sym("let"), vec![
        vec![sym("slab"), sym("i64"), 0],
        vec![sym("cbase"), sym("i64"), vec![sym("sym-addr"), "acr_udp_batch_cache"]],
        vec![sym("s"), sym("i64"), 0]
    ], vec![
        sym("while"),
        vec![sym("and"), vec![sym("<"), sym("s"), 4], vec![sym("=="), sym("slab"), 0]],
        vec![
            sym("let"),
            vec![
                vec![
                    sym("p"),
                    sym("i64"),
                    vec![
                        sym("xchg"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("+"), sym("cbase"), vec![sym("shl"), sym("s"), 3]]],
                        0,
                        0
                    ]
                ]
            ],
            vec![sym("if"), vec![sym("!="), sym("p"), 0], vec![sym("set!"), sym("slab"), sym("p")]]
        ],
        vec![sym("set!"), sym("s"), vec![sym("+"), sym("s"), 1]]
    ], vec![
        sym("if"),
        vec![sym("=="), sym("slab"), 0],
        vec![sym("set!"), sym("slab"), vec![sym("sys"), sym("mmap"), 0, 69632, 3, 34, -1, 0]]
    ], vec![
        sym("if"),
        vec![sym("or"), vec![sym("<="), sym("slab"), 0], vec![sym("u>"), sym("slab"), -4096]],
        vec![
            sym("progn"),
            vec![sym("call-void"), "rt_acr_tcp_fd_put", sym("th")],
            vec![sym("ret"), vec![None]]
        ]
    ], vec![
        sym("let"),
        vec![
            vec![sym("mh"), sym("i64"), sym("slab")],
            vec![sym("iov"), sym("i64"), vec![sym("+"), sym("slab"), 64]],
            vec![sym("sa"), sym("i64"), vec![sym("+"), sym("slab"), 80]],
            vec![sym("cmsg"), sym("i64"), vec![sym("+"), sym("slab"), 112]],
            vec![sym("buf"), sym("i64"), vec![sym("+"), sym("slab"), 256]],
            vec![sym("alen_i"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 8]]],
            vec![sym("deadline"), sym("i64"), -1],
            vec![sym("rc"), sym("i64"), -1]
        ],
        vec![
            sym("while"),
            vec![sym("=="), 1, 1],
            vec![sym("memset"), vec![sym("i64->ptr"), sym("mh")], 0, 56],
            vec![sym("memset"), vec![sym("i64->ptr"), sym("sa")], 0, 32],
            vec![sym("memset"), vec![sym("i64->ptr"), sym("cmsg")], 0, 128],
            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("iov")], 0, sym("buf")],
            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("iov")], 8, sym("max_b")],
            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("mh")], 0, sym("sa")],
            vec![
                sym("store"),
                sym("i32"),
                vec![sym("i64->ptr"), sym("mh")],
                8,
                vec![sym("trunc"), sym("i32"), 32]
            ],
            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("mh")], 16, sym("iov")],
            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("mh")], 24, 1],
            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("mh")], 32, sym("cmsg")],
            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("mh")], 40, 128],
            vec![sym("set!"), sym("rc"), vec![sym("call"), "rt_acr_sys_recvmsg", sym("fd"), sym("mh"), 64]],
            vec![
                sym("if"),
                vec![sym("=="), sym("rc"), -38],
                vec![
                    sym("progn"),
                    vec![
                        sym("store"),
                        sym("i32"),
                        vec![sym("i64->ptr"), sym("alen_i")],
                        0,
                        vec![sym("trunc"), sym("i32"), 32]
                    ],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("mh")], 40, 0],
                    vec![
                        sym("set!"),
                        sym("rc"),
                        vec![sym("sys"), sym("recvfrom"), sym("fd"), sym("buf"), sym("max_b"), 64, sym("sa"), sym("alen_i")]
                    ]
                ]
            ],
            vec![sym("if"), vec![sym("=="), sym("rc"), -4], vec![sym("continue")]],
            vec![sym("if"), vec![sym("!="), sym("rc"), -11], vec![sym("break")]],
            vec![sym("if"), vec![sym("=="), sym("tmo_ms"), 0], vec![sym("break")]],
            vec![
                sym("let"),
                vec![vec![sym("wdl"), sym("i64"), -1]],
                vec![
                    sym("if"),
                    vec![sym(">"), sym("tmo_ms"), 0],
                    vec![
                        sym("let-mv"),
                        vec![vec![sym("d2"), sym("i64")], vec![sym("w2"), sym("i64")]],
                        vec![sym("call"), "rt_acr_net_wait_dl", sym("deadline"), sym("tmo_ms")],
                        vec![sym("set!"), sym("deadline"), sym("d2")],
                        vec![sym("set!"), sym("wdl"), sym("w2")]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("and"), vec![sym(">"), sym("tmo_ms"), 0], vec![sym("<"), sym("wdl"), 0]],
                    vec![sym("break")]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("<="),
                        vec![
                            sym("call"),
                            "rt_acr_reactor_wait_fd_dl",
                            sym("fd"),
                            1,
                            sym("wdl"),
                            vec![sym("+"), sym("th"), 1]
                        ],
                        0
                    ],
                    vec![sym("break")]
                ]
            ]
        ],
        vec![sym("call-void"), "rt_acr_tcp_fd_put", sym("th")],
        vec![
            sym("let"),
            vec![vec![sym("res"), sym("val"), vec![None]]],
            vec![
                sym("if"),
                vec![sym(">"), sym("rc"), 0],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("clen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("mh")], 40]],
                        vec![
                            sym("mflags"),
                            sym("i64"),
                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("mh")], 48]]
                        ],
                        vec![sym("pos"), sym("i64"), 0],
                        vec![sym("gso"), sym("i64"), 0],
                        vec![sym("eff_rc"), sym("i64"), sym("rc")]
                    ],
                    vec![sym("if"), vec![sym(">"), sym("clen"), 128], vec![sym("set!"), sym("clen"), 128]],
                    vec![
                        sym("while"),
                        vec![sym("<="), vec![sym("+"), sym("pos"), 16], sym("clen")],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("cl"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("cmsg"), sym("pos")]], 0]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("or"),
                                    vec![sym("<"), sym("cl"), 16],
                                    vec![sym(">"), vec![sym("+"), sym("pos"), sym("cl")], sym("clen")]
                                ],
                                vec![sym("break")]
                            ],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("lvl"),
                                        sym("i64"),
                                        vec![
                                            sym("zext"),
                                            sym("i64"),
                                            vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), vec![sym("+"), sym("cmsg"), sym("pos")]], 8]
                                        ]
                                    ],
                                    vec![
                                        sym("typ"),
                                        sym("i64"),
                                        vec![
                                            sym("zext"),
                                            sym("i64"),
                                            vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), vec![sym("+"), sym("cmsg"), sym("pos")]], 12]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("and"),
                                        vec![sym("=="), sym("lvl"), 17],
                                        vec![sym("=="), sym("typ"), 104],
                                        vec![sym(">="), sym("cl"), 18]
                                    ],
                                    vec![
                                        sym("set!"),
                                        sym("gso"),
                                        vec![
                                            sym("and"),
                                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i16"), vec![sym("i64->ptr"), vec![sym("+"), sym("cmsg"), sym("pos")]], 16]],
                                            65535
                                        ]
                                    ]
                                ]
                            ],
                            vec![
                                sym("set!"),
                                sym("pos"),
                                vec![sym("+"), sym("pos"), vec![sym("and"), vec![sym("+"), sym("cl"), 7], -8]]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("and"), sym("mflags"), 32], 0],
                        vec![
                            sym("set!"),
                            sym("eff_rc"),
                            vec![
                                sym("if"),
                                vec![sym(">"), sym("gso"), 0],
                                vec![sym("*"), vec![sym("sdiv"), sym("rc"), sym("gso")], sym("gso")],
                                0
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym(">"), sym("eff_rc"), 0],
                        vec![
                            sym("set!"),
                            sym("res"),
                            vec![sym("call"), "rt_acr_udp_gro_split", sym("buf"), sym("eff_rc"), sym("gso"), sym("sa")]
                        ]
                    ]
                ]
            ],
            vec![
                sym("let"),
                vec![vec![sym("kept"), sym("i64"), 0], vec![sym("k"), sym("i64"), 0]],
                vec![
                    sym("while"),
                    vec![sym("and"), vec![sym("<"), sym("k"), 4], vec![sym("=="), sym("kept"), 0]],
                    vec![
                        sym("let-mv"),
                        vec![vec![sym("_o"), sym("i64")], vec![sym("ok"), sym("b1")]],
                        vec![
                            sym("cas"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("+"), sym("cbase"), vec![sym("shl"), sym("k"), 3]]],
                            0,
                            0,
                            sym("slab")
                        ],
                        vec![sym("if"), sym("ok"), vec![sym("set!"), sym("kept"), 1]]
                    ],
                    vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("kept"), 0],
                    vec![sym("sys-void"), sym("munmap"), sym("slab"), 69632]
                ]
            ],
            vec![sym("ret"), sym("res")]
        ]
    ]]]]]]]
}

/// Return Alien-S v2 routines for IPv6 parsing/formatting, IPv6 TCP, and non-blocking UDP.
pub fn xa_acr_reactor_v6_udp_routines() -> Val {
    xa_acr_reactor_concat(
        vec![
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
}

