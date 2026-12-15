# [Alien pure view (python) | 5 fns, 0 structs | 0 effectful]
# Alien semantics helpers used below
class _AlSym:  # an Alien symbol: interned by name, so == / is / case compare symbols by name (never equal to a string)
    __slots__ = ("name",)
    def __init__(self, name): self.name = name
    def __repr__(self): return self.name
_al_syms = {}
def sym(s): return _al_syms.setdefault(s, _AlSym(s))

# Return Alien-S v2 routines for the worker-local hazard-pinned TCP read fast path.
# local
def xa_acr_reactor_tcp_pinned_routines():
    return [[sym("routine"), "rt_acr_tcp_read_pinned", [
        [sym("th"), sym("i64")],
        [sym("max_b"), sym("i64")],
        [sym("tmo_ms"), sym("i64")],
        [sym("pins"), sym("i64")]
    ], sym("->"), [sym("val")], [
        sym("if"),
        [
            sym("=="),
            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_inited"]], 0],
            0
        ],
        [sym("call-void"), "rt_acr_reactor_ensure"]
    ], [sym("let"), [
        [
            sym("tbl"),
            sym("i64"),
            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tcp_fd_tbl"]], 0]
        ],
        [
            sym("fdst"),
            sym("i64"),
            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_fdst"]], 0]
        ],
        [sym("deadline"), sym("i64"), -1],
        [sym("dlp"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8]]],
        [sym("rel_used"), sym("i64"), 0],
        [sym("checked_dtok"), sym("i64"), 0]
    ], [sym("if"), [sym("=="), sym("tbl"), 0], [sym("ret"), [None]]], [sym("let"), [
        [
            sym("tslot"),
            sym("i64"),
            [sym("+"), sym("tbl"), [sym("shl"), [sym("and"), sym("th"), 1048575], 6]]
        ],
        [sym("want_gen"), sym("i64"), [sym("shr"), sym("th"), 20]]
    ], [sym("while"), [sym("=="), 1, 1], [
        sym("if"),
        [
            sym("and"),
            [sym("!="), sym("checked_dtok"), 0],
            [
                sym("=="),
                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tcp_fd_pins"]], 0],
                0
            ]
        ],
        [
            sym("tailcall"),
            "rt_acr_tcp_read_core",
            [sym("fix-word"), [sym("shl"), sym("th"), 3]],
            [sym("fix-word"), [sym("shl"), sym("max_b"), 3]],
            [sym("fix-word"), [sym("shl"), sym("tmo_ms"), 3]],
            0
        ]
    ], [sym("let*"), [
        [
            sym("cw"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 122896]], 0]
        ],
        [sym("wid_p"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cw")], 72]],
        [sym("ps"), sym("i64"), [sym("+"), sym("pins"), [sym("shl"), sym("wid_p"), 6]]]
    ], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("ps")], 0, sym("th")], [sym("let"), [[sym("st"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("tslot")], 8]]], [
        sym("if"),
        [
            sym("or"),
            [sym("=="), [sym("and"), sym("st"), 2097151], 0],
            [sym("!="), [sym("and"), sym("st"), 2097152], 0],
            [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("tslot")], 0], sym("want_gen")]
        ],
        [
            sym("progn"),
            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("ps")], 0, 0],
            [sym("ret"), [None]]
        ]
    ], [
        sym("if"),
        [
            sym("or"),
            [sym("=="), [sym("and"), sym("st"), 4194304], 0],
            [sym("!="), [sym("and"), [sym("shr"), sym("st"), 54], 511], [sym("+"), sym("wid_p"), 1]]
        ],
        [
            sym("progn"),
            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("ps")], 0, 0],
            [
                sym("let"),
                [[sym("rem_ms"), sym("i64"), sym("tmo_ms")]],
                [
                    sym("if"),
                    [sym(">"), sym("deadline"), 0],
                    [
                        sym("let"),
                        [[sym("left"), sym("i64"), [sym("-"), sym("deadline"), [sym("call"), "rt_acr_now_ns"]]]],
                        [sym("if"), [sym("<="), sym("left"), 0], [sym("ret"), [None]]],
                        [sym("set!"), sym("rem_ms"), [sym("sdiv"), [sym("+"), sym("left"), 999999], 1000000]]
                    ]
                ],
                [
                    sym("tailcall"),
                    "rt_acr_tcp_read_core",
                    [sym("fix-word"), [sym("shl"), sym("th"), 3]],
                    [sym("fix-word"), [sym("shl"), sym("max_b"), 3]],
                    [sym("fix-word"), [sym("shl"), sym("rem_ms"), 3]],
                    0
                ]
            ]
        ]
    ], [
        sym("let*"),
        [
            [sym("fd"), sym("i64"), [sym("-"), [sym("and"), sym("st"), 2097151], 1]],
            [
                sym("epp"),
                sym("i64"),
                [
                    sym("if"),
                    [sym("and"), [sym("!="), sym("fdst"), 0], [sym("u<"), sym("fd"), 1048576]],
                    [sym("+"), [sym("+"), sym("fdst"), 4], [sym("shl"), sym("fd"), 6]],
                    0
                ]
            ],
            [
                sym("e0"),
                sym("i64"),
                [
                    sym("if"),
                    [sym("=="), sym("epp"), 0],
                    0,
                    [sym("zext"), sym("i64"), [sym("load-acq"), sym("i32"), [sym("i64->ptr"), sym("epp")], 0]]
                ]
            ],
            [sym("wtok"), sym("i64"), 0]
        ],
        [
            sym("if"),
            [sym("=="), sym("checked_dtok"), 0],
            [
                sym("let"),
                [[sym("dtok"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tslot")], 16]]],
                [sym("set!"), sym("checked_dtok"), 1],
                [
                    sym("if"),
                    [sym("!="), sym("dtok"), 0],
                    [
                        sym("progn"),
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tslot")], 16, 0],
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym("!="), sym("epp"), 0],
                                [sym("!="), sym("tmo_ms"), 0],
                                [sym("=="), sym("e0"), [sym("-"), sym("dtok"), 1]]
                            ],
                            [sym("set!"), sym("wtok"), sym("dtok")]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("if"),
            [sym("=="), sym("wtok"), 0],
            [
                sym("let*"),
                [
                    [
                        sym("rb_pages"),
                        sym("i64"),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tcp_rbufs"]], 0]
                    ],
                    [
                        sym("buf"),
                        sym("i64"),
                        [
                            sym("if"),
                            [sym("!="), sym("rb_pages"), 0],
                            [
                                sym("+"),
                                sym("rb_pages"),
                                [sym("shl"), [sym("+"), sym("wid_p"), [sym("shl"), sym("wid_p"), 1]], 16]
                            ],
                            [sym("call"), "rt_acr_tcp_rbuf"]
                        ]
                    ],
                    [sym("rc"), sym("i64"), -4]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("buf"), 0],
                    [
                        sym("progn"),
                        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("ps")], 0, 0],
                        [sym("ret"), [None]]
                    ]
                ],
                [
                    sym("while"),
                    [sym("=="), sym("rc"), -4],
                    [
                        sym("set!"),
                        sym("rc"),
                        [sym("sys"), sym("recvfrom"), sym("fd"), sym("buf"), sym("max_b"), 64, 0, 0]
                    ]
                ],
                [
                    sym("if"),
                    [sym("!="), sym("rc"), -11],
                    [
                        sym("progn"),
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym(">"), sym("rc"), 0],
                                [sym("<"), sym("rc"), sym("max_b")],
                                [sym("!="), sym("epp"), 0],
                                [sym("<"), sym("e0"), 2147483648]
                            ],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tslot")], 16, [sym("+"), sym("e0"), 1]]
                        ],
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym("=="), sym("rc"), 0],
                                [
                                    sym("!="),
                                    [sym("and"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("tslot")], 8], 2097152],
                                    0
                                ]
                            ],
                            [sym("set!"), sym("rc"), -1]
                        ],
                        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("ps")], 0, 0],
                        [
                            sym("if"),
                            [sym("<="), sym("rc"), 0],
                            [sym("ret"), [sym("if"), [sym("=="), sym("rc"), 0], [sym("data"), "acr_d_reactor_empty"], [None]]]
                        ],
                        [sym("ret"), [sym("call"), "rt_w1s_str_from_buf", sym("buf"), sym("rc")]]
                    ]
                ]
            ]
        ],
        [
            sym("if"),
            [sym("=="), sym("tmo_ms"), 0],
            [
                sym("progn"),
                [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("ps")], 0, 0],
                [sym("ret"), [None]]
            ]
        ],
        [
            sym("let"),
            [[sym("wdl"), sym("i64"), -1], [sym("relp"), sym("i64"), 0]],
            [
                sym("if"),
                [sym(">"), sym("tmo_ms"), 0],
                [
                    sym("if"),
                    [sym("=="), sym("rel_used"), 0],
                    [
                        sym("progn"),
                        [sym("set!"), sym("rel_used"), 1],
                        [
                            sym("store"),
                            sym("i64"),
                            [sym("i64->ptr"), sym("dlp")],
                            0,
                            [sym("*"), [sym("if"), [sym(">"), sym("tmo_ms"), 86400000], 86400000, sym("tmo_ms")], 1000000]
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
                [sym("and"), [sym(">"), sym("tmo_ms"), 0], [sym("=="), sym("relp"), 0], [sym("<"), sym("wdl"), 0]],
                [
                    sym("progn"),
                    [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("ps")], 0, 0],
                    [sym("ret"), [None]]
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
                            [sym("!="), sym("relp"), 0],
                            [sym("-"), 0, sym("relp")],
                            [sym("if"), [sym("<"), sym("wdl"), 0], 0, sym("wdl")]
                        ]
                    ],
                    [
                        sym("wr"),
                        sym("i64"),
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym("!="), sym("relp"), 0],
                                [sym(">="), sym("tmo_ms"), 50],
                                [sym("u<"), sym("fd"), 1048576]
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
                                1,
                                sym("pdl"),
                                [sym("+"), sym("th"), 1],
                                0,
                                [sym("or"), 1, [sym("shl"), sym("wtok"), 1]]
                            ]
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [sym("!="), sym("relp"), 0],
                    [
                        sym("let"),
                        [[sym("d"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dlp")], 0]]],
                        [sym("if"), [sym(">"), sym("d"), 0], [sym("set!"), sym("deadline"), sym("d")]]
                    ]
                ],
                [sym("if"), [sym("<="), sym("wr"), 0], [sym("ret"), [None]]]
            ]
        ]
    ]]]]]]]]

# Return Alien-S v2 routines for the worker-local hazard-pinned io_uring pbuf read fast path.
# local
def xa_acr_reactor_tcp_upb_pinned_routines():
    return [[sym("routine"), "rt_acr_upb_read_pinned", [[sym("th"), sym("i64")], [sym("max_b"), sym("i64")], [sym("tmo_ms"), sym("i64")], [sym("pins"), sym("i64")]], sym("->"), [sym("val")], [sym("let*"), [[sym("tbl"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tcp_fd_tbl"]], 0]], [sym("fdst"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_fdst"]], 0]], [sym("shs"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_wshards"]], 0]], [sym("cw"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 122896]], 0]]], [sym("if"), [sym("or"), [sym("=="), sym("tbl"), 0], [sym("=="), sym("fdst"), 0], [sym("=="), sym("shs"), 0], [sym("=="), sym("cw"), 0]], [sym("ret"), [sym("fix-word"), 0]]], [sym("let*"), [[sym("wid"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cw")], 72]], [sym("want"), sym("i64"), [sym("+"), sym("wid"), 1]], [sym("tslot"), sym("i64"), [sym("+"), sym("tbl"), [sym("shl"), [sym("and"), sym("th"), 1048575], 6]]], [sym("want_gen"), sym("i64"), [sym("shr"), sym("th"), 20]], [sym("ps"), sym("i64"), [sym("+"), sym("pins"), [sym("shl"), sym("wid"), 6]]], [sym("lbuf"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 4096]]], [sym("w"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 208]]]], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("ps")], 0, sym("th")], [sym("let*"), [[sym("st"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("tslot")], 8]], [sym("fd"), sym("i64"), [sym("-"), [sym("and"), sym("st"), 2097151], 1]]], [sym("if"), [sym("or"), [sym("<"), sym("fd"), 0], [sym("!="), [sym("and"), sym("st"), 2097152], 0], [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("tslot")], 0], sym("want_gen")]], [sym("progn"), [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("ps")], 0, 0], [sym("ret"), [None]]]], [sym("if"), [sym("or"), [sym("=="), [sym("and"), sym("st"), 4194304], 0], [sym("!="), [sym("and"), [sym("shr"), sym("st"), 54], 511], sym("want")], [sym("u>="), sym("fd"), 65536], [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("tslot")], 32], 0], [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("fdst"), [sym("shl"), sym("fd"), 6]]], 16], sym("want")]], [sym("progn"), [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("ps")], 0, 0], [sym("ret"), [sym("fix-word"), 0]]]], [sym("let"), [[sym("sb"), sym("i64"), [sym("+"), sym("shs"), [sym("shl"), sym("wid"), 7]]], [sym("sp"), sym("i64"), [sym("+"), sym("fdst"), [sym("shl"), sym("fd"), 6]]], [sym("act"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 122888]], 0]], [sym("wk"), sym("i64"), 0]], [sym("if"), [sym("=="), sym("act"), 0], [sym("progn"), [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("ps")], 0, 0], [sym("ret"), [sym("fix-word"), 0]]]], [sym("if"), [sym("!="), [sym("xchg"), sym("i64"), [sym("i64->ptr"), sym("sb")], 0, 1], 0], [sym("call-void"), "rt_spin_lock", sym("sb")]], [sym("let"), [[sym("r"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 48]]], [sym("if"), [sym("or"), [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("sp")], 16], sym("want")], [sym("=="), sym("r"), 0], [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("r")], 216], 0], [sym("<="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 376], 0], [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 4064], 0]], [sym("progn"), [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("sb")], 0, 0], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("ps")], 0, 0], [sym("ret"), [sym("fix-word"), 0]]]], [sym("let"), [[sym("e"), sym("i64"), [sym("call"), "rt_acr_upb_ent", sym("r"), sym("fd")]]], [sym("if"), [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("e")], 0], 0], [sym("progn"), [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("sb")], 0, 0], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("ps")], 0, 0], [sym("ret"), [sym("fix-word"), 0]]]], [sym("if"), [sym("or"), [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("act")], 192], 2], [sym("!="), [sym("and"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("tslot")], 8], 2097152], 0], [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("tslot")], 0], sym("want_gen")]], [sym("progn"), [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("sb")], 0, 0], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("ps")], 0, 0], [sym("ret"), [None]]]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tslot")], 16, 0], [sym("if"), [sym("and"), [sym("=="), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("e")], 8], [sym("trunc"), sym("i32"), 0]], [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("e")], 24], 0]], [sym("let"), [[sym("q_empty"), sym("i64"), [sym("if"), [sym("and"), [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("cw")], 8], 0], [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("cw")], 80], 0]], 1, 0]], [sym("pend"), sym("i64"), [sym("call"), "rt_acr_uring_pending", sym("r")]]], [sym("if"), [sym("!="), sym("pend"), 0], [sym("call-void"), "rt_acr_uring_submit_wait", sym("r"), sym("pend"), 0], [sym("if"), [sym("and"), [sym("!="), sym("q_empty"), 0], [sym("=="), [sym("call"), "rt_acr_uring_cq_ready", sym("r")], 0], [sym("!="), [sym("call"), "rt_acr_uring_needs_enter", sym("r")], 0]], [sym("call-void"), "rt_acr_uring_wait", sym("r"), 0]]], [sym("if"), [sym("and"), [sym("!="), [sym("call"), "rt_acr_uring_cq_ready", sym("r")], 0], [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("r")], 216], 0], [sym("or"), [sym("!="), sym("q_empty"), 0], [sym(">="), [sym("and"), [sym("-"), [sym("zext"), sym("i64"), [sym("load-acq"), sym("i32"), [sym("i64->ptr"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 104]], 0]], [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 96]], 0]]], 4294967295], 16]]], [sym("set!"), sym("wk"), [sym("call"), "rt_acr_uring_harvest_locked", sym("sb"), sym("r"), 0]]]]], [sym("let"), [[sym("got"), sym("i64"), [sym("call"), "rt_acr_upb_take_locked", sym("r"), sym("e"), sym("lbuf"), sym("max_b")]]], [sym("if"), [sym(">"), sym("got"), 0], [sym("progn"), [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("sb")], 0, 0], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("ps")], 0, 0], [sym("if"), [sym("!="), sym("wk"), 0], [sym("call"), "rt_acr_wake_batch_on_worker", sym("cw"), sym("wk"), 0]], [sym("ret"), [sym("call"), "rt_w1s_str_from_buf", sym("lbuf"), sym("got")]]]]], [sym("let"), [[sym("end"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("e")], 24]]], [sym("if"), [sym("!="), sym("end"), 0], [sym("let"), [[sym("cl"), sym("i64"), [sym("and"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("tslot")], 8], 2097152]]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("e")], 24, 0], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("sb")], 0, 0], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("ps")], 0, 0], [sym("if"), [sym("!="), sym("wk"), 0], [sym("call"), "rt_acr_wake_batch_on_worker", sym("cw"), sym("wk"), 0]], [sym("ret"), [sym("if"), [sym("and"), [sym("=="), sym("end"), 1], [sym("=="), sym("cl"), 0]], [sym("data"), "acr_d_reactor_empty"], [None]]]]]], [sym("if"), [sym("or"), [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("e")], 0], 0], [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("r")], 216], 0]], [sym("progn"), [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("sb")], 0, 0], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("ps")], 0, 0], [sym("if"), [sym("!="), sym("wk"), 0], [sym("call"), "rt_acr_wake_batch_on_worker", sym("cw"), sym("wk"), 0]], [sym("ret"), [sym("fix-word"), 0]]]], [sym("let"), [[sym("wp"), sym("ptr"), [sym("i64->ptr"), sym("w")]], [sym("rel"), sym("i64"), [sym("if"), [sym(">"), sym("tmo_ms"), 0], [sym("*"), [sym("if"), [sym(">"), sym("tmo_ms"), 86400000], 86400000, sym("tmo_ms")], 1000000], 0]], [sym("old_hd"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 24]], [sym("fh"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sp")], 8]]], [sym("store"), sym("i64"), sym("wp"), 0, sym("old_hd")], [sym("store"), sym("i64"), sym("wp"), 8, 0], [sym("store"), sym("i64"), sym("wp"), 16, sym("fd")], [sym("store"), sym("i64"), sym("wp"), 24, 1], [sym("store"), sym("i64"), sym("wp"), 32, 0], [sym("store"), sym("i64"), sym("wp"), 40, sym("act")], [sym("store"), sym("i64"), sym("wp"), 48, 0], [sym("store"), sym("i64"), sym("wp"), 56, 0], [sym("store"), sym("i64"), sym("wp"), 64, [sym("+"), sym("th"), 1]], [sym("store"), sym("i64"), sym("wp"), 72, 0], [sym("store"), sym("i64"), sym("wp"), 80, 0], [sym("store"), sym("i64"), sym("wp"), 88, 0], [sym("store"), sym("i64"), sym("wp"), 104, 0], [sym("store"), sym("i64"), sym("wp"), 112, 4], [sym("store"), sym("i64"), sym("wp"), 120, sym("fh")], [sym("store"), sym("i64"), sym("wp"), 128, 0], [sym("store"), sym("i64"), sym("wp"), 144, sym("rel")], [sym("store"), sym("i64"), sym("wp"), 152, 27], [sym("store"), sym("i64"), sym("wp"), 160, 0], [sym("store"), sym("i64"), sym("wp"), 168, 0], [sym("store"), sym("i64"), sym("wp"), 176, 0], [sym("store"), sym("i64"), sym("wp"), 184, sym("lbuf")], [sym("store"), sym("i64"), sym("wp"), 192, sym("max_b")], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("act")], 216, 0], [sym("if"), [sym("!="), sym("old_hd"), 0], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("old_hd")], 8, sym("w")]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sb")], 24, sym("w")], [sym("if"), [sym("!="), sym("fh"), 0], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("fh")], 128, sym("w")]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sp")], 8, sym("w")], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("sb")], 32, [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 32], 1]], [sym("if"), [sym("!="), sym("rel"), 0], [sym("let"), [[sym("sbf"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 80]]], [sym("if"), [sym("=="), [sym("and"), sym("sbf"), 2], 0], [sym("let"), [[sym("stc"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cw")], 48]]], [sym("if"), [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc"), 127512]], 0], 0], [sym("let"), [[sym("ln"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc"), 126464]], 0]]], [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc"), 127512]], 0, [sym("if"), [sym(">"), sym("ln"), 0], sym("ln"), 1]]]], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("sb")], 80, [sym("or"), sym("sbf"), 2]]]]]], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("sb")], 0, 0], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("ps")], 0, 0], [sym("if"), [sym("!="), sym("wk"), 0], [sym("call"), "rt_acr_wake_batch_on_worker", sym("cw"), sym("wk"), 0]], xa_acr_links_io_fast_handoff_form(63), [sym("while"), [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("w")], 56], 0], [sym("call-void"), "rt_acr_park_wait_io", sym("act")]], [sym("let"), [[sym("rc"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 48]]], [sym("if"), [sym(">"), sym("rc"), 0], [sym("ret"), [sym("call"), "rt_w1s_str_from_buf", sym("lbuf"), sym("rc")]]], [sym("if"), [sym("or"), [sym("=="), sym("rc"), -1000], [sym("=="), sym("rc"), -105]], [sym("ret"), [sym("fix-word"), 0]]], [sym("if"), [sym("=="), sym("rc"), -2000], [sym("let"), [[sym("st2"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("tslot")], 8]]], [sym("if"), [sym("and"), [sym("!="), [sym("and"), sym("st2"), 2097151], 0], [sym("=="), [sym("and"), sym("st2"), 2097152], 0], [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("tslot")], 0], sym("want_gen")]], [sym("ret"), [sym("data"), "acr_d_reactor_empty"]]]]], [sym("ret"), [None]]]]]]]]]]]]

# Return Alien-S v2 routines for owned-handle TCP reads: the worker scratch-region lookup, the stack-buffer entry for
# threads with no ACR worker, and the shared receive loop.
# local
def xa_acr_reactor_tcp_read_core_routines():
    return [[
        sym("routine"),
        "rt_acr_tcp_rbuf",
        None,
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard")],
        [
            sym("let*"),
            [
                [sym("slot"), sym("i64"), [sym("sym-addr"), "acr_tcp_rbufs"]],
                [sym("pages"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("slot")], 0]],
                [
                    sym("cw"),
                    sym("i64"),
                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 122896]], 0]
                ],
                [
                    sym("warr"),
                    sym("i64"),
                    [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_workers_ptr"]], 0]
                ]
            ],
            [
                sym("if"),
                [
                    sym("or"),
                    [sym("=="), sym("cw"), 0],
                    [sym("u<"), sym("cw"), sym("warr")],
                    [sym("u>="), [sym("-"), sym("cw"), sym("warr")], 49152]
                ],
                [sym("ret"), 0]
            ],
            [
                sym("if"),
                [sym("=="), sym("pages"), 0],
                [
                    sym("let"),
                    [[sym("m"), sym("i64"), [sym("sys"), sym("mmap"), 0, 50200576, 3, 16418, -1, 0]]],
                    [sym("if"), [sym("or"), [sym("<="), sym("m"), 0], [sym("u>"), sym("m"), -4096]], [sym("ret"), 0]],
                    [
                        sym("impl"),
                        [sym("linux-kernel"), [sym("call"), "rt_acr_madvise", sym("m"), 50200576, 15]],
                        [sym("portable"), [sym("progn")]]
                    ],
                    [
                        sym("let-mv"),
                        [[sym("seen"), sym("i64")], [sym("ok"), sym("b1")]],
                        [sym("cas"), sym("i64"), [sym("i64->ptr"), sym("slot")], 0, 0, sym("m")],
                        [
                            sym("if"),
                            sym("ok"),
                            [sym("set!"), sym("pages"), sym("m")],
                            [
                                sym("progn"),
                                [sym("sys-void"), sym("munmap"), sym("m"), 50200576],
                                [sym("set!"), sym("pages"), sym("seen")]
                            ]
                        ]
                    ]
                ]
            ],
            [
                sym("ret"),
                [sym("+"), sym("pages"), [sym("shl"), [sym("shr"), [sym("-"), sym("cw"), sym("warr")], 6], 16]]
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
            [[sym("sbuf"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 4096]]]],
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
        [sym("tmo_ms"), sym("i64"), [sym("sar"), sym("tw"), 3]],
        [sym("th"), sym("i64"), [sym("sar"), sym("fw"), 3]]
    ], [
        sym("if"),
        [sym("or"), [sym("<"), sym("max_b"), 0], [sym(">"), sym("max_b"), 16777216]],
        [sym("ret"), [None]]
    ], [
        sym("if"),
        [
            sym("and"),
            [sym("=="), sym("sbuf"), 0],
            [sym(">"), sym("max_b"), 0],
            [sym("<="), sym("max_b"), 65536],
            [sym(">="), sym("th"), 1048576],
            [sym("u<"), sym("th"), 1152921504606846976]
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
                ],
                [
                    sym("cw_p"),
                    sym("i64"),
                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 122896]], 0]
                ],
                [
                    sym("upb_on"),
                    sym("i64"),
                    [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_uring_pbuf_on"]], 0]
                ]
            ],
            [
                sym("if"),
                [sym("and"), [sym("!="), sym("pins"), 0], [sym("!="), sym("tbl_p"), 0], [sym("!="), sym("cw_p"), 0]],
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
                                [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cw_p")], 72], 1]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("upb_on"), 0],
                            [sym("tailcall"), "rt_acr_tcp_read_pinned", sym("th"), sym("max_b"), sym("tmo_ms"), sym("pins")],
                            [
                                sym("if"),
                                [
                                    sym("and"),
                                    [sym("<="), sym("max_b"), 4096],
                                    [sym("or"), [sym("<"), sym("tmo_ms"), 0], [sym(">="), sym("tmo_ms"), 50]]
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
                                    [sym("if"), [sym("!="), [sym("val->i64"), sym("ur")], 0], [sym("ret"), sym("ur")]]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ], [sym("let"), [[sym("fd"), sym("i64"), [sym("call"), "rt_acr_tcp_fd_get", sym("th")]]], [sym("if"), [sym("<"), sym("fd"), 0], [sym("ret"), [None]]], [
        sym("if"),
        [sym("=="), sym("max_b"), 0],
        [
            sym("progn"),
            [sym("call-void"), "rt_acr_tcp_fd_put", sym("th")],
            [sym("ret"), [sym("data"), "acr_d_reactor_empty"]]
        ]
    ], [
        sym("let"),
        [
            [
                sym("u"),
                sym("val"),
                [sym("call"), "rt_acr_upb_read", sym("th"), sym("fd"), sym("max_b"), sym("tmo_ms")]
            ]
        ],
        [sym("if"), [sym("!="), [sym("val->i64"), sym("u")], 0], [sym("ret"), sym("u")]]
    ], [
        sym("let*"),
        [
            [sym("buf"), sym("i64"), 0],
            [sym("mcap"), sym("i64"), 0],
            [sym("deadline"), sym("i64"), -1],
            [sym("rc"), sym("i64"), -1],
            [
                sym("tslot"),
                sym("i64"),
                [
                    sym("+"),
                    [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tcp_fd_tbl"]], 0],
                    [sym("shl"), [sym("and"), sym("th"), 1048575], 6]
                ]
            ],
            [sym("epp"), sym("i64"), [sym("call"), "rt_acr_reactor_fdep_ptr", sym("fd")]],
            [
                sym("dtok"),
                sym("i64"),
                [
                    sym("if"),
                    [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tslot")], 24], 1],
                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tslot")], 16],
                    0
                ]
            ],
            [
                sym("wtok"),
                sym("i64"),
                [
                    sym("if"),
                    [sym("and"), [sym("!="), sym("dtok"), 0], [sym("!="), sym("epp"), 0], [sym("!="), sym("tmo_ms"), 0]],
                    sym("dtok"),
                    0
                ]
            ],
            [sym("dlp"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8]]],
            [sym("rel_used"), sym("i64"), 0]
        ],
        [
            sym("if"),
            [sym("!="), sym("dtok"), 0],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tslot")], 16, 0]
        ],
        [
            sym("if"),
            [sym("<="), sym("max_b"), [sym("if"), [sym("=="), sym("sbuf"), 0], 65536, 4096]],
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
            sym("while"),
            [sym("=="), 1, 1],
            [
                sym("if"),
                [sym("and"), [sym("=="), sym("sbuf"), 0], [sym("=="), sym("mcap"), 0], [sym("=="), sym("wtok"), 0]],
                [
                    sym("progn"),
                    [sym("set!"), sym("buf"), [sym("call"), "rt_acr_tcp_rbuf"]],
                    [
                        sym("if"),
                        [sym("=="), sym("buf"), 0],
                        [sym("progn"), [sym("call-void"), "rt_acr_tcp_fd_put", sym("th")], [sym("ret"), [None]]]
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
                            [sym("=="), sym("epp"), 0],
                            0,
                            [sym("zext"), sym("i64"), [sym("load-acq"), sym("i32"), [sym("i64->ptr"), sym("epp")], 0]]
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [sym("and"), [sym("!="), sym("wtok"), 0], [sym("!="), sym("e0"), [sym("-"), sym("wtok"), 1]]],
                    [
                        sym("progn"),
                        [sym("set!"), sym("wtok"), 0],
                        [
                            sym("if"),
                            [sym("and"), [sym("=="), sym("sbuf"), 0], [sym("=="), sym("mcap"), 0]],
                            [
                                sym("progn"),
                                [sym("set!"), sym("buf"), [sym("call"), "rt_acr_tcp_rbuf"]],
                                [
                                    sym("if"),
                                    [sym("=="), sym("buf"), 0],
                                    [sym("progn"), [sym("call-void"), "rt_acr_tcp_fd_put", sym("th")], [sym("ret"), [None]]]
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
                        [sym("!="), sym("wtok"), 0],
                        -11,
                        [sym("sys"), sym("recvfrom"), sym("fd"), sym("buf"), sym("max_b"), 64, 0, 0]
                    ]
                ],
                [sym("if"), [sym("=="), sym("rc"), -4], [sym("continue")]],
                [
                    sym("if"),
                    [sym("!="), sym("rc"), -11],
                    [
                        sym("progn"),
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym(">"), sym("rc"), 0],
                                [sym("<"), sym("rc"), sym("max_b")],
                                [sym("!="), sym("epp"), 0],
                                [sym("<"), sym("e0"), 2147483648],
                                [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tslot")], 24], 1]
                            ],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tslot")], 16, [sym("+"), sym("e0"), 1]]
                        ],
                        [sym("break")]
                    ]
                ]
            ],
            [sym("if"), [sym("=="), sym("tmo_ms"), 0], [sym("break")]],
            [
                sym("let"),
                [[sym("wdl"), sym("i64"), -1], [sym("tk"), sym("i64"), sym("wtok")], [sym("relp"), sym("i64"), 0]],
                [sym("set!"), sym("wtok"), 0],
                [
                    sym("if"),
                    [sym(">"), sym("tmo_ms"), 0],
                    [
                        sym("if"),
                        [sym("=="), sym("rel_used"), 0],
                        [
                            sym("progn"),
                            [sym("set!"), sym("rel_used"), 1],
                            [
                                sym("store"),
                                sym("i64"),
                                [sym("i64->ptr"), sym("dlp")],
                                0,
                                [sym("*"), [sym("if"), [sym(">"), sym("tmo_ms"), 86400000], 86400000, sym("tmo_ms")], 1000000]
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
                    [sym("and"), [sym(">"), sym("tmo_ms"), 0], [sym("=="), sym("relp"), 0], [sym("<"), sym("wdl"), 0]],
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
                                [sym("!="), sym("relp"), 0],
                                [
                                    sym("call"),
                                    "rt_acr_reactor_wait_fd_rel",
                                    sym("fd"),
                                    1,
                                    sym("relp"),
                                    [sym("+"), sym("th"), 1],
                                    sym("tk")
                                ],
                                [
                                    sym("if"),
                                    [sym("=="), sym("tk"), 0],
                                    [sym("call"), "rt_acr_reactor_wait_fd_dl", sym("fd"), 1, sym("wdl"), [sym("+"), sym("th"), 1]],
                                    [
                                        sym("call"),
                                        "rt_acr_reactor_wait_fd_tok",
                                        sym("fd"),
                                        1,
                                        sym("wdl"),
                                        [sym("+"), sym("th"), 1],
                                        sym("tk")
                                    ]
                                ]
                            ]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("!="), sym("relp"), 0],
                        [
                            sym("let"),
                            [[sym("d"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dlp")], 0]]],
                            [sym("if"), [sym(">"), sym("d"), 0], [sym("set!"), sym("deadline"), sym("d")]]
                        ]
                    ],
                    [sym("if"), [sym("<="), sym("wr"), 0], [sym("break")]]
                ]
            ]
        ],
        [
            sym("if"),
            [
                sym("and"),
                [sym("=="), sym("rc"), 0],
                [
                    sym("!="),
                    [sym("and"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("tslot")], 8], 2097152],
                    0
                ]
            ],
            [sym("set!"), sym("rc"), -1]
        ],
        [sym("call-void"), "rt_acr_tcp_fd_put", sym("th")],
        [
            sym("if"),
            [sym("<="), sym("rc"), 0],
            [
                sym("progn"),
                [sym("if"), [sym(">"), sym("mcap"), 0], [sym("sys-void"), sym("munmap"), sym("buf"), sym("mcap")]],
                [sym("ret"), [sym("if"), [sym("=="), sym("rc"), 0], [sym("data"), "acr_d_reactor_empty"], [None]]]
            ]
        ],
        [
            sym("let"),
            [[sym("out"), sym("val"), [sym("call"), "rt_w1s_str_from_buf", sym("buf"), sym("rc")]]],
            [sym("if"), [sym(">"), sym("mcap"), 0], [sym("sys-void"), sym("munmap"), sym("buf"), sym("mcap")]],
            [sym("ret"), sym("out")]
        ]
    ]]]]]]

# Assemble the worker scratch-region, pinned fast-path, stack-buffer, and general TCP read routines.
def xa_acr_reactor_tcp_read_routines():
    return xa_acr_reactor_concat(
        [
            xa_acr_reactor_tcp_pinned_routines(),
            xa_acr_reactor_tcp_upb_pinned_routines(),
            xa_acr_reactor_tcp_read_core_routines()
        ]
    )

# Return Alien-S v2 routines for the owned-handle TCP peer address query.
def xa_acr_reactor_tcp_peer_routines():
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
                    [sym("buf"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 64]]],
                    [sym("p"), sym("ptr"), [sym("i64->ptr"), sym("buf")]],
                    [sym("raw"), sym("i64"), [sym("-"), [sym("val->i64"), sym("ip")], 2]],
                    [sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("raw")], 8]],
                    [sym("pos"), sym("i64"), 64],
                    [sym("rem"), sym("i64"), sym("port")]
                ],
                [
                    sym("while"),
                    [sym("=="), 1, 1],
                    [sym("set!"), sym("pos"), [sym("-"), sym("pos"), 1]],
                    [
                        sym("store"),
                        sym("i8"),
                        sym("p"),
                        sym("pos"),
                        [sym("trunc"), sym("i8"), [sym("+"), 48, [sym("urem"), sym("rem"), 10]]]
                    ],
                    [sym("set!"), sym("rem"), [sym("udiv"), sym("rem"), 10]],
                    [sym("if"), [sym("=="), sym("rem"), 0], [sym("break")]]
                ],
                [sym("set!"), sym("pos"), [sym("-"), sym("pos"), 1]],
                [sym("store"), sym("i8"), sym("p"), sym("pos"), [sym("trunc"), sym("i8"), 58]],
                [
                    sym("if"),
                    [sym("=="), sym("family"), 10],
                    [
                        sym("progn"),
                        [sym("set!"), sym("pos"), [sym("-"), sym("pos"), 1]],
                        [sym("store"), sym("i8"), sym("p"), sym("pos"), [sym("trunc"), sym("i8"), 93]]
                    ]
                ],
                [sym("set!"), sym("pos"), [sym("-"), sym("pos"), sym("n")]],
                [
                    sym("memcpy"),
                    [sym("i64->ptr"), [sym("+"), sym("buf"), sym("pos")]],
                    [sym("i64->ptr"), [sym("+"), sym("raw"), 16]],
                    sym("n")
                ],
                [
                    sym("if"),
                    [sym("!="), sym("mapped"), 0],
                    [
                        sym("progn"),
                        [sym("set!"), sym("pos"), [sym("-"), sym("pos"), 7]],
                        [
                            sym("memcpy"),
                            [sym("i64->ptr"), [sym("+"), sym("buf"), sym("pos")]],
                            [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "acr_d_tcp_peer_mapped"]]],
                            7
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("family"), 10],
                    [
                        sym("progn"),
                        [sym("set!"), sym("pos"), [sym("-"), sym("pos"), 1]],
                        [sym("store"), sym("i8"), sym("p"), sym("pos"), [sym("trunc"), sym("i8"), 91]]
                    ]
                ],
                [
                    sym("ret"),
                    [sym("call"), "rt_w1s_str_from_buf", [sym("+"), sym("buf"), sym("pos")], [sym("-"), 64, sym("pos")]]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_tcp_peer_addr",
            [[sym("fd_val"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("call-void"), "rt_w1s_chk_cap", 8],
            [
                sym("let"),
                [[sym("fw"), sym("i64"), [sym("val->i64"), sym("fd_val")]]],
                [sym("if"), [sym("!="), [sym("and"), sym("fw"), 7], 0], [sym("ret"), [None]]],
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
                                sym("tbl"),
                                sym("i64"),
                                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tcp_fd_tbl"]], 0]
                            ],
                            [sym("ep"), sym("i64"), [sym("+"), sym("tbl"), [sym("shl"), [sym("and"), sym("th"), 1048575], 6]]],
                            [
                                sym("kind"),
                                sym("i64"),
                                [
                                    sym("if"),
                                    [sym("=="), sym("tbl"), 0],
                                    -1,
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ep")], 24]
                                ]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("!="), sym("kind"), 1],
                            [sym("progn"), [sym("call-void"), "rt_acr_tcp_fd_put", sym("th")], [sym("ret"), [None]]]
                        ],
                        [
                            sym("let"),
                            [
                                [sym("sa_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 32]]],
                                [sym("alen_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8]]],
                                [sym("rc"), sym("i64"), -1]
                            ],
                            [sym("memset"), [sym("i64->ptr"), sym("sa_i")], 0, 32],
                            [sym("store"), sym("i32"), [sym("i64->ptr"), sym("alen_i")], 0, [sym("trunc"), sym("i32"), 32]],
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
                            [sym("if"), [sym("<"), sym("rc"), 0], [sym("ret"), [None]]],
                            [
                                sym("let*"),
                                [
                                    [
                                        sym("alen"),
                                        sym("i64"),
                                        [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("alen_i")], 0]]
                                    ],
                                    [
                                        sym("fam"),
                                        sym("i64"),
                                        [sym("zext"), sym("i64"), [sym("load"), sym("i16"), [sym("i64->ptr"), sym("sa_i")], 0]]
                                    ],
                                    [
                                        sym("port"),
                                        sym("i64"),
                                        [
                                            sym("or"),
                                            [
                                                sym("shl"),
                                                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("sa_i")], 2]],
                                                8
                                            ],
                                            [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("sa_i")], 3]]
                                        ]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("and"), [sym("=="), sym("fam"), 2], [sym(">="), sym("alen"), 16]],
                                    [
                                        sym("tailcall"),
                                        "rt_acr_tcp_peer_format",
                                        [sym("call"), "rt_acr_fmt_ipv4", [sym("+"), sym("sa_i"), 4]],
                                        sym("fam"),
                                        sym("port"),
                                        0
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("and"), [sym("=="), sym("fam"), 10], [sym(">="), sym("alen"), 28]],
                                    [
                                        sym("let"),
                                        [[sym("addr"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("sa_i"), 8]]]],
                                        [
                                            sym("if"),
                                            [
                                                sym("and"),
                                                [sym("=="), [sym("load"), sym("i64"), sym("addr"), 0], 0],
                                                [sym("=="), [sym("load"), sym("i16"), sym("addr"), 8], [sym("trunc"), sym("i16"), 0]],
                                                [sym("=="), [sym("load"), sym("i16"), sym("addr"), 10], [sym("trunc"), sym("i16"), 65535]]
                                            ],
                                            [
                                                sym("tailcall"),
                                                "rt_acr_tcp_peer_format",
                                                [sym("call"), "rt_acr_fmt_ipv4", [sym("+"), sym("sa_i"), 20]],
                                                sym("fam"),
                                                sym("port"),
                                                1
                                            ],
                                            [
                                                sym("tailcall"),
                                                "rt_acr_tcp_peer_format",
                                                [sym("call"), "rt_acr_fmt_ipv6", [sym("+"), sym("sa_i"), 8]],
                                                sym("fam"),
                                                sym("port"),
                                                0
                                            ]
                                        ]
                                    ]
                                ],
                                [sym("ret"), [None]]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]

