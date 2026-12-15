// [Alien pure view (rust) | 5 fns, 0 structs | 0 effectful]

/// Return Alien-S v2 routines for the worker-local hazard-pinned TCP read fast path.
// local
fn xa_acr_reactor_tcp_pinned_routines() -> Val {
    vec![vec![sym("routine"), "rt_acr_tcp_read_pinned", vec![
        vec![sym("th"), sym("i64")],
        vec![sym("max_b"), sym("i64")],
        vec![sym("tmo_ms"), sym("i64")],
        vec![sym("pins"), sym("i64")]
    ], sym("->"), vec![sym("val")], vec![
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
        vec![sym("call-void"), "rt_acr_reactor_ensure"]
    ], vec![sym("let"), vec![
        vec![
            sym("tbl"),
            sym("i64"),
            vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_tcp_fd_tbl"]], 0]
        ],
        vec![
            sym("fdst"),
            sym("i64"),
            vec![
                sym("load-acq"),
                sym("i64"),
                vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_reactor_fdst"]],
                0
            ]
        ],
        vec![sym("deadline"), sym("i64"), -1],
        vec![sym("dlp"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 8]]],
        vec![sym("rel_used"), sym("i64"), 0],
        vec![sym("checked_dtok"), sym("i64"), 0]
    ], vec![sym("if"), vec![sym("=="), sym("tbl"), 0], vec![sym("ret"), vec![None]]], vec![sym("let"), vec![
        vec![
            sym("tslot"),
            sym("i64"),
            vec![sym("+"), sym("tbl"), vec![sym("shl"), vec![sym("and"), sym("th"), 1048575], 6]]
        ],
        vec![sym("want_gen"), sym("i64"), vec![sym("shr"), sym("th"), 20]]
    ], vec![sym("while"), vec![sym("=="), 1, 1], vec![
        sym("if"),
        vec![
            sym("and"),
            vec![sym("!="), sym("checked_dtok"), 0],
            vec![
                sym("=="),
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
            sym("tailcall"),
            "rt_acr_tcp_read_core",
            vec![sym("fix-word"), vec![sym("shl"), sym("th"), 3]],
            vec![sym("fix-word"), vec![sym("shl"), sym("max_b"), 3]],
            vec![sym("fix-word"), vec![sym("shl"), sym("tmo_ms"), 3]],
            0
        ]
    ], vec![sym("let*"), vec![
        vec![
            sym("cw"),
            sym("i64"),
            vec![
                sym("load"),
                sym("i64"),
                vec![sym("i64->ptr"), vec![sym("+"), vec![sym("tc-load"), sym("base")], 122896]],
                0
            ]
        ],
        vec![sym("wid_p"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cw")], 72]],
        vec![sym("ps"), sym("i64"), vec![sym("+"), sym("pins"), vec![sym("shl"), sym("wid_p"), 6]]]
    ], vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("ps")], 0, sym("th")], vec![sym("let"), vec![
        vec![
            sym("st"),
            sym("i64"),
            vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("tslot")], 8]
        ]
    ], vec![
        sym("if"),
        vec![
            sym("or"),
            vec![sym("=="), vec![sym("and"), sym("st"), 2097151], 0],
            vec![sym("!="), vec![sym("and"), sym("st"), 2097152], 0],
            vec![
                sym("!="),
                vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("tslot")], 0],
                sym("want_gen")
            ]
        ],
        vec![
            sym("progn"),
            vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("ps")], 0, 0],
            vec![sym("ret"), vec![None]]
        ]
    ], vec![
        sym("if"),
        vec![
            sym("or"),
            vec![sym("=="), vec![sym("and"), sym("st"), 4194304], 0],
            vec![
                sym("!="),
                vec![sym("and"), vec![sym("shr"), sym("st"), 54], 511],
                vec![sym("+"), sym("wid_p"), 1]
            ]
        ],
        vec![
            sym("progn"),
            vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("ps")], 0, 0],
            vec![
                sym("let"),
                vec![vec![sym("rem_ms"), sym("i64"), sym("tmo_ms")]],
                vec![
                    sym("if"),
                    vec![sym(">"), sym("deadline"), 0],
                    vec![
                        sym("let"),
                        vec![vec![sym("left"), sym("i64"), vec![sym("-"), sym("deadline"), vec![sym("call"), "rt_acr_now_ns"]]]],
                        vec![sym("if"), vec![sym("<="), sym("left"), 0], vec![sym("ret"), vec![None]]],
                        vec![sym("set!"), sym("rem_ms"), vec![sym("sdiv"), vec![sym("+"), sym("left"), 999999], 1000000]]
                    ]
                ],
                vec![
                    sym("tailcall"),
                    "rt_acr_tcp_read_core",
                    vec![sym("fix-word"), vec![sym("shl"), sym("th"), 3]],
                    vec![sym("fix-word"), vec![sym("shl"), sym("max_b"), 3]],
                    vec![sym("fix-word"), vec![sym("shl"), sym("rem_ms"), 3]],
                    0
                ]
            ]
        ]
    ], vec![
        sym("let*"),
        vec![
            vec![sym("fd"), sym("i64"), vec![sym("-"), vec![sym("and"), sym("st"), 2097151], 1]],
            vec![
                sym("epp"),
                sym("i64"),
                vec![
                    sym("if"),
                    vec![sym("and"), vec![sym("!="), sym("fdst"), 0], vec![sym("u<"), sym("fd"), 1048576]],
                    vec![sym("+"), vec![sym("+"), sym("fdst"), 4], vec![sym("shl"), sym("fd"), 6]],
                    0
                ]
            ],
            vec![
                sym("e0"),
                sym("i64"),
                vec![
                    sym("if"),
                    vec![sym("=="), sym("epp"), 0],
                    0,
                    vec![
                        sym("zext"),
                        sym("i64"),
                        vec![sym("load-acq"), sym("i32"), vec![sym("i64->ptr"), sym("epp")], 0]
                    ]
                ]
            ],
            vec![sym("wtok"), sym("i64"), 0]
        ],
        vec![
            sym("if"),
            vec![sym("=="), sym("checked_dtok"), 0],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("dtok"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("tslot")], 16]
                    ]
                ],
                vec![sym("set!"), sym("checked_dtok"), 1],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("dtok"), 0],
                    vec![
                        sym("progn"),
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("tslot")], 16, 0],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("!="), sym("epp"), 0],
                                vec![sym("!="), sym("tmo_ms"), 0],
                                vec![sym("=="), sym("e0"), vec![sym("-"), sym("dtok"), 1]]
                            ],
                            vec![sym("set!"), sym("wtok"), sym("dtok")]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("if"),
            vec![sym("=="), sym("wtok"), 0],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("rb_pages"),
                        sym("i64"),
                        vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_tcp_rbufs"]], 0]
                    ],
                    vec![
                        sym("buf"),
                        sym("i64"),
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("rb_pages"), 0],
                            vec![
                                sym("+"),
                                sym("rb_pages"),
                                vec![sym("shl"), vec![sym("+"), sym("wid_p"), vec![sym("shl"), sym("wid_p"), 1]], 16]
                            ],
                            vec![sym("call"), "rt_acr_tcp_rbuf"]
                        ]
                    ],
                    vec![sym("rc"), sym("i64"), -4]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("buf"), 0],
                    vec![
                        sym("progn"),
                        vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("ps")], 0, 0],
                        vec![sym("ret"), vec![None]]
                    ]
                ],
                vec![
                    sym("while"),
                    vec![sym("=="), sym("rc"), -4],
                    vec![
                        sym("set!"),
                        sym("rc"),
                        vec![sym("sys"), sym("recvfrom"), sym("fd"), sym("buf"), sym("max_b"), 64, 0, 0]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("rc"), -11],
                    vec![
                        sym("progn"),
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym(">"), sym("rc"), 0],
                                vec![sym("<"), sym("rc"), sym("max_b")],
                                vec![sym("!="), sym("epp"), 0],
                                vec![sym("<"), sym("e0"), 2147483648]
                            ],
                            vec![
                                sym("store"),
                                sym("i64"),
                                vec![sym("i64->ptr"), sym("tslot")],
                                16,
                                vec![sym("+"), sym("e0"), 1]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("=="), sym("rc"), 0],
                                vec![
                                    sym("!="),
                                    vec![sym("and"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("tslot")], 8], 2097152],
                                    0
                                ]
                            ],
                            vec![sym("set!"), sym("rc"), -1]
                        ],
                        vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("ps")], 0, 0],
                        vec![
                            sym("if"),
                            vec![sym("<="), sym("rc"), 0],
                            vec![
                                sym("ret"),
                                vec![sym("if"), vec![sym("=="), sym("rc"), 0], vec![sym("data"), "acr_d_reactor_empty"], vec![None]]
                            ]
                        ],
                        vec![sym("ret"), vec![sym("call"), "rt_w1s_str_from_buf", sym("buf"), sym("rc")]]
                    ]
                ]
            ]
        ],
        vec![
            sym("if"),
            vec![sym("=="), sym("tmo_ms"), 0],
            vec![
                sym("progn"),
                vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("ps")], 0, 0],
                vec![sym("ret"), vec![None]]
            ]
        ],
        vec![
            sym("let"),
            vec![vec![sym("wdl"), sym("i64"), -1], vec![sym("relp"), sym("i64"), 0]],
            vec![
                sym("if"),
                vec![sym(">"), sym("tmo_ms"), 0],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("rel_used"), 0],
                    vec![
                        sym("progn"),
                        vec![sym("set!"), sym("rel_used"), 1],
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![sym("i64->ptr"), sym("dlp")],
                            0,
                            vec![
                                sym("*"),
                                vec![sym("if"), vec![sym(">"), sym("tmo_ms"), 86400000], 86400000, sym("tmo_ms")],
                                1000000
                            ]
                        ],
                        vec![sym("set!"), sym("relp"), sym("dlp")]
                    ],
                    vec![
                        sym("let-mv"),
                        vec![vec![sym("d2"), sym("i64")], vec![sym("w2"), sym("i64")]],
                        vec![sym("call"), "rt_acr_net_wait_dl", sym("deadline"), sym("tmo_ms")],
                        vec![sym("set!"), sym("deadline"), sym("d2")],
                        vec![sym("set!"), sym("wdl"), sym("w2")]
                    ]
                ]
            ],
            vec![
                sym("if"),
                vec![
                    sym("and"),
                    vec![sym(">"), sym("tmo_ms"), 0],
                    vec![sym("=="), sym("relp"), 0],
                    vec![sym("<"), sym("wdl"), 0]
                ],
                vec![
                    sym("progn"),
                    vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("ps")], 0, 0],
                    vec![sym("ret"), vec![None]]
                ]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("pdl"),
                        sym("i64"),
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("relp"), 0],
                            vec![sym("-"), 0, sym("relp")],
                            vec![sym("if"), vec![sym("<"), sym("wdl"), 0], 0, sym("wdl")]
                        ]
                    ],
                    vec![
                        sym("wr"),
                        sym("i64"),
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("!="), sym("relp"), 0],
                                vec![sym(">="), sym("tmo_ms"), 50],
                                vec![sym("u<"), sym("fd"), 1048576]
                            ],
                            vec![
                                sym("call"),
                                "rt_acr_reactor_wait_park_fast",
                                sym("fd"),
                                sym("th"),
                                sym("tslot"),
                                sym("relp"),
                                sym("cw"),
                                sym("wtok")
                            ],
                            vec![
                                sym("call"),
                                "rt_acr_reactor_wait_park",
                                sym("fd"),
                                1,
                                sym("pdl"),
                                vec![sym("+"), sym("th"), 1],
                                0,
                                vec![sym("or"), 1, vec![sym("shl"), sym("wtok"), 1]]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("relp"), 0],
                    vec![
                        sym("let"),
                        vec![vec![sym("d"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("dlp")], 0]]],
                        vec![sym("if"), vec![sym(">"), sym("d"), 0], vec![sym("set!"), sym("deadline"), sym("d")]]
                    ]
                ],
                vec![sym("if"), vec![sym("<="), sym("wr"), 0], vec![sym("ret"), vec![None]]]
            ]
        ]
    ]]]]]]]]
}

/// Return Alien-S v2 routines for the worker-local hazard-pinned io_uring pbuf read fast path.
// local
fn xa_acr_reactor_tcp_upb_pinned_routines() -> Val {
    vec![vec![sym("routine"), "rt_acr_upb_read_pinned", vec![vec![sym("th"), sym("i64")], vec![sym("max_b"), sym("i64")], vec![sym("tmo_ms"), sym("i64")], vec![sym("pins"), sym("i64")]], sym("->"), vec![sym("val")], vec![sym("let*"), vec![vec![sym("tbl"), sym("i64"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_tcp_fd_tbl"]], 0]], vec![sym("fdst"), sym("i64"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_reactor_fdst"]], 0]], vec![sym("shs"), sym("i64"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_reactor_wshards"]], 0]], vec![sym("cw"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), vec![sym("tc-load"), sym("base")], 122896]], 0]]], vec![sym("if"), vec![sym("or"), vec![sym("=="), sym("tbl"), 0], vec![sym("=="), sym("fdst"), 0], vec![sym("=="), sym("shs"), 0], vec![sym("=="), sym("cw"), 0]], vec![sym("ret"), vec![sym("fix-word"), 0]]], vec![sym("let*"), vec![vec![sym("wid"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cw")], 72]], vec![sym("want"), sym("i64"), vec![sym("+"), sym("wid"), 1]], vec![sym("tslot"), sym("i64"), vec![sym("+"), sym("tbl"), vec![sym("shl"), vec![sym("and"), sym("th"), 1048575], 6]]], vec![sym("want_gen"), sym("i64"), vec![sym("shr"), sym("th"), 20]], vec![sym("ps"), sym("i64"), vec![sym("+"), sym("pins"), vec![sym("shl"), sym("wid"), 6]]], vec![sym("lbuf"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 4096]]], vec![sym("w"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 208]]]], vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("ps")], 0, sym("th")], vec![sym("let*"), vec![vec![sym("st"), sym("i64"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("tslot")], 8]], vec![sym("fd"), sym("i64"), vec![sym("-"), vec![sym("and"), sym("st"), 2097151], 1]]], vec![sym("if"), vec![sym("or"), vec![sym("<"), sym("fd"), 0], vec![sym("!="), vec![sym("and"), sym("st"), 2097152], 0], vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("tslot")], 0], sym("want_gen")]], vec![sym("progn"), vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("ps")], 0, 0], vec![sym("ret"), vec![None]]]], vec![sym("if"), vec![sym("or"), vec![sym("=="), vec![sym("and"), sym("st"), 4194304], 0], vec![sym("!="), vec![sym("and"), vec![sym("shr"), sym("st"), 54], 511], sym("want")], vec![sym("u>="), sym("fd"), 65536], vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("tslot")], 32], 0], vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("fdst"), vec![sym("shl"), sym("fd"), 6]]], 16], sym("want")]], vec![sym("progn"), vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("ps")], 0, 0], vec![sym("ret"), vec![sym("fix-word"), 0]]]], vec![sym("let"), vec![vec![sym("sb"), sym("i64"), vec![sym("+"), sym("shs"), vec![sym("shl"), sym("wid"), 7]]], vec![sym("sp"), sym("i64"), vec![sym("+"), sym("fdst"), vec![sym("shl"), sym("fd"), 6]]], vec![sym("act"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), vec![sym("tc-load"), sym("base")], 122888]], 0]], vec![sym("wk"), sym("i64"), 0]], vec![sym("if"), vec![sym("=="), sym("act"), 0], vec![sym("progn"), vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("ps")], 0, 0], vec![sym("ret"), vec![sym("fix-word"), 0]]]], vec![sym("if"), vec![sym("!="), vec![sym("xchg"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 0, 1], 0], vec![sym("call-void"), "rt_spin_lock", sym("sb")]], vec![sym("let"), vec![vec![sym("r"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 48]]], vec![sym("if"), vec![sym("or"), vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("sp")], 16], sym("want")], vec![sym("=="), sym("r"), 0], vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 216], 0], vec![sym("<="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 376], 0], vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4064], 0]], vec![sym("progn"), vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 0, 0], vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("ps")], 0, 0], vec![sym("ret"), vec![sym("fix-word"), 0]]]], vec![sym("let"), vec![vec![sym("e"), sym("i64"), vec![sym("call"), "rt_acr_upb_ent", sym("r"), sym("fd")]]], vec![sym("if"), vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("e")], 0], 0], vec![sym("progn"), vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 0, 0], vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("ps")], 0, 0], vec![sym("ret"), vec![sym("fix-word"), 0]]]], vec![sym("if"), vec![sym("or"), vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 192], 2], vec![sym("!="), vec![sym("and"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("tslot")], 8], 2097152], 0], vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("tslot")], 0], sym("want_gen")]], vec![sym("progn"), vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 0, 0], vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("ps")], 0, 0], vec![sym("ret"), vec![None]]]], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("tslot")], 16, 0], vec![sym("if"), vec![sym("and"), vec![sym("=="), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("e")], 8], vec![sym("trunc"), sym("i32"), 0]], vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("e")], 24], 0]], vec![sym("let"), vec![vec![sym("q_empty"), sym("i64"), vec![sym("if"), vec![sym("and"), vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("cw")], 8], 0], vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("cw")], 80], 0]], 1, 0]], vec![sym("pend"), sym("i64"), vec![sym("call"), "rt_acr_uring_pending", sym("r")]]], vec![sym("if"), vec![sym("!="), sym("pend"), 0], vec![sym("call-void"), "rt_acr_uring_submit_wait", sym("r"), sym("pend"), 0], vec![sym("if"), vec![sym("and"), vec![sym("!="), sym("q_empty"), 0], vec![sym("=="), vec![sym("call"), "rt_acr_uring_cq_ready", sym("r")], 0], vec![sym("!="), vec![sym("call"), "rt_acr_uring_needs_enter", sym("r")], 0]], vec![sym("call-void"), "rt_acr_uring_wait", sym("r"), 0]]], vec![sym("if"), vec![sym("and"), vec![sym("!="), vec![sym("call"), "rt_acr_uring_cq_ready", sym("r")], 0], vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 216], 0], vec![sym("or"), vec![sym("!="), sym("q_empty"), 0], vec![sym(">="), vec![sym("and"), vec![sym("-"), vec![sym("zext"), sym("i64"), vec![sym("load-acq"), sym("i32"), vec![sym("i64->ptr"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 104]], 0]], vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 96]], 0]]], 4294967295], 16]]], vec![sym("set!"), sym("wk"), vec![sym("call"), "rt_acr_uring_harvest_locked", sym("sb"), sym("r"), 0]]]]], vec![sym("let"), vec![vec![sym("got"), sym("i64"), vec![sym("call"), "rt_acr_upb_take_locked", sym("r"), sym("e"), sym("lbuf"), sym("max_b")]]], vec![sym("if"), vec![sym(">"), sym("got"), 0], vec![sym("progn"), vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 0, 0], vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("ps")], 0, 0], vec![sym("if"), vec![sym("!="), sym("wk"), 0], vec![sym("call"), "rt_acr_wake_batch_on_worker", sym("cw"), sym("wk"), 0]], vec![sym("ret"), vec![sym("call"), "rt_w1s_str_from_buf", sym("lbuf"), sym("got")]]]]], vec![sym("let"), vec![vec![sym("end"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("e")], 24]]], vec![sym("if"), vec![sym("!="), sym("end"), 0], vec![sym("let"), vec![vec![sym("cl"), sym("i64"), vec![sym("and"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("tslot")], 8], 2097152]]], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("e")], 24, 0], vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 0, 0], vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("ps")], 0, 0], vec![sym("if"), vec![sym("!="), sym("wk"), 0], vec![sym("call"), "rt_acr_wake_batch_on_worker", sym("cw"), sym("wk"), 0]], vec![sym("ret"), vec![sym("if"), vec![sym("and"), vec![sym("=="), sym("end"), 1], vec![sym("=="), sym("cl"), 0]], vec![sym("data"), "acr_d_reactor_empty"], vec![None]]]]]], vec![sym("if"), vec![sym("or"), vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("e")], 0], 0], vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 216], 0]], vec![sym("progn"), vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 0, 0], vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("ps")], 0, 0], vec![sym("if"), vec![sym("!="), sym("wk"), 0], vec![sym("call"), "rt_acr_wake_batch_on_worker", sym("cw"), sym("wk"), 0]], vec![sym("ret"), vec![sym("fix-word"), 0]]]], vec![sym("let"), vec![vec![sym("wp"), sym("ptr"), vec![sym("i64->ptr"), sym("w")]], vec![sym("rel"), sym("i64"), vec![sym("if"), vec![sym(">"), sym("tmo_ms"), 0], vec![sym("*"), vec![sym("if"), vec![sym(">"), sym("tmo_ms"), 86400000], 86400000, sym("tmo_ms")], 1000000], 0]], vec![sym("old_hd"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 24]], vec![sym("fh"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sp")], 8]]], vec![sym("store"), sym("i64"), sym("wp"), 0, sym("old_hd")], vec![sym("store"), sym("i64"), sym("wp"), 8, 0], vec![sym("store"), sym("i64"), sym("wp"), 16, sym("fd")], vec![sym("store"), sym("i64"), sym("wp"), 24, 1], vec![sym("store"), sym("i64"), sym("wp"), 32, 0], vec![sym("store"), sym("i64"), sym("wp"), 40, sym("act")], vec![sym("store"), sym("i64"), sym("wp"), 48, 0], vec![sym("store"), sym("i64"), sym("wp"), 56, 0], vec![sym("store"), sym("i64"), sym("wp"), 64, vec![sym("+"), sym("th"), 1]], vec![sym("store"), sym("i64"), sym("wp"), 72, 0], vec![sym("store"), sym("i64"), sym("wp"), 80, 0], vec![sym("store"), sym("i64"), sym("wp"), 88, 0], vec![sym("store"), sym("i64"), sym("wp"), 104, 0], vec![sym("store"), sym("i64"), sym("wp"), 112, 4], vec![sym("store"), sym("i64"), sym("wp"), 120, sym("fh")], vec![sym("store"), sym("i64"), sym("wp"), 128, 0], vec![sym("store"), sym("i64"), sym("wp"), 144, sym("rel")], vec![sym("store"), sym("i64"), sym("wp"), 152, 27], vec![sym("store"), sym("i64"), sym("wp"), 160, 0], vec![sym("store"), sym("i64"), sym("wp"), 168, 0], vec![sym("store"), sym("i64"), sym("wp"), 176, 0], vec![sym("store"), sym("i64"), sym("wp"), 184, sym("lbuf")], vec![sym("store"), sym("i64"), sym("wp"), 192, sym("max_b")], vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 216, 0], vec![sym("if"), vec![sym("!="), sym("old_hd"), 0], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("old_hd")], 8, sym("w")]], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 24, sym("w")], vec![sym("if"), vec![sym("!="), sym("fh"), 0], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("fh")], 128, sym("w")]], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("sp")], 8, sym("w")], vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 32, vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 32], 1]], vec![sym("if"), vec![sym("!="), sym("rel"), 0], vec![sym("let"), vec![vec![sym("sbf"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 80]]], vec![sym("if"), vec![sym("=="), vec![sym("and"), sym("sbf"), 2], 0], vec![sym("let"), vec![vec![sym("stc"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cw")], 48]]], vec![sym("if"), vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("stc"), 127512]], 0], 0], vec![sym("let"), vec![vec![sym("ln"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("stc"), 126464]], 0]]], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("stc"), 127512]], 0, vec![sym("if"), vec![sym(">"), sym("ln"), 0], sym("ln"), 1]]]], vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 80, vec![sym("or"), sym("sbf"), 2]]]]]], vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 0, 0], vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("ps")], 0, 0], vec![sym("if"), vec![sym("!="), sym("wk"), 0], vec![sym("call"), "rt_acr_wake_batch_on_worker", sym("cw"), sym("wk"), 0]], xa_acr_links_io_fast_handoff_form(63), vec![sym("while"), vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 56], 0], vec![sym("call-void"), "rt_acr_park_wait_io", sym("act")]], vec![sym("let"), vec![vec![sym("rc"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 48]]], vec![sym("if"), vec![sym(">"), sym("rc"), 0], vec![sym("ret"), vec![sym("call"), "rt_w1s_str_from_buf", sym("lbuf"), sym("rc")]]], vec![sym("if"), vec![sym("or"), vec![sym("=="), sym("rc"), -1000], vec![sym("=="), sym("rc"), -105]], vec![sym("ret"), vec![sym("fix-word"), 0]]], vec![sym("if"), vec![sym("=="), sym("rc"), -2000], vec![sym("let"), vec![vec![sym("st2"), sym("i64"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("tslot")], 8]]], vec![sym("if"), vec![sym("and"), vec![sym("!="), vec![sym("and"), sym("st2"), 2097151], 0], vec![sym("=="), vec![sym("and"), sym("st2"), 2097152], 0], vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("tslot")], 0], sym("want_gen")]], vec![sym("ret"), vec![sym("data"), "acr_d_reactor_empty"]]]]], vec![sym("ret"), vec![None]]]]]]]]]]]]
}

/// Return Alien-S v2 routines for owned-handle TCP reads: the worker scratch-region lookup, the stack-buffer entry for
/// threads with no ACR worker, and the shared receive loop.
// local
fn xa_acr_reactor_tcp_read_core_routines() -> Val {
    vec![vec![
        sym("routine"),
        "rt_acr_tcp_rbuf",
        None,
        sym("->"),
        vec![sym("i64")],
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("let*"),
            vec![
                vec![sym("slot"), sym("i64"), vec![sym("sym-addr"), "acr_tcp_rbufs"]],
                vec![
                    sym("pages"),
                    sym("i64"),
                    vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("slot")], 0]
                ],
                vec![
                    sym("cw"),
                    sym("i64"),
                    vec![
                        sym("load"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("+"), vec![sym("tc-load"), sym("base")], 122896]],
                        0
                    ]
                ],
                vec![
                    sym("warr"),
                    sym("i64"),
                    vec![
                        sym("load-acq"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_workers_ptr"]],
                        0
                    ]
                ]
            ],
            vec![
                sym("if"),
                vec![
                    sym("or"),
                    vec![sym("=="), sym("cw"), 0],
                    vec![sym("u<"), sym("cw"), sym("warr")],
                    vec![sym("u>="), vec![sym("-"), sym("cw"), sym("warr")], 49152]
                ],
                vec![sym("ret"), 0]
            ],
            vec![
                sym("if"),
                vec![sym("=="), sym("pages"), 0],
                vec![
                    sym("let"),
                    vec![vec![sym("m"), sym("i64"), vec![sym("sys"), sym("mmap"), 0, 50200576, 3, 16418, -1, 0]]],
                    vec![
                        sym("if"),
                        vec![sym("or"), vec![sym("<="), sym("m"), 0], vec![sym("u>"), sym("m"), -4096]],
                        vec![sym("ret"), 0]
                    ],
                    vec![
                        sym("impl"),
                        vec![sym("linux-kernel"), vec![sym("call"), "rt_acr_madvise", sym("m"), 50200576, 15]],
                        vec![sym("portable"), vec![sym("progn")]]
                    ],
                    vec![
                        sym("let-mv"),
                        vec![vec![sym("seen"), sym("i64")], vec![sym("ok"), sym("b1")]],
                        vec![sym("cas"), sym("i64"), vec![sym("i64->ptr"), sym("slot")], 0, 0, sym("m")],
                        vec![
                            sym("if"),
                            sym("ok"),
                            vec![sym("set!"), sym("pages"), sym("m")],
                            vec![
                                sym("progn"),
                                vec![sym("sys-void"), sym("munmap"), sym("m"), 50200576],
                                vec![sym("set!"), sym("pages"), sym("seen")]
                            ]
                        ]
                    ]
                ]
            ],
            vec![
                sym("ret"),
                vec![
                    sym("+"),
                    sym("pages"),
                    vec![sym("shl"), vec![sym("shr"), vec![sym("-"), sym("cw"), sym("warr")], 6], 16]
                ]
            ]
        ]
    ], vec![
        sym("routine"),
        "rt_acr_tcp_read_stk",
        vec![
            vec![sym("fd_val"), sym("val")],
            vec![sym("max_bytes_val"), sym("val")],
            vec![sym("timeout_ms_val"), sym("val")]
        ],
        sym("->"),
        vec![sym("val")],
        vec![
            sym("let"),
            vec![vec![sym("sbuf"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 4096]]]],
            vec![
                sym("ret"),
                vec![
                    sym("call"),
                    "rt_acr_tcp_read_core",
                    sym("fd_val"),
                    sym("max_bytes_val"),
                    sym("timeout_ms_val"),
                    sym("sbuf")
                ]
            ]
        ]
    ], vec![sym("routine"), "rt_acr_tcp_read_core", vec![
        vec![sym("fd_val"), sym("val")],
        vec![sym("max_bytes_val"), sym("val")],
        vec![sym("timeout_ms_val"), sym("val")],
        vec![sym("sbuf"), sym("i64")]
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
        vec![sym("tmo_ms"), sym("i64"), vec![sym("sar"), sym("tw"), 3]],
        vec![sym("th"), sym("i64"), vec![sym("sar"), sym("fw"), 3]]
    ], vec![
        sym("if"),
        vec![sym("or"), vec![sym("<"), sym("max_b"), 0], vec![sym(">"), sym("max_b"), 16777216]],
        vec![sym("ret"), vec![None]]
    ], vec![
        sym("if"),
        vec![
            sym("and"),
            vec![sym("=="), sym("sbuf"), 0],
            vec![sym(">"), sym("max_b"), 0],
            vec![sym("<="), sym("max_b"), 65536],
            vec![sym(">="), sym("th"), 1048576],
            vec![sym("u<"), sym("th"), 1152921504606846976]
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
                ],
                vec![
                    sym("cw_p"),
                    sym("i64"),
                    vec![
                        sym("load"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("+"), vec![sym("tc-load"), sym("base")], 122896]],
                        0
                    ]
                ],
                vec![
                    sym("upb_on"),
                    sym("i64"),
                    vec![
                        sym("load-acq"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_uring_pbuf_on"]],
                        0
                    ]
                ]
            ],
            vec![
                sym("if"),
                vec![
                    sym("and"),
                    vec![sym("!="), sym("pins"), 0],
                    vec![sym("!="), sym("tbl_p"), 0],
                    vec![sym("!="), sym("cw_p"), 0]
                ],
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
                                vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cw_p")], 72], 1]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("upb_on"), 0],
                            vec![sym("tailcall"), "rt_acr_tcp_read_pinned", sym("th"), sym("max_b"), sym("tmo_ms"), sym("pins")],
                            vec![
                                sym("if"),
                                vec![
                                    sym("and"),
                                    vec![sym("<="), sym("max_b"), 4096],
                                    vec![sym("or"), vec![sym("<"), sym("tmo_ms"), 0], vec![sym(">="), sym("tmo_ms"), 50]]
                                ],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("ur"),
                                            sym("val"),
                                            vec![sym("call"), "rt_acr_upb_read_pinned", sym("th"), sym("max_b"), sym("tmo_ms"), sym("pins")]
                                        ]
                                    ],
                                    vec![sym("if"), vec![sym("!="), vec![sym("val->i64"), sym("ur")], 0], vec![sym("ret"), sym("ur")]]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ], vec![sym("let"), vec![vec![sym("fd"), sym("i64"), vec![sym("call"), "rt_acr_tcp_fd_get", sym("th")]]], vec![sym("if"), vec![sym("<"), sym("fd"), 0], vec![sym("ret"), vec![None]]], vec![
        sym("if"),
        vec![sym("=="), sym("max_b"), 0],
        vec![
            sym("progn"),
            vec![sym("call-void"), "rt_acr_tcp_fd_put", sym("th")],
            vec![sym("ret"), vec![sym("data"), "acr_d_reactor_empty"]]
        ]
    ], vec![
        sym("let"),
        vec![
            vec![
                sym("u"),
                sym("val"),
                vec![sym("call"), "rt_acr_upb_read", sym("th"), sym("fd"), sym("max_b"), sym("tmo_ms")]
            ]
        ],
        vec![sym("if"), vec![sym("!="), vec![sym("val->i64"), sym("u")], 0], vec![sym("ret"), sym("u")]]
    ], vec![
        sym("let*"),
        vec![
            vec![sym("buf"), sym("i64"), 0],
            vec![sym("mcap"), sym("i64"), 0],
            vec![sym("deadline"), sym("i64"), -1],
            vec![sym("rc"), sym("i64"), -1],
            vec![
                sym("tslot"),
                sym("i64"),
                vec![
                    sym("+"),
                    vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_tcp_fd_tbl"]], 0],
                    vec![sym("shl"), vec![sym("and"), sym("th"), 1048575], 6]
                ]
            ],
            vec![sym("epp"), sym("i64"), vec![sym("call"), "rt_acr_reactor_fdep_ptr", sym("fd")]],
            vec![
                sym("dtok"),
                sym("i64"),
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("tslot")], 24], 1],
                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("tslot")], 16],
                    0
                ]
            ],
            vec![
                sym("wtok"),
                sym("i64"),
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym("!="), sym("dtok"), 0],
                        vec![sym("!="), sym("epp"), 0],
                        vec![sym("!="), sym("tmo_ms"), 0]
                    ],
                    sym("dtok"),
                    0
                ]
            ],
            vec![sym("dlp"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 8]]],
            vec![sym("rel_used"), sym("i64"), 0]
        ],
        vec![
            sym("if"),
            vec![sym("!="), sym("dtok"), 0],
            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("tslot")], 16, 0]
        ],
        vec![
            sym("if"),
            vec![sym("<="), sym("max_b"), vec![sym("if"), vec![sym("=="), sym("sbuf"), 0], 65536, 4096]],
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
            sym("while"),
            vec![sym("=="), 1, 1],
            vec![
                sym("if"),
                vec![
                    sym("and"),
                    vec![sym("=="), sym("sbuf"), 0],
                    vec![sym("=="), sym("mcap"), 0],
                    vec![sym("=="), sym("wtok"), 0]
                ],
                vec![
                    sym("progn"),
                    vec![sym("set!"), sym("buf"), vec![sym("call"), "rt_acr_tcp_rbuf"]],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("buf"), 0],
                        vec![
                            sym("progn"),
                            vec![sym("call-void"), "rt_acr_tcp_fd_put", sym("th")],
                            vec![sym("ret"), vec![None]]
                        ]
                    ]
                ]
            ],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("e0"),
                        sym("i64"),
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("epp"), 0],
                            0,
                            vec![
                                sym("zext"),
                                sym("i64"),
                                vec![sym("load-acq"), sym("i32"), vec![sym("i64->ptr"), sym("epp")], 0]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym("!="), sym("wtok"), 0],
                        vec![sym("!="), sym("e0"), vec![sym("-"), sym("wtok"), 1]]
                    ],
                    vec![
                        sym("progn"),
                        vec![sym("set!"), sym("wtok"), 0],
                        vec![
                            sym("if"),
                            vec![sym("and"), vec![sym("=="), sym("sbuf"), 0], vec![sym("=="), sym("mcap"), 0]],
                            vec![
                                sym("progn"),
                                vec![sym("set!"), sym("buf"), vec![sym("call"), "rt_acr_tcp_rbuf"]],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("buf"), 0],
                                    vec![
                                        sym("progn"),
                                        vec![sym("call-void"), "rt_acr_tcp_fd_put", sym("th")],
                                        vec![sym("ret"), vec![None]]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("set!"),
                    sym("rc"),
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("wtok"), 0],
                        -11,
                        vec![sym("sys"), sym("recvfrom"), sym("fd"), sym("buf"), sym("max_b"), 64, 0, 0]
                    ]
                ],
                vec![sym("if"), vec![sym("=="), sym("rc"), -4], vec![sym("continue")]],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("rc"), -11],
                    vec![
                        sym("progn"),
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym(">"), sym("rc"), 0],
                                vec![sym("<"), sym("rc"), sym("max_b")],
                                vec![sym("!="), sym("epp"), 0],
                                vec![sym("<"), sym("e0"), 2147483648],
                                vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("tslot")], 24], 1]
                            ],
                            vec![
                                sym("store"),
                                sym("i64"),
                                vec![sym("i64->ptr"), sym("tslot")],
                                16,
                                vec![sym("+"), sym("e0"), 1]
                            ]
                        ],
                        vec![sym("break")]
                    ]
                ]
            ],
            vec![sym("if"), vec![sym("=="), sym("tmo_ms"), 0], vec![sym("break")]],
            vec![
                sym("let"),
                vec![
                    vec![sym("wdl"), sym("i64"), -1],
                    vec![sym("tk"), sym("i64"), sym("wtok")],
                    vec![sym("relp"), sym("i64"), 0]
                ],
                vec![sym("set!"), sym("wtok"), 0],
                vec![
                    sym("if"),
                    vec![sym(">"), sym("tmo_ms"), 0],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("rel_used"), 0],
                        vec![
                            sym("progn"),
                            vec![sym("set!"), sym("rel_used"), 1],
                            vec![
                                sym("store"),
                                sym("i64"),
                                vec![sym("i64->ptr"), sym("dlp")],
                                0,
                                vec![
                                    sym("*"),
                                    vec![sym("if"), vec![sym(">"), sym("tmo_ms"), 86400000], 86400000, sym("tmo_ms")],
                                    1000000
                                ]
                            ],
                            vec![sym("set!"), sym("relp"), sym("dlp")]
                        ],
                        vec![
                            sym("let-mv"),
                            vec![vec![sym("d2"), sym("i64")], vec![sym("w2"), sym("i64")]],
                            vec![sym("call"), "rt_acr_net_wait_dl", sym("deadline"), sym("tmo_ms")],
                            vec![sym("set!"), sym("deadline"), sym("d2")],
                            vec![sym("set!"), sym("wdl"), sym("w2")]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym(">"), sym("tmo_ms"), 0],
                        vec![sym("=="), sym("relp"), 0],
                        vec![sym("<"), sym("wdl"), 0]
                    ],
                    vec![sym("break")]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("wr"),
                            sym("i64"),
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("relp"), 0],
                                vec![
                                    sym("call"),
                                    "rt_acr_reactor_wait_fd_rel",
                                    sym("fd"),
                                    1,
                                    sym("relp"),
                                    vec![sym("+"), sym("th"), 1],
                                    sym("tk")
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("tk"), 0],
                                    vec![
                                        sym("call"),
                                        "rt_acr_reactor_wait_fd_dl",
                                        sym("fd"),
                                        1,
                                        sym("wdl"),
                                        vec![sym("+"), sym("th"), 1]
                                    ],
                                    vec![
                                        sym("call"),
                                        "rt_acr_reactor_wait_fd_tok",
                                        sym("fd"),
                                        1,
                                        sym("wdl"),
                                        vec![sym("+"), sym("th"), 1],
                                        sym("tk")
                                    ]
                                ]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("relp"), 0],
                        vec![
                            sym("let"),
                            vec![vec![sym("d"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("dlp")], 0]]],
                            vec![sym("if"), vec![sym(">"), sym("d"), 0], vec![sym("set!"), sym("deadline"), sym("d")]]
                        ]
                    ],
                    vec![sym("if"), vec![sym("<="), sym("wr"), 0], vec![sym("break")]]
                ]
            ]
        ],
        vec![
            sym("if"),
            vec![
                sym("and"),
                vec![sym("=="), sym("rc"), 0],
                vec![
                    sym("!="),
                    vec![sym("and"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("tslot")], 8], 2097152],
                    0
                ]
            ],
            vec![sym("set!"), sym("rc"), -1]
        ],
        vec![sym("call-void"), "rt_acr_tcp_fd_put", sym("th")],
        vec![
            sym("if"),
            vec![sym("<="), sym("rc"), 0],
            vec![
                sym("progn"),
                vec![
                    sym("if"),
                    vec![sym(">"), sym("mcap"), 0],
                    vec![sym("sys-void"), sym("munmap"), sym("buf"), sym("mcap")]
                ],
                vec![
                    sym("ret"),
                    vec![sym("if"), vec![sym("=="), sym("rc"), 0], vec![sym("data"), "acr_d_reactor_empty"], vec![None]]
                ]
            ]
        ],
        vec![
            sym("let"),
            vec![vec![sym("out"), sym("val"), vec![sym("call"), "rt_w1s_str_from_buf", sym("buf"), sym("rc")]]],
            vec![
                sym("if"),
                vec![sym(">"), sym("mcap"), 0],
                vec![sym("sys-void"), sym("munmap"), sym("buf"), sym("mcap")]
            ],
            vec![sym("ret"), sym("out")]
        ]
    ]]]]]]
}

/// Assemble the worker scratch-region, pinned fast-path, stack-buffer, and general TCP read routines.
pub fn xa_acr_reactor_tcp_read_routines() -> Val {
    xa_acr_reactor_concat(
        vec![
            xa_acr_reactor_tcp_pinned_routines(),
            xa_acr_reactor_tcp_upb_pinned_routines(),
            xa_acr_reactor_tcp_read_core_routines()
        ]
    )
}

/// Return Alien-S v2 routines for the owned-handle TCP peer address query.
pub fn xa_acr_reactor_tcp_peer_routines() -> Val {
    vec![vec![
        sym("routine"),
        "rt_acr_tcp_peer_format",
        vec![
            vec![sym("ip"), sym("val")],
            vec![sym("family"), sym("i64")],
            vec![sym("port"), sym("i64")],
            vec![sym("mapped"), sym("i64")]
        ],
        sym("->"),
        vec![sym("val")],
        vec![
            sym("let*"),
            vec![
                vec![sym("buf"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 64]]],
                vec![sym("p"), sym("ptr"), vec![sym("i64->ptr"), sym("buf")]],
                vec![sym("raw"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("ip")], 2]],
                vec![sym("n"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("raw")], 8]],
                vec![sym("pos"), sym("i64"), 64],
                vec![sym("rem"), sym("i64"), sym("port")]
            ],
            vec![
                sym("while"),
                vec![sym("=="), 1, 1],
                vec![sym("set!"), sym("pos"), vec![sym("-"), sym("pos"), 1]],
                vec![
                    sym("store"),
                    sym("i8"),
                    sym("p"),
                    sym("pos"),
                    vec![sym("trunc"), sym("i8"), vec![sym("+"), 48, vec![sym("urem"), sym("rem"), 10]]]
                ],
                vec![sym("set!"), sym("rem"), vec![sym("udiv"), sym("rem"), 10]],
                vec![sym("if"), vec![sym("=="), sym("rem"), 0], vec![sym("break")]]
            ],
            vec![sym("set!"), sym("pos"), vec![sym("-"), sym("pos"), 1]],
            vec![sym("store"), sym("i8"), sym("p"), sym("pos"), vec![sym("trunc"), sym("i8"), 58]],
            vec![
                sym("if"),
                vec![sym("=="), sym("family"), 10],
                vec![
                    sym("progn"),
                    vec![sym("set!"), sym("pos"), vec![sym("-"), sym("pos"), 1]],
                    vec![sym("store"), sym("i8"), sym("p"), sym("pos"), vec![sym("trunc"), sym("i8"), 93]]
                ]
            ],
            vec![sym("set!"), sym("pos"), vec![sym("-"), sym("pos"), sym("n")]],
            vec![
                sym("memcpy"),
                vec![sym("i64->ptr"), vec![sym("+"), sym("buf"), sym("pos")]],
                vec![sym("i64->ptr"), vec![sym("+"), sym("raw"), 16]],
                sym("n")
            ],
            vec![
                sym("if"),
                vec![sym("!="), sym("mapped"), 0],
                vec![
                    sym("progn"),
                    vec![sym("set!"), sym("pos"), vec![sym("-"), sym("pos"), 7]],
                    vec![
                        sym("memcpy"),
                        vec![sym("i64->ptr"), vec![sym("+"), sym("buf"), sym("pos")]],
                        vec![sym("i64->ptr"), vec![sym("val->i64"), vec![sym("data"), "acr_d_tcp_peer_mapped"]]],
                        7
                    ]
                ]
            ],
            vec![
                sym("if"),
                vec![sym("=="), sym("family"), 10],
                vec![
                    sym("progn"),
                    vec![sym("set!"), sym("pos"), vec![sym("-"), sym("pos"), 1]],
                    vec![sym("store"), sym("i8"), sym("p"), sym("pos"), vec![sym("trunc"), sym("i8"), 91]]
                ]
            ],
            vec![
                sym("ret"),
                vec![
                    sym("call"),
                    "rt_w1s_str_from_buf",
                    vec![sym("+"), sym("buf"), sym("pos")],
                    vec![sym("-"), 64, sym("pos")]
                ]
            ]
        ]
    ], vec![
        sym("routine"),
        "rt_acr_tcp_peer_addr",
        vec![vec![sym("fd_val"), sym("val")]],
        sym("->"),
        vec![sym("val")],
        vec![sym("call-void"), "rt_w1s_chk_cap", 8],
        vec![
            sym("let"),
            vec![vec![sym("fw"), sym("i64"), vec![sym("val->i64"), sym("fd_val")]]],
            vec![sym("if"), vec![sym("!="), vec![sym("and"), sym("fw"), 7], 0], vec![sym("ret"), vec![None]]],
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
                            sym("tbl"),
                            sym("i64"),
                            vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_tcp_fd_tbl"]], 0]
                        ],
                        vec![
                            sym("ep"),
                            sym("i64"),
                            vec![sym("+"), sym("tbl"), vec![sym("shl"), vec![sym("and"), sym("th"), 1048575], 6]]
                        ],
                        vec![
                            sym("kind"),
                            sym("i64"),
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("tbl"), 0],
                                -1,
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ep")], 24]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("kind"), 1],
                        vec![
                            sym("progn"),
                            vec![sym("call-void"), "rt_acr_tcp_fd_put", sym("th")],
                            vec![sym("ret"), vec![None]]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("sa_i"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 32]]],
                            vec![sym("alen_i"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 8]]],
                            vec![sym("rc"), sym("i64"), -1]
                        ],
                        vec![sym("memset"), vec![sym("i64->ptr"), sym("sa_i")], 0, 32],
                        vec![
                            sym("store"),
                            sym("i32"),
                            vec![sym("i64->ptr"), sym("alen_i")],
                            0,
                            vec![sym("trunc"), sym("i32"), 32]
                        ],
                        vec![
                            sym("impl"),
                            vec![
                                sym("windows"),
                                vec![
                                    sym("set!"),
                                    sym("rc"),
                                    vec![sym("call"), "rt_pal_getpeername", sym("fd"), sym("sa_i"), sym("alen_i")]
                                ]
                            ],
                            vec![
                                sym("apple"),
                                vec![
                                    sym("set!"),
                                    sym("rc"),
                                    vec![sym("call"), "rt_acr_sys_getpeername", sym("fd"), sym("sa_i"), sym("alen_i")]
                                ]
                            ],
                            vec![
                                sym("portable"),
                                vec![
                                    sym("set!"),
                                    sym("rc"),
                                    vec![sym("call"), "rt_acr_sys_getpeername", sym("fd"), sym("sa_i"), sym("alen_i")]
                                ]
                            ]
                        ],
                        vec![sym("call-void"), "rt_acr_tcp_fd_put", sym("th")],
                        vec![sym("if"), vec![sym("<"), sym("rc"), 0], vec![sym("ret"), vec![None]]],
                        vec![
                            sym("let*"),
                            vec![
                                vec![
                                    sym("alen"),
                                    sym("i64"),
                                    vec![
                                        sym("zext"),
                                        sym("i64"),
                                        vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("alen_i")], 0]
                                    ]
                                ],
                                vec![
                                    sym("fam"),
                                    sym("i64"),
                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i16"), vec![sym("i64->ptr"), sym("sa_i")], 0]]
                                ],
                                vec![
                                    sym("port"),
                                    sym("i64"),
                                    vec![
                                        sym("or"),
                                        vec![
                                            sym("shl"),
                                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("sa_i")], 2]],
                                            8
                                        ],
                                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("sa_i")], 3]]
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("and"), vec![sym("=="), sym("fam"), 2], vec![sym(">="), sym("alen"), 16]],
                                vec![
                                    sym("tailcall"),
                                    "rt_acr_tcp_peer_format",
                                    vec![sym("call"), "rt_acr_fmt_ipv4", vec![sym("+"), sym("sa_i"), 4]],
                                    sym("fam"),
                                    sym("port"),
                                    0
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("and"), vec![sym("=="), sym("fam"), 10], vec![sym(">="), sym("alen"), 28]],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("addr"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("sa_i"), 8]]]],
                                    vec![
                                        sym("if"),
                                        vec![
                                            sym("and"),
                                            vec![sym("=="), vec![sym("load"), sym("i64"), sym("addr"), 0], 0],
                                            vec![sym("=="), vec![sym("load"), sym("i16"), sym("addr"), 8], vec![sym("trunc"), sym("i16"), 0]],
                                            vec![
                                                sym("=="),
                                                vec![sym("load"), sym("i16"), sym("addr"), 10],
                                                vec![sym("trunc"), sym("i16"), 65535]
                                            ]
                                        ],
                                        vec![
                                            sym("tailcall"),
                                            "rt_acr_tcp_peer_format",
                                            vec![sym("call"), "rt_acr_fmt_ipv4", vec![sym("+"), sym("sa_i"), 20]],
                                            sym("fam"),
                                            sym("port"),
                                            1
                                        ],
                                        vec![
                                            sym("tailcall"),
                                            "rt_acr_tcp_peer_format",
                                            vec![sym("call"), "rt_acr_fmt_ipv6", vec![sym("+"), sym("sa_i"), 8]],
                                            sym("fam"),
                                            sym("port"),
                                            0
                                        ]
                                    ]
                                ]
                            ],
                            vec![sym("ret"), vec![None]]
                        ]
                    ]
                ]
            ]
        ]
    ]]
}

