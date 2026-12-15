# [Alien pure view (python) | 28 fns, 0 structs | 0 effectful]
# Alien semantics helpers used below
class _AlSym:  # an Alien symbol: interned by name, so == / is / case compare symbols by name (never equal to a string)
    __slots__ = ("name",)
    def __init__(self, name): self.name = name
    def __repr__(self): return self.name
_al_syms = {}
def sym(s): return _al_syms.setdefault(s, _AlSym(s))
def al_truthy(x): return x is not None and x is not False  # only nil is false (0, "", [] are true)
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Return the environment key read once when the DEFER ring mode is chosen.
# local
def xa_acr_upb_data_forms():
    return [
        [sym("data"), "acr_d_env_uring_pbuf", "raw", "ALIEN_ACR_URING_PBUF="],
        [sym("data"), "acr_d_env_uring_send_all", "raw", "ALIEN_ACR_URING_SEND_ALL="],
        [sym("data"), "acr_d_env_uring_accept", "raw", "ALIEN_ACR_URING_ACCEPT="],
        [sym("data"), "acr_d_env_uring_batch", "raw", "ALIEN_ACR_URING_BATCH="],
        [sym("data"), "acr_d_env_uring_send_pool_cap", "raw", "ALIEN_ACR_URING_SEND_POOL_CAP="],
        [sym("data"), "acr_d_env_uring_udp_mshot", "raw", "ALIEN_ACR_URING_UDP_MSHOT="],
        [sym("data"), "acr_d_env_uring_send_zc", "raw", "ALIEN_ACR_URING_SEND_ZC="]
    ]

# Return the provided-buffer-ring lifecycle routines: mode choice, setup, teardown and
# buffer return. Setup runs on the enabled ring owner under the shard lock.
# local
def xa_acr_upb_ring_routines():
    return [
        [
            sym("routine"),
            "rt_acr_upb_choose",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [
                        sym("v"),
                        sym("i64"),
                        [
                            sym("call"),
                            "rt_acr_parse_env_u64",
                            [sym("val->i64"), [sym("data"), "acr_d_env_uring_pbuf"]],
                            21,
                            1,
                            0,
                            256
                        ]
                    ],
                    [
                        sym("sa"),
                        sym("i64"),
                        [
                            sym("call"),
                            "rt_acr_parse_env_u64",
                            [sym("val->i64"), [sym("data"), "acr_d_env_uring_send_all"]],
                            25,
                            0,
                            0,
                            1
                        ]
                    ],
                    [sym("n"), sym("i64"), 2]
                ],
                [sym("if"), [sym("=="), sym("v"), 1], [sym("set!"), sym("v"), 256]],
                [
                    sym("while"),
                    [sym("<="), [sym("shl"), sym("n"), 1], sym("v")],
                    [sym("set!"), sym("n"), [sym("shl"), sym("n"), 1]]
                ],
                [
                    sym("store-rel"),
                    sym("i64"),
                    [sym("i64->ptr"), [sym("sym-addr"), "acr_uring_pbuf_on"]],
                    0,
                    [sym("if"), [sym("<"), sym("v"), 2], 0, [sym("or"), sym("n"), [sym("shl"), sym("sa"), 16]]]
                ],
                [
                    sym("let"),
                    [
                        [
                            sym("batch"),
                            sym("i64"),
                            [
                                sym("call"),
                                "rt_acr_parse_env_u64",
                                [sym("val->i64"), [sym("data"), "acr_d_env_uring_batch"]],
                                22,
                                0,
                                0,
                                1
                            ]
                        ],
                        [
                            sym("accept"),
                            sym("i64"),
                            [
                                sym("if"),
                                [
                                    sym("!="),
                                    [
                                        sym("call"),
                                        "rt_acr_parse_env_u64",
                                        [sym("val->i64"), [sym("data"), "acr_d_env_uring_accept"]],
                                        23,
                                        1,
                                        0,
                                        1
                                    ],
                                    0
                                ],
                                [sym("call"), "rt_acr_upb_accept_probe"],
                                0
                            ]
                        ]
                    ],
                    [
                        sym("store-rel"),
                        sym("i64"),
                        [sym("i64->ptr"), [sym("sym-addr"), "acr_uring_batch_on"]],
                        0,
                        sym("batch")
                    ],
                    [
                        sym("store-rel"),
                        sym("i64"),
                        [sym("i64->ptr"), [sym("sym-addr"), "acr_uring_accept_ok"]],
                        0,
                        sym("accept")
                    ]
                ],
                [
                    sym("let"),
                    [
                        [
                            sym("pc"),
                            sym("i64"),
                            [
                                sym("call"),
                                "rt_acr_parse_env_u64",
                                [sym("val->i64"), [sym("data"), "acr_d_env_uring_send_pool_cap"]],
                                30,
                                4194304,
                                0,
                                8388608
                            ]
                        ]
                    ],
                    [
                        sym("store-rel"),
                        sym("i64"),
                        [sym("i64->ptr"), [sym("sym-addr"), "acr_upb_stg_cap"]],
                        0,
                        [sym("+"), [sym("shr"), sym("pc"), 16], 1]
                    ]
                ],
                [
                    sym("let"),
                    [[sym("p3"), sym("i64"), [sym("call"), "rt_acr_p3_probe"]]],
                    [
                        sym("store-rel"),
                        sym("i64"),
                        [sym("i64->ptr"), [sym("sym-addr"), "acr_uring_p3_ok"]],
                        0,
                        [sym("and"), sym("p3"), [sym("if"), [sym("<"), sym("v"), 2], 2, 6]]
                    ]
                ],
                [sym("ret"), 12801]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_upb_setup",
            [[sym("r"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [
                        sym("n"),
                        sym("i64"),
                        [
                            sym("and"),
                            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_uring_pbuf_on"]], 0],
                            65535
                        ]
                    ],
                    [
                        sym("st"),
                        sym("i64"),
                        [sym("if"), [sym("<"), sym("n"), 2], 0, [sym("sys"), sym("mmap"), 0, 2105344, 3, 34, -1, 0]]
                    ]
                ],
                [sym("if"), [sym("or"), [sym("<="), sym("st"), 0], [sym("u>"), sym("st"), -4096]], [sym("ret"), 0]],
                [
                    sym("let"),
                    [
                        [sym("base"), sym("i64"), [sym("sys"), sym("mmap"), 0, [sym("shl"), sym("n"), 12], 3, 34, -1, 0]],
                        [sym("reg"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 40]]],
                        [sym("i"), sym("i64"), 0]
                    ],
                    [
                        sym("if"),
                        [sym("or"), [sym("<="), sym("base"), 0], [sym("u>"), sym("base"), -4096]],
                        [sym("progn"), [sym("sys-void"), sym("munmap"), sym("st"), 2105344], [sym("ret"), 0]]
                    ],
                    [
                        sym("while"),
                        [sym("<"), sym("i"), sym("n")],
                        [
                            sym("let"),
                            [[sym("e"), sym("i64"), [sym("+"), sym("st"), [sym("shl"), sym("i"), 4]]]],
                            [
                                sym("store"),
                                sym("i64"),
                                [sym("i64->ptr"), sym("e")],
                                0,
                                [sym("+"), sym("base"), [sym("shl"), sym("i"), 12]]
                            ],
                            [sym("store"), sym("i32"), [sym("i64->ptr"), sym("e")], 8, [sym("trunc"), sym("i32"), 4096]],
                            [sym("store"), sym("i16"), [sym("i64->ptr"), sym("e")], 12, [sym("trunc"), sym("i16"), sym("i")]]
                        ],
                        [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                    ],
                    [
                        sym("store-rel"),
                        sym("i16"),
                        [sym("i64->ptr"), sym("st")],
                        14,
                        [sym("trunc"), sym("i16"), sym("n")]
                    ],
                    [sym("memset"), [sym("i64->ptr"), sym("reg")], 0, 40],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("reg")], 0, sym("st")],
                    [sym("store"), sym("i32"), [sym("i64->ptr"), sym("reg")], 8, [sym("trunc"), sym("i32"), sym("n")]],
                    [sym("store"), sym("i16"), [sym("i64->ptr"), sym("reg")], 12, [sym("trunc"), sym("i16"), 1]],
                    [
                        sym("if"),
                        [
                            sym("<"),
                            [
                                sym("call"),
                                "rt_acr_sys_io_uring_register",
                                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 0],
                                22,
                                sym("reg"),
                                1
                            ],
                            0
                        ],
                        [
                            sym("progn"),
                            [sym("sys-void"), sym("munmap"), sym("base"), [sym("shl"), sym("n"), 12]],
                            [sym("sys-void"), sym("munmap"), sym("st"), 2105344],
                            [sym("ret"), 0]
                        ]
                    ],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("r")], 4072, sym("base")],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("r")], 4080, sym("n")],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("r")], 4088, 0],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("r")], 4208, 0],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("r")], 4216, 0],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("r")], 4064, sym("st")],
                    [sym("ret"), sym("n")]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_uring_dispose",
            [[sym("r"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("sq"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 8]],
                    [sym("cq"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 16]],
                    [sym("es"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 24]],
                    [sym("st"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 4064]]
                ],
                [
                    sym("if"),
                    [sym("!="), sym("st"), 0],
                    [
                        sym("let"),
                        [[sym("reg"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 40]]]],
                        [sym("memset"), [sym("i64->ptr"), sym("reg")], 0, 40],
                        [sym("store"), sym("i16"), [sym("i64->ptr"), sym("reg")], 12, [sym("trunc"), sym("i16"), 1]],
                        [
                            sym("call"),
                            "rt_acr_sys_io_uring_register",
                            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 0],
                            23,
                            sym("reg"),
                            1
                        ],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("r")], 4064, 0]
                    ]
                ],
                [
                    sym("if"),
                    [sym("!="), sym("es"), 0],
                    [
                        sym("sys-void"),
                        sym("munmap"),
                        sym("es"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 48]
                    ]
                ],
                [
                    sym("if"),
                    [sym("and"), [sym("!="), sym("cq"), 0], [sym("!="), sym("cq"), sym("sq")]],
                    [
                        sym("sys-void"),
                        sym("munmap"),
                        sym("cq"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 40]
                    ]
                ],
                [
                    sym("if"),
                    [sym("!="), sym("sq"), 0],
                    [
                        sym("sys-void"),
                        sym("munmap"),
                        sym("sq"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 32]
                    ]
                ],
                [sym("sys-void"), sym("close"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 0]],
                [
                    sym("if"),
                    [sym("!="), sym("st"), 0],
                    [
                        sym("progn"),
                        [
                            sym("sys-void"),
                            sym("munmap"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 4072],
                            [sym("shl"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 376], 12]
                        ],
                        [sym("sys-void"), sym("munmap"), sym("st"), 2105344]
                    ]
                ],
                [sym("call-void"), "rt_acr_uring_clear_queue", sym("r")],
                [
                    sym("let"),
                    [[sym("m"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 4096]]],
                    [sym("if"), [sym("!="), sym("m"), 0], [sym("sys-void"), sym("munmap"), sym("m"), 524288]]
                ],
                [sym("call-void"), "rt_acr_udp_ring_dispose", sym("r")],
                [sym("call-void"), "rt_acr_zc_abandon", sym("r")],
                [sym("call-void"), "rt_acr_p3_stat_retire", sym("r")],
                [sym("call-void"), "rt_acr_upb_stg_drain"],
                [sym("sys-void"), sym("munmap"), sym("r"), 8192]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_upb_recycle_locked",
            [[sym("r"), sym("i64")], [sym("bid"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("ring"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 4064]],
                    [sym("tail"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 4080]],
                    [
                        sym("e"),
                        sym("i64"),
                        [
                            sym("+"),
                            sym("ring"),
                            [
                                sym("shl"),
                                [
                                    sym("and"),
                                    sym("tail"),
                                    [sym("-"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 376], 1]
                                ],
                                4
                            ]
                        ]
                    ]
                ],
                [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), sym("e")],
                    0,
                    [
                        sym("+"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 4072],
                        [sym("shl"), sym("bid"), 12]
                    ]
                ],
                [sym("store"), sym("i32"), [sym("i64->ptr"), sym("e")], 8, [sym("trunc"), sym("i32"), 4096]],
                [sym("store"), sym("i16"), [sym("i64->ptr"), sym("e")], 12, [sym("trunc"), sym("i16"), sym("bid")]],
                [sym("set!"), sym("tail"), [sym("and"), [sym("+"), sym("tail"), 1], 65535]],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("r")], 4080, sym("tail")],
                [
                    sym("store-rel"),
                    sym("i16"),
                    [sym("i64->ptr"), sym("ring")],
                    14,
                    [sym("trunc"), sym("i16"), sym("tail")]
                ],
                [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), sym("r")],
                    344,
                    [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 344], 1]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_upb_ent",
            [[sym("r"), sym("i64")], [sym("fd"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("ret"),
                [
                    sym("+"),
                    [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 4064], 8192],
                    [sym("shl"), sym("fd"), 5]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_upb_pinned",
            [[sym("sb"), sym("i64")], [sym("fd"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [
                    sym("or"),
                    [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 64], 0],
                    [sym("u>="), sym("fd"), 65536]
                ],
                [sym("ret"), 0]
            ],
            [
                sym("let"),
                [[sym("r"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 48]]],
                [sym("if"), [sym("=="), sym("r"), 0], [sym("ret"), 0]],
                [
                    sym("if"),
                    [sym("!="), [sym("call"), "rt_acr_upb_accept_state", sym("r"), sym("fd")], 0],
                    [sym("ret"), 1]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 4064], 0],
                    [
                        sym("let"),
                        [[sym("e"), sym("i64"), [sym("call"), "rt_acr_upb_ent", sym("r"), sym("fd")]]],
                        [
                            sym("if"),
                            [
                                sym("!="),
                                [
                                    sym("or"),
                                    [
                                        sym("or"),
                                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("e")], 0],
                                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("e")], 8]
                                    ],
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("e")], 24]
                                ],
                                0
                            ],
                            [sym("ret"), 1]
                        ]
                    ]
                ],
                [
                    sym("let"),
                    [[sym("idx"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 4272]]],
                    [
                        sym("ret"),
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym("!="), sym("idx"), 0],
                                [
                                    sym("!="),
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("idx"), [sym("shl"), sym("fd"), 3]]], 0],
                                    0
                                ]
                            ],
                            1,
                            0
                        ]
                    ]
                ]
            ]
        ]
    ]

# Emit the private live ACCEPT probe; no listener state is installed on its test ring.
# local
def xa_acr_upb_accept_probe_routines():
    return [
        [
            sym("routine"),
            "rt_acr_upb_accept_probe",
            None,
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
                        [[sym("r"), sym("i64"), [sym("call"), "rt_acr_uring_open", 1, 12800]], [sym("ok"), sym("i64"), 0]],
                        [sym("if"), [sym("=="), sym("r"), 0], [sym("ret"), 0]],
                        [
                            sym("if"),
                            [sym("!="), [sym("call"), "rt_acr_uring_enable_locked", sym("r")], 0],
                            [
                                sym("let"),
                                [[sym("lfd"), sym("i64"), [sym("sys"), sym("socket"), 2, 526337, 0]]],
                                [
                                    sym("if"),
                                    [sym(">="), sym("lfd"), 0],
                                    [
                                        sym("progn"),
                                        [sym("set!"), sym("ok"), [sym("call"), "rt_acr_upb_accept_probe_connect", sym("r"), sym("lfd")]],
                                        [sym("call-void"), "rt_acr_uring_dispose", sym("r")],
                                        [sym("sys-void"), sym("close"), sym("lfd")],
                                        [sym("ret"), sym("ok")]
                                    ]
                                ]
                            ]
                        ],
                        [sym("call-void"), "rt_acr_uring_dispose", sym("r")],
                        [sym("ret"), 0]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_upb_accept_probe_connect",
            [[sym("r"), sym("i64")], [sym("lfd"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("sa"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 16]]],
                    [sym("alen"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8]]],
                    [sym("ok"), sym("i64"), 0]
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
                        [sym("<"), [sym("sys"), sym("bind"), sym("lfd"), sym("sa"), 16], 0],
                        [sym("<"), [sym("sys"), sym("listen"), sym("lfd"), 1], 0],
                        [sym("<"), [sym("call"), "rt_acr_sys_getsockname", sym("lfd"), sym("sa"), sym("alen")], 0]
                    ],
                    [sym("ret"), 0]
                ],
                [
                    sym("let"),
                    [[sym("fd"), sym("i64"), [sym("sys"), sym("socket"), 2, 526337, 0]]],
                    [sym("if"), [sym("<"), sym("fd"), 0], [sym("ret"), 0]],
                    [
                        sym("let"),
                        [[sym("rc"), sym("i64"), [sym("sys"), sym("connect"), sym("fd"), sym("sa"), 16]]],
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym("or"), [sym("=="), sym("rc"), 0], [sym("=="), sym("rc"), -115]],
                                [sym("!="), [sym("call"), "rt_acr_uring_put_locked", sym("r"), 13, sym("lfd"), 1, 1], 0]
                            ],
                            [
                                sym("progn"),
                                [sym("call-void"), "rt_acr_uring_submit_wait", sym("r"), 1, 100000000],
                                [
                                    sym("if"),
                                    [sym("!="), [sym("call"), "rt_acr_uring_put_locked", sym("r"), 14, -1, 1, -2], 0],
                                    [
                                        sym("call-void"),
                                        "rt_acr_uring_submit_wait",
                                        sym("r"),
                                        [sym("call"), "rt_acr_uring_pending", sym("r")],
                                        0
                                    ]
                                ],
                                [sym("set!"), sym("ok"), [sym("call"), "rt_acr_upb_accept_probe_drain", sym("r")]]
                            ]
                        ]
                    ],
                    [sym("sys-void"), sym("close"), sym("fd")]
                ],
                [sym("ret"), sym("ok")]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_upb_accept_probe_drain",
            [[sym("r"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("head"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 96]],
                    [sym("tail"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 104]],
                    [sym("cq"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 112]],
                    [sym("mask"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 120]],
                    [sym("ok"), sym("i64"), 0]
                ],
                [
                    sym("while"),
                    [sym("=="), 1, 1],
                    [
                        sym("let"),
                        [
                            [
                                sym("h"),
                                sym("i64"),
                                [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("head")], 0]]
                            ],
                            [
                                sym("end"),
                                sym("i64"),
                                [sym("zext"), sym("i64"), [sym("load-acq"), sym("i32"), [sym("i64->ptr"), sym("tail")], 0]]
                            ]
                        ],
                        [
                            sym("while"),
                            [sym("!="), sym("h"), sym("end")],
                            [
                                sym("let*"),
                                [
                                    [
                                        sym("c"),
                                        sym("ptr"),
                                        [sym("i64->ptr"), [sym("+"), sym("cq"), [sym("shl"), [sym("and"), sym("h"), sym("mask")], 4]]]
                                    ],
                                    [sym("fd"), sym("i64"), [sym("sext"), sym("i64"), [sym("load"), sym("i32"), sym("c"), 8]]]
                                ],
                                [
                                    sym("if"),
                                    [sym("and"), [sym("=="), [sym("load"), sym("i64"), sym("c"), 0], 1], [sym(">="), sym("fd"), 0]],
                                    [
                                        sym("progn"),
                                        [
                                            sym("if"),
                                            [sym("!="), [sym("and"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("c"), 12]], 2], 0],
                                            [sym("set!"), sym("ok"), 1]
                                        ],
                                        [sym("sys-void"), sym("close"), sym("fd")]
                                    ]
                                ]
                            ],
                            [sym("set!"), sym("h"), [sym("and"), [sym("+"), sym("h"), 1], 4294967295]]
                        ],
                        [
                            sym("store-rel"),
                            sym("i32"),
                            [sym("i64->ptr"), sym("head")],
                            0,
                            [sym("trunc"), sym("i32"), sym("h")]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("=="), [sym("call"), "rt_acr_uring_needs_enter", sym("r")], 0],
                        [sym("ret"), sym("ok")]
                    ],
                    [
                        sym("let"),
                        [[sym("rc"), sym("i64"), [sym("call"), "rt_acr_uring_enter", sym("r"), 0, 0, 1, 0, 0]]],
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym("<"), sym("rc"), 0],
                                [sym("!="), sym("rc"), -4],
                                [sym("!="), sym("rc"), -16],
                                [sym("!="), sym("rc"), -11]
                            ],
                            [sym("ret"), 0]
                        ]
                    ]
                ],
                [sym("ret"), sym("ok")]
            ]
        ]
    ]

# Emit the listener table protected by each home shard's lock.
# local
def xa_acr_upb_accept_table_routines():
    return [
        [
            sym("routine"),
            "rt_acr_upb_accept_state",
            [[sym("r"), sym("i64")], [sym("fd"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("m"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 4096]]],
                [
                    sym("ret"),
                    [
                        sym("if"),
                        [sym("or"), [sym("=="), sym("m"), 0], [sym("u>="), sym("fd"), 65535]],
                        0,
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("m"), [sym("shl"), sym("fd"), 3]]], 0]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_upb_accept_new_locked",
            [[sym("r"), sym("i64")], [sym("fd"), sym("i64")], [sym("h"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("old"), sym("i64"), [sym("call"), "rt_acr_upb_accept_state", sym("r"), sym("fd")]]],
                [sym("if"), [sym("!="), sym("old"), 0], [sym("ret"), sym("old")]]
            ],
            [
                sym("let"),
                [[sym("m"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 4096]]],
                [
                    sym("if"),
                    [sym("=="), sym("m"), 0],
                    [
                        sym("progn"),
                        [sym("set!"), sym("m"), [sym("sys"), sym("mmap"), 0, 524288, 3, 34, -1, 0]],
                        [
                            sym("if"),
                            [sym("or"), [sym("<="), sym("m"), 0], [sym("u>"), sym("m"), -4096]],
                            [
                                sym("progn"),
                                [
                                    sym("store"),
                                    sym("i64"),
                                    [sym("i64->ptr"), sym("r")],
                                    4192,
                                    [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 4192], 1]
                                ],
                                [sym("ret"), 0]
                            ]
                        ],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("r")], 4096, sym("m")]
                    ]
                ],
                [
                    sym("let"),
                    [
                        [sym("a"), sym("i64"), [sym("sys"), sym("mmap"), 0, 266240, 3, 34, -1, 0]],
                        [sym("head"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 4104]]
                    ],
                    [
                        sym("if"),
                        [sym("or"), [sym("<="), sym("a"), 0], [sym("u>"), sym("a"), -4096]],
                        [
                            sym("progn"),
                            [
                                sym("store"),
                                sym("i64"),
                                [sym("i64->ptr"), sym("r")],
                                4192,
                                [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 4192], 1]
                            ],
                            [sym("ret"), 0]
                        ]
                    ],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("a")], 0, sym("head")],
                    [
                        sym("if"),
                        [sym("!="), sym("head"), 0],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("head")], 8, sym("a")]
                    ],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("a")], 16, sym("fd")],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("a")], 56, sym("h")],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("r")], 4104, sym("a")],
                    [
                        sym("store"),
                        sym("i64"),
                        [sym("i64->ptr"), [sym("+"), sym("m"), [sym("shl"), sym("fd"), 3]]],
                        0,
                        sym("a")
                    ],
                    [sym("ret"), sym("a")]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_upb_accept_pop_locked",
            [[sym("r"), sym("i64")], [sym("a"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [
                sym("let"),
                [
                    [sym("head"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("a")], 40]],
                    [sym("end"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("a")], 48]]
                ],
                [sym("if"), [sym("=="), sym("head"), sym("end")], [sym("ret"), -1]],
                [
                    sym("if"),
                    [sym("=="), [sym("+"), sym("head"), 1], sym("end")],
                    [
                        sym("progn"),
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("a")], 40, 0],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("a")], 48, 0]
                    ],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("a")], 40, [sym("+"), sym("head"), 1]]
                ],
                [
                    sym("if"),
                    [sym("!="), sym("r"), 0],
                    [
                        sym("store"),
                        sym("i64"),
                        [sym("i64->ptr"), sym("r")],
                        4176,
                        [sym("-"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 4176], 1]
                    ]
                ],
                [
                    sym("ret"),
                    [
                        sym("zext"),
                        sym("i64"),
                        [
                            sym("load"),
                            sym("i32"),
                            [sym("i64->ptr"), [sym("+"), sym("a"), [sym("shl"), [sym("and"), sym("head"), 65535], 2]]],
                            64
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_upb_accept_push_locked",
            [[sym("r"), sym("i64")], [sym("a"), sym("i64")], [sym("fd"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("head"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("a")], 40]],
                    [sym("tail"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("a")], 48]]
                ],
                [
                    sym("if"),
                    [sym(">="), [sym("-"), sym("tail"), sym("head")], 65536],
                    [sym("progn"), [sym("sys-void"), sym("close"), sym("fd")], [sym("ret")]]
                ],
                [
                    sym("store"),
                    sym("i32"),
                    [sym("i64->ptr"), [sym("+"), sym("a"), [sym("shl"), [sym("and"), sym("tail"), 65535], 2]]],
                    64,
                    [sym("trunc"), sym("i32"), sym("fd")]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("a")], 48, [sym("+"), sym("tail"), 1]],
                [
                    sym("if"),
                    [sym("!="), sym("r"), 0],
                    [
                        sym("store"),
                        sym("i64"),
                        [sym("i64->ptr"), sym("r")],
                        4176,
                        [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 4176], 1]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_upb_accept_detach_locked",
            [[sym("r"), sym("i64")], [sym("a"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("next"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("a")], 0]],
                    [sym("prev"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("a")], 8]],
                    [sym("fd"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("a")], 16]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("prev"), 0],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("r")], 4104, sym("next")],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("prev")], 0, sym("next")]
                ],
                [
                    sym("if"),
                    [sym("!="), sym("next"), 0],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("next")], 8, sym("prev")]
                ],
                [
                    sym("store"),
                    sym("i64"),
                    [
                        sym("i64->ptr"),
                        [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 4096], [sym("shl"), sym("fd"), 3]]
                    ],
                    0,
                    0
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_upb_accept_clear_locked",
            [[sym("r"), sym("i64")], [sym("a"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [
                sym("while"),
                [sym("=="), 1, 1],
                [
                    sym("let"),
                    [[sym("cfd"), sym("i64"), [sym("call"), "rt_acr_upb_accept_pop_locked", sym("r"), sym("a")]]],
                    [sym("if"), [sym("<"), sym("cfd"), 0], [sym("ret")]],
                    [sym("sys-void"), sym("close"), sym("cfd")]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_upb_accept_drop_locked",
            [[sym("sb"), sym("i64")], [sym("r"), sym("i64")], [sym("a"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [sym("call-void"), "rt_acr_upb_accept_detach_locked", sym("r"), sym("a")],
            [sym("call-void"), "rt_acr_upb_accept_clear_locked", sym("r"), sym("a")],
            [
                sym("if"),
                [sym("=="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("a")], 32], 8], 0],
                [sym("sys-void"), sym("munmap"), sym("a"), 266240],
                [
                    sym("progn"),
                    [
                        sym("store"),
                        sym("i64"),
                        [sym("i64->ptr"), sym("a")],
                        0,
                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 56]
                    ],
                    [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("sb")], 56, sym("a")]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_upb_accept_release",
            [[sym("sb"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [
                    sym("or"),
                    [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 64], 0],
                    [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("sb")], 56], 0]
                ],
                [sym("ret")]
            ],
            [sym("call-void"), "rt_spin_lock", sym("sb")],
            [
                sym("let"),
                [[sym("a"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 56]]],
                [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("sb")], 56, 0],
                [sym("call-void"), "rt_spin_unlock", sym("sb")],
                [
                    sym("while"),
                    [sym("!="), sym("a"), 0],
                    [
                        sym("let"),
                        [
                            [sym("next"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("a")], 0]],
                            [sym("h"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("a")], 56]]
                        ],
                        [sym("sys-void"), sym("munmap"), sym("a"), 266240],
                        [sym("call-void"), "rt_acr_tcp_fd_put", sym("h")],
                        [sym("set!"), sym("a"), sym("next")]
                    ]
                ]
            ]
        ]
    ]

# Emit listener token publication and CQE delivery. A waiter owns a raw fd only after unlinking.
# local
def xa_acr_upb_accept_cqe_routines():
    return [
        [
            sym("routine"),
            "rt_acr_upb_accept_arm_locked",
            [[sym("sb"), sym("i64")], [sym("r"), sym("i64")], [sym("a"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("a")], 24], 0],
                [sym("ret"), 1]
            ],
            [
                sym("if"),
                [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("a")], 32], 2], 0],
                [sym("ret"), 0]
            ],
            [
                sym("let"),
                [
                    [
                        sym("id"),
                        sym("i64"),
                        [
                            sym("or"),
                            65536,
                            [
                                sym("call"),
                                "rt_acr_upb_token_locked",
                                sym("r"),
                                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("a")], 16],
                                0
                            ]
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("=="), sym("id"), 65536],
                        [sym("=="), [sym("call"), "rt_acr_uring_enqueue_locked", sym("r"), sym("id"), 0], 0]
                    ],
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
        ],
        [
            sym("routine"),
            "rt_acr_upb_accept_sqe_locked",
            [[sym("r"), sym("i64")], [sym("id"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("fd"), sym("i64"), [sym("-"), [sym("and"), sym("id"), 131071], 65537]],
                    [sym("a"), sym("i64"), [sym("call"), "rt_acr_upb_accept_state", sym("r"), sym("fd")]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("=="), sym("a"), 0],
                        [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("a")], 24], sym("id")],
                        [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("a")], 32], 2], 0]
                    ],
                    [sym("ret"), 1]
                ],
                [
                    sym("let"),
                    [
                        [sym("mode"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 4232]],
                        [sym("f"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("a")], 32]]
                    ],
                    [
                        sym("if"),
                        [
                            sym("=="),
                            [
                                sym("call"),
                                "rt_acr_uring_put_locked",
                                sym("r"),
                                13,
                                sym("fd"),
                                [sym("if"), [sym("=="), sym("mode"), 0], 1, 0],
                                sym("id")
                            ],
                            0
                        ],
                        [sym("ret"), 0]
                    ],
                    [
                        sym("if"),
                        [sym("!="), sym("mode"), 0],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("r")], 4232, 0]
                    ],
                    [
                        sym("if"),
                        [sym("!="), [sym("and"), sym("f"), 4], 0],
                        [
                            sym("store"),
                            sym("i64"),
                            [sym("i64->ptr"), sym("r")],
                            4144,
                            [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 4144], 1]
                        ]
                    ],
                    [
                        sym("store"),
                        sym("i64"),
                        [sym("i64->ptr"), sym("a")],
                        32,
                        [sym("or"), sym("f"), [sym("if"), [sym("=="), sym("mode"), 2], 69, 5]]
                    ]
                ],
                [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), sym("r")],
                    4120,
                    [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 4120], 1]
                ],
                [sym("ret"), 1]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_upb_accept_disarm_locked",
            [[sym("sb"), sym("i64")], [sym("r"), sym("i64")], [sym("a"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("id"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("a")], 24]],
                    [sym("f"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("a")], 32]]
                ],
                [
                    sym("if"),
                    [sym("or"), [sym("=="), sym("id"), 0], [sym("!="), [sym("and"), sym("f"), 18], 0]],
                    [sym("ret")]
                ],
                [
                    sym("if"),
                    [sym("=="), [sym("and"), sym("f"), 1], 0],
                    [sym("progn"), [sym("store"), sym("i64"), [sym("i64->ptr"), sym("a")], 24, 0], [sym("ret")]]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("call"), "rt_acr_uring_cancel_token_locked", sym("r"), sym("id")], 0],
                    [
                        sym("progn"),
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("a")], 32, [sym("or"), sym("f"), 16]],
                        [
                            sym("store"),
                            sym("i64"),
                            [sym("i64->ptr"), sym("r")],
                            4152,
                            [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 4152], 1]
                        ],
                        [
                            sym("if"),
                            [sym("=="), [sym("call"), "rt_acr_uring_local_p", sym("sb")], 0],
                            [sym("call-void"), "rt_acr_uring_kick", sym("sb")]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_upb_accept_has_waiter",
            [[sym("fd"), sym("i64")], [sym("backend"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [
                        sym("w"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("call"), "rt_acr_reactor_fdwt_ptr", sym("fd")]], 0]
                    ]
                ],
                [
                    sym("while"),
                    [sym("!="), sym("w"), 0],
                    [
                        sym("if"),
                        [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 112], sym("backend")],
                        [sym("ret"), 1]
                    ],
                    [sym("set!"), sym("w"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 120]]
                ]
            ],
            [sym("ret"), 0]
        ],
        [
            sym("routine"),
            "rt_acr_upb_accept_idle_locked",
            [[sym("sb"), sym("i64")], [sym("r"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 4200], 0],
                [sym("ret")]
            ],
            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("r")], 4200, 0],
            [
                sym("let"),
                [[sym("a"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 4104]]],
                [
                    sym("while"),
                    [sym("!="), sym("a"), 0],
                    [
                        sym("if"),
                        [
                            sym("and"),
                            [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("a")], 24], 0],
                            [
                                sym("=="),
                                [
                                    sym("call"),
                                    "rt_acr_upb_accept_has_waiter",
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("a")], 16],
                                    6
                                ],
                                0
                            ]
                        ],
                        [sym("call-void"), "rt_acr_upb_accept_disarm_locked", sym("sb"), sym("r"), sym("a")]
                    ],
                    [sym("set!"), sym("a"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("a")], 0]]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_upb_accept_deliver_locked",
            [
                [sym("sb"), sym("i64")],
                [sym("fd"), sym("i64")],
                [sym("res"), sym("i64")],
                [sym("all"), sym("i64")],
                [sym("wake0"), sym("i64")]
            ],
            sym("->"),
            [sym("i64"), sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("wake"), sym("i64"), sym("wake0")]],
                [
                    sym("let-mv"),
                    [[sym("c0"), sym("i64")], [sym("off"), sym("i64")]],
                    [sym("call"), "rt_acr_reactor_fd_iter", [sym("+"), sym("sb"), 24], sym("fd")],
                    [
                        sym("let"),
                        [[sym("w"), sym("i64"), sym("c0")]],
                        [
                            sym("while"),
                            [sym("!="), sym("w"), 0],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("next"),
                                        sym("i64"),
                                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("w"), sym("off")]], 0]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [
                                        sym("and"),
                                        [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 16], sym("fd")],
                                        [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 112], 6]
                                    ],
                                    [
                                        sym("progn"),
                                        [sym("call-void"), "rt_acr_reactor_unlink_locked", [sym("+"), sym("sb"), 24], sym("w")],
                                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 48, sym("res")],
                                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 0, sym("wake")],
                                        [sym("set!"), sym("wake"), sym("w")],
                                        [sym("if"), [sym("=="), sym("all"), 0], [sym("ret"), sym("wake"), 1]]
                                    ]
                                ],
                                [sym("set!"), sym("w"), sym("next")]
                            ]
                        ]
                    ]
                ],
                [sym("ret"), sym("wake"), 0]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_upb_accept_offer_locked",
            [
                [sym("sb"), sym("i64")],
                [sym("r"), sym("i64")],
                [sym("a"), sym("i64")],
                [sym("cfd"), sym("i64")],
                [sym("wake0"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let-mv"),
                [[sym("wake"), sym("i64")], [sym("taken"), sym("i64")]],
                [
                    sym("call"),
                    "rt_acr_upb_accept_deliver_locked",
                    sym("sb"),
                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("a")], 16],
                    [sym("+"), sym("cfd"), 1],
                    0,
                    sym("wake0")
                ],
                [
                    sym("if"),
                    [sym("=="), sym("taken"), 0],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_acr_upb_accept_push_locked", sym("r"), sym("a"), sym("cfd")],
                        [
                            sym("if"),
                            [
                                sym(">="),
                                [
                                    sym("-"),
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("a")], 48],
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("a")], 40]
                                ],
                                128
                            ],
                            [sym("call-void"), "rt_acr_upb_accept_disarm_locked", sym("sb"), sym("r"), sym("a")]
                        ]
                    ]
                ],
                [sym("ret"), sym("wake")]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_upb_accept_cqe_locked",
            [
                [sym("sb"), sym("i64")],
                [sym("r"), sym("i64")],
                [sym("id"), sym("i64")],
                [sym("result"), sym("i64")],
                [sym("flags"), sym("i64")],
                [sym("wake0"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("fd"), sym("i64"), [sym("-"), [sym("and"), sym("id"), 131071], 65537]],
                    [sym("a"), sym("i64"), [sym("call"), "rt_acr_upb_accept_state", sym("r"), sym("fd")]],
                    [sym("terminal"), sym("i64"), [sym("if"), [sym("=="), [sym("and"), sym("flags"), 2], 0], 1, 0]],
                    [sym("wake"), sym("i64"), sym("wake0")]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("=="), sym("a"), 0],
                        [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("a")], 24], sym("id")]
                    ],
                    [
                        sym("progn"),
                        [sym("if"), [sym(">="), sym("result"), 0], [sym("sys-void"), sym("close"), sym("result")]],
                        [sym("ret"), sym("wake")]
                    ]
                ],
                [
                    sym("let"),
                    [
                        [sym("f"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("a")], 32]],
                        [sym("res"), sym("i64"), sym("result")]
                    ],
                    [
                        sym("if"),
                        [sym("!="), sym("terminal"), 0],
                        [
                            sym("progn"),
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("a")], 24, 0],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("a")], 32, [sym("and"), sym("f"), -114]],
                            [
                                sym("if"),
                                [sym("and"), [sym("!="), [sym("and"), sym("f"), 64], 0], [sym(">="), sym("res"), 0]],
                                [sym("progn"), [sym("sys-void"), sym("close"), sym("res")], [sym("set!"), sym("res"), -24]]
                            ]
                        ]
                    ],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("!="), [sym("and"), sym("f"), 2], 0],
                            [sym("=="), sym("res"), -9],
                            [
                                sym("=="),
                                [sym("call"), "rt_acr_tcp_fd_live_p", [sym("load"), sym("i64"), [sym("i64->ptr"), sym("a")], 56]],
                                0
                            ]
                        ],
                        [
                            sym("progn"),
                            [sym("if"), [sym(">="), sym("res"), 0], [sym("sys-void"), sym("close"), sym("res")]],
                            [
                                sym("let-mv"),
                                [[sym("w"), sym("i64")], [sym("_taken"), sym("i64")]],
                                [sym("call"), "rt_acr_upb_accept_deliver_locked", sym("sb"), sym("fd"), -9, 1, sym("wake")],
                                [sym("set!"), sym("wake"), sym("w")]
                            ],
                            [
                                sym("if"),
                                [
                                    sym("and"),
                                    [sym("!="), sym("terminal"), 0],
                                    [sym("!="), [sym("and"), sym("f"), 8], 0],
                                    [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("r")], 216], 0]
                                ],
                                [sym("call-void"), "rt_acr_upb_accept_drop_locked", sym("sb"), sym("r"), sym("a")]
                            ],
                            [sym("ret"), sym("wake")]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym(">="), sym("res"), 0],
                        [
                            sym("progn"),
                            [
                                sym("store"),
                                sym("i64"),
                                [sym("i64->ptr"), sym("r")],
                                4128,
                                [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 4128], 1]
                            ],
                            [
                                sym("if"),
                                [sym("!="), sym("terminal"), 0],
                                [
                                    sym("store"),
                                    sym("i64"),
                                    [sym("i64->ptr"), sym("r")],
                                    4224,
                                    [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 4224], 1]
                                ]
                            ],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("r")], 272, 1],
                            [
                                sym("if"),
                                [sym("u>="), sym("res"), 1048576],
                                [sym("sys-void"), sym("close"), sym("res")],
                                [
                                    sym("set!"),
                                    sym("wake"),
                                    [
                                        sym("call"),
                                        "rt_acr_upb_accept_offer_locked",
                                        sym("sb"),
                                        sym("r"),
                                        sym("a"),
                                        sym("res"),
                                        sym("wake")
                                    ]
                                ]
                            ]
                        ]
                    ],
                    [
                        sym("if"),
                        [
                            sym("and"),
                            [sym("!="), sym("terminal"), 0],
                            [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("r")], 216], 0]
                        ],
                        [
                            sym("if"),
                            [
                                sym("or"),
                                [sym(">="), sym("res"), 0],
                                [sym("=="), sym("res"), -11],
                                [sym("=="), sym("res"), -103],
                                [sym("=="), sym("res"), -4],
                                [sym("=="), sym("res"), -125]
                            ],
                            [
                                sym("if"),
                                [
                                    sym("or"),
                                    [sym("!="), [sym("call"), "rt_acr_upb_accept_has_waiter", sym("fd"), 6], 0],
                                    [
                                        sym("and"),
                                        [sym("!="), [sym("and"), sym("f"), 32], 0],
                                        [
                                            sym("<"),
                                            [
                                                sym("-"),
                                                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("a")], 48],
                                                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("a")], 40]
                                            ],
                                            64
                                        ]
                                    ]
                                ],
                                [sym("call"), "rt_acr_upb_accept_arm_locked", sym("sb"), sym("r"), sym("a")]
                            ],
                            [
                                sym("let-mv"),
                                [[sym("w"), sym("i64")], [sym("_taken"), sym("i64")]],
                                [sym("call"), "rt_acr_upb_accept_deliver_locked", sym("sb"), sym("fd"), sym("res"), 0, sym("wake")],
                                [
                                    sym("let-mv"),
                                    [[sym("retry"), sym("i64")], [sym("_taken"), sym("i64")]],
                                    [sym("call"), "rt_acr_upb_accept_deliver_locked", sym("sb"), sym("fd"), -1000, 1, sym("w")],
                                    [sym("set!"), sym("wake"), sym("retry")]
                                ]
                            ]
                        ]
                    ]
                ],
                [sym("ret"), sym("wake")]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_upb_accept_stat_locked",
            [[sym("r"), sym("i64")], [sym("which"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [
                        sym("off"),
                        sym("i64"),
                        [
                            sym("if"),
                            [sym("<"), sym("which"), 32],
                            [sym("+"), 4120, [sym("shl"), [sym("-"), sym("which"), 27], 3]],
                            [
                                sym("if"),
                                [sym("=="), sym("which"), 32],
                                4176,
                                [
                                    sym("if"),
                                    [sym("=="), sym("which"), 33],
                                    4192,
                                    [sym("+"), 4160, [sym("shl"), [sym("-"), sym("which"), 34], 3]]
                                ]
                            ]
                        ]
                    ]
                ],
                [
                    sym("ret"),
                    [
                        sym("if"),
                        [sym("=="), sym("which"), 38],
                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 4224],
                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], sym("off")]
                    ]
                ]
            ]
        ]
    ]

# Emit listener registration and the accept entry point, both using the handle's existing borrow.
# local
def xa_acr_upb_accept_actor_routines():
    return [
        [
            sym("routine"),
            "rt_acr_upb_accept_kind",
            [[sym("h"), sym("i64")]],
            sym("->"),
            [sym("i64")],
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
                [
                    sym("ret"),
                    [
                        sym("if"),
                        [
                            sym("=="),
                            [
                                sym("load"),
                                sym("i64"),
                                [sym("i64->ptr"), [sym("+"), sym("tbl"), [sym("shl"), [sym("and"), sym("h"), 1048575], 6]]],
                                24
                            ],
                            0
                        ],
                        1,
                        0
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_upb_accept_ring_locked",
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
                        [
                            sym("and"),
                            [sym("!="), sym("r"), 0],
                            [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 240], 8192], 0]
                        ],
                        sym("r"),
                        0
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_upb_accept",
            [[sym("h"), sym("i64")], [sym("fd"), sym("i64")], [sym("tmo"), sym("i64")], [sym("dp"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [
                    sym("or"),
                    [sym("u>="), sym("fd"), 65535],
                    [sym("=="), [sym("call"), "rt_acr_upb_accept_kind", sym("h")], 0]
                ],
                [sym("ret"), -1000]
            ],
            [
                sym("if"),
                [
                    sym("and"),
                    [sym("!="), sym("tmo"), 0],
                    [
                        sym("=="),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_inited"]], 0],
                        0
                    ],
                    [
                        sym("!="),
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
                    ]
                ],
                [sym("call-void"), "rt_acr_reactor_ensure"]
            ],
            [
                sym("if"),
                [
                    sym("or"),
                    [
                        sym("=="),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_inited"]], 0],
                        0
                    ],
                    [
                        sym("=="),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_uring_accept_ok"]], 0],
                        0
                    ]
                ],
                [sym("ret"), -1000]
            ],
            [
                sym("let*"),
                [
                    [
                        sym("tbl"),
                        sym("i64"),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tcp_fd_tbl"]], 0]
                    ],
                    [sym("slot"), sym("i64"), [sym("+"), sym("tbl"), [sym("shl"), [sym("and"), sym("h"), 1048575], 6]]]
                ],
                [
                    sym("while"),
                    [sym("=="), 1, 1],
                    [
                        sym("if"),
                        [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("slot")], 32], 0],
                        [sym("ret"), -1000]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("sb"), sym("i64"), [sym("call"), "rt_acr_reactor_lock_route", sym("fd"), 1]],
                            [sym("r"), sym("i64"), [sym("call"), "rt_acr_upb_accept_ring_locked", sym("sb")]]
                        ],
                        [
                            sym("if"),
                            [sym("=="), [sym("call"), "rt_acr_tcp_fd_live_p", sym("h")], 0],
                            [sym("progn"), [sym("call-void"), "rt_spin_unlock", sym("sb")], [sym("ret"), -9]]
                        ],
                        [
                            sym("if"),
                            [
                                sym("or"),
                                [sym("=="), sym("r"), 0],
                                [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("slot")], 32], 0]
                            ],
                            [sym("progn"), [sym("call-void"), "rt_spin_unlock", sym("sb")], [sym("ret"), -1000]]
                        ],
                        [
                            sym("let"),
                            [
                                [
                                    sym("rc"),
                                    sym("i64"),
                                    [
                                        sym("call"),
                                        "rt_acr_upb_accept_wait_locked",
                                        sym("sb"),
                                        sym("r"),
                                        sym("h"),
                                        sym("fd"),
                                        sym("tmo"),
                                        sym("dp")
                                    ]
                                ]
                            ],
                            [sym("if"), [sym("!="), sym("rc"), -1001], [sym("ret"), sym("rc")]]
                        ]
                    ]
                ]
            ],
            [sym("ret"), -1000]
        ],
        [
            sym("routine"),
            "rt_acr_upb_accept_resume_locked",
            [[sym("sb"), sym("i64")], [sym("r"), sym("i64")], [sym("a"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("f"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("a")], 32]]],
                [
                    sym("if"),
                    [
                        sym("=="),
                        [
                            sym("-"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("a")], 48],
                            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("a")], 40]
                        ],
                        63
                    ],
                    [
                        sym("progn"),
                        [
                            sym("if"),
                            [sym("!="), [sym("and"), sym("f"), 16], 0],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("a")], 32, [sym("or"), sym("f"), 32]],
                            [sym("call"), "rt_acr_upb_accept_arm_locked", sym("sb"), sym("r"), sym("a")]
                        ],
                        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("r")], 4200, 1]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_upb_accept_wait_locked",
            [
                [sym("sb"), sym("i64")],
                [sym("r"), sym("i64")],
                [sym("h"), sym("i64")],
                [sym("fd"), sym("i64")],
                [sym("tmo"), sym("i64")],
                [sym("dp"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("a"), sym("i64"), [sym("call"), "rt_acr_upb_accept_state", sym("r"), sym("fd")]],
                    [
                        sym("act"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 122888]], 0]
                    ],
                    [sym("cfd"), sym("i64"), -1]
                ],
                [
                    sym("if"),
                    [
                        sym("and"),
                        [sym("!="), sym("act"), 0],
                        [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("act")], 192], 2]
                    ],
                    [sym("progn"), [sym("call-void"), "rt_spin_unlock", sym("sb")], [sym("ret"), -4]]
                ],
                [
                    sym("if"),
                    [sym("!="), sym("a"), 0],
                    [
                        sym("progn"),
                        [sym("set!"), sym("cfd"), [sym("call"), "rt_acr_upb_accept_pop_locked", sym("r"), sym("a")]],
                        [
                            sym("if"),
                            [sym(">="), sym("cfd"), 0],
                            [
                                sym("progn"),
                                [
                                    sym("store"),
                                    sym("i64"),
                                    [sym("i64->ptr"), sym("r")],
                                    4136,
                                    [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 4136], 1]
                                ],
                                [sym("call-void"), "rt_acr_upb_accept_resume_locked", sym("sb"), sym("r"), sym("a")]
                            ]
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [sym("<"), sym("cfd"), 0],
                    [
                        sym("progn"),
                        [sym("set!"), sym("cfd"), [sym("sys"), sym("accept4"), sym("fd"), 0, 0, 526336]],
                        [
                            sym("while"),
                            [sym("=="), sym("cfd"), -4],
                            [sym("set!"), sym("cfd"), [sym("sys"), sym("accept4"), sym("fd"), 0, 0, 526336]]
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [sym("or"), [sym("!="), sym("cfd"), -11], [sym("=="), sym("tmo"), 0]],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_spin_unlock", sym("sb")],
                        [sym("if"), [sym("<"), sym("cfd"), 0], [sym("ret"), sym("cfd")]],
                        [
                            sym("tailcall"),
                            "rt_acr_upb_accept_result",
                            sym("act"),
                            sym("h"),
                            sym("fd"),
                            [sym("+"), sym("cfd"), 1]
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [
                        sym("and"),
                        [sym("=="), sym("a"), 0],
                        [
                            sym("or"),
                            [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("r")], 216], 0],
                            [sym("!="), [sym("call"), "rt_acr_upb_accept_has_waiter", sym("fd"), 0], 0],
                            [sym("!="), [sym("call"), "rt_acr_upb_accept_has_waiter", sym("fd"), 2], 0]
                        ]
                    ],
                    [sym("progn"), [sym("call-void"), "rt_spin_unlock", sym("sb")], [sym("ret"), -1000]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("a"), 0],
                    [
                        sym("set!"),
                        sym("a"),
                        [sym("call"), "rt_acr_upb_accept_new_locked", sym("r"), sym("fd"), sym("h")]
                    ]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("=="), sym("a"), 0],
                        [
                            sym("and"),
                            [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("a")], 24], 0],
                            [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("r")], 216], 0]
                        ]
                    ],
                    [sym("progn"), [sym("call-void"), "rt_spin_unlock", sym("sb")], [sym("ret"), -1000]]
                ],
                [
                    sym("let"),
                    [[sym("w"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 208]]], [sym("dl"), sym("i64"), 0]],
                    [
                        sym("if"),
                        [sym(">"), sym("tmo"), 0],
                        [
                            sym("let-mv"),
                            [[sym("deadline"), sym("i64")], [sym("end"), sym("i64")]],
                            [
                                sym("call"),
                                "rt_acr_net_wait_dl",
                                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dp")], 0],
                                sym("tmo")
                            ],
                            [
                                sym("if"),
                                [sym("<"), sym("end"), 0],
                                [sym("progn"), [sym("call-void"), "rt_spin_unlock", sym("sb")], [sym("ret"), -11]]
                            ],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("dp")], 0, sym("deadline")],
                            [sym("set!"), sym("dl"), sym("end")]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("=="), [sym("call"), "rt_acr_upb_accept_arm_locked", sym("sb"), sym("r"), sym("a")], 0],
                        [sym("progn"), [sym("call-void"), "rt_spin_unlock", sym("sb")], [sym("ret"), -1000]]
                    ],
                    [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("r")], 4200, 1],
                    [sym("call-void"), "rt_acr_upb_fill", sym("w"), sym("fd"), sym("h"), 13, 0, sym("dl")],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 112, 6],
                    [
                        sym("let"),
                        [[sym("rc"), sym("i64"), [sym("call"), "rt_acr_upb_park", sym("sb"), sym("w"), 0]]],
                        [sym("if"), [sym("=="), sym("rc"), -1000], [sym("ret"), -1001]],
                        [sym("tailcall"), "rt_acr_upb_accept_result", sym("act"), sym("h"), sym("fd"), sym("rc")]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_upb_accept_result",
            [
                [sym("act"), sym("i64")],
                [sym("h"), sym("i64")],
                [sym("lfd"), sym("i64")],
                [sym("rc"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("<="), sym("rc"), 0],
                [sym("ret"), [sym("if"), [sym("=="), sym("rc"), 0], -11, sym("rc")]]
            ],
            [
                sym("let"),
                [[sym("fd"), sym("i64"), [sym("-"), sym("rc"), 1]]],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("=="), sym("act"), 0],
                        [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("act")], 192], 2]
                    ],
                    [sym("ret"), sym("fd")]
                ],
                [
                    sym("let*"),
                    [
                        [sym("sb"), sym("i64"), [sym("call"), "rt_acr_reactor_lock_home", sym("lfd")]],
                        [sym("r"), sym("i64"), [sym("call"), "rt_acr_upb_accept_ring_locked", sym("sb")]],
                        [
                            sym("a"),
                            sym("i64"),
                            [
                                sym("if"),
                                [sym("=="), sym("r"), 0],
                                0,
                                [sym("call"), "rt_acr_upb_accept_state", sym("r"), sym("lfd")]
                            ]
                        ],
                        [sym("wake"), sym("i64"), 0]
                    ],
                    [
                        sym("if"),
                        [
                            sym("and"),
                            [sym("u<"), sym("fd"), 1048576],
                            [sym("=="), [sym("call"), "rt_acr_tcp_fd_live_p", sym("h")], 1]
                        ],
                        [
                            sym("if"),
                            [sym("!="), [sym("call"), "rt_acr_upb_accept_saved", sym("h"), sym("fd")], -1],
                            [sym("set!"), sym("fd"), -1],
                            [
                                sym("progn"),
                                [
                                    sym("if"),
                                    [
                                        sym("and"),
                                        [sym("=="), sym("a"), 0],
                                        [sym("!="), sym("r"), 0],
                                        [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("r")], 216], 0],
                                        [sym("=="), [sym("call"), "rt_acr_upb_accept_has_waiter", sym("lfd"), 0], 0],
                                        [sym("=="), [sym("call"), "rt_acr_upb_accept_has_waiter", sym("lfd"), 2], 0]
                                    ],
                                    [
                                        sym("set!"),
                                        sym("a"),
                                        [sym("call"), "rt_acr_upb_accept_new_locked", sym("r"), sym("lfd"), sym("h")]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("!="), sym("a"), 0],
                                    [
                                        sym("progn"),
                                        [
                                            sym("set!"),
                                            sym("wake"),
                                            [sym("call"), "rt_acr_upb_accept_offer_locked", sym("sb"), sym("r"), sym("a"), sym("fd"), 0]
                                        ],
                                        [sym("set!"), sym("fd"), -1]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    [sym("call-void"), "rt_acr_upb_unlock_wake", sym("sb"), sym("wake")],
                    [sym("if"), [sym(">="), sym("fd"), 0], [sym("sys-void"), sym("close"), sym("fd")]]
                ],
                [sym("ret"), -4]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_upb_accept_saved",
            [[sym("h"), sym("i64")], [sym("fd"), sym("i64")]],
            sym("->"),
            [sym("i64")],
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
                    [sym("out"), sym("i64"), -1]
                ],
                [
                    sym("if"),
                    [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("ep")], 32], 0],
                    [sym("ret"), -1]
                ],
                [
                    sym("let"),
                    [[sym("lk"), sym("i64"), [sym("call"), "rt_acr_tcp_fd_lock_ptr", sym("h")]]],
                    [sym("call-void"), "rt_spin_lock", sym("lk")],
                    [
                        sym("let"),
                        [[sym("a"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ep")], 32]]],
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym("!="), sym("a"), 0],
                                [sym("!="), [sym("call"), "rt_acr_tcp_fd_slot_locked", sym("h")], 0],
                                [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ep")], 24], 0]
                            ],
                            [
                                sym("if"),
                                [sym("<"), sym("fd"), 0],
                                [
                                    sym("progn"),
                                    [sym("set!"), sym("out"), [sym("call"), "rt_acr_upb_accept_pop_locked", 0, sym("a")]],
                                    [
                                        sym("if"),
                                        [sym("<"), sym("out"), 0],
                                        [
                                            sym("progn"),
                                            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("ep")], 32, 0],
                                            [sym("sys-void"), sym("munmap"), sym("a"), 266240]
                                        ]
                                    ]
                                ],
                                [
                                    sym("progn"),
                                    [sym("call-void"), "rt_acr_upb_accept_push_locked", 0, sym("a"), sym("fd")],
                                    [sym("set!"), sym("out"), sym("fd")]
                                ]
                            ]
                        ]
                    ],
                    [sym("call-void"), "rt_spin_unlock", sym("lk")]
                ],
                [sym("ret"), sym("out")]
            ]
        ]
    ]

# Emit strict listener cancellation and retirement. Only terminal CQEs release active tokens.
# local
def xa_acr_upb_accept_close_routines():
    return [
        [
            sym("routine"),
            "rt_acr_upb_accept_close",
            [[sym("h"), sym("i64")], [sym("fd"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [
                    sym("or"),
                    [
                        sym("=="),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_inited"]], 0],
                        0
                    ],
                    [
                        sym("=="),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_uring_accept_ok"]], 0],
                        0
                    ],
                    [sym("=="), [sym("call"), "rt_acr_upb_accept_kind", sym("h")], 0]
                ],
                [sym("ret"), 0]
            ],
            [
                sym("let"),
                [[sym("sb"), sym("i64"), [sym("call"), "rt_acr_reactor_lock_home", sym("fd")]]],
                [
                    sym("let*"),
                    [
                        [sym("r"), sym("i64"), [sym("call"), "rt_acr_upb_accept_ring_locked", sym("sb")]],
                        [
                            sym("a"),
                            sym("i64"),
                            [
                                sym("if"),
                                [sym("=="), sym("r"), 0],
                                0,
                                [sym("call"), "rt_acr_upb_accept_state", sym("r"), sym("fd")]
                            ]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("=="), sym("a"), 0],
                        [sym("progn"), [sym("call-void"), "rt_spin_unlock", sym("sb")], [sym("ret"), 0]]
                    ],
                    [
                        sym("let"),
                        [
                            [sym("bits"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("a")], 32]],
                            [sym("id"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("a")], 24]]
                        ],
                        [
                            sym("if"),
                            [sym("or"), [sym("=="), sym("id"), 0], [sym("=="), [sym("and"), sym("bits"), 1], 0]],
                            [
                                sym("progn"),
                                [sym("call-void"), "rt_acr_upb_accept_drop_locked", sym("sb"), sym("r"), sym("a")],
                                [sym("call-void"), "rt_spin_unlock", sym("sb")],
                                [sym("ret"), 0]
                            ]
                        ],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("a")], 32, [sym("or"), sym("bits"), 2]],
                        [sym("call-void"), "rt_acr_upb_accept_clear_locked", sym("r"), sym("a")],
                        [
                            sym("if"),
                            [sym("=="), [sym("and"), sym("bits"), 16], 0],
                            [
                                sym("progn"),
                                [
                                    sym("store"),
                                    sym("i64"),
                                    [sym("i64->ptr"), sym("r")],
                                    4152,
                                    [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 4152], 1]
                                ],
                                [sym("call"), "rt_acr_uring_cancel_token_locked", sym("r"), sym("id")]
                            ]
                        ]
                    ],
                    [sym("call-void"), "rt_spin_unlock", sym("sb")]
                ],
                [sym("call-void"), "rt_acr_uring_close_sync", sym("sb"), 0, 1],
                [sym("tailcall"), "rt_acr_upb_accept_await", sym("sb"), sym("fd")]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_upb_accept_await",
            [[sym("sb"), sym("i64")], [sym("fd"), sym("i64")]],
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
                    ],
                    [sym("ts"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 16]]],
                    [sym("tries"), sym("i64"), 0]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ts")], 0, 0],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ts")], 8, 20000],
                [
                    sym("while"),
                    [sym("=="), 1, 1],
                    [sym("call-void"), "rt_spin_lock", sym("sb")],
                    [
                        sym("let*"),
                        [
                            [sym("r"), sym("i64"), [sym("call"), "rt_acr_upb_accept_ring_locked", sym("sb")]],
                            [
                                sym("a"),
                                sym("i64"),
                                [
                                    sym("if"),
                                    [sym("=="), sym("r"), 0],
                                    0,
                                    [sym("call"), "rt_acr_upb_accept_state", sym("r"), sym("fd")]
                                ]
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
                                sym("progn"),
                                [
                                    sym("if"),
                                    [sym("!="), sym("a"), 0],
                                    [sym("call-void"), "rt_acr_upb_accept_drop_locked", sym("sb"), sym("r"), sym("a")]
                                ],
                                [sym("call-void"), "rt_spin_unlock", sym("sb")],
                                [sym("ret"), 0]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym(">="), sym("tries"), 64],
                            [
                                sym("progn"),
                                [sym("sys-void"), sym("shutdown"), sym("fd"), 2],
                                [
                                    sym("store"),
                                    sym("i64"),
                                    [sym("i64->ptr"), sym("a")],
                                    32,
                                    [sym("or"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("a")], 32], 8]
                                ],
                                [sym("call-void"), "rt_acr_uring_kick", sym("sb")],
                                [sym("call-void"), "rt_spin_unlock", sym("sb")],
                                [sym("ret"), 1]
                            ]
                        ]
                    ],
                    [sym("call-void"), "rt_spin_unlock", sym("sb")],
                    [
                        sym("if"),
                        [sym("=="), [sym("and"), sym("tries"), 15], 0],
                        [sym("call-void"), "rt_acr_uring_kick", sym("sb")]
                    ],
                    [
                        sym("if"),
                        [sym("!="), sym("cw"), 0],
                        [sym("call-void"), "rt_acr_reactor_poll_shard", sym("cw"), 0, 0, 0, 0]
                    ],
                    [sym("if"), [sym(">"), sym("tries"), 8], [sym("sys-void"), sym("nanosleep"), sym("ts"), 0]],
                    [sym("set!"), sym("tries"), [sym("+"), sym("tries"), 1]]
                ],
                [sym("ret"), 0]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_upb_accept_retire_locked",
            [[sym("sb"), sym("i64")], [sym("r"), sym("i64")], [sym("wake0"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("a"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 4104]],
                    [sym("wake"), sym("i64"), sym("wake0")]
                ],
                [sym("if"), [sym("=="), sym("a"), 0], [sym("ret"), sym("wake")]],
                [
                    sym("let"),
                    [
                        [sym("tailp"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 64]],
                        [sym("headp"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 56]]
                    ],
                    [
                        sym("store-rel"),
                        sym("i32"),
                        [sym("i64->ptr"), sym("tailp")],
                        0,
                        [sym("load-acq"), sym("i32"), [sym("i64->ptr"), sym("headp")], 0]
                    ],
                    [
                        sym("while"),
                        [sym("!="), sym("a"), 0],
                        [
                            sym("let*"),
                            [
                                [sym("fd"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("a")], 16]],
                                [sym("id"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("a")], 24]],
                                [
                                    sym("tail"),
                                    sym("i64"),
                                    [sym("zext"), sym("i64"), [sym("load-acq"), sym("i32"), [sym("i64->ptr"), sym("headp")], 0]]
                                ]
                            ],
                            [
                                sym("if"),
                                [
                                    sym("and"),
                                    [sym("!="), sym("id"), 0],
                                    [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("a")], 32], 1], 0]
                                ],
                                [
                                    sym("progn"),
                                    [
                                        sym("call-void"),
                                        "rt_acr_uring_sqe",
                                        sym("r"),
                                        sym("tail"),
                                        14,
                                        -1,
                                        sym("id"),
                                        [sym("xor"), sym("id"), -1]
                                    ],
                                    [
                                        sym("store-rel"),
                                        sym("i32"),
                                        [sym("i64->ptr"), sym("tailp")],
                                        0,
                                        [sym("trunc"), sym("i32"), [sym("+"), sym("tail"), 1]]
                                    ],
                                    [
                                        sym("set!"),
                                        sym("wake"),
                                        [sym("call"), "rt_acr_upb_accept_retire_cancel_locked", sym("sb"), sym("r"), sym("wake")]
                                    ],
                                    [
                                        sym("store-rel"),
                                        sym("i32"),
                                        [sym("i64->ptr"), sym("tailp")],
                                        0,
                                        [sym("load-acq"), sym("i32"), [sym("i64->ptr"), sym("headp")], 0]
                                    ]
                                ]
                            ],
                            [
                                sym("let-mv"),
                                [[sym("w"), sym("i64")], [sym("_taken"), sym("i64")]],
                                [sym("call"), "rt_acr_upb_accept_deliver_locked", sym("sb"), sym("fd"), -1000, 1, sym("wake")],
                                [sym("set!"), sym("wake"), sym("w")]
                            ]
                        ],
                        [sym("set!"), sym("a"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("a")], 0]]
                    ]
                ],
                [
                    sym("set!"),
                    sym("wake"),
                    [sym("call"), "rt_acr_upb_accept_drain_locked", sym("sb"), sym("r"), sym("wake"), 6]
                ],
                [
                    sym("while"),
                    [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 4104], 0],
                    [
                        sym("call-void"),
                        "rt_acr_upb_accept_save_locked",
                        sym("sb"),
                        sym("r"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 4104]
                    ]
                ],
                [sym("ret"), sym("wake")]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_upb_accept_save_locked",
            [[sym("sb"), sym("i64")], [sym("r"), sym("i64")], [sym("a"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("h"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("a")], 56]],
                    [sym("lk"), sym("i64"), [sym("call"), "rt_acr_tcp_fd_lock_ptr", sym("h")]]
                ],
                [sym("call-void"), "rt_spin_lock", sym("lk")],
                [
                    sym("let"),
                    [[sym("ep"), sym("i64"), [sym("call"), "rt_acr_tcp_fd_slot_locked", sym("h")]]],
                    [
                        sym("if"),
                        [
                            sym("and"),
                            [sym("!="), sym("ep"), 0],
                            [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ep")], 24], 0]
                        ],
                        [
                            sym("progn"),
                            [sym("call-void"), "rt_acr_upb_accept_detach_locked", sym("r"), sym("a")],
                            [
                                sym("let"),
                                [[sym("old"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ep")], 32]]],
                                [
                                    sym("if"),
                                    [sym("=="), sym("old"), 0],
                                    [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("ep")], 32, sym("a")],
                                    [
                                        sym("progn"),
                                        [
                                            sym("let"),
                                            [[sym("fd"), sym("i64"), [sym("call"), "rt_acr_upb_accept_pop_locked", sym("r"), sym("a")]]],
                                            [
                                                sym("while"),
                                                [sym(">="), sym("fd"), 0],
                                                [sym("call-void"), "rt_acr_upb_accept_push_locked", 0, sym("old"), sym("fd")],
                                                [sym("set!"), sym("fd"), [sym("call"), "rt_acr_upb_accept_pop_locked", sym("r"), sym("a")]]
                                            ]
                                        ],
                                        [sym("sys-void"), sym("munmap"), sym("a"), 266240]
                                    ]
                                ]
                            ],
                            [sym("call-void"), "rt_spin_unlock", sym("lk")],
                            [sym("ret")]
                        ]
                    ]
                ],
                [sym("call-void"), "rt_spin_unlock", sym("lk")],
                [sym("call-void"), "rt_acr_upb_accept_drop_locked", sym("sb"), sym("r"), sym("a")]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_upb_accept_retire_cancel_locked",
            [[sym("sb"), sym("i64")], [sym("r"), sym("i64")], [sym("wake0"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("wake"), sym("i64"), sym("wake0")]],
                [
                    sym("while"),
                    [sym("!="), [sym("call"), "rt_acr_uring_pending", sym("r")], 0],
                    [
                        sym("let"),
                        [[sym("rc"), sym("i64"), [sym("call"), "rt_acr_uring_enter", sym("r"), 1, 0, 1, 0, 0]]],
                        [
                            sym("set!"),
                            sym("wake"),
                            [sym("call"), "rt_acr_upb_accept_drain_locked", sym("sb"), sym("r"), sym("wake"), 2]
                        ],
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym("<"), sym("rc"), 0],
                                [sym("!="), sym("rc"), -4],
                                [sym("!="), sym("rc"), -16],
                                [sym("!="), sym("rc"), -11]
                            ],
                            [sym("break")]
                        ]
                    ]
                ],
                [sym("ret"), sym("wake")]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_upb_accept_drain_locked",
            [
                [sym("sb"), sym("i64")],
                [sym("r"), sym("i64")],
                [sym("wake0"), sym("i64")],
                [sym("mask"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("wake"), sym("i64"), sym("wake0")]],
                [
                    sym("while"),
                    [sym("=="), 1, 1],
                    [
                        sym("while"),
                        [sym("!="), [sym("call"), "rt_acr_uring_cq_ready", sym("r")], 0],
                        [
                            sym("set!"),
                            sym("wake"),
                            [sym("call"), "rt_acr_uring_harvest_locked", sym("sb"), sym("r"), sym("wake")]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("=="), [sym("and"), [sym("call"), "rt_acr_uring_needs_enter", sym("r")], sym("mask")], 0],
                        [sym("ret"), sym("wake")]
                    ],
                    [
                        sym("let"),
                        [[sym("rc"), sym("i64"), [sym("call"), "rt_acr_uring_enter", sym("r"), 0, 0, 1, 0, 0]]],
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym("<"), sym("rc"), 0],
                                [sym("!="), sym("rc"), -4],
                                [sym("!="), sym("rc"), -16],
                                [sym("!="), sym("rc"), -11]
                            ],
                            [
                                sym("progn"),
                                [
                                    sym("while"),
                                    [sym("!="), [sym("call"), "rt_acr_uring_cq_ready", sym("r")], 0],
                                    [
                                        sym("set!"),
                                        sym("wake"),
                                        [sym("call"), "rt_acr_uring_harvest_locked", sym("sb"), sym("r"), sym("wake")]
                                    ]
                                ],
                                [sym("ret"), sym("wake")]
                            ]
                        ]
                    ]
                ],
                [sym("ret"), sym("wake")]
            ]
        ]
    ]

# Emit ordinary SEND/RECV SQE staging without touching SEND_ZC ownership or test state.
# The zero-copy variant shares the same SQ layout but publishes an independent slab.
# local
def xa_acr_upb_put_sqe_form(zc):
    return [sym("routine"), ("rt_acr_upb_put_zc_sqe" if al_truthy(zc) else "rt_acr_upb_put_sqe"), [[sym("r"), sym("i64")], [sym("id"), sym("i64")], [sym("w"), sym("i64")], [sym("ms"), sym("i64")]], sym("->"), [sym("i64")], [sym("attrs"), sym("noguard")], [sym("if"), [sym("and"), [sym(">="), [sym("call"), "rt_acr_uring_pending", sym("r")], [sym("call"), "rt_acr_uring_batch_limit", sym("r")]], [sym("=="), [sym("call"), "rt_acr_uring_flush_locked", sym("r")], 0]], [sym("ret"), 0]], [sym("let*"), [[sym("st"), sym("ptr"), [sym("i64->ptr"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 64]]], [sym("tail"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("st"), 0]]], [sym("slot"), sym("i64"), [sym("and"), sym("tail"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 80]]], [sym("p"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 24], [sym("shl"), sym("slot"), 6]]]]], *(
        [[sym("call-void"), "rt_acr_zc_publish", sym("r"), sym("id"), sym("w")]]
        if al_truthy(zc)
        else None
    ), [sym("store"), sym("i64"), sym("p"), 0, [sym("or"), (524335 if al_truthy(zc) else [sym("if"), [sym("!="), sym("ms"), 0], 204827, 26]), [sym("shl"), [sym("-"), [sym("and"), sym("id"), 131071], 1], 32]]], [sym("store"), sym("i64"), sym("p"), 8, 0], [sym("store"), sym("i64"), sym("p"), 16, [sym("if"), [sym("!="), sym("ms"), 0], 0, [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 184]]], [sym("store"), sym("i64"), sym("p"), 24, [sym("if"), [sym("!="), sym("ms"), 0], 0, [sym("or"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 192], [sym("shl"), 16384, 32]]]], [sym("store"), sym("i64"), sym("p"), 32, sym("id")], [sym("store"), sym("i64"), sym("p"), 40, sym("ms")], [sym("store"), sym("i64"), sym("p"), 48, 0], [sym("store"), sym("i64"), sym("p"), 56, 0], [sym("store"), sym("i32"), [sym("i64->ptr"), [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 72], [sym("shl"), sym("slot"), 2]]], 0, [sym("trunc"), sym("i32"), sym("slot")]], [sym("store-rel"), sym("i32"), sym("st"), 0, [sym("trunc"), sym("i32"), [sym("+"), sym("tail"), 1]]], [sym("let"), [[sym("off"), sym("i64"), [sym("if"), [sym("!="), sym("ms"), 0], 320, 328]]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("r")], sym("off"), [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], sym("off")], 1]]], *(
        [
            [
                sym("if"),
                [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 4320], 0],
                [
                    sym("progn"),
                    [
                        sym("if"),
                        [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 4320], 3],
                        [sym("call"), "rt_acr_uring_flush_locked", sym("r")]
                    ],
                    [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("r")], 216, 1],
                    [sym("ret"), 0]
                ]
            ]
        ]
        if al_truthy(zc)
        else None
    ), [sym("ret"), 1]]]

# Return the SQE and stash routines, including the forget hook for a closing fd.
# local
def xa_acr_upb_stash_routines():
    return [[sym("routine"), "rt_acr_upb_sqe_locked", [[sym("r"), sym("i64")], [sym("id"), sym("i64")], [sym("w"), sym("i64")]], sym("->"), [sym("i64")], [sym("attrs"), sym("noguard")], [sym("if"), [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("r")], 216], 0], [sym("ret"), 0]], [sym("let"), [[sym("kind"), sym("i64"), [sym("shr"), sym("id"), 60]]], [sym("if"), [sym("=="), sym("kind"), 6], [sym("progn"), [sym("if"), [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("call"), "rt_acr_upb_ent", sym("r"), [sym("-"), [sym("and"), sym("id"), 131071], 1]]], 0], sym("id")], [sym("ret"), 1]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("r")], 192, [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 192], 1]], [sym("tailcall"), "rt_acr_upb_put_sqe", sym("r"), sym("id"), sym("w"), 1]]], [sym("if"), [sym("=="), sym("kind"), 4], [sym("if"), [sym("u>"), [sym("and"), sym("id"), 131071], 65536], [sym("tailcall"), "rt_acr_upb_accept_sqe_locked", sym("r"), sym("id")], [sym("tailcall"), "rt_acr_upb_put_sqe", sym("r"), sym("id"), sym("w"), 0]]], [sym("if"), [sym("=="), sym("kind"), 5], [sym("tailcall"), "rt_acr_udp_stage", sym("r"), sym("id")]], [sym("tailcall"), "rt_acr_upb_put_zc_sqe", sym("r"), sym("id"), sym("w"), 0]]], xa_acr_upb_put_sqe_form(None), xa_acr_upb_put_sqe_form(True), [sym("routine"), "rt_acr_upb_push_locked", [[sym("r"), sym("i64")], [sym("e"), sym("i64")], [sym("bid"), sym("i64")], [sym("n"), sym("i64")]], sym("->"), None, [sym("attrs"), sym("noguard")], [sym("let*"), [[sym("meta"), sym("i64"), [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 4064], 4096]], [sym("m"), sym("i64"), [sym("+"), sym("meta"), [sym("shl"), sym("bid"), 3]]], [sym("tail"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("e")], 12]]]], [sym("store"), sym("i32"), [sym("i64->ptr"), sym("m")], 0, [sym("trunc"), sym("i32"), 0]], [sym("store"), sym("i32"), [sym("i64->ptr"), sym("m")], 4, [sym("trunc"), sym("i32"), sym("n")]], [sym("if"), [sym("!="), sym("tail"), 0], [sym("store"), sym("i32"), [sym("i64->ptr"), [sym("+"), sym("meta"), [sym("shl"), [sym("-"), sym("tail"), 1], 3]]], 0, [sym("trunc"), sym("i32"), [sym("+"), sym("bid"), 1]]], [sym("store"), sym("i32"), [sym("i64->ptr"), sym("e")], 8, [sym("trunc"), sym("i32"), [sym("+"), sym("bid"), 1]]]], [sym("store"), sym("i32"), [sym("i64->ptr"), sym("e")], 12, [sym("trunc"), sym("i32"), [sym("+"), sym("bid"), 1]]]]], [sym("routine"), "rt_acr_upb_take_locked", [[sym("r"), sym("i64")], [sym("e"), sym("i64")], [sym("dst"), sym("i64")], [sym("max"), sym("i64")]], sym("->"), [sym("i64")], [sym("attrs"), sym("noguard")], [sym("let"), [[sym("got"), sym("i64"), 0], [sym("meta"), sym("i64"), [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 4064], 4096]], [sym("base"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 4072]]], [sym("while"), [sym("and"), [sym("<"), sym("got"), sym("max")], [sym("!="), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("e")], 8], [sym("trunc"), sym("i32"), 0]]], [sym("let*"), [[sym("bid"), sym("i64"), [sym("-"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("e")], 8]], 1]], [sym("m"), sym("i64"), [sym("+"), sym("meta"), [sym("shl"), sym("bid"), 3]]], [sym("off"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("e")], 16]], [sym("left"), sym("i64"), [sym("-"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("m")], 4]], sym("off")]], [sym("k"), sym("i64"), [sym("if"), [sym(">"), sym("left"), [sym("-"), sym("max"), sym("got")]], [sym("-"), sym("max"), sym("got")], sym("left")]]], [sym("if"), [sym(">"), sym("k"), 0], [sym("memcpy"), [sym("i64->ptr"), [sym("+"), sym("dst"), sym("got")]], [sym("i64->ptr"), [sym("+"), [sym("+"), sym("base"), [sym("shl"), sym("bid"), 12]], sym("off")]], sym("k")]], [sym("set!"), sym("got"), [sym("+"), sym("got"), sym("k")]], [sym("if"), [sym("=="), sym("k"), sym("left")], [sym("progn"), [sym("store"), sym("i32"), [sym("i64->ptr"), sym("e")], 8, [sym("load"), sym("i32"), [sym("i64->ptr"), sym("m")], 0]], [sym("if"), [sym("=="), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("e")], 8], [sym("trunc"), sym("i32"), 0]], [sym("store"), sym("i32"), [sym("i64->ptr"), sym("e")], 12, [sym("trunc"), sym("i32"), 0]]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("e")], 16, 0], [sym("call-void"), "rt_acr_upb_recycle_locked", sym("r"), sym("bid")]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("e")], 16, [sym("+"), sym("off"), sym("k")]]]]], [sym("ret"), sym("got")]]], [sym("routine"), "rt_acr_upb_forget_locked", [[sym("sb"), sym("i64")], [sym("r"), sym("i64")], [sym("fd"), sym("i64")]], sym("->"), [sym("i64")], [sym("attrs"), sym("noguard")], [sym("if"), [sym("or"), [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 4064], 0], [sym("u>="), sym("fd"), 65536]], [sym("ret"), 0]], [sym("let*"), [[sym("e"), sym("i64"), [sym("call"), "rt_acr_upb_ent", sym("r"), sym("fd")]], [sym("id"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("e")], 0]], [sym("meta"), sym("i64"), [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 4064], 4096]]], [sym("while"), [sym("!="), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("e")], 8], [sym("trunc"), sym("i32"), 0]], [sym("let"), [[sym("bid"), sym("i64"), [sym("-"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("e")], 8]], 1]]], [sym("store"), sym("i32"), [sym("i64->ptr"), sym("e")], 8, [sym("load"), sym("i32"), [sym("i64->ptr"), [sym("+"), sym("meta"), [sym("shl"), sym("bid"), 3]]], 0]], [sym("call-void"), "rt_acr_upb_recycle_locked", sym("r"), sym("bid")]]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("e")], 0, 0], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("e")], 8, 0], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("e")], 16, 0], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("e")], 24, 0], [sym("if"), [sym("!="), sym("id"), 0], [sym("progn"), [sym("store"), sym("i64"), [sym("i64->ptr"), sym("r")], 208, [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 208], 1]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("r")], 360, [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 360], 1]], [sym("if"), [sym("=="), [sym("call"), "rt_acr_uring_cancel_token_locked", sym("r"), sym("id")], 0], [sym("ret"), 2]], [sym("if"), [sym("!="), [sym("call"), "rt_acr_uring_local_p", sym("sb")], 0], [sym("ret"), 1]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("r")], 248, [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 248], 1]], [sym("call-void"), "rt_acr_uring_kick", sym("sb")]]], [sym("ret"), 0]]]]

# Return the direct single-reader CQE->waiter fast-delivery form for rt_acr_upb_ms_cqe_locked.
# local
def xa_acr_upb_ms_cqe_fast_form():
    return [
        sym("if"),
        [
            sym("and"),
            [sym("!="), sym("buf"), 0],
            [sym(">"), sym("res"), 0],
            [
                sym("=="),
                [sym("load"), sym("i32"), [sym("i64->ptr"), sym("e")], 8],
                [sym("trunc"), sym("i32"), 0]
            ]
        ],
        [
            sym("let*"),
            [
                [
                    sym("fdst"),
                    sym("i64"),
                    [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_fdst"]], 0]
                ],
                [
                    sym("slot"),
                    sym("i64"),
                    [sym("if"), [sym("!="), sym("fdst"), 0], [sym("+"), sym("fdst"), [sym("shl"), sym("fd"), 6]], 0]
                ],
                [
                    sym("w"),
                    sym("i64"),
                    [
                        sym("if"),
                        [sym("!="), sym("slot"), 0],
                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("slot")], 8],
                        0
                    ]
                ]
            ],
            [
                sym("if"),
                [
                    sym("and"),
                    [sym("!="), sym("w"), 0],
                    [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 112], 4],
                    [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 120], 0],
                    [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 88], 0],
                    [sym("<="), sym("res"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 192]]
                ],
                [
                    sym("let*"),
                    [
                        [sym("base"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 4072]],
                        [sym("ring"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 4064]],
                        [sym("tail"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 4080]],
                        [
                            sym("re"),
                            sym("i64"),
                            [
                                sym("+"),
                                sym("ring"),
                                [
                                    sym("shl"),
                                    [
                                        sym("and"),
                                        sym("tail"),
                                        [sym("-"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 376], 1]
                                    ],
                                    4
                                ]
                            ]
                        ],
                        [sym("nxt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 0]],
                        [sym("prv"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 8]],
                        [sym("rem"), sym("i64"), [sym("-"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 32], 1]]
                    ],
                    [
                        sym("memcpy"),
                        [sym("i64->ptr"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 184]],
                        [sym("i64->ptr"), [sym("+"), sym("base"), [sym("shl"), sym("bid"), 12]]],
                        sym("res")
                    ],
                    [
                        sym("store"),
                        sym("i64"),
                        [sym("i64->ptr"), sym("re")],
                        0,
                        [sym("+"), sym("base"), [sym("shl"), sym("bid"), 12]]
                    ],
                    [sym("store"), sym("i32"), [sym("i64->ptr"), sym("re")], 8, [sym("trunc"), sym("i32"), 4096]],
                    [sym("store"), sym("i16"), [sym("i64->ptr"), sym("re")], 12, [sym("trunc"), sym("i16"), sym("bid")]],
                    [sym("set!"), sym("tail"), [sym("and"), [sym("+"), sym("tail"), 1], 65535]],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("r")], 4080, sym("tail")],
                    [
                        sym("store-rel"),
                        sym("i16"),
                        [sym("i64->ptr"), sym("ring")],
                        14,
                        [sym("trunc"), sym("i16"), sym("tail")]
                    ],
                    [
                        sym("store"),
                        sym("i64"),
                        [sym("i64->ptr"), sym("r")],
                        344,
                        [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 344], 1]
                    ],
                    [
                        sym("if"),
                        [sym("=="), [sym("and"), sym("flags"), 2], 0],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("e")], 0, 0]
                    ],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("r")], 272, 1],
                    [
                        sym("if"),
                        [sym("!="), [sym("and"), sym("flags"), 2], 0],
                        [
                            sym("store"),
                            sym("i64"),
                            [sym("i64->ptr"), sym("r")],
                            200,
                            [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 200], 1]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("!="), sym("prv"), 0],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("prv")], 0, sym("nxt")],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sb")], 24, sym("nxt")]
                    ],
                    [
                        sym("if"),
                        [sym("!="), sym("nxt"), 0],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("nxt")], 8, sym("prv")]
                    ],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("slot")], 8, 0],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 8, 0],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 120, 0],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 128, 0],
                    [
                        sym("if"),
                        [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 280], sym("w")],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("r")], 280, sym("nxt")]
                    ],
                    [
                        sym("if"),
                        [sym("=="), sym("rem"), 0],
                        [
                            sym("progn"),
                            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("sb")], 80, 0],
                            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("sb")], 40, 0]
                        ]
                    ],
                    [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("sb")], 32, sym("rem")],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 48, sym("res")],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 0, sym("wake0")],
                    [sym("ret"), sym("w")]
                ]
            ]
        ]
    ]

# Return the completion-side routines: multishot RECV and SEND CQE delivery, SEND
# cancellation and ring teardown. Each keeps kernel-visible memory reserved until it is safe.
# local
def xa_acr_upb_cqe_routines():
    return [[sym("routine"), "rt_acr_upb_dirty_mark_locked", [[sym("r"), sym("i64")], [sym("fd"), sym("i64")]], sym("->"), None, [sym("attrs"), sym("noguard")], [sym("let"), [[sym("e"), sym("i64"), [sym("call"), "rt_acr_upb_ent", sym("r"), sym("fd")]]], [sym("if"), [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("e")], 16], -4294967296], 0], [sym("ret")]], [sym("let"), [[sym("tail"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 4216]]], [sym("if"), [sym("=="), sym("tail"), 0], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("r")], 4208, [sym("+"), sym("fd"), 1]], [sym("let"), [[sym("te"), sym("i64"), [sym("call"), "rt_acr_upb_ent", sym("r"), [sym("-"), sym("tail"), 1]]]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("te")], 16, [sym("or"), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("te")], 16], 4294967295], [sym("shl"), [sym("+"), sym("fd"), 2], 32]]]]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("r")], 4216, [sym("+"), sym("fd"), 1]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("e")], 16, [sym("or"), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("e")], 16], 4294967295], [sym("shl"), 1, 32]]]]]], [sym("routine"), "rt_acr_upb_ms_cqe_locked", [[sym("sb"), sym("i64")], [sym("r"), sym("i64")], [sym("id"), sym("i64")], [sym("res"), sym("i64")], [sym("flags"), sym("i64")], [sym("wake0"), sym("i64")]], sym("->"), [sym("i64")], [sym("attrs"), sym("noguard")], [sym("let*"), [[sym("fd"), sym("i64"), [sym("-"), [sym("and"), sym("id"), 131071], 1]], [sym("e"), sym("i64"), [sym("call"), "rt_acr_upb_ent", sym("r"), sym("fd")]], [sym("bid"), sym("i64"), [sym("and"), [sym("shr"), sym("flags"), 16], 65535]], [sym("buf"), sym("i64"), [sym("if"), [sym("and"), [sym("!="), [sym("and"), sym("flags"), 1], 0], [sym("!="), sym("res"), -105], [sym("u<"), sym("bid"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 376]]], 1, 0]]], [sym("if"), [sym("!="), sym("buf"), 0], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("r")], 336, [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 336], 1]]], [sym("if"), [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("e")], 0], sym("id")], [sym("progn"), [sym("if"), [sym("!="), sym("buf"), 0], [sym("call-void"), "rt_acr_upb_recycle_locked", sym("r"), sym("bid")]], [sym("ret"), sym("wake0")]]], xa_acr_upb_ms_cqe_fast_form(), [sym("if"), [sym("!="), sym("buf"), 0], [sym("if"), [sym(">"), sym("res"), 0], [sym("call-void"), "rt_acr_upb_push_locked", sym("r"), sym("e"), sym("bid"), sym("res")], [sym("call-void"), "rt_acr_upb_recycle_locked", sym("r"), sym("bid")]]], [sym("if"), [sym("=="), [sym("and"), sym("flags"), 2], 0], [sym("progn"), [sym("store"), sym("i64"), [sym("i64->ptr"), sym("e")], 0, 0], [sym("if"), [sym("=="), sym("res"), -105], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("r")], 352, [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 352], 1]]], [sym("if"), [sym("or"), [sym("=="), sym("res"), 0], [sym("and"), [sym("<"), sym("res"), 0], [sym("!="), sym("res"), -105], [sym("!="), sym("res"), -125]]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("e")], 24, [sym("if"), [sym("=="), sym("res"), 0], 1, sym("res")]]]]], [sym("if"), [sym(">"), sym("res"), 0], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("r")], 272, 1]], [sym("if"), [sym("!="), [sym("and"), sym("flags"), 2], 0], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("r")], 200, [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 200], 1]]], [sym("call-void"), "rt_acr_upb_dirty_mark_locked", sym("r"), sym("fd")], [sym("ret"), sym("wake0")]]], [sym("routine"), "rt_acr_upb_deliver_locked", [[sym("sb"), sym("i64")], [sym("r"), sym("i64")], [sym("fd"), sym("i64")], [sym("wake0"), sym("i64")]], sym("->"), [sym("i64")], [sym("attrs"), sym("noguard")], [sym("let"), [[sym("e"), sym("i64"), [sym("call"), "rt_acr_upb_ent", sym("r"), sym("fd")]], [sym("wake"), sym("i64"), sym("wake0")]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("e")], 16, [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("e")], 16], 4294967295]], [sym("let-mv"), [[sym("c0"), sym("i64")], [sym("noff"), sym("i64")]], [sym("call"), "rt_acr_reactor_fd_iter", [sym("+"), sym("sb"), 24], sym("fd")], [sym("let"), [[sym("w"), sym("i64"), sym("c0")]], [sym("while"), [sym("!="), sym("w"), 0], [sym("let"), [[sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("w"), sym("noff")]], 0]]], [sym("if"), [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 112], 4], [sym("let"), [[sym("rc"), sym("i64"), [sym("call"), "rt_acr_upb_take_locked", sym("r"), sym("e"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 184], [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 192]]]], [sym("if"), [sym("=="), sym("rc"), 0], [sym("let"), [[sym("end"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("e")], 24]]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("e")], 24, 0], [sym("set!"), sym("rc"), [sym("if"), [sym("=="), sym("end"), 1], -2000, [sym("if"), [sym("!="), sym("end"), 0], sym("end"), [sym("if"), [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("e")], 0], 0], -105, 0]]]]]], [sym("if"), [sym("=="), sym("rc"), 0], [sym("ret"), sym("wake")]], [sym("call-void"), "rt_acr_reactor_unlink_locked", [sym("+"), sym("sb"), 24], sym("w")], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 48, sym("rc")], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 0, sym("wake")], [sym("set!"), sym("wake"), sym("w")]]], [sym("set!"), sym("w"), sym("n")]]]]], [sym("ret"), sym("wake")]]], [sym("routine"), "rt_acr_upb_flush_dirty_locked", [[sym("sb"), sym("i64")], [sym("r"), sym("i64")], [sym("wake0"), sym("i64")]], sym("->"), [sym("i64")], [sym("attrs"), sym("noguard")], [sym("if"), [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 4064], 0], [sym("ret"), sym("wake0")]], [sym("let"), [[sym("wake"), sym("i64"), sym("wake0")]], [sym("while"), [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 4208], 0], [sym("let*"), [[sym("cur"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 4208]], [sym("fd"), sym("i64"), [sym("-"), sym("cur"), 1]], [sym("e"), sym("i64"), [sym("call"), "rt_acr_upb_ent", sym("r"), sym("fd")]], [sym("code"), sym("i64"), [sym("and"), [sym("shr"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("e")], 16], 32], 4294967295]], [sym("next"), sym("i64"), [sym("if"), [sym("<="), sym("code"), 1], 0, [sym("-"), sym("code"), 1]]]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("e")], 16, [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("e")], 16], 4294967295]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("r")], 4208, sym("next")], [sym("if"), [sym("=="), sym("next"), 0], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("r")], 4216, 0]], [sym("set!"), sym("wake"), [sym("call"), "rt_acr_upb_deliver_locked", sym("sb"), sym("r"), sym("fd"), sym("wake")]]]], [sym("ret"), sym("wake")]]], [sym("routine"), "rt_acr_upb_find_locked", [[sym("whd"), sym("i64")], [sym("r"), sym("i64")], [sym("fd"), sym("i64")], [sym("id"), sym("i64")]], sym("->"), [sym("i64")], [sym("attrs"), sym("noguard")], [sym("let-mv"), [[sym("c0"), sym("i64")], [sym("noff"), sym("i64")]], [sym("call"), "rt_acr_reactor_fd_iter", sym("whd"), sym("fd")], [sym("let"), [[sym("w"), sym("i64"), sym("c0")]], [sym("while"), [sym("!="), sym("w"), 0], [sym("if"), [sym("and"), [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 104], sym("id")], [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 112], 3]], [sym("ret"), sym("w")]], [sym("set!"), sym("w"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("w"), sym("noff")]], 0]]]]], [sym("let"), [[sym("slot"), sym("i64"), [sym("+"), sym("r"), 4088]]], [sym("while"), [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("slot")], 0], 0], [sym("let"), [[sym("w"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("slot")], 0]]], [sym("if"), [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 104], sym("id")], [sym("progn"), [sym("store"), sym("i64"), [sym("i64->ptr"), sym("slot")], 0, [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 0]], [sym("ret"), [sym("-"), 0, sym("w")]]]], [sym("set!"), sym("slot"), sym("w")]]]], [sym("ret"), 0]], [sym("routine"), "rt_acr_upb_cqe_locked", [[sym("sb"), sym("i64")], [sym("r"), sym("i64")], [sym("id"), sym("i64")], [sym("res"), sym("i64")], [sym("flags"), sym("i64")], [sym("wake0"), sym("i64")]], sym("->"), [sym("i64")], [sym("attrs"), sym("noguard")], [sym("let"), [[sym("kind"), sym("i64"), [sym("shr"), sym("id"), 60]], [sym("rc"), sym("i64"), sym("res")]], [sym("if"), [sym("=="), sym("kind"), 6], [sym("tailcall"), "rt_acr_upb_ms_cqe_locked", sym("sb"), sym("r"), sym("id"), sym("res"), sym("flags"), sym("wake0")]], [sym("if"), [sym("=="), sym("kind"), 4], [sym("if"), [sym("u>"), [sym("and"), sym("id"), 131071], 65536], [sym("tailcall"), "rt_acr_upb_accept_cqe_locked", sym("sb"), sym("r"), sym("id"), sym("res"), sym("flags"), sym("wake0")]], [sym("if"), [sym("=="), sym("kind"), 5], [sym("tailcall"), "rt_acr_udp_cqe", sym("sb"), sym("r"), sym("id"), sym("res"), sym("flags"), sym("wake0")], [sym("progn"), [sym("set!"), sym("rc"), [sym("call"), "rt_acr_zc_cqe", sym("r"), sym("id"), sym("res"), sym("flags")]], [sym("if"), [sym("!="), [sym("and"), sym("flags"), 8], 0], [sym("ret"), sym("wake0")]]]]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("r")], 368, [sym("-"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 368], 1]], [sym("let*"), [[sym("whd"), sym("i64"), [sym("+"), sym("sb"), 24]], [sym("w0"), sym("i64"), [sym("call"), "rt_acr_upb_find_locked", sym("whd"), sym("r"), [sym("-"), [sym("and"), sym("id"), 131071], 1], sym("id")]], [sym("w"), sym("i64"), [sym("if"), [sym("<"), sym("w0"), 0], [sym("-"), 0, sym("w0")], sym("w0")]]], [sym("if"), [sym("=="), sym("w"), 0], [sym("ret"), sym("wake0")]], [sym("if"), [sym(">"), sym("w0"), 0], [sym("call-void"), "rt_acr_reactor_unlink_locked", sym("whd"), sym("w")]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 48, [sym("if"), [sym("and"), [sym("<"), sym("w0"), 0], [sym("<="), sym("rc"), 0]], -125, sym("rc")]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 176, sym("flags")], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 0, sym("wake0")], [sym("ret"), sym("w")]]]]]

# Return the cancellation and teardown routines: reserved-waiter cancellation (oneshot ADDs and SEND
# ops), ring retirement, and the test counters. None releases memory the kernel may still touch.
# local
def xa_acr_upb_cancel_routines():
    return [
        [
            sym("routine"),
            "rt_acr_uring_cancel_locked",
            [[sym("sb"), sym("i64")], [sym("w"), sym("i64")], [sym("res"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 112], 3],
                [
                    sym("progn"),
                    [sym("call-void"), "rt_acr_upb_cancel_locked", sym("sb"), sym("w"), sym("res")],
                    [sym("ret")]
                ]
            ],
            [
                sym("let"),
                [[sym("id"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 104]]],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 48, sym("res")],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 104, [sym("xor"), sym("id"), -1]],
                [
                    sym("if"),
                    [sym(">"), sym("id"), 0],
                    [
                        sym("let"),
                        [[sym("r"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 40]]],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 72, 7],
                        [
                            sym("store"),
                            sym("i64"),
                            [sym("i64->ptr"), sym("w")],
                            0,
                            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 144]
                        ],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("r")], 144, sym("w")],
                        [sym("call-void"), "rt_acr_uring_queue_locked", sym("sb"), sym("w")]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_upb_cancel_locked",
            [[sym("sb"), sym("i64")], [sym("w"), sym("i64")], [sym("res"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("r"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 48]]],
                [sym("if"), [sym("=="), sym("r"), 0], [sym("ret")]],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 160, 1],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 168, sym("res")],
                [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), sym("w")],
                    0,
                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 4088]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("r")], 4088, sym("w")],
                [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), sym("r")],
                    360,
                    [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 360], 1]
                ],
                [
                    sym("call"),
                    "rt_acr_uring_cancel_token_locked",
                    sym("r"),
                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 104]
                ],
                [
                    sym("if"),
                    [sym("=="), [sym("call"), "rt_acr_uring_local_p", sym("sb")], 0],
                    [sym("call-void"), "rt_acr_uring_kick", sym("sb")]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_upb_retire_locked",
            [[sym("sb"), sym("i64")], [sym("r"), sym("i64")], [sym("wake0"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("r")], 4304, 1],
            [sym("call-void"), "rt_acr_p3_discard_sq", sym("r")],
            [
                sym("let*"),
                [
                    [
                        sym("wake1"),
                        sym("i64"),
                        [sym("call"), "rt_acr_upb_accept_retire_locked", sym("sb"), sym("r"), sym("wake0")]
                    ]
                ],
                [sym("set!"), sym("wake1"), [sym("call"), "rt_acr_p3_retire", sym("sb"), sym("r"), sym("wake1")]],
                [
                    sym("let*"),
                    [
                        [sym("whd"), sym("i64"), [sym("+"), sym("sb"), 24]],
                        [
                            sym("wake"),
                            sym("i64"),
                            [sym("call"), "rt_acr_uring_harvest_locked", sym("sb"), sym("r"), sym("wake1")]
                        ],
                        [sym("w"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("whd")], 0]]
                    ],
                    [
                        sym("while"),
                        [sym("!="), sym("w"), 0],
                        [
                            sym("let"),
                            [[sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 0]]],
                            [
                                sym("if"),
                                [sym(">="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 112], 3],
                                [
                                    sym("let*"),
                                    [
                                        [
                                            sym("e"),
                                            sym("i64"),
                                            [
                                                sym("call"),
                                                "rt_acr_upb_ent",
                                                sym("r"),
                                                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 16]
                                            ]
                                        ],
                                        [sym("kind"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 112]],
                                        [
                                            sym("got"),
                                            sym("i64"),
                                            [
                                                sym("if"),
                                                [sym("!="), sym("kind"), 4],
                                                0,
                                                [
                                                    sym("call"),
                                                    "rt_acr_upb_take_locked",
                                                    sym("r"),
                                                    sym("e"),
                                                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 184],
                                                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 192]
                                                ]
                                            ]
                                        ],
                                        [
                                            sym("end"),
                                            sym("i64"),
                                            [
                                                sym("if"),
                                                [sym("or"), [sym(">"), sym("got"), 0], [sym("!="), sym("kind"), 4]],
                                                0,
                                                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("e")], 24]
                                            ]
                                        ]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("!="), sym("end"), 0],
                                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("e")], 24, 0]
                                    ],
                                    [sym("call-void"), "rt_acr_reactor_unlink_locked", sym("whd"), sym("w")],
                                    [
                                        sym("store"),
                                        sym("i64"),
                                        [sym("i64->ptr"), sym("w")],
                                        48,
                                        [
                                            sym("if"),
                                            [
                                                sym("and"),
                                                [sym("=="), sym("kind"), 3],
                                                [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 152], 47],
                                                [
                                                    sym("!="),
                                                    [
                                                        sym("call"),
                                                        "rt_acr_zc_owned_p",
                                                        sym("r"),
                                                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 104]
                                                    ],
                                                    0
                                                ]
                                            ],
                                            -5,
                                            [
                                                sym("if"),
                                                [sym(">"), sym("got"), 0],
                                                sym("got"),
                                                [
                                                    sym("if"),
                                                    [sym("=="), sym("end"), 1],
                                                    -2000,
                                                    [sym("if"), [sym("!="), sym("end"), 0], sym("end"), -1000]
                                                ]
                                            ]
                                        ]
                                    ],
                                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 0, sym("wake")],
                                    [sym("set!"), sym("wake"), sym("w")]
                                ]
                            ],
                            [sym("set!"), sym("w"), sym("n")]
                        ]
                    ],
                    [sym("set!"), sym("w"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 4088]],
                    [
                        sym("while"),
                        [sym("!="), sym("w"), 0],
                        [
                            sym("let"),
                            [[sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 0]]],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 48, -125],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 0, sym("wake")],
                            [sym("set!"), sym("wake"), sym("w")],
                            [sym("set!"), sym("w"), sym("n")]
                        ]
                    ],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("r")], 4088, 0],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("r")], 368, 0],
                    [sym("call-void"), "rt_acr_upb_spill_all_locked", sym("r")],
                    [sym("ret"), sym("wake")]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_upb_test_stat",
            [[sym("which"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("if"), [sym("<"), sym("which"), 16], [sym("tailcall"), "rt_acr_uring_test_stat", sym("which")]],
            [
                sym("if"),
                [sym("=="), sym("which"), 25],
                [
                    sym("ret"),
                    [
                        sym("and"),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_uring_pbuf_on"]], 0],
                        65535
                    ]
                ]
            ],
            [
                sym("if"),
                [sym("=="), sym("which"), 36],
                [
                    sym("ret"),
                    [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_uring_accept_ok"]], 0]
                ]
            ],
            [sym("if"), [sym("=="), sym("which"), 40], [sym("tailcall"), "rt_acr_upb_stg_cached"]],
            [
                sym("if"),
                [sym("=="), sym("which"), 41],
                [
                    sym("ret"),
                    [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_upb_stg_miss"]], 0]
                ]
            ],
            [
                sym("if"),
                [sym("=="), sym("which"), 42],
                [sym("ret"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_msg_cnt"]], 0]]
            ],
            [
                sym("if"),
                [
                    sym("or"),
                    [sym("and"), [sym(">="), sym("which"), 43], [sym("<="), sym("which"), 52]],
                    [sym("=="), sym("which"), 55],
                    [sym("=="), sym("which"), 56]
                ],
                [sym("tailcall"), "rt_acr_p3_stat_read", sym("which")]
            ],
            [
                sym("if"),
                [
                    sym("or"),
                    [sym("u>"), sym("which"), 58],
                    [sym("and"), [sym("u>"), sym("which"), 39], [sym("u<"), sym("which"), 53]],
                    [
                        sym("=="),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_inited"]], 0],
                        0
                    ]
                ],
                [sym("ret"), 0]
            ],
            [
                sym("let"),
                [
                    [
                        sym("ws"),
                        sym("i64"),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_wshards"]], 0]
                    ],
                    [
                        sym("nw"),
                        sym("i64"),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_nwshards"]], 0]
                    ],
                    [sym("i"), sym("i64"), 0],
                    [sym("n"), sym("i64"), 0]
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
                                [
                                    sym("and"),
                                    [
                                        sym("or"),
                                        [sym("=="), sym("which"), 54],
                                        [sym("=="), sym("which"), 57],
                                        [sym("=="), sym("which"), 58]
                                    ],
                                    [sym("!="), sym("r"), 0],
                                    [sym(">"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 160], 0]
                                ],
                                [
                                    sym("progn"),
                                    [
                                        sym("store"),
                                        sym("i64"),
                                        [sym("i64->ptr"), sym("r")],
                                        4320,
                                        [sym("if"), [sym("=="), sym("which"), 54], 1, [sym("-"), sym("which"), 55]]
                                    ],
                                    [sym("set!"), sym("n"), [sym("+"), sym("n"), 1]]
                                ]
                            ],
                            [
                                sym("if"),
                                [
                                    sym("and"),
                                    [sym("or"), [sym("=="), sym("which"), 26], [sym("=="), sym("which"), 53]],
                                    [sym("!="), sym("r"), 0],
                                    [sym(">"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 160], 0]
                                ],
                                [
                                    sym("progn"),
                                    [
                                        sym("if"),
                                        [sym("=="), sym("which"), 53],
                                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("r")], 4312, 1]
                                    ],
                                    [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("r")], 216, 1],
                                    [sym("call-void"), "rt_acr_uring_kick", sym("sb")],
                                    [sym("set!"), sym("n"), [sym("+"), sym("n"), 1]]
                                ]
                            ],
                            [
                                sym("if"),
                                [
                                    sym("and"),
                                    [sym("<"), sym("which"), 26],
                                    [sym("!="), sym("r"), 0],
                                    [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 4064], 0]
                                ],
                                [
                                    sym("set!"),
                                    sym("n"),
                                    [
                                        sym("+"),
                                        sym("n"),
                                        [
                                            sym("if"),
                                            [sym("=="), sym("which"), 16],
                                            1,
                                            [
                                                sym("load"),
                                                sym("i64"),
                                                [sym("i64->ptr"), sym("r")],
                                                [sym("+"), 320, [sym("shl"), [sym("-"), sym("which"), 17], 3]]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("and"), [sym(">="), sym("which"), 27], [sym("<"), sym("which"), 40], [sym("!="), sym("r"), 0]],
                                [
                                    sym("if"),
                                    [sym("or"), [sym("=="), sym("which"), 37], [sym("=="), sym("which"), 39]],
                                    [
                                        sym("progn"),
                                        [
                                            sym("store"),
                                            sym("i64"),
                                            [sym("i64->ptr"), sym("r")],
                                            4232,
                                            [sym("if"), [sym("=="), sym("which"), 39], 2, 1]
                                        ],
                                        [sym("set!"), sym("n"), [sym("+"), sym("n"), 1]]
                                    ],
                                    [
                                        sym("set!"),
                                        sym("n"),
                                        [sym("+"), sym("n"), [sym("call"), "rt_acr_upb_accept_stat_locked", sym("r"), sym("which")]]
                                    ]
                                ]
                            ]
                        ],
                        [sym("call-void"), "rt_spin_unlock", sym("sb")]
                    ],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                ],
                [sym("ret"), sym("n")]
            ]
        ]
    ]

# Return the actor-side routing routines that acquire and enable the home ring.
# local
def xa_acr_upb_begin_routines():
    return [
        [
            sym("routine"),
            "rt_acr_upb_begin",
            [[sym("fd"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("tailcall"), "rt_acr_upb_begin_mode", sym("fd"), 1]
        ],
        [
            sym("routine"),
            "rt_acr_upb_begin_mode",
            [[sym("fd"), sym("i64")], [sym("persist"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("if"), [sym("u>="), sym("fd"), 65536], [sym("ret"), 0]],
            [sym("call-void"), "rt_acr_reactor_ensure"],
            [
                sym("let"),
                [[sym("sb"), sym("i64"), [sym("call"), "rt_acr_reactor_lock_route", sym("fd"), sym("persist")]]],
                [
                    sym("if"),
                    [sym("=="), [sym("call"), "rt_acr_uring_local_p", sym("sb")], 0],
                    [
                        sym("progn"),
                        [
                            sym("if"),
                            [sym("!="), [sym("call"), "rt_acr_upb_pinned", sym("sb"), sym("fd")], 0],
                            [sym("ret"), sym("sb")]
                        ],
                        [sym("call-void"), "rt_spin_unlock", sym("sb")],
                        [sym("ret"), 0]
                    ]
                ],
                [
                    sym("let"),
                    [[sym("r"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 48]]],
                    [
                        sym("if"),
                        [
                            sym("and"),
                            [sym("!="), sym("r"), 0],
                            [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("r")], 216], 0],
                            [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 232], 0],
                            [sym(">="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 160], 0],
                            [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 240], 8192], 0]
                        ],
                        [sym("call"), "rt_acr_uring_enable_locked", sym("r")]
                    ],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("=="), sym("r"), 0],
                            [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("r")], 216], 0],
                            [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 232], 0],
                            [sym("=="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 240], 8192], 0]
                        ],
                        [
                            sym("progn"),
                            [
                                sym("if"),
                                [
                                    sym("and"),
                                    [sym("!="), sym("r"), 0],
                                    [sym("!="), [sym("call"), "rt_acr_upb_pinned", sym("sb"), sym("fd")], 0]
                                ],
                                [sym("ret"), sym("sb")]
                            ],
                            [sym("call-void"), "rt_spin_unlock", sym("sb")],
                            [sym("ret"), 0]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 376], 0],
                        [
                            sym("let"),
                            [[sym("n"), sym("i64"), [sym("call"), "rt_acr_upb_setup", sym("r")]]],
                            [
                                sym("store"),
                                sym("i64"),
                                [sym("i64->ptr"), sym("r")],
                                376,
                                [sym("if"), [sym("=="), sym("n"), 0], -1, sym("n")]
                            ]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("<="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 376], 0],
                        [sym("progn"), [sym("call-void"), "rt_spin_unlock", sym("sb")], [sym("ret"), 0]]
                    ],
                    [sym("ret"), [sym("or"), sym("sb"), 1]]
                ]
            ]
        ]
    ]

# Return the actor-side parking, token allocation, stream check and waiter fill routines.
# local
def xa_acr_upb_op_routines():
    return [[
        sym("routine"),
        "rt_acr_upb_park",
        [[sym("sb"), sym("i64")], [sym("w"), sym("i64")], [sym("subtype"), sym("i64")]],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard")],
        [sym("tailcall"), "rt_acr_upb_park_wk", sym("sb"), sym("w"), sym("subtype"), 0]
    ], [sym("routine"), "rt_acr_upb_park_wk", [
        [sym("sb"), sym("i64")],
        [sym("w"), sym("i64")],
        [sym("subtype"), sym("i64")],
        [sym("wk"), sym("i64")]
    ], sym("->"), [sym("i64")], [sym("attrs"), sym("noguard")], [
        sym("let*"),
        [
            [sym("r"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 48]],
            [sym("act"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 40]],
            [sym("dl"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 32]],
            [sym("kind"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 112]],
            [sym("op"), sym("i64"), [sym("if"), [sym("=="), sym("kind"), 3], 1, 0]],
            [sym("owner"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 64]],
            [
                sym("cw"),
                sym("i64"),
                [
                    sym("if"),
                    [sym("and"), [sym("=="), sym("op"), 0], [sym("!="), sym("owner"), 0]],
                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 122896]], 0],
                    0
                ]
            ],
            [
                sym("local"),
                sym("i64"),
                [
                    sym("if"),
                    [
                        sym("and"),
                        [sym("!="), sym("cw"), 0],
                        [
                            sym("=="),
                            [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cw")], 72], 1],
                            sym("owner")
                        ]
                    ],
                    1,
                    0
                ]
            ],
            [
                sym("defer_rel"),
                sym("i64"),
                [
                    sym("if"),
                    [
                        sym("and"),
                        [sym("!="), sym("local"), 0],
                        [sym("or"), [sym("=="), sym("kind"), 4], [sym("=="), sym("kind"), 6]],
                        [sym(">="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 144], 50000000]
                    ],
                    1,
                    0
                ]
            ]
        ],
        [
            sym("if"),
            [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("act")], 192], 2],
            [
                sym("progn"),
                [
                    sym("if"),
                    [sym("=="), sym("kind"), 8],
                    [
                        sym("call-void"),
                        "rt_acr_udp_wait_cancelled",
                        sym("sb"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 16]
                    ]
                ],
                [sym("call-void"), "rt_acr_upb_unlock_wake", sym("sb"), sym("wk")],
                [sym("ret"), -4]
            ]
        ],
        [
            sym("if"),
            [
                sym("=="),
                [
                    sym("call"),
                    "rt_acr_tcp_fd_live_p",
                    [sym("-"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 64], 1]
                ],
                0
            ],
            [
                sym("progn"),
                [
                    sym("if"),
                    [sym("=="), sym("kind"), 8],
                    [
                        sym("call-void"),
                        "rt_acr_udp_wait_cancelled",
                        sym("sb"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 16]
                    ]
                ],
                [sym("call-void"), "rt_acr_upb_unlock_wake", sym("sb"), sym("wk")],
                [sym("ret"), -9]
            ]
        ],
        [
            sym("if"),
            [sym("!="), sym("defer_rel"), 0],
            [
                sym("progn"),
                [sym("set!"), sym("dl"), 0],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 32, 0]
            ]
        ],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 48, 0],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 56, 0],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 72, 0],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 80, 0],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 88, 0],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 104, 0],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 160, 0],
        [
            sym("if"),
            [sym("!="), sym("op"), 0],
            [
                sym("let"),
                [
                    [
                        sym("tok"),
                        sym("i64"),
                        [
                            sym("call"),
                            "rt_acr_upb_token_locked",
                            sym("r"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 16],
                            sym("subtype")
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("tok"), 0],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_acr_upb_unlock_wake", sym("sb"), sym("wk")],
                        [sym("ret"), -1000]
                    ]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 104, sym("tok")]
            ]
        ],
        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("act")], 216, 0],
        [
            sym("if"),
            [
                sym("and"),
                [sym("!="), sym("dl"), 0],
                [sym("<"), [sym("call"), "rt_acr_reactor_heap_push", sym("sb"), sym("w")], 0]
            ],
            [
                sym("progn"),
                [
                    sym("if"),
                    [sym("=="), sym("kind"), 8],
                    [
                        sym("call-void"),
                        "rt_acr_udp_wait_cancelled",
                        sym("sb"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 16]
                    ]
                ],
                [sym("call-void"), "rt_acr_upb_unlock_wake", sym("sb"), sym("wk")],
                [sym("ret"), -12]
            ]
        ],
        [
            sym("if"),
            [
                sym("and"),
                [sym("!="), sym("op"), 0],
                [
                    sym("=="),
                    [
                        sym("call"),
                        "rt_acr_uring_enqueue_locked",
                        sym("r"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 104],
                        sym("w")
                    ],
                    0
                ]
            ],
            [
                sym("progn"),
                [sym("call-void"), "rt_acr_reactor_heap_remove", sym("sb"), sym("w")],
                [sym("call-void"), "rt_acr_upb_unlock_wake", sym("sb"), sym("wk")],
                [sym("ret"), -1000]
            ]
        ],
        [sym("call-void"), "rt_acr_reactor_link_locked", [sym("+"), sym("sb"), 24], sym("w")],
        [
            sym("if"),
            [sym("!="), sym("op"), 0],
            [
                sym("store"),
                sym("i64"),
                [sym("i64->ptr"), sym("r")],
                368,
                [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 368], 1]
            ]
        ],
        [
            sym("if"),
            [sym("!="), sym("defer_rel"), 0],
            [
                sym("progn"),
                [
                    sym("let"),
                    [[sym("sbf"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 80]]],
                    [
                        sym("if"),
                        [sym("=="), [sym("and"), sym("sbf"), 2], 0],
                        [
                            sym("let"),
                            [[sym("stc"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cw")], 48]]],
                            [
                                sym("if"),
                                [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc"), 127512]], 0], 0],
                                [
                                    sym("let"),
                                    [
                                        [
                                            sym("ln"),
                                            sym("i64"),
                                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc"), 126464]], 0]
                                        ]
                                    ],
                                    [
                                        sym("store"),
                                        sym("i64"),
                                        [sym("i64->ptr"), [sym("+"), sym("stc"), 127512]],
                                        0,
                                        [sym("if"), [sym(">"), sym("ln"), 0], sym("ln"), 1]
                                    ]
                                ]
                            ],
                            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("sb")], 80, [sym("or"), sym("sbf"), 2]]
                        ]
                    ]
                ],
                [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("sb")], 0, 0]
            ],
            [sym("call-void"), "rt_acr_reactor_publish_wait", sym("sb"), sym("owner"), sym("dl"), 2]
        ],
        [sym("if"), [sym("!="), sym("wk"), 0], [sym("call-void"), "rt_acr_reactor_wake_list", sym("wk")]],
        [sym("call-void"), "rt_acr_park_wait_io", sym("act")],
        [
            sym("while"),
            [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("w")], 56], 0],
            [sym("call-void"), "rt_acr_park_wait_io", sym("act")]
        ],
        [sym("ret"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 48]]
    ]], [
        sym("routine"),
        "rt_acr_upb_token_locked",
        [[sym("r"), sym("i64")], [sym("fd"), sym("i64")], [sym("kind"), sym("i64")]],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard")],
        [
            sym("let"),
            [[sym("gen"), sym("i64"), [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 128], 1]]],
            [
                sym("if"),
                [sym(">="), sym("gen"), 8796093022208],
                [sym("progn"), [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("r")], 216, 1], [sym("ret"), 0]]
            ],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("r")], 128, sym("gen")],
            [
                sym("ret"),
                [
                    sym("or"),
                    [sym("or"), [sym("shl"), [sym("+"), 4, sym("kind")], 60], [sym("shl"), sym("gen"), 17]],
                    [sym("+"), sym("fd"), 1]
                ]
            ]
        ]
    ], [
        sym("routine"),
        "rt_acr_upb_stream_p",
        [[sym("th"), sym("i64")]],
        sym("->"),
        [sym("i64")],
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
            [
                sym("ret"),
                [
                    sym("if"),
                    [
                        sym("and"),
                        [sym("!="), sym("tbl"), 0],
                        [
                            sym("=="),
                            [
                                sym("load"),
                                sym("i64"),
                                [sym("i64->ptr"), [sym("+"), sym("tbl"), [sym("shl"), [sym("and"), sym("th"), 1048575], 6]]],
                                24
                            ],
                            1
                        ]
                    ],
                    1,
                    0
                ]
            ]
        ]
    ], [
        sym("routine"),
        "rt_acr_upb_fill",
        [
            [sym("w"), sym("i64")],
            [sym("fd"), sym("i64")],
            [sym("th"), sym("i64")],
            [sym("op"), sym("i64")],
            [sym("rel"), sym("i64")],
            [sym("dl"), sym("i64")]
        ],
        sym("->"),
        None,
        [sym("attrs"), sym("noguard")],
        [
            sym("let"),
            [[sym("act"), sym("i64"), [sym("call"), "rt_acr_current_actor"]]],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 16, sym("fd")],
            [
                sym("store"),
                sym("i64"),
                [sym("i64->ptr"), sym("w")],
                24,
                [sym("if"), [sym("=="), sym("op"), 27], 1, 4]
            ],
            [
                sym("store"),
                sym("i64"),
                [sym("i64->ptr"), sym("w")],
                32,
                [sym("if"), [sym("!="), sym("rel"), 0], 1, sym("dl")]
            ],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 40, sym("act")],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 64, [sym("+"), sym("th"), 1]],
            [
                sym("store"),
                sym("i64"),
                [sym("i64->ptr"), sym("w")],
                112,
                [sym("if"), [sym("=="), sym("op"), 27], 4, 3]
            ],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 144, sym("rel")],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 152, sym("op")],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 168, 0],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 176, 0]
        ]
    ]]

# Return the read routines: stash drain or RECV arm and park under the home shard lock, and the
# rt_acr_tcp_read hook that turns the result into an Alien string or hands over to epoll.
# local
def xa_acr_upb_read_routines():
    return [
        [
            sym("routine"),
            "rt_acr_upb_unlock_wake",
            [[sym("sb"), sym("i64")], [sym("wake"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [sym("call-void"), "rt_spin_unlock", sym("sb")],
            [
                sym("if"),
                [sym("!="), sym("wake"), 0],
                [sym("call-void"), "rt_acr_reactor_wake_list", sym("wake")]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_upb_recv_locked",
            [
                [sym("sb"), sym("i64")],
                [sym("w"), sym("i64")],
                [sym("fd"), sym("i64")],
                [sym("local"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("r"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 48]],
                    [sym("e"), sym("i64"), [sym("call"), "rt_acr_upb_ent", sym("r"), sym("fd")]],
                    [sym("detach"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 168]],
                    [sym("wk"), sym("i64"), 0]
                ],
                [
                    sym("if"),
                    [
                        sym("and"),
                        [sym("!="), sym("local"), 0],
                        [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("e")], 0], 0],
                        [
                            sym("=="),
                            [sym("load"), sym("i32"), [sym("i64->ptr"), sym("e")], 8],
                            [sym("trunc"), sym("i32"), 0]
                        ],
                        [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("e")], 24], 0],
                        [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("r")], 216], 0]
                    ],
                    [
                        sym("progn"),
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
                            [
                                sym("and"),
                                [sym("!="), [sym("call"), "rt_acr_uring_cq_ready", sym("r")], 0],
                                [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("r")], 216], 0]
                            ],
                            [sym("set!"), sym("wk"), [sym("call"), "rt_acr_uring_harvest_locked", sym("sb"), sym("r"), 0]]
                        ]
                    ]
                ],
                [
                    sym("let"),
                    [
                        [
                            sym("got"),
                            sym("i64"),
                            [
                                sym("call"),
                                "rt_acr_upb_take_locked",
                                sym("r"),
                                sym("e"),
                                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 184],
                                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 192]
                            ]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym(">"), sym("got"), 0],
                        [
                            sym("progn"),
                            [sym("call-void"), "rt_acr_upb_unlock_wake", sym("sb"), sym("wk")],
                            [sym("ret"), sym("got")]
                        ]
                    ],
                    [
                        sym("let"),
                        [[sym("end"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("e")], 24]]],
                        [
                            sym("if"),
                            [sym("!="), sym("end"), 0],
                            [
                                sym("progn"),
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("e")], 24, 0],
                                [sym("call-void"), "rt_acr_upb_unlock_wake", sym("sb"), sym("wk")],
                                [sym("ret"), [sym("if"), [sym("=="), sym("end"), 1], -2000, sym("end")]]
                            ]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 32], -1],
                        [
                            sym("progn"),
                            [sym("call-void"), "rt_acr_upb_unlock_wake", sym("sb"), sym("wk")],
                            [
                                sym("ret"),
                                [sym("if"), [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("e")], 0], 0], -1000, -11]
                            ]
                        ]
                    ],
                    [
                        sym("if"),
                        [
                            sym("and"),
                            [sym("!="), sym("detach"), 0],
                            [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("e")], 0], 0]
                        ],
                        [
                            sym("progn"),
                            [sym("call-void"), "rt_acr_upb_unlock_wake", sym("sb"), sym("wk")],
                            [sym("ret"), -1000]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("e")], 0], 0],
                        [
                            sym("let"),
                            [
                                [
                                    sym("tok"),
                                    sym("i64"),
                                    [
                                        sym("if"),
                                        [sym("=="), sym("local"), 0],
                                        0,
                                        [sym("call"), "rt_acr_upb_token_locked", sym("r"), sym("fd"), 2]
                                    ]
                                ],
                                [sym("sp"), sym("i64"), [sym("call"), "rt_acr_reactor_fdst_ptr", sym("fd")]]
                            ],
                            [
                                sym("if"),
                                [
                                    sym("or"),
                                    [sym("=="), sym("tok"), 0],
                                    [sym("=="), [sym("call"), "rt_acr_uring_enqueue_locked", sym("r"), sym("tok"), 0], 0]
                                ],
                                [
                                    sym("progn"),
                                    [sym("call-void"), "rt_acr_upb_unlock_wake", sym("sb"), sym("wk")],
                                    [sym("ret"), -1000]
                                ]
                            ],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("e")], 0, sym("tok")],
                            [
                                sym("if"),
                                [
                                    sym("and"),
                                    [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sp")], 24], 0],
                                    [
                                        sym("=="),
                                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("call"), "rt_acr_reactor_fdwt_ptr", sym("fd")]], 0],
                                        0
                                    ]
                                ],
                                [
                                    sym("let"),
                                    [
                                        [sym("wid"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sp")], 24]],
                                        [sym("armed"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sp")], 48]]
                                    ],
                                    [sym("call-void"), "rt_acr_uring_unwatch_locked", sym("r"), sym("sp")],
                                    [
                                        sym("if"),
                                        [sym("!="), sym("armed"), 0],
                                        [sym("call"), "rt_acr_uring_cancel_token_locked", sym("r"), sym("wid")]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("or"), [sym("=="), sym("local"), 0], [sym("!="), sym("detach"), 0]],
                        [
                            sym("progn"),
                            [
                                sym("call"),
                                "rt_acr_uring_cancel_token_locked",
                                sym("r"),
                                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("e")], 0]
                            ],
                            [sym("if"), [sym("=="), sym("local"), 0], [sym("call-void"), "rt_acr_uring_kick", sym("sb")]]
                        ]
                    ],
                    [sym("tailcall"), "rt_acr_upb_park_wk", sym("sb"), sym("w"), 0, sym("wk")]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_upb_ring_read",
            [
                [sym("sbl"), sym("i64")],
                [sym("w"), sym("i64")],
                [sym("fd"), sym("i64")],
                [sym("th"), sym("i64")],
                [sym("stg"), sym("i64")],
                [sym("max_b"), sym("i64")],
                [sym("tmo_ms"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [
                        sym("rel"),
                        sym("i64"),
                        [
                            sym("if"),
                            [sym(">"), sym("tmo_ms"), 0],
                            [sym("*"), [sym("if"), [sym(">"), sym("tmo_ms"), 86400000], 86400000, sym("tmo_ms")], 1000000],
                            0
                        ]
                    ]
                ],
                [sym("call-void"), "rt_acr_upb_fill", sym("w"), sym("fd"), sym("th"), 27, sym("rel"), 0],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 184, sym("stg")],
                [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), sym("w")],
                    192,
                    [sym("if"), [sym(">"), sym("max_b"), 65536], 65536, sym("max_b")]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("tmo_ms"), 0],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 32, -1]
                ],
                [
                    sym("if"),
                    [sym("and"), [sym("=="), [sym("and"), sym("sbl"), 1], 0], [sym("!="), sym("rel"), 0]],
                    [
                        sym("let"),
                        [[sym("now"), sym("i64"), [sym("call"), "rt_acr_now_ns"]]],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 144, 0],
                        [
                            sym("store"),
                            sym("i64"),
                            [sym("i64->ptr"), sym("w")],
                            32,
                            [sym("if"), [sym("<"), sym("now"), 0], 1, [sym("+"), sym("now"), sym("rel")]]
                        ]
                    ]
                ],
                [
                    sym("tailcall"),
                    "rt_acr_upb_recv_locked",
                    [sym("and"), sym("sbl"), -2],
                    sym("w"),
                    sym("fd"),
                    [sym("and"), sym("sbl"), 1]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_upb_read_result",
            [[sym("th"), sym("i64")], [sym("rc0"), sym("i64")], [sym("stg"), sym("i64")]],
            sym("->"),
            [sym("val")],
            [
                sym("let"),
                [
                    [sym("rc"), sym("i64"), sym("rc0")],
                    [
                        sym("tslot"),
                        sym("i64"),
                        [
                            sym("+"),
                            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tcp_fd_tbl"]], 0],
                            [sym("shl"), [sym("and"), sym("th"), 1048575], 6]
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [
                        sym("and"),
                        [sym("=="), sym("rc"), -2000],
                        [
                            sym("!="),
                            [sym("and"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("tslot")], 8], 2097152],
                            0
                        ]
                    ],
                    [sym("set!"), sym("rc"), -1]
                ],
                [sym("call-void"), "rt_acr_tcp_fd_put", sym("th")],
                [sym("if"), [sym("=="), sym("rc"), -2000], [sym("ret"), [sym("data"), "acr_d_reactor_empty"]]],
                [sym("if"), [sym("<="), sym("rc"), 0], [sym("ret"), [None]]],
                [
                    sym("let"),
                    [[sym("out"), sym("val"), [sym("call"), "rt_w1s_str_from_buf", sym("stg"), sym("rc")]]],
                    [sym("ret"), sym("out")]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_upb_read_staged",
            [
                [sym("th"), sym("i64")],
                [sym("fd"), sym("i64")],
                [sym("stg"), sym("i64")],
                [sym("limit"), sym("i64")],
                [sym("tmo_ms"), sym("i64")]
            ],
            sym("->"),
            [sym("val")],
            [
                sym("let"),
                [[sym("rc"), sym("i64"), [sym("call"), "rt_acr_upb_spill_take", sym("th"), sym("stg"), sym("limit")]]],
                [
                    sym("if"),
                    [sym("!="), sym("rc"), 0],
                    [sym("tailcall"), "rt_acr_upb_read_result", sym("th"), sym("rc"), sym("stg")]
                ],
                [
                    sym("let"),
                    [[sym("sbl"), sym("i64"), [sym("call"), "rt_acr_upb_begin", sym("fd")]]],
                    [
                        sym("if"),
                        [sym("!="), sym("sbl"), 0],
                        [
                            sym("let"),
                            [
                                [sym("w"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 208]]],
                                [
                                    sym("tslot"),
                                    sym("i64"),
                                    [
                                        sym("+"),
                                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tcp_fd_tbl"]], 0],
                                        [sym("shl"), [sym("and"), sym("th"), 1048575], 6]
                                    ]
                                ]
                            ],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tslot")], 16, 0],
                            [
                                sym("set!"),
                                sym("rc"),
                                [
                                    sym("call"),
                                    "rt_acr_upb_ring_read",
                                    sym("sbl"),
                                    sym("w"),
                                    sym("fd"),
                                    sym("th"),
                                    sym("stg"),
                                    sym("limit"),
                                    sym("tmo_ms")
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("and"), [sym("!="), sym("rc"), -1000], [sym("!="), sym("rc"), -105]],
                                [sym("tailcall"), "rt_acr_upb_read_result", sym("th"), sym("rc"), sym("stg")]
                            ]
                        ]
                    ]
                ],
                [
                    sym("set!"),
                    sym("rc"),
                    [sym("call"), "rt_acr_upb_spill_take", sym("th"), sym("stg"), sym("limit")]
                ],
                [
                    sym("if"),
                    [sym("!="), sym("rc"), 0],
                    [sym("tailcall"), "rt_acr_upb_read_result", sym("th"), sym("rc"), sym("stg")]
                ],
                [sym("ret"), [sym("fix-word"), 0]]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_upb_read_large",
            [
                [sym("th"), sym("i64")],
                [sym("fd"), sym("i64")],
                [sym("limit"), sym("i64")],
                [sym("tmo_ms"), sym("i64")]
            ],
            sym("->"),
            [sym("val")],
            [
                sym("let"),
                [[sym("stg"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 65536]]]],
                [
                    sym("ret"),
                    [
                        sym("call"),
                        "rt_acr_upb_read_staged",
                        sym("th"),
                        sym("fd"),
                        sym("stg"),
                        sym("limit"),
                        sym("tmo_ms")
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_upb_read",
            [
                [sym("th"), sym("i64")],
                [sym("fd"), sym("i64")],
                [sym("max_b"), sym("i64")],
                [sym("tmo_ms"), sym("i64")]
            ],
            sym("->"),
            [sym("val")],
            [
                sym("if"),
                [
                    sym("or"),
                    [
                        sym("=="),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_uring_pbuf_on"]], 0],
                        0
                    ],
                    [sym("=="), [sym("call"), "rt_acr_upb_stream_p", sym("th")], 0]
                ],
                [sym("ret"), [sym("fix-word"), 0]]
            ],
            [
                sym("let"),
                [[sym("sbuf"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 4096]]]],
                [
                    sym("if"),
                    [sym(">"), sym("max_b"), 4096],
                    [
                        sym("let"),
                        [
                            [sym("floor"), sym("i64"), [sym("tc-load"), sym("stack-limit")]],
                            [sym("limit"), sym("i64"), [sym("if"), [sym(">"), sym("max_b"), 65536], 65536, sym("max_b")]]
                        ],
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym("!="), sym("floor"), 0],
                                [sym("u>"), sym("sbuf"), [sym("+"), sym("floor"), 98304]]
                            ],
                            [sym("tailcall"), "rt_acr_upb_read_large", sym("th"), sym("fd"), sym("limit"), sym("tmo_ms")]
                        ],
                        [
                            sym("let"),
                            [[sym("m"), sym("i64"), [sym("call"), "rt_acr_upb_stg_get"]]],
                            [
                                sym("if"),
                                [sym("!="), sym("m"), 0],
                                [
                                    sym("let"),
                                    [
                                        [
                                            sym("v"),
                                            sym("val"),
                                            [sym("call"), "rt_acr_upb_read_staged", sym("th"), sym("fd"), sym("m"), sym("limit"), sym("tmo_ms")]
                                        ]
                                    ],
                                    [sym("call-void"), "rt_acr_upb_stg_put", sym("m")],
                                    [sym("ret"), sym("v")]
                                ]
                            ]
                        ]
                    ]
                ],
                [
                    sym("ret"),
                    [
                        sym("call"),
                        "rt_acr_upb_read_staged",
                        sym("th"),
                        sym("fd"),
                        sym("sbuf"),
                        [sym("if"), [sym(">"), sym("max_b"), 4096], 4096, sym("max_b")],
                        sym("tmo_ms")
                    ]
                ]
            ]
        ]
    ]

# Return the spill routines: a retired ring hands every undelivered stash and end to its handle's
# slot +32 so the next read (or splice) of that handle consumes them before the socket.
# local
def xa_acr_upb_spill_routines():
    return [
        [
            sym("routine"),
            "rt_acr_upb_spill_all_locked",
            [[sym("r"), sym("i64")]],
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
                    [
                        sym("hi0"),
                        sym("i64"),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tcp_fd_hi"]], 0]
                    ],
                    [sym("hi"), sym("i64"), [sym("if"), [sym("u>"), sym("hi0"), 1048576], 1048576, sym("hi0")]],
                    [sym("i"), sym("i64"), 0]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("=="), sym("tbl"), 0],
                        [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 4064], 0]
                    ],
                    [sym("ret")]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("i"), sym("hi")],
                    [
                        sym("let*"),
                        [
                            [sym("ep"), sym("i64"), [sym("+"), sym("tbl"), [sym("shl"), sym("i"), 6]]],
                            [
                                sym("fd"),
                                sym("i64"),
                                [sym("-"), [sym("and"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("ep")], 8], 2097151], 1]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("and"), [sym(">="), sym("fd"), 0], [sym("u<"), sym("fd"), 65536]],
                            [
                                sym("let"),
                                [[sym("e"), sym("i64"), [sym("call"), "rt_acr_upb_ent", sym("r"), sym("fd")]]],
                                [
                                    sym("if"),
                                    [
                                        sym("or"),
                                        [
                                            sym("!="),
                                            [sym("load"), sym("i32"), [sym("i64->ptr"), sym("e")], 8],
                                            [sym("trunc"), sym("i32"), 0]
                                        ],
                                        [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("e")], 24], 0]
                                    ],
                                    [sym("call-void"), "rt_acr_upb_spill_put_locked", sym("r"), sym("e"), sym("i"), sym("fd")]
                                ]
                            ]
                        ]
                    ],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_upb_spill_put_locked",
            [[sym("r"), sym("i64")], [sym("e"), sym("i64")], [sym("i"), sym("i64")], [sym("fd"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [
                        sym("meta"),
                        sym("i64"),
                        [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 4064], 4096]
                    ],
                    [
                        sym("bid"),
                        sym("i64"),
                        [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("e")], 8]]
                    ],
                    [sym("n"), sym("i64"), [sym("-"), 0, [sym("load"), sym("i64"), [sym("i64->ptr"), sym("e")], 16]]],
                    [
                        sym("ep"),
                        sym("i64"),
                        [
                            sym("+"),
                            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tcp_fd_tbl"]], 0],
                            [sym("shl"), sym("i"), 6]
                        ]
                    ],
                    [sym("lk"), sym("i64"), [sym("call"), "rt_acr_tcp_fd_lock_ptr", sym("i")]],
                    [sym("end"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("e")], 24]]
                ],
                [
                    sym("while"),
                    [sym("!="), sym("bid"), 0],
                    [
                        sym("set!"),
                        sym("n"),
                        [
                            sym("+"),
                            sym("n"),
                            [
                                sym("zext"),
                                sym("i64"),
                                [
                                    sym("load"),
                                    sym("i32"),
                                    [sym("i64->ptr"), [sym("+"), sym("meta"), [sym("shl"), [sym("-"), sym("bid"), 1], 3]]],
                                    4
                                ]
                            ]
                        ]
                    ],
                    [
                        sym("set!"),
                        sym("bid"),
                        [
                            sym("zext"),
                            sym("i64"),
                            [
                                sym("load"),
                                sym("i32"),
                                [sym("i64->ptr"), [sym("+"), sym("meta"), [sym("shl"), [sym("-"), sym("bid"), 1], 3]]],
                                0
                            ]
                        ]
                    ]
                ],
                [sym("call-void"), "rt_spin_lock", sym("lk")],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [
                            sym("!="),
                            [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ep")], 8], 2097151],
                            [sym("+"), sym("fd"), 1]
                        ],
                        [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ep")], 24], 1]
                    ],
                    [sym("progn"), [sym("call-void"), "rt_spin_unlock", sym("lk")], [sym("ret")]]
                ],
                [
                    sym("let*"),
                    [
                        [sym("old"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ep")], 32]],
                        [
                            sym("olen"),
                            sym("i64"),
                            [
                                sym("if"),
                                [sym("u>"), sym("old"), 1],
                                [
                                    sym("-"),
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("old")], 8],
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("old")], 16]
                                ],
                                0
                            ]
                        ],
                        [sym("sz"), sym("i64"), [sym("and"), [sym("+"), [sym("+"), sym("n"), sym("olen")], 4127], -4096]],
                        [
                            sym("p"),
                            sym("i64"),
                            [sym("if"), [sym("=="), sym("old"), 1], 0, [sym("sys"), sym("mmap"), 0, sym("sz"), 3, 34, -1, 0]]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("or"), [sym("<="), sym("p"), 0], [sym("u>"), sym("p"), -4096]],
                        [
                            sym("progn"),
                            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("ep")], 32, 1],
                            [sym("set!"), sym("p"), 0]
                        ],
                        [
                            sym("progn"),
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("p")], 0, sym("sz")],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("p")], 8, [sym("+"), sym("n"), sym("olen")]],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("p")], 16, 0],
                            [
                                sym("store"),
                                sym("i64"),
                                [sym("i64->ptr"), sym("p")],
                                24,
                                [
                                    sym("if"),
                                    [sym("!="), sym("end"), 0],
                                    sym("end"),
                                    [
                                        sym("if"),
                                        [sym("u>"), sym("old"), 1],
                                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("old")], 24],
                                        0
                                    ]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym(">"), sym("olen"), 0],
                                [
                                    sym("memcpy"),
                                    [sym("i64->ptr"), [sym("+"), sym("p"), 32]],
                                    [
                                        sym("i64->ptr"),
                                        [sym("+"), [sym("+"), sym("old"), 32], [sym("load"), sym("i64"), [sym("i64->ptr"), sym("old")], 16]]
                                    ],
                                    sym("olen")
                                ]
                            ],
                            [
                                sym("call"),
                                "rt_acr_upb_take_locked",
                                sym("r"),
                                sym("e"),
                                [sym("+"), [sym("+"), sym("p"), 32], sym("olen")],
                                sym("n")
                            ],
                            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("ep")], 32, sym("p")]
                        ]
                    ],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("e")], 24, 0],
                    [sym("call-void"), "rt_spin_unlock", sym("lk")],
                    [
                        sym("if"),
                        [sym("u>"), sym("old"), 1],
                        [
                            sym("sys-void"),
                            sym("munmap"),
                            sym("old"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("old")], 0]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_upb_spill_take",
            [[sym("th"), sym("i64")], [sym("dst"), sym("i64")], [sym("max"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [
                        sym("ep"),
                        sym("i64"),
                        [
                            sym("+"),
                            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tcp_fd_tbl"]], 0],
                            [sym("shl"), [sym("and"), sym("th"), 1048575], 6]
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("ep")], 32], 0],
                    [sym("ret"), 0]
                ],
                [
                    sym("let"),
                    [
                        [sym("lk"), sym("i64"), [sym("call"), "rt_acr_tcp_fd_lock_ptr", sym("th")]],
                        [sym("rc"), sym("i64"), 0],
                        [sym("dead"), sym("i64"), 0]
                    ],
                    [sym("call-void"), "rt_spin_lock", sym("lk")],
                    [
                        sym("let"),
                        [[sym("p"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ep")], 32]]],
                        [sym("if"), [sym("=="), sym("p"), 1], [sym("set!"), sym("rc"), -5]],
                        [
                            sym("if"),
                            [sym("u>"), sym("p"), 1],
                            [
                                sym("let*"),
                                [
                                    [sym("off"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("p")], 16]],
                                    [
                                        sym("left"),
                                        sym("i64"),
                                        [sym("-"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("p")], 8], sym("off")]
                                    ],
                                    [sym("k"), sym("i64"), [sym("if"), [sym(">"), sym("left"), sym("max")], sym("max"), sym("left")]],
                                    [sym("end"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("p")], 24]]
                                ],
                                [
                                    sym("if"),
                                    [sym(">"), sym("k"), 0],
                                    [
                                        sym("memcpy"),
                                        [sym("i64->ptr"), sym("dst")],
                                        [sym("i64->ptr"), [sym("+"), [sym("+"), sym("p"), 32], sym("off")]],
                                        sym("k")
                                    ]
                                ],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("p")], 16, [sym("+"), sym("off"), sym("k")]],
                                [
                                    sym("set!"),
                                    sym("rc"),
                                    [
                                        sym("if"),
                                        [sym(">"), sym("k"), 0],
                                        sym("k"),
                                        [sym("if"), [sym("=="), sym("end"), 1], -2000, sym("end")]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [
                                        sym("or"),
                                        [sym("=="), sym("k"), 0],
                                        [sym("and"), [sym("=="), sym("k"), sym("left")], [sym("=="), sym("end"), 0]]
                                    ],
                                    [
                                        sym("progn"),
                                        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("ep")], 32, 0],
                                        [sym("set!"), sym("dead"), sym("p")]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    [sym("call-void"), "rt_spin_unlock", sym("lk")],
                    [
                        sym("if"),
                        [sym("!="), sym("dead"), 0],
                        [
                            sym("sys-void"),
                            sym("munmap"),
                            sym("dead"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dead")], 0]
                        ]
                    ],
                    [sym("ret"), sym("rc")]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_upb_spill_drop",
            [[sym("ep"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [
                sym("let"),
                [
                    [sym("kind"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ep")], 24]],
                    [sym("p"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ep")], 32]]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ep")], 32, 0],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ep")], 40, 0],
                [
                    sym("if"),
                    [sym("=="), sym("kind"), 0],
                    [
                        sym("if"),
                        [sym("!="), sym("p"), 0],
                        [
                            sym("progn"),
                            [sym("call-void"), "rt_acr_upb_accept_clear_locked", 0, sym("p")],
                            [sym("sys-void"), sym("munmap"), sym("p"), 266240]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("u>"), sym("p"), 1],
                        [
                            sym("if"),
                            [sym("=="), sym("kind"), 2],
                            [sym("call-void"), "rt_acr_udp_free_fifo", sym("p")],
                            [
                                sym("sys-void"),
                                sym("munmap"),
                                sym("p"),
                                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("p")], 0]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Return the splice routines: rt_acr_tcp_xfer op 2's relay, which first hands the source's
# completion-path bytes over and disarms its RECV so splice(2) never skips or races them.
# local
def xa_acr_upb_splice_routines():
    return [[
        sym("routine"),
        "rt_acr_upb_relay",
        [
            [sym("th"), sym("i64")],
            [sym("fd"), sym("i64")],
            [sym("sh"), sym("i64")],
            [sym("stg"), sym("i64")],
            [sym("n"), sym("i64")],
            [sym("stp"), sym("i64")]
        ],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard")],
        [
            sym("let"),
            [
                [sym("off"), sym("i64"), 0],
                [sym("tmo_ms"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("stp")], 0]]
            ],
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
                                sym("sendto"),
                                sym("fd"),
                                [sym("+"), sym("stg"), sym("off")],
                                [sym("-"), sym("n"), sym("off")],
                                16448,
                                0,
                                0
                            ]
                        ]
                    ],
                    [sym("if"), [sym("=="), sym("rc"), -4], [sym("continue")]],
                    [
                        sym("if"),
                        [sym("=="), sym("rc"), -11],
                        [
                            sym("progn"),
                            [sym("if"), [sym("=="), sym("tmo_ms"), 0], [sym("ret"), 0]],
                            [
                                sym("let-mv"),
                                [[sym("wr"), sym("i64")], [sym("d2"), sym("i64")]],
                                [
                                    sym("call"),
                                    "rt_acr_reactor_wait_op",
                                    sym("fd"),
                                    4,
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("stp")], 8],
                                    sym("tmo_ms"),
                                    [sym("+"), sym("th"), 1],
                                    [sym("+"), sym("sh"), 1]
                                ],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("stp")], 8, sym("d2")],
                                [sym("if"), [sym("<="), sym("wr"), 0], [sym("ret"), 0]]
                            ],
                            [sym("continue")]
                        ]
                    ],
                    [sym("if"), [sym("<="), sym("rc"), 0], [sym("ret"), 0]],
                    [sym("set!"), sym("off"), [sym("+"), sym("off"), sym("rc")]]
                ]
            ],
            [sym("ret"), 1]
        ]
    ], [
        sym("routine"),
        "rt_acr_upb_detach_read",
        [
            [sym("sh"), sym("i64")],
            [sym("sfd"), sym("i64")],
            [sym("w"), sym("i64")],
            [sym("stg"), sym("i64")],
            [sym("want"), sym("i64")],
            [sym("stp"), sym("i64")]
        ],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard")],
        [
            sym("let"),
            [
                [sym("sbl"), sym("i64"), [sym("call"), "rt_acr_upb_begin", sym("sfd")]],
                [sym("dl"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("stp")], 8]]
            ],
            [sym("if"), [sym("=="), sym("sbl"), 0], [sym("ret"), -1000]],
            [
                sym("call-void"),
                "rt_acr_upb_fill",
                sym("w"),
                sym("sfd"),
                sym("sh"),
                27,
                0,
                [sym("if"), [sym("<"), sym("dl"), 0], 0, sym("dl")]
            ],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 168, 1],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 184, sym("stg")],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 192, sym("want")],
            [
                sym("if"),
                [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("stp")], 0], 0],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 32, -1]
            ],
            [
                sym("tailcall"),
                "rt_acr_upb_recv_locked",
                [sym("and"), sym("sbl"), -2],
                sym("w"),
                sym("sfd"),
                [sym("and"), sym("sbl"), 1]
            ]
        ]
    ], [
        sym("routine"),
        "rt_acr_upb_splice_pre",
        [
            [sym("th"), sym("i64")],
            [sym("fd"), sym("i64")],
            [sym("sh"), sym("i64")],
            [sym("sfd"), sym("i64")],
            [sym("cnt"), sym("i64")],
            [sym("stp"), sym("i64")]
        ],
        sym("->"),
        [sym("i64"), sym("i64")],
        [sym("attrs"), sym("noguard")],
        [
            sym("if"),
            [
                sym("or"),
                [
                    sym("=="),
                    [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_uring_pbuf_on"]], 0],
                    0
                ],
                [sym("=="), [sym("call"), "rt_acr_upb_stream_p", sym("sh")], 0]
            ],
            [sym("ret"), 0, 0]
        ],
        [
            sym("let"),
            [
                [sym("w"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 208]]],
                [sym("stg"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 4096]]],
                [sym("act"), sym("i64"), [sym("call"), "rt_acr_current_actor"]],
                [
                    sym("ep"),
                    sym("i64"),
                    [
                        sym("+"),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tcp_fd_tbl"]], 0],
                        [sym("shl"), [sym("and"), sym("sh"), 1048575], 6]
                    ]
                ],
                [sym("tot"), sym("i64"), 0]
            ],
            [
                sym("while"),
                [sym("or"), [sym("<"), sym("cnt"), 0], [sym("<"), sym("tot"), sym("cnt")]],
                [
                    sym("if"),
                    [
                        sym("=="),
                        [
                            sym("call"),
                            "rt_acr_xfer_live",
                            sym("act"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("stp")], 8]
                        ],
                        0
                    ],
                    [sym("ret"), sym("tot"), 2]
                ],
                [
                    sym("let*"),
                    [
                        [
                            sym("want"),
                            sym("i64"),
                            [
                                sym("if"),
                                [sym("or"), [sym("<"), sym("cnt"), 0], [sym(">"), [sym("-"), sym("cnt"), sym("tot")], 4096]],
                                4096,
                                [sym("-"), sym("cnt"), sym("tot")]
                            ]
                        ],
                        [sym("sp"), sym("i64"), [sym("call"), "rt_acr_upb_spill_take", sym("sh"), sym("stg"), sym("want")]],
                        [
                            sym("rc"),
                            sym("i64"),
                            [
                                sym("if"),
                                [sym("!="), sym("sp"), 0],
                                sym("sp"),
                                [
                                    sym("call"),
                                    "rt_acr_upb_detach_read",
                                    sym("sh"),
                                    sym("sfd"),
                                    sym("w"),
                                    sym("stg"),
                                    sym("want"),
                                    sym("stp")
                                ]
                            ]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("or"), [sym("=="), sym("rc"), -1000], [sym("=="), sym("rc"), -105]],
                        [
                            sym("progn"),
                            [
                                sym("if"),
                                [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("ep")], 32], 0],
                                [sym("ret"), sym("tot"), 0]
                            ],
                            [sym("continue")]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("=="), sym("rc"), -2000],
                        [
                            sym("ret"),
                            sym("tot"),
                            [
                                sym("if"),
                                [
                                    sym("or"),
                                    [sym("=="), [sym("call"), "rt_acr_tcp_fd_live_p", sym("sh")], 0],
                                    [sym("=="), [sym("call"), "rt_acr_tcp_fd_live_p", sym("th")], 0]
                                ],
                                2,
                                1
                            ]
                        ]
                    ],
                    [sym("if"), [sym("<="), sym("rc"), 0], [sym("ret"), sym("tot"), 2]],
                    [
                        sym("if"),
                        [
                            sym("=="),
                            [
                                sym("call"),
                                "rt_acr_upb_relay",
                                sym("th"),
                                sym("fd"),
                                sym("sh"),
                                sym("stg"),
                                sym("rc"),
                                sym("stp")
                            ],
                            0
                        ],
                        [sym("ret"), sym("tot"), 2]
                    ],
                    [sym("set!"), sym("tot"), [sym("+"), sym("tot"), sym("rc")]]
                ]
            ],
            [sym("ret"), sym("tot"), 1]
        ]
    ], [
        sym("routine"),
        "rt_acr_tcp_splice_impl",
        [
            [sym("th"), sym("i64")],
            [sym("fd"), sym("i64")],
            [sym("sh"), sym("i64")],
            [sym("sfd"), sym("i64")],
            [sym("cnt"), sym("i64")],
            [sym("tmo_ms"), sym("i64")]
        ],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard")],
        [
            sym("let"),
            [
                [sym("stp"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 24]]],
                [sym("dl"), sym("i64"), [sym("call"), "rt_acr_xfer_deadline", sym("tmo_ms")]]
            ],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("stp")], 0, sym("tmo_ms")],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("stp")], 8, sym("dl")],
            [
                sym("let-mv"),
                [[sym("pre"), sym("i64")], [sym("pst"), sym("i64")]],
                [
                    sym("call"),
                    "rt_acr_upb_splice_pre",
                    sym("th"),
                    sym("fd"),
                    sym("sh"),
                    sym("sfd"),
                    sym("cnt"),
                    sym("stp")
                ],
                [
                    sym("if"),
                    [sym("!="), sym("pst"), 0],
                    [sym("ret"), [sym("if"), [sym("=="), sym("pst"), 1], sym("pre"), -1]]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("stp")], 16, sym("pre")],
                [
                    sym("ret"),
                    [
                        sym("call"),
                        "rt_acr_upb_splice_pipe",
                        sym("th"),
                        sym("fd"),
                        sym("sh"),
                        sym("sfd"),
                        sym("cnt"),
                        sym("stp")
                    ]
                ]
            ]
        ]
    ], [
        sym("routine"),
        "rt_acr_upb_splice_pipe",
        [
            [sym("th"), sym("i64")],
            [sym("fd"), sym("i64")],
            [sym("sh"), sym("i64")],
            [sym("sfd"), sym("i64")],
            [sym("cnt"), sym("i64")],
            [sym("stp"), sym("i64")]
        ],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard")],
        [
            sym("let*"),
            [
                [sym("pfds"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8]]],
                [sym("tmo_ms"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("stp")], 0]],
                [sym("deadline"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("stp")], 8]],
                [sym("act"), sym("i64"), [sym("call"), "rt_acr_current_actor"]],
                [sym("prc"), sym("i64"), [sym("sys"), sym("pipe2"), sym("pfds"), 526336]]
            ],
            [sym("if"), [sym("<"), sym("prc"), 0], [sym("ret"), -1]],
            [
                sym("let"),
                [
                    [
                        sym("pr"),
                        sym("i64"),
                        [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("pfds")], 0]]
                    ],
                    [
                        sym("pw"),
                        sym("i64"),
                        [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("pfds")], 4]]
                    ],
                    [sym("tot"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("stp")], 16]],
                    [sym("inpipe"), sym("i64"), 0],
                    [sym("eof"), sym("i64"), 0],
                    [sym("ok"), sym("i64"), 1]
                ],
                [
                    sym("while"),
                    [sym("!="), sym("ok"), 0],
                    [
                        sym("if"),
                        [sym("=="), [sym("call"), "rt_acr_xfer_live", sym("act"), sym("deadline")], 0],
                        [sym("progn"), [sym("set!"), sym("ok"), 0], [sym("break")]]
                    ],
                    [
                        sym("if"),
                        [sym("=="), sym("inpipe"), 0],
                        [
                            sym("progn"),
                            [
                                sym("if"),
                                [
                                    sym("or"),
                                    [sym("!="), sym("eof"), 0],
                                    [sym("and"), [sym(">="), sym("cnt"), 0], [sym(">="), sym("tot"), sym("cnt")]]
                                ],
                                [sym("break")]
                            ],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("want"),
                                        sym("i64"),
                                        [
                                            sym("if"),
                                            [sym("or"), [sym("<"), sym("cnt"), 0], [sym(">"), [sym("-"), sym("cnt"), sym("tot")], 65536]],
                                            65536,
                                            [sym("-"), sym("cnt"), sym("tot")]
                                        ]
                                    ]
                                ],
                                [
                                    sym("let"),
                                    [
                                        [
                                            sym("rc"),
                                            sym("i64"),
                                            [sym("call"), "rt_acr_sys_splice", sym("sfd"), 0, sym("pw"), 0, sym("want"), 3]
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
                                                    sym("sfd"),
                                                    1,
                                                    sym("deadline"),
                                                    sym("tmo_ms"),
                                                    [sym("+"), sym("sh"), 1],
                                                    [sym("+"), sym("th"), 1]
                                                ],
                                                [sym("set!"), sym("deadline"), sym("d2")],
                                                [sym("if"), [sym("<="), sym("wr"), 0], [sym("set!"), sym("ok"), 0]]
                                            ],
                                            [sym("continue")]
                                        ]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("=="), sym("rc"), 0],
                                        [
                                            sym("if"),
                                            [
                                                sym("or"),
                                                [sym("=="), [sym("call"), "rt_acr_tcp_fd_live_p", sym("sh")], 0],
                                                [sym("=="), [sym("call"), "rt_acr_tcp_fd_live_p", sym("th")], 0]
                                            ],
                                            [sym("progn"), [sym("set!"), sym("ok"), 0], [sym("break")]],
                                            [sym("progn"), [sym("set!"), sym("eof"), 1], [sym("continue")]]
                                        ]
                                    ],
                                    [sym("if"), [sym("<"), sym("rc"), 0], [sym("progn"), [sym("set!"), sym("ok"), 0], [sym("break")]]],
                                    [sym("set!"), sym("inpipe"), sym("rc")]
                                ]
                            ]
                        ],
                        [
                            sym("let"),
                            [
                                [
                                    sym("rc"),
                                    sym("i64"),
                                    [sym("call"), "rt_acr_sys_splice", sym("pr"), 0, sym("fd"), 0, sym("inpipe"), 3]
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
                                            [sym("+"), sym("sh"), 1]
                                        ],
                                        [sym("set!"), sym("deadline"), sym("d2")],
                                        [sym("if"), [sym("<="), sym("wr"), 0], [sym("set!"), sym("ok"), 0]]
                                    ],
                                    [sym("continue")]
                                ]
                            ],
                            [sym("if"), [sym("<="), sym("rc"), 0], [sym("progn"), [sym("set!"), sym("ok"), 0], [sym("break")]]],
                            [sym("set!"), sym("inpipe"), [sym("-"), sym("inpipe"), sym("rc")]],
                            [sym("set!"), sym("tot"), [sym("+"), sym("tot"), sym("rc")]]
                        ]
                    ]
                ],
                [sym("sys-void"), sym("close"), sym("pr")],
                [sym("sys-void"), sym("close"), sym("pw")],
                [sym("ret"), [sym("if"), [sym("!="), sym("ok"), 0], sym("tot"), -1]]
            ]
        ]
    ]]

# Return the staging slab pool: a lock-free array of up to 128 cached 64 KiB mappings (default 4 MiB, set by
# ALIEN_ACR_URING_SEND_POOL_CAP in bytes, 0 disables) so > 4 KiB io_uring writes and large reads map nothing per call.
# local
def xa_acr_upb_stg_routines():
    return [
        [
            sym("routine"),
            "rt_acr_upb_stg_get",
            None,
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
                            sym("-"),
                            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_upb_stg_cap"]], 0],
                            1
                        ]
                    ],
                    [sym("base"), sym("i64"), [sym("sym-addr"), "acr_upb_stg_slots"]],
                    [sym("i"), sym("i64"), 0]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("i"), sym("n")],
                    [
                        sym("let"),
                        [[sym("sp"), sym("i64"), [sym("+"), sym("base"), [sym("shl"), sym("i"), 3]]]],
                        [
                            sym("if"),
                            [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("sp")], 0], 0],
                            [
                                sym("let"),
                                [[sym("p"), sym("i64"), [sym("xchg"), sym("i64"), [sym("i64->ptr"), sym("sp")], 0, 0]]],
                                [sym("if"), [sym("!="), sym("p"), 0], [sym("ret"), sym("p")]]
                            ]
                        ]
                    ],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                ],
                [
                    sym("let"),
                    [[sym("m"), sym("i64"), [sym("sys"), sym("mmap"), 0, 65536, 3, 34, -1, 0]]],
                    [sym("if"), [sym("or"), [sym("<="), sym("m"), 0], [sym("u>"), sym("m"), -4096]], [sym("ret"), 0]],
                    [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_upb_stg_miss"]], 0, 1],
                    [sym("ret"), sym("m")]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_upb_stg_put",
            [[sym("p"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [sym("if"), [sym("=="), sym("p"), 0], [sym("ret")]],
            [
                sym("let"),
                [
                    [
                        sym("n"),
                        sym("i64"),
                        [
                            sym("-"),
                            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_upb_stg_cap"]], 0],
                            1
                        ]
                    ],
                    [sym("base"), sym("i64"), [sym("sym-addr"), "acr_upb_stg_slots"]],
                    [sym("i"), sym("i64"), 0]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("i"), sym("n")],
                    [
                        sym("let"),
                        [[sym("sp"), sym("i64"), [sym("+"), sym("base"), [sym("shl"), sym("i"), 3]]]],
                        [
                            sym("if"),
                            [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("sp")], 0], 0],
                            [
                                sym("let-mv"),
                                [[sym("_old"), sym("i64")], [sym("ok"), sym("b1")]],
                                [sym("cas"), sym("i64"), [sym("i64->ptr"), sym("sp")], 0, 0, sym("p")],
                                [sym("if"), sym("ok"), [sym("ret")]]
                            ]
                        ]
                    ],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                ],
                [sym("sys-void"), sym("munmap"), sym("p"), 65536]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_upb_stg_drain",
            None,
            sym("->"),
            None,
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [
                sym("let"),
                [[sym("base"), sym("i64"), [sym("sym-addr"), "acr_upb_stg_slots"]], [sym("i"), sym("i64"), 0]],
                [
                    sym("while"),
                    [sym("<"), sym("i"), 128],
                    [
                        sym("let"),
                        [
                            [
                                sym("p"),
                                sym("i64"),
                                [
                                    sym("xchg"),
                                    sym("i64"),
                                    [sym("i64->ptr"), [sym("+"), sym("base"), [sym("shl"), sym("i"), 3]]],
                                    0,
                                    0
                                ]
                            ]
                        ],
                        [sym("if"), [sym("!="), sym("p"), 0], [sym("sys-void"), sym("munmap"), sym("p"), 65536]]
                    ],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                ],
                [sym("ret")]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_upb_stg_cached",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("base"), sym("i64"), [sym("sym-addr"), "acr_upb_stg_slots"]],
                    [sym("i"), sym("i64"), 0],
                    [sym("c"), sym("i64"), 0]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("i"), 128],
                    [
                        sym("if"),
                        [
                            sym("!="),
                            [
                                sym("load-acq"),
                                sym("i64"),
                                [sym("i64->ptr"), [sym("+"), sym("base"), [sym("shl"), sym("i"), 3]]],
                                0
                            ],
                            0
                        ],
                        [sym("set!"), sym("c"), [sym("+"), sym("c"), 1]]
                    ],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                ],
                [sym("ret"), sym("c")]
            ]
        ]
    ]

# Return the SEND routines: staged chunk loop, the write hook and the synchronous tail
# that finishes a write whose ring retired mid-transfer without resending any byte.
# local
def xa_acr_upb_send_routines():
    return [
        [
            sym("routine"),
            "rt_acr_upb_send_loop",
            [
                [sym("sb"), sym("i64")],
                [sym("th"), sym("i64")],
                [sym("fd"), sym("i64")],
                [sym("data"), sym("val")],
                [sym("tmo_ms"), sym("i64")],
                [sym("stg"), sym("i64")],
                [sym("off0"), sym("i64")]
            ],
            sym("->"),
            [sym("i64"), sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [
                        sym("slen"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("data")], 2]], 8]
                    ],
                    [
                        sym("cap"),
                        sym("i64"),
                        [sym("if"), [sym(">"), [sym("-"), sym("slen"), sym("off0")], 4096], 65536, 4096]
                    ],
                    [sym("w"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 208]]],
                    [sym("lk"), sym("i64"), sym("sb")],
                    [sym("off"), sym("i64"), sym("off0")],
                    [sym("deadline"), sym("i64"), -1],
                    [sym("first"), sym("i64"), 1]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("off"), sym("slen")],
                    [
                        sym("let"),
                        [
                            [
                                sym("chunk"),
                                sym("i64"),
                                [
                                    sym("if"),
                                    [sym(">"), [sym("-"), sym("slen"), sym("off")], sym("cap")],
                                    sym("cap"),
                                    [sym("-"), sym("slen"), sym("off")]
                                ]
                            ],
                            [sym("sent"), sym("i64"), 0]
                        ],
                        [
                            sym("if"),
                            [sym("!="), sym("off"), sym("off0")],
                            [
                                sym("memcpy"),
                                [sym("i64->ptr"), sym("stg")],
                                [
                                    sym("i64->ptr"),
                                    [sym("+"), [sym("+"), [sym("-"), [sym("val->i64"), sym("data")], 2], 16], sym("off")]
                                ],
                                sym("chunk")
                            ]
                        ],
                        [
                            sym("while"),
                            [sym("<"), sym("sent"), sym("chunk")],
                            [
                                sym("let"),
                                [[sym("rel"), sym("i64"), 0], [sym("dl"), sym("i64"), 0]],
                                [
                                    sym("if"),
                                    [sym(">"), sym("tmo_ms"), 0],
                                    [
                                        sym("if"),
                                        [sym("!="), sym("first"), 0],
                                        [
                                            sym("set!"),
                                            sym("rel"),
                                            [sym("*"), [sym("if"), [sym(">"), sym("tmo_ms"), 86400000], 86400000, sym("tmo_ms")], 1000000]
                                        ],
                                        [
                                            sym("let-mv"),
                                            [[sym("d2"), sym("i64")], [sym("w2"), sym("i64")]],
                                            [sym("call"), "rt_acr_net_wait_dl", sym("deadline"), sym("tmo_ms")],
                                            [sym("set!"), sym("deadline"), sym("d2")],
                                            [sym("set!"), sym("dl"), sym("w2")]
                                        ]
                                    ]
                                ],
                                [sym("set!"), sym("first"), 0],
                                [sym("if"), [sym("<"), sym("dl"), 0], [sym("ret"), [sym("+"), sym("off"), sym("sent")], 1]],
                                [
                                    sym("if"),
                                    [sym("=="), sym("lk"), 0],
                                    [
                                        sym("let"),
                                        [[sym("b"), sym("i64"), [sym("call"), "rt_acr_upb_begin_mode", sym("fd"), 2]]],
                                        [
                                            sym("if"),
                                            [sym("=="), [sym("and"), sym("b"), 1], 0],
                                            [
                                                sym("progn"),
                                                [sym("if"), [sym("!="), sym("b"), 0], [sym("call-void"), "rt_spin_unlock", sym("b")]],
                                                [sym("ret"), [sym("+"), sym("off"), sym("sent")], 2]
                                            ]
                                        ],
                                        [sym("set!"), sym("lk"), [sym("and"), sym("b"), -2]]
                                    ]
                                ],
                                [sym("call-void"), "rt_acr_upb_fill", sym("w"), sym("fd"), sym("th"), 26, sym("rel"), sym("dl")],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 184, [sym("+"), sym("stg"), sym("sent")]],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 192, [sym("-"), sym("chunk"), sym("sent")]],
                                [
                                    sym("let"),
                                    [[sym("rc"), sym("i64"), [sym("call"), "rt_acr_upb_park", sym("lk"), sym("w"), 0]]],
                                    [sym("set!"), sym("lk"), 0],
                                    [
                                        sym("if"),
                                        [
                                            sym("and"),
                                            [sym("!="), sym("rel"), 0],
                                            [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 144], 0]
                                        ],
                                        [sym("set!"), sym("deadline"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 32]]
                                    ],
                                    [sym("if"), [sym("=="), sym("rc"), -1000], [sym("ret"), [sym("+"), sym("off"), sym("sent")], 2]],
                                    [sym("if"), [sym("<="), sym("rc"), 0], [sym("ret"), [sym("+"), sym("off"), sym("sent")], 1]],
                                    [sym("set!"), sym("sent"), [sym("+"), sym("sent"), sym("rc")]]
                                ]
                            ]
                        ],
                        [sym("set!"), sym("off"), [sym("+"), sym("off"), sym("chunk")]]
                    ]
                ],
                [sym("ret"), sym("off"), 0]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_upb_send_sync",
            [
                [sym("th"), sym("i64")],
                [sym("fd"), sym("i64")],
                [sym("data"), sym("val")],
                [sym("off0"), sym("i64")],
                [sym("tmo_ms"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [
                        sym("slen"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("data")], 2]], 8]
                    ],
                    [sym("off"), sym("i64"), sym("off0")],
                    [sym("deadline"), sym("i64"), -1]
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
                                [sym("+"), [sym("+"), [sym("-"), [sym("val->i64"), sym("data")], 2], 16], sym("off")]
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
                                [sym("if"), [sym("=="), sym("tmo_ms"), 0], [sym("ret"), -1]],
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
                                [sym("if"), [sym("and"), [sym(">"), sym("tmo_ms"), 0], [sym("<"), sym("wdl"), 0]], [sym("ret"), -1]],
                                [
                                    sym("if"),
                                    [
                                        sym("<="),
                                        [sym("call"), "rt_acr_reactor_wait_fd_dl", sym("fd"), 4, sym("wdl"), [sym("+"), sym("th"), 1]],
                                        0
                                    ],
                                    [sym("ret"), -1]
                                ],
                                [sym("continue")]
                            ]
                        ],
                        [sym("if"), [sym("<="), sym("rc"), 0], [sym("ret"), -1]],
                        [sym("set!"), sym("off"), [sym("+"), sym("off"), sym("rc")]]
                    ]
                ],
                [sym("ret"), sym("off")]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_upb_write_sync",
            [
                [sym("th"), sym("i64")],
                [sym("fd"), sym("i64")],
                [sym("data"), sym("val")],
                [sym("off0"), sym("i64")],
                [sym("tmo_ms"), sym("i64")]
            ],
            sym("->"),
            [sym("val")],
            [sym("if"), [sym("=="), sym("off0"), 0], [sym("ret"), [sym("fix-word"), -8]]],
            [
                sym("let"),
                [
                    [
                        sym("total"),
                        sym("i64"),
                        [sym("call"), "rt_acr_upb_send_sync", sym("th"), sym("fd"), sym("data"), sym("off0"), sym("tmo_ms")]
                    ]
                ],
                [sym("call-void"), "rt_acr_tcp_fd_put", sym("th")],
                [
                    sym("ret"),
                    [sym("if"), [sym(">="), sym("total"), 0], [sym("fix-word"), [sym("shl"), sym("total"), 3]], [None]]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_upb_write_ops",
            [
                [sym("th"), sym("i64")],
                [sym("fd"), sym("i64")],
                [sym("data"), sym("val")],
                [sym("tmo_ms"), sym("i64")],
                [sym("off0"), sym("i64")]
            ],
            sym("->"),
            [sym("val")],
            [
                sym("let*"),
                [
                    [
                        sym("slen"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("data")], 2]], 8]
                    ],
                    [sym("big"), sym("i64"), [sym("if"), [sym(">"), [sym("-"), sym("slen"), sym("off0")], 4096], 1, 0]],
                    [sym("sbuf"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 4096]]],
                    [
                        sym("tslot"),
                        sym("i64"),
                        [
                            sym("+"),
                            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tcp_fd_tbl"]], 0],
                            [sym("shl"), [sym("and"), sym("th"), 1048575], 6]
                        ]
                    ],
                    [
                        sym("stg"),
                        sym("i64"),
                        [sym("if"), [sym("!="), sym("big"), 0], [sym("call"), "rt_acr_upb_stg_get"], sym("sbuf")]
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("stg"), 0],
                    [
                        sym("tailcall"),
                        "rt_acr_upb_write_sync",
                        sym("th"),
                        sym("fd"),
                        sym("data"),
                        sym("off0"),
                        sym("tmo_ms")
                    ]
                ],
                [
                    sym("let"),
                    [
                        [
                            sym("chunk"),
                            sym("i64"),
                            [
                                sym("if"),
                                [
                                    sym(">"),
                                    [sym("-"), sym("slen"), sym("off0")],
                                    [sym("if"), [sym("!="), sym("big"), 0], 65536, 4096]
                                ],
                                [sym("if"), [sym("!="), sym("big"), 0], 65536, 4096],
                                [sym("-"), sym("slen"), sym("off0")]
                            ]
                        ]
                    ],
                    [
                        sym("memcpy"),
                        [sym("i64->ptr"), sym("stg")],
                        [
                            sym("i64->ptr"),
                            [sym("+"), [sym("+"), [sym("-"), [sym("val->i64"), sym("data")], 2], 16], sym("off0")]
                        ],
                        sym("chunk")
                    ]
                ],
                [
                    sym("let"),
                    [[sym("sbl"), sym("i64"), [sym("call"), "rt_acr_upb_begin_mode", sym("fd"), 2]]],
                    [
                        sym("if"),
                        [sym("=="), [sym("and"), sym("sbl"), 1], 0],
                        [
                            sym("progn"),
                            [sym("if"), [sym("!="), sym("sbl"), 0], [sym("call-void"), "rt_spin_unlock", sym("sbl")]],
                            [sym("if"), [sym("!="), sym("big"), 0], [sym("call-void"), "rt_acr_upb_stg_put", sym("stg")]],
                            [
                                sym("tailcall"),
                                "rt_acr_upb_write_sync",
                                sym("th"),
                                sym("fd"),
                                sym("data"),
                                sym("off0"),
                                sym("tmo_ms")
                            ]
                        ]
                    ],
                    [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("tslot")], 40, 1],
                    [
                        sym("let-mv"),
                        [[sym("off"), sym("i64")], [sym("status"), sym("i64")]],
                        [
                            sym("call"),
                            "rt_acr_upb_send_loop",
                            [sym("and"), sym("sbl"), -2],
                            sym("th"),
                            sym("fd"),
                            sym("data"),
                            sym("tmo_ms"),
                            sym("stg"),
                            sym("off0")
                        ],
                        [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("tslot")], 40, -1],
                        [
                            sym("if"),
                            [sym("!="), sym("big"), 0],
                            [
                                sym("if"),
                                [sym("=="), sym("status"), 0],
                                [sym("call-void"), "rt_acr_upb_stg_put", sym("stg")],
                                [sym("sys-void"), sym("munmap"), sym("stg"), 65536]
                            ]
                        ],
                        [
                            sym("let"),
                            [
                                [
                                    sym("total"),
                                    sym("i64"),
                                    [
                                        sym("if"),
                                        [sym("=="), sym("status"), 0],
                                        sym("off"),
                                        [
                                            sym("if"),
                                            [sym("=="), sym("status"), 2],
                                            [sym("call"), "rt_acr_upb_send_sync", sym("th"), sym("fd"), sym("data"), sym("off"), sym("tmo_ms")],
                                            -1
                                        ]
                                    ]
                                ]
                            ],
                            [sym("call-void"), "rt_acr_tcp_fd_put", sym("th")],
                            [
                                sym("ret"),
                                [sym("if"), [sym(">="), sym("total"), 0], [sym("fix-word"), [sym("shl"), sym("total"), 3]], [None]]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_upb_write",
            [
                [sym("th"), sym("i64")],
                [sym("fd"), sym("i64")],
                [sym("data"), sym("val")],
                [sym("tmo_ms"), sym("i64")]
            ],
            sym("->"),
            [sym("val")],
            [
                sym("let*"),
                [
                    [
                        sym("on"),
                        sym("i64"),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_uring_pbuf_on"]], 0]
                    ],
                    [
                        sym("slen"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("data")], 2]], 8]
                    ],
                    [
                        sym("tslot"),
                        sym("i64"),
                        [
                            sym("+"),
                            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tcp_fd_tbl"]], 0],
                            [sym("shl"), [sym("and"), sym("th"), 1048575], 6]
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("=="), sym("on"), 0],
                        [sym("=="), sym("tmo_ms"), 0],
                        [sym("=="), sym("slen"), 0],
                        [sym(">"), sym("slen"), 1048576],
                        [sym("u>="), sym("fd"), 65536],
                        [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tslot")], 24], 1]
                    ],
                    [sym("ret"), [sym("fix-word"), -8]]
                ],
                [
                    sym("if"),
                    [
                        sym("and"),
                        [sym(">="), sym("slen"), 16384],
                        [
                            sym("!="),
                            [
                                sym("and"),
                                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_uring_p3_ok"]], 0],
                                4
                            ],
                            0
                        ]
                    ],
                    [sym("tailcall"), "rt_acr_zc_write", sym("th"), sym("fd"), sym("data"), sym("tmo_ms")]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym(">"), sym("slen"), 65536],
                        [sym("!="), [sym("and"), sym("on"), 65536], 0],
                        [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("tslot")], 40], 0]
                    ],
                    [sym("tailcall"), "rt_acr_upb_write_ops", sym("th"), sym("fd"), sym("data"), sym("tmo_ms"), 0]
                ],
                [
                    sym("let"),
                    [
                        [
                            sym("rc"),
                            sym("i64"),
                            [
                                sym("sys"),
                                sym("sendto"),
                                sym("fd"),
                                [sym("+"), [sym("-"), [sym("val->i64"), sym("data")], 2], 16],
                                sym("slen"),
                                16448,
                                0,
                                0
                            ]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("or"), [sym("=="), sym("rc"), -11], [sym("=="), sym("rc"), -4]],
                        [sym("tailcall"), "rt_acr_upb_write_ops", sym("th"), sym("fd"), sym("data"), sym("tmo_ms"), 0]
                    ],
                    [
                        sym("if"),
                        [sym("and"), [sym(">"), sym("rc"), 0], [sym("<"), sym("rc"), sym("slen")]],
                        [
                            sym("tailcall"),
                            "rt_acr_upb_write_ops",
                            sym("th"),
                            sym("fd"),
                            sym("data"),
                            sym("tmo_ms"),
                            sym("rc")
                        ]
                    ],
                    [sym("call-void"), "rt_acr_tcp_fd_put", sym("th")],
                    [
                        sym("ret"),
                        [sym("if"), [sym(">"), sym("rc"), 0], [sym("fix-word"), [sym("shl"), sym("rc"), 3]], [None]]
                    ]
                ]
            ]
        ]
    ]

# Emit ring-owned SEND_ZC slab accounting. The first 32 bytes are reactor-only metadata.
# local
def xa_acr_upb_zc_cqe_routines():
    return [
        [
            sym("routine"),
            "rt_acr_zc_publish",
            [[sym("r"), sym("i64")], [sym("id"), sym("i64")], [sym("w"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("p"), sym("i64"), [sym("-"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 184], 32]]],
                [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), sym("p")],
                    0,
                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 4240]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("p")], 8, sym("id")],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("p")], 16, 1],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("p")], 24, 0],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("r")], 4240, sym("p")],
                [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), sym("r")],
                    4248,
                    [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 4248], 1]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 200, 1],
                [sym("call-void"), "rt_acr_p3_stat", sym("r"), 48, 1],
                [sym("call-void"), "rt_acr_p3_stat", sym("r"), 51, 1]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_zc_cqe",
            [
                [sym("r"), sym("i64")],
                [sym("id"), sym("i64")],
                [sym("res"), sym("i64")],
                [sym("flags"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("link"), sym("i64"), [sym("+"), sym("r"), 4240]], [sym("rc"), sym("i64"), sym("res")]],
                [
                    sym("while"),
                    [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("link")], 0], 0],
                    [
                        sym("let*"),
                        [
                            [sym("p"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("link")], 0]],
                            [sym("refs"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("p")], 16]]
                        ],
                        [
                            sym("if"),
                            [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("p")], 8], sym("id")],
                            [sym("progn"), [sym("set!"), sym("link"), sym("p")], [sym("continue")]]
                        ],
                        [
                            sym("if"),
                            [sym("!="), [sym("and"), sym("flags"), 8], 0],
                            [
                                sym("progn"),
                                [
                                    sym("if"),
                                    [
                                        sym("and"),
                                        [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 4304], 0],
                                        [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 4320], 2]
                                    ],
                                    [sym("ret"), sym("res")]
                                ],
                                [sym("call-void"), "rt_acr_p3_stat", sym("r"), 49, 1],
                                [
                                    sym("if"),
                                    [sym("!="), [sym("and"), sym("res"), 2147483648], 0],
                                    [sym("call-void"), "rt_acr_p3_stat", sym("r"), 50, 1]
                                ],
                                [
                                    sym("if"),
                                    [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 4304], 0],
                                    [sym("call-void"), "rt_acr_p3_stat", sym("r"), 55, 1]
                                ],
                                [sym("set!"), sym("refs"), [sym("or"), [sym("and"), sym("refs"), 1], 4]]
                            ],
                            [
                                sym("progn"),
                                [
                                    sym("if"),
                                    [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 4304], 0],
                                    [
                                        sym("progn"),
                                        [
                                            sym("if"),
                                            [sym("!="), [sym("and"), sym("flags"), 2], 0],
                                            [sym("call-void"), "rt_acr_p3_stat", sym("r"), 56, 1]
                                        ],
                                        [
                                            sym("if"),
                                            [
                                                sym("and"),
                                                [sym("=="), sym("res"), -125],
                                                [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("p")], 24], 1]
                                            ],
                                            [sym("set!"), sym("rc"), -1000]
                                        ]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [
                                        sym("and"),
                                        [sym("!="), [sym("and"), sym("flags"), 2], 0],
                                        [sym("=="), [sym("and"), sym("refs"), 4], 0]
                                    ],
                                    [sym("set!"), sym("refs"), 2],
                                    [sym("set!"), sym("refs"), 0]
                                ]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("!="), [sym("and"), sym("refs"), 3], 0],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("p")], 16, sym("refs")],
                            [
                                sym("progn"),
                                [
                                    sym("store"),
                                    sym("i64"),
                                    [sym("i64->ptr"), sym("link")],
                                    0,
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("p")], 0]
                                ],
                                [
                                    sym("store"),
                                    sym("i64"),
                                    [sym("i64->ptr"), sym("r")],
                                    4248,
                                    [sym("-"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 4248], 1]
                                ],
                                [sym("call-void"), "rt_acr_p3_stat", sym("r"), 51, -1],
                                [sym("call-void"), "rt_acr_upb_stg_put", sym("p")]
                            ]
                        ],
                        [sym("ret"), sym("rc")]
                    ]
                ],
                [sym("ret"), sym("rc")]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_zc_owned_p",
            [[sym("r"), sym("i64")], [sym("id"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("p"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 4240]]],
                [
                    sym("while"),
                    [sym("!="), sym("p"), 0],
                    [
                        sym("if"),
                        [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("p")], 8], sym("id")],
                        [sym("ret"), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("p")], 16], 1]]
                    ],
                    [sym("set!"), sym("p"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("p")], 0]]
                ],
                [sym("ret"), 0]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_zc_abandon",
            [[sym("r"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 4248]]],
                [sym("if"), [sym("!="), sym("n"), 0], [sym("call-void"), "rt_acr_p3_stat", sym("r"), 52, sym("n")]]
            ]
        ]
    ]

# Emit the TCP write path that stages a different slab for each SEND_ZC attempt.
# local
def xa_acr_upb_zc_write_routines():
    return [
        [
            sym("routine"),
            "rt_acr_zc_write",
            [
                [sym("th"), sym("i64")],
                [sym("fd"), sym("i64")],
                [sym("data"), sym("val")],
                [sym("tmo"), sym("i64")]
            ],
            sym("->"),
            [sym("val")],
            [
                sym("let"),
                [
                    [
                        sym("total"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("data")], 2]], 8]
                    ],
                    [sym("off"), sym("i64"), 0],
                    [sym("deadline"), sym("i64"), -1],
                    [sym("dl"), sym("i64"), 0],
                    [sym("result"), sym("i64"), -1],
                    [sym("w"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 208]]],
                    [
                        sym("tslot"),
                        sym("i64"),
                        [
                            sym("+"),
                            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tcp_fd_tbl"]], 0],
                            [sym("shl"), [sym("and"), sym("th"), 1048575], 6]
                        ]
                    ]
                ],
                [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("tslot")], 40, 1],
                [
                    sym("while"),
                    [sym("<"), sym("off"), sym("total")],
                    [
                        sym("if"),
                        [sym(">"), sym("tmo"), 0],
                        [
                            sym("let-mv"),
                            [[sym("next"), sym("i64")], [sym("wdl"), sym("i64")]],
                            [sym("call"), "rt_acr_net_wait_dl", sym("deadline"), sym("tmo")],
                            [sym("set!"), sym("deadline"), sym("next")],
                            [sym("set!"), sym("dl"), sym("wdl")]
                        ]
                    ],
                    [sym("if"), [sym("<"), sym("dl"), 0], [sym("break")]],
                    [
                        sym("let*"),
                        [
                            [
                                sym("n"),
                                sym("i64"),
                                [
                                    sym("if"),
                                    [sym(">"), [sym("-"), sym("total"), sym("off")], 65504],
                                    65504,
                                    [sym("-"), sym("total"), sym("off")]
                                ]
                            ],
                            [
                                sym("p"),
                                sym("i64"),
                                [sym("if"), [sym("<"), sym("n"), 16384], 0, [sym("call"), "rt_acr_upb_stg_get"]]
                            ],
                            [sym("rc"), sym("i64"), -1000]
                        ],
                        [
                            sym("if"),
                            [sym("!="), sym("p"), 0],
                            [
                                sym("progn"),
                                [
                                    sym("memcpy"),
                                    [sym("i64->ptr"), [sym("+"), sym("p"), 32]],
                                    [
                                        sym("i64->ptr"),
                                        [sym("+"), [sym("+"), [sym("-"), [sym("val->i64"), sym("data")], 2], 16], sym("off")]
                                    ],
                                    sym("n")
                                ],
                                [
                                    sym("let"),
                                    [[sym("sb"), sym("i64"), [sym("call"), "rt_acr_upb_begin_mode", sym("fd"), 2]]],
                                    [
                                        sym("if"),
                                        [sym("!="), sym("sb"), 0],
                                        [
                                            sym("if"),
                                            [
                                                sym("and"),
                                                [sym("!="), [sym("and"), sym("sb"), 1], 0],
                                                [sym("<"), [sym("call"), "rt_acr_zc_pressure", [sym("and"), sym("sb"), -2]], 128]
                                            ],
                                            [
                                                sym("progn"),
                                                [sym("call-void"), "rt_acr_upb_fill", sym("w"), sym("fd"), sym("th"), 47, 0, sym("dl")],
                                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 184, [sym("+"), sym("p"), 32]],
                                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 192, sym("n")],
                                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 200, 0],
                                                [sym("set!"), sym("rc"), [sym("call"), "rt_acr_upb_park", [sym("and"), sym("sb"), -2], sym("w"), 3]],
                                                [
                                                    sym("if"),
                                                    [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 200], 0],
                                                    [sym("set!"), sym("p"), 0]
                                                ]
                                            ],
                                            [sym("call-void"), "rt_spin_unlock", [sym("and"), sym("sb"), -2]]
                                        ]
                                    ]
                                ],
                                [sym("call-void"), "rt_acr_upb_stg_put", sym("p")]
                            ]
                        ],
                        [
                            sym("if"),
                            [
                                sym("or"),
                                [sym("=="), sym("rc"), -1000],
                                [sym("=="), sym("rc"), -11],
                                [sym("=="), sym("rc"), -12],
                                [sym("=="), sym("rc"), -22],
                                [sym("=="), sym("rc"), -95],
                                [sym("=="), sym("rc"), -105]
                            ],
                            [
                                sym("progn"),
                                [
                                    sym("set!"),
                                    sym("result"),
                                    [sym("call"), "rt_acr_zc_sync", sym("th"), sym("fd"), sym("data"), sym("off"), sym("deadline")]
                                ],
                                [sym("break")]
                            ]
                        ],
                        [sym("if"), [sym("or"), [sym("<="), sym("rc"), 0], [sym(">"), sym("rc"), sym("n")]], [sym("break")]],
                        [sym("set!"), sym("off"), [sym("+"), sym("off"), sym("rc")]]
                    ]
                ],
                [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("tslot")], 40, -1],
                [sym("call-void"), "rt_acr_tcp_fd_put", sym("th")],
                [sym("if"), [sym("=="), sym("off"), sym("total")], [sym("set!"), sym("result"), sym("off")]],
                [
                    sym("ret"),
                    [
                        sym("if"),
                        [sym(">="), sym("result"), 0],
                        [sym("fix-word"), [sym("shl"), sym("result"), 3]],
                        [None]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_zc_pressure",
            [[sym("sb"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("r"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 48]]],
                [
                    sym("ret"),
                    [
                        sym("+"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 4248],
                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 368]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_zc_sync",
            [
                [sym("th"), sym("i64")],
                [sym("fd"), sym("i64")],
                [sym("data"), sym("val")],
                [sym("off"), sym("i64")],
                [sym("deadline"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("<"), sym("deadline"), 0],
                [sym("tailcall"), "rt_acr_upb_send_sync", sym("th"), sym("fd"), sym("data"), sym("off"), -1]
            ],
            [
                sym("let"),
                [[sym("now"), sym("i64"), [sym("call"), "rt_acr_now_ns"]]],
                [
                    sym("if"),
                    [sym("or"), [sym("<"), sym("now"), 0], [sym(">="), sym("now"), sym("deadline")]],
                    [sym("ret"), -1]
                ],
                [
                    sym("tailcall"),
                    "rt_acr_upb_send_sync",
                    sym("th"),
                    sym("fd"),
                    sym("data"),
                    sym("off"),
                    [sym("sdiv"), [sym("+"), [sym("-"), sym("deadline"), sym("now")], 999999], 1000000]
                ]
            ]
        ]
    ]

# Emit UDP socket records and cancellation transitions under the shard lock.
# local
def xa_acr_upb_udp_state_routines():
    return [
        [
            sym("routine"),
            "rt_acr_udp_state",
            [[sym("r"), sym("i64")], [sym("fd"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("idx"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 4272]]],
                [
                    sym("ret"),
                    [
                        sym("if"),
                        [sym("or"), [sym("=="), sym("idx"), 0], [sym("u>="), sym("fd"), 65536]],
                        0,
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("idx"), [sym("shl"), sym("fd"), 3]]], 0]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_udp_new",
            [[sym("r"), sym("i64")], [sym("fd"), sym("i64")], [sym("th"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("if"), [sym("u>="), sym("fd"), 65536], [sym("ret"), 0]],
            [
                sym("let"),
                [[sym("idx"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 4272]]],
                [
                    sym("if"),
                    [sym("=="), sym("idx"), 0],
                    [
                        sym("progn"),
                        [sym("set!"), sym("idx"), [sym("sys"), sym("mmap"), 0, 524288, 3, 34, -1, 0]],
                        [sym("if"), [sym("<="), sym("idx"), 0], [sym("ret"), 0]],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("r")], 4272, sym("idx")]
                    ]
                ],
                [
                    sym("let"),
                    [
                        [sym("a"), sym("i64"), [sym("sys"), sym("mmap"), 0, 4460544, 3, 34, -1, 0]],
                        [sym("first"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 4256]]
                    ],
                    [sym("if"), [sym("<="), sym("a"), 0], [sym("ret"), 0]],
                    [
                        sym("let"),
                        [[sym("m"), sym("i64"), [sym("sys"), sym("mmap"), 0, 4096, 3, 34, -1, 0]]],
                        [
                            sym("if"),
                            [sym("<="), sym("m"), 0],
                            [sym("progn"), [sym("call-void"), "rt_acr_udp_free_fifo", sym("a")], [sym("ret"), 0]]
                        ],
                        [sym("store"), sym("i32"), [sym("i64->ptr"), sym("m")], 8, [sym("trunc"), sym("i32"), 28]],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("a")], 64, sym("m")]
                    ],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("a")], 0, sym("first")],
                    [
                        sym("if"),
                        [sym("!="), sym("first"), 0],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("first")], 8, sym("a")]
                    ],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("a")], 16, sym("fd")],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("a")], 56, sym("th")],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("r")], 4256, sym("a")],
                    [
                        sym("store"),
                        sym("i64"),
                        [sym("i64->ptr"), [sym("+"), sym("idx"), [sym("shl"), sym("fd"), 3]]],
                        0,
                        sym("a")
                    ],
                    [sym("ret"), sym("a")]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_udp_unlink",
            [[sym("r"), sym("i64")], [sym("a"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("next"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("a")], 0]],
                    [sym("prev"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("a")], 8]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("prev"), 0],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("r")], 4256, sym("next")],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("prev")], 0, sym("next")]
                ],
                [
                    sym("if"),
                    [sym("!="), sym("next"), 0],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("next")], 8, sym("prev")]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_udp_drop",
            [[sym("r"), sym("i64")], [sym("a"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [sym("call-void"), "rt_acr_udp_unlink", sym("r"), sym("a")],
            [sym("call-void"), "rt_acr_udp_release_msg", sym("a")],
            [sym("call-void"), "rt_acr_udp_free_fifo", sym("a")]
        ],
        [
            sym("routine"),
            "rt_acr_udp_free_fifo",
            [[sym("a"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [sym("sys-void"), sym("munmap"), sym("a"), 4460544]
        ],
        [
            sym("routine"),
            "rt_acr_udp_release_msg",
            [[sym("a"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("=="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("a")], 32], 1], 0],
                [sym("sys-void"), sym("munmap"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("a")], 64], 4096]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_udp_cancel",
            [[sym("sb"), sym("i64")], [sym("r"), sym("i64")], [sym("a"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("id"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("a")], 24]],
                    [sym("f"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("a")], 32]]
                ],
                [
                    sym("if"),
                    [sym("or"), [sym("=="), sym("id"), 0], [sym("!="), [sym("and"), sym("f"), 2], 0]],
                    [sym("ret"), 0]
                ],
                [
                    sym("if"),
                    [sym("=="), [sym("and"), sym("f"), 1], 0],
                    [sym("progn"), [sym("store"), sym("i64"), [sym("i64->ptr"), sym("a")], 24, 0], [sym("ret"), 0]]
                ],
                [
                    sym("if"),
                    [sym("=="), [sym("call"), "rt_acr_uring_cancel_token_locked", sym("r"), sym("id")], 0],
                    [sym("progn"), [sym("call-void"), "rt_acr_uring_kick", sym("sb")], [sym("ret"), 2]]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("a")], 32, [sym("or"), sym("f"), 2]],
                [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), sym("r")],
                    208,
                    [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 208], 1]
                ],
                [sym("if"), [sym("!="), [sym("call"), "rt_acr_uring_local_p", sym("sb")], 0], [sym("ret"), 1]],
                [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), sym("r")],
                    248,
                    [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 248], 1]
                ],
                [sym("call-void"), "rt_acr_uring_kick", sym("sb")],
                [sym("ret"), 0]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_udp_forget",
            [[sym("sb"), sym("i64")], [sym("r"), sym("i64")], [sym("fd"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("a"), sym("i64"), [sym("call"), "rt_acr_udp_state", sym("r"), sym("fd")]]],
                [sym("if"), [sym("=="), sym("a"), 0], [sym("ret"), 0]],
                [
                    sym("store"),
                    sym("i64"),
                    [
                        sym("i64->ptr"),
                        [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 4272], [sym("shl"), sym("fd"), 3]]
                    ],
                    0,
                    0
                ],
                [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), sym("a")],
                    32,
                    [sym("or"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("a")], 32], 4]
                ],
                [
                    sym("let"),
                    [[sym("q"), sym("i64"), [sym("call"), "rt_acr_udp_cancel", sym("sb"), sym("r"), sym("a")]]],
                    [
                        sym("if"),
                        [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("a")], 24], 0],
                        [sym("call-void"), "rt_acr_udp_drop", sym("r"), sym("a")]
                    ],
                    [sym("ret"), sym("q")]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_udp_wait_cancelled",
            [[sym("sb"), sym("i64")], [sym("fd"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("r"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 48]]],
                [sym("if"), [sym("=="), sym("r"), 0], [sym("ret")]],
                [
                    sym("let"),
                    [[sym("a"), sym("i64"), [sym("call"), "rt_acr_udp_state", sym("r"), sym("fd")]]],
                    [
                        sym("if"),
                        [
                            sym("and"),
                            [sym("!="), sym("a"), 0],
                            [sym("=="), [sym("call"), "rt_acr_upb_accept_has_waiter", sym("fd"), 8], 0]
                        ],
                        [sym("call"), "rt_acr_udp_cancel", sym("sb"), sym("r"), sym("a")]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_udp_stage",
            [[sym("r"), sym("i64")], [sym("id"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("fd"), sym("i64"), [sym("-"), [sym("and"), sym("id"), 131071], 1]],
                    [sym("a"), sym("i64"), [sym("call"), "rt_acr_udp_state", sym("r"), sym("fd")]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("=="), sym("a"), 0],
                        [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("a")], 24], sym("id")]
                    ],
                    [sym("ret"), 1]
                ],
                [
                    sym("if"),
                    [sym("=="), [sym("call"), "rt_acr_udp_ring_setup", sym("r")], 0],
                    [
                        sym("progn"),
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("a")], 32, 8],
                        [
                            sym("ret"),
                            [
                                sym("if"),
                                [sym("=="), [sym("call"), "rt_acr_uring_put_locked", sym("r"), 0, -1, 0, sym("id")], 0],
                                0,
                                1
                            ]
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [
                        sym("=="),
                        [
                            sym("call"),
                            "rt_acr_udp_sqe",
                            sym("r"),
                            sym("fd"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("a")], 64],
                            sym("id")
                        ],
                        0
                    ],
                    [sym("ret"), 0]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("a")], 32, 1],
                [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), sym("r")],
                    4264,
                    [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 4264], 1]
                ],
                [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), sym("r")],
                    192,
                    [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 192], 1]
                ],
                [sym("call-void"), "rt_acr_p3_stat", sym("r"), 43, 1],
                [sym("call-void"), "rt_acr_p3_stat", sym("r"), 46, 1],
                [sym("ret"), 1]
            ]
        ]
    ]

# Emit UDP completion handlers that validate bounds and preserve whole datagrams in FIFO order.
# local
def xa_acr_upb_udp_cqe_routines():
    return [
        [
            sym("routine"),
            "rt_acr_udp_stash",
            [
                [sym("sb"), sym("i64")],
                [sym("r"), sym("i64")],
                [sym("a"), sym("i64")],
                [sym("src"), sym("ptr")],
                [sym("res"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("if"), [sym("or"), [sym("<"), sym("res"), 44], [sym(">"), sym("res"), 69632]], [sym("ret"), 0]],
            [
                sym("let*"),
                [
                    [sym("name"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("src"), 0]]],
                    [sym("control"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("src"), 4]]],
                    [sym("payload"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("src"), 8]]],
                    [sym("flags"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("src"), 12]]],
                    [sym("family"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i16"), sym("src"), 16]]],
                    [sym("tail"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("a")], 48]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [
                            sym("and"),
                            [sym("not"), [sym("and"), [sym("=="), sym("name"), 16], [sym("=="), sym("family"), 2]]],
                            [sym("not"), [sym("and"), [sym("=="), sym("name"), 28], [sym("=="), sym("family"), 10]]]
                        ],
                        [sym("!="), sym("control"), 0],
                        [sym("!="), [sym("and"), sym("flags"), 40], 0],
                        [sym(">"), sym("payload"), [sym("-"), sym("res"), 44]]
                    ],
                    [sym("ret"), 0]
                ],
                [sym("call-void"), "rt_acr_udp_mark", sym("sb"), sym("r"), sym("a")],
                [
                    sym("let"),
                    [[sym("w"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("a")], 80]]],
                    [
                        sym("if"),
                        [sym("!="), sym("w"), 0],
                        [
                            sym("let"),
                            [[sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 176]]],
                            [
                                sym("if"),
                                [sym("<"), sym("n"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 192]],
                                [
                                    sym("progn"),
                                    [
                                        sym("call-void"),
                                        "rt_acr_udp_copy_msg",
                                        sym("src"),
                                        [
                                            sym("i64->ptr"),
                                            [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 184], [sym("shl"), sym("n"), 6]]
                                        ],
                                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 168]
                                    ],
                                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 176, [sym("+"), sym("n"), 1]],
                                    [sym("ret"), 1]
                                ]
                            ]
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [sym(">="), [sym("-"), sym("tail"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("a")], 40]], 64],
                    [sym("ret"), 0]
                ],
                [
                    sym("let*"),
                    [
                        [sym("off"), sym("i64"), [sym("*"), [sym("and"), sym("tail"), 63], 69632]],
                        [sym("bytes"), sym("i64"), [sym("+"), 44, sym("payload")]],
                        [sym("hi"), sym("i64"), [sym("+"), sym("off"), sym("bytes")]]
                    ],
                    [
                        sym("memcpy"),
                        [sym("i64->ptr"), [sym("+"), [sym("+"), sym("a"), 4096], sym("off")]],
                        sym("src"),
                        sym("bytes")
                    ],
                    [
                        sym("if"),
                        [sym(">"), sym("hi"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("a")], 88]],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("a")], 88, sym("hi")]
                    ]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("a")], 48, [sym("+"), sym("tail"), 1]],
                [sym("ret"), 1]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_udp_cqe_record",
            [[sym("r"), sym("i64")], [sym("fd"), sym("i64")], [sym("id"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("a"), sym("i64"), [sym("call"), "rt_acr_udp_state", sym("r"), sym("fd")]]],
                [
                    sym("if"),
                    [
                        sym("and"),
                        [sym("!="), sym("a"), 0],
                        [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("a")], 24], sym("id")]
                    ],
                    [sym("ret"), sym("a")]
                ],
                [sym("set!"), sym("a"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 4256]],
                [
                    sym("while"),
                    [sym("!="), sym("a"), 0],
                    [
                        sym("if"),
                        [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("a")], 24], sym("id")],
                        [sym("ret"), sym("a")]
                    ],
                    [sym("set!"), sym("a"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("a")], 0]]
                ],
                [sym("ret"), 0]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_udp_mark",
            [[sym("sb"), sym("i64")], [sym("r"), sym("i64")], [sym("a"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("a")], 72], 0],
                [sym("ret")]
            ],
            [
                sym("store"),
                sym("i64"),
                [sym("i64->ptr"), sym("a")],
                72,
                [sym("or"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 4328], 1]
            ],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("r")], 4328, sym("a")],
            [
                sym("if"),
                [
                    sym("!="),
                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("a")], 40],
                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("a")], 48]
                ],
                [sym("ret")]
            ],
            [
                sym("let-mv"),
                [[sym("first"), sym("i64")], [sym("noff"), sym("i64")]],
                [
                    sym("call"),
                    "rt_acr_reactor_fd_iter",
                    [sym("+"), sym("sb"), 24],
                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("a")], 16]
                ],
                [
                    sym("let"),
                    [[sym("w"), sym("i64"), sym("first")]],
                    [
                        sym("while"),
                        [sym("!="), sym("w"), 0],
                        [
                            sym("if"),
                            [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 112], 8],
                            [sym("progn"), [sym("store"), sym("i64"), [sym("i64->ptr"), sym("a")], 80, sym("w")], [sym("ret")]]
                        ],
                        [
                            sym("set!"),
                            sym("w"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("w"), sym("noff")]], 0]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_udp_flush",
            [[sym("sb"), sym("i64")], [sym("r"), sym("i64")], [sym("wake0"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("a"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 4328]],
                    [sym("wake"), sym("i64"), sym("wake0")]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("r")], 4328, 0],
                [
                    sym("while"),
                    [sym("!="), sym("a"), 0],
                    [
                        sym("let"),
                        [
                            [
                                sym("next"),
                                sym("i64"),
                                [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("a")], 72], -2]
                            ],
                            [sym("w"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("a")], 80]]
                        ],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("a")], 72, 0],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("a")], 80, 0],
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym("!="), sym("w"), 0],
                                [sym(">"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 176], 0]
                            ],
                            [
                                sym("progn"),
                                [sym("call-void"), "rt_acr_reactor_unlink_locked", [sym("+"), sym("sb"), 24], sym("w")],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 48, 1],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 0, sym("wake")],
                                [sym("set!"), sym("wake"), sym("w")]
                            ]
                        ],
                        [
                            sym("let"),
                            [
                                [
                                    sym("queued"),
                                    sym("i64"),
                                    [
                                        sym("-"),
                                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("a")], 48],
                                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("a")], 40]
                                    ]
                                ]
                            ],
                            [
                                sym("if"),
                                [
                                    sym("and"),
                                    [sym(">"), sym("queued"), 0],
                                    [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 4304], 0],
                                    [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("r")], 216], 0]
                                ],
                                [
                                    sym("progn"),
                                    [
                                        sym("store"),
                                        sym("i64"),
                                        [sym("i64->ptr"), sym("a")],
                                        32,
                                        [sym("or"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("a")], 32], 16]
                                    ],
                                    [sym("call"), "rt_acr_udp_cancel", sym("sb"), sym("r"), sym("a")]
                                ]
                            ],
                            [
                                sym("if"),
                                [
                                    sym("or"),
                                    [sym(">"), sym("queued"), 0],
                                    [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("a")], 24], 0]
                                ],
                                [
                                    sym("set!"),
                                    sym("wake"),
                                    [
                                        sym("call"),
                                        "rt_acr_udp_wake",
                                        sym("sb"),
                                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("a")], 16],
                                        sym("wake")
                                    ]
                                ]
                            ]
                        ],
                        [sym("set!"), sym("a"), sym("next")]
                    ]
                ],
                [sym("ret"), sym("wake")]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_udp_wake",
            [[sym("sb"), sym("i64")], [sym("fd"), sym("i64")], [sym("wake0"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let-mv"),
                [[sym("first"), sym("i64")], [sym("noff"), sym("i64")]],
                [sym("call"), "rt_acr_reactor_fd_iter", [sym("+"), sym("sb"), 24], sym("fd")],
                [
                    sym("let"),
                    [[sym("w"), sym("i64"), sym("first")], [sym("wake"), sym("i64"), sym("wake0")]],
                    [
                        sym("while"),
                        [sym("!="), sym("w"), 0],
                        [
                            sym("let"),
                            [
                                [
                                    sym("next"),
                                    sym("i64"),
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("w"), sym("noff")]], 0]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 112], 8],
                                [
                                    sym("progn"),
                                    [sym("call-void"), "rt_acr_reactor_unlink_locked", [sym("+"), sym("sb"), 24], sym("w")],
                                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 48, 1],
                                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 0, sym("wake")],
                                    [sym("set!"), sym("wake"), sym("w")]
                                ]
                            ],
                            [sym("set!"), sym("w"), sym("next")]
                        ]
                    ],
                    [sym("ret"), sym("wake")]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_udp_cqe",
            [
                [sym("sb"), sym("i64")],
                [sym("r"), sym("i64")],
                [sym("id"), sym("i64")],
                [sym("res"), sym("i64")],
                [sym("flags"), sym("i64")],
                [sym("wake"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("fd"), sym("i64"), [sym("-"), [sym("and"), sym("id"), 131071], 1]],
                    [sym("a"), sym("i64"), [sym("call"), "rt_acr_udp_cqe_record", sym("r"), sym("fd"), sym("id")]],
                    [
                        sym("f"),
                        sym("i64"),
                        [sym("if"), [sym("=="), sym("a"), 0], 0, [sym("load"), sym("i64"), [sym("i64->ptr"), sym("a")], 32]]
                    ],
                    [sym("bid"), sym("i64"), [sym("shr"), sym("flags"), 16]]
                ],
                [
                    sym("if"),
                    [
                        sym("and"),
                        [sym("!="), [sym("and"), sym("flags"), 1], 0],
                        [sym("u<"), sym("bid"), 256],
                        [sym("!="), sym("res"), -105]
                    ],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_acr_p3_stat", sym("r"), 47, 1],
                        [
                            sym("if"),
                            [sym("and"), [sym("!="), sym("a"), 0], [sym("=="), [sym("and"), sym("f"), 4], 0]],
                            [
                                sym("let*"),
                                [
                                    [
                                        sym("src"),
                                        sym("ptr"),
                                        [
                                            sym("i64->ptr"),
                                            [
                                                sym("+"),
                                                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 4288],
                                                [sym("*"), sym("bid"), 69632]
                                            ]
                                        ]
                                    ],
                                    [
                                        sym("taken"),
                                        sym("i64"),
                                        [sym("call"), "rt_acr_udp_stash", sym("sb"), sym("r"), sym("a"), sym("src"), sym("res")]
                                    ]
                                ],
                                [sym("call-void"), "rt_acr_p3_stat", sym("r"), [sym("if"), [sym("=="), sym("taken"), 0], 45, 44], 1]
                            ]
                        ],
                        [sym("call-void"), "rt_acr_udp_recycle", sym("r"), sym("bid")],
                        [sym("call-void"), "rt_acr_p3_stat", sym("r"), 47, -1]
                    ]
                ],
                [sym("if"), [sym("=="), sym("a"), 0], [sym("ret"), sym("wake")]],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("flags"), 2], 0],
                    [
                        sym("store"),
                        sym("i64"),
                        [sym("i64->ptr"), sym("r")],
                        200,
                        [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 200], 1]
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), [sym("and"), sym("flags"), 2], 0],
                    [
                        sym("progn"),
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("a")], 24, 0],
                        [
                            sym("if"),
                            [sym("!="), [sym("and"), sym("f"), 1], 0],
                            [
                                sym("progn"),
                                [
                                    sym("store"),
                                    sym("i64"),
                                    [sym("i64->ptr"), sym("r")],
                                    4264,
                                    [sym("-"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 4264], 1]
                                ],
                                [sym("call-void"), "rt_acr_p3_stat", sym("r"), 46, -1]
                            ]
                        ],
                        [
                            sym("store"),
                            sym("i64"),
                            [sym("i64->ptr"), sym("a")],
                            32,
                            [
                                sym("or"),
                                [sym("and"), sym("f"), 28],
                                [
                                    sym("if"),
                                    [
                                        sym("and"),
                                        [sym("<"), sym("res"), 0],
                                        [sym("!="), sym("res"), -105],
                                        [sym("!="), sym("res"), -125]
                                    ],
                                    8,
                                    0
                                ]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("!="), [sym("and"), sym("f"), 4], 0],
                            [
                                sym("progn"),
                                [
                                    sym("if"),
                                    [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 4304], 0],
                                    [sym("call-void"), "rt_acr_udp_drop", sym("r"), sym("a")]
                                ],
                                [sym("ret"), sym("wake")]
                            ]
                        ],
                        [sym("call-void"), "rt_acr_udp_mark", sym("sb"), sym("r"), sym("a")]
                    ]
                ],
                [sym("ret"), sym("wake")]
            ]
        ]
    ]

# Emit the UDP FIFO transfer to a live handle and safe stalled-owner fallback.
# local
def xa_acr_upb_udp_spill_routines():
    return [
        [
            sym("routine"),
            "rt_acr_udp_spill_all",
            [[sym("r"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("a"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 4256]]],
                [
                    sym("while"),
                    [sym("!="), sym("a"), 0],
                    [
                        sym("let"),
                        [[sym("next"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("a")], 0]]],
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym("=="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("a")], 32], 4], 0],
                                [
                                    sym("!="),
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("a")], 40],
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("a")], 48]
                                ]
                            ],
                            [
                                sym("let*"),
                                [
                                    [sym("th"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("a")], 56]],
                                    [sym("lk"), sym("i64"), [sym("call"), "rt_acr_tcp_fd_lock_ptr", sym("th")]]
                                ],
                                [sym("call-void"), "rt_spin_lock", sym("lk")],
                                [
                                    sym("let"),
                                    [[sym("ep"), sym("i64"), [sym("call"), "rt_acr_tcp_fd_slot_locked", sym("th")]]],
                                    [
                                        sym("if"),
                                        [
                                            sym("and"),
                                            [sym("!="), sym("ep"), 0],
                                            [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ep")], 24], 2]
                                        ],
                                        [
                                            sym("progn"),
                                            [sym("call-void"), "rt_acr_udp_unlink", sym("r"), sym("a")],
                                            [sym("call-void"), "rt_acr_udp_release_msg", sym("a")],
                                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("a")], 64, 0],
                                            [
                                                sym("store"),
                                                sym("i64"),
                                                [
                                                    sym("i64->ptr"),
                                                    [
                                                        sym("+"),
                                                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 4272],
                                                        [sym("shl"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("a")], 16], 3]
                                                    ]
                                                ],
                                                0,
                                                0
                                            ],
                                            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("ep")], 32, sym("a")],
                                            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("ep")], 16, 1]
                                        ]
                                    ]
                                ],
                                [sym("call-void"), "rt_spin_unlock", sym("lk")]
                            ]
                        ],
                        [sym("set!"), sym("a"), sym("next")]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_udp_peer_p",
            [[sym("r"), sym("i64")], [sym("fd"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("a"), sym("i64"), [sym("call"), "rt_acr_udp_state", sym("r"), sym("fd")]]],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("=="), sym("a"), 0],
                        [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("a")], 32], 1], 0],
                        [
                            sym("!="),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("a")], 40],
                            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("a")], 48]
                        ]
                    ],
                    [sym("ret"), 0]
                ],
                [
                    sym("let"),
                    [
                        [
                            sym("w"),
                            sym("i64"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("call"), "rt_acr_reactor_fdwt_ptr", sym("fd")]], 0]
                        ],
                        [sym("n"), sym("i64"), 0]
                    ],
                    [
                        sym("while"),
                        [sym("!="), sym("w"), 0],
                        [
                            sym("if"),
                            [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 112], 8],
                            [sym("set!"), sym("n"), [sym("+"), sym("n"), 1]]
                        ],
                        [sym("if"), [sym(">"), sym("n"), 1], [sym("ret"), 0]],
                        [sym("set!"), sym("w"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 120]]
                    ],
                    [sym("ret"), [sym("if"), [sym("=="), sym("n"), 1], 1, 0]]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_udp_peer_fallback",
            [[sym("sb"), sym("i64")], [sym("r"), sym("i64")], [sym("fd"), sym("i64")], [sym("th"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [
                        sym("ep"),
                        sym("i64"),
                        [
                            sym("+"),
                            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tcp_fd_tbl"]], 0],
                            [sym("shl"), [sym("and"), sym("th"), 1048575], 6]
                        ]
                    ]
                ],
                [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("ep")], 16, 1],
                [sym("call"), "rt_acr_udp_forget", sym("sb"), sym("r"), sym("fd")]
            ]
        ]
    ]

# Return every completion I/O Alien-S v2 form, appended to the reactor's form list.
def xa_acr_upb_routines():
    return xa_acr_reactor_concat(
        [
            xa_acr_upb_data_forms(),
            xa_acr_upb_ring_routines(),
            xa_acr_upb_accept_probe_routines(),
            xa_acr_upb_accept_table_routines(),
            xa_acr_upb_accept_cqe_routines(),
            xa_acr_upb_accept_actor_routines(),
            xa_acr_upb_accept_close_routines(),
            xa_acr_upb_stash_routines(),
            xa_acr_upb_cqe_routines(),
            xa_acr_upb_cancel_routines(),
            xa_acr_upb_begin_routines(),
            xa_acr_upb_op_routines(),
            xa_acr_upb_read_routines(),
            xa_acr_upb_spill_routines(),
            xa_acr_upb_splice_routines(),
            xa_acr_upb_stg_routines(),
            xa_acr_upb_send_routines(),
            xa_acr_upb_zc_cqe_routines(),
            xa_acr_upb_zc_write_routines(),
            xa_acr_upb_udp_state_routines(),
            xa_acr_upb_udp_cqe_routines(),
            xa_acr_upb_udp_spill_routines()
        ]
    )

# Return the exact signature allowlist for every routine in xa-acr-upb-routines.
def xa_acr_upb_expected_sigs():
    return [
        ["rt_acr_upb_choose", None, ["i64"]],
        ["rt_acr_upb_setup", ["i64"], ["i64"]],
        ["rt_acr_uring_dispose", ["i64"], None],
        ["rt_acr_upb_recycle_locked", ["i64", "i64"], None],
        ["rt_acr_upb_ent", ["i64", "i64"], ["i64"]],
        ["rt_acr_upb_pinned", ["i64", "i64"], ["i64"]],
        ["rt_acr_upb_accept_probe", None, ["i64"]],
        ["rt_acr_upb_accept_probe_connect", ["i64", "i64"], ["i64"]],
        ["rt_acr_upb_accept_probe_drain", ["i64"], ["i64"]],
        ["rt_acr_upb_accept_state", ["i64", "i64"], ["i64"]],
        ["rt_acr_upb_accept_new_locked", ["i64", "i64", "i64"], ["i64"]],
        ["rt_acr_upb_accept_pop_locked", ["i64", "i64"], ["i64"]],
        ["rt_acr_upb_accept_push_locked", ["i64", "i64", "i64"], None],
        ["rt_acr_upb_accept_detach_locked", ["i64", "i64"], None],
        ["rt_acr_upb_accept_clear_locked", ["i64", "i64"], None],
        ["rt_acr_upb_accept_drop_locked", ["i64", "i64", "i64"], None],
        ["rt_acr_upb_accept_release", ["i64"], None],
        ["rt_acr_upb_accept_arm_locked", ["i64", "i64", "i64"], ["i64"]],
        ["rt_acr_upb_accept_sqe_locked", ["i64", "i64"], ["i64"]],
        ["rt_acr_upb_accept_disarm_locked", ["i64", "i64", "i64"], None],
        ["rt_acr_upb_accept_has_waiter", ["i64", "i64"], ["i64"]],
        ["rt_acr_upb_accept_idle_locked", ["i64", "i64"], None],
        ["rt_acr_upb_accept_deliver_locked", ["i64", "i64", "i64", "i64", "i64"], ["i64", "i64"]],
        ["rt_acr_upb_accept_offer_locked", ["i64", "i64", "i64", "i64", "i64"], ["i64"]],
        ["rt_acr_upb_accept_cqe_locked", ["i64", "i64", "i64", "i64", "i64", "i64"], ["i64"]],
        ["rt_acr_upb_accept_stat_locked", ["i64", "i64"], ["i64"]],
        ["rt_acr_upb_accept_kind", ["i64"], ["i64"]],
        ["rt_acr_upb_accept_ring_locked", ["i64"], ["i64"]],
        ["rt_acr_upb_accept", ["i64", "i64", "i64", "i64"], ["i64"]],
        ["rt_acr_upb_accept_resume_locked", ["i64", "i64", "i64"], None],
        ["rt_acr_upb_accept_wait_locked", ["i64", "i64", "i64", "i64", "i64", "i64"], ["i64"]],
        ["rt_acr_upb_accept_result", ["i64", "i64", "i64", "i64"], ["i64"]],
        ["rt_acr_upb_accept_saved", ["i64", "i64"], ["i64"]],
        ["rt_acr_upb_accept_close", ["i64", "i64"], ["i64"]],
        ["rt_acr_upb_accept_await", ["i64", "i64"], ["i64"]],
        ["rt_acr_upb_accept_retire_locked", ["i64", "i64", "i64"], ["i64"]],
        ["rt_acr_upb_accept_save_locked", ["i64", "i64", "i64"], None],
        ["rt_acr_upb_accept_retire_cancel_locked", ["i64", "i64", "i64"], ["i64"]],
        ["rt_acr_upb_accept_drain_locked", ["i64", "i64", "i64", "i64"], ["i64"]],
        ["rt_acr_upb_sqe_locked", ["i64", "i64", "i64"], ["i64"]],
        ["rt_acr_upb_put_sqe", ["i64", "i64", "i64", "i64"], ["i64"]],
        ["rt_acr_upb_put_zc_sqe", ["i64", "i64", "i64", "i64"], ["i64"]],
        ["rt_acr_upb_push_locked", ["i64", "i64", "i64", "i64"], None],
        ["rt_acr_upb_take_locked", ["i64", "i64", "i64", "i64"], ["i64"]],
        ["rt_acr_upb_forget_locked", ["i64", "i64", "i64"], ["i64"]],
        ["rt_acr_upb_dirty_mark_locked", ["i64", "i64"], None],
        ["rt_acr_upb_ms_cqe_locked", ["i64", "i64", "i64", "i64", "i64", "i64"], ["i64"]],
        ["rt_acr_upb_deliver_locked", ["i64", "i64", "i64", "i64"], ["i64"]],
        ["rt_acr_upb_flush_dirty_locked", ["i64", "i64", "i64"], ["i64"]],
        ["rt_acr_upb_find_locked", ["i64", "i64", "i64", "i64"], ["i64"]],
        ["rt_acr_upb_cqe_locked", ["i64", "i64", "i64", "i64", "i64", "i64"], ["i64"]],
        ["rt_acr_upb_cancel_locked", ["i64", "i64", "i64"], None],
        ["rt_acr_upb_retire_locked", ["i64", "i64", "i64"], ["i64"]],
        ["rt_acr_upb_test_stat", ["i64"], ["i64"]],
        ["rt_acr_upb_begin", ["i64"], ["i64"]],
        ["rt_acr_upb_begin_mode", ["i64", "i64"], ["i64"]],
        ["rt_acr_upb_park", ["i64", "i64", "i64"], ["i64"]],
        ["rt_acr_upb_park_wk", ["i64", "i64", "i64", "i64"], ["i64"]],
        ["rt_acr_upb_token_locked", ["i64", "i64", "i64"], ["i64"]],
        ["rt_acr_upb_stream_p", ["i64"], ["i64"]],
        ["rt_acr_upb_fill", ["i64", "i64", "i64", "i64", "i64", "i64"], None],
        ["rt_acr_upb_unlock_wake", ["i64", "i64"], None],
        ["rt_acr_upb_recv_locked", ["i64", "i64", "i64", "i64"], ["i64"]],
        ["rt_acr_upb_ring_read", ["i64", "i64", "i64", "i64", "i64", "i64", "i64"], ["i64"]],
        ["rt_acr_upb_read_result", ["i64", "i64", "i64"], ["val"]],
        ["rt_acr_upb_read_staged", ["i64", "i64", "i64", "i64", "i64"], ["val"]],
        ["rt_acr_upb_read_large", ["i64", "i64", "i64", "i64"], ["val"]],
        ["rt_acr_upb_read", ["i64", "i64", "i64", "i64"], ["val"]],
        ["rt_acr_upb_spill_all_locked", ["i64"], None],
        ["rt_acr_upb_spill_put_locked", ["i64", "i64", "i64", "i64"], None],
        ["rt_acr_upb_spill_take", ["i64", "i64", "i64"], ["i64"]],
        ["rt_acr_upb_spill_drop", ["i64"], None],
        ["rt_acr_upb_relay", ["i64", "i64", "i64", "i64", "i64", "i64"], ["i64"]],
        ["rt_acr_upb_detach_read", ["i64", "i64", "i64", "i64", "i64", "i64"], ["i64"]],
        ["rt_acr_upb_splice_pre", ["i64", "i64", "i64", "i64", "i64", "i64"], ["i64", "i64"]],
        ["rt_acr_tcp_splice_impl", ["i64", "i64", "i64", "i64", "i64", "i64"], ["i64"]],
        ["rt_acr_upb_splice_pipe", ["i64", "i64", "i64", "i64", "i64", "i64"], ["i64"]],
        ["rt_acr_upb_stg_get", None, ["i64"]],
        ["rt_acr_upb_stg_put", ["i64"], None],
        ["rt_acr_upb_stg_drain", None, None],
        ["rt_acr_upb_stg_cached", None, ["i64"]],
        ["rt_acr_upb_send_loop", ["i64", "i64", "i64", "val", "i64", "i64", "i64"], ["i64", "i64"]],
        ["rt_acr_upb_send_sync", ["i64", "i64", "val", "i64", "i64"], ["i64"]],
        ["rt_acr_upb_write_sync", ["i64", "i64", "val", "i64", "i64"], ["val"]],
        ["rt_acr_upb_write_ops", ["i64", "i64", "val", "i64", "i64"], ["val"]],
        ["rt_acr_upb_write", ["i64", "i64", "val", "i64"], ["val"]],
        ["rt_acr_zc_publish", ["i64", "i64", "i64"], None],
        ["rt_acr_zc_cqe", ["i64", "i64", "i64", "i64"], ["i64"]],
        ["rt_acr_zc_owned_p", ["i64", "i64"], ["i64"]],
        ["rt_acr_zc_abandon", ["i64"], None],
        ["rt_acr_zc_write", ["i64", "i64", "val", "i64"], ["val"]],
        ["rt_acr_zc_pressure", ["i64"], ["i64"]],
        ["rt_acr_zc_sync", ["i64", "i64", "val", "i64", "i64"], ["i64"]],
        ["rt_acr_udp_state", ["i64", "i64"], ["i64"]],
        ["rt_acr_udp_new", ["i64", "i64", "i64"], ["i64"]],
        ["rt_acr_udp_unlink", ["i64", "i64"], None],
        ["rt_acr_udp_drop", ["i64", "i64"], None],
        ["rt_acr_udp_free_fifo", ["i64"], None],
        ["rt_acr_udp_release_msg", ["i64"], None],
        ["rt_acr_udp_cancel", ["i64", "i64", "i64"], ["i64"]],
        ["rt_acr_udp_forget", ["i64", "i64", "i64"], ["i64"]],
        ["rt_acr_udp_wait_cancelled", ["i64", "i64"], None],
        ["rt_acr_udp_stage", ["i64", "i64"], ["i64"]],
        ["rt_acr_udp_stash", ["i64", "i64", "i64", "ptr", "i64"], ["i64"]],
        ["rt_acr_udp_mark", ["i64", "i64", "i64"], None],
        ["rt_acr_udp_flush", ["i64", "i64", "i64"], ["i64"]],
        ["rt_acr_udp_cqe_record", ["i64", "i64", "i64"], ["i64"]],
        ["rt_acr_udp_wake", ["i64", "i64", "i64"], ["i64"]],
        ["rt_acr_udp_cqe", ["i64", "i64", "i64", "i64", "i64", "i64"], ["i64"]],
        ["rt_acr_udp_spill_all", ["i64"], None],
        ["rt_acr_udp_peer_p", ["i64", "i64"], ["i64"]],
        ["rt_acr_udp_peer_fallback", ["i64", "i64", "i64", "i64"], None]
    ]

# Prepend n zero quads to the reversed data IR acc (the staging slab pool slots).
# local
def xa_acr_upb_zero_quads(acc, n):
    if (n <= 0):
        return acc
    else:
        return xa_acr_upb_zero_quads(xa_asm(acc, quad_data(0)), al_wrap((n - 1)))

# Return the trailing uring-only .data IR: the issuer-rejection counter, the requested buffer count, and the
# staging slab pool (slot count + 1, map count, 128 slots). Emitters place it after all other data so no epoll
# offset moves.
def xa_acr_upb_uring_data_ir():
    return reverse(
        xa_acr_upb_zero_quads(xa_asm(
            None,
            label("acr_uring_eexist"),
            quad_data(0),
            label("acr_uring_pbuf_on"),
            quad_data(0),
            label("acr_uring_batch_on"),
            quad_data(0),
            label("acr_uring_accept_ok"),
            quad_data(0),
            label("acr_upb_stg_cap"),
            quad_data(0),
            label("acr_upb_stg_miss"),
            quad_data(0),
            label("acr_uring_p3_ok"),
            quad_data(0),
            label("acr_uring_p3_stats"),
            quad_data(0),
            quad_data(0),
            quad_data(0),
            quad_data(0),
            quad_data(0),
            quad_data(0),
            quad_data(0),
            quad_data(0),
            quad_data(0),
            quad_data(0),
            quad_data(0),
            quad_data(0),
            quad_data(0),
            quad_data(0),
            label("acr_upb_stg_slots")
        ), 128)
    )

