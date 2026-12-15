# [Alien pure view (python) | 22 fns, 0 structs | 0 effectful]
# Alien semantics helpers used below
class _AlSym:  # an Alien symbol: interned by name, so == / is / case compare symbols by name (never equal to a string)
    __slots__ = ("name",)
    def __init__(self, name): self.name = name
    def __repr__(self): return self.name
_al_syms = {}
def sym(s): return _al_syms.setdefault(s, _AlSym(s))

# Emit the monotonic clock, shard and per-fd record lookups, home locking and re-homing.
# local
def xa_acr_reactor_core_shard_routines():
    return [[
        sym("routine"),
        "rt_acr_monotonic_ns",
        [[sym("unused"), sym("val")]],
        sym("->"),
        [sym("val")],
        [sym("call-void"), "rt_w1s_chk_cap", 1],
        [
            sym("let"),
            [[sym("now"), sym("i64"), [sym("call"), "rt_acr_now_ns"]]],
            [
                sym("if"),
                [
                    sym("and"),
                    [sym(">="), sym("now"), 0],
                    [sym("=="), [sym("sar"), [sym("shl"), sym("now"), 3], 3], sym("now")]
                ],
                [sym("ret"), [sym("fix-word"), [sym("shl"), sym("now"), 3]]]
            ],
            [
                sym("ret"),
                [sym("call-rt"), "rt_u64_to_val", [sym("if"), [sym("<"), sym("now"), 0], 0, sym("now")]]
            ]
        ]
    ], [
        sym("routine"),
        "rt_acr_reactor_shard_ptr",
        [[sym("fd"), sym("i64")]],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard")],
        [
            sym("let"),
            [[sym("hp"), sym("i64"), [sym("call"), "rt_acr_reactor_fdsh_ptr", sym("fd")]]],
            [
                sym("if"),
                [sym("!="), sym("hp"), 0],
                [
                    sym("let"),
                    [
                        [
                            sym("h"),
                            sym("i64"),
                            [sym("and"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("hp")], 0], 65535]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym(">"), sym("h"), 0],
                        [
                            sym("ret"),
                            [
                                sym("+"),
                                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_wshards"]], 0],
                                [sym("shl"), [sym("-"), sym("h"), 1], 7]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [sym("tailcall"), "rt_acr_reactor_default_shard", sym("fd")]
    ], [
        sym("routine"),
        "rt_acr_reactor_default_shard",
        [[sym("fd"), sym("i64")]],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard")],
        [
            sym("let*"),
            [
                [
                    sym("ns"),
                    sym("i64"),
                    [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_nshards"]], 0]
                ],
                [
                    sym("base"),
                    sym("i64"),
                    [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_shard_base"]], 0]
                ]
            ],
            [sym("if"), [sym("or"), [sym("<="), sym("ns"), 0], [sym("=="), sym("base"), 0]], [sym("ret"), 0]],
            [
                sym("let*"),
                [
                    [sym("mask"), sym("i64"), [sym("-"), sym("ns"), 1]],
                    [sym("nfd"), sym("i64"), [sym("if"), [sym("<"), sym("fd"), 0], 0, sym("fd")]],
                    [
                        sym("idx"),
                        sym("i64"),
                        [
                            sym("if"),
                            [sym("=="), [sym("and"), sym("ns"), sym("mask")], 0],
                            [sym("and"), sym("nfd"), sym("mask")],
                            [sym("urem"), sym("nfd"), sym("ns")]
                        ]
                    ]
                ],
                [sym("ret"), [sym("+"), sym("base"), [sym("shl"), sym("idx"), 7]]]
            ]
        ]
    ], [
        sym("routine"),
        "rt_acr_reactor_fdsh_ptr",
        [[sym("fd"), sym("i64")]],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard")],
        [sym("if"), [sym("or"), [sym("<"), sym("fd"), 0], [sym(">="), sym("fd"), 1048576]], [sym("ret"), 0]],
        [
            sym("let"),
            [
                [
                    sym("tbl"),
                    sym("i64"),
                    [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_fdst"]], 0]
                ]
            ],
            [sym("if"), [sym("=="), sym("tbl"), 0], [sym("ret"), 0]],
            [sym("ret"), [sym("+"), [sym("+"), sym("tbl"), 16], [sym("shl"), sym("fd"), 6]]]
        ]
    ], [
        sym("routine"),
        "rt_acr_reactor_lock_home",
        [[sym("fd"), sym("i64")]],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard")],
        [
            sym("let"),
            [[sym("hp"), sym("i64"), [sym("call"), "rt_acr_reactor_fdsh_ptr", sym("fd")]]],
            [
                sym("while"),
                [sym("=="), 1, 1],
                [
                    sym("let"),
                    [[sym("sp"), sym("i64"), [sym("call"), "rt_acr_reactor_shard_ptr", sym("fd")]]],
                    [sym("call-void"), "rt_spin_lock", sym("sp")],
                    [
                        sym("if"),
                        [
                            sym("and"),
                            [sym("=="), [sym("call"), "rt_acr_reactor_shard_ptr", sym("fd")], sym("sp")],
                            [
                                sym("or"),
                                [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sp")], 64], 0],
                                [sym("!="), [sym("call"), "rt_acr_reactor_claim_fallback", sym("hp")], 0]
                            ]
                        ],
                        [sym("ret"), sym("sp")]
                    ],
                    [sym("call-void"), "rt_spin_unlock", sym("sp")]
                ]
            ]
        ],
        [sym("ret"), 0]
    ], [
        sym("routine"),
        "rt_acr_reactor_claim_fallback",
        [[sym("hp"), sym("i64")]],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard")],
        [sym("if"), [sym("=="), sym("hp"), 0], [sym("ret"), 1]],
        [
            sym("let"),
            [[sym("cell"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("hp")], 0]]],
            [
                sym("if"),
                [sym("!="), sym("cell"), 0],
                [sym("ret"), [sym("if"), [sym("=="), [sym("and"), sym("cell"), 65535], 0], 1, 0]]
            ]
        ],
        [
            sym("let-mv"),
            [[sym("_seen"), sym("i64")], [sym("ok"), sym("b1")]],
            [sym("cas"), sym("i64"), [sym("i64->ptr"), sym("hp")], 0, 0, 16777216],
            [sym("ret"), [sym("if"), sym("ok"), 1, 0]]
        ]
    ], [sym("routine"), "rt_acr_reactor_rehome", [
        [sym("sp"), sym("i64")],
        [sym("fd"), sym("i64")],
        [sym("hp"), sym("i64")],
        [sym("cell"), sym("i64")],
        [sym("want"), sym("i64")],
        [sym("local_p"), sym("i64")]
    ], sym("->"), [sym("i64")], [sym("attrs"), sym("noguard")], [sym("let"), [
        [
            sym("base"),
            sym("i64"),
            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_wshards"]], 0]
        ]
    ], [
        sym("if"),
        [
            sym("or"),
            [sym("=="), sym("base"), 0],
            [
                sym(">"),
                sym("want"),
                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_nwshards"]], 0]
            ]
        ],
        [sym("ret"), 0]
    ], [
        sym("if"),
        [
            sym("and"),
            [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sp")], 64], 0],
            [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sp")], 40], 0]
        ],
        [sym("ret"), 0]
    ], [
        sym("if"),
        [
            sym("!="),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("call"), "rt_acr_reactor_fdwt_ptr", sym("fd")]], 0],
            0
        ],
        [sym("ret"), 0]
    ], [
        sym("if"),
        [sym("!="), [sym("call"), "rt_acr_uring_handoff_locked", sym("sp")], 0],
        [sym("ret"), 0]
    ], [
        sym("if"),
        [sym("!="), [sym("call"), "rt_acr_upb_pinned", sym("sp"), sym("fd")], 0],
        [sym("ret"), 0]
    ], [
        sym("let*"),
        [
            [sym("stp"), sym("i64"), [sym("call"), "rt_acr_reactor_fdst_ptr", sym("fd")]],
            [sym("wt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("stp")], 24]],
            [
                sym("st"),
                sym("i64"),
                [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("stp")], 0]]
            ],
            [
                sym("r"),
                sym("i64"),
                [
                    sym("if"),
                    [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sp")], 64], 0],
                    0,
                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sp")], 48]
                ]
            ],
            [
                sym("nsb"),
                sym("i64"),
                [
                    sym("if"),
                    [sym("=="), sym("want"), 0],
                    [sym("call"), "rt_acr_reactor_default_shard", sym("fd")],
                    [sym("+"), sym("base"), [sym("shl"), [sym("-"), sym("want"), 1], 7]]
                ]
            ]
        ],
        [
            sym("if"),
            [sym("and"), [sym("!="), sym("wt"), 0], [sym("!="), sym("want"), 0]],
            [
                sym("progn"),
                [
                    sym("if"),
                    [sym("=="), [sym("and"), sym("cell"), 16711680], 0],
                    [
                        sym("progn"),
                        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("hp")], 0, [sym("+"), sym("cell"), 65536]],
                        [sym("ret"), 0]
                    ]
                ],
                [
                    sym("if"),
                    [
                        sym("and"),
                        [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sp")], 64], 0],
                        [
                            sym(">"),
                            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("nsb")], 32],
                            [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sp")], 32], 1]
                        ]
                    ],
                    [sym("ret"), 0]
                ]
            ]
        ],
        [
            sym("if"),
            [
                sym("and"),
                [sym("!="), sym("wt"), 0],
                [sym("!="), [sym("call"), "rt_acr_uring_forget_locked", sym("sp"), sym("fd")], 0]
            ],
            [sym("ret"), 3]
        ],
        [
            sym("if"),
            [
                sym("or"),
                [sym("!="), sym("wt"), 0],
                [sym("and"), [sym("!="), sym("r"), 0], [sym("=="), [sym("and"), sym("st"), 128], 0]]
            ],
            [
                sym("progn"),
                [
                    sym("store"),
                    sym("i32"),
                    [sym("i64->ptr"), sym("stp")],
                    0,
                    [
                        sym("trunc"),
                        sym("i32"),
                        [
                            sym("or"),
                            [sym("and"), sym("st"), -224],
                            [
                                sym("if"),
                                [
                                    sym("and"),
                                    [sym("!="), sym("r"), 0],
                                    [
                                        sym("!="),
                                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 296],
                                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 288]
                                    ]
                                ],
                                32,
                                0
                            ]
                        ]
                    ]
                ],
                [
                    sym("store-rel"),
                    sym("i32"),
                    [sym("i64->ptr"), sym("stp")],
                    4,
                    [
                        sym("trunc"),
                        sym("i32"),
                        [
                            sym("+"),
                            [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("stp")], 4]],
                            1
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("if"),
            [sym("!="), sym("wt"), 0],
            [
                sym("progn"),
                [
                    sym("store-rel"),
                    sym("i64"),
                    [sym("i64->ptr"), sym("hp")],
                    0,
                    [sym("if"), [sym("=="), sym("want"), 0], 16777216, sym("want")]
                ],
                [sym("ret"), 1]
            ]
        ],
        [
            sym("if"),
            [sym("=="), [sym("and"), sym("st"), 128], 0],
            [
                sym("let"),
                [
                    [
                        sym("nws"),
                        sym("i64"),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_nwshards"]], 0]
                    ]
                ],
                [
                    sym("if"),
                    [sym("or"), [sym("=="), sym("want"), 0], [sym("<="), sym("nws"), 1], [sym("!="), sym("local_p"), 0]],
                    [
                        sym("progn"),
                        [
                            sym("store-rel"),
                            sym("i64"),
                            [sym("i64->ptr"), sym("hp")],
                            0,
                            [sym("if"), [sym("=="), sym("want"), 0], 16777216, sym("want")]
                        ],
                        [sym("ret"), 1]
                    ]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sp")], 64], 0],
                    [sym("ret"), 0]
                ],
                [
                    sym("store-rel"),
                    sym("i64"),
                    [sym("i64->ptr"), sym("hp")],
                    0,
                    [
                        sym("+"),
                        [
                            sym("urem"),
                            [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_home_rr"]], 0, 1],
                            sym("nws")
                        ],
                        1
                    ]
                ],
                [sym("ret"), 2]
            ]
        ],
        [
            sym("if"),
            [sym("!="), sym("want"), 0],
            [
                sym("progn"),
                [
                    sym("if"),
                    [sym("<"), [sym("and"), sym("cell"), 16711680], 196608],
                    [
                        sym("progn"),
                        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("hp")], 0, [sym("+"), sym("cell"), 65536]],
                        [sym("ret"), 0]
                    ]
                ],
                [
                    sym("if"),
                    [
                        sym("and"),
                        [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sp")], 64], 0],
                        [
                            sym(">"),
                            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("nsb")], 32],
                            [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sp")], 32], 1]
                        ]
                    ],
                    [sym("ret"), 0]
                ]
            ]
        ],
        [
            sym("let"),
            [[sym("held"), sym("i64"), 0]],
            [
                sym("if"),
                [sym("=="), sym("want"), 0],
                [sym("progn"), [sym("call-void"), "rt_spin_lock", sym("nsb")], [sym("set!"), sym("held"), 1]],
                [
                    sym("let-mv"),
                    [[sym("_seen"), sym("i64")], [sym("ok"), sym("b1")]],
                    [sym("cas"), sym("i64"), [sym("i64->ptr"), sym("nsb")], 0, 0, 1],
                    [sym("if"), sym("ok"), [sym("set!"), sym("held"), 1]]
                ]
            ],
            [sym("if"), [sym("=="), sym("held"), 0], [sym("ret"), 0]],
            [
                sym("let*"),
                [
                    [sym("ev"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 16]]],
                    [sym("g1"), sym("i64"), [sym("and"), [sym("+"), [sym("shr"), sym("st"), 8], 1], 16777215]],
                    [sym("gen"), sym("i64"), [sym("if"), [sym("=="), sym("g1"), 0], 1, sym("g1")]],
                    [sym("epfd"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("nsb")], 8]]
                ],
                [
                    sym("call-void"),
                    "rt_acr_reactor_pack_ev",
                    sym("ev"),
                    2147491847,
                    [sym("or"), [sym("shl"), sym("gen"), 32], [sym("+"), sym("fd"), 1]]
                ],
                [
                    sym("let"),
                    [[sym("rc"), sym("i64"), [sym("call"), "rt_acr_sys_epoll_ctl", sym("epfd"), 1, sym("fd"), sym("ev")]]],
                    [
                        sym("if"),
                        [sym("=="), sym("rc"), -17],
                        [
                            sym("set!"),
                            sym("rc"),
                            [sym("call"), "rt_acr_sys_epoll_ctl", sym("epfd"), 3, sym("fd"), sym("ev")]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("<"), sym("rc"), 0],
                        [sym("progn"), [sym("call-void"), "rt_spin_unlock", sym("nsb")], [sym("ret"), 0]]
                    ]
                ],
                [
                    sym("call"),
                    "rt_acr_sys_epoll_ctl",
                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sp")], 8],
                    2,
                    sym("fd"),
                    0
                ],
                [
                    sym("store"),
                    sym("i32"),
                    [sym("i64->ptr"), sym("stp")],
                    0,
                    [sym("trunc"), sym("i32"), [sym("or"), [sym("shl"), sym("gen"), 8], [sym("and"), sym("st"), 255]]]
                ]
            ],
            [
                sym("store-rel"),
                sym("i64"),
                [sym("i64->ptr"), sym("hp")],
                0,
                [sym("if"), [sym("=="), sym("want"), 0], 16777216, sym("want")]
            ],
            [sym("call-void"), "rt_spin_unlock", sym("nsb")],
            [sym("ret"), 1]
        ]
    ]]]]

# Emit route locking for shard selection and re-homing.
# local
def xa_acr_reactor_core_route_routines():
    return [[sym("routine"), "rt_acr_reactor_lock_route", [[sym("fd"), sym("i64")], [sym("persist"), sym("i64")]], sym("->"), [sym("i64")], [sym("attrs"), sym("noguard")], [sym("let*"), [
        [
            sym("fdst"),
            sym("i64"),
            [
                sym("if"),
                [sym("u<"), sym("fd"), 1048576],
                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_fdst"]], 0],
                0
            ]
        ],
        [
            sym("hp"),
            sym("i64"),
            [
                sym("if"),
                [sym("!="), sym("fdst"), 0],
                [sym("+"), [sym("+"), sym("fdst"), 16], [sym("shl"), sym("fd"), 6]],
                0
            ]
        ],
        [
            sym("cw"),
            sym("i64"),
            [
                sym("if"),
                [sym("!="), sym("persist"), 0],
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 122896]], 0],
                0
            ]
        ],
        [sym("moves"), sym("i64"), 0]
    ], [
        sym("if"),
        [sym("and"), [sym("!="), sym("cw"), 0], [sym("!="), sym("hp"), 0]],
        [
            sym("let*"),
            [
                [sym("cell0"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("hp")], 0]],
                [
                    sym("want0"),
                    sym("i64"),
                    [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cw")], 72], 1]
                ],
                [
                    sym("shs0"),
                    sym("i64"),
                    [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_wshards"]], 0]
                ]
            ],
            [
                sym("if"),
                [sym("and"), [sym("=="), sym("cell0"), sym("want0")], [sym("!="), sym("shs0"), 0]],
                [
                    sym("let"),
                    [[sym("sp0"), sym("i64"), [sym("+"), sym("shs0"), [sym("shl"), [sym("-"), sym("want0"), 1], 7]]]],
                    [
                        sym("if"),
                        [sym("!="), [sym("xchg"), sym("i64"), [sym("i64->ptr"), sym("sp0")], 0, 1], 0],
                        [sym("call-void"), "rt_spin_lock", sym("sp0")]
                    ],
                    [
                        sym("if"),
                        [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("hp")], 0], sym("want0")],
                        [sym("ret"), sym("sp0")]
                    ],
                    [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("sp0")], 0, 0]
                ]
            ],
            [
                sym("if"),
                [sym("=="), sym("cell0"), 0],
                [
                    sym("let*"),
                    [
                        [
                            sym("nws"),
                            sym("i64"),
                            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_nwshards"]], 0]
                        ],
                        [
                            sym("want"),
                            sym("i64"),
                            [
                                sym("if"),
                                [sym("and"), [sym(">"), sym("nws"), 1], [sym("!="), sym("persist"), 2]],
                                [
                                    sym("+"),
                                    [
                                        sym("urem"),
                                        [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_home_rr"]], 0, 1],
                                        sym("nws")
                                    ],
                                    1
                                ],
                                sym("want0")
                            ]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("and"), [sym("!="), sym("shs0"), 0], [sym("<="), sym("want"), sym("nws")]],
                        [
                            sym("let"),
                            [[sym("sp"), sym("i64"), [sym("+"), sym("shs0"), [sym("shl"), [sym("-"), sym("want"), 1], 7]]]],
                            [
                                sym("if"),
                                [sym("!="), [sym("xchg"), sym("i64"), [sym("i64->ptr"), sym("sp")], 0, 1], 0],
                                [sym("call-void"), "rt_spin_lock", sym("sp")]
                            ],
                            [
                                sym("let-mv"),
                                [[sym("_seen"), sym("i64")], [sym("ok"), sym("b1")]],
                                [sym("cas"), sym("i64"), [sym("i64->ptr"), sym("hp")], 0, 0, sym("want")],
                                [sym("if"), sym("ok"), [sym("ret"), sym("sp")]]
                            ],
                            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("sp")], 0, 0]
                        ]
                    ]
                ]
            ]
        ]
    ], [
        sym("while"),
        [sym("=="), 1, 1],
        [
            sym("let*"),
            [
                [
                    sym("tag"),
                    sym("i64"),
                    [
                        sym("if"),
                        [sym("=="), sym("hp"), 0],
                        0,
                        [sym("and"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("hp")], 0], 65535]
                    ]
                ],
                [
                    sym("shs"),
                    sym("i64"),
                    [
                        sym("if"),
                        [sym("=="), sym("tag"), 0],
                        0,
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_wshards"]], 0]
                    ]
                ],
                [
                    sym("sp"),
                    sym("i64"),
                    [
                        sym("if"),
                        [sym("=="), sym("tag"), 0],
                        [sym("call"), "rt_acr_reactor_default_shard", sym("fd")],
                        [sym("+"), sym("shs"), [sym("shl"), [sym("-"), sym("tag"), 1], 7]]
                    ]
                ]
            ],
            [
                sym("if"),
                [sym("!="), [sym("xchg"), sym("i64"), [sym("i64->ptr"), sym("sp")], 0, 1], 0],
                [sym("call-void"), "rt_spin_lock", sym("sp")]
            ],
            [
                sym("if"),
                [
                    sym("and"),
                    [sym("=="), sym("tag"), 0],
                    [sym("=="), [sym("call"), "rt_acr_reactor_claim_fallback", sym("hp")], 0]
                ],
                [sym("progn"), [sym("call-void"), "rt_spin_unlock", sym("sp")], [sym("continue")]]
            ],
            [
                sym("let"),
                [
                    [
                        sym("cell"),
                        sym("i64"),
                        [
                            sym("if"),
                            [sym("=="), sym("hp"), 0],
                            0,
                            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("hp")], 0]
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [
                        sym("and"),
                        [sym("=="), [sym("and"), sym("cell"), 65535], sym("tag")],
                        [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sp")], 64], sym("tag")]
                    ],
                    [
                        sym("progn"),
                        [
                            sym("if"),
                            [sym("or"), [sym("=="), sym("hp"), 0], [sym(">="), sym("moves"), 2], [sym("=="), sym("persist"), 0]],
                            [sym("ret"), sym("sp")]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("cw"), 0],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("workers"),
                                        sym("i64"),
                                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_workers_ptr"]], 0]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [
                                        sym("and"),
                                        [sym("=="), sym("tag"), 1],
                                        [sym("!="), sym("workers"), 0],
                                        [
                                            sym("=="),
                                            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_nworkers"]], 0],
                                            1
                                        ],
                                        [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("workers")], 176], 0]
                                    ],
                                    [
                                        sym("let"),
                                        [
                                            [
                                                sym("rh"),
                                                sym("i64"),
                                                [sym("call"), "rt_acr_reactor_rehome", sym("sp"), sym("fd"), sym("hp"), sym("cell"), 0, 0]
                                            ]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("!="), sym("rh"), 0],
                                            [
                                                sym("progn"),
                                                [sym("call-void"), "rt_spin_unlock", sym("sp")],
                                                [
                                                    sym("if"),
                                                    [sym("=="), sym("rh"), 3],
                                                    [sym("call-void"), "rt_acr_uring_retire", sym("sp")],
                                                    [sym("set!"), sym("moves"), [sym("+"), sym("moves"), 1]]
                                                ],
                                                [sym("continue")]
                                            ]
                                        ]
                                    ]
                                ],
                                [sym("ret"), sym("sp")]
                            ]
                        ],
                        [
                            sym("let"),
                            [
                                [
                                    sym("want"),
                                    sym("i64"),
                                    [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cw")], 72], 1]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("=="), sym("want"), sym("tag")],
                                [
                                    sym("progn"),
                                    [
                                        sym("if"),
                                        [sym("!="), sym("cell"), sym("tag")],
                                        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("hp")], 0, sym("tag")]
                                    ],
                                    [sym("ret"), sym("sp")]
                                ]
                            ],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("rh"),
                                        sym("i64"),
                                        [
                                            sym("call"),
                                            "rt_acr_reactor_rehome",
                                            sym("sp"),
                                            sym("fd"),
                                            sym("hp"),
                                            sym("cell"),
                                            sym("want"),
                                            [sym("if"), [sym("=="), sym("persist"), 2], 1, 0]
                                        ]
                                    ]
                                ],
                                [sym("if"), [sym("=="), sym("rh"), 0], [sym("ret"), sym("sp")]],
                                [
                                    sym("if"),
                                    [sym("=="), sym("rh"), 3],
                                    [
                                        sym("progn"),
                                        [sym("call-void"), "rt_spin_unlock", sym("sp")],
                                        [sym("call-void"), "rt_acr_uring_retire", sym("sp")],
                                        [sym("continue")]
                                    ]
                                ],
                                [sym("set!"), sym("moves"), [sym("if"), [sym("=="), sym("rh"), 2], 2, [sym("+"), sym("moves"), 1]]]
                            ]
                        ]
                    ]
                ]
            ],
            [sym("call-void"), "rt_spin_unlock", sym("sp")]
        ]
    ]], [sym("ret"), 0]]]

# Emit epoll event packing and the indexed deadline min-heap.
# local
def xa_acr_reactor_core_heap_routines():
    return [
        [
            sym("routine"),
            "rt_acr_reactor_pack_ev",
            [[sym("ev_ptr"), sym("i64")], [sym("ev_mask"), sym("i64")], [sym("data_val"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("store"),
                sym("i32"),
                [sym("i64->ptr"), sym("ev_ptr")],
                0,
                [sym("trunc"), sym("i32"), sym("ev_mask")]
            ],
            [
                sym("if"),
                [sym("=="), [sym("arch-id")], 0],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ev_ptr")], 4, sym("data_val")],
                [
                    sym("progn"),
                    [sym("store"), sym("i32"), [sym("i64->ptr"), sym("ev_ptr")], 4, [sym("trunc"), sym("i32"), 0]],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ev_ptr")], 8, sym("data_val")]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_reactor_fdwt_ptr",
            [[sym("fd"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("if"), [sym("or"), [sym("<"), sym("fd"), 0], [sym(">="), sym("fd"), 1048576]], [sym("ret"), 0]],
            [
                sym("let"),
                [
                    [
                        sym("tbl"),
                        sym("i64"),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_fdst"]], 0]
                    ]
                ],
                [sym("if"), [sym("=="), sym("tbl"), 0], [sym("ret"), 0]],
                [sym("ret"), [sym("+"), [sym("+"), sym("tbl"), 8], [sym("shl"), sym("fd"), 6]]]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_reactor_heap_place",
            [[sym("hp"), sym("i64")], [sym("i"), sym("i64")], [sym("dl"), sym("i64")], [sym("w"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("e"), sym("i64"), [sym("+"), sym("hp"), [sym("shl"), sym("i"), 4]]]],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("e")], 0, sym("dl")],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("e")], 8, sym("w")],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 88, [sym("+"), sym("i"), 1]]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_reactor_heap_up",
            [[sym("hp"), sym("i64")], [sym("i0"), sym("i64")], [sym("dl"), sym("i64")], [sym("w"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("i"), sym("i64"), sym("i0")]],
                [
                    sym("while"),
                    [sym(">"), sym("i"), 0],
                    [
                        sym("let*"),
                        [
                            [sym("p"), sym("i64"), [sym("shr"), [sym("-"), sym("i"), 1], 1]],
                            [sym("pe"), sym("i64"), [sym("+"), sym("hp"), [sym("shl"), sym("p"), 4]]],
                            [sym("pdl"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pe")], 0]]
                        ],
                        [sym("if"), [sym("<="), sym("pdl"), sym("dl")], [sym("break")]],
                        [
                            sym("call-void"),
                            "rt_acr_reactor_heap_place",
                            sym("hp"),
                            sym("i"),
                            sym("pdl"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pe")], 8]
                        ],
                        [sym("set!"), sym("i"), sym("p")]
                    ]
                ],
                [sym("call-void"), "rt_acr_reactor_heap_place", sym("hp"), sym("i"), sym("dl"), sym("w")]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_reactor_heap_down",
            [
                [sym("hp"), sym("i64")],
                [sym("n"), sym("i64")],
                [sym("i0"), sym("i64")],
                [sym("dl"), sym("i64")],
                [sym("w"), sym("i64")]
            ],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("i"), sym("i64"), sym("i0")]],
                [
                    sym("while"),
                    [sym("=="), 1, 1],
                    [
                        sym("let"),
                        [[sym("c"), sym("i64"), [sym("+"), [sym("shl"), sym("i"), 1], 1]]],
                        [sym("if"), [sym(">="), sym("c"), sym("n")], [sym("break")]],
                        [
                            sym("let"),
                            [
                                [
                                    sym("cdl"),
                                    sym("i64"),
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("hp"), [sym("shl"), sym("c"), 4]]], 0]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("<"), [sym("+"), sym("c"), 1], sym("n")],
                                [
                                    sym("let"),
                                    [
                                        [
                                            sym("rdl"),
                                            sym("i64"),
                                            [
                                                sym("load"),
                                                sym("i64"),
                                                [sym("i64->ptr"), [sym("+"), sym("hp"), [sym("shl"), [sym("+"), sym("c"), 1], 4]]],
                                                0
                                            ]
                                        ]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("<"), sym("rdl"), sym("cdl")],
                                        [
                                            sym("progn"),
                                            [sym("set!"), sym("c"), [sym("+"), sym("c"), 1]],
                                            [sym("set!"), sym("cdl"), sym("rdl")]
                                        ]
                                    ]
                                ]
                            ],
                            [sym("if"), [sym("<="), sym("dl"), sym("cdl")], [sym("break")]],
                            [
                                sym("call-void"),
                                "rt_acr_reactor_heap_place",
                                sym("hp"),
                                sym("i"),
                                sym("cdl"),
                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("hp"), [sym("shl"), sym("c"), 4]]], 8]
                            ],
                            [sym("set!"), sym("i"), sym("c")]
                        ]
                    ]
                ],
                [sym("call-void"), "rt_acr_reactor_heap_place", sym("hp"), sym("i"), sym("dl"), sym("w")]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_reactor_heap_push",
            [[sym("sb"), sym("i64")], [sym("w"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 104]],
                    [sym("cap"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 112]],
                    [sym("hp"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 96]]
                ],
                [
                    sym("if"),
                    [sym(">="), sym("n"), sym("cap")],
                    [
                        sym("let"),
                        [[sym("ncap"), sym("i64"), [sym("if"), [sym("=="), sym("cap"), 0], 256, [sym("shl"), sym("cap"), 1]]]],
                        [sym("if"), [sym(">"), sym("ncap"), 268435456], [sym("ret"), -12]],
                        [
                            sym("let"),
                            [[sym("nb"), sym("i64"), [sym("sys"), sym("mmap"), 0, [sym("shl"), sym("ncap"), 4], 3, 34, -1, 0]]],
                            [
                                sym("if"),
                                [sym("or"), [sym("<="), sym("nb"), 0], [sym("u>"), sym("nb"), -4096]],
                                [sym("ret"), -12]
                            ],
                            [
                                sym("if"),
                                [sym(">"), sym("n"), 0],
                                [
                                    sym("memcpy"),
                                    [sym("i64->ptr"), sym("nb")],
                                    [sym("i64->ptr"), sym("hp")],
                                    [sym("shl"), sym("n"), 4]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("!="), sym("hp"), 0],
                                [sym("sys-void"), sym("munmap"), sym("hp"), [sym("shl"), sym("cap"), 4]]
                            ],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sb")], 96, sym("nb")],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sb")], 112, sym("ncap")],
                            [sym("set!"), sym("hp"), sym("nb")]
                        ]
                    ]
                ],
                [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("sb")], 104, [sym("+"), sym("n"), 1]],
                [
                    sym("call-void"),
                    "rt_acr_reactor_heap_up",
                    sym("hp"),
                    sym("n"),
                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 32],
                    sym("w")
                ],
                [sym("ret"), 0]
            ]
        ]
    ]

# Emit heap removal, waiter link/unlink and one-shot rearm or delete.
# local
def xa_acr_reactor_core_link_routines():
    return [
        [
            sym("routine"),
            "rt_acr_reactor_heap_remove",
            [[sym("sb"), sym("i64")], [sym("w"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("hi"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 88]],
                    [sym("cnt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 104]],
                    [sym("hp"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 96]]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 88, 0],
                [sym("if"), [sym("or"), [sym("<="), sym("hi"), 0], [sym(">"), sym("hi"), sym("cnt")]], [sym("ret")]],
                [
                    sym("if"),
                    [
                        sym("!="),
                        [
                            sym("load"),
                            sym("i64"),
                            [sym("i64->ptr"), [sym("+"), sym("hp"), [sym("shl"), [sym("-"), sym("hi"), 1], 4]]],
                            8
                        ],
                        sym("w")
                    ],
                    [sym("ret")]
                ],
                [
                    sym("let"),
                    [
                        [sym("i"), sym("i64"), [sym("-"), sym("hi"), 1]],
                        [sym("n"), sym("i64"), [sym("-"), sym("cnt"), 1]]
                    ],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sb")], 104, sym("n")],
                    [
                        sym("if"),
                        [sym("=="), sym("n"), 0],
                        [
                            sym("let"),
                            [
                                [
                                    sym("hint"),
                                    sym("i64"),
                                    [sym("if"), [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 64], 0], 32, 40]
                                ]
                            ],
                            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("sb"), sym("hint")]], 0, 0]
                        ]
                    ],
                    [sym("if"), [sym("=="), sym("i"), sym("n")], [sym("ret")]],
                    [
                        sym("let*"),
                        [
                            [sym("le"), sym("i64"), [sym("+"), sym("hp"), [sym("shl"), sym("n"), 4]]],
                            [sym("ldl"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("le")], 0]],
                            [sym("lw"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("le")], 8]]
                        ],
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym(">"), sym("i"), 0],
                                [
                                    sym("<"),
                                    sym("ldl"),
                                    [
                                        sym("load"),
                                        sym("i64"),
                                        [sym("i64->ptr"), [sym("+"), sym("hp"), [sym("shl"), [sym("shr"), [sym("-"), sym("i"), 1], 1], 4]]],
                                        0
                                    ]
                                ]
                            ],
                            [sym("call-void"), "rt_acr_reactor_heap_up", sym("hp"), sym("i"), sym("ldl"), sym("lw")],
                            [sym("call-void"), "rt_acr_reactor_heap_down", sym("hp"), sym("n"), sym("i"), sym("ldl"), sym("lw")]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_reactor_link_locked",
            [[sym("whd"), sym("i64")], [sym("w"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("old_hd"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("whd")], 0]]],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 0, sym("old_hd")],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 8, 0],
                [
                    sym("if"),
                    [sym("!="), sym("old_hd"), 0],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("old_hd")], 8, sym("w")]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("whd")], 0, sym("w")],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 120, 0],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 128, 0],
                [
                    sym("let*"),
                    [
                        [sym("wfd"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 16]],
                        [
                            sym("fdst"),
                            sym("i64"),
                            [
                                sym("if"),
                                [sym("u<"), sym("wfd"), 1048576],
                                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_fdst"]], 0],
                                0
                            ]
                        ],
                        [
                            sym("wp"),
                            sym("i64"),
                            [
                                sym("if"),
                                [sym("!="), sym("fdst"), 0],
                                [sym("+"), [sym("+"), sym("fdst"), 8], [sym("shl"), sym("wfd"), 6]],
                                0
                            ]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("!="), sym("wp"), 0],
                        [
                            sym("let"),
                            [[sym("fh"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wp")], 0]]],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 120, sym("fh")],
                            [
                                sym("if"),
                                [sym("!="), sym("fh"), 0],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("fh")], 128, sym("w")]
                            ],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("wp")], 0, sym("w")]
                        ]
                    ]
                ]
            ],
            [
                sym("let*"),
                [
                    [sym("sb"), sym("i64"), [sym("-"), sym("whd"), 24]],
                    [sym("owner"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 64]]
                ],
                [
                    sym("if"),
                    [sym("!="), sym("owner"), 0],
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
                            [
                                sym("and"),
                                [sym("!="), sym("cw"), 0],
                                [
                                    sym("=="),
                                    [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cw")], 72], 1],
                                    sym("owner")
                                ]
                            ],
                            [
                                sym("store-rel"),
                                sym("i64"),
                                [sym("i64->ptr"), sym("sb")],
                                32,
                                [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 32], 1]
                            ],
                            [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("sb")], 32, 1]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_reactor_unlink_locked",
            [[sym("whd"), sym("i64")], [sym("w"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 88], 0],
                [sym("call-void"), "rt_acr_reactor_heap_remove", [sym("-"), sym("whd"), 24], sym("w")]
            ],
            [
                sym("let*"),
                [
                    [sym("nxt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 0]],
                    [sym("prv"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 8]],
                    [sym("wfd"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 16]],
                    [
                        sym("fdst"),
                        sym("i64"),
                        [
                            sym("if"),
                            [sym("u<"), sym("wfd"), 1048576],
                            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_fdst"]], 0],
                            0
                        ]
                    ],
                    [
                        sym("wp"),
                        sym("i64"),
                        [
                            sym("if"),
                            [sym("!="), sym("fdst"), 0],
                            [sym("+"), [sym("+"), sym("fdst"), 8], [sym("shl"), sym("wfd"), 6]],
                            0
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [sym("!="), sym("prv"), 0],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("prv")], 0, sym("nxt")],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("whd")], 0, sym("nxt")]
                ],
                [
                    sym("if"),
                    [sym("!="), sym("nxt"), 0],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("nxt")], 8, sym("prv")]
                ],
                [
                    sym("if"),
                    [sym("!="), sym("wp"), 0],
                    [
                        sym("let"),
                        [
                            [sym("fn"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 120]],
                            [sym("fp"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 128]]
                        ],
                        [
                            sym("if"),
                            [sym("!="), sym("fp"), 0],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("fp")], 120, sym("fn")],
                            [
                                sym("if"),
                                [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wp")], 0], sym("w")],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("wp")], 0, sym("fn")]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("!="), sym("fn"), 0],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("fn")], 128, sym("fp")]
                        ]
                    ]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 0, 0],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 8, 0],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 120, 0],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 128, 0],
                [
                    sym("let"),
                    [[sym("sb"), sym("i64"), [sym("-"), sym("whd"), 24]]],
                    [
                        sym("if"),
                        [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 64], 0],
                        [
                            sym("let"),
                            [
                                [sym("ring"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 48]],
                                [
                                    sym("remaining"),
                                    sym("i64"),
                                    [sym("-"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 32], 1]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("!="), sym("ring"), 0],
                                [
                                    sym("progn"),
                                    [
                                        sym("if"),
                                        [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ring")], 280], sym("w")],
                                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ring")], 280, sym("nxt")]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 112], 6],
                                        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("ring")], 4200, 1]
                                    ]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("=="), sym("remaining"), 0],
                                [
                                    sym("progn"),
                                    [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("sb")], 80, 0],
                                    [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("sb")], 40, 0]
                                ]
                            ],
                            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("sb")], 32, sym("remaining")]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_reactor_fd_iter",
            [[sym("whd"), sym("i64")], [sym("fd"), sym("i64")]],
            sym("->"),
            [sym("i64"), sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("wp"), sym("i64"), [sym("call"), "rt_acr_reactor_fdwt_ptr", sym("fd")]]],
                [
                    sym("if"),
                    [sym("=="), sym("wp"), 0],
                    [sym("ret"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("whd")], 0], 0]
                ],
                [sym("ret"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wp")], 0], 120]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_reactor_rearm_or_del_locked",
            [[sym("whd"), sym("i64")], [sym("epfd"), sym("i64")], [sym("fd"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [sym("if"), [sym("<"), sym("fd"), 0], [sym("ret")]],
            [
                sym("let-mv"),
                [[sym("c0"), sym("i64")], [sym("noff"), sym("i64")]],
                [sym("call"), "rt_acr_reactor_fd_iter", sym("whd"), sym("fd")],
                [
                    sym("let"),
                    [[sym("cur"), sym("i64"), sym("c0")], [sym("mask"), sym("i64"), 0], [sym("rep"), sym("i64"), 0]],
                    [
                        sym("while"),
                        [sym("!="), sym("cur"), 0],
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 16], sym("fd")],
                                [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 112], 0]
                            ],
                            [
                                sym("progn"),
                                [
                                    sym("set!"),
                                    sym("mask"),
                                    [sym("or"), sym("mask"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 24]]
                                ],
                                [sym("if"), [sym("=="), sym("rep"), 0], [sym("set!"), sym("rep"), sym("cur")]]
                            ]
                        ],
                        [
                            sym("set!"),
                            sym("cur"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cur"), sym("noff")]], 0]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("=="), sym("rep"), 0],
                        [sym("call"), "rt_acr_sys_epoll_ctl", sym("epfd"), 2, sym("fd"), 0],
                        [
                            sym("let"),
                            [[sym("ev_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 16]]]],
                            [
                                sym("call-void"),
                                "rt_acr_reactor_pack_ev",
                                sym("ev_i"),
                                [sym("or"), sym("mask"), 1073741824],
                                [
                                    sym("or"),
                                    [sym("shl"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rep")], 136], 32],
                                    [sym("+"), sym("fd"), 1]
                                ]
                            ],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("rc"),
                                        sym("i64"),
                                        [sym("call"), "rt_acr_sys_epoll_ctl", sym("epfd"), 3, sym("fd"), sym("ev_i")]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("=="), sym("rc"), -2],
                                    [sym("call"), "rt_acr_sys_epoll_ctl", sym("epfd"), 1, sym("fd"), sym("ev_i")]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Emit fd state/epoch pointers, edge-trigger checks, wake lists and the timed epoll wait.
# local
def xa_acr_reactor_core_fdst_routines():
    return [
        [
            sym("routine"),
            "rt_acr_reactor_fdst_ptr",
            [[sym("fd"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("if"), [sym("or"), [sym("<"), sym("fd"), 0], [sym(">="), sym("fd"), 1048576]], [sym("ret"), 0]],
            [
                sym("let"),
                [
                    [
                        sym("tbl"),
                        sym("i64"),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_fdst"]], 0]
                    ]
                ],
                [sym("if"), [sym("=="), sym("tbl"), 0], [sym("ret"), 0]],
                [sym("ret"), [sym("+"), sym("tbl"), [sym("shl"), sym("fd"), 6]]]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_reactor_fdep_ptr",
            [[sym("fd"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("if"), [sym("or"), [sym("<"), sym("fd"), 0], [sym(">="), sym("fd"), 1048576]], [sym("ret"), 0]],
            [
                sym("let"),
                [
                    [
                        sym("tbl"),
                        sym("i64"),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_fdst"]], 0]
                    ]
                ],
                [sym("if"), [sym("=="), sym("tbl"), 0], [sym("ret"), 0]],
                [sym("ret"), [sym("+"), [sym("+"), sym("tbl"), 4], [sym("shl"), sym("fd"), 6]]]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_reactor_fd_et_locked",
            [[sym("fd"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("sp"), sym("i64"), [sym("call"), "rt_acr_reactor_fdst_ptr", sym("fd")]]],
                [sym("if"), [sym("=="), sym("sp"), 0], [sym("ret"), 0]],
                [
                    sym("ret"),
                    [
                        sym("if"),
                        [
                            sym("!="),
                            [
                                sym("and"),
                                [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("sp")], 0]],
                                128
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
            "rt_acr_reactor_wake_list",
            [[sym("wake_head"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("cur"), sym("i64"), sym("wake_head")]],
                [
                    sym("while"),
                    [sym("!="), sym("cur"), 0],
                    [
                        sym("let"),
                        [
                            [sym("nxt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0]],
                            [sym("act"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 40]]
                        ],
                        [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("act")], 208, 1],
                        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("cur")], 56, 1],
                        [sym("call-void"), "rt_acr_wake_from_io", sym("act")],
                        [sym("call-void"), "rt_acr_desc_release", sym("act")],
                        [sym("set!"), sym("cur"), sym("nxt")]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_reactor_timeout_ns",
            [[sym("dl"), sym("i64")], [sym("now"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("if"), [sym("=="), sym("dl"), 0], [sym("ret"), -1]],
            [
                sym("if"),
                [sym("or"), [sym("<"), sym("now"), 0], [sym("<="), sym("dl"), sym("now")]],
                [sym("ret"), 0]
            ],
            [
                sym("let"),
                [[sym("d"), sym("i64"), [sym("-"), sym("dl"), sym("now")]]],
                [sym("ret"), [sym("if"), [sym(">="), sym("d"), 1000000000], 1000000000, sym("d")]]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_reactor_epoll_wait",
            [
                [sym("epfd"), sym("i64")],
                [sym("buf"), sym("i64")],
                [sym("ns"), sym("i64")],
                [sym("ts"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [
                    sym("android"),
                    [
                        sym("if"),
                        [sym("<="), sym("ns"), 0],
                        [sym("tailcall"), "rt_acr_sys_epoll_pwait", sym("epfd"), sym("buf"), 64, sym("ns"), 0, 8]
                    ],
                    [
                        sym("tailcall"),
                        "rt_acr_sys_epoll_pwait",
                        sym("epfd"),
                        sym("buf"),
                        64,
                        [sym("sdiv"), [sym("+"), sym("ns"), 999999], 1000000],
                        0,
                        8
                    ]
                ],
                [
                    sym("portable"),
                    [
                        sym("if"),
                        [sym("<="), sym("ns"), 0],
                        [sym("tailcall"), "rt_acr_sys_epoll_pwait", sym("epfd"), sym("buf"), 64, sym("ns"), 0, 8]
                    ],
                    [
                        sym("if"),
                        [sym(">="), sym("ns"), 10000000],
                        [
                            sym("tailcall"),
                            "rt_acr_sys_epoll_pwait",
                            sym("epfd"),
                            sym("buf"),
                            64,
                            [sym("sdiv"), [sym("+"), sym("ns"), 999999], 1000000],
                            0,
                            8
                        ]
                    ],
                    [
                        sym("let"),
                        [[sym("disabled"), sym("i64"), [sym("sym-addr"), "acr_reactor_no_pwait2"]]],
                        [
                            sym("if"),
                            [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("disabled")], 0], 0],
                            [
                                sym("let"),
                                [[sym("sec"), sym("i64"), [sym("if"), [sym(">="), sym("ns"), 1000000000], 1, 0]]],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ts")], 0, sym("sec")],
                                [
                                    sym("store"),
                                    sym("i64"),
                                    [sym("i64->ptr"), sym("ts")],
                                    8,
                                    [sym("-"), sym("ns"), [sym("*"), sym("sec"), 1000000000]]
                                ],
                                [
                                    sym("let"),
                                    [
                                        [
                                            sym("rc"),
                                            sym("i64"),
                                            [sym("call"), "rt_acr_sys_epoll_pwait2", sym("epfd"), sym("buf"), 64, sym("ts"), 0, 8]
                                        ]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("and"), [sym("!="), sym("rc"), -38], [sym("!="), sym("rc"), -1], [sym("!="), sym("rc"), -13]],
                                        [sym("ret"), sym("rc")]
                                    ],
                                    [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("disabled")], 0, 1]
                                ]
                            ]
                        ]
                    ],
                    [
                        sym("tailcall"),
                        "rt_acr_sys_epoll_pwait",
                        sym("epfd"),
                        sym("buf"),
                        64,
                        [sym("sdiv"), [sym("+"), sym("ns"), 999999], 1000000],
                        0,
                        8
                    ]
                ]
            ]
        ]
    ]

# Emit bounded hit-adaptive active-worker epoll micro-recheck before OS sleep.
# local
def xa_acr_reactor_core_repoll_routines():
    return [
        [
            sym("routine"),
            "rt_acr_reactor_epoll_repoll",
            [
                [sym("w"), sym("i64")],
                [sym("epfd"), sym("i64")],
                [sym("ev_buf"), sym("i64")],
                [sym("self_act"), sym("i64")]
            ],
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
                        [sym("set!"), sym("bud"), 1]
                    ]
                ],
                [
                    sym("let"),
                    [[sym("r"), sym("i64"), 0]],
                    [
                        sym("while"),
                        [sym("<"), sym("r"), sym("bud")],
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
                                        [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("self_act")], 216], 0],
                                        [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("self_act")], 192], 2]
                                    ],
                                    [sym("ret"), 0]
                                ],
                                [sym("spin-hint")],
                                [sym("spin-hint")],
                                [sym("spin-hint")],
                                [sym("spin-hint")],
                                [sym("set!"), sym("s"), [sym("+"), sym("s"), 4]]
                            ]
                        ],
                        [
                            sym("let"),
                            [
                                [
                                    sym("n"),
                                    sym("i64"),
                                    [sym("call"), "rt_acr_sys_epoll_pwait", sym("epfd"), sym("ev_buf"), 64, 0, 0, 8]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym(">"), sym("n"), 0],
                                [
                                    sym("progn"),
                                    [
                                        sym("store"),
                                        sym("i64"),
                                        [sym("i64->ptr"), [sym("+"), sym("stc"), 128088]],
                                        0,
                                        [sym("if"), [sym("<"), sym("bud"), 3], [sym("+"), sym("bud"), 1], 3]
                                    ],
                                    [sym("ret"), sym("n")]
                                ]
                            ],
                            [sym("if"), [sym("<"), sym("n"), 0], [sym("ret"), sym("n")]]
                        ],
                        [sym("set!"), sym("r"), [sym("+"), sym("r"), 1]]
                    ]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc"), 128088]], 0, 0],
                [sym("ret"), 0]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_reactor_arm_rel_idle",
            [
                [sym("w"), sym("i64")],
                [sym("sh"), sym("i64")],
                [sym("stc"), sym("i64")],
                [sym("is_own"), sym("i64")],
                [sym("take_first"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("now2"), sym("i64"), [sym("call"), "rt_acr_now_ns"]]],
                [
                    sym("if"),
                    [
                        sym("and"),
                        [sym("!="), sym("is_own"), 0],
                        [sym(">"), sym("now2"), 0],
                        [
                            sym(">"),
                            sym("now2"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc"), 126464]], 0]
                        ]
                    ],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc"), 126464]], 0, sym("now2")]
                ],
                [sym("call-void"), "rt_spin_lock", sym("sh")],
                [
                    sym("let-mv"),
                    [[sym("_nx"), sym("i64")], [sym("wake"), sym("i64")]],
                    [
                        sym("call"),
                        "rt_acr_reactor_expire_locked",
                        sym("sh"),
                        [sym("if"), [sym("<"), sym("now2"), 0], 9223372036854775807, sym("now2")],
                        0
                    ],
                    [sym("call-void"), "rt_spin_unlock", sym("sh")],
                    [
                        sym("if"),
                        [sym("!="), sym("is_own"), 0],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc"), 127512]], 0, 0]
                    ],
                    [
                        sym("if"),
                        [sym("!="), sym("wake"), 0],
                        [sym("ret"), [sym("call"), "rt_acr_wake_batch_on_worker", sym("w"), sym("wake"), sym("take_first")]]
                    ],
                    [sym("ret"), 0]
                ]
            ]
        ]
    ]

# Emit shard polling and the stalled-peer probe.
# local
def xa_acr_reactor_core_poll_routines():
    return [[sym("routine"), "rt_acr_reactor_poll_shard_ex", [
        [sym("w"), sym("i64")],
        [sym("sid"), sym("i64")],
        [sym("blocking"), sym("i64")],
        [sym("timer_dl"), sym("i64")],
        [sym("take_first"), sym("i64")],
        [sym("out_act"), sym("i64")]
    ], sym("->"), None, [sym("attrs"), sym("noguard")], [sym("let"), [
        [
            sym("shs"),
            sym("i64"),
            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_wshards"]], 0]
        ]
    ], [sym("if"), [sym("=="), sym("shs"), 0], [sym("ret")]], [sym("let"), [
        [
            sym("nsh"),
            sym("i64"),
            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_nwshards"]], 0]
        ]
    ], [
        sym("if"),
        [sym("or"), [sym("<"), sym("sid"), 0], [sym(">="), sym("sid"), sym("nsh")]],
        [sym("ret")]
    ], [sym("let"), [[sym("sh"), sym("i64"), [sym("+"), sym("shs"), [sym("shl"), sym("sid"), 7]]]], [
        sym("if"),
        [
            sym("and"),
            [sym("<="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("sh")], 32], 0],
            [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("sh")], 48], 0]
        ],
        [sym("ret")]
    ], [
        sym("let"),
        [[sym("held"), sym("i64"), 0]],
        [
            sym("while"),
            [sym("=="), sym("held"), 0],
            [
                sym("let-mv"),
                [[sym("_old"), sym("i64")], [sym("ok"), sym("b1")]],
                [sym("cas"), sym("i64"), [sym("i64->ptr"), sym("sh")], 88, 0, 1],
                [
                    sym("if"),
                    sym("ok"),
                    [sym("set!"), sym("held"), 1],
                    [sym("if"), [sym("=="), sym("blocking"), 0], [sym("ret")], [sym("spin-hint")]]
                ]
            ]
        ]
    ], [
        sym("let*"),
        [
            [sym("first_act"), sym("i64"), 0],
            [sym("ndl"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("sh")], 40]],
            [
                sym("is_own"),
                sym("i64"),
                [
                    sym("if"),
                    [sym("=="), sym("sid"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 72]],
                    1,
                    0
                ]
            ],
            [sym("stc"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 48]],
            [
                sym("def_rel"),
                sym("i64"),
                [
                    sym("if"),
                    [sym("!="), [sym("and"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("sh")], 80], 2], 0],
                    1,
                    0
                ]
            ],
            [
                sym("need_clk"),
                sym("i64"),
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("!="), sym("ndl"), 0],
                        [
                            sym("and"),
                            [sym("!="), sym("blocking"), 0],
                            [sym("or"), [sym(">"), sym("timer_dl"), 0], [sym("!="), sym("def_rel"), 0]]
                        ],
                        [sym("and"), [sym("!="), sym("def_rel"), 0], [sym("=="), sym("is_own"), 0]]
                    ],
                    1,
                    0
                ]
            ],
            [sym("now"), sym("i64"), 0],
            [sym("arm_now"), sym("i64"), 0],
            [sym("ns"), sym("i64"), 0],
            [sym("do_wait"), sym("i64"), 1]
        ],
        [
            sym("if"),
            [
                sym("and"),
                [sym("=="), sym("need_clk"), 0],
                [sym("!="), sym("def_rel"), 0],
                [sym("!="), sym("is_own"), 0]
            ],
            [
                sym("let"),
                [
                    [
                        sym("pc_d"),
                        sym("i64"),
                        [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc"), 128104]], 0], 1]
                    ]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc"), 128104]], 0, sym("pc_d")],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("=="), [sym("and"), sym("pc_d"), 3], 0],
                        [sym("<="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc"), 127512]], 0], 1]
                    ],
                    [sym("set!"), sym("need_clk"), 1]
                ]
            ]
        ],
        [
            sym("if"),
            [sym("!="), sym("need_clk"), 0],
            [sym("set!"), sym("now"), [sym("call"), "rt_acr_now_ns"]]
        ],
        [
            sym("if"),
            [sym("!="), sym("is_own"), 0],
            [
                sym("progn"),
                [
                    sym("if"),
                    [
                        sym("and"),
                        [sym(">"), sym("now"), 0],
                        [
                            sym(">"),
                            sym("now"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc"), 126464]], 0]
                        ]
                    ],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc"), 126464]], 0, sym("now")]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("def_rel"), 0],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc"), 127512]], 0, 0],
                    [
                        sym("if"),
                        [sym("!="), sym("need_clk"), 0],
                        [
                            sym("let"),
                            [
                                [
                                    sym("t0"),
                                    sym("i64"),
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc"), 127512]], 0]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("<="), sym("t0"), 1],
                                [
                                    sym("if"),
                                    [sym(">"), sym("now"), 0],
                                    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc"), 127512]], 0, sym("now")]
                                ],
                                [
                                    sym("if"),
                                    [
                                        sym("or"),
                                        [sym("<"), sym("now"), sym("t0")],
                                        [sym(">="), [sym("-"), sym("now"), sym("t0")], 12000000]
                                    ],
                                    [sym("set!"), sym("arm_now"), 1]
                                ]
                            ]
                        ]
                    ]
                ]
            ],
            [
                sym("if"),
                [sym("and"), [sym("!="), sym("def_rel"), 0], [sym("=="), sym("blocking"), 0]],
                [sym("set!"), sym("arm_now"), 1]
            ]
        ],
        [
            sym("while"),
            [
                sym("or"),
                [sym("!="), sym("arm_now"), 0],
                [
                    sym("and"),
                    [sym("!="), sym("ndl"), 0],
                    [sym("or"), [sym("<"), sym("now"), 0], [sym(">="), sym("now"), sym("ndl")]]
                ]
            ],
            [sym("set!"), sym("arm_now"), 0],
            [sym("call-void"), "rt_spin_lock", sym("sh")],
            [
                sym("let-mv"),
                [[sym("next"), sym("i64")], [sym("wake"), sym("i64")]],
                [
                    sym("call"),
                    "rt_acr_reactor_expire_locked",
                    sym("sh"),
                    [sym("if"), [sym("<"), sym("now"), 0], 9223372036854775807, sym("now")],
                    0
                ],
                [sym("call-void"), "rt_spin_unlock", sym("sh")],
                [sym("set!"), sym("ndl"), sym("next")],
                [sym("set!"), sym("def_rel"), 0],
                [
                    sym("if"),
                    [sym("!="), sym("is_own"), 0],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc"), 127512]], 0, 0]
                ],
                [
                    sym("if"),
                    [sym("!="), sym("wake"), 0],
                    [
                        sym("let"),
                        [
                            [
                                sym("first"),
                                sym("i64"),
                                [
                                    sym("call"),
                                    "rt_acr_wake_batch_on_worker",
                                    sym("w"),
                                    sym("wake"),
                                    [sym("if"), [sym("=="), sym("first_act"), 0], sym("take_first"), 0]
                                ]
                            ]
                        ],
                        [sym("if"), [sym("!="), sym("first"), 0], [sym("set!"), sym("first_act"), sym("first")]]
                    ]
                ]
            ]
        ],
        [
            sym("if"),
            [
                sym("and"),
                [sym("=="), sym("first_act"), 0],
                [sym("!="), sym("do_wait"), 0],
                [sym("!="), sym("blocking"), 0]
            ],
            [
                sym("let*"),
                [
                    [
                        sym("cap_rel"),
                        sym("i64"),
                        [
                            sym("if"),
                            [sym("and"), [sym("!="), sym("def_rel"), 0], [sym(">"), sym("now"), 0]],
                            [sym("+"), sym("now"), 2000000],
                            0
                        ]
                    ],
                    [
                        sym("eff_ndl"),
                        sym("i64"),
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym("!="), sym("cap_rel"), 0],
                                [sym("or"), [sym("=="), sym("ndl"), 0], [sym("<"), sym("cap_rel"), sym("ndl")]]
                            ],
                            sym("cap_rel"),
                            sym("ndl")
                        ]
                    ],
                    [
                        sym("early"),
                        sym("i64"),
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym(">"), sym("timer_dl"), 0],
                                [sym("or"), [sym("=="), sym("eff_ndl"), 0], [sym("<"), sym("timer_dl"), sym("eff_ndl")]]
                            ],
                            sym("timer_dl"),
                            sym("eff_ndl")
                        ]
                    ]
                ],
                [sym("set!"), sym("ns"), [sym("call"), "rt_acr_reactor_timeout_ns", sym("early"), sym("now")]],
                [
                    sym("xchg"),
                    sym("i64"),
                    [sym("i64->ptr"), sym("sh")],
                    72,
                    [
                        sym("if"),
                        [sym("<"), sym("ns"), 0],
                        0,
                        [sym("+"), sym("now"), [sym("*"), [sym("sdiv"), [sym("+"), sym("ns"), 999999], 1000000], 1000000]]
                    ]
                ],
                [
                    sym("let"),
                    [[sym("ndl2"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("sh")], 40]]],
                    [
                        sym("if"),
                        [
                            sym("and"),
                            [sym("!="), sym("ndl2"), 0],
                            [sym("or"), [sym("=="), sym("early"), 0], [sym("<"), sym("ndl2"), sym("early")]]
                        ],
                        [
                            sym("progn"),
                            [sym("if"), [sym("=="), sym("now"), 0], [sym("set!"), sym("now"), [sym("call"), "rt_acr_now_ns"]]],
                            [sym("set!"), sym("ns"), [sym("call"), "rt_acr_reactor_timeout_ns", sym("ndl2"), sym("now")]],
                            [
                                sym("xchg"),
                                sym("i64"),
                                [sym("i64->ptr"), sym("sh")],
                                72,
                                [sym("+"), sym("now"), [sym("*"), [sym("sdiv"), [sym("+"), sym("ns"), 999999], 1000000], 1000000]]
                            ]
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("w")], 176], 2],
                    [sym("set!"), sym("do_wait"), 0]
                ]
            ]
        ],
        [
            sym("let"),
            [[sym("ring"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sh")], 48]]],
            [
                sym("if"),
                [
                    sym("and"),
                    [sym("!="), sym("ring"), 0],
                    [sym("=="), sym("first_act"), 0],
                    [sym("!="), sym("do_wait"), 0]
                ],
                [
                    sym("let*"),
                    [
                        [
                            sym("own"),
                            sym("i64"),
                            [
                                sym("if"),
                                [sym("=="), sym("sid"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 72]],
                                1,
                                0
                            ]
                        ],
                        [
                            sym("wake"),
                            sym("i64"),
                            [sym("call"), "rt_acr_uring_inline_poll", sym("sh"), sym("ring"), sym("ns"), sym("own")]
                        ]
                    ],
                    [
                        sym("if"),
                        [
                            sym("and"),
                            [sym("=="), sym("wake"), 0],
                            [sym("=="), sym("blocking"), 0],
                            [sym("!="), sym("take_first"), 0],
                            [sym("!="), sym("own"), 0],
                            [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("sh")], 48], sym("ring")],
                            [sym("or"), [sym("=="), sym("ndl"), 0], [sym(">"), [sym("-"), sym("ndl"), sym("now")], 1000000]],
                            [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("ring")], 232], 0],
                            [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("ring")], 216], 0],
                            [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ring")], 176], 1],
                            [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("ring")], 392], 0]
                        ],
                        [
                            sym("let"),
                            [
                                [
                                    sym("sa"),
                                    sym("i64"),
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 122888]], 0]
                                ]
                            ],
                            [
                                sym("if"),
                                [
                                    sym("and"),
                                    [sym("!="), sym("sa"), 0],
                                    [sym("!="), [sym("call"), "rt_acr_uring_repoll", sym("w"), sym("ring"), sym("sa")], 0]
                                ],
                                [
                                    sym("set!"),
                                    sym("wake"),
                                    [sym("call"), "rt_acr_uring_inline_poll", sym("sh"), sym("ring"), 0, sym("own")]
                                ]
                            ]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("!="), sym("wake"), 0],
                        [
                            sym("progn"),
                            [
                                sym("if"),
                                [
                                    sym("and"),
                                    [sym("!="), sym("blocking"), 0],
                                    [sym("!="), sym("own"), 0],
                                    [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc"), 128088]], 0], 0]
                                ],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc"), 128088]], 0, 2]
                            ],
                            [
                                sym("set!"),
                                sym("first_act"),
                                [sym("call"), "rt_acr_wake_batch_on_worker", sym("w"), sym("wake"), sym("take_first")]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("and"), [sym("!="), sym("blocking"), 0], [sym("!="), sym("def_rel"), 0]],
                            [
                                sym("set!"),
                                sym("first_act"),
                                [
                                    sym("call"),
                                    "rt_acr_reactor_arm_rel_idle",
                                    sym("w"),
                                    sym("sh"),
                                    sym("stc"),
                                    sym("is_own"),
                                    sym("take_first")
                                ]
                            ]
                        ]
                    ],
                    [sym("set!"), sym("do_wait"), 0]
                ]
            ]
        ],
        [
            sym("if"),
            [sym("and"), [sym("=="), sym("first_act"), 0], [sym("!="), sym("do_wait"), 0]],
            [
                sym("let*"),
                [
                    [sym("epfd_w"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sh")], 8]],
                    [sym("ev_buf"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 1024]]],
                    [sym("ts"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 16]]],
                    [
                        sym("n"),
                        sym("i64"),
                        [
                            sym("if"),
                            [sym("=="), sym("blocking"), 0],
                            [sym("call"), "rt_acr_sys_epoll_pwait", sym("epfd_w"), sym("ev_buf"), 64, 0, 0, 8],
                            [sym("call"), "rt_acr_reactor_epoll_wait", sym("epfd_w"), sym("ev_buf"), sym("ns"), sym("ts")]
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [
                        sym("and"),
                        [sym("=="), sym("n"), 0],
                        [sym("=="), sym("blocking"), 0],
                        [sym("!="), sym("take_first"), 0],
                        [sym("!="), sym("is_own"), 0],
                        [sym("or"), [sym("=="), sym("ndl"), 0], [sym(">"), [sym("-"), sym("ndl"), sym("now")], 1000000]]
                    ],
                    [
                        sym("let"),
                        [
                            [
                                sym("sa"),
                                sym("i64"),
                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 122888]], 0]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("!="), sym("sa"), 0],
                            [
                                sym("set!"),
                                sym("n"),
                                [sym("call"), "rt_acr_reactor_epoll_repoll", sym("w"), sym("epfd_w"), sym("ev_buf"), sym("sa")]
                            ]
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [sym(">"), sym("n"), 0],
                    [
                        sym("progn"),
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym("!="), sym("blocking"), 0],
                                [sym("!="), sym("is_own"), 0],
                                [sym(">="), sym("n"), 2]
                            ],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc"), 128088]], 0, 1]
                        ],
                        [
                            sym("if"),
                            [sym("!="), [sym("xchg"), sym("i64"), [sym("i64->ptr"), sym("sh")], 0, 1], 0],
                            [sym("call-void"), "rt_spin_lock", sym("sh")]
                        ],
                        [
                            sym("let-mv"),
                            [[sym("wake"), sym("i64")], [sym("info"), sym("i64")]],
                            [sym("call"), "rt_acr_reactor_dispatch_locked", sym("sh"), sym("ev_buf"), sym("n"), 0],
                            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("sh")], 0, 0],
                            [
                                sym("if"),
                                [
                                    sym("and"),
                                    [sym("!="), [sym("and"), sym("info"), 1], 0],
                                    [sym("=="), sym("sid"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 72]]
                                ],
                                [sym("call-void"), "rt_acr_reactor_evfd_drain", sym("sh")]
                            ],
                            [
                                sym("if"),
                                [sym("!="), sym("wake"), 0],
                                [
                                    sym("set!"),
                                    sym("first_act"),
                                    [sym("call"), "rt_acr_wake_batch_on_worker", sym("w"), sym("wake"), sym("take_first")]
                                ]
                            ]
                        ]
                    ],
                    [
                        sym("if"),
                        [
                            sym("and"),
                            [sym("=="), sym("n"), 0],
                            [sym("!="), sym("blocking"), 0],
                            [sym("!="), sym("def_rel"), 0]
                        ],
                        [
                            sym("set!"),
                            sym("first_act"),
                            [
                                sym("call"),
                                "rt_acr_reactor_arm_rel_idle",
                                sym("w"),
                                sym("sh"),
                                sym("stc"),
                                sym("is_own"),
                                sym("take_first")
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("if"),
            [sym("!="), sym("blocking"), 0],
            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("sh")], 72, 0]
        ],
        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("sh")], 88, 0],
        [
            sym("if"),
            [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("sh")], 56], 0],
            [sym("call-void"), "rt_acr_upb_accept_release", sym("sh")]
        ],
        [
            sym("if"),
            [sym("!="), sym("out_act"), 0],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("out_act")], 0, sym("first_act")]
        ]
    ]]]]], [
        sym("routine"),
        "rt_acr_reactor_poll_shard",
        [
            [sym("w"), sym("i64")],
            [sym("blocking"), sym("i64")],
            [sym("timer_dl"), sym("i64")],
            [sym("take_first"), sym("i64")],
            [sym("out_act"), sym("i64")]
        ],
        sym("->"),
        None,
        [sym("attrs"), sym("noguard")],
        [
            sym("tailcall"),
            "rt_acr_reactor_poll_shard_ex",
            sym("w"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 72],
            sym("blocking"),
            sym("timer_dl"),
            sym("take_first"),
            sym("out_act")
        ]
    ]]

# Emit the stalled-peer progress detector used by steal-polling.
# local
def xa_acr_reactor_core_stalled_routines():
    return [
        [
            sym("routine"),
            "rt_acr_reactor_peer_stalled",
            [[sym("w"), sym("i64")], [sym("sid"), sym("i64")], [sym("own"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [
                        sym("snap"),
                        sym("i64"),
                        [
                            sym("+"),
                            [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 48], 118784],
                            [sym("shl"), [sym("and"), sym("sid"), 255], 4]
                        ]
                    ],
                    [
                        sym("tk"),
                        sym("i64"),
                        [
                            sym("+"),
                            [sym("shl"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("own")], 144], 7],
                            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("own")], 120]
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [sym("!="), sym("tk"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("snap")], 0]],
                    [
                        sym("progn"),
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("snap")], 0, sym("tk")],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("snap")], 8, 0],
                        [sym("ret"), 0]
                    ]
                ],
                [
                    sym("let"),
                    [
                        [sym("now"), sym("i64"), [sym("call"), "rt_acr_now_ns"]],
                        [sym("t0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("snap")], 8]]
                    ],
                    [
                        sym("if"),
                        [sym("=="), sym("t0"), 0],
                        [
                            sym("progn"),
                            [
                                sym("store"),
                                sym("i64"),
                                [sym("i64->ptr"), sym("snap")],
                                8,
                                [sym("if"), [sym("<="), sym("now"), 0], 1, sym("now")]
                            ],
                            [sym("ret"), 0]
                        ]
                    ],
                    [
                        sym("ret"),
                        [
                            sym("if"),
                            [
                                sym("or"),
                                [sym("<"), sym("now"), sym("t0")],
                                [sym(">="), [sym("-"), sym("now"), sym("t0")], 200000]
                            ],
                            1,
                            0
                        ]
                    ]
                ]
            ]
        ]
    ]

# Emit peer-shard poll stealing and final-close fd deregistration.
# local
def xa_acr_reactor_core_steal_routines():
    return [[sym("routine"), "rt_acr_reactor_steal_poll_peers", [
        [sym("w"), sym("i64")],
        [sym("take_first"), sym("i64")],
        [sym("out_act"), sym("i64")],
        [sym("out_dl"), sym("i64")]
    ], sym("->"), None, [sym("attrs"), sym("noguard")], [
        sym("let"),
        [
            [
                sym("shs"),
                sym("i64"),
                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_wshards"]], 0]
            ],
            [
                sym("nsh"),
                sym("i64"),
                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_nwshards"]], 0]
            ],
            [
                sym("warr"),
                sym("i64"),
                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_workers_ptr"]], 0]
            ],
            [
                sym("nw"),
                sym("i64"),
                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_nworkers"]], 0]
            ]
        ],
        [
            sym("if"),
            [
                sym("or"),
                [sym("=="), sym("shs"), 0],
                [sym("<="), sym("nsh"), 1],
                [sym("=="), sym("warr"), 0],
                [sym("<="), sym("nw"), 1]
            ],
            [sym("ret")]
        ],
        [
            sym("let"),
            [
                [sym("wid"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 72]],
                [sym("lim"), sym("i64"), [sym("if"), [sym("<"), sym("nsh"), sym("nw")], sym("nsh"), sym("nw")]],
                [sym("now_p"), sym("i64"), 0],
                [sym("sid"), sym("i64"), 0]
            ],
            [
                sym("while"),
                [sym("<"), sym("sid"), sym("lim")],
                [
                    sym("if"),
                    [sym("!="), sym("sid"), sym("wid")],
                    [
                        sym("let"),
                        [
                            [sym("sh"), sym("i64"), [sym("+"), sym("shs"), [sym("shl"), sym("sid"), 7]]],
                            [sym("own"), sym("i64"), [sym("+"), sym("warr"), [sym("*"), sym("sid"), 192]]]
                        ],
                        [
                            sym("let"),
                            [
                                [sym("omode"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("own")], 176]],
                                [
                                    sym("fw"),
                                    sym("i64"),
                                    [sym("and"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("sh")], 80], 1]
                                ],
                                [sym("stalled"), sym("i64"), 0]
                            ],
                            [
                                sym("if"),
                                [sym("or"), [sym("=="), sym("omode"), 0], [sym("!="), sym("fw"), 0]],
                                [
                                    sym("progn"),
                                    [
                                        sym("if"),
                                        [
                                            sym("and"),
                                            [sym("!="), sym("omode"), 2],
                                            [sym("!="), [sym("call"), "rt_acr_reactor_peer_stalled", sym("w"), sym("sid"), sym("own")], 0]
                                        ],
                                        [
                                            sym("progn"),
                                            [sym("set!"), sym("stalled"), 1],
                                            [
                                                sym("if"),
                                                [sym(">"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("sh")], 32], 0],
                                                [
                                                    sym("progn"),
                                                    [
                                                        sym("call-void"),
                                                        "rt_acr_reactor_poll_shard_ex",
                                                        sym("w"),
                                                        sym("sid"),
                                                        0,
                                                        0,
                                                        sym("take_first"),
                                                        sym("out_act")
                                                    ],
                                                    [
                                                        sym("if"),
                                                        [
                                                            sym("and"),
                                                            [sym("!="), sym("out_act"), 0],
                                                            [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("out_act")], 0], 0]
                                                        ],
                                                        [sym("ret")]
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("!="), sym("out_dl"), 0],
                                        [
                                            sym("if"),
                                            [sym("or"), [sym("!="), sym("stalled"), 0], [sym("!="), sym("fw"), 0]],
                                            [
                                                sym("if"),
                                                [sym(">"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("sh")], 32], 0],
                                                [
                                                    sym("progn"),
                                                    [
                                                        sym("if"),
                                                        [sym("=="), sym("now_p"), 0],
                                                        [sym("set!"), sym("now_p"), [sym("call"), "rt_acr_now_ns"]]
                                                    ],
                                                    [
                                                        sym("if"),
                                                        [sym(">"), sym("now_p"), 0],
                                                        [
                                                            sym("let*"),
                                                            [[sym("sdl"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("sh")], 40]], [sym("cap_dl"), sym("i64"), [sym("+"), sym("now_p"), 2000000]], [sym("want"), sym("i64"), [sym("if"), [sym("and"), [sym(">"), sym("sdl"), sym("now_p")], [sym("<"), sym("sdl"), sym("cap_dl")]], sym("sdl"), sym("cap_dl")]], [sym("cur_d"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("out_dl")], 0]]],
                                                            [sym("if"), [sym("or"), [sym("=="), sym("cur_d"), 0], [sym("<"), sym("want"), sym("cur_d")]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("out_dl")], 0, sym("want")]]
                                                        ]
                                                    ]
                                                ]
                                            ],
                                            [
                                                sym("progn"),
                                                [
                                                    sym("if"),
                                                    [sym("=="), sym("now_p"), 0],
                                                    [sym("set!"), sym("now_p"), [sym("call"), "rt_acr_now_ns"]]
                                                ],
                                                [
                                                    sym("if"),
                                                    [sym(">"), sym("now_p"), 0],
                                                    [
                                                        sym("let"),
                                                        [
                                                            [sym("want"), sym("i64"), [sym("+"), sym("now_p"), 2000000]],
                                                            [sym("cur_d"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("out_dl")], 0]]
                                                        ],
                                                        [
                                                            sym("if"),
                                                            [sym("or"), [sym("=="), sym("cur_d"), 0], [sym("<"), sym("want"), sym("cur_d")]],
                                                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("out_dl")], 0, sym("want")]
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
                ],
                [sym("set!"), sym("sid"), [sym("+"), sym("sid"), 1]]
            ]
        ]
    ]], [
        sym("routine"),
        "rt_acr_reactor_lock_delete",
        [[sym("fd"), sym("i64")]],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard")],
        [
            sym("while"),
            [sym("=="), 1, 1],
            [
                sym("let"),
                [[sym("sb"), sym("i64"), [sym("call"), "rt_acr_reactor_lock_home", sym("fd")]]],
                [
                    sym("if"),
                    [sym("=="), [sym("call"), "rt_acr_uring_handoff_locked", sym("sb")], 0],
                    [sym("ret"), sym("sb")]
                ],
                [sym("call-void"), "rt_acr_uring_kick", sym("sb")],
                [sym("call-void"), "rt_spin_unlock", sym("sb")],
                [
                    sym("while"),
                    [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("sb")], 88], 0],
                    [sym("spin-hint")]
                ]
            ]
        ],
        [sym("ret"), 0]
    ], [
        sym("routine"),
        "rt_acr_reactor_del_fd",
        [[sym("fd"), sym("i64")], [sym("sync"), sym("i64")]],
        sym("->"),
        None,
        [sym("attrs"), sym("noguard")],
        [
            sym("if"),
            [
                sym("=="),
                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_inited"]], 0],
                0
            ],
            [sym("ret")]
        ],
        [
            sym("let*"),
            [
                [sym("sp"), sym("i64"), [sym("call"), "rt_acr_reactor_lock_delete", sym("fd")]],
                [sym("epfd"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("sp")], 8]]
            ],
            [
                sym("let"),
                [
                    [sym("whd"), sym("i64"), [sym("+"), sym("sp"), 24]],
                    [sym("wake_head"), sym("i64"), 0],
                    [sym("moved"), sym("i64"), 0],
                    [
                        sym("ring"),
                        sym("i64"),
                        [
                            sym("if"),
                            [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sp")], 64], 0],
                            0,
                            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sp")], 48]
                        ]
                    ],
                    [
                        sym("retire"),
                        sym("i64"),
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sp")], 64], 0],
                                [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sp")], 48], 0]
                            ],
                            [sym("call"), "rt_acr_uring_forget_locked", sym("sp"), sym("fd")],
                            0
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [
                        sym("and"),
                        [sym("=="), sym("retire"), 0],
                        [sym("!="), sym("ring"), 0],
                        [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("ring")], 392], 0],
                        [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ring")], 232], 0],
                        [sym("!="), [sym("call"), "rt_acr_uring_local_p", sym("sp")], 0]
                    ],
                    [
                        sym("if"),
                        [sym("=="), [sym("call"), "rt_acr_uring_submit_locked", sym("sp"), sym("ring")], 0],
                        [sym("set!"), sym("retire"), 1]
                    ]
                ],
                [sym("call"), "rt_acr_sys_epoll_ctl", sym("epfd"), 2, sym("fd"), 0],
                [
                    sym("let*"),
                    [
                        [sym("stp"), sym("i64"), [sym("call"), "rt_acr_reactor_fdst_ptr", sym("fd")]],
                        [
                            sym("st"),
                            sym("i64"),
                            [
                                sym("if"),
                                [sym("=="), sym("stp"), 0],
                                0,
                                [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("stp")], 0]]
                            ]
                        ]
                    ],
                    [sym("set!"), sym("moved"), [sym("and"), sym("st"), 32]],
                    [
                        sym("if"),
                        [sym("!="), sym("stp"), 0],
                        [
                            sym("store"),
                            sym("i32"),
                            [sym("i64->ptr"), sym("stp")],
                            0,
                            [sym("trunc"), sym("i32"), [sym("and"), sym("st"), -256]]
                        ]
                    ]
                ],
                [
                    sym("let-mv"),
                    [[sym("c0"), sym("i64")], [sym("noff"), sym("i64")]],
                    [sym("call"), "rt_acr_reactor_fd_iter", sym("whd"), sym("fd")],
                    [
                        sym("let"),
                        [[sym("cur"), sym("i64"), sym("c0")]],
                        [
                            sym("while"),
                            [sym("!="), sym("cur"), 0],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("nxt"),
                                        sym("i64"),
                                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cur"), sym("noff")]], 0]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 16], sym("fd")],
                                    [
                                        sym("progn"),
                                        [sym("call-void"), "rt_acr_reactor_unlink_locked", sym("whd"), sym("cur")],
                                        [
                                            sym("if"),
                                            [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 112], 1], 0],
                                            [sym("call-void"), "rt_acr_uring_cancel_locked", sym("sp"), sym("cur"), -9],
                                            [
                                                sym("progn"),
                                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cur")], 48, -9],
                                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0, sym("wake_head")],
                                                [sym("set!"), sym("wake_head"), sym("cur")]
                                            ]
                                        ]
                                    ]
                                ],
                                [sym("set!"), sym("cur"), sym("nxt")]
                            ]
                        ]
                    ]
                ],
                [
                    sym("let"),
                    [[sym("hp"), sym("i64"), [sym("call"), "rt_acr_reactor_fdsh_ptr", sym("fd")]]],
                    [
                        sym("if"),
                        [sym("!="), sym("hp"), 0],
                        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("hp")], 0, 0]
                    ]
                ],
                [sym("call-void"), "rt_spin_unlock", sym("sp")],
                [sym("if"), [sym("!="), sym("retire"), 0], [sym("call-void"), "rt_acr_uring_retire", sym("sp")]],
                [
                    sym("if"),
                    [sym("!="), sym("wake_head"), 0],
                    [sym("call-void"), "rt_acr_reactor_wake_list", sym("wake_head")]
                ],
                [
                    sym("if"),
                    [
                        sym("and"),
                        [sym("!="), sym("sync"), 0],
                        [sym("or"), [sym("!="), sym("ring"), 0], [sym("!="), sym("moved"), 0]]
                    ],
                    [sym("call-void"), "rt_acr_uring_close_sync", sym("sp"), sym("moved"), 1]
                ]
            ]
        ]
    ]]

# Emit waiter cancellation by predicate, close key and close key plus fd.
# local
def xa_acr_reactor_core_cancel_routines():
    return [[
        sym("routine"),
        "rt_acr_reactor_cancel_where",
        [[sym("off"), sym("i64")], [sym("key"), sym("i64")], [sym("res"), sym("i64")]],
        sym("->"),
        None,
        [sym("attrs"), sym("noguard")],
        [
            sym("if"),
            [
                sym("=="),
                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_inited"]], 0],
                0
            ],
            [sym("ret")]
        ],
        [
            sym("let"),
            [
                [
                    sym("ns"),
                    sym("i64"),
                    [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_nshards"]], 0]
                ],
                [
                    sym("base"),
                    sym("i64"),
                    [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_shard_base"]], 0]
                ],
                [sym("si"), sym("i64"), 0]
            ],
            [
                sym("if"),
                [sym("and"), [sym(">"), sym("ns"), 0], [sym("!="), sym("base"), 0]],
                [
                    sym("while"),
                    [sym("<"), sym("si"), sym("ns")],
                    [
                        sym("let*"),
                        [
                            [sym("sb"), sym("i64"), [sym("+"), sym("base"), [sym("shl"), sym("si"), 7]]],
                            [sym("rlk"), sym("i64"), sym("sb")],
                            [sym("epfd"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("sb")], 8]],
                            [sym("whd"), sym("i64"), [sym("+"), sym("sb"), 24]],
                            [sym("wake_head"), sym("i64"), 0]
                        ],
                        [sym("call-void"), "rt_spin_lock", sym("rlk")],
                        [
                            sym("let"),
                            [[sym("cur"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("whd")], 0]]],
                            [
                                sym("while"),
                                [sym("!="), sym("cur"), 0],
                                [
                                    sym("let"),
                                    [[sym("nxt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0]]],
                                    [
                                        sym("if"),
                                        [
                                            sym("or"),
                                            [
                                                sym("=="),
                                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cur"), sym("off")]], 0],
                                                sym("key")
                                            ],
                                            [
                                                sym("and"),
                                                [sym("=="), sym("off"), 64],
                                                [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 80], sym("key")]
                                            ]
                                        ],
                                        [
                                            sym("let"),
                                            [[sym("wfd"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 16]]],
                                            [sym("call-void"), "rt_acr_reactor_unlink_locked", sym("whd"), sym("cur")],
                                            [
                                                sym("if"),
                                                [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 112], 0],
                                                [sym("call-void"), "rt_acr_uring_cancel_locked", sym("sb"), sym("cur"), sym("res")],
                                                [
                                                    sym("progn"),
                                                    [
                                                        sym("if"),
                                                        [sym("=="), [sym("call"), "rt_acr_reactor_fd_et_locked", sym("wfd")], 0],
                                                        [sym("call-void"), "rt_acr_reactor_rearm_or_del_locked", sym("whd"), sym("epfd"), sym("wfd")]
                                                    ],
                                                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cur")], 48, sym("res")],
                                                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0, sym("wake_head")],
                                                    [sym("set!"), sym("wake_head"), sym("cur")]
                                                ]
                                            ]
                                        ]
                                    ],
                                    [sym("set!"), sym("cur"), sym("nxt")]
                                ]
                            ]
                        ],
                        [sym("call-void"), "rt_spin_unlock", sym("rlk")],
                        [
                            sym("if"),
                            [sym("!="), sym("wake_head"), 0],
                            [sym("call-void"), "rt_acr_reactor_wake_list", sym("wake_head")]
                        ]
                    ],
                    [sym("set!"), sym("si"), [sym("+"), sym("si"), 1]]
                ]
            ]
        ],
        [
            sym("let"),
            [
                [
                    sym("wshs"),
                    sym("i64"),
                    [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_wshards"]], 0]
                ],
                [
                    sym("nwsh"),
                    sym("i64"),
                    [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_nwshards"]], 0]
                ]
            ],
            [
                sym("if"),
                [sym("and"), [sym("!="), sym("wshs"), 0], [sym(">"), sym("nwsh"), 0]],
                [
                    sym("let"),
                    [[sym("ws"), sym("i64"), 0]],
                    [
                        sym("while"),
                        [sym("<"), sym("ws"), sym("nwsh")],
                        [
                            sym("let"),
                            [
                                [sym("sh"), sym("i64"), [sym("+"), sym("wshs"), [sym("shl"), sym("ws"), 7]]],
                                [sym("wh2"), sym("i64"), 0],
                                [sym("retire"), sym("i64"), 0]
                            ],
                            [sym("call-void"), "rt_spin_lock", sym("sh")],
                            [
                                sym("let*"),
                                [
                                    [sym("swhd"), sym("i64"), [sym("+"), sym("sh"), 24]],
                                    [sym("cur"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("swhd")], 0]]
                                ],
                                [
                                    sym("while"),
                                    [sym("!="), sym("cur"), 0],
                                    [
                                        sym("let"),
                                        [[sym("nxt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0]]],
                                        [
                                            sym("if"),
                                            [
                                                sym("or"),
                                                [
                                                    sym("=="),
                                                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cur"), sym("off")]], 0],
                                                    sym("key")
                                                ],
                                                [
                                                    sym("and"),
                                                    [sym("=="), sym("off"), 64],
                                                    [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 80], sym("key")]
                                                ]
                                            ],
                                            [
                                                sym("progn"),
                                                [sym("call-void"), "rt_acr_reactor_unlink_locked", sym("swhd"), sym("cur")],
                                                [
                                                    sym("if"),
                                                    [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 112], 2],
                                                    [
                                                        sym("let*"),
                                                        [
                                                            [sym("fd"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 16]],
                                                            [sym("sp"), sym("i64"), [sym("call"), "rt_acr_reactor_fdst_ptr", sym("fd")]]
                                                        ],
                                                        [
                                                            sym("if"),
                                                            [
                                                                sym("and"),
                                                                [sym("=="), sym("off"), 40],
                                                                [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sp")], 8], 0],
                                                                [sym("=="), [sym("call"), "rt_acr_upb_pinned", sym("sh"), sym("fd")], 0]
                                                            ],
                                                            [
                                                                sym("set!"),
                                                                sym("retire"),
                                                                [sym("or"), sym("retire"), [sym("call"), "rt_acr_uring_forget_locked", sym("sh"), sym("fd")]]
                                                            ],
                                                            [sym("call-void"), "rt_acr_uring_writer_left_locked", sym("sh"), sym("cur")]
                                                        ]
                                                    ]
                                                ],
                                                [
                                                    sym("if"),
                                                    [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 112], 8],
                                                    [
                                                        sym("call-void"),
                                                        "rt_acr_udp_wait_cancelled",
                                                        sym("sh"),
                                                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 16]
                                                    ]
                                                ],
                                                [
                                                    sym("if"),
                                                    [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 112], 3],
                                                    [sym("call-void"), "rt_acr_upb_cancel_locked", sym("sh"), sym("cur"), sym("res")],
                                                    [
                                                        sym("progn"),
                                                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cur")], 48, sym("res")],
                                                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0, sym("wh2")],
                                                        [sym("set!"), sym("wh2"), sym("cur")]
                                                    ]
                                                ]
                                            ]
                                        ],
                                        [sym("set!"), sym("cur"), sym("nxt")]
                                    ]
                                ]
                            ],
                            [sym("call-void"), "rt_spin_unlock", sym("sh")],
                            [sym("if"), [sym("!="), sym("retire"), 0], [sym("call-void"), "rt_acr_uring_retire", sym("sh")]],
                            [sym("if"), [sym("!="), sym("wh2"), 0], [sym("call-void"), "rt_acr_reactor_wake_list", sym("wh2")]]
                        ],
                        [sym("set!"), sym("ws"), [sym("+"), sym("ws"), 1]]
                    ]
                ]
            ]
        ]
    ], [
        sym("routine"),
        "rt_acr_reactor_cancel_key",
        [[sym("close_key"), sym("i64")]],
        sym("->"),
        None,
        [sym("attrs"), sym("noguard")],
        [
            sym("if"),
            [sym("!="), sym("close_key"), 0],
            [sym("call-void"), "rt_acr_reactor_cancel_where", 64, sym("close_key"), -9]
        ]
    ], [
        sym("routine"),
        "rt_acr_reactor_cancel_key_fd",
        [[sym("close_key"), sym("i64")], [sym("fd"), sym("i64")]],
        sym("->"),
        None,
        [sym("attrs"), sym("noguard")],
        [sym("if"), [sym("=="), sym("close_key"), 0], [sym("ret")]],
        [
            sym("if"),
            [
                sym("=="),
                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_inited"]], 0],
                0
            ],
            [sym("ret")]
        ],
        [
            sym("let"),
            [[sym("wp"), sym("i64"), [sym("call"), "rt_acr_reactor_fdwt_ptr", sym("fd")]]],
            [
                sym("if"),
                [sym("=="), sym("wp"), 0],
                [
                    sym("progn"),
                    [sym("call-void"), "rt_acr_reactor_cancel_where", 64, sym("close_key"), -9],
                    [sym("ret")]
                ]
            ],
            [
                sym("let*"),
                [
                    [sym("sp"), sym("i64"), [sym("call"), "rt_acr_reactor_lock_home", sym("fd")]],
                    [sym("rlk"), sym("i64"), sym("sp")],
                    [sym("epfd"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("sp")], 8]],
                    [sym("whd"), sym("i64"), [sym("+"), sym("sp"), 24]],
                    [sym("wake_head"), sym("i64"), 0],
                    [sym("hit"), sym("i64"), 0],
                    [sym("cur"), sym("i64"), 0]
                ],
                [sym("set!"), sym("cur"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wp")], 0]],
                [
                    sym("while"),
                    [sym("!="), sym("cur"), 0],
                    [
                        sym("let"),
                        [[sym("nxt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 120]]],
                        [
                            sym("if"),
                            [
                                sym("or"),
                                [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 64], sym("close_key")],
                                [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 80], sym("close_key")]
                            ],
                            [
                                sym("progn"),
                                [sym("call-void"), "rt_acr_reactor_unlink_locked", sym("whd"), sym("cur")],
                                [
                                    sym("if"),
                                    [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 112], 2],
                                    [sym("call-void"), "rt_acr_uring_writer_left_locked", sym("sp"), sym("cur")]
                                ],
                                [
                                    sym("if"),
                                    [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 112], 1], 0],
                                    [sym("call-void"), "rt_acr_uring_cancel_locked", sym("sp"), sym("cur"), -9],
                                    [
                                        sym("progn"),
                                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cur")], 48, -9],
                                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0, sym("wake_head")],
                                        [sym("set!"), sym("wake_head"), sym("cur")],
                                        [
                                            sym("if"),
                                            [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 112], 0],
                                            [sym("set!"), sym("hit"), 1]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        [sym("set!"), sym("cur"), sym("nxt")]
                    ]
                ],
                [
                    sym("if"),
                    [
                        sym("and"),
                        [sym("!="), sym("hit"), 0],
                        [sym("=="), [sym("call"), "rt_acr_reactor_fd_et_locked", sym("fd")], 0]
                    ],
                    [sym("call-void"), "rt_acr_reactor_rearm_or_del_locked", sym("whd"), sym("epfd"), sym("fd")]
                ],
                [sym("call-void"), "rt_spin_unlock", sym("rlk")],
                [
                    sym("if"),
                    [sym("!="), sym("wake_head"), 0],
                    [sym("call-void"), "rt_acr_reactor_wake_list", sym("wake_head")]
                ],
                [sym("fence")],
                [
                    sym("if"),
                    [
                        sym("!="),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_k2n"]], 0],
                        0
                    ],
                    [sym("call-void"), "rt_acr_reactor_cancel_where", 64, sym("close_key"), -9]
                ]
            ]
        ]
    ]]

# Emit actor cancellation, deadline expiry, edge caching and event dispatch.
# local
def xa_acr_reactor_core_dispatch_routines():
    return [[
        sym("routine"),
        "rt_acr_reactor_cancel_actor",
        [[sym("act"), sym("i64")]],
        sym("->"),
        None,
        [sym("attrs"), sym("noguard")],
        [
            sym("if"),
            [sym("!="), sym("act"), 0],
            [sym("call-void"), "rt_acr_reactor_cancel_where", 40, sym("act"), -4]
        ]
    ], [
        sym("routine"),
        "rt_acr_reactor_expire",
        [[sym("sb"), sym("i64")], [sym("now"), sym("i64")]],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard")],
        [
            sym("while"),
            [sym("=="), 1, 1],
            [sym("call-void"), "rt_spin_lock", sym("sb")],
            [
                sym("let-mv"),
                [[sym("next"), sym("i64")], [sym("wake"), sym("i64")]],
                [sym("call"), "rt_acr_reactor_expire_locked", sym("sb"), sym("now"), 0],
                [sym("call-void"), "rt_spin_unlock", sym("sb")],
                [
                    sym("if"),
                    [sym("!="), sym("wake"), 0],
                    [sym("call-void"), "rt_acr_reactor_wake_list", sym("wake")]
                ],
                [
                    sym("if"),
                    [sym("or"), [sym("=="), sym("next"), 0], [sym(">"), sym("next"), sym("now")]],
                    [sym("ret"), sym("next")]
                ]
            ]
        ],
        [sym("ret"), 0]
    ], [
        sym("routine"),
        "rt_acr_reactor_cache_edge_locked",
        [[sym("sp"), sym("i64")], [sym("rev"), sym("i64")], [sym("taken"), sym("i64")]],
        sym("->"),
        None,
        [sym("attrs"), sym("noguard")],
        [
            sym("if"),
            [sym("!="), [sym("and"), sym("rev"), 8219], 0],
            [
                sym("let"),
                [
                    [
                        sym("e1"),
                        sym("i64"),
                        [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("sp")], 4]]
                    ]
                ],
                [
                    sym("store-rel"),
                    sym("i32"),
                    [sym("i64->ptr"), sym("sp")],
                    4,
                    [
                        sym("trunc"),
                        sym("i32"),
                        [
                            sym("or"),
                            [sym("or"), [sym("and"), [sym("+"), sym("e1"), 1], 2147483647], [sym("and"), sym("e1"), 2147483648]],
                            [sym("if"), [sym("!="), [sym("and"), sym("rev"), 8218], 0], 2147483648, 0]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("store"),
            sym("i32"),
            [sym("i64->ptr"), sym("sp")],
            0,
            [
                sym("trunc"),
                sym("i32"),
                [
                    sym("or"),
                    [
                        sym("or"),
                        [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("sp")], 0]],
                        [sym("if"), [sym("=="), sym("taken"), 0], [sym("and"), sym("rev"), 24], 0]
                    ],
                    [sym("and"), [sym("and"), sym("rev"), 5], [sym("xor"), sym("taken"), -1]]
                ]
            ]
        ]
    ], [sym("routine"), "rt_acr_reactor_dispatch_locked", [
        [sym("sb"), sym("i64")],
        [sym("ev_buf"), sym("i64")],
        [sym("n"), sym("i64")],
        [sym("wake0"), sym("i64")]
    ], sym("->"), [sym("i64"), sym("i64")], [sym("attrs"), sym("noguard")], [sym("let*"), [
        [sym("epfd"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 8]],
        [sym("whd"), sym("i64"), [sym("+"), sym("sb"), 24]],
        [
            sym("tbl"),
            sym("i64"),
            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_fdst"]], 0]
        ],
        [sym("owner"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 64]],
        [
            sym("fast_sh"),
            sym("i64"),
            [
                sym("if"),
                [
                    sym("and"),
                    [sym("!="), sym("owner"), 0],
                    [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 48], 0]
                ],
                1,
                0
            ]
        ]
    ], [sym("let"), [
        [sym("w_ready"), sym("i64"), sym("wake0")],
        [sym("drain"), sym("i64"), 0],
        [sym("ep"), sym("i64"), sym("ev_buf")],
        [sym("i"), sym("i64"), 0]
    ], [sym("while"), [sym("<"), sym("i"), sym("n")], [sym("let*"), [
        [
            sym("rev"),
            sym("i64"),
            [
                sym("and"),
                [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("ep")], 0]],
                4294967295
            ]
        ],
        [
            sym("dat"),
            sym("i64"),
            [
                sym("load"),
                sym("i64"),
                [sym("i64->ptr"), sym("ep")],
                [sym("if"), [sym("=="), [sym("arch-id")], 0], 4, 8]
            ]
        ]
    ], [sym("if"), [sym("=="), sym("dat"), 0], [sym("set!"), sym("drain"), 1], [
        sym("let*"),
        [
            [sym("wfd"), sym("i64"), [sym("-"), [sym("and"), sym("dat"), 4294967295], 1]],
            [
                sym("slot"),
                sym("i64"),
                [
                    sym("if"),
                    [sym("u<"), sym("wfd"), 1048576],
                    [sym("+"), sym("tbl"), [sym("shl"), sym("wfd"), 6]],
                    0
                ]
            ],
            [
                sym("tag"),
                sym("i64"),
                [
                    sym("if"),
                    [sym("=="), sym("slot"), 0],
                    0,
                    [sym("and"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("slot")], 16], 65535]
                ]
            ]
        ],
        [
            sym("if"),
            [
                sym("and"),
                [sym(">"), sym("dat"), 0],
                [sym(">="), sym("wfd"), 0],
                [sym("=="), sym("tag"), sym("owner")]
            ],
            [
                sym("let*"),
                [
                    [sym("egen"), sym("i64"), [sym("shr"), sym("dat"), 32]],
                    [sym("sp"), sym("i64"), sym("slot")],
                    [
                        sym("st"),
                        sym("i64"),
                        [
                            sym("if"),
                            [sym("=="), sym("sp"), 0],
                            0,
                            [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("sp")], 0]]
                        ]
                    ],
                    [sym("et"), sym("i64"), [sym("and"), sym("st"), 128]],
                    [sym("taken"), sym("i64"), 0]
                ],
                [
                    sym("if"),
                    [
                        sym("if"),
                        [sym("!="), sym("et"), 0],
                        [sym("=="), sym("egen"), [sym("shr"), sym("st"), 8]],
                        [sym(">="), sym("egen"), 1073741824]
                    ],
                    [
                        sym("let"),
                        [
                            [
                                sym("c2"),
                                sym("i64"),
                                [
                                    sym("if"),
                                    [sym("=="), sym("slot"), 0],
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("whd")], 0],
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("slot")], 8]
                                ]
                            ],
                            [sym("noff"), sym("i64"), [sym("if"), [sym("=="), sym("slot"), 0], 0, 120]]
                        ],
                        [
                            sym("let"),
                            [[sym("matched"), sym("i64"), 0]],
                            [
                                sym("while"),
                                [sym("!="), sym("c2"), 0],
                                [
                                    sym("let"),
                                    [[sym("n2"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("c2"), sym("noff")]], 0]]],
                                    [
                                        sym("if"),
                                        [sym("and"), [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("c2")], 16], sym("wfd")], [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("c2")], 112], 0], [sym("or"), [sym("!="), sym("et"), 0], [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("c2")], 136], sym("egen")]]],
                                        [sym("let"), [[sym("em"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("c2")], 24]]], [sym("set!"), sym("matched"), 1], [sym("if"), [sym("or"), [sym("!="), [sym("and"), sym("em"), sym("rev")], 0], [sym("!="), [sym("and"), sym("rev"), 24], 0], [sym("and"), [sym("!="), [sym("and"), sym("em"), 1], 0], [sym("!="), [sym("and"), sym("rev"), 8192], 0]]], [sym("progn"), [sym("set!"), sym("taken"), [sym("or"), sym("taken"), sym("em")]], [sym("if"), [sym("and"), [sym("!="), sym("slot"), 0], [sym("!="), sym("et"), 0], [sym("!="), sym("fast_sh"), 0], [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("c2")], 88], 0]], [sym("let*"), [[sym("nxt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("c2")], 0]], [sym("prv"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("c2")], 8]], [sym("fn"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("c2")], 120]], [sym("fp"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("c2")], 128]], [sym("rem"), sym("i64"), [sym("-"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 32], 1]]], [sym("if"), [sym("!="), sym("prv"), 0], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("prv")], 0, sym("nxt")], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("whd")], 0, sym("nxt")]], [sym("if"), [sym("!="), sym("nxt"), 0], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("nxt")], 8, sym("prv")]], [sym("if"), [sym("!="), sym("fp"), 0], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("fp")], 120, sym("fn")], [sym("if"), [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("slot")], 8], sym("c2")], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("slot")], 8, sym("fn")]]], [sym("if"), [sym("!="), sym("fn"), 0], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("fn")], 128, sym("fp")]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("c2")], 8, 0], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("c2")], 120, 0], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("c2")], 128, 0], [sym("if"), [sym("=="), sym("rem"), 0], [sym("progn"), [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("sb")], 80, 0], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("sb")], 40, 0]]], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("sb")], 32, sym("rem")]], [sym("call-void"), "rt_acr_reactor_unlink_locked", sym("whd"), sym("c2")]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("c2")], 48, sym("rev")], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("c2")], 0, sym("w_ready")], [sym("set!"), sym("w_ready"), sym("c2")]]]]
                                    ],
                                    [sym("set!"), sym("c2"), sym("n2")]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("and"), [sym("!="), sym("et"), 0], [sym("!="), [sym("and"), sym("rev"), 8219], 0]],
                                [
                                    sym("let*"),
                                    [
                                        [sym("epp"), sym("i64"), [sym("+"), sym("slot"), 4]],
                                        [sym("e1"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("epp")], 0]]]
                                    ],
                                    [
                                        sym("store-rel"),
                                        sym("i32"),
                                        [sym("i64->ptr"), sym("epp")],
                                        0,
                                        [sym("trunc"), sym("i32"), [sym("or"), [sym("or"), [sym("and"), [sym("+"), sym("e1"), 1], 2147483647], [sym("and"), sym("e1"), 2147483648]], [sym("if"), [sym("!="), [sym("and"), sym("rev"), 8218], 0], 2147483648, 0]]]
                                    ]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("!="), sym("et"), 0],
                                [
                                    sym("store"),
                                    sym("i32"),
                                    [sym("i64->ptr"), sym("sp")],
                                    0,
                                    [
                                        sym("trunc"),
                                        sym("i32"),
                                        [sym("or"), [sym("or"), sym("st"), [sym("if"), [sym("=="), sym("taken"), 0], [sym("and"), sym("rev"), 24], 0]], [sym("and"), [sym("and"), sym("rev"), 5], [sym("xor"), sym("taken"), -1]]]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("!="), sym("matched"), 0],
                                    [sym("call-void"), "rt_acr_reactor_rearm_or_del_locked", sym("whd"), sym("epfd"), sym("wfd")]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]]], [
        sym("set!"),
        sym("ep"),
        [sym("+"), sym("ep"), [sym("if"), [sym("=="), [sym("arch-id")], 0], 12, 16]]
    ], [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]], [sym("ret"), sym("w_ready"), sym("drain")]]]], [
        sym("routine"),
        "rt_acr_reactor_dispatch",
        [[sym("sb"), sym("i64")], [sym("ev_buf"), sym("i64")], [sym("n"), sym("i64")]],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard")],
        [sym("call-void"), "rt_spin_lock", sym("sb")],
        [
            sym("let-mv"),
            [[sym("wake"), sym("i64")], [sym("info"), sym("i64")]],
            [sym("call"), "rt_acr_reactor_dispatch_locked", sym("sb"), sym("ev_buf"), sym("n"), 0],
            [sym("call-void"), "rt_spin_unlock", sym("sb")],
            [
                sym("if"),
                [sym("!="), sym("wake"), 0],
                [sym("call-void"), "rt_acr_reactor_wake_list", sym("wake")]
            ],
            [sym("ret"), sym("info")]
        ]
    ]]

# Emit the ensure step that allocates worker-integrated shards and their optional inline rings.
# local
def xa_acr_reactor_ensure_worker_forms():
    return [[
        sym("impl"),
        [sym("apple"), [sym("progn")]],
        [
            sym("portable"),
            [
                sym("if"),
                [
                    sym("and"),
                    [sym("=="), sym("sim_on"), 0],
                    [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("shards")], 40], 0]
                ],
                [
                    sym("let*"),
                    [
                        [
                            sym("nw0"),
                            sym("i64"),
                            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_nworkers"]], 0]
                        ],
                        [
                            sym("ncpu_r"),
                            sym("i64"),
                            [sym("if"), [sym(">"), sym("nw0"), 0], sym("nw0"), [sym("call"), "rt_w2p_count_online_cpus"]]
                        ],
                        [
                            sym("def_wr"),
                            sym("i64"),
                            [
                                sym("if"),
                                [sym("<="), sym("ncpu_r"), 0],
                                1,
                                [sym("if"), [sym(">"), sym("ncpu_r"), 4], 4, sym("ncpu_r")]
                            ]
                        ],
                        [
                            sym("nw_sh"),
                            sym("i64"),
                            [
                                sym("if"),
                                [sym(">"), sym("nw0"), 0],
                                sym("nw0"),
                                [
                                    sym("call"),
                                    "rt_acr_parse_env_u64",
                                    [sym("val->i64"), [sym("data"), "acr_d_r_env_workers"]],
                                    18,
                                    sym("def_wr"),
                                    1,
                                    256
                                ]
                            ]
                        ],
                        [sym("wbytes"), sym("i64"), [sym("and"), [sym("+"), [sym("shl"), sym("nw_sh"), 7], 4095], -4096]],
                        [sym("wshs"), sym("i64"), [sym("sys"), sym("mmap"), 0, sym("wbytes"), 3, 34, -1, 0]]
                    ],
                    [
                        sym("if"),
                        [sym("and"), [sym(">"), sym("wshs"), 0], [sym("u<="), sym("wshs"), -4096]],
                        [
                            sym("let"),
                            [[sym("wi"), sym("i64"), 0], [sym("ok_w"), sym("i64"), 1]],
                            [
                                sym("while"),
                                [sym("<"), sym("wi"), sym("nw_sh")],
                                [
                                    sym("let*"),
                                    [
                                        [sym("wsh"), sym("i64"), [sym("+"), sym("wshs"), [sym("shl"), sym("wi"), 7]]],
                                        [sym("wep"), sym("i64"), [sym("call"), "rt_acr_sys_epoll_create1", 524288]],
                                        [
                                            sym("wev"),
                                            sym("i64"),
                                            [sym("if"), [sym(">="), sym("wep"), 0], [sym("call"), "rt_acr_sys_eventfd2", 0, 526336], -1]
                                        ]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("or"), [sym("<"), sym("wep"), 0], [sym("<"), sym("wev"), 0]],
                                        [
                                            sym("progn"),
                                            [sym("if"), [sym(">="), sym("wep"), 0], [sym("sys-void"), sym("close"), sym("wep")]],
                                            [sym("set!"), sym("ok_w"), 0],
                                            [sym("break")]
                                        ]
                                    ],
                                    [sym("call-void"), "rt_acr_reactor_pack_ev", sym("ev_i"), 1, 0],
                                    [
                                        sym("if"),
                                        [sym("<"), [sym("call"), "rt_acr_sys_epoll_ctl", sym("wep"), 1, sym("wev"), sym("ev_i")], 0],
                                        [
                                            sym("progn"),
                                            [sym("sys-void"), sym("close"), sym("wev")],
                                            [sym("sys-void"), sym("close"), sym("wep")],
                                            [sym("set!"), sym("ok_w"), 0],
                                            [sym("break")]
                                        ]
                                    ],
                                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("wsh")], 8, sym("wep")],
                                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("wsh")], 16, sym("wev")],
                                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("wsh")], 64, [sym("+"), sym("wi"), 1]]
                                ],
                                [sym("set!"), sym("wi"), [sym("+"), sym("wi"), 1]]
                            ],
                            [
                                sym("if"),
                                [sym("!="), sym("ok_w"), 0],
                                [
                                    sym("progn"),
                                    [
                                        sym("if"),
                                        [sym("!="), sym("inline_ring"), 0],
                                        [
                                            sym("let"),
                                            [[sym("ri"), sym("i64"), 0]],
                                            [
                                                sym("while"),
                                                [sym("<"), sym("ri"), sym("nw_sh")],
                                                [
                                                    sym("let"),
                                                    [[sym("ring"), sym("i64"), [sym("call"), "rt_acr_uring_open", 1, [sym("-"), sym("inline_ring"), 1]]]],
                                                    [
                                                        sym("store"),
                                                        sym("i64"),
                                                        [sym("i64->ptr"), [sym("+"), sym("wshs"), [sym("shl"), sym("ri"), 7]]],
                                                        48,
                                                        sym("ring")
                                                    ]
                                                ],
                                                [sym("set!"), sym("ri"), [sym("+"), sym("ri"), 1]]
                                            ]
                                        ]
                                    ],
                                    [
                                        sym("store-rel"),
                                        sym("i64"),
                                        [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_nwshards"]],
                                        0,
                                        sym("nw_sh")
                                    ],
                                    [
                                        sym("store-rel"),
                                        sym("i64"),
                                        [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_wshards"]],
                                        0,
                                        sym("wshs")
                                    ]
                                ],
                                [
                                    sym("let"),
                                    [[sym("ci"), sym("i64"), 0]],
                                    [
                                        sym("while"),
                                        [sym("<"), sym("ci"), sym("wi")],
                                        [
                                            sym("let"),
                                            [[sym("wsh"), sym("i64"), [sym("+"), sym("wshs"), [sym("shl"), sym("ci"), 7]]]],
                                            [sym("sys-void"), sym("close"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wsh")], 16]],
                                            [sym("sys-void"), sym("close"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wsh")], 8]]
                                        ],
                                        [sym("set!"), sym("ci"), [sym("+"), sym("ci"), 1]]
                                    ],
                                    [sym("sys-void"), sym("munmap"), sym("wshs"), sym("wbytes")]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]]

# Emit the ensure steps that create each fallback shard's epoll and eventfd, then spawn its reactor thread.
# local
def xa_acr_reactor_ensure_thread_forms():
    return [
        [
            sym("while"),
            [sym("<"), sym("si"), sym("nshards")],
            [
                sym("impl"),
                [
                    sym("apple"),
                    [
                        sym("let*"),
                        [
                            [sym("sb"), sym("i64"), [sym("+"), sym("shards"), [sym("shl"), sym("si"), 7]]],
                            [sym("epfd"), sym("i64"), [sym("call"), "rt_acr_sys_epoll_create1", 524288]]
                        ],
                        [
                            sym("if"),
                            [sym("<"), sym("epfd"), 0],
                            [
                                sym("progn"),
                                [sym("call-void"), "rt_spin_unlock", sym("lk")],
                                [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_msg_reactor_init_err"]],
                                [sym("ret")]
                            ]
                        ],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sb")], 8, sym("epfd")],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sb")], 16, -1]
                    ]
                ],
                [
                    sym("portable"),
                    [
                        sym("let*"),
                        [
                            [sym("sb"), sym("i64"), [sym("+"), sym("shards"), [sym("shl"), sym("si"), 7]]],
                            [sym("epfd"), sym("i64"), [sym("call"), "rt_acr_sys_epoll_create1", 524288]]
                        ],
                        [
                            sym("if"),
                            [sym("<"), sym("epfd"), 0],
                            [
                                sym("progn"),
                                [sym("call-void"), "rt_spin_unlock", sym("lk")],
                                [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_msg_reactor_init_err"]],
                                [sym("ret")]
                            ]
                        ],
                        [
                            sym("let"),
                            [[sym("evfd"), sym("i64"), [sym("call"), "rt_acr_sys_eventfd2", 0, 526336]]],
                            [
                                sym("if"),
                                [sym("<"), sym("evfd"), 0],
                                [
                                    sym("progn"),
                                    [sym("sys-void"), sym("close"), sym("epfd")],
                                    [sym("call-void"), "rt_spin_unlock", sym("lk")],
                                    [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_msg_reactor_init_err"]],
                                    [sym("ret")]
                                ]
                            ],
                            [sym("call-void"), "rt_acr_reactor_pack_ev", sym("ev_i"), 1, 0],
                            [
                                sym("if"),
                                [sym("<"), [sym("call"), "rt_acr_sys_epoll_ctl", sym("epfd"), 1, sym("evfd"), sym("ev_i")], 0],
                                [
                                    sym("progn"),
                                    [sym("sys-void"), sym("close"), sym("evfd")],
                                    [sym("sys-void"), sym("close"), sym("epfd")],
                                    [sym("call-void"), "rt_spin_unlock", sym("lk")],
                                    [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_msg_reactor_init_err"]],
                                    [sym("ret")]
                                ]
                            ],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sb")], 8, sym("epfd")],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sb")], 16, sym("evfd")]
                        ]
                    ]
                ]
            ],
            [sym("set!"), sym("si"), [sym("+"), sym("si"), 1]]
        ],
        [
            sym("impl"),
            [sym("apple"), [sym("progn")]],
            [sym("android"), [sym("progn")]],
            [
                sym("portable"),
                [
                    sym("if"),
                    [sym("and"), [sym("!="), sym("uring_req"), 0], [sym("=="), sym("inline_ring"), 0]],
                    [sym("call-void"), "rt_acr_uring_init_shards", sym("shards"), sym("nshards")]
                ]
            ]
        ],
        [sym("set!"), sym("si"), 0],
        [
            sym("while"),
            [sym("<"), sym("si"), sym("nshards")],
            [
                sym("impl"),
                [
                    sym("apple"),
                    [
                        sym("let"),
                        [
                            [sym("sb"), sym("i64"), [sym("+"), sym("shards"), [sym("shl"), sym("si"), 7]]],
                            [sym("tc"), sym("i64"), [sym("call"), "rt_w2p_alloc_thread_tc", 0, 3, 0, 0, 0, 0, 0]],
                            [sym("tid_out"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8]]]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("tc"), 0],
                            [
                                sym("progn"),
                                [sym("call-void"), "rt_spin_unlock", sym("lk")],
                                [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_msg_reactor_init_err"]],
                                [sym("ret")]
                            ]
                        ],
                        [
                            sym("if"),
                            [
                                sym("<"),
                                [
                                    sym("call"),
                                    "rt_pal_thread_spawn_tc",
                                    [sym("sym-addr"), "rt_acr_reactor_entry"],
                                    sym("sb"),
                                    sym("tc"),
                                    sym("tid_out")
                                ],
                                0
                            ],
                            [
                                sym("progn"),
                                [sym("sys-void"), sym("munmap"), sym("tc"), 131072],
                                [sym("call-void"), "rt_spin_unlock", sym("lk")],
                                [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_msg_reactor_init_err"]],
                                [sym("ret")]
                            ]
                        ]
                    ]
                ],
                [
                    sym("android"),
                    [
                        sym("let"),
                        [
                            [sym("sb"), sym("i64"), [sym("+"), sym("shards"), [sym("shl"), sym("si"), 7]]],
                            [sym("tc"), sym("i64"), [sym("call"), "rt_w2p_alloc_thread_tc", 0, 3, 0, 0, 0, 0, 0]],
                            [sym("tid_out"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8]]]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("tc"), 0],
                            [
                                sym("progn"),
                                [sym("call-void"), "rt_spin_unlock", sym("lk")],
                                [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_msg_reactor_init_err"]],
                                [sym("ret")]
                            ]
                        ],
                        [
                            sym("if"),
                            [
                                sym("<"),
                                [
                                    sym("call"),
                                    "rt_pal_thread_spawn_tc",
                                    [sym("sym-addr"), "rt_acr_reactor_entry"],
                                    sym("sb"),
                                    sym("tc"),
                                    sym("tid_out")
                                ],
                                0
                            ],
                            [
                                sym("progn"),
                                [sym("sys-void"), sym("munmap"), sym("tc"), 131072],
                                [sym("call-void"), "rt_spin_unlock", sym("lk")],
                                [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_msg_reactor_init_err"]],
                                [sym("ret")]
                            ]
                        ]
                    ]
                ],
                [
                    sym("portable"),
                    [
                        sym("let"),
                        [
                            [sym("sb"), sym("i64"), [sym("+"), sym("shards"), [sym("shl"), sym("si"), 7]]],
                            [sym("stk"), sym("i64"), [sym("sys"), sym("mmap"), 0, 524288, 3, 34, -1, 0]]
                        ],
                        [
                            sym("if"),
                            [sym("or"), [sym("<="), sym("stk"), 0], [sym("u>"), sym("stk"), -4096]],
                            [
                                sym("progn"),
                                [sym("call-void"), "rt_spin_unlock", sym("lk")],
                                [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_msg_reactor_init_err"]],
                                [sym("ret")]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("<"), [sym("sys"), sym("mprotect"), sym("stk"), 4096, 0], 0],
                            [
                                sym("progn"),
                                [sym("sys-void"), sym("munmap"), sym("stk"), 524288],
                                [sym("call-void"), "rt_spin_unlock", sym("lk")],
                                [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_msg_reactor_init_err"]],
                                [sym("ret")]
                            ]
                        ],
                        [
                            sym("let"),
                            [
                                [
                                    sym("tc"),
                                    sym("i64"),
                                    [sym("call"), "rt_w2p_alloc_thread_tc", 0, 3, 0, [sym("+"), sym("stk"), 65536], 0, 0, 0]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("=="), sym("tc"), 0],
                                [
                                    sym("progn"),
                                    [sym("sys-void"), sym("munmap"), sym("stk"), 524288],
                                    [sym("call-void"), "rt_spin_unlock", sym("lk")],
                                    [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_msg_reactor_init_err"]],
                                    [sym("ret")]
                                ]
                            ],
                            [
                                sym("let*"),
                                [
                                    [sym("ring"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 40]],
                                    [
                                        sym("entry"),
                                        sym("i64"),
                                        [
                                            sym("if"),
                                            [sym("=="), sym("ring"), 0],
                                            [sym("sym-addr"), "rt_acr_reactor_entry"],
                                            [sym("sym-addr"), "rt_acr_uring_entry"]
                                        ]
                                    ],
                                    [
                                        sym("tid"),
                                        sym("i64"),
                                        [sym("call"), "rt_clone_thread", sym("entry"), sym("sb"), [sym("+"), sym("stk"), 524272], sym("tc")]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("<"), sym("tid"), 0],
                                    [
                                        sym("progn"),
                                        [sym("if"), [sym("!="), sym("ring"), 0], [sym("call-void"), "rt_acr_uring_dispose", sym("ring")]],
                                        [sym("sys-void"), sym("munmap"), sym("tc"), 131072],
                                        [sym("sys-void"), sym("munmap"), sym("stk"), 524288],
                                        [sym("call-void"), "rt_spin_unlock", sym("lk")],
                                        [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_msg_reactor_init_err"]],
                                        [sym("ret")]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ]
            ],
            [sym("set!"), sym("si"), [sym("+"), sym("si"), 1]]
        ]
    ]

# Emit the dedicated reactor thread loop and lazy reactor initialization.
# local
def xa_acr_reactor_core_ensure_routines():
    return [[sym("routine"), "rt_acr_reactor_entry", [[sym("sb"), sym("i64")]], sym("->"), None, [sym("attrs"), sym("noguard")], [sym("let"), [[sym("epfd"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 8]], [sym("ev_buf"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 1024]]], [sym("ts"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 16]]], [sym("need_drain"), sym("i64"), 0], [sym("spin"), sym("i64"), 0], [sym("rspin"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_rspin"]], 0]]], [sym("while"), [sym("=="), 1, 1], [sym("impl"), [sym("acr-lib"), [sym("if"), [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_lib_stopping"]], 0], 0], [sym("break")]]]], [sym("if"), [sym("!="), sym("need_drain"), 0], [sym("progn"), [sym("call-void"), "rt_acr_reactor_evfd_drain", sym("sb")], [sym("set!"), sym("need_drain"), 0]]], [sym("let*"), [[sym("next"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("sb")], 32]], [sym("now"), sym("i64"), [sym("if"), [sym("=="), sym("next"), 0], 0, [sym("call"), "rt_acr_now_ns"]]]], [sym("if"), [sym("and"), [sym("!="), sym("next"), 0], [sym("or"), [sym("<"), sym("now"), 0], [sym("<="), sym("next"), sym("now")]]], [sym("set!"), sym("next"), [sym("call"), "rt_acr_reactor_expire", sym("sb"), [sym("if"), [sym("<"), sym("now"), 0], 9223372036854775807, sym("now")]]]], [sym("let*"), [[sym("ns"), sym("i64"), [sym("if"), [sym(">"), sym("spin"), 0], 0, [sym("call"), "rt_acr_reactor_timeout_ns", sym("next"), sym("now")]]], [sym("n"), sym("i64"), [sym("call"), "rt_acr_reactor_epoll_wait", sym("epfd"), sym("ev_buf"), sym("ns"), sym("ts")]]], [sym("if"), [sym("and"), [sym("<"), sym("n"), 0], [sym("!="), sym("n"), -4]], [sym("progn"), [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ts")], 0, 0], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ts")], 8, 1000000], [sym("sys-void"), sym("nanosleep"), sym("ts"), 0]]], [sym("if"), [sym(">"), sym("n"), 0], [sym("progn"), [sym("set!"), sym("need_drain"), [sym("and"), [sym("call"), "rt_acr_reactor_dispatch", sym("sb"), sym("ev_buf"), sym("n")], 1]], [sym("set!"), sym("spin"), sym("rspin")]], [sym("if"), [sym(">"), sym("spin"), 0], [sym("set!"), sym("spin"), [sym("-"), sym("spin"), 1]]]]]]]]], [sym("routine"), "rt_acr_reactor_ensure", None, sym("->"), None, [sym("attrs"), sym("noguard")], [sym("if"), [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_inited"]], 0], 0], [sym("ret")]], [sym("call-void"), "rt_w2p_enter_multicore"], [sym("let"), [[sym("lk"), sym("i64"), [sym("sym-addr"), "acr_reactor_init_lock"]]], [sym("call-void"), "rt_spin_lock", sym("lk")], [sym("if"), [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_inited"]], 0], 0], [sym("progn"), [sym("call-void"), "rt_spin_unlock", sym("lk")], [sym("ret")]]], [sym("let*"), [[sym("uring_req"), sym("i64"), [sym("call"), "rt_acr_parse_env_u64", [sym("val->i64"), [sym("data"), "acr_d_env_uring"]], 19, 0, 0, 1]], [sym("explicit_n"), sym("i64"), [sym("call"), "rt_acr_parse_env_u64", [sym("val->i64"), [sym("data"), "acr_d_env_reactors"]], 19, 0, 1, 16]], [sym("sim_on"), sym("i64"), [sym("if"), [sym("or"), [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_sim_seed"]], 0], 0], [sym("!="), [sym("call"), "rt_acr_parse_sim_seed"], 0]], 1, 0]], [sym("inline_ring"), sym("i64"), [sym("if"), [sym("and"), [sym("!="), sym("uring_req"), 0], [sym("=="), sym("explicit_n"), 0], [sym("=="), sym("sim_on"), 0]], [sym("call"), "rt_acr_uring_choose_mode"], 0]], [sym("nshards"), sym("i64"), [sym("if"), [sym("!="), sym("explicit_n"), 0], sym("explicit_n"), [sym("if"), [sym("and"), [sym("!="), sym("uring_req"), 0], [sym("=="), sym("inline_ring"), 0]], 4, 1]]]], [sym("if"), [sym("=="), sym("inline_ring"), 12801], [sym("call"), "rt_acr_upb_choose"]], [sym("let"), [[sym("shards"), sym("i64"), [sym("sys"), sym("mmap"), 0, 4096, 3, 34, -1, 0]]], [sym("if"), [sym("or"), [sym("<="), sym("shards"), 0], [sym("u>"), sym("shards"), -4096]], [sym("progn"), [sym("call-void"), "rt_spin_unlock", sym("lk")], [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_msg_reactor_init_err"]], [sym("ret")]]], [sym("let"), [[sym("fst"), sym("i64"), [sym("sys"), sym("mmap"), 0, 67108864, 3, 16418, -1, 0]]], [sym("if"), [sym("or"), [sym("<="), sym("fst"), 0], [sym("u>"), sym("fst"), -4096]], [sym("progn"), [sym("sys-void"), sym("munmap"), sym("shards"), 4096], [sym("call-void"), "rt_spin_unlock", sym("lk")], [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_msg_reactor_init_err"]], [sym("ret")]]], [sym("impl"), [sym("linux-kernel"), [sym("call"), "rt_acr_madvise", sym("fst"), 67108864, 15]], [sym("portable"), [sym("progn")]]], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_fdst"]], 0, sym("fst")], [sym("let"), [[sym("rspin_n"), sym("i64"), [sym("call"), "rt_acr_parse_env_u64", [sym("val->i64"), [sym("data"), "acr_d_env_rspin"]], 23, 0, 0, 4096]]], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_rspin"]], 0, sym("rspin_n")]], [sym("let"), [[sym("si"), sym("i64"), 0], [sym("ev_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 16]]]], *xa_acr_reactor_ensure_thread_forms(), *xa_acr_reactor_ensure_worker_forms(), [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_nshards"]], 0, sym("nshards")], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_shard_base"]], 0, sym("shards")], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_inited"]], 0, 1], [sym("call-void"), "rt_spin_unlock", sym("lk")]]]]]]]]

# Emit ring test counters, shard selection and the wait-fd entry points.
# local
def xa_acr_reactor_core_wait_fd_routines():
    return [
        [
            sym("routine"),
            "rt_acr_uring_test_stat",
            [[sym("which"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("if"), [sym("=="), sym("which"), 5], [sym("tailcall"), "rt_acr_uring_probe_multi"]],
            [
                sym("if"),
                [sym("=="), sym("which"), 8],
                [
                    sym("ret"),
                    [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_uring_eexist"]], 0]
                ]
            ],
            [
                sym("if"),
                [
                    sym("or"),
                    [sym("u>"), sym("which"), 13],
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
                                [sym("!="), sym("r"), 0],
                                [
                                    sym("if"),
                                    [sym("or"), [sym("=="), sym("which"), 7], [sym("=="), sym("which"), 11]],
                                    [
                                        sym("if"),
                                        [
                                            sym("and"),
                                            [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 240], 8192], 0],
                                            [
                                                sym("or"),
                                                [sym("=="), sym("which"), 7],
                                                [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 232], 0]
                                            ]
                                        ],
                                        [sym("set!"), sym("n"), [sym("+"), sym("n"), 1]]
                                    ],
                                    [
                                        sym("if"),
                                        [sym(">="), sym("which"), 9],
                                        [
                                            sym("set!"),
                                            sym("n"),
                                            [
                                                sym("+"),
                                                sym("n"),
                                                [
                                                    sym("load"),
                                                    sym("i64"),
                                                    [sym("i64->ptr"), sym("r")],
                                                    [
                                                        sym("if"),
                                                        [sym("=="), sym("which"), 12],
                                                        264,
                                                        [
                                                            sym("if"),
                                                            [sym("=="), sym("which"), 13],
                                                            312,
                                                            [sym("+"), 248, [sym("shl"), [sym("-"), sym("which"), 9], 3]]
                                                        ]
                                                    ]
                                                ]
                                            ]
                                        ],
                                        [
                                            sym("if"),
                                            [sym(">="), sym("which"), 4],
                                            [
                                                sym("let"),
                                                [[sym("sp"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r")], 184]]],
                                                [
                                                    sym("while"),
                                                    [sym("!="), sym("sp"), 0],
                                                    [
                                                        sym("if"),
                                                        [
                                                            sym("or"),
                                                            [sym("=="), sym("which"), 4],
                                                            [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sp")], 56], 0]
                                                        ],
                                                        [sym("set!"), sym("n"), [sym("+"), sym("n"), 1]]
                                                    ],
                                                    [sym("set!"), sym("sp"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sp")], 40]]
                                                ]
                                            ],
                                            [
                                                sym("set!"),
                                                sym("n"),
                                                [
                                                    sym("+"),
                                                    sym("n"),
                                                    [
                                                        sym("if"),
                                                        [sym("=="), sym("which"), 0],
                                                        1,
                                                        [
                                                            sym("load"),
                                                            sym("i64"),
                                                            [sym("i64->ptr"), sym("r")],
                                                            [sym("+"), 184, [sym("shl"), sym("which"), 3]]
                                                        ]
                                                    ]
                                                ]
                                            ]
                                        ]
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
        ],
        [
            sym("routine"),
            "rt_acr_uring_shards",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [
                    sym("=="),
                    [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_inited"]], 0],
                    0
                ],
                [sym("ret"), 0]
            ],
            [
                sym("let"),
                [
                    [
                        sym("base"),
                        sym("i64"),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_shard_base"]], 0]
                    ],
                    [
                        sym("ns"),
                        sym("i64"),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_nshards"]], 0]
                    ],
                    [sym("i"), sym("i64"), 0],
                    [sym("n"), sym("i64"), 0]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("i"), sym("ns")],
                    [
                        sym("if"),
                        [
                            sym("!="),
                            [
                                sym("load-acq"),
                                sym("i64"),
                                [sym("i64->ptr"), [sym("+"), sym("base"), [sym("shl"), sym("i"), 7]]],
                                40
                            ],
                            0
                        ],
                        [sym("set!"), sym("n"), [sym("+"), sym("n"), 1]]
                    ],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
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
                        ]
                    ],
                    [sym("set!"), sym("i"), 0],
                    [
                        sym("while"),
                        [sym("and"), [sym("!="), sym("ws"), 0], [sym("<"), sym("i"), sym("nw")]],
                        [
                            sym("if"),
                            [
                                sym("!="),
                                [
                                    sym("load-acq"),
                                    sym("i64"),
                                    [sym("i64->ptr"), [sym("+"), sym("ws"), [sym("shl"), sym("i"), 7]]],
                                    48
                                ],
                                0
                            ],
                            [sym("set!"), sym("n"), [sym("+"), sym("n"), 1]]
                        ],
                        [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                    ]
                ],
                [sym("ret"), sym("n")]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_reactor_wait_fd_key",
            [
                [sym("fd"), sym("i64")],
                [sym("events_mask"), sym("i64")],
                [sym("timeout_ms"), sym("i64")],
                [sym("close_key"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("if"), [sym("<"), sym("fd"), 0], [sym("ret"), -9]],
            [
                sym("if"),
                [sym("=="), sym("timeout_ms"), 0],
                [
                    sym("let"),
                    [[sym("pfd"), sym("ptr"), [sym("alloca"), 8]], [sym("ts"), sym("ptr"), [sym("alloca"), 16]]],
                    [sym("store"), sym("i32"), sym("pfd"), 0, [sym("trunc"), sym("i32"), sym("fd")]],
                    [sym("store"), sym("i16"), sym("pfd"), 4, [sym("trunc"), sym("i16"), sym("events_mask")]],
                    [sym("store"), sym("i16"), sym("pfd"), 6, [sym("trunc"), sym("i16"), 0]],
                    [sym("store"), sym("i64"), sym("ts"), 0, 0],
                    [sym("store"), sym("i64"), sym("ts"), 8, 0],
                    [
                        sym("let"),
                        [
                            [
                                sym("prc"),
                                sym("i64"),
                                [sym("sys"), sym("ppoll"), [sym("ptr->i64"), sym("pfd")], 1, [sym("ptr->i64"), sym("ts")], 0, 8]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym(">"), sym("prc"), 0],
                            [
                                sym("ret"),
                                [sym("and"), [sym("zext"), sym("i64"), [sym("load"), sym("i16"), sym("pfd"), 6]], 65535]
                            ],
                            [sym("ret"), sym("prc")]
                        ]
                    ]
                ]
            ],
            [
                sym("let"),
                [[sym("dl"), sym("i64"), 0]],
                [
                    sym("if"),
                    [sym(">"), sym("timeout_ms"), 0],
                    [
                        sym("let"),
                        [[sym("now"), sym("i64"), [sym("call"), "rt_acr_now_ns"]]],
                        [sym("if"), [sym("<"), sym("now"), 0], [sym("ret"), sym("now")]],
                        [
                            sym("let"),
                            [
                                [
                                    sym("tc"),
                                    sym("i64"),
                                    [sym("if"), [sym(">"), sym("timeout_ms"), 86400000], 86400000, sym("timeout_ms")]
                                ]
                            ],
                            [sym("set!"), sym("dl"), [sym("+"), sym("now"), [sym("*"), sym("tc"), 1000000]]]
                        ]
                    ]
                ],
                [
                    sym("tailcall"),
                    "rt_acr_reactor_wait_impl",
                    sym("fd"),
                    sym("events_mask"),
                    sym("dl"),
                    sym("close_key"),
                    0,
                    0
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_reactor_wait_fd_dl",
            [
                [sym("fd"), sym("i64")],
                [sym("events_mask"), sym("i64")],
                [sym("dl_ns"), sym("i64")],
                [sym("close_key"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("if"), [sym("<"), sym("fd"), 0], [sym("ret"), -9]],
            [
                sym("tailcall"),
                "rt_acr_reactor_wait_impl",
                sym("fd"),
                sym("events_mask"),
                [sym("if"), [sym("<"), sym("dl_ns"), 0], 0, sym("dl_ns")],
                sym("close_key"),
                0,
                1
            ]
        ],
        [
            sym("routine"),
            "rt_acr_reactor_wait_fd_tok",
            [
                [sym("fd"), sym("i64")],
                [sym("events_mask"), sym("i64")],
                [sym("dl_ns"), sym("i64")],
                [sym("close_key"), sym("i64")],
                [sym("dtok"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("if"), [sym("<"), sym("fd"), 0], [sym("ret"), -9]],
            [
                sym("tailcall"),
                "rt_acr_reactor_wait_impl",
                sym("fd"),
                sym("events_mask"),
                [sym("if"), [sym("<"), sym("dl_ns"), 0], 0, sym("dl_ns")],
                sym("close_key"),
                0,
                [sym("or"), 1, [sym("shl"), sym("dtok"), 1]]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_reactor_wait_fd_rel",
            [
                [sym("fd"), sym("i64")],
                [sym("events_mask"), sym("i64")],
                [sym("rel_p"), sym("i64")],
                [sym("close_key"), sym("i64")],
                [sym("dtok"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("if"), [sym("<"), sym("fd"), 0], [sym("ret"), -9]],
            [
                sym("tailcall"),
                "rt_acr_reactor_wait_impl",
                sym("fd"),
                sym("events_mask"),
                [sym("-"), 0, sym("rel_p")],
                sym("close_key"),
                0,
                [sym("or"), 1, [sym("shl"), sym("dtok"), 1]]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_reactor_wait_op",
            [
                [sym("fd"), sym("i64")],
                [sym("events_mask"), sym("i64")],
                [sym("deadline"), sym("i64")],
                [sym("tmo_ms"), sym("i64")],
                [sym("close_key"), sym("i64")],
                [sym("key2"), sym("i64")]
            ],
            sym("->"),
            [sym("i64"), sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("if"), [sym("<"), sym("fd"), 0], [sym("ret"), -9, sym("deadline")]],
            [
                sym("if"),
                [sym("<"), sym("tmo_ms"), 0],
                [
                    sym("let"),
                    [
                        [
                            sym("r0"),
                            sym("i64"),
                            [
                                sym("call"),
                                "rt_acr_reactor_wait_impl",
                                sym("fd"),
                                sym("events_mask"),
                                0,
                                sym("close_key"),
                                sym("key2"),
                                1
                            ]
                        ]
                    ],
                    [sym("ret"), sym("r0"), sym("deadline")]
                ]
            ],
            [
                sym("let-mv"),
                [[sym("d2"), sym("i64")], [sym("w2"), sym("i64")]],
                [sym("call"), "rt_acr_net_wait_dl", sym("deadline"), sym("tmo_ms")],
                [sym("if"), [sym("<"), sym("w2"), 0], [sym("ret"), 0, sym("deadline")]],
                [
                    sym("let"),
                    [
                        [
                            sym("r2"),
                            sym("i64"),
                            [
                                sym("call"),
                                "rt_acr_reactor_wait_impl",
                                sym("fd"),
                                sym("events_mask"),
                                sym("w2"),
                                sym("close_key"),
                                sym("key2"),
                                1
                            ]
                        ]
                    ],
                    [sym("ret"), sym("r2"), sym("d2")]
                ]
            ]
        ]
    ]

# Emit epoll waiter linking, the wait core and waiter publication.
# local
def xa_acr_reactor_core_publish_routines():
    return [[sym("routine"), "rt_acr_reactor_epoll_link_locked", [[sym("sb"), sym("i64")], [sym("w"), sym("i64")], [sym("persist"), sym("i64")]], sym("->"), [sym("i64")], [sym("attrs"), sym("noguard")], [
        sym("if"),
        [sym("<"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 16], 0],
        [
            sym("progn"),
            [sym("call-void"), "rt_acr_reactor_link_locked", [sym("+"), sym("sb"), 24], sym("w")],
            [sym("ret"), 0]
        ]
    ], [sym("let*"), [
        [sym("epfd"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 8]],
        [sym("whd"), sym("i64"), [sym("+"), sym("sb"), 24]],
        [sym("fd"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 16]],
        [sym("events"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 24]],
        [sym("ev"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 16]]]
    ], [
        sym("if"),
        [
            sym("or"),
            [sym("!="), sym("persist"), 0],
            [sym("!="), [sym("call"), "rt_acr_reactor_fd_et_locked", sym("fd")], 0]
        ],
        [
            sym("let*"),
            [
                [
                    sym("fdst"),
                    sym("i64"),
                    [
                        sym("if"),
                        [sym("u<"), sym("fd"), 1048576],
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_fdst"]], 0],
                        0
                    ]
                ],
                [
                    sym("sp"),
                    sym("i64"),
                    [sym("if"), [sym("!="), sym("fdst"), 0], [sym("+"), sym("fdst"), [sym("shl"), sym("fd"), 6]], 0]
                ],
                [
                    sym("st"),
                    sym("i64"),
                    [
                        sym("if"),
                        [sym("=="), sym("sp"), 0],
                        0,
                        [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("sp")], 0]]
                    ]
                ]
            ],
            [sym("if"), [sym("=="), sym("sp"), 0], [sym("ret"), -9]],
            [
                sym("if"),
                [sym("=="), [sym("and"), sym("st"), 128], 0],
                [
                    sym("let*"),
                    [
                        [sym("g1"), sym("i64"), [sym("and"), [sym("+"), [sym("shr"), sym("st"), 8], 1], 16777215]],
                        [sym("gen"), sym("i64"), [sym("if"), [sym("=="), sym("g1"), 0], 1, sym("g1")]]
                    ],
                    [
                        sym("call-void"),
                        "rt_acr_reactor_pack_ev",
                        sym("ev"),
                        2147491847,
                        [sym("or"), [sym("shl"), sym("gen"), 32], [sym("+"), sym("fd"), 1]]
                    ],
                    [
                        sym("let"),
                        [[sym("rc"), sym("i64"), [sym("call"), "rt_acr_sys_epoll_ctl", sym("epfd"), 1, sym("fd"), sym("ev")]]],
                        [
                            sym("if"),
                            [sym("=="), sym("rc"), -17],
                            [
                                sym("set!"),
                                sym("rc"),
                                [sym("call"), "rt_acr_sys_epoll_ctl", sym("epfd"), 3, sym("fd"), sym("ev")]
                            ]
                        ],
                        [sym("if"), [sym("<"), sym("rc"), 0], [sym("ret"), sym("rc")]]
                    ],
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
                        sym("set!"),
                        sym("st"),
                        [sym("or"), [sym("shl"), sym("gen"), 8], [sym("or"), 128, [sym("and"), sym("st"), 32]]]
                    ],
                    [sym("store"), sym("i32"), [sym("i64->ptr"), sym("sp")], 0, [sym("trunc"), sym("i32"), sym("st")]]
                ]
            ],
            [
                sym("let*"),
                [
                    [sym("mask"), sym("i64"), [sym("or"), [sym("and"), sym("events"), 5], 24]],
                    [sym("ready"), sym("i64"), [sym("and"), sym("st"), sym("mask")]]
                ],
                [
                    sym("if"),
                    [sym("!="), sym("ready"), 0],
                    [
                        sym("progn"),
                        [
                            sym("store"),
                            sym("i32"),
                            [sym("i64->ptr"), sym("sp")],
                            0,
                            [sym("trunc"), sym("i32"), [sym("and"), sym("st"), [sym("xor"), sym("mask"), -1]]]
                        ],
                        [sym("ret"), sym("ready")]
                    ]
                ]
            ],
            [
                sym("let"),
                [
                    [sym("old_hd"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("whd")], 0]],
                    [sym("fh"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sp")], 8]],
                    [sym("owner"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 64]]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 0, sym("old_hd")],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 8, 0],
                [
                    sym("if"),
                    [sym("!="), sym("old_hd"), 0],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("old_hd")], 8, sym("w")]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("whd")], 0, sym("w")],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 120, sym("fh")],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 128, 0],
                [
                    sym("if"),
                    [sym("!="), sym("fh"), 0],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("fh")], 128, sym("w")]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sp")], 8, sym("w")],
                [
                    sym("if"),
                    [sym("!="), sym("owner"), 0],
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
                            [
                                sym("and"),
                                [sym("!="), sym("cw"), 0],
                                [
                                    sym("=="),
                                    [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cw")], 72], 1],
                                    sym("owner")
                                ]
                            ],
                            [
                                sym("store-rel"),
                                sym("i64"),
                                [sym("i64->ptr"), sym("sb")],
                                32,
                                [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 32], 1]
                            ],
                            [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("sb")], 32, 1]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("let"),
            [[sym("comb"), sym("i64"), sym("events")], [sym("gen"), sym("i64"), 0]],
            [
                sym("let-mv"),
                [[sym("s0"), sym("i64")], [sym("noff"), sym("i64")]],
                [sym("call"), "rt_acr_reactor_fd_iter", sym("whd"), sym("fd")],
                [
                    sym("let"),
                    [[sym("scan"), sym("i64"), sym("s0")]],
                    [
                        sym("while"),
                        [sym("!="), sym("scan"), 0],
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("scan")], 16], sym("fd")],
                                [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("scan")], 112], 0]
                            ],
                            [
                                sym("progn"),
                                [
                                    sym("set!"),
                                    sym("comb"),
                                    [sym("or"), sym("comb"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("scan")], 24]]
                                ],
                                [sym("set!"), sym("gen"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("scan")], 136]]
                            ]
                        ],
                        [
                            sym("set!"),
                            sym("scan"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("scan"), sym("noff")]], 0]
                        ]
                    ]
                ]
            ],
            [
                sym("if"),
                [sym("=="), sym("gen"), 0],
                [
                    sym("progn"),
                    [
                        sym("set!"),
                        sym("gen"),
                        [
                            sym("or"),
                            [
                                sym("and"),
                                [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 120], 1],
                                1073741823
                            ],
                            1073741824
                        ]
                    ],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sb")], 120, sym("gen")]
                ]
            ],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 136, sym("gen")],
            [
                sym("call-void"),
                "rt_acr_reactor_pack_ev",
                sym("ev"),
                [sym("or"), sym("comb"), 1073741824],
                [sym("or"), [sym("shl"), sym("gen"), 32], [sym("+"), sym("fd"), 1]]
            ],
            [
                sym("let"),
                [[sym("rc"), sym("i64"), [sym("call"), "rt_acr_sys_epoll_ctl", sym("epfd"), 1, sym("fd"), sym("ev")]]],
                [
                    sym("if"),
                    [sym("=="), sym("rc"), -17],
                    [
                        sym("set!"),
                        sym("rc"),
                        [sym("call"), "rt_acr_sys_epoll_ctl", sym("epfd"), 3, sym("fd"), sym("ev")]
                    ]
                ],
                [sym("if"), [sym("<"), sym("rc"), 0], [sym("ret"), sym("rc")]]
            ],
            [sym("call-void"), "rt_acr_reactor_link_locked", sym("whd"), sym("w")]
        ]
    ], [sym("ret"), 0]]], [
        sym("routine"),
        "rt_acr_reactor_wait_impl",
        [
            [sym("fd"), sym("i64")],
            [sym("events_mask"), sym("i64")],
            [sym("dl0"), sym("i64")],
            [sym("close_key"), sym("i64")],
            [sym("key2"), sym("i64")],
            [sym("persist"), sym("i64")]
        ],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard")],
        [
            sym("if"),
            [sym("=="), sym("key2"), 0],
            [
                sym("tailcall"),
                "rt_acr_reactor_wait_park",
                sym("fd"),
                sym("events_mask"),
                sym("dl0"),
                sym("close_key"),
                0,
                sym("persist")
            ]
        ],
        [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_k2n"]], 0, 1],
        [sym("fence")],
        [
            sym("let"),
            [
                [
                    sym("r"),
                    sym("i64"),
                    [
                        sym("call"),
                        "rt_acr_reactor_wait_park",
                        sym("fd"),
                        sym("events_mask"),
                        sym("dl0"),
                        sym("close_key"),
                        sym("key2"),
                        sym("persist")
                    ]
                ]
            ],
            [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_k2n"]], 0, -1],
            [sym("ret"), sym("r")]
        ]
    ], [
        sym("routine"),
        "rt_acr_reactor_publish_wait",
        [
            [sym("sb"), sym("i64")],
            [sym("owner"), sym("i64")],
            [sym("dl"), sym("i64")],
            [sym("on_ring"), sym("i64")]
        ],
        sym("->"),
        None,
        [sym("attrs"), sym("noguard")],
        [
            sym("let"),
            [
                [sym("earlier"), sym("i64"), 0],
                [sym("kick"), sym("i64"), 0],
                [sym("target"), sym("i64"), 0],
                [sym("mode"), sym("i64"), 0],
                [sym("wake_peer"), sym("i64"), 0]
            ],
            [
                sym("let*"),
                [
                    [
                        sym("cw"),
                        sym("i64"),
                        [
                            sym("if"),
                            [sym("=="), sym("owner"), 0],
                            0,
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 122896]], 0]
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
                    ]
                ],
                [
                    sym("if"),
                    [sym("!="), sym("dl"), 0],
                    [
                        sym("let*"),
                        [
                            [
                                sym("hint"),
                                sym("ptr"),
                                [sym("i64->ptr"), [sym("+"), sym("sb"), [sym("if"), [sym("=="), sym("owner"), 0], 32, 40]]]
                            ],
                            [sym("old"), sym("i64"), [sym("load"), sym("i64"), sym("hint"), 0]]
                        ],
                        [
                            sym("if"),
                            [sym("or"), [sym("=="), sym("old"), 0], [sym("<"), sym("dl"), sym("old")]],
                            [
                                sym("progn"),
                                [sym("set!"), sym("earlier"), 1],
                                [
                                    sym("if"),
                                    [sym("or"), [sym("=="), sym("owner"), 0], [sym("!="), sym("local"), 0]],
                                    [sym("store-rel"), sym("i64"), sym("hint"), 0, sym("dl")],
                                    [sym("xchg"), sym("i64"), sym("hint"), 0, sym("dl")]
                                ]
                            ]
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("owner"), 0],
                    [sym("set!"), sym("kick"), [sym("if"), [sym("=="), sym("on_ring"), 0], sym("earlier"), 0]],
                    [
                        sym("if"),
                        [sym("=="), sym("local"), 0],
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
                                    sym("progn"),
                                    [sym("set!"), sym("target"), [sym("+"), sym("warr"), [sym("*"), [sym("-"), sym("owner"), 1], 192]]],
                                    [
                                        sym("store-rel"),
                                        sym("i64"),
                                        [sym("i64->ptr"), sym("sb")],
                                        80,
                                        [sym("or"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 80], 1]
                                    ],
                                    [sym("set!"), sym("wake_peer"), 1],
                                    [
                                        sym("let"),
                                        [
                                            [
                                                sym("sleep_mode"),
                                                sym("i64"),
                                                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("target")], 176]
                                            ]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("=="), sym("sleep_mode"), 1],
                                            [sym("set!"), sym("mode"), [sym("call"), "rt_acr_claim_worker_wake_ex", sym("target")]],
                                            [
                                                sym("if"),
                                                [sym("=="), sym("sleep_mode"), 2],
                                                [
                                                    sym("set!"),
                                                    sym("kick"),
                                                    [sym("or"), sym("earlier"), [sym("if"), [sym("=="), sym("on_ring"), 3], 1, 0]]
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
            [sym("call-void"), "rt_spin_unlock", sym("sb")],
            [
                sym("if"),
                [sym("!="), sym("mode"), 0],
                [sym("call-void"), "rt_acr_signal_worker", sym("target"), sym("mode")]
            ],
            [
                sym("if"),
                [sym("!="), sym("wake_peer"), 0],
                [
                    sym("progn"),
                    [sym("fence")],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [
                                sym("=="),
                                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_steal_enabled"]], 0],
                                0
                            ],
                            [
                                sym("!="),
                                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_idle_sleepers"]], 0],
                                0
                            ]
                        ],
                        [sym("call-void"), "rt_acr_signal_sleeping_peer", sym("target")]
                    ]
                ]
            ],
            [
                sym("impl"),
                [
                    sym("apple"),
                    [
                        sym("if"),
                        [sym("!="), sym("kick"), 0],
                        [sym("call-void"), "rt_acr_kqueue_wake", [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 8]]
                    ]
                ],
                [
                    sym("portable"),
                    [sym("if"), [sym("!="), sym("kick"), 0], [sym("call-void"), "rt_acr_uring_kick", sym("sb")]]
                ]
            ]
        ]
    ]]

# Return Alien-S v2 routines shared by the sharded reactor threads.
def xa_acr_reactor_core_routines():
    return xa_acr_reactor_concat(
        [
            xa_acr_reactor_core_shard_routines(),
            xa_acr_reactor_core_route_routines(),
            xa_acr_reactor_core_heap_routines(),
            xa_acr_reactor_core_link_routines(),
            xa_acr_reactor_core_fdst_routines(),
            xa_acr_reactor_core_repoll_routines(),
            xa_acr_reactor_core_poll_routines(),
            xa_acr_reactor_core_stalled_routines(),
            xa_acr_reactor_core_steal_routines(),
            xa_acr_reactor_core_cancel_routines(),
            xa_acr_reactor_core_dispatch_routines(),
            xa_acr_reactor_core_ensure_routines(),
            xa_acr_reactor_core_wait_fd_routines(),
            xa_acr_reactor_core_publish_routines()
        ]
    )

# Return the stack-pinned reactor wait_park routine (kept under the 150 LOC function cap).
# local
def xa_acr_reactor_wait_park_routines():
    return [[sym("routine"), "rt_acr_reactor_wait_park", [
        [sym("fd"), sym("i64")],
        [sym("events_mask"), sym("i64")],
        [sym("dl0"), sym("i64")],
        [sym("close_key"), sym("i64")],
        [sym("key2"), sym("i64")],
        [sym("persist0"), sym("i64")]
    ], sym("->"), [sym("i64")], [sym("attrs"), sym("noguard")], [
        sym("if"),
        [
            sym("=="),
            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_inited"]], 0],
            0
        ],
        [sym("call-void"), "rt_acr_reactor_ensure"]
    ], [sym("let*"), [
        [sym("persist"), sym("i64"), [sym("and"), sym("persist0"), 1]],
        [sym("dtok"), sym("i64"), [sym("shr"), sym("persist0"), 1]],
        [sym("rel_p"), sym("i64"), [sym("if"), [sym("<"), sym("dl0"), 0], [sym("-"), 0, sym("dl0")], 0]],
        [
            sym("tns"),
            sym("i64"),
            [
                sym("if"),
                [sym("!="), sym("rel_p"), 0],
                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rel_p")], 0],
                0
            ]
        ],
        [
            sym("act0"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 122888]], 0]
        ],
        [
            sym("act"),
            sym("i64"),
            [sym("if"), [sym("!="), sym("act0"), 0], sym("act0"), [sym("call"), "rt_acr_current_actor"]]
        ],
        [sym("dl"), sym("i64"), [sym("if"), [sym("<="), sym("dl0"), 0], 0, sym("dl0")]],
        [sym("sb"), sym("i64"), [sym("call"), "rt_acr_reactor_lock_route", sym("fd"), sym("persist")]],
        [sym("owner"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 64]],
        [sym("whd"), sym("i64"), [sym("+"), sym("sb"), 24]],
        [sym("w"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 152]]]
    ], [
        sym("if"),
        [sym("!="), sym("rel_p"), 0],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("rel_p")], 0, 0]
    ], [
        sym("if"),
        [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("act")], 192], 2],
        [
            sym("progn"),
            [sym("call-void"), "rt_spin_unlock", sym("sb")],
            [sym("call-void"), "rt_acr_tcp_fd_unpin_cur"],
            [sym("ret"), -4]
        ]
    ], [
        sym("if"),
        [sym("!="), sym("close_key"), 0],
        [
            sym("let"),
            [[sym("ux_bit"), sym("i64"), [sym("shl"), 1, 62]]],
            [
                sym("if"),
                [sym("=="), [sym("and"), sym("close_key"), sym("ux_bit")], 0],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("<"), sym("close_key"), 1048577],
                        [sym("u>"), sym("close_key"), 1152921504606846976],
                        [sym("=="), [sym("call"), "rt_acr_tcp_fd_live_p", [sym("-"), sym("close_key"), 1]], 0]
                    ],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_spin_unlock", sym("sb")],
                        [sym("call-void"), "rt_acr_tcp_fd_unpin_cur"],
                        [sym("ret"), -9]
                    ]
                ],
                [
                    sym("let"),
                    [[sym("uh"), sym("i64"), [sym("-"), [sym("and"), sym("close_key"), [sym("-"), sym("ux_bit"), 1]], 1]]],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("<"), sym("uh"), 4096],
                            [
                                sym("!="),
                                [
                                    sym("load-acq"),
                                    sym("i64"),
                                    [
                                        sym("i64->ptr"),
                                        [sym("+"), [sym("sym-addr"), "rt_unix_fd_tab"], [sym("shl"), [sym("and"), sym("uh"), 4095], 3]]
                                    ],
                                    0
                                ],
                                sym("uh")
                            ]
                        ],
                        [
                            sym("progn"),
                            [sym("call-void"), "rt_spin_unlock", sym("sb")],
                            [sym("call-void"), "rt_acr_tcp_fd_unpin_cur"],
                            [sym("ret"), -9]
                        ]
                    ]
                ]
            ]
        ]
    ], [
        sym("if"),
        [
            sym("and"),
            [sym("!="), sym("key2"), 0],
            [
                sym("or"),
                [sym("<"), sym("key2"), 1048577],
                [sym("u>"), sym("key2"), 1152921504606846976],
                [sym("=="), [sym("call"), "rt_acr_tcp_fd_live_p", [sym("-"), sym("key2"), 1]], 0]
            ]
        ],
        [
            sym("progn"),
            [sym("call-void"), "rt_spin_unlock", sym("sb")],
            [sym("call-void"), "rt_acr_tcp_fd_unpin_cur"],
            [sym("ret"), -9]
        ]
    ], [
        sym("if"),
        [sym("!="), sym("dtok"), 0],
        [
            sym("let*"),
            [
                [
                    sym("fdst_d"),
                    sym("i64"),
                    [
                        sym("if"),
                        [sym("u<"), sym("fd"), 1048576],
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_fdst"]], 0],
                        0
                    ]
                ],
                [
                    sym("epp"),
                    sym("i64"),
                    [
                        sym("if"),
                        [sym("!="), sym("fdst_d"), 0],
                        [sym("+"), [sym("+"), sym("fdst_d"), 4], [sym("shl"), sym("fd"), 6]],
                        0
                    ]
                ]
            ],
            [
                sym("if"),
                [
                    sym("or"),
                    [sym("=="), sym("epp"), 0],
                    [
                        sym("!="),
                        [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("epp")], 0]],
                        [sym("-"), sym("dtok"), 1]
                    ]
                ],
                [
                    sym("progn"),
                    [sym("call-void"), "rt_spin_unlock", sym("sb")],
                    [sym("call-void"), "rt_acr_tcp_fd_unpin_cur"],
                    [sym("ret"), 1]
                ]
            ]
        ]
    ], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 144, 0], [
        sym("let"),
        [[sym("defer_rel"), sym("i64"), 0]],
        [
            sym("if"),
            [sym("!="), sym("rel_p"), 0],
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
                    [
                        sym("and"),
                        [sym("!="), sym("owner"), 0],
                        [sym("!="), sym("cw"), 0],
                        [
                            sym("=="),
                            [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cw")], 72], 1],
                            sym("owner")
                        ]
                    ],
                    [
                        sym("progn"),
                        [sym("set!"), sym("dl"), 1],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 144, sym("tns")],
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [
                                    sym("or"),
                                    [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 48], 0],
                                    [sym("=="), sym("events_mask"), 1]
                                ],
                                [sym(">="), sym("tns"), 50000000]
                            ],
                            [
                                sym("let"),
                                [[sym("stc"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cw")], 48]]],
                                [sym("set!"), sym("defer_rel"), 1],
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
                                ]
                            ]
                        ]
                    ],
                    [
                        sym("let"),
                        [[sym("now"), sym("i64"), [sym("call"), "rt_acr_now_ns"]]],
                        [
                            sym("if"),
                            [sym("<"), sym("now"), 0],
                            [
                                sym("progn"),
                                [sym("call-void"), "rt_spin_unlock", sym("sb")],
                                [sym("call-void"), "rt_acr_tcp_fd_unpin_cur"],
                                [sym("ret"), 0]
                            ]
                        ],
                        [sym("set!"), sym("dl"), [sym("+"), sym("now"), sym("tns")]]
                    ]
                ]
            ]
        ],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 16, sym("fd")],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 24, sym("events_mask")],
        [
            sym("store"),
            sym("i64"),
            [sym("i64->ptr"), sym("w")],
            32,
            [sym("if"), [sym("!="), sym("defer_rel"), 0], 0, sym("dl")]
        ],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 40, sym("act")],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 48, 0],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 56, 0],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 64, sym("close_key")],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 72, 0],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 80, sym("key2")],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 88, 0],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 104, 0],
        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("act")], 216, 0],
        [
            sym("if"),
            [
                sym("and"),
                [sym("!="), sym("dl"), 0],
                [sym("=="), sym("defer_rel"), 0],
                [sym("<"), [sym("call"), "rt_acr_reactor_heap_push", sym("sb"), sym("w")], 0]
            ],
            [
                sym("progn"),
                [sym("call-void"), "rt_spin_unlock", sym("sb")],
                [sym("call-void"), "rt_acr_tcp_fd_unpin_cur"],
                [sym("ret"), -12]
            ]
        ],
        [
            sym("let*"),
            [
                [
                    sym("ring"),
                    sym("i64"),
                    [
                        sym("if"),
                        [sym("and"), [sym("!="), sym("owner"), 0], [sym("!="), sym("persist"), 0]],
                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 48],
                        0
                    ]
                ],
                [
                    sym("sp"),
                    sym("i64"),
                    [
                        sym("if"),
                        [sym("and"), [sym("!="), sym("ring"), 0], [sym("u<"), sym("fd"), 65536]],
                        [sym("call"), "rt_acr_reactor_fdst_ptr", sym("fd")],
                        0
                    ]
                ],
                [
                    sym("on_ring"),
                    sym("i64"),
                    [
                        sym("if"),
                        [
                            sym("and"),
                            [sym("=="), sym("owner"), 0],
                            [sym("!="), sym("persist"), 0],
                            [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 40], 0]
                        ],
                        1,
                        0
                    ]
                ]
            ],
            [
                sym("if"),
                [sym("!="), sym("sp"), 0],
                [
                    sym("let*"),
                    [
                        [
                            sym("st"),
                            sym("i64"),
                            [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("sp")], 0]]
                        ],
                        [sym("mask"), sym("i64"), [sym("or"), [sym("and"), sym("events_mask"), 5], 24]],
                        [sym("ready"), sym("i64"), [sym("and"), sym("st"), sym("mask")]]
                    ],
                    [
                        sym("if"),
                        [sym("=="), [sym("and"), sym("st"), 128], 0],
                        [
                            sym("progn"),
                            [
                                sym("if"),
                                [sym("!="), sym("ready"), 0],
                                [
                                    sym("progn"),
                                    [
                                        sym("store"),
                                        sym("i32"),
                                        [sym("i64->ptr"), sym("sp")],
                                        0,
                                        [sym("trunc"), sym("i32"), [sym("and"), sym("st"), [sym("xor"), sym("mask"), -1]]]
                                    ],
                                    [sym("call-void"), "rt_acr_reactor_heap_remove", sym("sb"), sym("w")],
                                    [sym("call-void"), "rt_spin_unlock", sym("sb")],
                                    [sym("call-void"), "rt_acr_tcp_fd_unpin_cur"],
                                    [sym("ret"), sym("ready")]
                                ]
                            ],
                            [
                                sym("let"),
                                [[sym("out"), sym("i64"), [sym("and"), sym("events_mask"), 4]]],
                                [
                                    sym("if"),
                                    [
                                        sym("and"),
                                        [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sp")], 24], 0],
                                        [
                                            sym("or"),
                                            [sym("=="), sym("out"), 0],
                                            [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sp")], 56], 0]
                                        ]
                                    ],
                                    [sym("set!"), sym("on_ring"), 2],
                                    [
                                        sym("progn"),
                                        [sym("call"), "rt_acr_uring_watch_locked", sym("ring"), sym("sp"), sym("fd"), sym("out")],
                                        [sym("set!"), sym("on_ring"), 3]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ]
            ],
            [
                sym("store"),
                sym("i64"),
                [sym("i64->ptr"), sym("w")],
                112,
                [sym("if"), [sym("=="), sym("on_ring"), 3], 2, sym("on_ring")]
            ],
            [
                sym("if"),
                [sym("!="), sym("on_ring"), 0],
                [
                    sym("progn"),
                    [sym("call-void"), "rt_acr_reactor_link_locked", sym("whd"), sym("w")],
                    [
                        sym("if"),
                        [sym("=="), sym("on_ring"), 1],
                        [sym("call-void"), "rt_acr_uring_queue_locked", sym("sb"), sym("w")]
                    ]
                ],
                [
                    sym("let"),
                    [
                        [
                            sym("rc"),
                            sym("i64"),
                            [sym("call"), "rt_acr_reactor_epoll_link_locked", sym("sb"), sym("w"), sym("persist")]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("!="), sym("rc"), 0],
                        [
                            sym("progn"),
                            [
                                sym("if"),
                                [sym("=="), sym("defer_rel"), 0],
                                [sym("call-void"), "rt_acr_reactor_heap_remove", sym("sb"), sym("w")]
                            ],
                            [sym("call-void"), "rt_spin_unlock", sym("sb")],
                            [sym("call-void"), "rt_acr_tcp_fd_unpin_cur"],
                            [sym("ret"), sym("rc")]
                        ]
                    ]
                ]
            ],
            [
                sym("if"),
                [sym("!="), sym("defer_rel"), 0],
                [
                    sym("progn"),
                    [
                        sym("if"),
                        [sym("=="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 80], 2], 0],
                        [
                            sym("store-rel"),
                            sym("i64"),
                            [sym("i64->ptr"), sym("sb")],
                            80,
                            [sym("or"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 80], 2]
                        ]
                    ],
                    [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("sb")], 0, 0]
                ],
                [
                    sym("call-void"),
                    "rt_acr_reactor_publish_wait",
                    sym("sb"),
                    sym("owner"),
                    sym("dl"),
                    sym("on_ring")
                ]
            ]
        ],
        [
            sym("let"),
            [
                [
                    sym("pins_u"),
                    sym("i64"),
                    [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tcp_fd_pins_raw"]], 0]
                ]
            ],
            [
                sym("if"),
                [sym("!="), sym("pins_u"), 0],
                [
                    sym("let"),
                    [
                        [
                            sym("cw_u"),
                            sym("i64"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 122896]], 0]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("!="), sym("cw_u"), 0],
                        [
                            sym("store-rel"),
                            sym("i64"),
                            [
                                sym("i64->ptr"),
                                [
                                    sym("+"),
                                    sym("pins_u"),
                                    [sym("shl"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cw_u")], 72], 6]
                                ]
                            ],
                            0,
                            0
                        ]
                    ]
                ]
            ]
        ],
        [sym("call-void"), "rt_acr_park_wait_io", sym("act")],
        [
            sym("while"),
            [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("w")], 56], 0],
            [sym("call-void"), "rt_acr_park_wait_io", sym("act")]
        ],
        [
            sym("if"),
            [sym("!="), sym("rel_p"), 0],
            [
                sym("store"),
                sym("i64"),
                [sym("i64->ptr"), sym("rel_p")],
                0,
                [
                    sym("if"),
                    [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 144], 0],
                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 32],
                    0
                ]
            ]
        ],
        [sym("ret"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 48]]
    ]]]]

# Return the dedicated worker-local ET deferred EPOLLIN fast path for rt_acr_tcp_read_pinned.
# local
def xa_acr_reactor_wait_park_fast_routines():
    return [[sym("routine"), "rt_acr_reactor_wait_park_fast", [[sym("fd"), sym("i64")], [sym("th"), sym("i64")], [sym("tslot"), sym("i64")], [sym("relp"), sym("i64")], [sym("cw"), sym("i64")], [sym("dtok"), sym("i64")]], sym("->"), [sym("i64")], [sym("attrs"), sym("noguard")], [sym("let*"), [[sym("fdst"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_fdst"]], 0]], [sym("shs"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_wshards"]], 0]], [sym("wid"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cw")], 72]], [sym("want"), sym("i64"), [sym("+"), sym("wid"), 1]], [sym("sp"), sym("i64"), [sym("if"), [sym("!="), sym("fdst"), 0], [sym("+"), sym("fdst"), [sym("shl"), sym("fd"), 6]], 0]]], [sym("if"), [sym("or"), [sym("=="), sym("sp"), 0], [sym("=="), sym("shs"), 0], [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("sp")], 16], sym("want")]], [sym("tailcall"), "rt_acr_reactor_wait_park", sym("fd"), 1, [sym("-"), 0, sym("relp")], [sym("+"), sym("th"), 1], 0, [sym("or"), 1, [sym("shl"), sym("dtok"), 1]]]], [sym("let"), [[sym("sb"), sym("i64"), [sym("+"), sym("shs"), [sym("shl"), sym("wid"), 7]]], [sym("w"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 152]]], [sym("tns"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("relp")], 0]], [sym("act"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 122888]], 0]], [sym("pins_u"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tcp_fd_pins_raw"]], 0]]], [sym("let"), [[sym("wp0"), sym("ptr"), [sym("i64->ptr"), sym("w")]]], [sym("store"), sym("i64"), sym("wp0"), 8, 0], [sym("store"), sym("i64"), sym("wp0"), 16, sym("fd")], [sym("store"), sym("i64"), sym("wp0"), 24, 1], [sym("store"), sym("i64"), sym("wp0"), 32, 0], [sym("store"), sym("i64"), sym("wp0"), 40, sym("act")], [sym("store"), sym("i64"), sym("wp0"), 48, 0], [sym("store"), sym("i64"), sym("wp0"), 56, 0], [sym("store"), sym("i64"), sym("wp0"), 64, [sym("+"), sym("th"), 1]], [sym("store"), sym("i64"), sym("wp0"), 72, 0], [sym("store"), sym("i64"), sym("wp0"), 80, 0], [sym("store"), sym("i64"), sym("wp0"), 88, 0], [sym("store"), sym("i64"), sym("wp0"), 104, 0], [sym("store"), sym("i64"), sym("wp0"), 112, 0], [sym("store"), sym("i64"), sym("wp0"), 128, 0], [sym("store"), sym("i64"), sym("wp0"), 144, sym("tns")]], [sym("if"), [sym("!="), [sym("xchg"), sym("i64"), [sym("i64->ptr"), sym("sb")], 0, 1], 0], [sym("call-void"), "rt_spin_lock", sym("sb")]], [sym("let"), [[sym("st"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("sp")], 0]]]], [sym("if"), [sym("or"), [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("sp")], 16], sym("want")], [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 48], 0], [sym("=="), [sym("and"), sym("st"), 128], 0]], [sym("progn"), [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("sb")], 0, 0], [sym("tailcall"), "rt_acr_reactor_wait_park", sym("fd"), 1, [sym("-"), 0, sym("relp")], [sym("+"), sym("th"), 1], 0, [sym("or"), 1, [sym("shl"), sym("dtok"), 1]]]]], [sym("let"), [[sym("ps_u"), sym("i64"), [sym("if"), [sym("!="), sym("pins_u"), 0], [sym("+"), sym("pins_u"), [sym("shl"), sym("wid"), 6]], 0]]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("relp")], 0, 0], [sym("if"), [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("act")], 192], 2], [sym("progn"), [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("sb")], 0, 0], [sym("if"), [sym("!="), sym("ps_u"), 0], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("ps_u")], 0, 0]], [sym("ret"), -4]]], [sym("let"), [[sym("sth"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("tslot")], 8]], [sym("genh"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("tslot")], 0]]], [sym("if"), [sym("or"), [sym("=="), [sym("and"), sym("sth"), 2097151], 0], [sym("!="), [sym("and"), sym("sth"), 2097152], 0], [sym("!="), sym("genh"), [sym("shr"), sym("th"), 20]]], [sym("progn"), [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("sb")], 0, 0], [sym("if"), [sym("!="), sym("ps_u"), 0], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("ps_u")], 0, 0]], [sym("ret"), -9]]]], [sym("if"), [sym("and"), [sym("!="), sym("dtok"), 0], [sym("!="), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("sp")], 4]], [sym("-"), sym("dtok"), 1]]], [sym("progn"), [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("sb")], 0, 0], [sym("if"), [sym("!="), sym("ps_u"), 0], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("ps_u")], 0, 0]], [sym("ret"), 1]]], [sym("let"), [[sym("ready"), sym("i64"), [sym("and"), sym("st"), 25]]], [sym("if"), [sym("!="), sym("ready"), 0], [sym("progn"), [sym("store"), sym("i32"), [sym("i64->ptr"), sym("sp")], 0, [sym("trunc"), sym("i32"), [sym("and"), sym("st"), -26]]], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("sb")], 0, 0], [sym("if"), [sym("!="), sym("ps_u"), 0], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("ps_u")], 0, 0]], [sym("ret"), sym("ready")]]]], [sym("let"), [[sym("wp"), sym("ptr"), [sym("i64->ptr"), sym("w")]], [sym("old_hd"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 24]], [sym("fh"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sp")], 8]]], [sym("store"), sym("i64"), sym("wp"), 0, sym("old_hd")], [sym("store"), sym("i64"), sym("wp"), 120, sym("fh")], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("act")], 216, 0], [sym("if"), [sym("!="), sym("old_hd"), 0], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("old_hd")], 8, sym("w")]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sb")], 24, sym("w")], [sym("if"), [sym("!="), sym("fh"), 0], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("fh")], 128, sym("w")]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sp")], 8, sym("w")], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("sb")], 32, [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 32], 1]]], [sym("let"), [[sym("sbf"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 80]]], [sym("if"), [sym("=="), [sym("and"), sym("sbf"), 2], 0], [sym("let"), [[sym("stc"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cw")], 48]]], [sym("if"), [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc"), 127512]], 0], 0], [sym("let"), [[sym("ln"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc"), 126464]], 0]]], [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc"), 127512]], 0, [sym("if"), [sym(">"), sym("ln"), 0], sym("ln"), 1]]]], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("sb")], 80, [sym("or"), sym("sbf"), 2]]]]], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("sb")], 0, 0], [sym("if"), [sym("!="), sym("ps_u"), 0], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("ps_u")], 0, 0]], xa_acr_links_io_fast_handoff_form(127), [sym("while"), [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("w")], 56], 0], [sym("call-void"), "rt_acr_park_wait_io", sym("act")]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("relp")], 0, [sym("if"), [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 144], 0], [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 32], 0]], [sym("ret"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 48]]]]]]]]

# Return the public wait-fd wrapper routines (placed right after rt_acr_reactor_wait_park in forms order).
# local
def xa_acr_reactor_wait_entry_routines():
    return [
        [
            sym("routine"),
            "rt_acr_reactor_wait_fd",
            [[sym("fd"), sym("i64")], [sym("events_mask"), sym("i64")], [sym("timeout_ms"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("tailcall"), "rt_acr_reactor_wait_fd_key", sym("fd"), sym("events_mask"), sym("timeout_ms"), 0]
        ],
        [
            sym("routine"),
            "rt_acr_epoll_wait_fd",
            [[sym("fd"), sym("i64")], [sym("events"), sym("i64")], [sym("timeout_ms"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("tailcall"), "rt_acr_reactor_wait_fd", sym("fd"), sym("events"), sym("timeout_ms")]
        ]
    ]

# Return the reactor park and wait-fd routines in exact signature order.
def xa_acr_reactor_wait_routines():
    return xa_acr_reactor_concat(
        [
            xa_acr_reactor_wait_park_routines(),
            xa_acr_reactor_wait_park_fast_routines(),
            xa_acr_reactor_wait_entry_routines()
        ]
    )

# Install opt-in shutdown signal handlers and consume their bits from a cooperative timer wait.
def xa_acr_reactor_signal_routines():
    return [
        [
            sym("routine"),
            "rt_acr_signal_record",
            [[sym("raw_sig"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [
                sym("let*"),
                [
                    [sym("sig"), sym("i64"), [sym("zext"), sym("i64"), [sym("trunc"), sym("i32"), sym("raw_sig")]]],
                    [sym("p"), sym("ptr"), [sym("i64->ptr"), [sym("sym-addr"), "acr_shutdown_pending"]]],
                    [sym("bit"), sym("i64"), [sym("if"), [sym("=="), sym("sig"), 2], 1, 2]]
                ],
                [sym("if"), [sym("and"), [sym("!="), sym("sig"), 2], [sym("!="), sym("sig"), 15]], [sym("ret")]],
                [
                    sym("while"),
                    [sym("=="), 1, 1],
                    [
                        sym("let"),
                        [[sym("old"), sym("i64"), [sym("load-acq"), sym("i64"), sym("p"), 0]]],
                        [
                            sym("let-mv"),
                            [[sym("_seen"), sym("i64")], [sym("ok"), sym("b1")]],
                            [sym("cas"), sym("i64"), sym("p"), 0, sym("old"), [sym("or"), sym("old"), sym("bit")]],
                            [sym("if"), sym("ok"), [sym("ret")]]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_signal_arm",
            None,
            sym("->"),
            [sym("val")],
            [sym("call-void"), "rt_w1s_chk_cap", 1],
            [sym("impl"), [sym("acr-lib"), [sym("ret"), [None]]], [sym("portable"), [sym("progn")]]],
            [
                sym("let*"),
                [
                    [sym("lk"), sym("i64"), [sym("sym-addr"), "acr_shutdown_lock"]],
                    [sym("armed"), sym("i64"), [sym("sym-addr"), "acr_shutdown_armed"]]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("armed")], 0], 0],
                    [sym("ret"), [sym("true")]]
                ],
                [sym("call-void"), "rt_spin_lock", sym("lk")],
                [
                    sym("if"),
                    [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("armed")], 0], 0],
                    [
                        sym("let"),
                        [[sym("sa"), sym("ptr"), [sym("alloca"), 32]], [sym("old"), sym("ptr"), [sym("alloca"), 32]]],
                        [sym("store"), sym("i64"), sym("sa"), 0, [sym("sym-addr"), "rt_acr_signal_record"]],
                        [sym("store"), sym("i64"), sym("sa"), 8, 268435456],
                        [sym("store"), sym("i64"), sym("sa"), 16, 0],
                        [sym("store"), sym("i64"), sym("sa"), 24, 16386],
                        [
                            sym("impl"),
                            [sym("apple"), [sym("progn")]],
                            [
                                sym("x86-64"),
                                [sym("store"), sym("i64"), sym("sa"), 8, 335544320],
                                [sym("store"), sym("i64"), sym("sa"), 16, [sym("sym-addr"), "rt_acr_signal_return"]]
                            ],
                            [sym("portable"), [sym("progn")]]
                        ],
                        [
                            sym("if"),
                            [
                                sym(">="),
                                [
                                    sym("sys"),
                                    sym("rt_sigaction"),
                                    15,
                                    [sym("ptr->i64"), sym("sa")],
                                    [sym("ptr->i64"), sym("old")],
                                    8
                                ],
                                0
                            ],
                            [
                                sym("if"),
                                [sym(">="), [sym("sys"), sym("rt_sigaction"), 2, [sym("ptr->i64"), sym("sa")], 0, 8], 0],
                                [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("armed")], 0, 1],
                                [sym("sys-void"), sym("rt_sigaction"), 15, [sym("ptr->i64"), sym("old")], 0, 8]
                            ]
                        ]
                    ]
                ],
                [sym("call-void"), "rt_spin_unlock", sym("lk")],
                [
                    sym("ret"),
                    [
                        sym("if"),
                        [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("armed")], 0], 0],
                        [sym("true")],
                        [None]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_signal_take",
            None,
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("p"), sym("ptr"), [sym("i64->ptr"), [sym("sym-addr"), "acr_shutdown_pending"]]]],
                [
                    sym("while"),
                    [sym("=="), 1, 1],
                    [
                        sym("let*"),
                        [
                            [sym("old"), sym("i64"), [sym("load-acq"), sym("i64"), sym("p"), 0]],
                            [sym("bit"), sym("i64"), [sym("if"), [sym("!="), [sym("and"), sym("old"), 1], 0], 1, 2]]
                        ],
                        [sym("if"), [sym("=="), sym("old"), 0], [sym("ret"), [None]]],
                        [
                            sym("let-mv"),
                            [[sym("_seen"), sym("i64")], [sym("ok"), sym("b1")]],
                            [sym("cas"), sym("i64"), sym("p"), 0, sym("old"), [sym("xor"), sym("old"), sym("bit")]],
                            [
                                sym("if"),
                                sym("ok"),
                                [sym("ret"), [sym("fix-word"), [sym("if"), [sym("=="), sym("bit"), 1], 16, 120]]]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_signal_wait",
            [[sym("ms"), sym("val")]],
            sym("->"),
            [sym("val")],
            [
                sym("let"),
                [[sym("timeout"), sym("i64"), [sym("call"), "rt_val_to_raw_i64", sym("ms")]]],
                [
                    sym("if"),
                    [sym("=="), [sym("val->i64"), [sym("call"), "rt_acr_signal_arm"]], [sym("val->i64"), [None]]],
                    [sym("ret"), [None]]
                ],
                [
                    sym("let"),
                    [[sym("first"), sym("val"), [sym("call"), "rt_acr_signal_take"]]],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("!="), [sym("val->i64"), sym("first")], [sym("val->i64"), [None]]],
                            [sym("=="), sym("timeout"), 0]
                        ],
                        [sym("ret"), sym("first")]
                    ]
                ],
                [
                    sym("let"),
                    [
                        [sym("now"), sym("i64"), [sym("call"), "rt_acr_now_ns"]],
                        [sym("cap"), sym("i64"), 9223372036854775807]
                    ],
                    [sym("if"), [sym("<"), sym("now"), 0], [sym("ret"), [None]]],
                    [
                        sym("let*"),
                        [
                            [
                                sym("ns"),
                                sym("i64"),
                                [
                                    sym("if"),
                                    [sym("or"), [sym("<"), sym("timeout"), 0], [sym(">"), sym("timeout"), 9223372036854]],
                                    sym("cap"),
                                    [sym("*"), sym("timeout"), 1000000]
                                ]
                            ],
                            [
                                sym("dl"),
                                sym("i64"),
                                [
                                    sym("if"),
                                    [sym(">"), sym("ns"), [sym("-"), sym("cap"), sym("now")]],
                                    sym("cap"),
                                    [sym("+"), sym("now"), sym("ns")]
                                ]
                            ]
                        ],
                        [
                            sym("while"),
                            [sym("and"), [sym(">="), sym("now"), 0], [sym("<"), sym("now"), sym("dl")]],
                            [
                                sym("let*"),
                                [
                                    [sym("left"), sym("i64"), [sym("-"), sym("dl"), sym("now")]],
                                    [
                                        sym("slice"),
                                        sym("i64"),
                                        [sym("+"), sym("now"), [sym("if"), [sym("<"), sym("left"), 10000000], sym("left"), 10000000]]
                                    ],
                                    [sym("rc"), sym("i64"), [sym("call"), "rt_acr_reactor_wait_park", -1, 0, sym("slice"), 0, 0, 0]]
                                ],
                                [sym("if"), [sym("=="), sym("rc"), -4], [sym("call-void"), "rt_acr_poll_slow"]],
                                [sym("if"), [sym("<"), sym("rc"), 0], [sym("ret"), [None]]]
                            ],
                            [
                                sym("let"),
                                [[sym("sig"), sym("val"), [sym("call"), "rt_acr_signal_take"]]],
                                [
                                    sym("if"),
                                    [sym("!="), [sym("val->i64"), sym("sig")], [sym("val->i64"), [None]]],
                                    [sym("ret"), sym("sig")]
                                ]
                            ],
                            [sym("set!"), sym("now"), [sym("call"), "rt_acr_now_ns"]]
                        ],
                        [sym("ret"), [None]]
                    ]
                ]
            ]
        ]
    ]

