# [Alien pure view (python) | 18 fns, 0 structs | 0 effectful]
# Alien semantics helpers used below
class _AlSym:  # an Alien symbol: interned by name, so == / is / case compare symbols by name (never equal to a string)
    __slots__ = ("name",)
    def __init__(self, name): self.name = name
    def __repr__(self): return self.name
_al_syms = {}
def sym(s): return _al_syms.setdefault(s, _AlSym(s))

# Emit the Phase 3 feature probe and counters. Masks 2 and 4 are active capabilities.
def xa_acr_p3_probe_routines():
    return [
        [
            sym("routine"),
            "rt_acr_p3_stat",
            [[sym("r"), sym("i64")], [sym("which"), sym("i64")], [sym("delta"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [
                        sym("p"),
                        sym("ptr"),
                        [
                            sym("i64->ptr"),
                            [sym("+"), [sym("+"), sym("r"), 4352], [sym("shl"), [sym("-"), sym("which"), 43], 3]]
                        ]
                    ]
                ],
                [
                    sym("store"),
                    sym("i64"),
                    sym("p"),
                    0,
                    [sym("+"), [sym("load"), sym("i64"), sym("p"), 0], sym("delta")]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_p3_stat_retire",
            [[sym("r"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("i"), sym("i64"), 0], [sym("base"), sym("i64"), [sym("sym-addr"), "acr_uring_p3_stats"]]],
                [
                    sym("while"),
                    [sym("<"), sym("i"), 14],
                    [
                        sym("let"),
                        [
                            [
                                sym("n"),
                                sym("i64"),
                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("r"), 4352]], [sym("shl"), sym("i"), 3]]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("!="), sym("n"), 0],
                            [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("base")], [sym("shl"), sym("i"), 3], sym("n")]
                        ]
                    ],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_p3_stat_read",
            [[sym("which"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [
                    sym("=="),
                    [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_uring_p3_ok"]], 0],
                    0
                ],
                [sym("ret"), 0]
            ],
            [
                sym("let*"),
                [
                    [sym("off"), sym("i64"), [sym("shl"), [sym("-"), sym("which"), 43], 3]],
                    [sym("p"), sym("i64"), [sym("+"), [sym("sym-addr"), "acr_uring_p3_stats"], sym("off")]],
                    [
                        sym("ws"),
                        sym("i64"),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_wshards"]], 0]
                    ],
                    [
                        sym("nw"),
                        sym("i64"),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_nwshards"]], 0]
                    ]
                ],
                [
                    sym("while"),
                    [sym("=="), 1, 1],
                    [
                        sym("let*"),
                        [
                            [sym("retired"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("p")], 0]],
                            [sym("n"), sym("i64"), sym("retired")],
                            [sym("i"), sym("i64"), 0]
                        ],
                        [
                            sym("while"),
                            [sym("and"), [sym("!="), sym("ws"), 0], [sym("<"), sym("i"), sym("nw")]],
                            [
                                sym("let"),
                                [[sym("sb"), sym("i64"), [sym("+"), sym("ws"), [sym("shl"), sym("i"), 7]]]],
                                [sym("call-void"), "rt_spin_lock", sym("sb")],
                                [
                                    sym("let"),
                                    [[sym("r"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 48]]],
                                    [
                                        sym("if"),
                                        [sym("!="), sym("r"), 0],
                                        [
                                            sym("set!"),
                                            sym("n"),
                                            [
                                                sym("+"),
                                                sym("n"),
                                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("r"), 4352]], sym("off")]
                                            ]
                                        ]
                                    ]
                                ],
                                [sym("call-void"), "rt_spin_unlock", sym("sb")]
                            ],
                            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("retired"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("p")], 0]],
                            [sym("ret"), sym("n")]
                        ]
                    ]
                ],
                [sym("ret"), 0]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_p3_probe",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [sym("apple"), [sym("ret"), 0]],
                [sym("android"), [sym("ret"), 0]],
                [sym("acr-lib"), [sym("ret"), 0]],
                [
                    sym("portable"),
                    [
                        sym("let*"),
                        [
                            [
                                sym("zc"),
                                sym("i64"),
                                [
                                    sym("call"),
                                    "rt_acr_parse_env_u64",
                                    [sym("val->i64"), [sym("data"), "acr_d_env_uring_send_zc"]],
                                    24,
                                    0,
                                    0,
                                    1
                                ]
                            ],
                            [
                                sym("udp"),
                                sym("i64"),
                                [
                                    sym("call"),
                                    "rt_acr_parse_env_u64",
                                    [sym("val->i64"), [sym("data"), "acr_d_env_uring_udp_mshot"]],
                                    26,
                                    0,
                                    0,
                                    1
                                ]
                            ]
                        ],
                        [sym("if"), [sym("=="), [sym("or"), sym("zc"), sym("udp")], 0], [sym("ret"), 0]],
                        [sym("tailcall"), "rt_acr_p3_probe_requested", sym("zc"), sym("udp")]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_p3_probe_requested",
            [[sym("zc"), sym("i64")], [sym("udp"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("r"), sym("i64"), [sym("call"), "rt_acr_uring_open", 1, 12800]],
                    [sym("probe"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 400]]],
                    [sym("bits"), sym("i64"), 0]
                ],
                [sym("if"), [sym("=="), sym("r"), 0], [sym("ret"), 0]],
                [sym("memset"), [sym("i64->ptr"), sym("probe")], 0, 400],
                [
                    sym("if"),
                    [
                        sym(">="),
                        [
                            sym("call"),
                            "rt_acr_sys_io_uring_register",
                            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 0],
                            8,
                            sym("probe"),
                            48
                        ],
                        0
                    ],
                    [
                        sym("progn"),
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym("!="), sym("zc"), 0],
                                [
                                    sym("!="),
                                    [
                                        sym("and"),
                                        [sym("zext"), sym("i64"), [sym("load"), sym("i16"), [sym("i64->ptr"), sym("probe")], 394]],
                                        1
                                    ],
                                    0
                                ]
                            ],
                            [sym("set!"), sym("bits"), 4]
                        ],
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym("!="), sym("udp"), 0],
                                [
                                    sym("!="),
                                    [
                                        sym("and"),
                                        [sym("zext"), sym("i64"), [sym("load"), sym("i16"), [sym("i64->ptr"), sym("probe")], 98]],
                                        1
                                    ],
                                    0
                                ],
                                [sym("!="), [sym("call"), "rt_acr_uring_enable_locked", sym("r")], 0],
                                [sym("!="), [sym("call"), "rt_acr_udp_probe", sym("r")], 0]
                            ],
                            [sym("set!"), sym("bits"), [sym("or"), sym("bits"), 2]]
                        ]
                    ]
                ],
                [sym("call-void"), "rt_acr_uring_dispose", sym("r")],
                [sym("ret"), sym("bits")]
            ]
        ]
    ]

# Emit the UDP provided-buffer group, separate from the TCP group's 4 KiB buffers.
def xa_acr_udp_ring_routines():
    return [
        [
            sym("routine"),
            "rt_acr_udp_ring_setup",
            [[sym("r"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("old"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 4280]]],
                [sym("if"), [sym("!="), sym("old"), 0], [sym("ret"), [sym("if"), [sym("<"), sym("old"), 0], 0, 1]]]
            ],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("r")], 4280, -1],
            [
                sym("let"),
                [[sym("br"), sym("i64"), [sym("sys"), sym("mmap"), 0, 4096, 3, 34, -1, 0]]],
                [sym("if"), [sym("<="), sym("br"), 0], [sym("ret"), 0]],
                [
                    sym("let"),
                    [
                        [sym("base"), sym("i64"), [sym("sys"), sym("mmap"), 0, 17825792, 3, 34, -1, 0]],
                        [sym("reg"), sym("ptr"), [sym("alloca"), 40]],
                        [sym("i"), sym("i64"), 0]
                    ],
                    [
                        sym("if"),
                        [sym("<="), sym("base"), 0],
                        [sym("progn"), [sym("sys-void"), sym("munmap"), sym("br"), 4096], [sym("ret"), 0]]
                    ],
                    [
                        sym("while"),
                        [sym("<"), sym("i"), 256],
                        [
                            sym("let"),
                            [[sym("p"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("br"), [sym("shl"), sym("i"), 4]]]]],
                            [sym("store"), sym("i64"), sym("p"), 0, [sym("+"), sym("base"), [sym("*"), sym("i"), 69632]]],
                            [sym("store"), sym("i32"), sym("p"), 8, [sym("trunc"), sym("i32"), 69632]],
                            [sym("store"), sym("i16"), sym("p"), 12, [sym("trunc"), sym("i16"), sym("i")]]
                        ],
                        [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                    ],
                    [sym("store-rel"), sym("i16"), [sym("i64->ptr"), sym("br")], 14, [sym("trunc"), sym("i16"), 256]],
                    [sym("memset"), sym("reg"), 0, 40],
                    [sym("store"), sym("i64"), sym("reg"), 0, sym("br")],
                    [sym("store"), sym("i32"), sym("reg"), 8, [sym("trunc"), sym("i32"), 256]],
                    [sym("store"), sym("i16"), sym("reg"), 12, [sym("trunc"), sym("i16"), 2]],
                    [
                        sym("if"),
                        [
                            sym("<"),
                            [
                                sym("call"),
                                "rt_acr_sys_io_uring_register",
                                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 0],
                                22,
                                [sym("ptr->i64"), sym("reg")],
                                1
                            ],
                            0
                        ],
                        [
                            sym("progn"),
                            [sym("sys-void"), sym("munmap"), sym("base"), 17825792],
                            [sym("sys-void"), sym("munmap"), sym("br"), 4096],
                            [sym("ret"), 0]
                        ]
                    ],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("r")], 4288, sym("base")],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("r")], 4296, 256],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("r")], 4280, sym("br")],
                    [sym("ret"), 1]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_udp_recycle",
            [[sym("r"), sym("i64")], [sym("bid"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [
                        sym("br"),
                        sym("ptr"),
                        [sym("i64->ptr"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 4280]]
                    ],
                    [sym("tail"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 4296]],
                    [
                        sym("p"),
                        sym("ptr"),
                        [
                            sym("i64->ptr"),
                            [sym("+"), [sym("ptr->i64"), sym("br")], [sym("shl"), [sym("and"), sym("tail"), 255], 4]]
                        ]
                    ]
                ],
                [
                    sym("store"),
                    sym("i64"),
                    sym("p"),
                    0,
                    [
                        sym("+"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 4288],
                        [sym("*"), sym("bid"), 69632]
                    ]
                ],
                [sym("store"), sym("i32"), sym("p"), 8, [sym("trunc"), sym("i32"), 69632]],
                [sym("store"), sym("i16"), sym("p"), 12, [sym("trunc"), sym("i16"), sym("bid")]],
                [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), sym("r")],
                    4296,
                    [sym("and"), [sym("+"), sym("tail"), 1], 65535]
                ],
                [
                    sym("store-rel"),
                    sym("i16"),
                    sym("br"),
                    14,
                    [sym("trunc"), sym("i16"), [sym("+"), sym("tail"), 1]]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_udp_sqe",
            [[sym("r"), sym("i64")], [sym("fd"), sym("i64")], [sym("msg"), sym("i64")], [sym("id"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [
                    sym("and"),
                    [
                        sym(">="),
                        [sym("call"), "rt_acr_uring_pending", sym("r")],
                        [sym("call"), "rt_acr_uring_batch_limit", sym("r")]
                    ],
                    [sym("=="), [sym("call"), "rt_acr_uring_flush_locked", sym("r")], 0]
                ],
                [sym("ret"), 0]
            ],
            [
                sym("let*"),
                [
                    [
                        sym("st"),
                        sym("ptr"),
                        [sym("i64->ptr"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 64]]
                    ],
                    [sym("seq"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("st"), 0]]],
                    [
                        sym("slot"),
                        sym("i64"),
                        [sym("and"), sym("seq"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 80]]
                    ],
                    [
                        sym("p"),
                        sym("ptr"),
                        [
                            sym("i64->ptr"),
                            [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 24], [sym("shl"), sym("slot"), 6]]
                        ]
                    ]
                ],
                [sym("memset"), sym("p"), 0, 64],
                [sym("store"), sym("i64"), sym("p"), 0, [sym("or"), 139274, [sym("shl"), sym("fd"), 32]]],
                [sym("store"), sym("i64"), sym("p"), 16, sym("msg")],
                [sym("store"), sym("i32"), sym("p"), 24, [sym("trunc"), sym("i32"), 1]],
                [sym("store"), sym("i64"), sym("p"), 32, sym("id")],
                [sym("store"), sym("i16"), sym("p"), 40, [sym("trunc"), sym("i16"), 2]],
                [
                    sym("store"),
                    sym("i32"),
                    [
                        sym("i64->ptr"),
                        [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 72], [sym("shl"), sym("slot"), 2]]
                    ],
                    0,
                    [sym("trunc"), sym("i32"), sym("slot")]
                ],
                [sym("store-rel"), sym("i32"), sym("st"), 0, [sym("trunc"), sym("i32"), [sym("+"), sym("seq"), 1]]],
                [sym("ret"), 1]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_udp_ring_dispose",
            [[sym("r"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("a"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 4256]],
                    [sym("br"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 4280]],
                    [sym("idx"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 4272]]
                ],
                [
                    sym("while"),
                    [sym("!="), sym("a"), 0],
                    [
                        sym("let"),
                        [[sym("next"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("a")], 0]]],
                        [sym("call-void"), "rt_acr_udp_release_msg", sym("a")],
                        [sym("call-void"), "rt_acr_udp_free_fifo", sym("a")],
                        [sym("set!"), sym("a"), sym("next")]
                    ]
                ],
                [sym("if"), [sym("!="), sym("idx"), 0], [sym("sys-void"), sym("munmap"), sym("idx"), 524288]],
                [
                    sym("if"),
                    [
                        sym("and"),
                        [sym(">"), sym("br"), 0],
                        [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 4264], 0]
                    ],
                    [
                        sym("progn"),
                        [
                            sym("sys-void"),
                            sym("munmap"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 4288],
                            17825792
                        ],
                        [sym("sys-void"), sym("munmap"), sym("br"), 4096]
                    ]
                ]
            ]
        ]
    ]

# Emit a live loopback probe so kernels with only single-shot RECVMSG retain readiness I/O.
def xa_acr_udp_probe_routines():
    return [
        [
            sym("routine"),
            "rt_acr_udp_probe",
            [[sym("r"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("fd"), sym("i64"), [sym("sys"), sym("socket"), 2, 526338, 0]]],
                [sym("if"), [sym("<"), sym("fd"), 0], [sym("ret"), 0]],
                [
                    sym("let"),
                    [[sym("ok"), sym("i64"), [sym("call"), "rt_acr_udp_probe_fd", sym("r"), sym("fd")]]],
                    [sym("sys-void"), sym("close"), sym("fd")],
                    [sym("ret"), sym("ok")]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_udp_probe_fd",
            [[sym("r"), sym("i64")], [sym("fd"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("sa"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 16]]],
                    [sym("alen"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8]]]
                ],
                [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), sym("sa")],
                    0,
                    [sym("or"), 2, [sym("shl"), 16777343, 32]]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sa")], 8, 0],
                [sym("store"), sym("i32"), [sym("i64->ptr"), sym("alen")], 0, [sym("trunc"), sym("i32"), 16]],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("<"), [sym("sys"), sym("bind"), sym("fd"), sym("sa"), 16], 0],
                        [sym("<"), [sym("call"), "rt_acr_sys_getsockname", sym("fd"), sym("sa"), sym("alen")], 0],
                        [sym("!="), [sym("sys"), sym("sendto"), sym("fd"), sym("sa"), 1, 16448, sym("sa"), 16], 1],
                        [sym("=="), [sym("call"), "rt_acr_udp_ring_setup", sym("r")], 0]
                    ],
                    [sym("ret"), 0]
                ],
                [
                    sym("let"),
                    [[sym("m"), sym("i64"), [sym("sys"), sym("mmap"), 0, 4096, 3, 34, -1, 0]]],
                    [sym("if"), [sym("<="), sym("m"), 0], [sym("ret"), 0]],
                    [sym("store"), sym("i32"), [sym("i64->ptr"), sym("m")], 8, [sym("trunc"), sym("i32"), 28]],
                    [
                        sym("let"),
                        [[sym("bits"), sym("i64"), 0], [sym("i"), sym("i64"), 0]],
                        [
                            sym("if"),
                            [sym("!="), [sym("call"), "rt_acr_udp_sqe", sym("r"), sym("fd"), sym("m"), 1], 0],
                            [
                                sym("progn"),
                                [sym("call-void"), "rt_acr_uring_submit_wait", sym("r"), 1, 100000000],
                                [sym("set!"), sym("bits"), [sym("call"), "rt_acr_udp_probe_cq", sym("r"), 0]],
                                [
                                    sym("if"),
                                    [sym("=="), [sym("and"), sym("bits"), 2], 0],
                                    [
                                        sym("if"),
                                        [sym("!="), [sym("call"), "rt_acr_uring_put_locked", sym("r"), 14, -1, 1, 2], 0],
                                        [
                                            sym("while"),
                                            [sym("and"), [sym("<"), sym("i"), 3], [sym("=="), [sym("and"), sym("bits"), 2], 0]],
                                            [
                                                sym("call-void"),
                                                "rt_acr_uring_submit_wait",
                                                sym("r"),
                                                [sym("call"), "rt_acr_uring_pending", sym("r")],
                                                10000000
                                            ],
                                            [sym("set!"), sym("bits"), [sym("call"), "rt_acr_udp_probe_cq", sym("r"), sym("bits")]],
                                            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("!="), [sym("and"), sym("bits"), 2], 0],
                            [sym("sys-void"), sym("munmap"), sym("m"), 4096],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("r")], 4264, 1]
                        ],
                        [sym("ret"), [sym("if"), [sym("=="), sym("bits"), 3], 1, 0]]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_udp_probe_cq",
            [[sym("r"), sym("i64")], [sym("bits0"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [
                        sym("ch"),
                        sym("ptr"),
                        [sym("i64->ptr"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 96]]
                    ],
                    [sym("h"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("ch"), 0]]],
                    [
                        sym("end"),
                        sym("i64"),
                        [
                            sym("zext"),
                            sym("i64"),
                            [
                                sym("load-acq"),
                                sym("i32"),
                                [sym("i64->ptr"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 104]],
                                0
                            ]
                        ]
                    ],
                    [sym("cq"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 112]],
                    [sym("bits"), sym("i64"), sym("bits0")]
                ],
                [
                    sym("while"),
                    [sym("!="), sym("h"), sym("end")],
                    [
                        sym("let"),
                        [
                            [
                                sym("p"),
                                sym("ptr"),
                                [
                                    sym("i64->ptr"),
                                    [
                                        sym("+"),
                                        sym("cq"),
                                        [sym("shl"), [sym("and"), sym("h"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 120]], 4]
                                    ]
                                ]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("=="), [sym("load"), sym("i64"), sym("p"), 0], 1],
                            [
                                sym("let"),
                                [[sym("flags"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("p"), 12]]]],
                                [
                                    sym("if"),
                                    [sym("=="), [sym("and"), sym("flags"), 2], 0],
                                    [sym("set!"), sym("bits"), [sym("or"), sym("bits"), 2]]
                                ],
                                [
                                    sym("if"),
                                    [
                                        sym("and"),
                                        [sym("=="), [sym("and"), sym("flags"), 3], 3],
                                        [sym(">="), [sym("sext"), sym("i64"), [sym("load"), sym("i32"), sym("p"), 8]], 45]
                                    ],
                                    [sym("set!"), sym("bits"), [sym("or"), sym("bits"), 1]]
                                ]
                            ]
                        ]
                    ],
                    [sym("set!"), sym("h"), [sym("and"), [sym("+"), sym("h"), 1], 4294967295]]
                ],
                [sym("store-rel"), sym("i32"), sym("ch"), 0, [sym("trunc"), sym("i32"), sym("h")]],
                [sym("ret"), sym("bits")]
            ]
        ]
    ]

# Emit the issuer's bounded drain before it destroys a Phase 3 ring.
def xa_acr_p3_retire_routines():
    return [
        [
            sym("routine"),
            "rt_acr_p3_discard_sq",
            [[sym("r"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [
                    sym("and"),
                    [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 4240], 0],
                    [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 4256], 0]
                ],
                [sym("ret")]
            ],
            [
                sym("let*"),
                [
                    [
                        sym("head"),
                        sym("ptr"),
                        [sym("i64->ptr"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 56]]
                    ],
                    [
                        sym("tail"),
                        sym("ptr"),
                        [sym("i64->ptr"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 64]]
                    ],
                    [sym("i"), sym("i64"), [sym("zext"), sym("i64"), [sym("load-acq"), sym("i32"), sym("head"), 0]]],
                    [sym("end"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("tail"), 0]]]
                ],
                [
                    sym("while"),
                    [sym("!="), sym("i"), sym("end")],
                    [
                        sym("let*"),
                        [
                            [
                                sym("slot"),
                                sym("i64"),
                                [sym("and"), sym("i"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 80]]
                            ],
                            [
                                sym("p"),
                                sym("ptr"),
                                [
                                    sym("i64->ptr"),
                                    [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 24], [sym("shl"), sym("slot"), 6]]
                                ]
                            ],
                            [sym("op"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("p"), 0]]],
                            [sym("id"), sym("i64"), [sym("load"), sym("i64"), sym("p"), 32]]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("op"), 47],
                            [sym("call"), "rt_acr_zc_cqe", sym("r"), sym("id"), -125, 0]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("op"), 10],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("a"),
                                        sym("i64"),
                                        [
                                            sym("call"),
                                            "rt_acr_udp_cqe_record",
                                            sym("r"),
                                            [sym("-"), [sym("and"), sym("id"), 131071], 1],
                                            sym("id")
                                        ]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("!="), sym("a"), 0],
                                    [
                                        sym("progn"),
                                        [
                                            sym("store"),
                                            sym("i64"),
                                            [sym("i64->ptr"), sym("a")],
                                            32,
                                            [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("a")], 32], 12]
                                        ],
                                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("a")], 24, 0],
                                        [
                                            sym("store"),
                                            sym("i64"),
                                            [sym("i64->ptr"), sym("r")],
                                            4264,
                                            [sym("-"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 4264], 1]
                                        ],
                                        [sym("call-void"), "rt_acr_p3_stat", sym("r"), 46, -1]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    [sym("set!"), sym("i"), [sym("and"), [sym("+"), sym("i"), 1], 4294967295]]
                ],
                [sym("store-rel"), sym("i32"), sym("tail"), 0, [sym("load-acq"), sym("i32"), sym("head"), 0]]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_p3_cancel",
            [
                [sym("sb"), sym("i64")],
                [sym("r"), sym("i64")],
                [sym("id"), sym("i64")],
                [sym("wake0"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("head"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 56]],
                    [sym("tail"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 64]],
                    [
                        sym("seq"),
                        sym("i64"),
                        [sym("zext"), sym("i64"), [sym("load-acq"), sym("i32"), [sym("i64->ptr"), sym("head")], 0]]
                    ],
                    [sym("wake"), sym("i64"), sym("wake0")],
                    [sym("retry"), sym("i64"), 0]
                ],
                [
                    sym("call-void"),
                    "rt_acr_uring_sqe",
                    sym("r"),
                    sym("seq"),
                    14,
                    -1,
                    sym("id"),
                    [sym("xor"), sym("id"), -1]
                ],
                [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), sym("r")],
                    256,
                    [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 256], 1]
                ],
                [
                    sym("store-rel"),
                    sym("i32"),
                    [sym("i64->ptr"), sym("tail")],
                    0,
                    [sym("trunc"), sym("i32"), [sym("+"), sym("seq"), 1]]
                ],
                [
                    sym("while"),
                    [
                        sym("and"),
                        [sym("<"), sym("retry"), 4],
                        [sym("!="), [sym("call"), "rt_acr_uring_pending", sym("r")], 0]
                    ],
                    [sym("call"), "rt_acr_uring_enter", sym("r"), 1, 0, 1, 0, 0],
                    [
                        sym("set!"),
                        sym("wake"),
                        [sym("call"), "rt_acr_uring_harvest_locked", sym("sb"), sym("r"), sym("wake")]
                    ],
                    [sym("set!"), sym("retry"), [sym("+"), sym("retry"), 1]]
                ],
                [
                    sym("store-rel"),
                    sym("i32"),
                    [sym("i64->ptr"), sym("tail")],
                    0,
                    [sym("load-acq"), sym("i32"), [sym("i64->ptr"), sym("head")], 0]
                ],
                [sym("ret"), sym("wake")]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_p3_cancel_writes",
            [[sym("sb"), sym("i64")], [sym("r"), sym("i64")], [sym("wake0"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("p"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 4240]],
                    [sym("wake"), sym("i64"), sym("wake0")]
                ],
                [
                    sym("while"),
                    [sym("!="), sym("p"), 0],
                    [
                        sym("if"),
                        [
                            sym("and"),
                            [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("p")], 16], 1], 0],
                            [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("p")], 24], 0]
                        ],
                        [
                            sym("progn"),
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("p")], 24, 1],
                            [
                                sym("set!"),
                                sym("wake"),
                                [
                                    sym("call"),
                                    "rt_acr_p3_cancel",
                                    sym("sb"),
                                    sym("r"),
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("p")], 8],
                                    sym("wake")
                                ]
                            ],
                            [sym("set!"), sym("p"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 4240]]
                        ],
                        [sym("set!"), sym("p"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("p")], 0]]
                    ]
                ],
                [sym("ret"), sym("wake")]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_p3_retire",
            [[sym("sb"), sym("i64")], [sym("r"), sym("i64")], [sym("wake0"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [
                    sym("and"),
                    [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 4240], 0],
                    [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 4264], 0]
                ],
                [sym("progn"), [sym("call-void"), "rt_acr_udp_spill_all", sym("r")], [sym("ret"), sym("wake0")]]
            ],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("r")], 4304, 1],
            [
                sym("if"),
                [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 4312], 0],
                [sym("progn"), [sym("call-void"), "rt_acr_udp_spill_all", sym("r")], [sym("ret"), sym("wake0")]]
            ],
            [
                sym("let"),
                [
                    [sym("a"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 4256]],
                    [sym("wake"), sym("i64"), sym("wake0")],
                    [sym("i"), sym("i64"), 0]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("call"), "rt_acr_uring_cq_ready", sym("r")], 0],
                    [
                        sym("set!"),
                        sym("wake"),
                        [sym("call"), "rt_acr_uring_harvest_locked", sym("sb"), sym("r"), sym("wake")]
                    ]
                ],
                [
                    sym("set!"),
                    sym("wake"),
                    [sym("call"), "rt_acr_p3_cancel_writes", sym("sb"), sym("r"), sym("wake")]
                ],
                [
                    sym("while"),
                    [sym("!="), sym("a"), 0],
                    [
                        sym("if"),
                        [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("a")], 32], 1], 0],
                        [
                            sym("set!"),
                            sym("wake"),
                            [
                                sym("call"),
                                "rt_acr_p3_cancel",
                                sym("sb"),
                                sym("r"),
                                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("a")], 24],
                                sym("wake")
                            ]
                        ]
                    ],
                    [sym("set!"), sym("a"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("a")], 0]]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("i"), 8],
                    [
                        sym("if"),
                        [sym("!="), [sym("call"), "rt_acr_uring_cq_ready", sym("r")], 0],
                        [
                            sym("set!"),
                            sym("wake"),
                            [sym("call"), "rt_acr_uring_harvest_locked", sym("sb"), sym("r"), sym("wake")]
                        ]
                    ],
                    [
                        sym("if"),
                        [
                            sym("and"),
                            [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 4240], 0],
                            [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 4264], 0]
                        ],
                        [sym("break")]
                    ],
                    [sym("call-void"), "rt_acr_uring_wait", sym("r"), 10000000],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("call"), "rt_acr_uring_cq_ready", sym("r")], 0],
                    [
                        sym("set!"),
                        sym("wake"),
                        [sym("call"), "rt_acr_uring_harvest_locked", sym("sb"), sym("r"), sym("wake")]
                    ]
                ],
                [sym("call-void"), "rt_acr_udp_spill_all", sym("r")],
                [sym("ret"), sym("wake")]
            ]
        ]
    ]

# Emit ring creation, per-shard ring setup, queue reset and deferred ring enable.
# local
def xa_acr_reactor_uring_setup_routines():
    return [[sym("routine"), "rt_acr_uring_open", [[sym("multi"), sym("i64")], [sym("mode"), sym("i64")]], sym("->"), [sym("i64")], [sym("attrs"), sym("noguard")], [sym("let*"), [
        [
            sym("test_gen"),
            sym("i64"),
            [
                sym("call"),
                "rt_acr_parse_env_u64",
                [sym("val->i64"), [sym("data"), "acr_d_env_uring_test_gen"]],
                25,
                0,
                0,
                2147483646
            ]
        ],
        [
            sym("test_fail"),
            sym("i64"),
            [
                sym("call"),
                "rt_acr_parse_env_u64",
                [sym("val->i64"), [sym("data"), "acr_d_env_uring_test_fail"]],
                32,
                0,
                0,
                2147483646
            ]
        ],
        [sym("p"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 120]]],
        [sym("probe"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 136]]],
        [sym("ops"), sym("i64"), [sym("if"), [sym("!="), sym("multi"), 0], 15, 8]],
        [sym("i"), sym("i64"), 0]
    ], [
        sym("while"),
        [sym("<"), sym("i"), 120],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("p")], sym("i"), 0],
        [sym("set!"), sym("i"), [sym("+"), sym("i"), 8]]
    ], [
        sym("if"),
        [sym("!="), sym("mode"), 0],
        [
            sym("store"),
            sym("i32"),
            [sym("i64->ptr"), sym("p")],
            8,
            [sym("trunc"), sym("i32"), [sym("or"), sym("mode"), 64]]
        ]
    ], [sym("let*"), [
        [sym("fd"), sym("i64"), [sym("call"), "rt_acr_sys_io_uring_setup", 256, sym("p")]],
        [
            sym("feat"),
            sym("i64"),
            [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("p")], 20]]
        ]
    ], [sym("if"), [sym("<"), sym("fd"), 0], [sym("ret"), 0]], [sym("set!"), sym("i"), 0], [
        sym("while"),
        [sym("<"), sym("i"), [sym("+"), 16, [sym("shl"), sym("ops"), 3]]],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("probe")], sym("i"), 0],
        [sym("set!"), sym("i"), [sym("+"), sym("i"), 8]]
    ], [
        sym("let*"),
        [
            [sym("cancel"), sym("i64"), [sym("-"), sym("ops"), 1]],
            [sym("off"), sym("i64"), [sym("+"), 16, [sym("shl"), sym("cancel"), 3]]]
        ],
        [
            sym("if"),
            [
                sym("or"),
                [sym("!="), [sym("and"), sym("feat"), 258], 258],
                [sym("<"), [sym("call"), "rt_acr_sys_io_uring_register", sym("fd"), 8, sym("probe"), sym("ops")], 0],
                [
                    sym("<"),
                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("probe")], 1]],
                    sym("ops")
                ],
                [
                    sym("!="),
                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("probe")], 64]],
                    6
                ],
                [
                    sym("!="),
                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("probe")], sym("off")]],
                    sym("cancel")
                ],
                [
                    sym("=="),
                    [
                        sym("and"),
                        [sym("zext"), sym("i64"), [sym("load"), sym("i16"), [sym("i64->ptr"), sym("probe")], 66]],
                        1
                    ],
                    0
                ],
                [
                    sym("=="),
                    [
                        sym("and"),
                        [
                            sym("zext"),
                            sym("i64"),
                            [sym("load"), sym("i16"), [sym("i64->ptr"), sym("probe")], [sym("+"), sym("off"), 2]]
                        ],
                        1
                    ],
                    0
                ],
                [
                    sym("and"),
                    [sym("=="), sym("mode"), 0],
                    [sym("<"), [sym("call"), "rt_acr_sys_io_uring_enter", sym("fd"), 0, 0, 0, 0, 0], 0]
                ]
            ],
            [sym("progn"), [sym("sys-void"), sym("close"), sym("fd")], [sym("ret"), 0]]
        ]
    ], [
        sym("let*"),
        [
            [
                sym("ne"),
                sym("i64"),
                [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("p")], 0]]
            ],
            [
                sym("nc"),
                sym("i64"),
                [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("p")], 4]]
            ],
            [
                sym("arr"),
                sym("i64"),
                [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("p")], 64]]
            ],
            [
                sym("cqe"),
                sym("i64"),
                [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("p")], 100]]
            ],
            [sym("sl"), sym("i64"), [sym("+"), sym("arr"), [sym("*"), sym("ne"), 4]]],
            [sym("cl"), sym("i64"), [sym("+"), sym("cqe"), [sym("*"), sym("nc"), 16]]],
            [sym("one"), sym("i64"), [sym("and"), sym("feat"), 1]],
            [
                sym("slen"),
                sym("i64"),
                [
                    sym("if"),
                    [sym("and"), [sym("!="), sym("one"), 0], [sym(">"), sym("cl"), sym("sl")]],
                    sym("cl"),
                    sym("sl")
                ]
            ],
            [sym("elen"), sym("i64"), [sym("*"), sym("ne"), 64]],
            [sym("r"), sym("i64"), 0]
        ],
        [
            sym("if"),
            [
                sym("or"),
                [sym("<="), sym("ne"), 0],
                [sym(">"), sym("ne"), 256],
                [sym("!="), [sym("and"), sym("ne"), [sym("-"), sym("ne"), 1]], 0],
                [sym("<"), sym("nc"), sym("ne")],
                [sym("!="), [sym("and"), sym("nc"), [sym("-"), sym("nc"), 1]], 0]
            ],
            [sym("progn"), [sym("sys-void"), sym("close"), sym("fd")], [sym("ret"), 0]]
        ],
        [sym("set!"), sym("r"), [sym("sys"), sym("mmap"), 0, 8192, 3, 34, -1, 0]],
        [
            sym("if"),
            [sym("<="), sym("r"), 0],
            [sym("progn"), [sym("sys-void"), sym("close"), sym("fd")], [sym("ret"), 0]]
        ],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("r")], 0, sym("fd")],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("r")], 32, sym("slen")],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("r")], 40, sym("cl")],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("r")], 48, sym("elen")],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("r")], 224, [sym("+"), sym("r"), 384]],
        [
            sym("store"),
            sym("i64"),
            [sym("i64->ptr"), sym("r")],
            232,
            [sym("if"), [sym("=="), sym("mode"), 0], 1, 0]
        ],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("r")], 240, sym("mode")],
        [
            sym("if"),
            [sym("!="), [sym("and"), sym("mode"), 8192], 0],
            [
                sym("store"),
                sym("i64"),
                [sym("i64->ptr"), sym("r")],
                4184,
                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_uring_batch_on"]], 0]
            ]
        ],
        [
            sym("let"),
            [[sym("sq"), sym("i64"), [sym("sys"), sym("mmap"), 0, sym("slen"), 3, 1, sym("fd"), 0]]],
            [
                sym("if"),
                [sym("<="), sym("sq"), 0],
                [sym("progn"), [sym("call-void"), "rt_acr_uring_dispose", sym("r")], [sym("ret"), 0]]
            ],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("r")], 8, sym("sq")],
            [
                sym("let"),
                [
                    [
                        sym("cq"),
                        sym("i64"),
                        [
                            sym("if"),
                            [sym("!="), sym("one"), 0],
                            sym("sq"),
                            [sym("sys"), sym("mmap"), 0, sym("cl"), 3, 1, sym("fd"), 134217728]
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [sym("<="), sym("cq"), 0],
                    [sym("progn"), [sym("call-void"), "rt_acr_uring_dispose", sym("r")], [sym("ret"), 0]]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("r")], 16, sym("cq")],
                [
                    sym("let"),
                    [[sym("es"), sym("i64"), [sym("sys"), sym("mmap"), 0, sym("elen"), 3, 1, sym("fd"), 268435456]]],
                    [
                        sym("if"),
                        [sym("<="), sym("es"), 0],
                        [sym("progn"), [sym("call-void"), "rt_acr_uring_dispose", sym("r")], [sym("ret"), 0]]
                    ],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("r")], 24, sym("es")]
                ]
            ],
            [
                sym("let*"),
                [
                    [sym("cq"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 16]],
                    [
                        sym("sm"),
                        sym("i64"),
                        [
                            sym("zext"),
                            sym("i64"),
                            [
                                sym("load"),
                                sym("i32"),
                                [
                                    sym("i64->ptr"),
                                    [
                                        sym("+"),
                                        sym("sq"),
                                        [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("p")], 48]]
                                    ]
                                ],
                                0
                            ]
                        ]
                    ],
                    [
                        sym("cm"),
                        sym("i64"),
                        [
                            sym("zext"),
                            sym("i64"),
                            [
                                sym("load"),
                                sym("i32"),
                                [
                                    sym("i64->ptr"),
                                    [
                                        sym("+"),
                                        sym("cq"),
                                        [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("p")], 88]]
                                    ]
                                ],
                                0
                            ]
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("!="), sym("sm"), [sym("-"), sym("ne"), 1]],
                        [sym("!="), sym("cm"), [sym("-"), sym("nc"), 1]],
                        [
                            sym("!="),
                            [
                                sym("zext"),
                                sym("i64"),
                                [
                                    sym("load"),
                                    sym("i32"),
                                    [
                                        sym("i64->ptr"),
                                        [
                                            sym("+"),
                                            sym("sq"),
                                            [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("p")], 52]]
                                        ]
                                    ],
                                    0
                                ]
                            ],
                            sym("ne")
                        ],
                        [
                            sym("!="),
                            [
                                sym("zext"),
                                sym("i64"),
                                [
                                    sym("load"),
                                    sym("i32"),
                                    [
                                        sym("i64->ptr"),
                                        [
                                            sym("+"),
                                            sym("cq"),
                                            [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("p")], 92]]
                                        ]
                                    ],
                                    0
                                ]
                            ],
                            sym("nc")
                        ]
                    ],
                    [sym("progn"), [sym("call-void"), "rt_acr_uring_dispose", sym("r")], [sym("ret"), 0]]
                ],
                [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), sym("r")],
                    56,
                    [
                        sym("+"),
                        sym("sq"),
                        [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("p")], 40]]
                    ]
                ],
                [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), sym("r")],
                    64,
                    [
                        sym("+"),
                        sym("sq"),
                        [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("p")], 44]]
                    ]
                ],
                [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), sym("r")],
                    168,
                    [
                        sym("+"),
                        sym("sq"),
                        [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("p")], 56]]
                    ]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("r")], 72, [sym("+"), sym("sq"), sym("arr")]],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("r")], 80, sym("sm")],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("r")], 88, sym("ne")],
                [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), sym("r")],
                    96,
                    [
                        sym("+"),
                        sym("cq"),
                        [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("p")], 80]]
                    ]
                ],
                [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), sym("r")],
                    104,
                    [
                        sym("+"),
                        sym("cq"),
                        [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("p")], 84]]
                    ]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("r")], 112, [sym("+"), sym("cq"), sym("cqe")]],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("r")], 120, sym("cm")],
                [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), sym("r")],
                    136,
                    [
                        sym("+"),
                        sym("cq"),
                        [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("p")], 96]]
                    ]
                ]
            ],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("r")], 128, sym("test_gen")],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("r")], 160, sym("test_fail")],
            [sym("ret"), sym("r")]
        ]
    ]]]], [
        sym("routine"),
        "rt_acr_uring_init_shards",
        [[sym("shards"), sym("i64")], [sym("ns"), sym("i64")]],
        sym("->"),
        None,
        [sym("attrs"), sym("noguard")],
        [
            sym("let"),
            [[sym("i"), sym("i64"), 0]],
            [
                sym("while"),
                [sym("<"), sym("i"), sym("ns")],
                [
                    sym("let"),
                    [[sym("ring"), sym("i64"), [sym("call"), "rt_acr_uring_open", 0, 0]]],
                    [
                        sym("if"),
                        [sym("=="), sym("ring"), 0],
                        [
                            sym("progn"),
                            [
                                sym("while"),
                                [sym(">"), sym("i"), 0],
                                [sym("set!"), sym("i"), [sym("-"), sym("i"), 1]],
                                [
                                    sym("let"),
                                    [[sym("sb"), sym("i64"), [sym("+"), sym("shards"), [sym("shl"), sym("i"), 7]]]],
                                    [
                                        sym("call-void"),
                                        "rt_acr_uring_dispose",
                                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 40]
                                    ],
                                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sb")], 40, 0]
                                ]
                            ],
                            [sym("ret")]
                        ]
                    ],
                    [
                        sym("store"),
                        sym("i64"),
                        [sym("i64->ptr"), [sym("+"), sym("shards"), [sym("shl"), sym("i"), 7]]],
                        40,
                        sym("ring")
                    ]
                ],
                [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
            ]
        ]
    ], [
        sym("routine"),
        "rt_acr_uring_queue_locked",
        [[sym("sb"), sym("i64")], [sym("w"), sym("i64")]],
        sym("->"),
        None,
        [sym("attrs"), sym("noguard")],
        [
            sym("let"),
            [[sym("last"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 56]]],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 96, 0],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sb")], 56, sym("w")],
            [
                sym("if"),
                [sym("=="), sym("last"), 0],
                [
                    sym("progn"),
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sb")], 48, sym("w")],
                    [sym("call-void"), "rt_acr_uring_kick", sym("sb")]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("last")], 96, sym("w")]
            ]
        ]
    ], [
        sym("routine"),
        "rt_acr_uring_enable_locked",
        [[sym("r"), sym("i64")]],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard")],
        [
            sym("if"),
            [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 232], 0],
            [sym("ret"), 1]
        ],
        [
            sym("let"),
            [
                [
                    sym("rc"),
                    sym("i64"),
                    [
                        sym("call"),
                        "rt_acr_sys_io_uring_register",
                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 0],
                        12,
                        0,
                        0
                    ]
                ]
            ],
            [
                sym("if"),
                [sym("<"), sym("rc"), 0],
                [sym("progn"), [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("r")], 216, 1], [sym("ret"), 0]]
            ]
        ],
        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("r")], 232, 1],
        [sym("ret"), 1]
    ]]

# Emit ring mode probing, SQE reservation, flushing and the overflow SQ queue.
# local
def xa_acr_reactor_uring_queue_routines():
    return [
        [
            sym("routine"),
            "rt_acr_uring_probe_mode",
            [[sym("mode"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [sym("apple"), [sym("ret"), 0]],
                [sym("android"), [sym("ret"), 0]],
                [
                    sym("portable"),
                    [
                        sym("let"),
                        [
                            [sym("r"), sym("i64"), [sym("call"), "rt_acr_uring_open", 1, sym("mode")]],
                            [sym("ok"), sym("i64"), 0]
                        ],
                        [sym("if"), [sym("=="), sym("r"), 0], [sym("ret"), 0]],
                        [
                            sym("let"),
                            [
                                [
                                    sym("ev"),
                                    sym("i64"),
                                    [
                                        sym("if"),
                                        [sym("!="), [sym("call"), "rt_acr_uring_enable_locked", sym("r")], 0],
                                        [sym("call"), "rt_acr_sys_eventfd2", 1, 526336],
                                        -1
                                    ]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym(">="), sym("ev"), 0],
                                [
                                    sym("let"),
                                    [[sym("ts"), sym("ptr"), [sym("alloca"), 16]], [sym("arg"), sym("ptr"), [sym("alloca"), 24]]],
                                    [sym("call-void"), "rt_acr_uring_sqe", sym("r"), 0, 6, sym("ev"), 4294967297, 1],
                                    [
                                        sym("store-rel"),
                                        sym("i32"),
                                        [sym("i64->ptr"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 64]],
                                        0,
                                        [sym("trunc"), sym("i32"), 1]
                                    ],
                                    [sym("store"), sym("i64"), sym("ts"), 0, 0],
                                    [sym("store"), sym("i64"), sym("ts"), 8, 100000000],
                                    [sym("store"), sym("i64"), sym("arg"), 0, 0],
                                    [sym("store"), sym("i64"), sym("arg"), 8, 0],
                                    [sym("store"), sym("i64"), sym("arg"), 16, [sym("ptr->i64"), sym("ts")]],
                                    [
                                        sym("if"),
                                        [
                                            sym("and"),
                                            [
                                                sym(">="),
                                                [
                                                    sym("call"),
                                                    "rt_acr_sys_io_uring_enter",
                                                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 0],
                                                    1,
                                                    1,
                                                    9,
                                                    [sym("ptr->i64"), sym("arg")],
                                                    24
                                                ],
                                                0
                                            ],
                                            [
                                                sym("!="),
                                                [
                                                    sym("load-acq"),
                                                    sym("i32"),
                                                    [sym("i64->ptr"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 104]],
                                                    0
                                                ],
                                                [sym("trunc"), sym("i32"), 0]
                                            ]
                                        ],
                                        [
                                            sym("let"),
                                            [
                                                [
                                                    sym("c"),
                                                    sym("ptr"),
                                                    [sym("i64->ptr"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 112]]
                                                ]
                                            ],
                                            [
                                                sym("if"),
                                                [
                                                    sym("and"),
                                                    [sym("=="), [sym("load"), sym("i64"), sym("c"), 0], 1],
                                                    [sym("!="), [sym("and"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("c"), 12]], 2], 0]
                                                ],
                                                [sym("set!"), sym("ok"), 1]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            [sym("call-void"), "rt_acr_uring_dispose", sym("r")],
                            [sym("if"), [sym(">="), sym("ev"), 0], [sym("sys-void"), sym("close"), sym("ev")]]
                        ],
                        [sym("ret"), sym("ok")]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_uring_choose_mode",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [
                    sym("and"),
                    [
                        sym("!="),
                        [
                            sym("call"),
                            "rt_acr_parse_env_u64",
                            [sym("val->i64"), [sym("data"), "acr_d_env_uring_defer"]],
                            25,
                            1,
                            0,
                            1
                        ],
                        0
                    ],
                    [sym("!="), [sym("call"), "rt_acr_uring_probe_mode", 12800], 0]
                ],
                [sym("ret"), 12801]
            ],
            [sym("if"), [sym("!="), [sym("call"), "rt_acr_uring_probe_mode", 768], 0], [sym("ret"), 769]],
            [sym("ret"), [sym("call"), "rt_acr_uring_probe_mode", 0]]
        ],
        [
            sym("routine"),
            "rt_acr_uring_probe_multi",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("ret"), [sym("if"), [sym("!="), [sym("call"), "rt_acr_uring_choose_mode"], 0], 1, 0]]
        ],
        [
            sym("routine"),
            "rt_acr_uring_put_locked",
            [
                [sym("r"), sym("i64")],
                [sym("op"), sym("i64")],
                [sym("fd"), sym("i64")],
                [sym("arg"), sym("i64")],
                [sym("id"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("r")], 216], 0],
                [sym("ret"), 0]
            ],
            [
                sym("if"),
                [
                    sym("and"),
                    [
                        sym(">="),
                        [sym("call"), "rt_acr_uring_pending", sym("r")],
                        [sym("call"), "rt_acr_uring_batch_limit", sym("r")]
                    ],
                    [sym("=="), [sym("call"), "rt_acr_uring_flush_locked", sym("r")], 0]
                ],
                [sym("ret"), 0]
            ],
            [
                sym("let*"),
                [
                    [
                        sym("st"),
                        sym("ptr"),
                        [sym("i64->ptr"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 64]]
                    ],
                    [sym("tail"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("st"), 0]]]
                ],
                [
                    sym("call-void"),
                    "rt_acr_uring_sqe",
                    sym("r"),
                    sym("tail"),
                    sym("op"),
                    sym("fd"),
                    sym("arg"),
                    sym("id")
                ],
                [sym("store-rel"), sym("i32"), sym("st"), 0, [sym("trunc"), sym("i32"), [sym("+"), sym("tail"), 1]]],
                [sym("ret"), [sym("+"), sym("tail"), 1]]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_uring_pending",
            [[sym("r"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("ret"),
                [
                    sym("and"),
                    [
                        sym("-"),
                        [
                            sym("zext"),
                            sym("i64"),
                            [
                                sym("load-acq"),
                                sym("i32"),
                                [sym("i64->ptr"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 64]],
                                0
                            ]
                        ],
                        [
                            sym("zext"),
                            sym("i64"),
                            [
                                sym("load-acq"),
                                sym("i32"),
                                [sym("i64->ptr"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 56]],
                                0
                            ]
                        ]
                    ],
                    4294967295
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_uring_batch_limit",
            [[sym("r"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("ret"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 88]]
        ],
        [
            sym("routine"),
            "rt_acr_uring_enter",
            [
                [sym("r"), sym("i64")],
                [sym("n"), sym("i64")],
                [sym("minc"), sym("i64")],
                [sym("flags"), sym("i64")],
                [sym("arg"), sym("i64")],
                [sym("len"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [
                        sym("rc"),
                        sym("i64"),
                        [
                            sym("call"),
                            "rt_acr_sys_io_uring_enter",
                            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 0],
                            sym("n"),
                            sym("minc"),
                            sym("flags"),
                            sym("arg"),
                            sym("len")
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("rc"), -17],
                    [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_uring_eexist"]], 0, 1]
                ],
                [sym("ret"), sym("rc")]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_uring_flush_locked",
            [[sym("r"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("r")], 216], 0],
                [sym("ret"), 0]
            ],
            [
                sym("let"),
                [[sym("n"), sym("i64"), [sym("call"), "rt_acr_uring_pending", sym("r")]]],
                [
                    sym("while"),
                    [sym("!="), sym("n"), 0],
                    [
                        sym("let"),
                        [
                            [
                                sym("rc"),
                                sym("i64"),
                                [
                                    sym("call"),
                                    "rt_acr_uring_enter",
                                    sym("r"),
                                    sym("n"),
                                    0,
                                    [sym("if"), [sym(">"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 256], 0], 1, 0],
                                    0,
                                    0
                                ]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("rc"), -16],
                            [sym("set!"), sym("rc"), [sym("call"), "rt_acr_uring_enter", sym("r"), sym("n"), 0, 1, 0, 0]]
                        ],
                        [
                            sym("if"),
                            [sym("and"), [sym("<"), sym("rc"), 0], [sym("!="), sym("rc"), -4]],
                            [sym("progn"), [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("r")], 216, 1], [sym("ret"), 0]]
                        ]
                    ],
                    [sym("set!"), sym("n"), [sym("call"), "rt_acr_uring_pending", sym("r")]]
                ],
                [sym("ret"), 1]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_uring_clear_queue",
            [[sym("r"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("first"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("r"), 384]]],
                    [sym("b"), sym("i64"), [sym("load"), sym("i64"), sym("first"), 0]]
                ],
                [
                    sym("while"),
                    [sym("!="), sym("b"), 0],
                    [
                        sym("let"),
                        [[sym("next"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("b")], 0]]],
                        [sym("sys-void"), sym("munmap"), sym("b"), 4096],
                        [sym("set!"), sym("b"), sym("next")]
                    ]
                ],
                [sym("store"), sym("i64"), sym("first"), 0, 0],
                [sym("store-rel"), sym("i64"), sym("first"), 8, 0],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("r")], 224, [sym("+"), sym("r"), 384]]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_uring_enqueue_locked",
            [[sym("r"), sym("i64")], [sym("id"), sym("i64")], [sym("out"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("r")], 216], 0],
                [sym("ret"), 0]
            ],
            [
                sym("let*"),
                [
                    [sym("b"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 224]],
                    [sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("b")], 8]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("n"), [sym("if"), [sym("=="), sym("b"), [sym("+"), sym("r"), 384]], 229, 255]],
                    [
                        sym("let"),
                        [[sym("next"), sym("i64"), [sym("sys"), sym("mmap"), 0, 4096, 3, 34, -1, 0]]],
                        [
                            sym("if"),
                            [sym("<="), sym("next"), 0],
                            [sym("progn"), [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("r")], 216, 1], [sym("ret"), 0]]
                        ],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("b")], 0, sym("next")],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("r")], 224, sym("next")],
                        [sym("set!"), sym("b"), sym("next")],
                        [sym("set!"), sym("n"), 0]
                    ]
                ],
                [
                    sym("let"),
                    [
                        [
                            sym("entry"),
                            sym("ptr"),
                            [sym("i64->ptr"), [sym("+"), [sym("+"), sym("b"), 16], [sym("shl"), sym("n"), 4]]]
                        ]
                    ],
                    [sym("store"), sym("i64"), sym("entry"), 0, sym("id")],
                    [sym("store"), sym("i64"), sym("entry"), 8, sym("out")]
                ],
                [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("b")], 8, [sym("+"), sym("n"), 1]],
                [
                    sym("if"),
                    [sym("<"), sym("id"), 0],
                    [
                        sym("store"),
                        sym("i64"),
                        [sym("i64->ptr"), sym("r")],
                        256,
                        [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 256], 1]
                    ]
                ],
                [
                    sym("if"),
                    [sym("<"), sym("id"), 0],
                    [
                        sym("store-rel"),
                        sym("i64"),
                        [sym("i64->ptr"), sym("r")],
                        288,
                        [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 288], 1]
                    ]
                ],
                [sym("ret"), 1]
            ]
        ]
    ]

# Emit submission, cross-thread kicks, eventfd draining and fd unwatch/forget.
# local
def xa_acr_reactor_uring_submit_routines():
    return [
        [
            sym("routine"),
            "rt_acr_uring_stage_batch_locked",
            [[sym("sb"), sym("i64")], [sym("r"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("r")], 216], 0],
                [sym("ret"), 0]
            ],
            [
                sym("let"),
                [
                    [sym("b"), sym("i64"), [sym("+"), sym("r"), 384]],
                    [sym("owner"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 64]],
                    [
                        sym("tbl"),
                        sym("i64"),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_fdst"]], 0]
                    ]
                ],
                [
                    sym("while"),
                    [sym("!="), sym("b"), 0],
                    [
                        sym("let"),
                        [
                            [sym("i"), sym("i64"), 0],
                            [sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("b")], 8]]
                        ],
                        [
                            sym("while"),
                            [sym("<"), sym("i"), sym("n")],
                            [
                                sym("let*"),
                                [
                                    [
                                        sym("entry"),
                                        sym("ptr"),
                                        [sym("i64->ptr"), [sym("+"), [sym("+"), sym("b"), 16], [sym("shl"), sym("i"), 4]]]
                                    ],
                                    [sym("id"), sym("i64"), [sym("load"), sym("i64"), sym("entry"), 0]]
                                ],
                                [
                                    sym("if"),
                                    [sym("<"), sym("id"), 0],
                                    [
                                        sym("if"),
                                        [
                                            sym("=="),
                                            [sym("call"), "rt_acr_uring_put_locked", sym("r"), 14, -1, [sym("xor"), sym("id"), -1], sym("id")],
                                            0
                                        ],
                                        [sym("ret"), 0]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("!="), [sym("and"), sym("id"), 4611686018427387904], 0],
                                        [
                                            sym("if"),
                                            [
                                                sym("=="),
                                                [
                                                    sym("call"),
                                                    "rt_acr_upb_sqe_locked",
                                                    sym("r"),
                                                    sym("id"),
                                                    [sym("load"), sym("i64"), sym("entry"), 8]
                                                ],
                                                0
                                            ],
                                            [sym("ret"), 0]
                                        ],
                                        [
                                            sym("let*"),
                                            [
                                                [sym("fd"), sym("i64"), [sym("-"), [sym("and"), sym("id"), 131071], 1]],
                                                [sym("sp"), sym("i64"), [sym("+"), sym("tbl"), [sym("shl"), sym("fd"), 6]]]
                                            ],
                                            [
                                                sym("if"),
                                                [
                                                    sym("and"),
                                                    [
                                                        sym("=="),
                                                        [sym("and"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("sp")], 16], 65535],
                                                        sym("owner")
                                                    ],
                                                    [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sp")], 24], sym("id")]
                                                ],
                                                [
                                                    sym("let"),
                                                    [
                                                        [
                                                            sym("arg"),
                                                            sym("i64"),
                                                            [sym("or"), [sym("shl"), [sym("or"), 8219, [sym("load"), sym("i64"), sym("entry"), 8]], 32], 1]
                                                        ]
                                                    ],
                                                    [
                                                        sym("if"),
                                                        [
                                                            sym("=="),
                                                            [sym("call"), "rt_acr_uring_put_locked", sym("r"), 6, sym("fd"), sym("arg"), sym("id")],
                                                            0
                                                        ],
                                                        [sym("ret"), 0]
                                                    ],
                                                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sp")], 48, 1],
                                                    [
                                                        sym("store"),
                                                        sym("i64"),
                                                        [sym("i64->ptr"), sym("r")],
                                                        264,
                                                        [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 264], 1]
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ]
                                ],
                                [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                            ]
                        ]
                    ],
                    [sym("set!"), sym("b"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("b")], 0]]
                ],
                [sym("call-void"), "rt_acr_uring_clear_queue", sym("r")],
                [sym("ret"), 1]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_uring_submit_locked",
            [[sym("sb"), sym("i64")], [sym("r"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("tk"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 288]]],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("=="), [sym("call"), "rt_acr_uring_stage_batch_locked", sym("sb"), sym("r")], 0],
                        [sym("=="), [sym("call"), "rt_acr_uring_flush_locked", sym("r")], 0]
                    ],
                    [sym("ret"), 0]
                ],
                [sym("tailcall"), "rt_acr_uring_drain_locked", sym("r"), sym("tk")]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_uring_poll_submit_locked",
            [[sym("sb"), sym("i64")], [sym("r"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [
                    sym("or"),
                    [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 4184], 0],
                    [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 256], 0],
                    [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 312], 0]
                ],
                [sym("tailcall"), "rt_acr_uring_submit_locked", sym("sb"), sym("r")]
            ],
            [sym("tailcall"), "rt_acr_uring_stage_batch_locked", sym("sb"), sym("r")]
        ],
        [
            sym("routine"),
            "rt_acr_uring_local_p",
            [[sym("sb"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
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
                    sym("ret"),
                    [
                        sym("if"),
                        [
                            sym("and"),
                            [sym("!="), sym("cw"), 0],
                            [
                                sym("=="),
                                [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cw")], 72], 1],
                                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 64]
                            ]
                        ],
                        1,
                        0
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_uring_kick",
            [[sym("sb"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("owner"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 64]]],
                [
                    sym("if"),
                    [sym("!="), sym("owner"), 0],
                    [
                        sym("let"),
                        [
                            [
                                sym("warr"),
                                sym("i64"),
                                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_workers_ptr"]], 0]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("!="), sym("warr"), 0],
                            [
                                sym("let"),
                                [[sym("target"), sym("i64"), [sym("+"), sym("warr"), [sym("*"), [sym("-"), sym("owner"), 1], 192]]]],
                                [sym("fence")],
                                [
                                    sym("if"),
                                    [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("target")], 176], 1],
                                    [
                                        sym("let"),
                                        [[sym("mode"), sym("i64"), [sym("call"), "rt_acr_claim_worker_wake_ex", sym("target")]]],
                                        [
                                            sym("if"),
                                            [sym("!="), sym("mode"), 0],
                                            [sym("call-void"), "rt_acr_signal_worker", sym("target"), sym("mode")]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ]
            ],
            [
                sym("let"),
                [
                    [sym("one"), sym("ptr"), [sym("alloca"), 8]],
                    [sym("fd"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 16]]
                ],
                [sym("store"), sym("i64"), sym("one"), 0, 1],
                [
                    sym("let"),
                    [[sym("rc"), sym("i64"), [sym("sys"), sym("write"), sym("fd"), [sym("ptr->i64"), sym("one")], 8]]],
                    [
                        sym("while"),
                        [sym("=="), sym("rc"), -4],
                        [sym("set!"), sym("rc"), [sym("sys"), sym("write"), sym("fd"), [sym("ptr->i64"), sym("one")], 8]]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_reactor_evfd_drain",
            [[sym("sb"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("buf"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8]]],
                    [sym("fd"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 16]],
                    [sym("rc"), sym("i64"), [sym("sys"), sym("read"), sym("fd"), sym("buf"), 8]]
                ],
                [
                    sym("while"),
                    [sym("=="), sym("rc"), -4],
                    [sym("set!"), sym("rc"), [sym("sys"), sym("read"), sym("fd"), sym("buf"), 8]]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_uring_unwatch_locked",
            [[sym("r"), sym("i64")], [sym("sp"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("p"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sp")], 32]],
                    [sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sp")], 40]]
                ],
                [
                    sym("if"),
                    [sym("!="), sym("p"), 0],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("p")], 40, sym("n")],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("r")], 184, sym("n")]
                ],
                [
                    sym("if"),
                    [sym("!="), sym("n"), 0],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("n")], 32, sym("p")]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sp")], 24, 0],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sp")], 48, 0],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sp")], 56, 0]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_uring_cancel_token_locked",
            [[sym("r"), sym("i64")], [sym("id"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("tailcall"), "rt_acr_uring_enqueue_locked", sym("r"), [sym("xor"), sym("id"), -1], 0]
        ],
        [
            sym("routine"),
            "rt_acr_uring_forget_locked",
            [[sym("sb"), sym("i64")], [sym("fd"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("owner"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 64]],
                    [
                        sym("r"),
                        sym("i64"),
                        [
                            sym("if"),
                            [sym("=="), sym("owner"), 0],
                            0,
                            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 48]
                        ]
                    ],
                    [sym("sp"), sym("i64"), [sym("call"), "rt_acr_reactor_fdst_ptr", sym("fd")]]
                ],
                [
                    sym("if"),
                    [sym("or"), [sym("=="), sym("r"), 0], [sym("=="), sym("sp"), 0], [sym("u>="), sym("fd"), 65536]],
                    [sym("ret"), 0]
                ],
                [
                    sym("let"),
                    [
                        [sym("id"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sp")], 24]],
                        [sym("armed"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sp")], 48]],
                        [sym("q"), sym("i64"), [sym("call"), "rt_acr_upb_forget_locked", sym("sb"), sym("r"), sym("fd")]]
                    ],
                    [
                        sym("if"),
                        [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 4272], 0],
                        [
                            sym("set!"),
                            sym("q"),
                            [sym("or"), sym("q"), [sym("call"), "rt_acr_udp_forget", sym("sb"), sym("r"), sym("fd")]]
                        ]
                    ],
                    [sym("if"), [sym("!="), [sym("and"), sym("q"), 2], 0], [sym("ret"), 1]],
                    [
                        sym("if"),
                        [sym("=="), sym("id"), 0],
                        [
                            sym("progn"),
                            [
                                sym("if"),
                                [
                                    sym("and"),
                                    [sym("=="), sym("q"), 1],
                                    [sym("=="), [sym("call"), "rt_acr_uring_submit_locked", sym("sb"), sym("r")], 0]
                                ],
                                [sym("ret"), 1]
                            ],
                            [sym("ret"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("r")], 216]]
                        ]
                    ],
                    [sym("call-void"), "rt_acr_uring_unwatch_locked", sym("r"), sym("sp")],
                    [
                        sym("store"),
                        sym("i64"),
                        [sym("i64->ptr"), sym("r")],
                        208,
                        [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 208], 1]
                    ],
                    [
                        sym("if"),
                        [sym("!="), sym("armed"), 0],
                        [
                            sym("progn"),
                            [
                                sym("if"),
                                [sym("=="), [sym("call"), "rt_acr_uring_cancel_token_locked", sym("r"), sym("id")], 0],
                                [sym("ret"), 1]
                            ],
                            [
                                sym("if"),
                                [sym("!="), [sym("call"), "rt_acr_uring_local_p", sym("sb")], 0],
                                [
                                    sym("if"),
                                    [sym("=="), [sym("call"), "rt_acr_uring_submit_locked", sym("sb"), sym("r")], 0],
                                    [sym("ret"), 1]
                                ],
                                [
                                    sym("progn"),
                                    [
                                        sym("store"),
                                        sym("i64"),
                                        [sym("i64->ptr"), sym("r")],
                                        248,
                                        [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 248], 1]
                                    ],
                                    [sym("call-void"), "rt_acr_uring_kick", sym("sb")]
                                ]
                            ]
                        ]
                    ],
                    [
                        sym("if"),
                        [
                            sym("and"),
                            [sym("=="), sym("q"), 1],
                            [sym("=="), sym("armed"), 0],
                            [sym("=="), [sym("call"), "rt_acr_uring_submit_locked", sym("sb"), sym("r")], 0]
                        ],
                        [sym("ret"), 1]
                    ],
                    [sym("ret"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("r")], 216]]
                ]
            ]
        ]
    ]

# Emit multishot watch arming, refresh, writer release and ring migration.
# local
def xa_acr_reactor_uring_watch_routines():
    return [
        [
            sym("routine"),
            "rt_acr_uring_watch_locked",
            [[sym("r"), sym("i64")], [sym("sp"), sym("i64")], [sym("fd"), sym("i64")], [sym("out"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("if"), [sym("u>="), sym("fd"), 65536], [sym("ret"), 0]],
            [
                sym("let"),
                [[sym("old_id"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sp")], 24]]],
                [
                    sym("if"),
                    [sym("!="), sym("old_id"), 0],
                    [
                        sym("progn"),
                        [
                            sym("if"),
                            [sym("=="), sym("out"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sp")], 56]],
                            [sym("ret"), 1]
                        ],
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sp")], 48], 0],
                                [sym("=="), [sym("call"), "rt_acr_uring_cancel_token_locked", sym("r"), sym("old_id")], 0]
                            ],
                            [sym("ret"), 0]
                        ]
                    ]
                ]
            ],
            [
                sym("let*"),
                [
                    [sym("gen"), sym("i64"), [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 128], 1]],
                    [sym("id"), sym("i64"), [sym("or"), [sym("shl"), sym("gen"), 17], [sym("+"), sym("fd"), 1]]]
                ],
                [
                    sym("if"),
                    [sym(">="), sym("gen"), 8796093022208],
                    [sym("progn"), [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("r")], 216, 1], [sym("ret"), 0]]
                ],
                [
                    sym("if"),
                    [sym("=="), [sym("call"), "rt_acr_uring_enqueue_locked", sym("r"), sym("id"), sym("out")], 0],
                    [sym("ret"), 0]
                ],
                [
                    sym("let"),
                    [
                        [
                            sym("st"),
                            sym("i64"),
                            [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("sp")], 0]]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sp")], 24], 0],
                        [
                            sym("let"),
                            [[sym("old"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 184]]],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sp")], 32, 0],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sp")], 40, sym("old")],
                            [
                                sym("if"),
                                [sym("!="), sym("old"), 0],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("old")], 32, sym("sp")]
                            ],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("r")], 184, sym("sp")]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("=="), [sym("and"), sym("st"), 64], 0],
                        [
                            sym("progn"),
                            [
                                sym("store-rel"),
                                sym("i32"),
                                [sym("i64->ptr"), sym("sp")],
                                4,
                                [
                                    sym("trunc"),
                                    sym("i32"),
                                    [
                                        sym("and"),
                                        [sym("+"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("sp")], 4]], 1],
                                        2147483647
                                    ]
                                ]
                            ],
                            [
                                sym("store"),
                                sym("i32"),
                                [sym("i64->ptr"), sym("sp")],
                                0,
                                [sym("trunc"), sym("i32"), [sym("or"), sym("st"), 64]]
                            ]
                        ]
                    ],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sp")], 24, sym("id")],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sp")], 48, 0],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sp")], 56, sym("out")]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("r")], 128, sym("gen")],
                [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), sym("r")],
                    192,
                    [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 192], 1]
                ],
                [
                    sym("let"),
                    [[sym("inject"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 160]]],
                    [
                        sym("if"),
                        [sym(">"), sym("inject"), 0],
                        [
                            sym("store"),
                            sym("i64"),
                            [sym("i64->ptr"), sym("r")],
                            160,
                            [sym("if"), [sym("=="), sym("inject"), 1], -1, [sym("-"), sym("inject"), 1]]
                        ]
                    ]
                ],
                [sym("ret"), 1]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_uring_refresh_locked",
            [
                [sym("r"), sym("i64")],
                [sym("sp"), sym("i64")],
                [sym("fd"), sym("i64")],
                [sym("more"), sym("i64")]
            ],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("w"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sp")], 8]],
                    [sym("active"), sym("i64"), 0],
                    [sym("out"), sym("i64"), 0]
                ],
                [
                    sym("while"),
                    [sym("!="), sym("w"), 0],
                    [
                        sym("if"),
                        [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 112], 2],
                        [
                            sym("progn"),
                            [sym("set!"), sym("active"), 1],
                            [
                                sym("set!"),
                                sym("out"),
                                [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 24], 4]
                            ],
                            [sym("if"), [sym("!="), sym("out"), 0], [sym("break")]]
                        ]
                    ],
                    [sym("set!"), sym("w"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 120]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("more"), 0],
                    [sym("call-void"), "rt_acr_uring_unwatch_locked", sym("r"), sym("sp")]
                ],
                [
                    sym("if"),
                    [sym("or"), [sym("!="), sym("more"), 0], [sym("!="), sym("active"), 0]],
                    [sym("call"), "rt_acr_uring_watch_locked", sym("r"), sym("sp"), sym("fd"), sym("out")]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_uring_writer_left_locked",
            [[sym("sb"), sym("i64")], [sym("w"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [
                    sym("and"),
                    [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 112], 2],
                    [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 24], 4], 0]
                ],
                [
                    sym("let*"),
                    [
                        [sym("r"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 48]],
                        [sym("fd"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 16]],
                        [sym("sp"), sym("i64"), [sym("call"), "rt_acr_reactor_fdst_ptr", sym("fd")]]
                    ],
                    [
                        sym("if"),
                        [
                            sym("and"),
                            [sym("!="), sym("r"), 0],
                            [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sp")], 56], 0]
                        ],
                        [
                            sym("progn"),
                            [sym("call-void"), "rt_acr_uring_refresh_locked", sym("r"), sym("sp"), sym("fd"), 2],
                            [
                                sym("if"),
                                [sym("=="), [sym("call"), "rt_acr_uring_local_p", sym("sb")], 0],
                                [sym("call-void"), "rt_acr_uring_kick", sym("sb")]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_uring_migrate_locked",
            [[sym("sb"), sym("i64")], [sym("r"), sym("i64")], [sym("wake0"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [
                    sym("and"),
                    [
                        sym("or"),
                        [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 4104], 0],
                        [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 4240], 0],
                        [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 4256], 0]
                    ],
                    [sym("=="), [sym("call"), "rt_acr_uring_local_p", sym("sb")], 0]
                ],
                [sym("progn"), [sym("call-void"), "rt_acr_uring_kick", sym("sb")], [sym("ret"), sym("wake0")]]
            ],
            [
                sym("let"),
                [
                    [sym("wake"), sym("i64"), sym("wake0")],
                    [sym("whd"), sym("i64"), [sym("+"), sym("sb"), 24]],
                    [sym("sp"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 184]]
                ],
                [
                    sym("while"),
                    [sym("!="), sym("sp"), 0],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sp")], 24, 0],
                    [
                        sym("store"),
                        sym("i32"),
                        [sym("i64->ptr"), sym("sp")],
                        0,
                        [
                            sym("trunc"),
                            sym("i32"),
                            [
                                sym("and"),
                                [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("sp")], 0]],
                                -224
                            ]
                        ]
                    ],
                    [sym("set!"), sym("sp"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sp")], 40]]
                ],
                [
                    sym("set!"),
                    sym("wake"),
                    [sym("call"), "rt_acr_upb_retire_locked", sym("sb"), sym("r"), sym("wake")]
                ],
                [sym("call-void"), "rt_acr_uring_dispose", sym("r")],
                [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("sb")], 48, 0],
                [
                    sym("let"),
                    [[sym("w"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("whd")], 0]]],
                    [
                        sym("while"),
                        [sym("!="), sym("w"), 0],
                        [
                            sym("let"),
                            [[sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 0]]],
                            [
                                sym("if"),
                                [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 112], 2],
                                [
                                    sym("progn"),
                                    [sym("call-void"), "rt_acr_reactor_unlink_locked", sym("whd"), sym("w")],
                                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 112, 0],
                                    [
                                        sym("let"),
                                        [[sym("rc"), sym("i64"), [sym("call"), "rt_acr_reactor_epoll_link_locked", sym("sb"), sym("w"), 1]]],
                                        [
                                            sym("if"),
                                            [sym("!="), sym("rc"), 0],
                                            [
                                                sym("progn"),
                                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 48, sym("rc")],
                                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 0, sym("wake")],
                                                [sym("set!"), sym("wake"), sym("w")]
                                            ],
                                            [
                                                sym("if"),
                                                [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 32], 0],
                                                [sym("call"), "rt_acr_reactor_heap_push", sym("sb"), sym("w")]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            [sym("set!"), sym("w"), sym("n")]
                        ]
                    ]
                ],
                [
                    sym("store-rel"),
                    sym("i64"),
                    [sym("i64->ptr"), sym("sb")],
                    40,
                    [
                        sym("if"),
                        [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 104], 0],
                        0,
                        [
                            sym("load"),
                            sym("i64"),
                            [sym("i64->ptr"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 96]],
                            0
                        ]
                    ]
                ],
                [sym("ret"), sym("wake")]
            ]
        ]
    ]

# Emit CQE harvesting, ring retirement, the bridge poll and completion readiness probes.
# local
def xa_acr_reactor_uring_harvest_routines():
    return [[sym("routine"), "rt_acr_uring_harvest_locked", [[sym("sb"), sym("i64")], [sym("r"), sym("i64")], [sym("wake0"), sym("i64")]], sym("->"), [sym("i64")], [sym("attrs"), sym("noguard")], [
        sym("let*"),
        [
            [sym("ch"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 96]],
            [
                sym("h"),
                sym("i64"),
                [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("ch")], 0]]
            ],
            [
                sym("end"),
                sym("i64"),
                [
                    sym("zext"),
                    sym("i64"),
                    [
                        sym("load-acq"),
                        sym("i32"),
                        [sym("i64->ptr"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 104]],
                        0
                    ]
                ]
            ],
            [sym("cq"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 112]],
            [sym("cm"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 120]],
            [sym("whd"), sym("i64"), [sym("+"), sym("sb"), 24]],
            [sym("owner"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 64]],
            [
                sym("tbl"),
                sym("i64"),
                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_fdst"]], 0]
            ],
            [sym("more_count"), sym("i64"), 0],
            [sym("wake"), sym("i64"), sym("wake0")]
        ],
        [
            sym("while"),
            [sym("!="), sym("h"), sym("end")],
            [
                sym("let*"),
                [
                    [
                        sym("p"),
                        sym("ptr"),
                        [sym("i64->ptr"), [sym("+"), sym("cq"), [sym("shl"), [sym("and"), sym("h"), sym("cm")], 4]]]
                    ],
                    [sym("id"), sym("i64"), [sym("load"), sym("i64"), sym("p"), 0]],
                    [sym("rev"), sym("i64"), [sym("sext"), sym("i64"), [sym("load"), sym("i32"), sym("p"), 8]]],
                    [
                        sym("more"),
                        sym("i64"),
                        [sym("and"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("p"), 12]], 2]
                    ]
                ],
                [sym("set!"), sym("h"), [sym("and"), [sym("+"), sym("h"), 1], 4294967295]],
                [
                    sym("if"),
                    [sym("=="), sym("id"), 0],
                    [
                        sym("progn"),
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("r")], 176, 2],
                        [
                            sym("if"),
                            [sym("<"), sym("rev"), 0],
                            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("r")], 216, 1]
                        ],
                        [sym("continue")]
                    ]
                ],
                [
                    sym("if"),
                    [sym("<"), sym("id"), 0],
                    [
                        sym("progn"),
                        [
                            sym("store"),
                            sym("i64"),
                            [sym("i64->ptr"), sym("r")],
                            256,
                            [sym("-"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 256], 1]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("rev"), -114],
                            [sym("call"), "rt_acr_uring_cancel_token_locked", sym("r"), [sym("xor"), sym("id"), -1]],
                            [
                                sym("if"),
                                [sym("and"), [sym("<"), sym("rev"), 0], [sym("!="), sym("rev"), -2]],
                                [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("r")], 216, 1]
                            ]
                        ],
                        [sym("continue")]
                    ]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("id"), 4611686018427387904], 0],
                    [
                        sym("progn"),
                        [
                            sym("set!"),
                            sym("wake"),
                            [
                                sym("call"),
                                "rt_acr_upb_cqe_locked",
                                sym("sb"),
                                sym("r"),
                                sym("id"),
                                sym("rev"),
                                [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("p"), 12]],
                                sym("wake")
                            ]
                        ],
                        [sym("continue")]
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("more"), 0],
                    [
                        sym("store"),
                        sym("i64"),
                        [sym("i64->ptr"), sym("r")],
                        264,
                        [sym("-"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 264], 1]
                    ]
                ],
                [
                    sym("let*"),
                    [
                        [sym("fd"), sym("i64"), [sym("-"), [sym("and"), sym("id"), 131071], 1]],
                        [
                            sym("sp"),
                            sym("i64"),
                            [sym("if"), [sym("u<"), sym("fd"), 65536], [sym("+"), sym("tbl"), [sym("shl"), sym("fd"), 6]], 0]
                        ]
                    ],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("=="), sym("sp"), 0],
                            [
                                sym("!="),
                                [sym("and"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("sp")], 16], 65535],
                                sym("owner")
                            ],
                            [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sp")], 24], sym("id")]
                        ],
                        [sym("continue")]
                    ],
                    [
                        sym("if"),
                        [sym("<"), sym("rev"), 0],
                        [sym("progn"), [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("r")], 216, 1], [sym("break")]]
                    ],
                    [
                        sym("if"),
                        [sym("!="), sym("more"), 0],
                        [sym("set!"), sym("more_count"), [sym("+"), sym("more_count"), 1]]
                    ],
                    [
                        sym("let"),
                        [
                            [sym("w"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sp")], 8]],
                            [sym("taken"), sym("i64"), 0]
                        ],
                        [
                            sym("while"),
                            [sym("!="), sym("w"), 0],
                            [
                                sym("let"),
                                [
                                    [sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 120]],
                                    [sym("em"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 24]]
                                ],
                                [
                                    sym("if"),
                                    [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 112], 2],
                                    [
                                        sym("if"),
                                        [
                                            sym("or"),
                                            [sym("!="), [sym("and"), sym("em"), sym("rev")], 0],
                                            [sym("!="), [sym("and"), sym("rev"), 24], 0],
                                            [
                                                sym("and"),
                                                [sym("!="), [sym("and"), sym("em"), 1], 0],
                                                [sym("!="), [sym("and"), sym("rev"), 8192], 0]
                                            ]
                                        ],
                                        [
                                            sym("progn"),
                                            [sym("set!"), sym("taken"), [sym("or"), sym("taken"), sym("em")]],
                                            [sym("call-void"), "rt_acr_reactor_unlink_locked", sym("whd"), sym("w")],
                                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 48, sym("rev")],
                                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 0, sym("wake")],
                                            [sym("set!"), sym("wake"), sym("w")]
                                        ]
                                    ]
                                ],
                                [sym("set!"), sym("w"), sym("n")]
                            ]
                        ],
                        [
                            sym("call-void"),
                            "rt_acr_reactor_cache_edge_locked",
                            sym("sp"),
                            [sym("and"), sym("rev"), -5],
                            sym("taken")
                        ],
                        [
                            sym("if"),
                            [
                                sym("or"),
                                [sym("=="), sym("more"), 0],
                                [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sp")], 56], 0]
                            ],
                            [sym("call-void"), "rt_acr_uring_refresh_locked", sym("r"), sym("sp"), sym("fd"), sym("more")]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("set!"),
            sym("wake"),
            [sym("call"), "rt_acr_upb_flush_dirty_locked", sym("sb"), sym("r"), sym("wake")]
        ],
        [
            sym("if"),
            [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 4328], 0],
            [sym("set!"), sym("wake"), [sym("call"), "rt_acr_udp_flush", sym("sb"), sym("r"), sym("wake")]]
        ],
        [
            sym("if"),
            [sym("!="), sym("more_count"), 0],
            [
                sym("progn"),
                [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), sym("r")],
                    200,
                    [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 200], sym("more_count")]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("r")], 272, 1]
            ]
        ],
        [
            sym("store-rel"),
            sym("i32"),
            [sym("i64->ptr"), sym("ch")],
            0,
            [sym("trunc"), sym("i32"), sym("h")]
        ],
        [sym("ret"), sym("wake")]
    ]], [
        sym("routine"),
        "rt_acr_uring_retire",
        [[sym("sb"), sym("i64")]],
        sym("->"),
        None,
        [sym("attrs"), sym("noguard")],
        [
            sym("let"),
            [[sym("held"), sym("i64"), 0], [sym("wake"), sym("i64"), 0]],
            [sym("call-void"), "rt_acr_uring_kick", sym("sb")],
            [
                sym("while"),
                [sym("=="), sym("held"), 0],
                [
                    sym("if"),
                    [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("sb")], 48], 0],
                    [sym("ret")]
                ],
                [
                    sym("let-mv"),
                    [[sym("_old"), sym("i64")], [sym("ok"), sym("b1")]],
                    [sym("cas"), sym("i64"), [sym("i64->ptr"), sym("sb")], 88, 0, 1],
                    [sym("if"), sym("ok"), [sym("set!"), sym("held"), 1], [sym("spin-hint")]]
                ]
            ],
            [sym("call-void"), "rt_spin_lock", sym("sb")],
            [
                sym("let"),
                [[sym("r"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 48]]],
                [
                    sym("if"),
                    [
                        sym("and"),
                        [sym("!="), sym("r"), 0],
                        [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("r")], 216], 0]
                    ],
                    [sym("set!"), sym("wake"), [sym("call"), "rt_acr_uring_migrate_locked", sym("sb"), sym("r"), 0]]
                ]
            ],
            [sym("call-void"), "rt_spin_unlock", sym("sb")],
            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("sb")], 88, 0],
            [sym("call-void"), "rt_acr_upb_accept_release", sym("sb")],
            [sym("call-void"), "rt_acr_reactor_wake_list", sym("wake")]
        ]
    ], [
        sym("routine"),
        "rt_acr_uring_bridge_locked",
        [[sym("sb"), sym("i64")], [sym("r"), sym("i64")], [sym("wake0"), sym("i64")]],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard")],
        [
            sym("let"),
            [[sym("bridge"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 176]]],
            [sym("if"), [sym("=="), sym("bridge"), 1], [sym("ret"), sym("wake0")]],
            [
                sym("let*"),
                [
                    [sym("epfd"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 8]],
                    [sym("buf"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 1024]]],
                    [sym("wake"), sym("i64"), sym("wake0")],
                    [
                        sym("n"),
                        sym("i64"),
                        [
                            sym("if"),
                            [sym("=="), sym("bridge"), 0],
                            0,
                            [sym("call"), "rt_acr_sys_epoll_pwait", sym("epfd"), sym("buf"), 64, 0, 0, 8]
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [sym(">"), sym("n"), 0],
                    [
                        sym("let-mv"),
                        [[sym("ready"), sym("i64")], [sym("info"), sym("i64")]],
                        [sym("call"), "rt_acr_reactor_dispatch_locked", sym("sb"), sym("buf"), sym("n"), sym("wake")],
                        [sym("set!"), sym("wake"), sym("ready")],
                        [
                            sym("if"),
                            [sym("!="), [sym("and"), sym("info"), 1], 0],
                            [sym("call-void"), "rt_acr_reactor_evfd_drain", sym("sb")]
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [
                        sym("!="),
                        [sym("call"), "rt_acr_uring_put_locked", sym("r"), 6, sym("epfd"), [sym("shl"), 1, 32], 0],
                        0
                    ],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("r")], 176, 1]
                ],
                [sym("ret"), sym("wake")]
            ]
        ]
    ], [
        sym("routine"),
        "rt_acr_uring_cq_ready",
        [[sym("r"), sym("i64")]],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard")],
        [
            sym("ret"),
            [
                sym("if"),
                [
                    sym("!="),
                    [
                        sym("load"),
                        sym("i32"),
                        [sym("i64->ptr"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 96]],
                        0
                    ],
                    [
                        sym("load-acq"),
                        sym("i32"),
                        [sym("i64->ptr"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 104]],
                        0
                    ]
                ],
                1,
                0
            ]
        ]
    ], [
        sym("routine"),
        "rt_acr_uring_needs_enter",
        [[sym("r"), sym("i64")]],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard")],
        [
            sym("ret"),
            [
                sym("and"),
                [
                    sym("zext"),
                    sym("i64"),
                    [
                        sym("load-acq"),
                        sym("i32"),
                        [sym("i64->ptr"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 168]],
                        0
                    ]
                ],
                6
            ]
        ]
    ]]

# Emit the GETEVENTS wait, the bounded spin and peer ring polling.
# local
def xa_acr_reactor_uring_wait_routines():
    return [[
        sym("routine"),
        "rt_acr_uring_wait",
        [[sym("r"), sym("i64")], [sym("ns"), sym("i64")]],
        sym("->"),
        None,
        [sym("attrs"), sym("noguard")],
        [sym("tailcall"), "rt_acr_uring_submit_wait", sym("r"), 0, sym("ns")]
    ], [
        sym("routine"),
        "rt_acr_uring_submit_wait",
        [[sym("r"), sym("i64")], [sym("n"), sym("i64")], [sym("ns"), sym("i64")]],
        sym("->"),
        None,
        [sym("attrs"), sym("noguard")],
        [
            sym("let"),
            [[sym("rc"), sym("i64"), 0]],
            [
                sym("if"),
                [sym(">"), sym("ns"), 0],
                [
                    sym("let"),
                    [[sym("ts"), sym("ptr"), [sym("alloca"), 16]], [sym("arg"), sym("ptr"), [sym("alloca"), 24]]],
                    [sym("store"), sym("i64"), sym("ts"), 0, [sym("sdiv"), sym("ns"), 1000000000]],
                    [sym("store"), sym("i64"), sym("ts"), 8, [sym("urem"), sym("ns"), 1000000000]],
                    [sym("store"), sym("i64"), sym("arg"), 0, 0],
                    [sym("store"), sym("i64"), sym("arg"), 8, 0],
                    [sym("store"), sym("i64"), sym("arg"), 16, [sym("ptr->i64"), sym("ts")]],
                    [
                        sym("set!"),
                        sym("rc"),
                        [sym("call"), "rt_acr_uring_enter", sym("r"), sym("n"), 1, 9, [sym("ptr->i64"), sym("arg")], 24]
                    ]
                ],
                [
                    sym("set!"),
                    sym("rc"),
                    [
                        sym("call"),
                        "rt_acr_uring_enter",
                        sym("r"),
                        sym("n"),
                        [sym("if"), [sym("=="), sym("ns"), 0], 0, 1],
                        1,
                        0,
                        0
                    ]
                ]
            ],
            [
                sym("if"),
                [
                    sym("and"),
                    [sym("<"), sym("rc"), 0],
                    [sym("!="), sym("rc"), -4],
                    [sym("!="), sym("rc"), -62],
                    [sym("!="), sym("rc"), -11],
                    [sym("!="), sym("rc"), -16]
                ],
                [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("r")], 216, 1]
            ]
        ]
    ], [
        sym("routine"),
        "rt_acr_uring_handoff_locked",
        [[sym("sb"), sym("i64")]],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard")],
        [
            sym("if"),
            [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 64], 0],
            [sym("ret"), 0]
        ],
        [
            sym("let"),
            [[sym("r"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 48]]],
            [
                sym("ret"),
                [
                    sym("if"),
                    [sym("=="), sym("r"), 0],
                    0,
                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 4112]
                ]
            ]
        ]
    ], [
        sym("routine"),
        "rt_acr_uring_batch_wait_locked",
        [[sym("sb"), sym("i64")], [sym("r"), sym("i64")], [sym("n"), sym("i64")], [sym("ns"), sym("i64")]],
        sym("->"),
        None,
        [sym("attrs"), sym("noguard")],
        [
            sym("store"),
            sym("i64"),
            [sym("i64->ptr"), sym("r")],
            4160,
            [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 4160], 1]
        ],
        [
            sym("store"),
            sym("i64"),
            [sym("i64->ptr"), sym("r")],
            4168,
            [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 4168], sym("n")]
        ],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("r")], 4112, 1],
        [sym("call-void"), "rt_spin_unlock", sym("sb")],
        [
            sym("call-void"),
            "rt_acr_uring_submit_wait",
            sym("r"),
            sym("n"),
            [
                sym("if"),
                [sym("or"), [sym("<"), sym("ns"), 0], [sym(">"), sym("ns"), 1000000]],
                1000000,
                sym("ns")
            ]
        ],
        [
            sym("let"),
            [[sym("left"), sym("i64"), [sym("call"), "rt_acr_uring_pending", sym("r")]]],
            [
                sym("if"),
                [
                    sym("and"),
                    [sym("!="), sym("left"), 0],
                    [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("r")], 216], 0]
                ],
                [sym("call-void"), "rt_acr_uring_submit_wait", sym("r"), sym("left"), 0]
            ]
        ],
        [sym("call-void"), "rt_spin_lock", sym("sb")],
        [
            sym("if"),
            [sym("!="), [sym("call"), "rt_acr_uring_pending", sym("r")], 0],
            [
                sym("progn"),
                [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("r")], 216, 1],
                [sym("call-void"), "rt_acr_p3_discard_sq", sym("r")],
                [
                    sym("store-rel"),
                    sym("i32"),
                    [sym("i64->ptr"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 64]],
                    0,
                    [
                        sym("load-acq"),
                        sym("i32"),
                        [sym("i64->ptr"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 56]],
                        0
                    ]
                ]
            ]
        ],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("r")], 4112, 0]
    ], [
        sym("routine"),
        "rt_acr_uring_spin",
        [[sym("r"), sym("i64")], [sym("ns"), sym("i64")]],
        sym("->"),
        None,
        [sym("attrs"), sym("noguard")],
        [
            sym("if"),
            [
                sym("or"),
                [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 272], 0],
                [sym("and"), [sym(">="), sym("ns"), 0], [sym("<"), sym("ns"), 50000]]
            ],
            [sym("ret")]
        ],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("r")], 272, 0],
        [
            sym("let"),
            [
                [
                    sym("ch"),
                    sym("ptr"),
                    [sym("i64->ptr"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 96]]
                ],
                [
                    sym("ct"),
                    sym("ptr"),
                    [sym("i64->ptr"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 104]]
                ],
                [
                    sym("sqf"),
                    sym("ptr"),
                    [sym("i64->ptr"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 168]]
                ],
                [sym("i"), sym("i64"), 0]
            ],
            [
                sym("while"),
                [
                    sym("and"),
                    [sym("<"), sym("i"), 8],
                    [sym("=="), [sym("load"), sym("i32"), sym("ch"), 0], [sym("load-acq"), sym("i32"), sym("ct"), 0]],
                    [
                        sym("=="),
                        [sym("and"), [sym("zext"), sym("i64"), [sym("load-acq"), sym("i32"), sym("sqf"), 0]], 6],
                        0
                    ]
                ],
                [sym("spin-hint")],
                [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
            ]
        ]
    ], [sym("routine"), "rt_acr_uring_peer_locked", [[sym("sb"), sym("i64")], [sym("r"), sym("i64")]], sym("->"), [sym("i64")], [sym("attrs"), sym("noguard")], [
        sym("let"),
        [
            [sym("wake"), sym("i64"), 0],
            [
                sym("raw"),
                sym("i64"),
                [sym("if"), [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 176], 1], 0, 1]
            ]
        ],
        [
            sym("let*"),
            [
                [sym("whd"), sym("i64"), [sym("+"), sym("sb"), 24]],
                [sym("cursor"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 280]],
                [
                    sym("w"),
                    sym("i64"),
                    [
                        sym("if"),
                        [sym("=="), sym("cursor"), 0],
                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("whd")], 0],
                        sym("cursor")
                    ]
                ],
                [sym("pfds"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 512]]],
                [sym("waiters"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 512]]],
                [sym("ts"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 16]]],
                [sym("n"), sym("i64"), 0],
                [sym("visited"), sym("i64"), 0]
            ],
            [
                sym("while"),
                [sym("and"), [sym("!="), sym("w"), 0], [sym("<"), sym("visited"), 64]],
                [
                    sym("let"),
                    [[sym("kind"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 112]]],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("=="), sym("kind"), 2],
                            [sym("=="), sym("kind"), 6],
                            [
                                sym("and"),
                                [sym("=="), sym("kind"), 8],
                                [
                                    sym("!="),
                                    [
                                        sym("call"),
                                        "rt_acr_udp_peer_p",
                                        sym("r"),
                                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 16]
                                    ],
                                    0
                                ]
                            ]
                        ],
                        [
                            sym("let"),
                            [
                                [sym("off"), sym("i64"), [sym("shl"), sym("n"), 3]],
                                [
                                    sym("em"),
                                    sym("i64"),
                                    [
                                        sym("if"),
                                        [sym("=="), sym("kind"), 2],
                                        [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 24], 65535],
                                        1
                                    ]
                                ]
                            ],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("waiters")], sym("off"), sym("w")],
                            [
                                sym("store"),
                                sym("i64"),
                                [sym("i64->ptr"), sym("pfds")],
                                sym("off"),
                                [
                                    sym("or"),
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 16],
                                    [
                                        sym("shl"),
                                        [
                                            sym("or"),
                                            sym("em"),
                                            [
                                                sym("if"),
                                                [sym("and"), [sym("=="), sym("kind"), 2], [sym("!="), [sym("and"), sym("em"), 1], 0]],
                                                8192,
                                                0
                                            ]
                                        ],
                                        32
                                    ]
                                ]
                            ],
                            [sym("set!"), sym("n"), [sym("+"), sym("n"), 1]]
                        ],
                        [sym("set!"), sym("raw"), 1]
                    ]
                ],
                [sym("set!"), sym("w"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 0]],
                [sym("set!"), sym("visited"), [sym("+"), sym("visited"), 1]]
            ],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("r")], 280, sym("w")],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ts")], 0, 0],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ts")], 8, 0],
            [
                sym("if"),
                [
                    sym("and"),
                    [sym("!="), sym("n"), 0],
                    [sym(">"), [sym("sys"), sym("ppoll"), sym("pfds"), sym("n"), sym("ts"), 0, 8], 0]
                ],
                [
                    sym("let"),
                    [[sym("i"), sym("i64"), 0]],
                    [
                        sym("while"),
                        [sym("<"), sym("i"), sym("n")],
                        [
                            sym("let"),
                            [
                                [
                                    sym("rev"),
                                    sym("i64"),
                                    [
                                        sym("zext"),
                                        sym("i64"),
                                        [sym("load"), sym("i16"), [sym("i64->ptr"), sym("pfds")], [sym("+"), [sym("shl"), sym("i"), 3], 6]]
                                    ]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("!="), sym("rev"), 0],
                                [
                                    sym("let"),
                                    [
                                        [
                                            sym("ready"),
                                            sym("i64"),
                                            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("waiters")], [sym("shl"), sym("i"), 3]]
                                        ]
                                    ],
                                    [sym("call-void"), "rt_acr_reactor_unlink_locked", sym("whd"), sym("ready")],
                                    [sym("call-void"), "rt_acr_uring_writer_left_locked", sym("sb"), sym("ready")],
                                    [
                                        sym("if"),
                                        [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ready")], 112], 8],
                                        [
                                            sym("call-void"),
                                            "rt_acr_udp_peer_fallback",
                                            sym("sb"),
                                            sym("r"),
                                            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ready")], 16],
                                            [sym("-"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ready")], 64], 1]
                                        ]
                                    ],
                                    [
                                        sym("store"),
                                        sym("i64"),
                                        [sym("i64->ptr"), sym("ready")],
                                        48,
                                        [
                                            sym("if"),
                                            [
                                                sym("or"),
                                                [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ready")], 112], 6],
                                                [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ready")], 112], 8]
                                            ],
                                            [sym("if"), [sym("!="), [sym("and"), sym("rev"), 1], 0], -1000, -9],
                                            [sym("if"), [sym("!="), [sym("and"), sym("rev"), 32], 0], -9, sym("rev")]
                                        ]
                                    ],
                                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ready")], 0, sym("wake")],
                                    [sym("set!"), sym("wake"), sym("ready")]
                                ]
                            ]
                        ],
                        [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                    ]
                ]
            ]
        ],
        [
            sym("if"),
            [sym("!="), sym("raw"), 0],
            [
                sym("let*"),
                [
                    [sym("buf"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 1024]]],
                    [
                        sym("n"),
                        sym("i64"),
                        [
                            sym("call"),
                            "rt_acr_sys_epoll_pwait",
                            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 8],
                            sym("buf"),
                            64,
                            0,
                            0,
                            8
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [sym(">"), sym("n"), 0],
                    [
                        sym("let-mv"),
                        [[sym("ready"), sym("i64")], [sym("_info"), sym("i64")]],
                        [sym("call"), "rt_acr_reactor_dispatch_locked", sym("sb"), sym("buf"), sym("n"), sym("wake")],
                        [sym("set!"), sym("wake"), sym("ready")]
                    ]
                ]
            ]
        ],
        [sym("ret"), sym("wake")]
    ]]]

# Emit hit-adaptive zero-syscall micro-recheck for active green actors parking on an inline io_uring shard.
# local
def xa_acr_reactor_uring_repoll_routines():
    return [
        [
            sym("routine"),
            "rt_acr_uring_repoll",
            [[sym("w"), sym("i64")], [sym("r"), sym("i64")], [sym("self_act"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("stc"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 48]],
                    [
                        sym("bud"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc"), 128088]], 0]
                    ]
                ],
                [
                    sym("if"),
                    [sym("<="), sym("bud"), 0],
                    [
                        sym("let"),
                        [
                            [
                                sym("pc"),
                                sym("i64"),
                                [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc"), 128096]], 0], 1]
                            ]
                        ],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc"), 128096]], 0, sym("pc")],
                        [sym("if"), [sym("!="), [sym("and"), sym("pc"), 15], 0], [sym("ret"), 0]],
                        [sym("set!"), sym("bud"), 2]
                    ]
                ],
                [
                    sym("let"),
                    [
                        [
                            sym("ch"),
                            sym("ptr"),
                            [sym("i64->ptr"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 96]]
                        ],
                        [
                            sym("ct"),
                            sym("ptr"),
                            [sym("i64->ptr"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 104]]
                        ],
                        [
                            sym("sqf"),
                            sym("ptr"),
                            [sym("i64->ptr"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 168]]
                        ],
                        [sym("round"), sym("i64"), 0]
                    ],
                    [
                        sym("while"),
                        [sym("<"), sym("round"), sym("bud")],
                        [
                            sym("impl"),
                            [
                                sym("acr-lib"),
                                [
                                    sym("if"),
                                    [
                                        sym("!="),
                                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_lib_stopping"]], 0],
                                        0
                                    ],
                                    [sym("ret"), 0]
                                ]
                            ]
                        ],
                        [
                            sym("let"),
                            [[sym("s"), sym("i64"), 0]],
                            [
                                sym("while"),
                                [sym("<"), sym("s"), 24],
                                [
                                    sym("if"),
                                    [
                                        sym("or"),
                                        [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("w")], 8], 0],
                                        [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("w")], 80], 0],
                                        [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc"), 130304]], 0], 0],
                                        [
                                            sym(">"),
                                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc"), 128064]], 0],
                                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc"), 128072]], 0]
                                        ],
                                        [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("self_act")], 216], 0],
                                        [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("self_act")], 192], 2]
                                    ],
                                    [sym("ret"), 0]
                                ],
                                [
                                    sym("let"),
                                    [
                                        [
                                            sym("cqr"),
                                            sym("i64"),
                                            [
                                                sym("if"),
                                                [sym("!="), [sym("load"), sym("i32"), sym("ch"), 0], [sym("load-acq"), sym("i32"), sym("ct"), 0]],
                                                1,
                                                0
                                            ]
                                        ],
                                        [
                                            sym("ne"),
                                            sym("i64"),
                                            [sym("and"), [sym("zext"), sym("i64"), [sym("load-acq"), sym("i32"), sym("sqf"), 0]], 6]
                                        ]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("or"), [sym("!="), sym("cqr"), 0], [sym("!="), sym("ne"), 0]],
                                        [
                                            sym("progn"),
                                            [
                                                sym("store"),
                                                sym("i64"),
                                                [sym("i64->ptr"), [sym("+"), sym("stc"), 128088]],
                                                0,
                                                [sym("if"), [sym("<"), sym("bud"), 3], [sym("+"), sym("bud"), 1], 3]
                                            ],
                                            [sym("if"), [sym("=="), sym("cqr"), 0], [sym("call-void"), "rt_acr_uring_wait", sym("r"), 0]],
                                            [sym("ret"), 1]
                                        ]
                                    ]
                                ],
                                [sym("spin-hint")],
                                [sym("spin-hint")],
                                [sym("spin-hint")],
                                [sym("spin-hint")],
                                [sym("set!"), sym("s"), [sym("+"), sym("s"), 1]]
                            ]
                        ],
                        [sym("set!"), sym("round"), [sym("+"), sym("round"), 1]]
                    ]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc"), 128088]], 0, 0],
                [sym("ret"), 0]
            ]
        ]
    ]

# Emit the worker inline poll, cancel slots, SQE fill and waiter token lookup.
# local
def xa_acr_reactor_uring_inline_routines():
    return [[sym("routine"), "rt_acr_uring_inline_poll", [[sym("sb"), sym("i64")], [sym("r"), sym("i64")], [sym("ns"), sym("i64")], [sym("own"), sym("i64")]], sym("->"), [sym("i64")], [sym("attrs"), sym("noguard")], [
        sym("let"),
        [
            [sym("wake"), sym("i64"), 0],
            [sym("may_wait"), sym("i64"), sym("ns")],
            [sym("pass"), sym("i64"), 0]
        ],
        [
            sym("if"),
            [
                sym("and"),
                [sym("!="), sym("own"), 0],
                [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 176], 1],
                [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("r")], 392], 0],
                [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("r")], 312], 0],
                [
                    sym("or"),
                    [sym("=="), sym("ns"), 0],
                    [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("r")], 4200], 0]
                ],
                [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("r")], 216], 0],
                [
                    sym("=="),
                    [
                        sym("load-acq"),
                        sym("i32"),
                        [sym("i64->ptr"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 136]],
                        0
                    ],
                    [sym("trunc"), sym("i32"), 0]
                ],
                [sym("=="), [sym("call"), "rt_acr_uring_cq_ready", sym("r")], 0]
            ],
            [
                sym("progn"),
                [sym("if"), [sym("!="), sym("ns"), 0], [sym("call-void"), "rt_acr_uring_spin", sym("r"), sym("ns")]],
                [
                    sym("if"),
                    [
                        sym("and"),
                        [sym("=="), [sym("call"), "rt_acr_uring_cq_ready", sym("r")], 0],
                        [sym("!="), [sym("call"), "rt_acr_uring_needs_enter", sym("r")], 0]
                    ],
                    [sym("call-void"), "rt_acr_uring_wait", sym("r"), 0]
                ],
                [
                    sym("if"),
                    [sym("=="), [sym("call"), "rt_acr_uring_cq_ready", sym("r")], 0],
                    [
                        sym("if"),
                        [sym("!="), sym("ns"), 0],
                        [sym("call-void"), "rt_acr_uring_wait", sym("r"), sym("ns")],
                        [sym("ret"), 0]
                    ]
                ],
                [
                    sym("if"),
                    [
                        sym("and"),
                        [sym("=="), [sym("call"), "rt_acr_uring_cq_ready", sym("r")], 0],
                        [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("r")], 216], 0],
                        [
                            sym("=="),
                            [
                                sym("load-acq"),
                                sym("i32"),
                                [sym("i64->ptr"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 136]],
                                0
                            ],
                            [sym("trunc"), sym("i32"), 0]
                        ]
                    ],
                    [sym("ret"), 0]
                ],
                [sym("set!"), sym("may_wait"), 0]
            ]
        ],
        [
            sym("while"),
            [sym("<"), sym("pass"), 2],
            [sym("call-void"), "rt_spin_lock", sym("sb")],
            [
                sym("if"),
                [sym("!="), [sym("call"), "rt_acr_uring_cq_ready", sym("r")], 0],
                [
                    sym("set!"),
                    sym("wake"),
                    [sym("call"), "rt_acr_uring_harvest_locked", sym("sb"), sym("r"), sym("wake")]
                ]
            ],
            [
                sym("if"),
                [
                    sym("and"),
                    [sym("!="), sym("own"), 0],
                    [sym("!="), sym("may_wait"), 0],
                    [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("r")], 216], 0]
                ],
                [sym("call-void"), "rt_acr_upb_accept_idle_locked", sym("sb"), sym("r")]
            ],
            [
                sym("if"),
                [
                    sym("and"),
                    [sym("!="), sym("own"), 0],
                    [sym("!="), sym("pass"), 0],
                    [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 4184], 0],
                    [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 392], 0]
                ],
                [sym("call"), "rt_acr_uring_submit_locked", sym("sb"), sym("r")]
            ],
            [
                sym("if"),
                [
                    sym("and"),
                    [sym("!="), sym("own"), 0],
                    [sym("=="), sym("pass"), 0],
                    [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("r")], 216], 0],
                    [sym(">="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 160], 0],
                    [sym("!="), [sym("call"), "rt_acr_uring_enable_locked", sym("r")], 0]
                ],
                [
                    sym("let*"),
                    [
                        [sym("bridge"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 176]],
                        [sym("queued"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 392]]
                    ],
                    [sym("if"), [sym("=="), sym("bridge"), 2], [sym("set!"), sym("may_wait"), 0]],
                    [
                        sym("if"),
                        [sym("!="), sym("bridge"), 1],
                        [
                            sym("set!"),
                            sym("wake"),
                            [sym("call"), "rt_acr_uring_bridge_locked", sym("sb"), sym("r"), sym("wake")]
                        ]
                    ],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("!="), sym("queued"), 0],
                            [sym("!="), sym("bridge"), 1],
                            [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 312], 0]
                        ],
                        [sym("call"), "rt_acr_uring_poll_submit_locked", sym("sb"), sym("r")]
                    ],
                    [
                        sym("let"),
                        [[sym("n"), sym("i64"), [sym("call"), "rt_acr_uring_pending", sym("r")]]],
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym("!="), sym("n"), 0],
                                [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("r")], 216], 0]
                            ],
                            [
                                sym("progn"),
                                [
                                    sym("call-void"),
                                    "rt_acr_uring_batch_wait_locked",
                                    sym("sb"),
                                    sym("r"),
                                    sym("n"),
                                    [sym("if"), [sym("=="), sym("wake"), 0], sym("may_wait"), 0]
                                ],
                                [sym("set!"), sym("may_wait"), 0],
                                [sym("set!"), sym("pass"), 1]
                            ]
                        ]
                    ],
                    [
                        sym("if"),
                        [
                            sym("and"),
                            [sym("!="), [sym("call"), "rt_acr_uring_cq_ready", sym("r")], 0],
                            [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("r")], 216], 0]
                        ],
                        [
                            sym("progn"),
                            [
                                sym("set!"),
                                sym("wake"),
                                [sym("call"), "rt_acr_uring_harvest_locked", sym("sb"), sym("r"), sym("wake")]
                            ],
                            [
                                sym("if"),
                                [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 176], 2],
                                [sym("set!"), sym("may_wait"), 0]
                            ],
                            [
                                sym("if"),
                                [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("r")], 392], 0],
                                [sym("call"), "rt_acr_uring_submit_locked", sym("sb"), sym("r")]
                            ],
                            [
                                sym("if"),
                                [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("r")], 392], 0],
                                [sym("set!"), sym("may_wait"), 0]
                            ]
                        ]
                    ]
                ]
            ],
            [
                sym("if"),
                [
                    sym("or"),
                    [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("r")], 216], 0],
                    [sym("<"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 160], 0],
                    [
                        sym("!="),
                        [
                            sym("load-acq"),
                            sym("i32"),
                            [sym("i64->ptr"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 136]],
                            0
                        ],
                        [sym("trunc"), sym("i32"), 0]
                    ]
                ],
                [
                    sym("progn"),
                    [
                        sym("set!"),
                        sym("wake"),
                        [sym("call"), "rt_acr_uring_migrate_locked", sym("sb"), sym("r"), sym("wake")]
                    ],
                    [sym("call-void"), "rt_spin_unlock", sym("sb")],
                    [sym("ret"), sym("wake")]
                ]
            ],
            [
                sym("if"),
                [
                    sym("and"),
                    [sym("=="), sym("own"), 0],
                    [sym("=="), sym("wake"), 0],
                    [sym(">"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 32], 0]
                ],
                [sym("set!"), sym("wake"), [sym("call"), "rt_acr_uring_peer_locked", sym("sb"), sym("r")]]
            ],
            [sym("call-void"), "rt_spin_unlock", sym("sb")],
            [
                sym("if"),
                [
                    sym("or"),
                    [sym("=="), sym("own"), 0],
                    [sym("!="), sym("pass"), 0],
                    [
                        sym("and"),
                        [sym("!="), sym("wake"), 0],
                        [sym("=="), [sym("call"), "rt_acr_uring_needs_enter", sym("r")], 0]
                    ]
                ],
                [sym("ret"), sym("wake")]
            ],
            [sym("if"), [sym("!="), sym("wake"), 0], [sym("set!"), sym("may_wait"), 0]],
            [
                sym("if"),
                [
                    sym("and"),
                    [sym("=="), [sym("call"), "rt_acr_uring_cq_ready", sym("r")], 0],
                    [sym("!="), [sym("call"), "rt_acr_uring_needs_enter", sym("r")], 0]
                ],
                [sym("call-void"), "rt_acr_uring_wait", sym("r"), 0]
            ],
            [
                sym("if"),
                [sym("=="), [sym("call"), "rt_acr_uring_cq_ready", sym("r")], 0],
                [
                    sym("if"),
                    [sym("!="), sym("may_wait"), 0],
                    [sym("call-void"), "rt_acr_uring_wait", sym("r"), sym("may_wait")],
                    [sym("ret"), sym("wake")]
                ]
            ],
            [sym("set!"), sym("pass"), 1]
        ],
        [sym("ret"), sym("wake")]
    ]]]

# Emit cancel slot lookup, SQE encoding and waiter token allocation.
# local
def xa_acr_reactor_uring_token_routines():
    return [
        [
            sym("routine"),
            "rt_acr_uring_cancel_slot",
            [[sym("r"), sym("i64")], [sym("id"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("slot"), sym("i64"), [sym("+"), sym("r"), 144]]],
                [
                    sym("while"),
                    [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("slot")], 0], 0],
                    [
                        sym("let"),
                        [[sym("w"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("slot")], 0]]],
                        [
                            sym("if"),
                            [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 104], sym("id")],
                            [sym("ret"), sym("slot")]
                        ],
                        [sym("set!"), sym("slot"), sym("w")]
                    ]
                ],
                [sym("ret"), 0]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_uring_cancel_done",
            [[sym("slot"), sym("i64")], [sym("clear"), sym("i64")], [sym("wake"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("w"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("slot")], 0]],
                    [
                        sym("state"),
                        sym("i64"),
                        [
                            sym("and"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 72],
                            [sym("xor"), sym("clear"), -1]
                        ]
                    ]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 72, sym("state")],
                [sym("if"), [sym("!="), sym("state"), 0], [sym("ret"), sym("wake")]],
                [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), sym("slot")],
                    0,
                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 0]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 0, sym("wake")],
                [sym("ret"), sym("w")]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_uring_sqe",
            [
                [sym("r"), sym("i64")],
                [sym("tail"), sym("i64")],
                [sym("op"), sym("i64")],
                [sym("fd"), sym("i64")],
                [sym("arg"), sym("i64")],
                [sym("id"), sym("i64")]
            ],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [
                        sym("slot"),
                        sym("i64"),
                        [sym("and"), sym("tail"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 80]]
                    ],
                    [
                        sym("p"),
                        sym("ptr"),
                        [
                            sym("i64->ptr"),
                            [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 24], [sym("shl"), sym("slot"), 6]]
                        ]
                    ],
                    [
                        sym("arr"),
                        sym("ptr"),
                        [
                            sym("i64->ptr"),
                            [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 72], [sym("shl"), sym("slot"), 2]]
                        ]
                    ]
                ],
                [
                    sym("store"),
                    sym("i64"),
                    sym("p"),
                    0,
                    [
                        sym("or"),
                        [
                            sym("if"),
                            [sym("=="), sym("op"), 13],
                            [sym("or"), sym("op"), [sym("shl"), sym("arg"), 16]],
                            sym("op")
                        ],
                        [sym("shl"), sym("fd"), 32]
                    ]
                ],
                [sym("store"), sym("i64"), sym("p"), 8, 0],
                [
                    sym("store"),
                    sym("i64"),
                    sym("p"),
                    16,
                    [sym("if"), [sym("or"), [sym("=="), sym("op"), 7], [sym("=="), sym("op"), 14]], sym("arg"), 0]
                ],
                [
                    sym("store"),
                    sym("i64"),
                    sym("p"),
                    24,
                    [
                        sym("if"),
                        [sym("=="), sym("op"), 13],
                        [sym("shl"), 526336, 32],
                        [sym("if"), [sym("=="), sym("op"), 6], sym("arg"), 0]
                    ]
                ],
                [sym("store"), sym("i64"), sym("p"), 32, sym("id")],
                [sym("store"), sym("i64"), sym("p"), 40, 0],
                [sym("store"), sym("i64"), sym("p"), 48, 0],
                [sym("store"), sym("i64"), sym("p"), 56, 0],
                [sym("store"), sym("i32"), sym("arr"), 0, [sym("trunc"), sym("i32"), sym("slot")]]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_uring_find_locked",
            [[sym("whd"), sym("i64")], [sym("id"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("fd"), sym("i64"), [sym("-"), [sym("and"), sym("id"), 4294967295], 1]]],
                [
                    sym("if"),
                    [sym("!="), [sym("call"), "rt_acr_reactor_shard_ptr", sym("fd")], [sym("-"), sym("whd"), 24]],
                    [sym("ret"), 0]
                ],
                [
                    sym("let-mv"),
                    [[sym("c0"), sym("i64")], [sym("noff"), sym("i64")]],
                    [sym("call"), "rt_acr_reactor_fd_iter", sym("whd"), sym("fd")],
                    [
                        sym("let"),
                        [[sym("w"), sym("i64"), sym("c0")]],
                        [
                            sym("while"),
                            [sym("!="), sym("w"), 0],
                            [
                                sym("if"),
                                [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 104], sym("id")],
                                [sym("ret"), sym("w")]
                            ],
                            [
                                sym("set!"),
                                sym("w"),
                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("w"), sym("noff")]], 0]
                            ]
                        ]
                    ]
                ],
                [sym("ret"), 0]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_uring_token_locked",
            [[sym("sb"), sym("i64")], [sym("r"), sym("i64")], [sym("fd"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("gen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 128]]],
                [
                    sym("while"),
                    [sym("=="), 1, 1],
                    [sym("set!"), sym("gen"), [sym("+"), sym("gen"), 1]],
                    [
                        sym("if"),
                        [sym(">"), sym("gen"), 2147483646],
                        [
                            sym("progn"),
                            [sym("set!"), sym("gen"), 1],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("r")], 152, 1]
                        ]
                    ],
                    [
                        sym("let"),
                        [[sym("token"), sym("i64"), [sym("or"), [sym("shl"), sym("gen"), 32], [sym("+"), sym("fd"), 1]]]],
                        [
                            sym("if"),
                            [
                                sym("or"),
                                [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 152], 0],
                                [
                                    sym("and"),
                                    [sym("=="), [sym("call"), "rt_acr_uring_find_locked", [sym("+"), sym("sb"), 24], sym("token")], 0],
                                    [sym("=="), [sym("call"), "rt_acr_uring_cancel_slot", sym("r"), [sym("xor"), sym("token"), -1]], 0]
                                ]
                            ],
                            [
                                sym("progn"),
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("r")], 128, sym("gen")],
                                [sym("ret"), sym("token")]
                            ]
                        ]
                    ]
                ],
                [sym("ret"), 0]
            ]
        ]
    ]

# Emit deferred relative-timeout arming and shard deadline expiry under the shard lock.
# local
def xa_acr_reactor_expire_routines():
    return [
        [
            sym("routine"),
            "rt_acr_reactor_arm_rel_locked",
            [[sym("sb"), sym("i64")], [sym("now"), sym("i64")], [sym("wake0"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("store-rel"),
                sym("i64"),
                [sym("i64->ptr"), sym("sb")],
                80,
                [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 80], -3]
            ],
            [
                sym("let"),
                [
                    [sym("whd"), sym("i64"), [sym("+"), sym("sb"), 24]],
                    [sym("cur"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("sb"), 24]], 0]],
                    [sym("wake"), sym("i64"), sym("wake0")]
                ],
                [
                    sym("while"),
                    [sym("!="), sym("cur"), 0],
                    [
                        sym("let"),
                        [
                            [sym("nxt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0]],
                            [sym("tns"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 144]]
                        ],
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym("!="), sym("tns"), 0],
                                [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 88], 0]
                            ],
                            [
                                sym("if"),
                                [sym("<"), sym("now"), 4611686018427387904],
                                [
                                    sym("progn"),
                                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cur")], 32, [sym("+"), sym("now"), sym("tns")]],
                                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cur")], 144, 0],
                                    [
                                        sym("if"),
                                        [sym("<"), [sym("call"), "rt_acr_reactor_heap_push", sym("sb"), sym("cur")], 0],
                                        [
                                            sym("progn"),
                                            [sym("call-void"), "rt_acr_reactor_unlink_locked", sym("whd"), sym("cur")],
                                            [
                                                sym("if"),
                                                [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 112], 2],
                                                [sym("call-void"), "rt_acr_uring_writer_left_locked", sym("sb"), sym("cur")]
                                            ],
                                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cur")], 48, 0],
                                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0, sym("wake")],
                                            [sym("set!"), sym("wake"), sym("cur")]
                                        ]
                                    ]
                                ],
                                [
                                    sym("progn"),
                                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cur")], 144, 0],
                                    [sym("call-void"), "rt_acr_reactor_unlink_locked", sym("whd"), sym("cur")],
                                    [
                                        sym("if"),
                                        [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 112], 2],
                                        [sym("call-void"), "rt_acr_uring_writer_left_locked", sym("sb"), sym("cur")]
                                    ],
                                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cur")], 48, 0],
                                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0, sym("wake")],
                                    [sym("set!"), sym("wake"), sym("cur")]
                                ]
                            ]
                        ],
                        [sym("set!"), sym("cur"), sym("nxt")]
                    ]
                ],
                [sym("ret"), sym("wake")]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_reactor_expire_locked",
            [[sym("sb"), sym("i64")], [sym("now"), sym("i64")], [sym("wake0"), sym("i64")]],
            sym("->"),
            [sym("i64"), sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [
                        sym("hint"),
                        sym("i64"),
                        [sym("if"), [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 64], 0], 32, 40]
                    ],
                    [sym("whd"), sym("i64"), [sym("+"), sym("sb"), 24]],
                    [
                        sym("wake"),
                        sym("i64"),
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 64], 0],
                                [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 80], 2], 0]
                            ],
                            [sym("call"), "rt_acr_reactor_arm_rel_locked", sym("sb"), sym("now"), sym("wake0")],
                            sym("wake0")
                        ]
                    ],
                    [sym("hp"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 96]],
                    [sym("cnt"), sym("i64"), 0]
                ],
                [
                    sym("while"),
                    [sym(">"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 104], 0],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym(">="), sym("cnt"), 256],
                            [sym(">"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("hp")], 0], sym("now")]
                        ],
                        [sym("break")]
                    ],
                    [
                        sym("let"),
                        [[sym("w"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("hp")], 8]]],
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 144], 0],
                                [sym("<"), sym("now"), 4611686018427387904]
                            ],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("adl"),
                                        sym("i64"),
                                        [sym("+"), sym("now"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 144]]
                                    ]
                                ],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 32, sym("adl")],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 144, 0],
                                [
                                    sym("call-void"),
                                    "rt_acr_reactor_heap_down",
                                    sym("hp"),
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 104],
                                    0,
                                    sym("adl"),
                                    sym("w")
                                ],
                                [sym("set!"), sym("cnt"), [sym("+"), sym("cnt"), 1]],
                                [sym("continue")]
                            ]
                        ],
                        [sym("call-void"), "rt_acr_reactor_unlink_locked", sym("whd"), sym("w")],
                        [
                            sym("if"),
                            [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 112], 2],
                            [sym("call-void"), "rt_acr_uring_writer_left_locked", sym("sb"), sym("w")]
                        ],
                        [
                            sym("if"),
                            [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 112], 8],
                            [
                                sym("call-void"),
                                "rt_acr_udp_wait_cancelled",
                                sym("sb"),
                                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 16]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 112], 1], 0],
                            [sym("call-void"), "rt_acr_uring_cancel_locked", sym("sb"), sym("w"), 0],
                            [
                                sym("let"),
                                [[sym("fd"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 16]]],
                                [
                                    sym("if"),
                                    [
                                        sym("and"),
                                        [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 112], 0],
                                        [sym("=="), [sym("call"), "rt_acr_reactor_fd_et_locked", sym("fd")], 0]
                                    ],
                                    [
                                        sym("call-void"),
                                        "rt_acr_reactor_rearm_or_del_locked",
                                        sym("whd"),
                                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 8],
                                        sym("fd")
                                    ]
                                ],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 48, 0],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 0, sym("wake")],
                                [sym("set!"), sym("wake"), sym("w")]
                            ]
                        ]
                    ],
                    [sym("set!"), sym("cnt"), [sym("+"), sym("cnt"), 1]]
                ],
                [
                    sym("let"),
                    [
                        [
                            sym("next"),
                            sym("i64"),
                            [
                                sym("if"),
                                [sym(">"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 104], 0],
                                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("hp")], 0],
                                0
                            ]
                        ]
                    ],
                    [
                        sym("store-rel"),
                        sym("i64"),
                        [sym("i64->ptr"), [sym("+"), sym("sb"), sym("hint")]],
                        0,
                        sym("next")
                    ],
                    [sym("ret"), sym("next"), sym("wake")]
                ]
            ]
        ]
    ]

# Emit SQ staging of parked waiters and ring failure fallback under the shard lock.
# local
def xa_acr_reactor_uring_stage_routines():
    return [
        [
            sym("routine"),
            "rt_acr_uring_stage_locked",
            [
                [sym("sb"), sym("i64")],
                [sym("r"), sym("i64")],
                [sym("tail0"), sym("i64")],
                [sym("arm"), sym("i64")],
                [sym("wake0"), sym("i64")]
            ],
            sym("->"),
            [sym("i64"), sym("i64"), sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("tail"), sym("i64"), sym("tail0")],
                    [sym("wake"), sym("i64"), sym("wake0")],
                    [sym("left"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 88]]
                ],
                [
                    sym("if"),
                    [sym("!="), sym("arm"), 0],
                    [
                        sym("progn"),
                        [
                            sym("call-void"),
                            "rt_acr_uring_sqe",
                            sym("r"),
                            sym("tail"),
                            6,
                            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 8],
                            [sym("shl"), 1, 32],
                            0
                        ],
                        [sym("set!"), sym("tail"), [sym("+"), sym("tail"), 1]],
                        [sym("set!"), sym("left"), [sym("-"), sym("left"), 1]]
                    ]
                ],
                [
                    sym("while"),
                    [sym(">"), sym("left"), 0],
                    [
                        sym("let"),
                        [[sym("w"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 48]]],
                        [sym("if"), [sym("=="), sym("w"), 0], [sym("break")]],
                        [
                            sym("let*"),
                            [
                                [sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 96]],
                                [sym("id"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 104]]
                            ],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sb")], 48, sym("n")],
                            [
                                sym("if"),
                                [sym("=="), sym("n"), 0],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sb")], 56, 0]
                            ],
                            [
                                sym("if"),
                                [sym("<"), sym("id"), 0],
                                [
                                    sym("if"),
                                    [sym("=="), sym("id"), -1],
                                    [
                                        sym("progn"),
                                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 0, sym("wake")],
                                        [sym("set!"), sym("wake"), sym("w")]
                                    ],
                                    [
                                        sym("let"),
                                        [[sym("slot"), sym("i64"), [sym("call"), "rt_acr_uring_cancel_slot", sym("r"), sym("id")]]],
                                        [
                                            sym("if"),
                                            [sym("=="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 72], 1], 0],
                                            [sym("set!"), sym("wake"), [sym("call"), "rt_acr_uring_cancel_done", sym("slot"), 6, sym("wake")]],
                                            [
                                                sym("progn"),
                                                [
                                                    sym("call-void"),
                                                    "rt_acr_uring_sqe",
                                                    sym("r"),
                                                    sym("tail"),
                                                    7,
                                                    -1,
                                                    [sym("xor"), sym("id"), -1],
                                                    sym("id")
                                                ],
                                                [sym("set!"), sym("tail"), [sym("+"), sym("tail"), 1]],
                                                [sym("set!"), sym("left"), [sym("-"), sym("left"), 1]],
                                                [sym("set!"), sym("wake"), [sym("call"), "rt_acr_uring_cancel_done", sym("slot"), 4, sym("wake")]]
                                            ]
                                        ]
                                    ]
                                ],
                                [
                                    sym("let*"),
                                    [
                                        [sym("fd"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 16]],
                                        [
                                            sym("token"),
                                            sym("i64"),
                                            [sym("call"), "rt_acr_uring_token_locked", sym("sb"), sym("r"), sym("fd")]
                                        ],
                                        [sym("inject"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 160]]
                                    ],
                                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 104, sym("token")],
                                    [
                                        sym("call-void"),
                                        "rt_acr_uring_sqe",
                                        sym("r"),
                                        sym("tail"),
                                        6,
                                        sym("fd"),
                                        [sym("shl"), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 24], 65535], 32],
                                        sym("token")
                                    ],
                                    [
                                        sym("if"),
                                        [sym(">"), sym("inject"), 0],
                                        [
                                            sym("store"),
                                            sym("i64"),
                                            [sym("i64->ptr"), sym("r")],
                                            160,
                                            [sym("if"), [sym("=="), sym("inject"), 1], -1, [sym("-"), sym("inject"), 1]]
                                        ]
                                    ],
                                    [sym("set!"), sym("tail"), [sym("+"), sym("tail"), 1]],
                                    [sym("set!"), sym("left"), [sym("-"), sym("left"), 1]]
                                ]
                            ]
                        ]
                    ]
                ],
                [
                    sym("store-rel"),
                    sym("i32"),
                    [sym("i64->ptr"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 64]],
                    0,
                    [sym("trunc"), sym("i32"), sym("tail")]
                ],
                [
                    sym("ret"),
                    [sym("-"), sym("tail"), sym("tail0")],
                    sym("wake"),
                    [sym("if"), [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 48], 0], 0, 1]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_uring_fail",
            [[sym("sb"), sym("i64")], [sym("r"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("whd"), sym("i64"), [sym("+"), sym("sb"), 24]], [sym("wake"), sym("i64"), 0]],
                [sym("call-void"), "rt_spin_lock", sym("sb")],
                [
                    sym("let"),
                    [[sym("w"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 48]]],
                    [
                        sym("while"),
                        [sym("!="), sym("w"), 0],
                        [
                            sym("let"),
                            [[sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 96]]],
                            [
                                sym("if"),
                                [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 104], -1],
                                [
                                    sym("progn"),
                                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 0, sym("wake")],
                                    [sym("set!"), sym("wake"), sym("w")]
                                ]
                            ],
                            [sym("set!"), sym("w"), sym("n")]
                        ]
                    ]
                ],
                [
                    sym("let"),
                    [[sym("w"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 144]]],
                    [
                        sym("while"),
                        [sym("!="), sym("w"), 0],
                        [
                            sym("let"),
                            [[sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 0]]],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 0, sym("wake")],
                            [sym("set!"), sym("wake"), sym("w")],
                            [sym("set!"), sym("w"), sym("n")]
                        ]
                    ]
                ],
                [sym("call-void"), "rt_acr_uring_dispose", sym("r")],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sb")], 48, 0],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sb")], 56, 0],
                [
                    sym("let"),
                    [[sym("w"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("whd")], 0]]],
                    [
                        sym("while"),
                        [sym("!="), sym("w"), 0],
                        [
                            sym("let"),
                            [[sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 0]]],
                            [
                                sym("if"),
                                [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 112], 0],
                                [
                                    sym("progn"),
                                    [sym("call-void"), "rt_acr_reactor_unlink_locked", sym("whd"), sym("w")],
                                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 112, 0],
                                    [
                                        sym("let"),
                                        [[sym("rc"), sym("i64"), [sym("call"), "rt_acr_reactor_epoll_link_locked", sym("sb"), sym("w"), 1]]],
                                        [
                                            sym("if"),
                                            [sym("!="), sym("rc"), 0],
                                            [
                                                sym("progn"),
                                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 48, sym("rc")],
                                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 0, sym("wake")],
                                                [sym("set!"), sym("wake"), sym("w")]
                                            ],
                                            [
                                                sym("if"),
                                                [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 32], 0],
                                                [sym("call"), "rt_acr_reactor_heap_push", sym("sb"), sym("w")]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            [sym("set!"), sym("w"), sym("n")]
                        ]
                    ]
                ],
                [
                    sym("store-rel"),
                    sym("i64"),
                    [sym("i64->ptr"), sym("sb")],
                    32,
                    [
                        sym("if"),
                        [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 104], 0],
                        0,
                        [
                            sym("load"),
                            sym("i64"),
                            [sym("i64->ptr"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 96]],
                            0
                        ]
                    ]
                ],
                [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("sb")], 40, 0],
                [sym("call-void"), "rt_spin_unlock", sym("sb")],
                [sym("call-void"), "rt_acr_reactor_wake_list", sym("wake")]
            ]
        ]
    ]

# Emit the dedicated oneshot ring reactor thread loop.
# local
def xa_acr_reactor_uring_entry_routines():
    return [[sym("routine"), "rt_acr_uring_entry", [[sym("sb"), sym("i64")]], sym("->"), None, [sym("attrs"), sym("noguard")], [sym("let*"), [
        [sym("r"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 40]],
        [sym("fd"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 0]],
        [sym("epfd"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 8]],
        [sym("whd"), sym("i64"), [sym("+"), sym("sb"), 24]],
        [sym("sh"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 56]],
        [sym("st"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 64]],
        [sym("ch"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 96]],
        [sym("ct"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 104]],
        [sym("cq"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 112]],
        [sym("cm"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 120]],
        [sym("overflow"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 136]],
        [sym("evbuf"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 1024]]],
        [sym("arg"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 24]]],
        [sym("ts"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 16]]],
        [sym("retry_ts"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 16]]],
        [sym("arm"), sym("i64"), 1],
        [sym("retries"), sym("i64"), 0],
        [sym("failed"), sym("i64"), 0]
    ], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("retry_ts")], 0, 0], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("retry_ts")], 8, 1000000], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("arg")], 0, 0], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("arg")], 8, 0], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("arg")], 16, sym("ts")], [sym("while"), [sym("=="), sym("failed"), 0], [
        sym("let"),
        [
            [sym("wake"), sym("i64"), 0],
            [sym("submit"), sym("i64"), 0],
            [sym("more"), sym("i64"), 0],
            [sym("next"), sym("i64"), 0]
        ],
        [sym("call-void"), "rt_spin_lock", sym("sb")],
        [
            sym("if"),
            [
                sym("!="),
                [sym("load-acq"), sym("i32"), [sym("i64->ptr"), sym("overflow")], 0],
                [sym("trunc"), sym("i32"), 0]
            ],
            [sym("set!"), sym("failed"), 1]
        ],
        [
            sym("let"),
            [
                [
                    sym("h"),
                    sym("i64"),
                    [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("ch")], 0]]
                ],
                [
                    sym("t0"),
                    sym("i64"),
                    [sym("zext"), sym("i64"), [sym("load-acq"), sym("i32"), [sym("i64->ptr"), sym("ct")], 0]]
                ]
            ],
            [sym("if"), [sym("!="), sym("h"), sym("t0")], [sym("set!"), sym("retries"), 0]],
            [
                sym("while"),
                [sym("and"), [sym("=="), sym("failed"), 0], [sym("!="), sym("h"), sym("t0")]],
                [
                    sym("let*"),
                    [
                        [
                            sym("p"),
                            sym("ptr"),
                            [sym("i64->ptr"), [sym("+"), sym("cq"), [sym("shl"), [sym("and"), sym("h"), sym("cm")], 4]]]
                        ],
                        [sym("id"), sym("i64"), [sym("load"), sym("i64"), sym("p"), 0]],
                        [sym("res"), sym("i64"), [sym("sext"), sym("i64"), [sym("load"), sym("i32"), sym("p"), 8]]]
                    ],
                    [
                        sym("if"),
                        [sym("=="), sym("id"), 0],
                        [
                            sym("if"),
                            [sym("<"), sym("res"), 0],
                            [sym("set!"), sym("failed"), 1],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("n"),
                                        sym("i64"),
                                        [sym("call"), "rt_acr_sys_epoll_pwait", sym("epfd"), sym("evbuf"), 64, 0, 0, 8]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym(">"), sym("n"), 0],
                                    [
                                        sym("let-mv"),
                                        [[sym("ready"), sym("i64")], [sym("info"), sym("i64")]],
                                        [sym("call"), "rt_acr_reactor_dispatch_locked", sym("sb"), sym("evbuf"), sym("n"), sym("wake")],
                                        [sym("set!"), sym("wake"), sym("ready")],
                                        [
                                            sym("if"),
                                            [sym("!="), [sym("and"), sym("info"), 1], 0],
                                            [sym("call-void"), "rt_acr_reactor_evfd_drain", sym("sb")]
                                        ]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("and"), [sym("<"), sym("n"), 0], [sym("!="), sym("n"), -4]],
                                        [sym("set!"), sym("failed"), 1]
                                    ]
                                ],
                                [sym("set!"), sym("arm"), 1]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("<"), sym("id"), 0],
                            [
                                sym("if"),
                                [sym("and"), [sym("<"), sym("res"), 0], [sym("!="), sym("res"), -2], [sym("!="), sym("res"), -114]],
                                [sym("set!"), sym("failed"), 1],
                                [
                                    sym("let"),
                                    [[sym("slot"), sym("i64"), [sym("call"), "rt_acr_uring_cancel_slot", sym("r"), sym("id")]]],
                                    [
                                        sym("if"),
                                        [sym("!="), sym("slot"), 0],
                                        [sym("set!"), sym("wake"), [sym("call"), "rt_acr_uring_cancel_done", sym("slot"), 2, sym("wake")]]
                                    ]
                                ]
                            ],
                            [
                                sym("let"),
                                [[sym("w"), sym("i64"), [sym("call"), "rt_acr_uring_find_locked", sym("whd"), sym("id")]]],
                                [
                                    sym("if"),
                                    [sym("!="), sym("w"), 0],
                                    [
                                        sym("if"),
                                        [sym("<"), sym("res"), 0],
                                        [sym("set!"), sym("failed"), 1],
                                        [
                                            sym("progn"),
                                            [sym("call-void"), "rt_acr_reactor_unlink_locked", sym("whd"), sym("w")],
                                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 48, sym("res")],
                                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 0, sym("wake")],
                                            [sym("set!"), sym("wake"), sym("w")]
                                        ]
                                    ],
                                    [
                                        sym("let"),
                                        [
                                            [
                                                sym("slot"),
                                                sym("i64"),
                                                [sym("call"), "rt_acr_uring_cancel_slot", sym("r"), [sym("xor"), sym("id"), -1]]
                                            ]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("!="), sym("slot"), 0],
                                            [sym("set!"), sym("wake"), [sym("call"), "rt_acr_uring_cancel_done", sym("slot"), 1, sym("wake")]]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ],
                [sym("set!"), sym("h"), [sym("and"), [sym("+"), sym("h"), 1], 4294967295]]
            ],
            [
                sym("store-rel"),
                sym("i32"),
                [sym("i64->ptr"), sym("ch")],
                0,
                [sym("trunc"), sym("i32"), sym("h")]
            ]
        ],
        [
            sym("if"),
            [sym("=="), sym("failed"), 0],
            [
                sym("progn"),
                [
                    sym("if"),
                    [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 32], 0],
                    [
                        sym("let*"),
                        [
                            [sym("now"), sym("i64"), [sym("call"), "rt_acr_now_ns"]],
                            [sym("sample"), sym("i64"), [sym("if"), [sym("<"), sym("now"), 0], 9223372036854775807, sym("now")]]
                        ],
                        [
                            sym("while"),
                            [sym("=="), 1, 1],
                            [
                                sym("let-mv"),
                                [[sym("deadline"), sym("i64")], [sym("ready"), sym("i64")]],
                                [sym("call"), "rt_acr_reactor_expire_locked", sym("sb"), sym("sample"), sym("wake")],
                                [sym("set!"), sym("next"), sym("deadline")],
                                [sym("set!"), sym("wake"), sym("ready")]
                            ],
                            [
                                sym("if"),
                                [sym("or"), [sym("=="), sym("next"), 0], [sym(">"), sym("next"), sym("sample")]],
                                [sym("break")]
                            ],
                            [sym("call-void"), "rt_spin_unlock", sym("sb")],
                            [sym("call-void"), "rt_acr_reactor_wake_list", sym("wake")],
                            [sym("set!"), sym("wake"), 0],
                            [sym("call-void"), "rt_spin_lock", sym("sb")]
                        ]
                    ]
                ],
                [
                    sym("let"),
                    [
                        [
                            sym("tail"),
                            sym("i64"),
                            [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("st")], 0]]
                        ],
                        [
                            sym("head"),
                            sym("i64"),
                            [sym("zext"), sym("i64"), [sym("load-acq"), sym("i32"), [sym("i64->ptr"), sym("sh")], 0]]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("=="), sym("head"), sym("tail")],
                        [
                            sym("if"),
                            [sym("<"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 160], 0],
                            [sym("set!"), sym("failed"), 1],
                            [
                                sym("let-mv"),
                                [[sym("count"), sym("i64")], [sym("ready"), sym("i64")], [sym("backlog"), sym("i64")]],
                                [
                                    sym("call"),
                                    "rt_acr_uring_stage_locked",
                                    sym("sb"),
                                    sym("r"),
                                    sym("tail"),
                                    sym("arm"),
                                    sym("wake")
                                ],
                                [sym("set!"), sym("submit"), sym("count")],
                                [sym("set!"), sym("wake"), sym("ready")],
                                [
                                    sym("set!"),
                                    sym("more"),
                                    [
                                        sym("if"),
                                        [sym("<"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 160], 0],
                                        1,
                                        sym("backlog")
                                    ]
                                ],
                                [sym("set!"), sym("arm"), 0]
                            ]
                        ],
                        [
                            sym("progn"),
                            [sym("set!"), sym("submit"), [sym("and"), [sym("-"), sym("tail"), sym("head")], 4294967295]],
                            [sym("set!"), sym("more"), 1]
                        ]
                    ]
                ]
            ]
        ],
        [sym("call-void"), "rt_spin_unlock", sym("sb")],
        [sym("call-void"), "rt_acr_reactor_wake_list", sym("wake")],
        [
            sym("if"),
            [sym("=="), sym("failed"), 0],
            [
                sym("let"),
                [
                    [sym("flags"), sym("i64"), 1],
                    [sym("ap"), sym("i64"), 0],
                    [sym("alen"), sym("i64"), 0],
                    [sym("minc"), sym("i64"), [sym("if"), [sym("=="), sym("more"), 0], 1, 0]]
                ],
                [
                    sym("if"),
                    [sym("and"), [sym("!="), sym("minc"), 0], [sym("!="), sym("next"), 0]],
                    [
                        sym("let"),
                        [[sym("ns"), sym("i64"), [sym("-"), sym("next"), [sym("call"), "rt_acr_now_ns"]]]],
                        [
                            sym("if"),
                            [sym("<="), sym("ns"), 0],
                            [sym("set!"), sym("minc"), 0],
                            [
                                sym("progn"),
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ts")], 0, [sym("sdiv"), sym("ns"), 1000000000]],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ts")], 8, [sym("urem"), sym("ns"), 1000000000]],
                                [sym("set!"), sym("flags"), 9],
                                [sym("set!"), sym("ap"), sym("arg")],
                                [sym("set!"), sym("alen"), 24]
                            ]
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [
                        sym("and"),
                        [sym("=="), sym("minc"), 0],
                        [sym("=="), sym("submit"), 0],
                        [
                            sym("=="),
                            [
                                sym("and"),
                                [
                                    sym("zext"),
                                    sym("i64"),
                                    [
                                        sym("load-acq"),
                                        sym("i32"),
                                        [sym("i64->ptr"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 168]],
                                        0
                                    ]
                                ],
                                6
                            ],
                            0
                        ]
                    ],
                    [sym("continue")]
                ],
                [
                    sym("let"),
                    [
                        [
                            sym("rc"),
                            sym("i64"),
                            [
                                sym("call"),
                                "rt_acr_sys_io_uring_enter",
                                sym("fd"),
                                sym("submit"),
                                sym("minc"),
                                sym("flags"),
                                sym("ap"),
                                sym("alen")
                            ]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("or"), [sym("=="), sym("rc"), -11], [sym("=="), sym("rc"), -16]],
                        [
                            sym("progn"),
                            [sym("set!"), sym("retries"), [sym("+"), sym("retries"), 1]],
                            [
                                sym("if"),
                                [sym(">="), sym("retries"), 64],
                                [sym("set!"), sym("failed"), 1],
                                [sym("sys-void"), sym("nanosleep"), sym("retry_ts"), 0]
                            ]
                        ],
                        [
                            sym("progn"),
                            [sym("set!"), sym("retries"), 0],
                            [
                                sym("if"),
                                [sym("and"), [sym("<"), sym("rc"), 0], [sym("!="), sym("rc"), -4], [sym("!="), sym("rc"), -62]],
                                [sym("set!"), sym("failed"), 1]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]], [sym("call-void"), "rt_acr_uring_fail", sym("sb"), sym("r")], [sym("tailcall"), "rt_acr_reactor_entry", sym("sb")]]]]

# Return the optional ring backends: dedicated oneshot or worker-integrated multishot.
# Inline ring metadata: +168 SQ flags pointer, +176 bridge (0 new, 1 armed, 2 ready), +184 watch list,
# +192/+200/+208 ADD/MORE/forget counters, +216 retirement requested, +224 queue tail block,
# +232 enabled, +240 setup flags, +248 foreign forgets, +256 undrained cancels, +264 live kernel polls,
# +272 spin credit, +288/+296 cancel tickets taken/drained, +304 stalled-owner mark (drained ticket + 1),
# +312 close drain requested, +320..+376 and +4064..+4088 completion I/O (src/xa_acr_uring_pbuf.aln),
# +384 first queue block (229 entries, ending at +4064).
def xa_acr_reactor_uring_routines():
    return xa_acr_reactor_concat(
        [
            xa_acr_reactor_uring_setup_routines(),
            xa_acr_reactor_uring_queue_routines(),
            xa_acr_reactor_uring_submit_routines(),
            xa_acr_reactor_uring_watch_routines(),
            xa_acr_reactor_uring_harvest_routines(),
            xa_acr_reactor_uring_wait_routines(),
            xa_acr_reactor_uring_repoll_routines(),
            xa_acr_reactor_uring_inline_routines(),
            xa_acr_reactor_uring_token_routines(),
            xa_acr_reactor_expire_routines(),
            xa_acr_reactor_uring_stage_routines(),
            xa_acr_reactor_uring_entry_routines()
        ]
    )

# Return the close-release routines: a ring owner's multishot poll pins its socket until that owner runs the cancel.
def xa_acr_reactor_close_routines():
    return [
        [
            sym("routine"),
            "rt_acr_uring_drain_locked",
            [[sym("r"), sym("i64")], [sym("tk"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("live"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 264]],
                    [
                        sym("left"),
                        sym("i64"),
                        [
                            sym("if"),
                            [sym("=="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 240], 8192], 0],
                            0,
                            [sym("+"), [sym("shr"), [sym("if"), [sym("<"), sym("live"), 0], 0, sym("live")], 3], 4]
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [
                        sym("and"),
                        [sym(">"), sym("left"), 0],
                        [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 312], 0]
                    ],
                    [sym("ret"), 1]
                ],
                [
                    sym("while"),
                    [
                        sym("and"),
                        [sym(">"), sym("left"), 0],
                        [sym("!="), [sym("and"), [sym("call"), "rt_acr_uring_needs_enter", sym("r")], 4], 0]
                    ],
                    [sym("call-void"), "rt_acr_uring_wait", sym("r"), 0],
                    [sym("set!"), sym("left"), [sym("-"), sym("left"), 1]]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("r")], 216], 0],
                    [sym("ret"), 0]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("r")], 312, 0],
                [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("r")], 296, sym("tk")],
                [sym("ret"), 1]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_uring_close_sync",
            [[sym("sp"), sym("i64")], [sym("moved"), sym("i64")], [sym("req"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [
                        sym("shs"),
                        sym("i64"),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_wshards"]], 0]
                    ],
                    [
                        sym("n"),
                        sym("i64"),
                        [
                            sym("if"),
                            [sym("=="), sym("moved"), 0],
                            1,
                            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_nwshards"]], 0]
                        ]
                    ],
                    [sym("i"), sym("i64"), 0]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("i"), sym("n")],
                    [
                        sym("let"),
                        [
                            [
                                sym("sb"),
                                sym("i64"),
                                [
                                    sym("if"),
                                    [sym("=="), sym("moved"), 0],
                                    sym("sp"),
                                    [sym("+"), sym("shs"), [sym("shl"), sym("i"), 7]]
                                ]
                            ],
                            [sym("r"), sym("i64"), 0],
                            [sym("tk"), sym("i64"), 0],
                            [sym("own"), sym("i64"), 0],
                            [sym("bad"), sym("i64"), 0]
                        ],
                        [sym("call-void"), "rt_spin_lock", sym("sb")],
                        [
                            sym("set!"),
                            sym("r"),
                            [
                                sym("if"),
                                [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 64], 0],
                                0,
                                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 48]
                            ]
                        ],
                        [
                            sym("set!"),
                            sym("bad"),
                            [
                                sym("if"),
                                [
                                    sym("and"),
                                    [sym("!="), sym("r"), 0],
                                    [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("r")], 216], 0]
                                ],
                                1,
                                0
                            ]
                        ],
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym("=="), sym("bad"), 0],
                                [sym("!="), sym("r"), 0],
                                [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 232], 0]
                            ],
                            [
                                sym("progn"),
                                [
                                    sym("if"),
                                    [
                                        sym("and"),
                                        [sym("!="), sym("req"), 0],
                                        [
                                            sym("!="),
                                            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 296],
                                            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 288]
                                        ]
                                    ],
                                    [
                                        sym("progn"),
                                        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("r")], 312, 1],
                                        [sym("set!"), sym("tk"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 288]]
                                    ]
                                ],
                                [sym("set!"), sym("own"), [sym("call"), "rt_acr_uring_local_p", sym("sb")]],
                                [
                                    sym("if"),
                                    [sym("and"), [sym("=="), sym("own"), 0], [sym("!="), sym("tk"), 0]],
                                    [sym("call-void"), "rt_acr_uring_kick", sym("sb")]
                                ],
                                [
                                    sym("if"),
                                    [
                                        sym("and"),
                                        [sym("!="), sym("own"), 0],
                                        [
                                            sym("or"),
                                            [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 392], 0],
                                            [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 312], 0]
                                        ]
                                    ],
                                    [
                                        sym("set!"),
                                        sym("bad"),
                                        [sym("if"), [sym("=="), [sym("call"), "rt_acr_uring_submit_locked", sym("sb"), sym("r")], 0], 1, 0]
                                    ]
                                ]
                            ]
                        ],
                        [sym("call-void"), "rt_spin_unlock", sym("sb")],
                        [sym("if"), [sym("!="), sym("bad"), 0], [sym("call-void"), "rt_acr_uring_retire", sym("sb")]],
                        [
                            sym("if"),
                            [sym("and"), [sym("!="), sym("tk"), 0], [sym("=="), sym("own"), 0]],
                            [sym("call-void"), "rt_acr_uring_await_ack", sym("sb"), sym("r"), sym("tk")]
                        ]
                    ],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_uring_await_ack",
            [[sym("sb"), sym("i64")], [sym("r"), sym("i64")], [sym("tk"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("ts"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 16]]],
                    [
                        sym("warr"),
                        sym("i64"),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_workers_ptr"]], 0]
                    ],
                    [
                        sym("w"),
                        sym("i64"),
                        [
                            sym("if"),
                            [sym("=="), sym("warr"), 0],
                            0,
                            [
                                sym("+"),
                                sym("warr"),
                                [sym("*"), [sym("-"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 64], 1], 192]
                            ]
                        ]
                    ],
                    [
                        sym("cw"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 122896]], 0]
                    ],
                    [
                        sym("wid"),
                        sym("i64"),
                        [
                            sym("if"),
                            [sym("=="), sym("cw"), 0],
                            -1,
                            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cw")], 72]
                        ]
                    ],
                    [
                        sym("me"),
                        sym("i64"),
                        [
                            sym("if"),
                            [
                                sym("or"),
                                [sym("<"), sym("wid"), 0],
                                [
                                    sym(">="),
                                    sym("wid"),
                                    [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_nwshards"]], 0]
                                ]
                            ],
                            0,
                            [
                                sym("+"),
                                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_wshards"]], 0],
                                [sym("shl"), sym("wid"), 7]
                            ]
                        ]
                    ],
                    [sym("i"), sym("i64"), 0],
                    [sym("t0"), sym("i64"), 0],
                    [sym("tp"), sym("i64"), 0],
                    [sym("tick"), sym("i64"), -1],
                    [sym("now"), sym("i64"), 0],
                    [sym("bad"), sym("i64"), 0],
                    [sym("done"), sym("i64"), 0]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ts")], 0, 0],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ts")], 8, 20000],
                [
                    sym("while"),
                    [sym("=="), sym("done"), 0],
                    [
                        sym("if"),
                        [sym(">="), sym("i"), 64],
                        [
                            sym("progn"),
                            [sym("set!"), sym("now"), [sym("call"), "rt_acr_now_ns"]],
                            [sym("if"), [sym("=="), sym("t0"), 0], [sym("set!"), sym("t0"), sym("now")]]
                        ]
                    ],
                    [
                        sym("if"),
                        [
                            sym("and"),
                            [sym(">="), sym("i"), 64],
                            [
                                sym("or"),
                                [sym("=="), sym("w"), 0],
                                [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("w")], 176], 2],
                                [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("w")], 144], sym("tick")]
                            ]
                        ],
                        [
                            sym("progn"),
                            [sym("set!"), sym("tp"), sym("now")],
                            [
                                sym("if"),
                                [sym("!="), sym("w"), 0],
                                [sym("set!"), sym("tick"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("w")], 144]]
                            ]
                        ]
                    ],
                    [sym("call-void"), "rt_spin_lock", sym("sb")],
                    [
                        sym("let*"),
                        [
                            [
                                sym("on"),
                                sym("i64"),
                                [
                                    sym("if"),
                                    [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 48], sym("r")],
                                    1,
                                    0
                                ]
                            ],
                            [
                                sym("ack"),
                                sym("i64"),
                                [
                                    sym("if"),
                                    [sym("!="), sym("on"), 0],
                                    [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("r")], 296],
                                    0
                                ]
                            ]
                        ],
                        [
                            sym("set!"),
                            sym("bad"),
                            [
                                sym("if"),
                                [
                                    sym("and"),
                                    [sym("!="), sym("on"), 0],
                                    [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("r")], 216], 0]
                                ],
                                1,
                                0
                            ]
                        ],
                        [
                            sym("set!"),
                            sym("done"),
                            [
                                sym("if"),
                                [
                                    sym("or"),
                                    [sym("=="), sym("on"), 0],
                                    [sym("!="), sym("bad"), 0],
                                    [sym(">="), [sym("-"), sym("ack"), sym("tk")], 0],
                                    [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 304], [sym("+"), sym("ack"), 1]]
                                ],
                                1,
                                0
                            ]
                        ],
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym("=="), sym("done"), 0],
                                [sym("!="), sym("t0"), 0],
                                [
                                    sym("or"),
                                    [sym("<"), sym("now"), sym("t0")],
                                    [sym(">"), [sym("-"), sym("now"), sym("t0")], 1000000000],
                                    [sym(">"), [sym("-"), sym("now"), sym("tp")], 50000000]
                                ]
                            ],
                            [
                                sym("progn"),
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("r")], 304, [sym("+"), sym("ack"), 1]],
                                [sym("set!"), sym("done"), 1]
                            ]
                        ]
                    ],
                    [sym("call-void"), "rt_spin_unlock", sym("sb")],
                    [sym("if"), [sym("!="), sym("bad"), 0], [sym("call-void"), "rt_acr_uring_retire", sym("sb")]],
                    [
                        sym("if"),
                        [sym("and"), [sym("=="), sym("done"), 0], [sym("!="), sym("me"), 0]],
                        [sym("call-void"), "rt_acr_uring_close_sync", sym("me"), 0, 0]
                    ],
                    [sym("if"), [sym("and"), [sym("=="), sym("done"), 0], [sym("<"), sym("i"), 64]], [sym("spin-hint")]],
                    [
                        sym("if"),
                        [
                            sym("and"),
                            [sym("=="), sym("done"), 0],
                            [sym(">="), sym("i"), 64],
                            [sym("=="), [sym("and"), sym("i"), 255], 0]
                        ],
                        [sym("call-void"), "rt_acr_uring_kick", sym("sb")]
                    ],
                    [
                        sym("if"),
                        [sym("and"), [sym("=="), sym("done"), 0], [sym(">="), sym("i"), 64]],
                        [sym("sys-void"), sym("nanosleep"), sym("ts"), 0]
                    ],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                ]
            ]
        ]
    ]

