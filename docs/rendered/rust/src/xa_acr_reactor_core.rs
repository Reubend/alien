// [Alien pure view (rust) | 22 fns, 0 structs | 0 effectful]

/// Emit the monotonic clock, shard and per-fd record lookups, home locking and re-homing.
// local
fn xa_acr_reactor_core_shard_routines() -> Val {
    vec![vec![
        sym("routine"),
        "rt_acr_monotonic_ns",
        vec![vec![sym("unused"), sym("val")]],
        sym("->"),
        vec![sym("val")],
        vec![sym("call-void"), "rt_w1s_chk_cap", 1],
        vec![
            sym("let"),
            vec![vec![sym("now"), sym("i64"), vec![sym("call"), "rt_acr_now_ns"]]],
            vec![
                sym("if"),
                vec![
                    sym("and"),
                    vec![sym(">="), sym("now"), 0],
                    vec![sym("=="), vec![sym("sar"), vec![sym("shl"), sym("now"), 3], 3], sym("now")]
                ],
                vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("now"), 3]]]
            ],
            vec![
                sym("ret"),
                vec![sym("call-rt"), "rt_u64_to_val", vec![sym("if"), vec![sym("<"), sym("now"), 0], 0, sym("now")]]
            ]
        ]
    ], vec![
        sym("routine"),
        "rt_acr_reactor_shard_ptr",
        vec![vec![sym("fd"), sym("i64")]],
        sym("->"),
        vec![sym("i64")],
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("let"),
            vec![vec![sym("hp"), sym("i64"), vec![sym("call"), "rt_acr_reactor_fdsh_ptr", sym("fd")]]],
            vec![
                sym("if"),
                vec![sym("!="), sym("hp"), 0],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("h"),
                            sym("i64"),
                            vec![sym("and"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("hp")], 0], 65535]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym(">"), sym("h"), 0],
                        vec![
                            sym("ret"),
                            vec![
                                sym("+"),
                                vec![
                                    sym("load-acq"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_reactor_wshards"]],
                                    0
                                ],
                                vec![sym("shl"), vec![sym("-"), sym("h"), 1], 7]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        vec![sym("tailcall"), "rt_acr_reactor_default_shard", sym("fd")]
    ], vec![
        sym("routine"),
        "rt_acr_reactor_default_shard",
        vec![vec![sym("fd"), sym("i64")]],
        sym("->"),
        vec![sym("i64")],
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("let*"),
            vec![
                vec![
                    sym("ns"),
                    sym("i64"),
                    vec![
                        sym("load-acq"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_reactor_nshards"]],
                        0
                    ]
                ],
                vec![
                    sym("base"),
                    sym("i64"),
                    vec![
                        sym("load-acq"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_reactor_shard_base"]],
                        0
                    ]
                ]
            ],
            vec![
                sym("if"),
                vec![sym("or"), vec![sym("<="), sym("ns"), 0], vec![sym("=="), sym("base"), 0]],
                vec![sym("ret"), 0]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("mask"), sym("i64"), vec![sym("-"), sym("ns"), 1]],
                    vec![sym("nfd"), sym("i64"), vec![sym("if"), vec![sym("<"), sym("fd"), 0], 0, sym("fd")]],
                    vec![
                        sym("idx"),
                        sym("i64"),
                        vec![
                            sym("if"),
                            vec![sym("=="), vec![sym("and"), sym("ns"), sym("mask")], 0],
                            vec![sym("and"), sym("nfd"), sym("mask")],
                            vec![sym("urem"), sym("nfd"), sym("ns")]
                        ]
                    ]
                ],
                vec![sym("ret"), vec![sym("+"), sym("base"), vec![sym("shl"), sym("idx"), 7]]]
            ]
        ]
    ], vec![
        sym("routine"),
        "rt_acr_reactor_fdsh_ptr",
        vec![vec![sym("fd"), sym("i64")]],
        sym("->"),
        vec![sym("i64")],
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("if"),
            vec![sym("or"), vec![sym("<"), sym("fd"), 0], vec![sym(">="), sym("fd"), 1048576]],
            vec![sym("ret"), 0]
        ],
        vec![
            sym("let"),
            vec![
                vec![
                    sym("tbl"),
                    sym("i64"),
                    vec![
                        sym("load-acq"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_reactor_fdst"]],
                        0
                    ]
                ]
            ],
            vec![sym("if"), vec![sym("=="), sym("tbl"), 0], vec![sym("ret"), 0]],
            vec![sym("ret"), vec![sym("+"), vec![sym("+"), sym("tbl"), 16], vec![sym("shl"), sym("fd"), 6]]]
        ]
    ], vec![
        sym("routine"),
        "rt_acr_reactor_lock_home",
        vec![vec![sym("fd"), sym("i64")]],
        sym("->"),
        vec![sym("i64")],
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("let"),
            vec![vec![sym("hp"), sym("i64"), vec![sym("call"), "rt_acr_reactor_fdsh_ptr", sym("fd")]]],
            vec![
                sym("while"),
                vec![sym("=="), 1, 1],
                vec![
                    sym("let"),
                    vec![vec![sym("sp"), sym("i64"), vec![sym("call"), "rt_acr_reactor_shard_ptr", sym("fd")]]],
                    vec![sym("call-void"), "rt_spin_lock", sym("sp")],
                    vec![
                        sym("if"),
                        vec![
                            sym("and"),
                            vec![sym("=="), vec![sym("call"), "rt_acr_reactor_shard_ptr", sym("fd")], sym("sp")],
                            vec![
                                sym("or"),
                                vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sp")], 64], 0],
                                vec![sym("!="), vec![sym("call"), "rt_acr_reactor_claim_fallback", sym("hp")], 0]
                            ]
                        ],
                        vec![sym("ret"), sym("sp")]
                    ],
                    vec![sym("call-void"), "rt_spin_unlock", sym("sp")]
                ]
            ]
        ],
        vec![sym("ret"), 0]
    ], vec![
        sym("routine"),
        "rt_acr_reactor_claim_fallback",
        vec![vec![sym("hp"), sym("i64")]],
        sym("->"),
        vec![sym("i64")],
        vec![sym("attrs"), sym("noguard")],
        vec![sym("if"), vec![sym("=="), sym("hp"), 0], vec![sym("ret"), 1]],
        vec![
            sym("let"),
            vec![
                vec![
                    sym("cell"),
                    sym("i64"),
                    vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("hp")], 0]
                ]
            ],
            vec![
                sym("if"),
                vec![sym("!="), sym("cell"), 0],
                vec![sym("ret"), vec![sym("if"), vec![sym("=="), vec![sym("and"), sym("cell"), 65535], 0], 1, 0]]
            ]
        ],
        vec![
            sym("let-mv"),
            vec![vec![sym("_seen"), sym("i64")], vec![sym("ok"), sym("b1")]],
            vec![sym("cas"), sym("i64"), vec![sym("i64->ptr"), sym("hp")], 0, 0, 16777216],
            vec![sym("ret"), vec![sym("if"), sym("ok"), 1, 0]]
        ]
    ], vec![sym("routine"), "rt_acr_reactor_rehome", vec![
        vec![sym("sp"), sym("i64")],
        vec![sym("fd"), sym("i64")],
        vec![sym("hp"), sym("i64")],
        vec![sym("cell"), sym("i64")],
        vec![sym("want"), sym("i64")],
        vec![sym("local_p"), sym("i64")]
    ], sym("->"), vec![sym("i64")], vec![sym("attrs"), sym("noguard")], vec![sym("let"), vec![
        vec![
            sym("base"),
            sym("i64"),
            vec![
                sym("load-acq"),
                sym("i64"),
                vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_reactor_wshards"]],
                0
            ]
        ]
    ], vec![
        sym("if"),
        vec![
            sym("or"),
            vec![sym("=="), sym("base"), 0],
            vec![
                sym(">"),
                sym("want"),
                vec![
                    sym("load-acq"),
                    sym("i64"),
                    vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_reactor_nwshards"]],
                    0
                ]
            ]
        ],
        vec![sym("ret"), 0]
    ], vec![
        sym("if"),
        vec![
            sym("and"),
            vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sp")], 64], 0],
            vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sp")], 40], 0]
        ],
        vec![sym("ret"), 0]
    ], vec![
        sym("if"),
        vec![
            sym("!="),
            vec![
                sym("load"),
                sym("i64"),
                vec![sym("i64->ptr"), vec![sym("call"), "rt_acr_reactor_fdwt_ptr", sym("fd")]],
                0
            ],
            0
        ],
        vec![sym("ret"), 0]
    ], vec![
        sym("if"),
        vec![sym("!="), vec![sym("call"), "rt_acr_uring_handoff_locked", sym("sp")], 0],
        vec![sym("ret"), 0]
    ], vec![
        sym("if"),
        vec![sym("!="), vec![sym("call"), "rt_acr_upb_pinned", sym("sp"), sym("fd")], 0],
        vec![sym("ret"), 0]
    ], vec![
        sym("let*"),
        vec![
            vec![sym("stp"), sym("i64"), vec![sym("call"), "rt_acr_reactor_fdst_ptr", sym("fd")]],
            vec![sym("wt"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("stp")], 24]],
            vec![
                sym("st"),
                sym("i64"),
                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("stp")], 0]]
            ],
            vec![
                sym("r"),
                sym("i64"),
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sp")], 64], 0],
                    0,
                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sp")], 48]
                ]
            ],
            vec![
                sym("nsb"),
                sym("i64"),
                vec![
                    sym("if"),
                    vec![sym("=="), sym("want"), 0],
                    vec![sym("call"), "rt_acr_reactor_default_shard", sym("fd")],
                    vec![sym("+"), sym("base"), vec![sym("shl"), vec![sym("-"), sym("want"), 1], 7]]
                ]
            ]
        ],
        vec![
            sym("if"),
            vec![sym("and"), vec![sym("!="), sym("wt"), 0], vec![sym("!="), sym("want"), 0]],
            vec![
                sym("progn"),
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("and"), sym("cell"), 16711680], 0],
                    vec![
                        sym("progn"),
                        vec![
                            sym("store-rel"),
                            sym("i64"),
                            vec![sym("i64->ptr"), sym("hp")],
                            0,
                            vec![sym("+"), sym("cell"), 65536]
                        ],
                        vec![sym("ret"), 0]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sp")], 64], 0],
                        vec![
                            sym(">"),
                            vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("nsb")], 32],
                            vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sp")], 32], 1]
                        ]
                    ],
                    vec![sym("ret"), 0]
                ]
            ]
        ],
        vec![
            sym("if"),
            vec![
                sym("and"),
                vec![sym("!="), sym("wt"), 0],
                vec![sym("!="), vec![sym("call"), "rt_acr_uring_forget_locked", sym("sp"), sym("fd")], 0]
            ],
            vec![sym("ret"), 3]
        ],
        vec![
            sym("if"),
            vec![
                sym("or"),
                vec![sym("!="), sym("wt"), 0],
                vec![sym("and"), vec![sym("!="), sym("r"), 0], vec![sym("=="), vec![sym("and"), sym("st"), 128], 0]]
            ],
            vec![
                sym("progn"),
                vec![
                    sym("store"),
                    sym("i32"),
                    vec![sym("i64->ptr"), sym("stp")],
                    0,
                    vec![
                        sym("trunc"),
                        sym("i32"),
                        vec![
                            sym("or"),
                            vec![sym("and"), sym("st"), -224],
                            vec![
                                sym("if"),
                                vec![
                                    sym("and"),
                                    vec![sym("!="), sym("r"), 0],
                                    vec![
                                        sym("!="),
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 296],
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 288]
                                    ]
                                ],
                                32,
                                0
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("store-rel"),
                    sym("i32"),
                    vec![sym("i64->ptr"), sym("stp")],
                    4,
                    vec![
                        sym("trunc"),
                        sym("i32"),
                        vec![
                            sym("+"),
                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("stp")], 4]],
                            1
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("if"),
            vec![sym("!="), sym("wt"), 0],
            vec![
                sym("progn"),
                vec![
                    sym("store-rel"),
                    sym("i64"),
                    vec![sym("i64->ptr"), sym("hp")],
                    0,
                    vec![sym("if"), vec![sym("=="), sym("want"), 0], 16777216, sym("want")]
                ],
                vec![sym("ret"), 1]
            ]
        ],
        vec![
            sym("if"),
            vec![sym("=="), vec![sym("and"), sym("st"), 128], 0],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("nws"),
                        sym("i64"),
                        vec![
                            sym("load-acq"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_reactor_nwshards"]],
                            0
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("=="), sym("want"), 0],
                        vec![sym("<="), sym("nws"), 1],
                        vec![sym("!="), sym("local_p"), 0]
                    ],
                    vec![
                        sym("progn"),
                        vec![
                            sym("store-rel"),
                            sym("i64"),
                            vec![sym("i64->ptr"), sym("hp")],
                            0,
                            vec![sym("if"), vec![sym("=="), sym("want"), 0], 16777216, sym("want")]
                        ],
                        vec![sym("ret"), 1]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sp")], 64], 0],
                    vec![sym("ret"), 0]
                ],
                vec![
                    sym("store-rel"),
                    sym("i64"),
                    vec![sym("i64->ptr"), sym("hp")],
                    0,
                    vec![
                        sym("+"),
                        vec![
                            sym("urem"),
                            vec![
                                sym("xadd"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_reactor_home_rr"]],
                                0,
                                1
                            ],
                            sym("nws")
                        ],
                        1
                    ]
                ],
                vec![sym("ret"), 2]
            ]
        ],
        vec![
            sym("if"),
            vec![sym("!="), sym("want"), 0],
            vec![
                sym("progn"),
                vec![
                    sym("if"),
                    vec![sym("<"), vec![sym("and"), sym("cell"), 16711680], 196608],
                    vec![
                        sym("progn"),
                        vec![
                            sym("store-rel"),
                            sym("i64"),
                            vec![sym("i64->ptr"), sym("hp")],
                            0,
                            vec![sym("+"), sym("cell"), 65536]
                        ],
                        vec![sym("ret"), 0]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sp")], 64], 0],
                        vec![
                            sym(">"),
                            vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("nsb")], 32],
                            vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sp")], 32], 1]
                        ]
                    ],
                    vec![sym("ret"), 0]
                ]
            ]
        ],
        vec![
            sym("let"),
            vec![vec![sym("held"), sym("i64"), 0]],
            vec![
                sym("if"),
                vec![sym("=="), sym("want"), 0],
                vec![
                    sym("progn"),
                    vec![sym("call-void"), "rt_spin_lock", sym("nsb")],
                    vec![sym("set!"), sym("held"), 1]
                ],
                vec![
                    sym("let-mv"),
                    vec![vec![sym("_seen"), sym("i64")], vec![sym("ok"), sym("b1")]],
                    vec![sym("cas"), sym("i64"), vec![sym("i64->ptr"), sym("nsb")], 0, 0, 1],
                    vec![sym("if"), sym("ok"), vec![sym("set!"), sym("held"), 1]]
                ]
            ],
            vec![sym("if"), vec![sym("=="), sym("held"), 0], vec![sym("ret"), 0]],
            vec![
                sym("let*"),
                vec![
                    vec![sym("ev"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 16]]],
                    vec![
                        sym("g1"),
                        sym("i64"),
                        vec![sym("and"), vec![sym("+"), vec![sym("shr"), sym("st"), 8], 1], 16777215]
                    ],
                    vec![sym("gen"), sym("i64"), vec![sym("if"), vec![sym("=="), sym("g1"), 0], 1, sym("g1")]],
                    vec![sym("epfd"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("nsb")], 8]]
                ],
                vec![
                    sym("call-void"),
                    "rt_acr_reactor_pack_ev",
                    sym("ev"),
                    2147491847,
                    vec![sym("or"), vec![sym("shl"), sym("gen"), 32], vec![sym("+"), sym("fd"), 1]]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("rc"),
                            sym("i64"),
                            vec![sym("call"), "rt_acr_sys_epoll_ctl", sym("epfd"), 1, sym("fd"), sym("ev")]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("rc"), -17],
                        vec![
                            sym("set!"),
                            sym("rc"),
                            vec![sym("call"), "rt_acr_sys_epoll_ctl", sym("epfd"), 3, sym("fd"), sym("ev")]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("<"), sym("rc"), 0],
                        vec![sym("progn"), vec![sym("call-void"), "rt_spin_unlock", sym("nsb")], vec![sym("ret"), 0]]
                    ]
                ],
                vec![
                    sym("call"),
                    "rt_acr_sys_epoll_ctl",
                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sp")], 8],
                    2,
                    sym("fd"),
                    0
                ],
                vec![
                    sym("store"),
                    sym("i32"),
                    vec![sym("i64->ptr"), sym("stp")],
                    0,
                    vec![
                        sym("trunc"),
                        sym("i32"),
                        vec![sym("or"), vec![sym("shl"), sym("gen"), 8], vec![sym("and"), sym("st"), 255]]
                    ]
                ]
            ],
            vec![
                sym("store-rel"),
                sym("i64"),
                vec![sym("i64->ptr"), sym("hp")],
                0,
                vec![sym("if"), vec![sym("=="), sym("want"), 0], 16777216, sym("want")]
            ],
            vec![sym("call-void"), "rt_spin_unlock", sym("nsb")],
            vec![sym("ret"), 1]
        ]
    ]]]]
}

/// Emit route locking for shard selection and re-homing.
// local
fn xa_acr_reactor_core_route_routines() -> Val {
    vec![vec![sym("routine"), "rt_acr_reactor_lock_route", vec![vec![sym("fd"), sym("i64")], vec![sym("persist"), sym("i64")]], sym("->"), vec![sym("i64")], vec![sym("attrs"), sym("noguard")], vec![sym("let*"), vec![
        vec![
            sym("fdst"),
            sym("i64"),
            vec![
                sym("if"),
                vec![sym("u<"), sym("fd"), 1048576],
                vec![
                    sym("load-acq"),
                    sym("i64"),
                    vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_reactor_fdst"]],
                    0
                ],
                0
            ]
        ],
        vec![
            sym("hp"),
            sym("i64"),
            vec![
                sym("if"),
                vec![sym("!="), sym("fdst"), 0],
                vec![sym("+"), vec![sym("+"), sym("fdst"), 16], vec![sym("shl"), sym("fd"), 6]],
                0
            ]
        ],
        vec![
            sym("cw"),
            sym("i64"),
            vec![
                sym("if"),
                vec![sym("!="), sym("persist"), 0],
                vec![
                    sym("load"),
                    sym("i64"),
                    vec![sym("i64->ptr"), vec![sym("+"), vec![sym("tc-load"), sym("base")], 122896]],
                    0
                ],
                0
            ]
        ],
        vec![sym("moves"), sym("i64"), 0]
    ], vec![
        sym("if"),
        vec![sym("and"), vec![sym("!="), sym("cw"), 0], vec![sym("!="), sym("hp"), 0]],
        vec![
            sym("let*"),
            vec![
                vec![
                    sym("cell0"),
                    sym("i64"),
                    vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("hp")], 0]
                ],
                vec![
                    sym("want0"),
                    sym("i64"),
                    vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cw")], 72], 1]
                ],
                vec![
                    sym("shs0"),
                    sym("i64"),
                    vec![
                        sym("load-acq"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_reactor_wshards"]],
                        0
                    ]
                ]
            ],
            vec![
                sym("if"),
                vec![sym("and"), vec![sym("=="), sym("cell0"), sym("want0")], vec![sym("!="), sym("shs0"), 0]],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("sp0"),
                            sym("i64"),
                            vec![sym("+"), sym("shs0"), vec![sym("shl"), vec![sym("-"), sym("want0"), 1], 7]]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("xchg"), sym("i64"), vec![sym("i64->ptr"), sym("sp0")], 0, 1], 0],
                        vec![sym("call-void"), "rt_spin_lock", sym("sp0")]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("=="),
                            vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("hp")], 0],
                            sym("want0")
                        ],
                        vec![sym("ret"), sym("sp0")]
                    ],
                    vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("sp0")], 0, 0]
                ]
            ],
            vec![
                sym("if"),
                vec![sym("=="), sym("cell0"), 0],
                vec![
                    sym("let*"),
                    vec![
                        vec![
                            sym("nws"),
                            sym("i64"),
                            vec![
                                sym("load-acq"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_reactor_nwshards"]],
                                0
                            ]
                        ],
                        vec![
                            sym("want"),
                            sym("i64"),
                            vec![
                                sym("if"),
                                vec![sym("and"), vec![sym(">"), sym("nws"), 1], vec![sym("!="), sym("persist"), 2]],
                                vec![
                                    sym("+"),
                                    vec![
                                        sym("urem"),
                                        vec![
                                            sym("xadd"),
                                            sym("i64"),
                                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_reactor_home_rr"]],
                                            0,
                                            1
                                        ],
                                        sym("nws")
                                    ],
                                    1
                                ],
                                sym("want0")
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("and"), vec![sym("!="), sym("shs0"), 0], vec![sym("<="), sym("want"), sym("nws")]],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("sp"),
                                    sym("i64"),
                                    vec![sym("+"), sym("shs0"), vec![sym("shl"), vec![sym("-"), sym("want"), 1], 7]]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("!="), vec![sym("xchg"), sym("i64"), vec![sym("i64->ptr"), sym("sp")], 0, 1], 0],
                                vec![sym("call-void"), "rt_spin_lock", sym("sp")]
                            ],
                            vec![
                                sym("let-mv"),
                                vec![vec![sym("_seen"), sym("i64")], vec![sym("ok"), sym("b1")]],
                                vec![sym("cas"), sym("i64"), vec![sym("i64->ptr"), sym("hp")], 0, 0, sym("want")],
                                vec![sym("if"), sym("ok"), vec![sym("ret"), sym("sp")]]
                            ],
                            vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("sp")], 0, 0]
                        ]
                    ]
                ]
            ]
        ]
    ], vec![sym("while"), vec![sym("=="), 1, 1], vec![
        sym("let*"),
        vec![
            vec![
                sym("tag"),
                sym("i64"),
                vec![
                    sym("if"),
                    vec![sym("=="), sym("hp"), 0],
                    0,
                    vec![sym("and"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("hp")], 0], 65535]
                ]
            ],
            vec![
                sym("shs"),
                sym("i64"),
                vec![
                    sym("if"),
                    vec![sym("=="), sym("tag"), 0],
                    0,
                    vec![
                        sym("load-acq"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_reactor_wshards"]],
                        0
                    ]
                ]
            ],
            vec![
                sym("sp"),
                sym("i64"),
                vec![
                    sym("if"),
                    vec![sym("=="), sym("tag"), 0],
                    vec![sym("call"), "rt_acr_reactor_default_shard", sym("fd")],
                    vec![sym("+"), sym("shs"), vec![sym("shl"), vec![sym("-"), sym("tag"), 1], 7]]
                ]
            ]
        ],
        vec![
            sym("if"),
            vec![sym("!="), vec![sym("xchg"), sym("i64"), vec![sym("i64->ptr"), sym("sp")], 0, 1], 0],
            vec![sym("call-void"), "rt_spin_lock", sym("sp")]
        ],
        vec![
            sym("if"),
            vec![
                sym("and"),
                vec![sym("=="), sym("tag"), 0],
                vec![sym("=="), vec![sym("call"), "rt_acr_reactor_claim_fallback", sym("hp")], 0]
            ],
            vec![sym("progn"), vec![sym("call-void"), "rt_spin_unlock", sym("sp")], vec![sym("continue")]]
        ],
        vec![
            sym("let"),
            vec![
                vec![
                    sym("cell"),
                    sym("i64"),
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("hp"), 0],
                        0,
                        vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("hp")], 0]
                    ]
                ]
            ],
            vec![
                sym("if"),
                vec![
                    sym("and"),
                    vec![sym("=="), vec![sym("and"), sym("cell"), 65535], sym("tag")],
                    vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sp")], 64], sym("tag")]
                ],
                vec![
                    sym("progn"),
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("=="), sym("hp"), 0],
                            vec![sym(">="), sym("moves"), 2],
                            vec![sym("=="), sym("persist"), 0]
                        ],
                        vec![sym("ret"), sym("sp")]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("cw"), 0],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("workers"),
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
                                    sym("and"),
                                    vec![sym("=="), sym("tag"), 1],
                                    vec![sym("!="), sym("workers"), 0],
                                    vec![
                                        sym("=="),
                                        vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_nworkers"]], 0],
                                        1
                                    ],
                                    vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("workers")], 176], 0]
                                ],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("rh"),
                                            sym("i64"),
                                            vec![sym("call"), "rt_acr_reactor_rehome", sym("sp"), sym("fd"), sym("hp"), sym("cell"), 0, 0]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), sym("rh"), 0],
                                        vec![
                                            sym("progn"),
                                            vec![sym("call-void"), "rt_spin_unlock", sym("sp")],
                                            vec![
                                                sym("if"),
                                                vec![sym("=="), sym("rh"), 3],
                                                vec![sym("call-void"), "rt_acr_uring_retire", sym("sp")],
                                                vec![sym("set!"), sym("moves"), vec![sym("+"), sym("moves"), 1]]
                                            ],
                                            vec![sym("continue")]
                                        ]
                                    ]
                                ]
                            ],
                            vec![sym("ret"), sym("sp")]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("want"),
                                sym("i64"),
                                vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cw")], 72], 1]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("want"), sym("tag")],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("if"),
                                    vec![sym("!="), sym("cell"), sym("tag")],
                                    vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("hp")], 0, sym("tag")]
                                ],
                                vec![sym("ret"), sym("sp")]
                            ]
                        ],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("rh"),
                                    sym("i64"),
                                    vec![
                                        sym("call"),
                                        "rt_acr_reactor_rehome",
                                        sym("sp"),
                                        sym("fd"),
                                        sym("hp"),
                                        sym("cell"),
                                        sym("want"),
                                        vec![sym("if"), vec![sym("=="), sym("persist"), 2], 1, 0]
                                    ]
                                ]
                            ],
                            vec![sym("if"), vec![sym("=="), sym("rh"), 0], vec![sym("ret"), sym("sp")]],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("rh"), 3],
                                vec![
                                    sym("progn"),
                                    vec![sym("call-void"), "rt_spin_unlock", sym("sp")],
                                    vec![sym("call-void"), "rt_acr_uring_retire", sym("sp")],
                                    vec![sym("continue")]
                                ]
                            ],
                            vec![
                                sym("set!"),
                                sym("moves"),
                                vec![sym("if"), vec![sym("=="), sym("rh"), 2], 2, vec![sym("+"), sym("moves"), 1]]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        vec![sym("call-void"), "rt_spin_unlock", sym("sp")]
    ]]], vec![sym("ret"), 0]]]
}

/// Emit epoll event packing and the indexed deadline min-heap.
// local
fn xa_acr_reactor_core_heap_routines() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_acr_reactor_pack_ev",
            vec![
                vec![sym("ev_ptr"), sym("i64")],
                vec![sym("ev_mask"), sym("i64")],
                vec![sym("data_val"), sym("i64")]
            ],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("store"),
                sym("i32"),
                vec![sym("i64->ptr"), sym("ev_ptr")],
                0,
                vec![sym("trunc"), sym("i32"), sym("ev_mask")]
            ],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("arch-id")], 0],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("ev_ptr")], 4, sym("data_val")],
                vec![
                    sym("progn"),
                    vec![
                        sym("store"),
                        sym("i32"),
                        vec![sym("i64->ptr"), sym("ev_ptr")],
                        4,
                        vec![sym("trunc"), sym("i32"), 0]
                    ],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("ev_ptr")], 8, sym("data_val")]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_reactor_fdwt_ptr",
            vec![vec![sym("fd"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("or"), vec![sym("<"), sym("fd"), 0], vec![sym(">="), sym("fd"), 1048576]],
                vec![sym("ret"), 0]
            ],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("tbl"),
                        sym("i64"),
                        vec![
                            sym("load-acq"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_reactor_fdst"]],
                            0
                        ]
                    ]
                ],
                vec![sym("if"), vec![sym("=="), sym("tbl"), 0], vec![sym("ret"), 0]],
                vec![sym("ret"), vec![sym("+"), vec![sym("+"), sym("tbl"), 8], vec![sym("shl"), sym("fd"), 6]]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_reactor_heap_place",
            vec![
                vec![sym("hp"), sym("i64")],
                vec![sym("i"), sym("i64")],
                vec![sym("dl"), sym("i64")],
                vec![sym("w"), sym("i64")]
            ],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("e"), sym("i64"), vec![sym("+"), sym("hp"), vec![sym("shl"), sym("i"), 4]]]],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("e")], 0, sym("dl")],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("e")], 8, sym("w")],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 88, vec![sym("+"), sym("i"), 1]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_reactor_heap_up",
            vec![
                vec![sym("hp"), sym("i64")],
                vec![sym("i0"), sym("i64")],
                vec![sym("dl"), sym("i64")],
                vec![sym("w"), sym("i64")]
            ],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("i"), sym("i64"), sym("i0")]],
                vec![
                    sym("while"),
                    vec![sym(">"), sym("i"), 0],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("p"), sym("i64"), vec![sym("shr"), vec![sym("-"), sym("i"), 1], 1]],
                            vec![sym("pe"), sym("i64"), vec![sym("+"), sym("hp"), vec![sym("shl"), sym("p"), 4]]],
                            vec![sym("pdl"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pe")], 0]]
                        ],
                        vec![sym("if"), vec![sym("<="), sym("pdl"), sym("dl")], vec![sym("break")]],
                        vec![
                            sym("call-void"),
                            "rt_acr_reactor_heap_place",
                            sym("hp"),
                            sym("i"),
                            sym("pdl"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pe")], 8]
                        ],
                        vec![sym("set!"), sym("i"), sym("p")]
                    ]
                ],
                vec![sym("call-void"), "rt_acr_reactor_heap_place", sym("hp"), sym("i"), sym("dl"), sym("w")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_reactor_heap_down",
            vec![
                vec![sym("hp"), sym("i64")],
                vec![sym("n"), sym("i64")],
                vec![sym("i0"), sym("i64")],
                vec![sym("dl"), sym("i64")],
                vec![sym("w"), sym("i64")]
            ],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("i"), sym("i64"), sym("i0")]],
                vec![
                    sym("while"),
                    vec![sym("=="), 1, 1],
                    vec![
                        sym("let"),
                        vec![vec![sym("c"), sym("i64"), vec![sym("+"), vec![sym("shl"), sym("i"), 1], 1]]],
                        vec![sym("if"), vec![sym(">="), sym("c"), sym("n")], vec![sym("break")]],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("cdl"),
                                    sym("i64"),
                                    vec![
                                        sym("load"),
                                        sym("i64"),
                                        vec![sym("i64->ptr"), vec![sym("+"), sym("hp"), vec![sym("shl"), sym("c"), 4]]],
                                        0
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("<"), vec![sym("+"), sym("c"), 1], sym("n")],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("rdl"),
                                            sym("i64"),
                                            vec![
                                                sym("load"),
                                                sym("i64"),
                                                vec![sym("i64->ptr"), vec![sym("+"), sym("hp"), vec![sym("shl"), vec![sym("+"), sym("c"), 1], 4]]],
                                                0
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("<"), sym("rdl"), sym("cdl")],
                                        vec![
                                            sym("progn"),
                                            vec![sym("set!"), sym("c"), vec![sym("+"), sym("c"), 1]],
                                            vec![sym("set!"), sym("cdl"), sym("rdl")]
                                        ]
                                    ]
                                ]
                            ],
                            vec![sym("if"), vec![sym("<="), sym("dl"), sym("cdl")], vec![sym("break")]],
                            vec![
                                sym("call-void"),
                                "rt_acr_reactor_heap_place",
                                sym("hp"),
                                sym("i"),
                                sym("cdl"),
                                vec![
                                    sym("load"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), vec![sym("+"), sym("hp"), vec![sym("shl"), sym("c"), 4]]],
                                    8
                                ]
                            ],
                            vec![sym("set!"), sym("i"), sym("c")]
                        ]
                    ]
                ],
                vec![sym("call-void"), "rt_acr_reactor_heap_place", sym("hp"), sym("i"), sym("dl"), sym("w")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_reactor_heap_push",
            vec![vec![sym("sb"), sym("i64")], vec![sym("w"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("n"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 104]],
                    vec![sym("cap"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 112]],
                    vec![sym("hp"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 96]]
                ],
                vec![
                    sym("if"),
                    vec![sym(">="), sym("n"), sym("cap")],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("ncap"),
                                sym("i64"),
                                vec![sym("if"), vec![sym("=="), sym("cap"), 0], 256, vec![sym("shl"), sym("cap"), 1]]
                            ]
                        ],
                        vec![sym("if"), vec![sym(">"), sym("ncap"), 268435456], vec![sym("ret"), -12]],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("nb"),
                                    sym("i64"),
                                    vec![sym("sys"), sym("mmap"), 0, vec![sym("shl"), sym("ncap"), 4], 3, 34, -1, 0]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("or"), vec![sym("<="), sym("nb"), 0], vec![sym("u>"), sym("nb"), -4096]],
                                vec![sym("ret"), -12]
                            ],
                            vec![
                                sym("if"),
                                vec![sym(">"), sym("n"), 0],
                                vec![
                                    sym("memcpy"),
                                    vec![sym("i64->ptr"), sym("nb")],
                                    vec![sym("i64->ptr"), sym("hp")],
                                    vec![sym("shl"), sym("n"), 4]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("hp"), 0],
                                vec![sym("sys-void"), sym("munmap"), sym("hp"), vec![sym("shl"), sym("cap"), 4]]
                            ],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 96, sym("nb")],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 112, sym("ncap")],
                            vec![sym("set!"), sym("hp"), sym("nb")]
                        ]
                    ]
                ],
                vec![
                    sym("store-rel"),
                    sym("i64"),
                    vec![sym("i64->ptr"), sym("sb")],
                    104,
                    vec![sym("+"), sym("n"), 1]
                ],
                vec![
                    sym("call-void"),
                    "rt_acr_reactor_heap_up",
                    sym("hp"),
                    sym("n"),
                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 32],
                    sym("w")
                ],
                vec![sym("ret"), 0]
            ]
        ]
    ]
}

/// Emit heap removal, waiter link/unlink and one-shot rearm or delete.
// local
fn xa_acr_reactor_core_link_routines() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_acr_reactor_heap_remove",
            vec![vec![sym("sb"), sym("i64")], vec![sym("w"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("hi"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 88]],
                    vec![sym("cnt"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 104]],
                    vec![sym("hp"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 96]]
                ],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 88, 0],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("<="), sym("hi"), 0], vec![sym(">"), sym("hi"), sym("cnt")]],
                    vec![sym("ret")]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("!="),
                        vec![
                            sym("load"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("+"), sym("hp"), vec![sym("shl"), vec![sym("-"), sym("hi"), 1], 4]]],
                            8
                        ],
                        sym("w")
                    ],
                    vec![sym("ret")]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("i"), sym("i64"), vec![sym("-"), sym("hi"), 1]],
                        vec![sym("n"), sym("i64"), vec![sym("-"), sym("cnt"), 1]]
                    ],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 104, sym("n")],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("n"), 0],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("hint"),
                                    sym("i64"),
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 64], 0],
                                        32,
                                        40
                                    ]
                                ]
                            ],
                            vec![
                                sym("store-rel"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("+"), sym("sb"), sym("hint")]],
                                0,
                                0
                            ]
                        ]
                    ],
                    vec![sym("if"), vec![sym("=="), sym("i"), sym("n")], vec![sym("ret")]],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("le"), sym("i64"), vec![sym("+"), sym("hp"), vec![sym("shl"), sym("n"), 4]]],
                            vec![sym("ldl"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("le")], 0]],
                            vec![sym("lw"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("le")], 8]]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym(">"), sym("i"), 0],
                                vec![
                                    sym("<"),
                                    sym("ldl"),
                                    vec![
                                        sym("load"),
                                        sym("i64"),
                                        vec![
                                            sym("i64->ptr"),
                                            vec![sym("+"), sym("hp"), vec![sym("shl"), vec![sym("shr"), vec![sym("-"), sym("i"), 1], 1], 4]]
                                        ],
                                        0
                                    ]
                                ]
                            ],
                            vec![sym("call-void"), "rt_acr_reactor_heap_up", sym("hp"), sym("i"), sym("ldl"), sym("lw")],
                            vec![
                                sym("call-void"),
                                "rt_acr_reactor_heap_down",
                                sym("hp"),
                                sym("n"),
                                sym("i"),
                                sym("ldl"),
                                sym("lw")
                            ]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_reactor_link_locked",
            vec![vec![sym("whd"), sym("i64")], vec![sym("w"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("old_hd"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("whd")], 0]]],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 0, sym("old_hd")],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 8, 0],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("old_hd"), 0],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("old_hd")], 8, sym("w")]
                ],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("whd")], 0, sym("w")],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 120, 0],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 128, 0],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("wfd"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 16]],
                        vec![
                            sym("fdst"),
                            sym("i64"),
                            vec![
                                sym("if"),
                                vec![sym("u<"), sym("wfd"), 1048576],
                                vec![
                                    sym("load-acq"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_reactor_fdst"]],
                                    0
                                ],
                                0
                            ]
                        ],
                        vec![
                            sym("wp"),
                            sym("i64"),
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("fdst"), 0],
                                vec![sym("+"), vec![sym("+"), sym("fdst"), 8], vec![sym("shl"), sym("wfd"), 6]],
                                0
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("wp"), 0],
                        vec![
                            sym("let"),
                            vec![vec![sym("fh"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wp")], 0]]],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 120, sym("fh")],
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("fh"), 0],
                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("fh")], 128, sym("w")]
                            ],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("wp")], 0, sym("w")]
                        ]
                    ]
                ]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("sb"), sym("i64"), vec![sym("-"), sym("whd"), 24]],
                    vec![sym("owner"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 64]]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("owner"), 0],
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
                            vec![
                                sym("and"),
                                vec![sym("!="), sym("cw"), 0],
                                vec![
                                    sym("=="),
                                    vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cw")], 72], 1],
                                    sym("owner")
                                ]
                            ],
                            vec![
                                sym("store-rel"),
                                sym("i64"),
                                vec![sym("i64->ptr"), sym("sb")],
                                32,
                                vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 32], 1]
                            ],
                            vec![sym("xadd"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 32, 1]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_reactor_unlink_locked",
            vec![vec![sym("whd"), sym("i64")], vec![sym("w"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 88], 0],
                vec![sym("call-void"), "rt_acr_reactor_heap_remove", vec![sym("-"), sym("whd"), 24], sym("w")]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("nxt"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 0]],
                    vec![sym("prv"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 8]],
                    vec![sym("wfd"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 16]],
                    vec![
                        sym("fdst"),
                        sym("i64"),
                        vec![
                            sym("if"),
                            vec![sym("u<"), sym("wfd"), 1048576],
                            vec![
                                sym("load-acq"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_reactor_fdst"]],
                                0
                            ],
                            0
                        ]
                    ],
                    vec![
                        sym("wp"),
                        sym("i64"),
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("fdst"), 0],
                            vec![sym("+"), vec![sym("+"), sym("fdst"), 8], vec![sym("shl"), sym("wfd"), 6]],
                            0
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("prv"), 0],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("prv")], 0, sym("nxt")],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("whd")], 0, sym("nxt")]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("nxt"), 0],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("nxt")], 8, sym("prv")]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("wp"), 0],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("fn"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 120]],
                            vec![sym("fp"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 128]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("fp"), 0],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("fp")], 120, sym("fn")],
                            vec![
                                sym("if"),
                                vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wp")], 0], sym("w")],
                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("wp")], 0, sym("fn")]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("fn"), 0],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("fn")], 128, sym("fp")]
                        ]
                    ]
                ],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 0, 0],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 8, 0],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 120, 0],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 128, 0],
                vec![
                    sym("let"),
                    vec![vec![sym("sb"), sym("i64"), vec![sym("-"), sym("whd"), 24]]],
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 64], 0],
                        vec![
                            sym("let"),
                            vec![
                                vec![sym("ring"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 48]],
                                vec![
                                    sym("remaining"),
                                    sym("i64"),
                                    vec![sym("-"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 32], 1]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("ring"), 0],
                                vec![
                                    sym("progn"),
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ring")], 280], sym("w")],
                                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("ring")], 280, sym("nxt")]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 112], 6],
                                        vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("ring")], 4200, 1]
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("remaining"), 0],
                                vec![
                                    sym("progn"),
                                    vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 80, 0],
                                    vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 40, 0]
                                ]
                            ],
                            vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 32, sym("remaining")]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_reactor_fd_iter",
            vec![vec![sym("whd"), sym("i64")], vec![sym("fd"), sym("i64")]],
            sym("->"),
            vec![sym("i64"), sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("wp"), sym("i64"), vec![sym("call"), "rt_acr_reactor_fdwt_ptr", sym("fd")]]],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("wp"), 0],
                    vec![sym("ret"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("whd")], 0], 0]
                ],
                vec![sym("ret"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wp")], 0], 120]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_reactor_rearm_or_del_locked",
            vec![vec![sym("whd"), sym("i64")], vec![sym("epfd"), sym("i64")], vec![sym("fd"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![sym("if"), vec![sym("<"), sym("fd"), 0], vec![sym("ret")]],
            vec![
                sym("let-mv"),
                vec![vec![sym("c0"), sym("i64")], vec![sym("noff"), sym("i64")]],
                vec![sym("call"), "rt_acr_reactor_fd_iter", sym("whd"), sym("fd")],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("cur"), sym("i64"), sym("c0")],
                        vec![sym("mask"), sym("i64"), 0],
                        vec![sym("rep"), sym("i64"), 0]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("!="), sym("cur"), 0],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 16], sym("fd")],
                                vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 112], 0]
                            ],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("set!"),
                                    sym("mask"),
                                    vec![sym("or"), sym("mask"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 24]]
                                ],
                                vec![sym("if"), vec![sym("=="), sym("rep"), 0], vec![sym("set!"), sym("rep"), sym("cur")]]
                            ]
                        ],
                        vec![
                            sym("set!"),
                            sym("cur"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("cur"), sym("noff")]], 0]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("rep"), 0],
                        vec![sym("call"), "rt_acr_sys_epoll_ctl", sym("epfd"), 2, sym("fd"), 0],
                        vec![
                            sym("let"),
                            vec![vec![sym("ev_i"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 16]]]],
                            vec![
                                sym("call-void"),
                                "rt_acr_reactor_pack_ev",
                                sym("ev_i"),
                                vec![sym("or"), sym("mask"), 1073741824],
                                vec![
                                    sym("or"),
                                    vec![sym("shl"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("rep")], 136], 32],
                                    vec![sym("+"), sym("fd"), 1]
                                ]
                            ],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("rc"),
                                        sym("i64"),
                                        vec![sym("call"), "rt_acr_sys_epoll_ctl", sym("epfd"), 3, sym("fd"), sym("ev_i")]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("rc"), -2],
                                    vec![sym("call"), "rt_acr_sys_epoll_ctl", sym("epfd"), 1, sym("fd"), sym("ev_i")]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// Emit fd state/epoch pointers, edge-trigger checks, wake lists and the timed epoll wait.
// local
fn xa_acr_reactor_core_fdst_routines() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_acr_reactor_fdst_ptr",
            vec![vec![sym("fd"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("or"), vec![sym("<"), sym("fd"), 0], vec![sym(">="), sym("fd"), 1048576]],
                vec![sym("ret"), 0]
            ],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("tbl"),
                        sym("i64"),
                        vec![
                            sym("load-acq"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_reactor_fdst"]],
                            0
                        ]
                    ]
                ],
                vec![sym("if"), vec![sym("=="), sym("tbl"), 0], vec![sym("ret"), 0]],
                vec![sym("ret"), vec![sym("+"), sym("tbl"), vec![sym("shl"), sym("fd"), 6]]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_reactor_fdep_ptr",
            vec![vec![sym("fd"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("or"), vec![sym("<"), sym("fd"), 0], vec![sym(">="), sym("fd"), 1048576]],
                vec![sym("ret"), 0]
            ],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("tbl"),
                        sym("i64"),
                        vec![
                            sym("load-acq"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_reactor_fdst"]],
                            0
                        ]
                    ]
                ],
                vec![sym("if"), vec![sym("=="), sym("tbl"), 0], vec![sym("ret"), 0]],
                vec![sym("ret"), vec![sym("+"), vec![sym("+"), sym("tbl"), 4], vec![sym("shl"), sym("fd"), 6]]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_reactor_fd_et_locked",
            vec![vec![sym("fd"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("sp"), sym("i64"), vec![sym("call"), "rt_acr_reactor_fdst_ptr", sym("fd")]]],
                vec![sym("if"), vec![sym("=="), sym("sp"), 0], vec![sym("ret"), 0]],
                vec![
                    sym("ret"),
                    vec![
                        sym("if"),
                        vec![
                            sym("!="),
                            vec![
                                sym("and"),
                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("sp")], 0]],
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
        vec![
            sym("routine"),
            "rt_acr_reactor_wake_list",
            vec![vec![sym("wake_head"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("cur"), sym("i64"), sym("wake_head")]],
                vec![
                    sym("while"),
                    vec![sym("!="), sym("cur"), 0],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("nxt"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 0]],
                            vec![sym("act"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 40]]
                        ],
                        vec![sym("xadd"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 208, 1],
                        vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 56, 1],
                        vec![sym("call-void"), "rt_acr_wake_from_io", sym("act")],
                        vec![sym("call-void"), "rt_acr_desc_release", sym("act")],
                        vec![sym("set!"), sym("cur"), sym("nxt")]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_reactor_timeout_ns",
            vec![vec![sym("dl"), sym("i64")], vec![sym("now"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("if"), vec![sym("=="), sym("dl"), 0], vec![sym("ret"), -1]],
            vec![
                sym("if"),
                vec![sym("or"), vec![sym("<"), sym("now"), 0], vec![sym("<="), sym("dl"), sym("now")]],
                vec![sym("ret"), 0]
            ],
            vec![
                sym("let"),
                vec![vec![sym("d"), sym("i64"), vec![sym("-"), sym("dl"), sym("now")]]],
                vec![sym("ret"), vec![sym("if"), vec![sym(">="), sym("d"), 1000000000], 1000000000, sym("d")]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_reactor_epoll_wait",
            vec![
                vec![sym("epfd"), sym("i64")],
                vec![sym("buf"), sym("i64")],
                vec![sym("ns"), sym("i64")],
                vec![sym("ts"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![
                    sym("android"),
                    vec![
                        sym("if"),
                        vec![sym("<="), sym("ns"), 0],
                        vec![sym("tailcall"), "rt_acr_sys_epoll_pwait", sym("epfd"), sym("buf"), 64, sym("ns"), 0, 8]
                    ],
                    vec![
                        sym("tailcall"),
                        "rt_acr_sys_epoll_pwait",
                        sym("epfd"),
                        sym("buf"),
                        64,
                        vec![sym("sdiv"), vec![sym("+"), sym("ns"), 999999], 1000000],
                        0,
                        8
                    ]
                ],
                vec![
                    sym("portable"),
                    vec![
                        sym("if"),
                        vec![sym("<="), sym("ns"), 0],
                        vec![sym("tailcall"), "rt_acr_sys_epoll_pwait", sym("epfd"), sym("buf"), 64, sym("ns"), 0, 8]
                    ],
                    vec![
                        sym("if"),
                        vec![sym(">="), sym("ns"), 10000000],
                        vec![
                            sym("tailcall"),
                            "rt_acr_sys_epoll_pwait",
                            sym("epfd"),
                            sym("buf"),
                            64,
                            vec![sym("sdiv"), vec![sym("+"), sym("ns"), 999999], 1000000],
                            0,
                            8
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("disabled"), sym("i64"), vec![sym("sym-addr"), "acr_reactor_no_pwait2"]]],
                        vec![
                            sym("if"),
                            vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("disabled")], 0], 0],
                            vec![
                                sym("let"),
                                vec![vec![sym("sec"), sym("i64"), vec![sym("if"), vec![sym(">="), sym("ns"), 1000000000], 1, 0]]],
                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("ts")], 0, sym("sec")],
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), sym("ts")],
                                    8,
                                    vec![sym("-"), sym("ns"), vec![sym("*"), sym("sec"), 1000000000]]
                                ],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("rc"),
                                            sym("i64"),
                                            vec![sym("call"), "rt_acr_sys_epoll_pwait2", sym("epfd"), sym("buf"), 64, sym("ts"), 0, 8]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![
                                            sym("and"),
                                            vec![sym("!="), sym("rc"), -38],
                                            vec![sym("!="), sym("rc"), -1],
                                            vec![sym("!="), sym("rc"), -13]
                                        ],
                                        vec![sym("ret"), sym("rc")]
                                    ],
                                    vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("disabled")], 0, 1]
                                ]
                            ]
                        ]
                    ],
                    vec![
                        sym("tailcall"),
                        "rt_acr_sys_epoll_pwait",
                        sym("epfd"),
                        sym("buf"),
                        64,
                        vec![sym("sdiv"), vec![sym("+"), sym("ns"), 999999], 1000000],
                        0,
                        8
                    ]
                ]
            ]
        ]
    ]
}

/// Emit bounded hit-adaptive active-worker epoll micro-recheck before OS sleep.
// local
fn xa_acr_reactor_core_repoll_routines() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_acr_reactor_epoll_repoll",
            vec![
                vec![sym("w"), sym("i64")],
                vec![sym("epfd"), sym("i64")],
                vec![sym("ev_buf"), sym("i64")],
                vec![sym("self_act"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("stc"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 48]],
                    vec![
                        sym("bud"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("stc"), 128088]], 0]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("<="), sym("bud"), 0],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("pc"),
                                sym("i64"),
                                vec![
                                    sym("+"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("stc"), 128096]], 0],
                                    1
                                ]
                            ]
                        ],
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("+"), sym("stc"), 128096]],
                            0,
                            sym("pc")
                        ],
                        vec![sym("if"), vec![sym("!="), vec![sym("and"), sym("pc"), 15], 0], vec![sym("ret"), 0]],
                        vec![sym("set!"), sym("bud"), 1]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("r"), sym("i64"), 0]],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("r"), sym("bud")],
                        vec![
                            sym("impl"),
                            vec![
                                sym("acr-lib"),
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("!="),
                                        vec![
                                            sym("load-acq"),
                                            sym("i64"),
                                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_lib_stopping"]],
                                            0
                                        ],
                                        0
                                    ],
                                    vec![sym("ret"), 0]
                                ]
                            ]
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("s"), sym("i64"), 0]],
                            vec![
                                sym("while"),
                                vec![sym("<"), sym("s"), 24],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("or"),
                                        vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 8], 0],
                                        vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 80], 0],
                                        vec![
                                            sym("!="),
                                            vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("stc"), 130304]], 0],
                                            0
                                        ],
                                        vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("self_act")], 216], 0],
                                        vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("self_act")], 192], 2]
                                    ],
                                    vec![sym("ret"), 0]
                                ],
                                vec![sym("spin-hint")],
                                vec![sym("spin-hint")],
                                vec![sym("spin-hint")],
                                vec![sym("spin-hint")],
                                vec![sym("set!"), sym("s"), vec![sym("+"), sym("s"), 4]]
                            ]
                        ],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("n"),
                                    sym("i64"),
                                    vec![sym("call"), "rt_acr_sys_epoll_pwait", sym("epfd"), sym("ev_buf"), 64, 0, 0, 8]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym(">"), sym("n"), 0],
                                vec![
                                    sym("progn"),
                                    vec![
                                        sym("store"),
                                        sym("i64"),
                                        vec![sym("i64->ptr"), vec![sym("+"), sym("stc"), 128088]],
                                        0,
                                        vec![sym("if"), vec![sym("<"), sym("bud"), 3], vec![sym("+"), sym("bud"), 1], 3]
                                    ],
                                    vec![sym("ret"), sym("n")]
                                ]
                            ],
                            vec![sym("if"), vec![sym("<"), sym("n"), 0], vec![sym("ret"), sym("n")]]
                        ],
                        vec![sym("set!"), sym("r"), vec![sym("+"), sym("r"), 1]]
                    ]
                ],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("stc"), 128088]], 0, 0],
                vec![sym("ret"), 0]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_reactor_arm_rel_idle",
            vec![
                vec![sym("w"), sym("i64")],
                vec![sym("sh"), sym("i64")],
                vec![sym("stc"), sym("i64")],
                vec![sym("is_own"), sym("i64")],
                vec![sym("take_first"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("now2"), sym("i64"), vec![sym("call"), "rt_acr_now_ns"]]],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym("!="), sym("is_own"), 0],
                        vec![sym(">"), sym("now2"), 0],
                        vec![
                            sym(">"),
                            sym("now2"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("stc"), 126464]], 0]
                        ]
                    ],
                    vec![
                        sym("store"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("+"), sym("stc"), 126464]],
                        0,
                        sym("now2")
                    ]
                ],
                vec![sym("call-void"), "rt_spin_lock", sym("sh")],
                vec![
                    sym("let-mv"),
                    vec![vec![sym("_nx"), sym("i64")], vec![sym("wake"), sym("i64")]],
                    vec![
                        sym("call"),
                        "rt_acr_reactor_expire_locked",
                        sym("sh"),
                        vec![sym("if"), vec![sym("<"), sym("now2"), 0], 9223372036854775807, sym("now2")],
                        0
                    ],
                    vec![sym("call-void"), "rt_spin_unlock", sym("sh")],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("is_own"), 0],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("stc"), 127512]], 0, 0]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("wake"), 0],
                        vec![
                            sym("ret"),
                            vec![sym("call"), "rt_acr_wake_batch_on_worker", sym("w"), sym("wake"), sym("take_first")]
                        ]
                    ],
                    vec![sym("ret"), 0]
                ]
            ]
        ]
    ]
}

/// Emit shard polling and the stalled-peer probe.
// local
fn xa_acr_reactor_core_poll_routines() -> Val {
    vec![vec![sym("routine"), "rt_acr_reactor_poll_shard_ex", vec![
        vec![sym("w"), sym("i64")],
        vec![sym("sid"), sym("i64")],
        vec![sym("blocking"), sym("i64")],
        vec![sym("timer_dl"), sym("i64")],
        vec![sym("take_first"), sym("i64")],
        vec![sym("out_act"), sym("i64")]
    ], sym("->"), None, vec![sym("attrs"), sym("noguard")], vec![sym("let"), vec![
        vec![
            sym("shs"),
            sym("i64"),
            vec![
                sym("load-acq"),
                sym("i64"),
                vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_reactor_wshards"]],
                0
            ]
        ]
    ], vec![sym("if"), vec![sym("=="), sym("shs"), 0], vec![sym("ret")]], vec![sym("let"), vec![
        vec![
            sym("nsh"),
            sym("i64"),
            vec![
                sym("load-acq"),
                sym("i64"),
                vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_reactor_nwshards"]],
                0
            ]
        ]
    ], vec![
        sym("if"),
        vec![sym("or"), vec![sym("<"), sym("sid"), 0], vec![sym(">="), sym("sid"), sym("nsh")]],
        vec![sym("ret")]
    ], vec![sym("let"), vec![vec![sym("sh"), sym("i64"), vec![sym("+"), sym("shs"), vec![sym("shl"), sym("sid"), 7]]]], vec![
        sym("if"),
        vec![
            sym("and"),
            vec![sym("<="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("sh")], 32], 0],
            vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("sh")], 48], 0]
        ],
        vec![sym("ret")]
    ], vec![
        sym("let"),
        vec![vec![sym("held"), sym("i64"), 0]],
        vec![
            sym("while"),
            vec![sym("=="), sym("held"), 0],
            vec![
                sym("let-mv"),
                vec![vec![sym("_old"), sym("i64")], vec![sym("ok"), sym("b1")]],
                vec![sym("cas"), sym("i64"), vec![sym("i64->ptr"), sym("sh")], 88, 0, 1],
                vec![
                    sym("if"),
                    sym("ok"),
                    vec![sym("set!"), sym("held"), 1],
                    vec![sym("if"), vec![sym("=="), sym("blocking"), 0], vec![sym("ret")], vec![sym("spin-hint")]]
                ]
            ]
        ]
    ], vec![
        sym("let*"),
        vec![
            vec![sym("first_act"), sym("i64"), 0],
            vec![
                sym("ndl"),
                sym("i64"),
                vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("sh")], 40]
            ],
            vec![
                sym("is_own"),
                sym("i64"),
                vec![
                    sym("if"),
                    vec![sym("=="), sym("sid"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 72]],
                    1,
                    0
                ]
            ],
            vec![sym("stc"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 48]],
            vec![
                sym("def_rel"),
                sym("i64"),
                vec![
                    sym("if"),
                    vec![
                        sym("!="),
                        vec![sym("and"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("sh")], 80], 2],
                        0
                    ],
                    1,
                    0
                ]
            ],
            vec![
                sym("need_clk"),
                sym("i64"),
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), sym("ndl"), 0],
                        vec![
                            sym("and"),
                            vec![sym("!="), sym("blocking"), 0],
                            vec![sym("or"), vec![sym(">"), sym("timer_dl"), 0], vec![sym("!="), sym("def_rel"), 0]]
                        ],
                        vec![sym("and"), vec![sym("!="), sym("def_rel"), 0], vec![sym("=="), sym("is_own"), 0]]
                    ],
                    1,
                    0
                ]
            ],
            vec![sym("now"), sym("i64"), 0],
            vec![sym("arm_now"), sym("i64"), 0],
            vec![sym("ns"), sym("i64"), 0],
            vec![sym("do_wait"), sym("i64"), 1]
        ],
        vec![
            sym("if"),
            vec![
                sym("and"),
                vec![sym("=="), sym("need_clk"), 0],
                vec![sym("!="), sym("def_rel"), 0],
                vec![sym("!="), sym("is_own"), 0]
            ],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("pc_d"),
                        sym("i64"),
                        vec![
                            sym("+"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("stc"), 128104]], 0],
                            1
                        ]
                    ]
                ],
                vec![
                    sym("store"),
                    sym("i64"),
                    vec![sym("i64->ptr"), vec![sym("+"), sym("stc"), 128104]],
                    0,
                    sym("pc_d")
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("=="), vec![sym("and"), sym("pc_d"), 3], 0],
                        vec![
                            sym("<="),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("stc"), 127512]], 0],
                            1
                        ]
                    ],
                    vec![sym("set!"), sym("need_clk"), 1]
                ]
            ]
        ],
        vec![
            sym("if"),
            vec![sym("!="), sym("need_clk"), 0],
            vec![sym("set!"), sym("now"), vec![sym("call"), "rt_acr_now_ns"]]
        ],
        vec![
            sym("if"),
            vec![sym("!="), sym("is_own"), 0],
            vec![
                sym("progn"),
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym(">"), sym("now"), 0],
                        vec![
                            sym(">"),
                            sym("now"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("stc"), 126464]], 0]
                        ]
                    ],
                    vec![
                        sym("store"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("+"), sym("stc"), 126464]],
                        0,
                        sym("now")
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("def_rel"), 0],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("stc"), 127512]], 0, 0],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("need_clk"), 0],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("t0"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("stc"), 127512]], 0]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("<="), sym("t0"), 1],
                                vec![
                                    sym("if"),
                                    vec![sym(">"), sym("now"), 0],
                                    vec![
                                        sym("store"),
                                        sym("i64"),
                                        vec![sym("i64->ptr"), vec![sym("+"), sym("stc"), 127512]],
                                        0,
                                        sym("now")
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("or"),
                                        vec![sym("<"), sym("now"), sym("t0")],
                                        vec![sym(">="), vec![sym("-"), sym("now"), sym("t0")], 12000000]
                                    ],
                                    vec![sym("set!"), sym("arm_now"), 1]
                                ]
                            ]
                        ]
                    ]
                ]
            ],
            vec![
                sym("if"),
                vec![sym("and"), vec![sym("!="), sym("def_rel"), 0], vec![sym("=="), sym("blocking"), 0]],
                vec![sym("set!"), sym("arm_now"), 1]
            ]
        ],
        vec![
            sym("while"),
            vec![
                sym("or"),
                vec![sym("!="), sym("arm_now"), 0],
                vec![
                    sym("and"),
                    vec![sym("!="), sym("ndl"), 0],
                    vec![sym("or"), vec![sym("<"), sym("now"), 0], vec![sym(">="), sym("now"), sym("ndl")]]
                ]
            ],
            vec![sym("set!"), sym("arm_now"), 0],
            vec![sym("call-void"), "rt_spin_lock", sym("sh")],
            vec![
                sym("let-mv"),
                vec![vec![sym("next"), sym("i64")], vec![sym("wake"), sym("i64")]],
                vec![
                    sym("call"),
                    "rt_acr_reactor_expire_locked",
                    sym("sh"),
                    vec![sym("if"), vec![sym("<"), sym("now"), 0], 9223372036854775807, sym("now")],
                    0
                ],
                vec![sym("call-void"), "rt_spin_unlock", sym("sh")],
                vec![sym("set!"), sym("ndl"), sym("next")],
                vec![sym("set!"), sym("def_rel"), 0],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("is_own"), 0],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("stc"), 127512]], 0, 0]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("wake"), 0],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("first"),
                                sym("i64"),
                                vec![
                                    sym("call"),
                                    "rt_acr_wake_batch_on_worker",
                                    sym("w"),
                                    sym("wake"),
                                    vec![sym("if"), vec![sym("=="), sym("first_act"), 0], sym("take_first"), 0]
                                ]
                            ]
                        ],
                        vec![sym("if"), vec![sym("!="), sym("first"), 0], vec![sym("set!"), sym("first_act"), sym("first")]]
                    ]
                ]
            ]
        ],
        vec![
            sym("if"),
            vec![
                sym("and"),
                vec![sym("=="), sym("first_act"), 0],
                vec![sym("!="), sym("do_wait"), 0],
                vec![sym("!="), sym("blocking"), 0]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("cap_rel"),
                        sym("i64"),
                        vec![
                            sym("if"),
                            vec![sym("and"), vec![sym("!="), sym("def_rel"), 0], vec![sym(">"), sym("now"), 0]],
                            vec![sym("+"), sym("now"), 2000000],
                            0
                        ]
                    ],
                    vec![
                        sym("eff_ndl"),
                        sym("i64"),
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("!="), sym("cap_rel"), 0],
                                vec![sym("or"), vec![sym("=="), sym("ndl"), 0], vec![sym("<"), sym("cap_rel"), sym("ndl")]]
                            ],
                            sym("cap_rel"),
                            sym("ndl")
                        ]
                    ],
                    vec![
                        sym("early"),
                        sym("i64"),
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym(">"), sym("timer_dl"), 0],
                                vec![sym("or"), vec![sym("=="), sym("eff_ndl"), 0], vec![sym("<"), sym("timer_dl"), sym("eff_ndl")]]
                            ],
                            sym("timer_dl"),
                            sym("eff_ndl")
                        ]
                    ]
                ],
                vec![
                    sym("set!"),
                    sym("ns"),
                    vec![sym("call"), "rt_acr_reactor_timeout_ns", sym("early"), sym("now")]
                ],
                vec![
                    sym("xchg"),
                    sym("i64"),
                    vec![sym("i64->ptr"), sym("sh")],
                    72,
                    vec![
                        sym("if"),
                        vec![sym("<"), sym("ns"), 0],
                        0,
                        vec![
                            sym("+"),
                            sym("now"),
                            vec![sym("*"), vec![sym("sdiv"), vec![sym("+"), sym("ns"), 999999], 1000000], 1000000]
                        ]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("ndl2"),
                            sym("i64"),
                            vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("sh")], 40]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("and"),
                            vec![sym("!="), sym("ndl2"), 0],
                            vec![sym("or"), vec![sym("=="), sym("early"), 0], vec![sym("<"), sym("ndl2"), sym("early")]]
                        ],
                        vec![
                            sym("progn"),
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("now"), 0],
                                vec![sym("set!"), sym("now"), vec![sym("call"), "rt_acr_now_ns"]]
                            ],
                            vec![
                                sym("set!"),
                                sym("ns"),
                                vec![sym("call"), "rt_acr_reactor_timeout_ns", sym("ndl2"), sym("now")]
                            ],
                            vec![
                                sym("xchg"),
                                sym("i64"),
                                vec![sym("i64->ptr"), sym("sh")],
                                72,
                                vec![
                                    sym("+"),
                                    sym("now"),
                                    vec![sym("*"), vec![sym("sdiv"), vec![sym("+"), sym("ns"), 999999], 1000000], 1000000]
                                ]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 176], 2],
                    vec![sym("set!"), sym("do_wait"), 0]
                ]
            ]
        ],
        vec![
            sym("let"),
            vec![vec![sym("ring"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sh")], 48]]],
            vec![
                sym("if"),
                vec![
                    sym("and"),
                    vec![sym("!="), sym("ring"), 0],
                    vec![sym("=="), sym("first_act"), 0],
                    vec![sym("!="), sym("do_wait"), 0]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![
                            sym("own"),
                            sym("i64"),
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("sid"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 72]],
                                1,
                                0
                            ]
                        ],
                        vec![
                            sym("wake"),
                            sym("i64"),
                            vec![sym("call"), "rt_acr_uring_inline_poll", sym("sh"), sym("ring"), sym("ns"), sym("own")]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("and"),
                            vec![sym("=="), sym("wake"), 0],
                            vec![sym("=="), sym("blocking"), 0],
                            vec![sym("!="), sym("take_first"), 0],
                            vec![sym("!="), sym("own"), 0],
                            vec![
                                sym("=="),
                                vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("sh")], 48],
                                sym("ring")
                            ],
                            vec![
                                sym("or"),
                                vec![sym("=="), sym("ndl"), 0],
                                vec![sym(">"), vec![sym("-"), sym("ndl"), sym("now")], 1000000]
                            ],
                            vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("ring")], 232], 0],
                            vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("ring")], 216], 0],
                            vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ring")], 176], 1],
                            vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("ring")], 392], 0]
                        ],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("sa"),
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
                                sym("if"),
                                vec![
                                    sym("and"),
                                    vec![sym("!="), sym("sa"), 0],
                                    vec![sym("!="), vec![sym("call"), "rt_acr_uring_repoll", sym("w"), sym("ring"), sym("sa")], 0]
                                ],
                                vec![
                                    sym("set!"),
                                    sym("wake"),
                                    vec![sym("call"), "rt_acr_uring_inline_poll", sym("sh"), sym("ring"), 0, sym("own")]
                                ]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("wake"), 0],
                        vec![
                            sym("progn"),
                            vec![
                                sym("if"),
                                vec![
                                    sym("and"),
                                    vec![sym("!="), sym("blocking"), 0],
                                    vec![sym("!="), sym("own"), 0],
                                    vec![
                                        sym("=="),
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("stc"), 128088]], 0],
                                        0
                                    ]
                                ],
                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("stc"), 128088]], 0, 2]
                            ],
                            vec![
                                sym("set!"),
                                sym("first_act"),
                                vec![sym("call"), "rt_acr_wake_batch_on_worker", sym("w"), sym("wake"), sym("take_first")]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("and"), vec![sym("!="), sym("blocking"), 0], vec![sym("!="), sym("def_rel"), 0]],
                            vec![
                                sym("set!"),
                                sym("first_act"),
                                vec![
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
                    vec![sym("set!"), sym("do_wait"), 0]
                ]
            ]
        ],
        vec![
            sym("if"),
            vec![sym("and"), vec![sym("=="), sym("first_act"), 0], vec![sym("!="), sym("do_wait"), 0]],
            vec![
                sym("let*"),
                vec![
                    vec![sym("epfd_w"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sh")], 8]],
                    vec![sym("ev_buf"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 1024]]],
                    vec![sym("ts"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 16]]],
                    vec![
                        sym("n"),
                        sym("i64"),
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("blocking"), 0],
                            vec![sym("call"), "rt_acr_sys_epoll_pwait", sym("epfd_w"), sym("ev_buf"), 64, 0, 0, 8],
                            vec![sym("call"), "rt_acr_reactor_epoll_wait", sym("epfd_w"), sym("ev_buf"), sym("ns"), sym("ts")]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym("=="), sym("n"), 0],
                        vec![sym("=="), sym("blocking"), 0],
                        vec![sym("!="), sym("take_first"), 0],
                        vec![sym("!="), sym("is_own"), 0],
                        vec![
                            sym("or"),
                            vec![sym("=="), sym("ndl"), 0],
                            vec![sym(">"), vec![sym("-"), sym("ndl"), sym("now")], 1000000]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("sa"),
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
                            sym("if"),
                            vec![sym("!="), sym("sa"), 0],
                            vec![
                                sym("set!"),
                                sym("n"),
                                vec![sym("call"), "rt_acr_reactor_epoll_repoll", sym("w"), sym("epfd_w"), sym("ev_buf"), sym("sa")]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym(">"), sym("n"), 0],
                    vec![
                        sym("progn"),
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("!="), sym("blocking"), 0],
                                vec![sym("!="), sym("is_own"), 0],
                                vec![sym(">="), sym("n"), 2]
                            ],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("stc"), 128088]], 0, 1]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("xchg"), sym("i64"), vec![sym("i64->ptr"), sym("sh")], 0, 1], 0],
                            vec![sym("call-void"), "rt_spin_lock", sym("sh")]
                        ],
                        vec![
                            sym("let-mv"),
                            vec![vec![sym("wake"), sym("i64")], vec![sym("info"), sym("i64")]],
                            vec![sym("call"), "rt_acr_reactor_dispatch_locked", sym("sh"), sym("ev_buf"), sym("n"), 0],
                            vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("sh")], 0, 0],
                            vec![
                                sym("if"),
                                vec![
                                    sym("and"),
                                    vec![sym("!="), vec![sym("and"), sym("info"), 1], 0],
                                    vec![sym("=="), sym("sid"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 72]]
                                ],
                                vec![sym("call-void"), "rt_acr_reactor_evfd_drain", sym("sh")]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("wake"), 0],
                                vec![
                                    sym("set!"),
                                    sym("first_act"),
                                    vec![sym("call"), "rt_acr_wake_batch_on_worker", sym("w"), sym("wake"), sym("take_first")]
                                ]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("and"),
                            vec![sym("=="), sym("n"), 0],
                            vec![sym("!="), sym("blocking"), 0],
                            vec![sym("!="), sym("def_rel"), 0]
                        ],
                        vec![
                            sym("set!"),
                            sym("first_act"),
                            vec![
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
        vec![
            sym("if"),
            vec![sym("!="), sym("blocking"), 0],
            vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("sh")], 72, 0]
        ],
        vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("sh")], 88, 0],
        vec![
            sym("if"),
            vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("sh")], 56], 0],
            vec![sym("call-void"), "rt_acr_upb_accept_release", sym("sh")]
        ],
        vec![
            sym("if"),
            vec![sym("!="), sym("out_act"), 0],
            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("out_act")], 0, sym("first_act")]
        ]
    ]]]]], vec![
        sym("routine"),
        "rt_acr_reactor_poll_shard",
        vec![
            vec![sym("w"), sym("i64")],
            vec![sym("blocking"), sym("i64")],
            vec![sym("timer_dl"), sym("i64")],
            vec![sym("take_first"), sym("i64")],
            vec![sym("out_act"), sym("i64")]
        ],
        sym("->"),
        None,
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("tailcall"),
            "rt_acr_reactor_poll_shard_ex",
            sym("w"),
            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 72],
            sym("blocking"),
            sym("timer_dl"),
            sym("take_first"),
            sym("out_act")
        ]
    ]]
}

/// Emit the stalled-peer progress detector used by steal-polling.
// local
fn xa_acr_reactor_core_stalled_routines() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_acr_reactor_peer_stalled",
            vec![vec![sym("w"), sym("i64")], vec![sym("sid"), sym("i64")], vec![sym("own"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("snap"),
                        sym("i64"),
                        vec![
                            sym("+"),
                            vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 48], 118784],
                            vec![sym("shl"), vec![sym("and"), sym("sid"), 255], 4]
                        ]
                    ],
                    vec![
                        sym("tk"),
                        sym("i64"),
                        vec![
                            sym("+"),
                            vec![sym("shl"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("own")], 144], 7],
                            vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("own")], 120]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("tk"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("snap")], 0]],
                    vec![
                        sym("progn"),
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("snap")], 0, sym("tk")],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("snap")], 8, 0],
                        vec![sym("ret"), 0]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("now"), sym("i64"), vec![sym("call"), "rt_acr_now_ns"]],
                        vec![sym("t0"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("snap")], 8]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("t0"), 0],
                        vec![
                            sym("progn"),
                            vec![
                                sym("store"),
                                sym("i64"),
                                vec![sym("i64->ptr"), sym("snap")],
                                8,
                                vec![sym("if"), vec![sym("<="), sym("now"), 0], 1, sym("now")]
                            ],
                            vec![sym("ret"), 0]
                        ]
                    ],
                    vec![
                        sym("ret"),
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("<"), sym("now"), sym("t0")],
                                vec![sym(">="), vec![sym("-"), sym("now"), sym("t0")], 200000]
                            ],
                            1,
                            0
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// Emit peer-shard poll stealing and final-close fd deregistration.
// local
fn xa_acr_reactor_core_steal_routines() -> Val {
    vec![vec![sym("routine"), "rt_acr_reactor_steal_poll_peers", vec![
        vec![sym("w"), sym("i64")],
        vec![sym("take_first"), sym("i64")],
        vec![sym("out_act"), sym("i64")],
        vec![sym("out_dl"), sym("i64")]
    ], sym("->"), None, vec![sym("attrs"), sym("noguard")], vec![sym("let"), vec![
        vec![
            sym("shs"),
            sym("i64"),
            vec![
                sym("load-acq"),
                sym("i64"),
                vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_reactor_wshards"]],
                0
            ]
        ],
        vec![
            sym("nsh"),
            sym("i64"),
            vec![
                sym("load-acq"),
                sym("i64"),
                vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_reactor_nwshards"]],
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
        ],
        vec![
            sym("nw"),
            sym("i64"),
            vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_nworkers"]], 0]
        ]
    ], vec![
        sym("if"),
        vec![
            sym("or"),
            vec![sym("=="), sym("shs"), 0],
            vec![sym("<="), sym("nsh"), 1],
            vec![sym("=="), sym("warr"), 0],
            vec![sym("<="), sym("nw"), 1]
        ],
        vec![sym("ret")]
    ], vec![
        sym("let"),
        vec![
            vec![sym("wid"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 72]],
            vec![
                sym("lim"),
                sym("i64"),
                vec![sym("if"), vec![sym("<"), sym("nsh"), sym("nw")], sym("nsh"), sym("nw")]
            ],
            vec![sym("now_p"), sym("i64"), 0],
            vec![sym("sid"), sym("i64"), 0]
        ],
        vec![
            sym("while"),
            vec![sym("<"), sym("sid"), sym("lim")],
            vec![
                sym("if"),
                vec![sym("!="), sym("sid"), sym("wid")],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("sh"), sym("i64"), vec![sym("+"), sym("shs"), vec![sym("shl"), sym("sid"), 7]]],
                        vec![sym("own"), sym("i64"), vec![sym("+"), sym("warr"), vec![sym("*"), sym("sid"), 192]]]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("omode"),
                                sym("i64"),
                                vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("own")], 176]
                            ],
                            vec![
                                sym("fw"),
                                sym("i64"),
                                vec![sym("and"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("sh")], 80], 1]
                            ],
                            vec![sym("stalled"), sym("i64"), 0]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("or"), vec![sym("=="), sym("omode"), 0], vec![sym("!="), sym("fw"), 0]],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("and"),
                                        vec![sym("!="), sym("omode"), 2],
                                        vec![
                                            sym("!="),
                                            vec![sym("call"), "rt_acr_reactor_peer_stalled", sym("w"), sym("sid"), sym("own")],
                                            0
                                        ]
                                    ],
                                    vec![
                                        sym("progn"),
                                        vec![sym("set!"), sym("stalled"), 1],
                                        vec![
                                            sym("if"),
                                            vec![sym(">"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("sh")], 32], 0],
                                            vec![
                                                sym("progn"),
                                                vec![
                                                    sym("call-void"),
                                                    "rt_acr_reactor_poll_shard_ex",
                                                    sym("w"),
                                                    sym("sid"),
                                                    0,
                                                    0,
                                                    sym("take_first"),
                                                    sym("out_act")
                                                ],
                                                vec![
                                                    sym("if"),
                                                    vec![
                                                        sym("and"),
                                                        vec![sym("!="), sym("out_act"), 0],
                                                        vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("out_act")], 0], 0]
                                                    ],
                                                    vec![sym("ret")]
                                                ]
                                            ]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), sym("out_dl"), 0],
                                    vec![
                                        sym("if"),
                                        vec![sym("or"), vec![sym("!="), sym("stalled"), 0], vec![sym("!="), sym("fw"), 0]],
                                        vec![
                                            sym("if"),
                                            vec![sym(">"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("sh")], 32], 0],
                                            vec![
                                                sym("progn"),
                                                vec![
                                                    sym("if"),
                                                    vec![sym("=="), sym("now_p"), 0],
                                                    vec![sym("set!"), sym("now_p"), vec![sym("call"), "rt_acr_now_ns"]]
                                                ],
                                                vec![
                                                    sym("if"),
                                                    vec![sym(">"), sym("now_p"), 0],
                                                    vec![
                                                        sym("let*"),
                                                        vec![vec![sym("sdl"), sym("i64"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("sh")], 40]], vec![sym("cap_dl"), sym("i64"), vec![sym("+"), sym("now_p"), 2000000]], vec![sym("want"), sym("i64"), vec![sym("if"), vec![sym("and"), vec![sym(">"), sym("sdl"), sym("now_p")], vec![sym("<"), sym("sdl"), sym("cap_dl")]], sym("sdl"), sym("cap_dl")]], vec![sym("cur_d"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("out_dl")], 0]]],
                                                        vec![sym("if"), vec![sym("or"), vec![sym("=="), sym("cur_d"), 0], vec![sym("<"), sym("want"), sym("cur_d")]], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("out_dl")], 0, sym("want")]]
                                                    ]
                                                ]
                                            ]
                                        ],
                                        vec![
                                            sym("progn"),
                                            vec![
                                                sym("if"),
                                                vec![sym("=="), sym("now_p"), 0],
                                                vec![sym("set!"), sym("now_p"), vec![sym("call"), "rt_acr_now_ns"]]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![sym(">"), sym("now_p"), 0],
                                                vec![
                                                    sym("let"),
                                                    vec![
                                                        vec![sym("want"), sym("i64"), vec![sym("+"), sym("now_p"), 2000000]],
                                                        vec![sym("cur_d"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("out_dl")], 0]]
                                                    ],
                                                    vec![
                                                        sym("if"),
                                                        vec![sym("or"), vec![sym("=="), sym("cur_d"), 0], vec![sym("<"), sym("want"), sym("cur_d")]],
                                                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("out_dl")], 0, sym("want")]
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
            vec![sym("set!"), sym("sid"), vec![sym("+"), sym("sid"), 1]]
        ]
    ]]], vec![
        sym("routine"),
        "rt_acr_reactor_lock_delete",
        vec![vec![sym("fd"), sym("i64")]],
        sym("->"),
        vec![sym("i64")],
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("while"),
            vec![sym("=="), 1, 1],
            vec![
                sym("let"),
                vec![vec![sym("sb"), sym("i64"), vec![sym("call"), "rt_acr_reactor_lock_home", sym("fd")]]],
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("call"), "rt_acr_uring_handoff_locked", sym("sb")], 0],
                    vec![sym("ret"), sym("sb")]
                ],
                vec![sym("call-void"), "rt_acr_uring_kick", sym("sb")],
                vec![sym("call-void"), "rt_spin_unlock", sym("sb")],
                vec![
                    sym("while"),
                    vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 88], 0],
                    vec![sym("spin-hint")]
                ]
            ]
        ],
        vec![sym("ret"), 0]
    ], vec![
        sym("routine"),
        "rt_acr_reactor_del_fd",
        vec![vec![sym("fd"), sym("i64")], vec![sym("sync"), sym("i64")]],
        sym("->"),
        None,
        vec![sym("attrs"), sym("noguard")],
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
            vec![sym("ret")]
        ],
        vec![
            sym("let*"),
            vec![
                vec![sym("sp"), sym("i64"), vec![sym("call"), "rt_acr_reactor_lock_delete", sym("fd")]],
                vec![
                    sym("epfd"),
                    sym("i64"),
                    vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("sp")], 8]
                ]
            ],
            vec![
                sym("let"),
                vec![
                    vec![sym("whd"), sym("i64"), vec![sym("+"), sym("sp"), 24]],
                    vec![sym("wake_head"), sym("i64"), 0],
                    vec![sym("moved"), sym("i64"), 0],
                    vec![
                        sym("ring"),
                        sym("i64"),
                        vec![
                            sym("if"),
                            vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sp")], 64], 0],
                            0,
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sp")], 48]
                        ]
                    ],
                    vec![
                        sym("retire"),
                        sym("i64"),
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sp")], 64], 0],
                                vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sp")], 48], 0]
                            ],
                            vec![sym("call"), "rt_acr_uring_forget_locked", sym("sp"), sym("fd")],
                            0
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym("=="), sym("retire"), 0],
                        vec![sym("!="), sym("ring"), 0],
                        vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("ring")], 392], 0],
                        vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ring")], 232], 0],
                        vec![sym("!="), vec![sym("call"), "rt_acr_uring_local_p", sym("sp")], 0]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), vec![sym("call"), "rt_acr_uring_submit_locked", sym("sp"), sym("ring")], 0],
                        vec![sym("set!"), sym("retire"), 1]
                    ]
                ],
                vec![sym("call"), "rt_acr_sys_epoll_ctl", sym("epfd"), 2, sym("fd"), 0],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("stp"), sym("i64"), vec![sym("call"), "rt_acr_reactor_fdst_ptr", sym("fd")]],
                        vec![
                            sym("st"),
                            sym("i64"),
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("stp"), 0],
                                0,
                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("stp")], 0]]
                            ]
                        ]
                    ],
                    vec![sym("set!"), sym("moved"), vec![sym("and"), sym("st"), 32]],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("stp"), 0],
                        vec![
                            sym("store"),
                            sym("i32"),
                            vec![sym("i64->ptr"), sym("stp")],
                            0,
                            vec![sym("trunc"), sym("i32"), vec![sym("and"), sym("st"), -256]]
                        ]
                    ]
                ],
                vec![
                    sym("let-mv"),
                    vec![vec![sym("c0"), sym("i64")], vec![sym("noff"), sym("i64")]],
                    vec![sym("call"), "rt_acr_reactor_fd_iter", sym("whd"), sym("fd")],
                    vec![
                        sym("let"),
                        vec![vec![sym("cur"), sym("i64"), sym("c0")]],
                        vec![
                            sym("while"),
                            vec![sym("!="), sym("cur"), 0],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("nxt"),
                                        sym("i64"),
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("cur"), sym("noff")]], 0]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 16], sym("fd")],
                                    vec![
                                        sym("progn"),
                                        vec![sym("call-void"), "rt_acr_reactor_unlink_locked", sym("whd"), sym("cur")],
                                        vec![
                                            sym("if"),
                                            vec![
                                                sym("!="),
                                                vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 112], 1],
                                                0
                                            ],
                                            vec![sym("call-void"), "rt_acr_uring_cancel_locked", sym("sp"), sym("cur"), -9],
                                            vec![
                                                sym("progn"),
                                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 48, -9],
                                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 0, sym("wake_head")],
                                                vec![sym("set!"), sym("wake_head"), sym("cur")]
                                            ]
                                        ]
                                    ]
                                ],
                                vec![sym("set!"), sym("cur"), sym("nxt")]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("hp"), sym("i64"), vec![sym("call"), "rt_acr_reactor_fdsh_ptr", sym("fd")]]],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("hp"), 0],
                        vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("hp")], 0, 0]
                    ]
                ],
                vec![sym("call-void"), "rt_spin_unlock", sym("sp")],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("retire"), 0],
                    vec![sym("call-void"), "rt_acr_uring_retire", sym("sp")]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("wake_head"), 0],
                    vec![sym("call-void"), "rt_acr_reactor_wake_list", sym("wake_head")]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym("!="), sym("sync"), 0],
                        vec![sym("or"), vec![sym("!="), sym("ring"), 0], vec![sym("!="), sym("moved"), 0]]
                    ],
                    vec![sym("call-void"), "rt_acr_uring_close_sync", sym("sp"), sym("moved"), 1]
                ]
            ]
        ]
    ]]
}

/// Emit waiter cancellation by predicate, close key and close key plus fd.
// local
fn xa_acr_reactor_core_cancel_routines() -> Val {
    vec![vec![
        sym("routine"),
        "rt_acr_reactor_cancel_where",
        vec![vec![sym("off"), sym("i64")], vec![sym("key"), sym("i64")], vec![sym("res"), sym("i64")]],
        sym("->"),
        None,
        vec![sym("attrs"), sym("noguard")],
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
            vec![sym("ret")]
        ],
        vec![
            sym("let"),
            vec![
                vec![
                    sym("ns"),
                    sym("i64"),
                    vec![
                        sym("load-acq"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_reactor_nshards"]],
                        0
                    ]
                ],
                vec![
                    sym("base"),
                    sym("i64"),
                    vec![
                        sym("load-acq"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_reactor_shard_base"]],
                        0
                    ]
                ],
                vec![sym("si"), sym("i64"), 0]
            ],
            vec![
                sym("if"),
                vec![sym("and"), vec![sym(">"), sym("ns"), 0], vec![sym("!="), sym("base"), 0]],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("si"), sym("ns")],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("sb"), sym("i64"), vec![sym("+"), sym("base"), vec![sym("shl"), sym("si"), 7]]],
                            vec![sym("rlk"), sym("i64"), sym("sb")],
                            vec![
                                sym("epfd"),
                                sym("i64"),
                                vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 8]
                            ],
                            vec![sym("whd"), sym("i64"), vec![sym("+"), sym("sb"), 24]],
                            vec![sym("wake_head"), sym("i64"), 0]
                        ],
                        vec![sym("call-void"), "rt_spin_lock", sym("rlk")],
                        vec![
                            sym("let"),
                            vec![vec![sym("cur"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("whd")], 0]]],
                            vec![
                                sym("while"),
                                vec![sym("!="), sym("cur"), 0],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("nxt"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 0]]],
                                    vec![
                                        sym("if"),
                                        vec![
                                            sym("or"),
                                            vec![
                                                sym("=="),
                                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("cur"), sym("off")]], 0],
                                                sym("key")
                                            ],
                                            vec![
                                                sym("and"),
                                                vec![sym("=="), sym("off"), 64],
                                                vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 80], sym("key")]
                                            ]
                                        ],
                                        vec![
                                            sym("let"),
                                            vec![vec![sym("wfd"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 16]]],
                                            vec![sym("call-void"), "rt_acr_reactor_unlink_locked", sym("whd"), sym("cur")],
                                            vec![
                                                sym("if"),
                                                vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 112], 0],
                                                vec![sym("call-void"), "rt_acr_uring_cancel_locked", sym("sb"), sym("cur"), sym("res")],
                                                vec![
                                                    sym("progn"),
                                                    vec![
                                                        sym("if"),
                                                        vec![sym("=="), vec![sym("call"), "rt_acr_reactor_fd_et_locked", sym("wfd")], 0],
                                                        vec![sym("call-void"), "rt_acr_reactor_rearm_or_del_locked", sym("whd"), sym("epfd"), sym("wfd")]
                                                    ],
                                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 48, sym("res")],
                                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 0, sym("wake_head")],
                                                    vec![sym("set!"), sym("wake_head"), sym("cur")]
                                                ]
                                            ]
                                        ]
                                    ],
                                    vec![sym("set!"), sym("cur"), sym("nxt")]
                                ]
                            ]
                        ],
                        vec![sym("call-void"), "rt_spin_unlock", sym("rlk")],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("wake_head"), 0],
                            vec![sym("call-void"), "rt_acr_reactor_wake_list", sym("wake_head")]
                        ]
                    ],
                    vec![sym("set!"), sym("si"), vec![sym("+"), sym("si"), 1]]
                ]
            ]
        ],
        vec![
            sym("let"),
            vec![
                vec![
                    sym("wshs"),
                    sym("i64"),
                    vec![
                        sym("load-acq"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_reactor_wshards"]],
                        0
                    ]
                ],
                vec![
                    sym("nwsh"),
                    sym("i64"),
                    vec![
                        sym("load-acq"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_reactor_nwshards"]],
                        0
                    ]
                ]
            ],
            vec![
                sym("if"),
                vec![sym("and"), vec![sym("!="), sym("wshs"), 0], vec![sym(">"), sym("nwsh"), 0]],
                vec![
                    sym("let"),
                    vec![vec![sym("ws"), sym("i64"), 0]],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("ws"), sym("nwsh")],
                        vec![
                            sym("let"),
                            vec![
                                vec![sym("sh"), sym("i64"), vec![sym("+"), sym("wshs"), vec![sym("shl"), sym("ws"), 7]]],
                                vec![sym("wh2"), sym("i64"), 0],
                                vec![sym("retire"), sym("i64"), 0]
                            ],
                            vec![sym("call-void"), "rt_spin_lock", sym("sh")],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("swhd"), sym("i64"), vec![sym("+"), sym("sh"), 24]],
                                    vec![sym("cur"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("swhd")], 0]]
                                ],
                                vec![
                                    sym("while"),
                                    vec![sym("!="), sym("cur"), 0],
                                    vec![
                                        sym("let"),
                                        vec![vec![sym("nxt"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 0]]],
                                        vec![
                                            sym("if"),
                                            vec![
                                                sym("or"),
                                                vec![
                                                    sym("=="),
                                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("cur"), sym("off")]], 0],
                                                    sym("key")
                                                ],
                                                vec![
                                                    sym("and"),
                                                    vec![sym("=="), sym("off"), 64],
                                                    vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 80], sym("key")]
                                                ]
                                            ],
                                            vec![
                                                sym("progn"),
                                                vec![sym("call-void"), "rt_acr_reactor_unlink_locked", sym("swhd"), sym("cur")],
                                                vec![
                                                    sym("if"),
                                                    vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 112], 2],
                                                    vec![
                                                        sym("let*"),
                                                        vec![
                                                            vec![sym("fd"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 16]],
                                                            vec![sym("sp"), sym("i64"), vec![sym("call"), "rt_acr_reactor_fdst_ptr", sym("fd")]]
                                                        ],
                                                        vec![
                                                            sym("if"),
                                                            vec![
                                                                sym("and"),
                                                                vec![sym("=="), sym("off"), 40],
                                                                vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sp")], 8], 0],
                                                                vec![sym("=="), vec![sym("call"), "rt_acr_upb_pinned", sym("sh"), sym("fd")], 0]
                                                            ],
                                                            vec![
                                                                sym("set!"),
                                                                sym("retire"),
                                                                vec![sym("or"), sym("retire"), vec![sym("call"), "rt_acr_uring_forget_locked", sym("sh"), sym("fd")]]
                                                            ],
                                                            vec![sym("call-void"), "rt_acr_uring_writer_left_locked", sym("sh"), sym("cur")]
                                                        ]
                                                    ]
                                                ],
                                                vec![
                                                    sym("if"),
                                                    vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 112], 8],
                                                    vec![
                                                        sym("call-void"),
                                                        "rt_acr_udp_wait_cancelled",
                                                        sym("sh"),
                                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 16]
                                                    ]
                                                ],
                                                vec![
                                                    sym("if"),
                                                    vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 112], 3],
                                                    vec![sym("call-void"), "rt_acr_upb_cancel_locked", sym("sh"), sym("cur"), sym("res")],
                                                    vec![
                                                        sym("progn"),
                                                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 48, sym("res")],
                                                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 0, sym("wh2")],
                                                        vec![sym("set!"), sym("wh2"), sym("cur")]
                                                    ]
                                                ]
                                            ]
                                        ],
                                        vec![sym("set!"), sym("cur"), sym("nxt")]
                                    ]
                                ]
                            ],
                            vec![sym("call-void"), "rt_spin_unlock", sym("sh")],
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("retire"), 0],
                                vec![sym("call-void"), "rt_acr_uring_retire", sym("sh")]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("wh2"), 0],
                                vec![sym("call-void"), "rt_acr_reactor_wake_list", sym("wh2")]
                            ]
                        ],
                        vec![sym("set!"), sym("ws"), vec![sym("+"), sym("ws"), 1]]
                    ]
                ]
            ]
        ]
    ], vec![
        sym("routine"),
        "rt_acr_reactor_cancel_key",
        vec![vec![sym("close_key"), sym("i64")]],
        sym("->"),
        None,
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("if"),
            vec![sym("!="), sym("close_key"), 0],
            vec![sym("call-void"), "rt_acr_reactor_cancel_where", 64, sym("close_key"), -9]
        ]
    ], vec![
        sym("routine"),
        "rt_acr_reactor_cancel_key_fd",
        vec![vec![sym("close_key"), sym("i64")], vec![sym("fd"), sym("i64")]],
        sym("->"),
        None,
        vec![sym("attrs"), sym("noguard")],
        vec![sym("if"), vec![sym("=="), sym("close_key"), 0], vec![sym("ret")]],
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
            vec![sym("ret")]
        ],
        vec![
            sym("let"),
            vec![vec![sym("wp"), sym("i64"), vec![sym("call"), "rt_acr_reactor_fdwt_ptr", sym("fd")]]],
            vec![
                sym("if"),
                vec![sym("=="), sym("wp"), 0],
                vec![
                    sym("progn"),
                    vec![sym("call-void"), "rt_acr_reactor_cancel_where", 64, sym("close_key"), -9],
                    vec![sym("ret")]
                ]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("sp"), sym("i64"), vec![sym("call"), "rt_acr_reactor_lock_home", sym("fd")]],
                    vec![sym("rlk"), sym("i64"), sym("sp")],
                    vec![
                        sym("epfd"),
                        sym("i64"),
                        vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("sp")], 8]
                    ],
                    vec![sym("whd"), sym("i64"), vec![sym("+"), sym("sp"), 24]],
                    vec![sym("wake_head"), sym("i64"), 0],
                    vec![sym("hit"), sym("i64"), 0],
                    vec![sym("cur"), sym("i64"), 0]
                ],
                vec![sym("set!"), sym("cur"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wp")], 0]],
                vec![
                    sym("while"),
                    vec![sym("!="), sym("cur"), 0],
                    vec![
                        sym("let"),
                        vec![vec![sym("nxt"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 120]]],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![
                                    sym("=="),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 64],
                                    sym("close_key")
                                ],
                                vec![
                                    sym("=="),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 80],
                                    sym("close_key")
                                ]
                            ],
                            vec![
                                sym("progn"),
                                vec![sym("call-void"), "rt_acr_reactor_unlink_locked", sym("whd"), sym("cur")],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 112], 2],
                                    vec![sym("call-void"), "rt_acr_uring_writer_left_locked", sym("sp"), sym("cur")]
                                ],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("!="),
                                        vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 112], 1],
                                        0
                                    ],
                                    vec![sym("call-void"), "rt_acr_uring_cancel_locked", sym("sp"), sym("cur"), -9],
                                    vec![
                                        sym("progn"),
                                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 48, -9],
                                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 0, sym("wake_head")],
                                        vec![sym("set!"), sym("wake_head"), sym("cur")],
                                        vec![
                                            sym("if"),
                                            vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 112], 0],
                                            vec![sym("set!"), sym("hit"), 1]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        vec![sym("set!"), sym("cur"), sym("nxt")]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym("!="), sym("hit"), 0],
                        vec![sym("=="), vec![sym("call"), "rt_acr_reactor_fd_et_locked", sym("fd")], 0]
                    ],
                    vec![sym("call-void"), "rt_acr_reactor_rearm_or_del_locked", sym("whd"), sym("epfd"), sym("fd")]
                ],
                vec![sym("call-void"), "rt_spin_unlock", sym("rlk")],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("wake_head"), 0],
                    vec![sym("call-void"), "rt_acr_reactor_wake_list", sym("wake_head")]
                ],
                vec![sym("fence")],
                vec![
                    sym("if"),
                    vec![
                        sym("!="),
                        vec![
                            sym("load-acq"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_reactor_k2n"]],
                            0
                        ],
                        0
                    ],
                    vec![sym("call-void"), "rt_acr_reactor_cancel_where", 64, sym("close_key"), -9]
                ]
            ]
        ]
    ]]
}

/// Emit actor cancellation, deadline expiry, edge caching and event dispatch.
// local
fn xa_acr_reactor_core_dispatch_routines() -> Val {
    vec![vec![
        sym("routine"),
        "rt_acr_reactor_cancel_actor",
        vec![vec![sym("act"), sym("i64")]],
        sym("->"),
        None,
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("if"),
            vec![sym("!="), sym("act"), 0],
            vec![sym("call-void"), "rt_acr_reactor_cancel_where", 40, sym("act"), -4]
        ]
    ], vec![
        sym("routine"),
        "rt_acr_reactor_expire",
        vec![vec![sym("sb"), sym("i64")], vec![sym("now"), sym("i64")]],
        sym("->"),
        vec![sym("i64")],
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("while"),
            vec![sym("=="), 1, 1],
            vec![sym("call-void"), "rt_spin_lock", sym("sb")],
            vec![
                sym("let-mv"),
                vec![vec![sym("next"), sym("i64")], vec![sym("wake"), sym("i64")]],
                vec![sym("call"), "rt_acr_reactor_expire_locked", sym("sb"), sym("now"), 0],
                vec![sym("call-void"), "rt_spin_unlock", sym("sb")],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("wake"), 0],
                    vec![sym("call-void"), "rt_acr_reactor_wake_list", sym("wake")]
                ],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("=="), sym("next"), 0], vec![sym(">"), sym("next"), sym("now")]],
                    vec![sym("ret"), sym("next")]
                ]
            ]
        ],
        vec![sym("ret"), 0]
    ], vec![
        sym("routine"),
        "rt_acr_reactor_cache_edge_locked",
        vec![vec![sym("sp"), sym("i64")], vec![sym("rev"), sym("i64")], vec![sym("taken"), sym("i64")]],
        sym("->"),
        None,
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("if"),
            vec![sym("!="), vec![sym("and"), sym("rev"), 8219], 0],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("e1"),
                        sym("i64"),
                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("sp")], 4]]
                    ]
                ],
                vec![
                    sym("store-rel"),
                    sym("i32"),
                    vec![sym("i64->ptr"), sym("sp")],
                    4,
                    vec![
                        sym("trunc"),
                        sym("i32"),
                        vec![
                            sym("or"),
                            vec![
                                sym("or"),
                                vec![sym("and"), vec![sym("+"), sym("e1"), 1], 2147483647],
                                vec![sym("and"), sym("e1"), 2147483648]
                            ],
                            vec![sym("if"), vec![sym("!="), vec![sym("and"), sym("rev"), 8218], 0], 2147483648, 0]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("store"),
            sym("i32"),
            vec![sym("i64->ptr"), sym("sp")],
            0,
            vec![
                sym("trunc"),
                sym("i32"),
                vec![
                    sym("or"),
                    vec![
                        sym("or"),
                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("sp")], 0]],
                        vec![sym("if"), vec![sym("=="), sym("taken"), 0], vec![sym("and"), sym("rev"), 24], 0]
                    ],
                    vec![sym("and"), vec![sym("and"), sym("rev"), 5], vec![sym("xor"), sym("taken"), -1]]
                ]
            ]
        ]
    ], vec![sym("routine"), "rt_acr_reactor_dispatch_locked", vec![
        vec![sym("sb"), sym("i64")],
        vec![sym("ev_buf"), sym("i64")],
        vec![sym("n"), sym("i64")],
        vec![sym("wake0"), sym("i64")]
    ], sym("->"), vec![sym("i64"), sym("i64")], vec![sym("attrs"), sym("noguard")], vec![sym("let*"), vec![
        vec![sym("epfd"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 8]],
        vec![sym("whd"), sym("i64"), vec![sym("+"), sym("sb"), 24]],
        vec![
            sym("tbl"),
            sym("i64"),
            vec![
                sym("load-acq"),
                sym("i64"),
                vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_reactor_fdst"]],
                0
            ]
        ],
        vec![sym("owner"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 64]],
        vec![
            sym("fast_sh"),
            sym("i64"),
            vec![
                sym("if"),
                vec![
                    sym("and"),
                    vec![sym("!="), sym("owner"), 0],
                    vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 48], 0]
                ],
                1,
                0
            ]
        ]
    ], vec![sym("let"), vec![
        vec![sym("w_ready"), sym("i64"), sym("wake0")],
        vec![sym("drain"), sym("i64"), 0],
        vec![sym("ep"), sym("i64"), sym("ev_buf")],
        vec![sym("i"), sym("i64"), 0]
    ], vec![sym("while"), vec![sym("<"), sym("i"), sym("n")], vec![sym("let*"), vec![
        vec![
            sym("rev"),
            sym("i64"),
            vec![
                sym("and"),
                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("ep")], 0]],
                4294967295
            ]
        ],
        vec![
            sym("dat"),
            sym("i64"),
            vec![
                sym("load"),
                sym("i64"),
                vec![sym("i64->ptr"), sym("ep")],
                vec![sym("if"), vec![sym("=="), vec![sym("arch-id")], 0], 4, 8]
            ]
        ]
    ], vec![sym("if"), vec![sym("=="), sym("dat"), 0], vec![sym("set!"), sym("drain"), 1], vec![sym("let*"), vec![
        vec![sym("wfd"), sym("i64"), vec![sym("-"), vec![sym("and"), sym("dat"), 4294967295], 1]],
        vec![
            sym("slot"),
            sym("i64"),
            vec![
                sym("if"),
                vec![sym("u<"), sym("wfd"), 1048576],
                vec![sym("+"), sym("tbl"), vec![sym("shl"), sym("wfd"), 6]],
                0
            ]
        ],
        vec![
            sym("tag"),
            sym("i64"),
            vec![
                sym("if"),
                vec![sym("=="), sym("slot"), 0],
                0,
                vec![sym("and"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("slot")], 16], 65535]
            ]
        ]
    ], vec![
        sym("if"),
        vec![
            sym("and"),
            vec![sym(">"), sym("dat"), 0],
            vec![sym(">="), sym("wfd"), 0],
            vec![sym("=="), sym("tag"), sym("owner")]
        ],
        vec![
            sym("let*"),
            vec![
                vec![sym("egen"), sym("i64"), vec![sym("shr"), sym("dat"), 32]],
                vec![sym("sp"), sym("i64"), sym("slot")],
                vec![
                    sym("st"),
                    sym("i64"),
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("sp"), 0],
                        0,
                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("sp")], 0]]
                    ]
                ],
                vec![sym("et"), sym("i64"), vec![sym("and"), sym("st"), 128]],
                vec![sym("taken"), sym("i64"), 0]
            ],
            vec![
                sym("if"),
                vec![
                    sym("if"),
                    vec![sym("!="), sym("et"), 0],
                    vec![sym("=="), sym("egen"), vec![sym("shr"), sym("st"), 8]],
                    vec![sym(">="), sym("egen"), 1073741824]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("c2"),
                            sym("i64"),
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("slot"), 0],
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("whd")], 0],
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("slot")], 8]
                            ]
                        ],
                        vec![sym("noff"), sym("i64"), vec![sym("if"), vec![sym("=="), sym("slot"), 0], 0, 120]]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("matched"), sym("i64"), 0]],
                        vec![
                            sym("while"),
                            vec![sym("!="), sym("c2"), 0],
                            vec![
                                sym("let"),
                                vec![vec![sym("n2"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("c2"), sym("noff")]], 0]]],
                                vec![
                                    sym("if"),
                                    vec![sym("and"), vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("c2")], 16], sym("wfd")], vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("c2")], 112], 0], vec![sym("or"), vec![sym("!="), sym("et"), 0], vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("c2")], 136], sym("egen")]]],
                                    vec![sym("let"), vec![vec![sym("em"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("c2")], 24]]], vec![sym("set!"), sym("matched"), 1], vec![sym("if"), vec![sym("or"), vec![sym("!="), vec![sym("and"), sym("em"), sym("rev")], 0], vec![sym("!="), vec![sym("and"), sym("rev"), 24], 0], vec![sym("and"), vec![sym("!="), vec![sym("and"), sym("em"), 1], 0], vec![sym("!="), vec![sym("and"), sym("rev"), 8192], 0]]], vec![sym("progn"), vec![sym("set!"), sym("taken"), vec![sym("or"), sym("taken"), sym("em")]], vec![sym("if"), vec![sym("and"), vec![sym("!="), sym("slot"), 0], vec![sym("!="), sym("et"), 0], vec![sym("!="), sym("fast_sh"), 0], vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("c2")], 88], 0]], vec![sym("let*"), vec![vec![sym("nxt"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("c2")], 0]], vec![sym("prv"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("c2")], 8]], vec![sym("fn"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("c2")], 120]], vec![sym("fp"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("c2")], 128]], vec![sym("rem"), sym("i64"), vec![sym("-"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 32], 1]]], vec![sym("if"), vec![sym("!="), sym("prv"), 0], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("prv")], 0, sym("nxt")], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("whd")], 0, sym("nxt")]], vec![sym("if"), vec![sym("!="), sym("nxt"), 0], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("nxt")], 8, sym("prv")]], vec![sym("if"), vec![sym("!="), sym("fp"), 0], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("fp")], 120, sym("fn")], vec![sym("if"), vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("slot")], 8], sym("c2")], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("slot")], 8, sym("fn")]]], vec![sym("if"), vec![sym("!="), sym("fn"), 0], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("fn")], 128, sym("fp")]], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("c2")], 8, 0], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("c2")], 120, 0], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("c2")], 128, 0], vec![sym("if"), vec![sym("=="), sym("rem"), 0], vec![sym("progn"), vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 80, 0], vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 40, 0]]], vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 32, sym("rem")]], vec![sym("call-void"), "rt_acr_reactor_unlink_locked", sym("whd"), sym("c2")]], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("c2")], 48, sym("rev")], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("c2")], 0, sym("w_ready")], vec![sym("set!"), sym("w_ready"), sym("c2")]]]]
                                ],
                                vec![sym("set!"), sym("c2"), sym("n2")]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("!="), sym("et"), 0],
                                vec![sym("!="), vec![sym("and"), sym("rev"), 8219], 0]
                            ],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("epp"), sym("i64"), vec![sym("+"), sym("slot"), 4]],
                                    vec![sym("e1"), sym("i64"), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("epp")], 0]]]
                                ],
                                vec![
                                    sym("store-rel"),
                                    sym("i32"),
                                    vec![sym("i64->ptr"), sym("epp")],
                                    0,
                                    vec![sym("trunc"), sym("i32"), vec![sym("or"), vec![sym("or"), vec![sym("and"), vec![sym("+"), sym("e1"), 1], 2147483647], vec![sym("and"), sym("e1"), 2147483648]], vec![sym("if"), vec![sym("!="), vec![sym("and"), sym("rev"), 8218], 0], 2147483648, 0]]]
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("et"), 0],
                            vec![
                                sym("store"),
                                sym("i32"),
                                vec![sym("i64->ptr"), sym("sp")],
                                0,
                                vec![
                                    sym("trunc"),
                                    sym("i32"),
                                    vec![sym("or"), vec![sym("or"), sym("st"), vec![sym("if"), vec![sym("=="), sym("taken"), 0], vec![sym("and"), sym("rev"), 24], 0]], vec![sym("and"), vec![sym("and"), sym("rev"), 5], vec![sym("xor"), sym("taken"), -1]]]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("matched"), 0],
                                vec![sym("call-void"), "rt_acr_reactor_rearm_or_del_locked", sym("whd"), sym("epfd"), sym("wfd")]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]]]], vec![
        sym("set!"),
        sym("ep"),
        vec![sym("+"), sym("ep"), vec![sym("if"), vec![sym("=="), vec![sym("arch-id")], 0], 12, 16]]
    ], vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]], vec![sym("ret"), sym("w_ready"), sym("drain")]]]], vec![
        sym("routine"),
        "rt_acr_reactor_dispatch",
        vec![vec![sym("sb"), sym("i64")], vec![sym("ev_buf"), sym("i64")], vec![sym("n"), sym("i64")]],
        sym("->"),
        vec![sym("i64")],
        vec![sym("attrs"), sym("noguard")],
        vec![sym("call-void"), "rt_spin_lock", sym("sb")],
        vec![
            sym("let-mv"),
            vec![vec![sym("wake"), sym("i64")], vec![sym("info"), sym("i64")]],
            vec![sym("call"), "rt_acr_reactor_dispatch_locked", sym("sb"), sym("ev_buf"), sym("n"), 0],
            vec![sym("call-void"), "rt_spin_unlock", sym("sb")],
            vec![
                sym("if"),
                vec![sym("!="), sym("wake"), 0],
                vec![sym("call-void"), "rt_acr_reactor_wake_list", sym("wake")]
            ],
            vec![sym("ret"), sym("info")]
        ]
    ]]
}

/// Emit the ensure step that allocates worker-integrated shards and their optional inline rings.
// local
fn xa_acr_reactor_ensure_worker_forms() -> Val {
    vec![vec![sym("impl"), vec![sym("apple"), vec![sym("progn")]], vec![sym("portable"), vec![
        sym("if"),
        vec![
            sym("and"),
            vec![sym("=="), sym("sim_on"), 0],
            vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("shards")], 40], 0]
        ],
        vec![
            sym("let*"),
            vec![
                vec![
                    sym("nw0"),
                    sym("i64"),
                    vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_nworkers"]], 0]
                ],
                vec![
                    sym("ncpu_r"),
                    sym("i64"),
                    vec![
                        sym("if"),
                        vec![sym(">"), sym("nw0"), 0],
                        sym("nw0"),
                        vec![sym("call"), "rt_w2p_count_online_cpus"]
                    ]
                ],
                vec![
                    sym("def_wr"),
                    sym("i64"),
                    vec![
                        sym("if"),
                        vec![sym("<="), sym("ncpu_r"), 0],
                        1,
                        vec![sym("if"), vec![sym(">"), sym("ncpu_r"), 4], 4, sym("ncpu_r")]
                    ]
                ],
                vec![
                    sym("nw_sh"),
                    sym("i64"),
                    vec![
                        sym("if"),
                        vec![sym(">"), sym("nw0"), 0],
                        sym("nw0"),
                        vec![
                            sym("call"),
                            "rt_acr_parse_env_u64",
                            vec![sym("val->i64"), vec![sym("data"), "acr_d_r_env_workers"]],
                            18,
                            sym("def_wr"),
                            1,
                            256
                        ]
                    ]
                ],
                vec![
                    sym("wbytes"),
                    sym("i64"),
                    vec![sym("and"), vec![sym("+"), vec![sym("shl"), sym("nw_sh"), 7], 4095], -4096]
                ],
                vec![sym("wshs"), sym("i64"), vec![sym("sys"), sym("mmap"), 0, sym("wbytes"), 3, 34, -1, 0]]
            ],
            vec![
                sym("if"),
                vec![sym("and"), vec![sym(">"), sym("wshs"), 0], vec![sym("u<="), sym("wshs"), -4096]],
                vec![
                    sym("let"),
                    vec![vec![sym("wi"), sym("i64"), 0], vec![sym("ok_w"), sym("i64"), 1]],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("wi"), sym("nw_sh")],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("wsh"), sym("i64"), vec![sym("+"), sym("wshs"), vec![sym("shl"), sym("wi"), 7]]],
                                vec![sym("wep"), sym("i64"), vec![sym("call"), "rt_acr_sys_epoll_create1", 524288]],
                                vec![
                                    sym("wev"),
                                    sym("i64"),
                                    vec![
                                        sym("if"),
                                        vec![sym(">="), sym("wep"), 0],
                                        vec![sym("call"), "rt_acr_sys_eventfd2", 0, 526336],
                                        -1
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("or"), vec![sym("<"), sym("wep"), 0], vec![sym("<"), sym("wev"), 0]],
                                vec![
                                    sym("progn"),
                                    vec![sym("if"), vec![sym(">="), sym("wep"), 0], vec![sym("sys-void"), sym("close"), sym("wep")]],
                                    vec![sym("set!"), sym("ok_w"), 0],
                                    vec![sym("break")]
                                ]
                            ],
                            vec![sym("call-void"), "rt_acr_reactor_pack_ev", sym("ev_i"), 1, 0],
                            vec![
                                sym("if"),
                                vec![sym("<"), vec![sym("call"), "rt_acr_sys_epoll_ctl", sym("wep"), 1, sym("wev"), sym("ev_i")], 0],
                                vec![
                                    sym("progn"),
                                    vec![sym("sys-void"), sym("close"), sym("wev")],
                                    vec![sym("sys-void"), sym("close"), sym("wep")],
                                    vec![sym("set!"), sym("ok_w"), 0],
                                    vec![sym("break")]
                                ]
                            ],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("wsh")], 8, sym("wep")],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("wsh")], 16, sym("wev")],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("wsh")], 64, vec![sym("+"), sym("wi"), 1]]
                        ],
                        vec![sym("set!"), sym("wi"), vec![sym("+"), sym("wi"), 1]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("ok_w"), 0],
                        vec![
                            sym("progn"),
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("inline_ring"), 0],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("ri"), sym("i64"), 0]],
                                    vec![
                                        sym("while"),
                                        vec![sym("<"), sym("ri"), sym("nw_sh")],
                                        vec![
                                            sym("let"),
                                            vec![
                                                vec![
                                                    sym("ring"),
                                                    sym("i64"),
                                                    vec![sym("call"), "rt_acr_uring_open", 1, vec![sym("-"), sym("inline_ring"), 1]]
                                                ]
                                            ],
                                            vec![
                                                sym("store"),
                                                sym("i64"),
                                                vec![sym("i64->ptr"), vec![sym("+"), sym("wshs"), vec![sym("shl"), sym("ri"), 7]]],
                                                48,
                                                sym("ring")
                                            ]
                                        ],
                                        vec![sym("set!"), sym("ri"), vec![sym("+"), sym("ri"), 1]]
                                    ]
                                ]
                            ],
                            vec![
                                sym("store-rel"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_reactor_nwshards"]],
                                0,
                                sym("nw_sh")
                            ],
                            vec![
                                sym("store-rel"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_reactor_wshards"]],
                                0,
                                sym("wshs")
                            ]
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("ci"), sym("i64"), 0]],
                            vec![
                                sym("while"),
                                vec![sym("<"), sym("ci"), sym("wi")],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("wsh"), sym("i64"), vec![sym("+"), sym("wshs"), vec![sym("shl"), sym("ci"), 7]]]],
                                    vec![
                                        sym("sys-void"),
                                        sym("close"),
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wsh")], 16]
                                    ],
                                    vec![
                                        sym("sys-void"),
                                        sym("close"),
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wsh")], 8]
                                    ]
                                ],
                                vec![sym("set!"), sym("ci"), vec![sym("+"), sym("ci"), 1]]
                            ],
                            vec![sym("sys-void"), sym("munmap"), sym("wshs"), sym("wbytes")]
                        ]
                    ]
                ]
            ]
        ]
    ]]]]
}

/// Emit the ensure steps that create each fallback shard's epoll and eventfd, then spawn its reactor thread.
// local
fn xa_acr_reactor_ensure_thread_forms() -> Val {
    vec![vec![
        sym("while"),
        vec![sym("<"), sym("si"), sym("nshards")],
        vec![
            sym("impl"),
            vec![
                sym("apple"),
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("sb"), sym("i64"), vec![sym("+"), sym("shards"), vec![sym("shl"), sym("si"), 7]]],
                        vec![sym("epfd"), sym("i64"), vec![sym("call"), "rt_acr_sys_epoll_create1", 524288]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("<"), sym("epfd"), 0],
                        vec![
                            sym("progn"),
                            vec![sym("call-void"), "rt_spin_unlock", sym("lk")],
                            vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "acr_d_msg_reactor_init_err"]],
                            vec![sym("ret")]
                        ]
                    ],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 8, sym("epfd")],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 16, -1]
                ]
            ],
            vec![
                sym("portable"),
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("sb"), sym("i64"), vec![sym("+"), sym("shards"), vec![sym("shl"), sym("si"), 7]]],
                        vec![sym("epfd"), sym("i64"), vec![sym("call"), "rt_acr_sys_epoll_create1", 524288]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("<"), sym("epfd"), 0],
                        vec![
                            sym("progn"),
                            vec![sym("call-void"), "rt_spin_unlock", sym("lk")],
                            vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "acr_d_msg_reactor_init_err"]],
                            vec![sym("ret")]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("evfd"), sym("i64"), vec![sym("call"), "rt_acr_sys_eventfd2", 0, 526336]]],
                        vec![
                            sym("if"),
                            vec![sym("<"), sym("evfd"), 0],
                            vec![
                                sym("progn"),
                                vec![sym("sys-void"), sym("close"), sym("epfd")],
                                vec![sym("call-void"), "rt_spin_unlock", sym("lk")],
                                vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "acr_d_msg_reactor_init_err"]],
                                vec![sym("ret")]
                            ]
                        ],
                        vec![sym("call-void"), "rt_acr_reactor_pack_ev", sym("ev_i"), 1, 0],
                        vec![
                            sym("if"),
                            vec![
                                sym("<"),
                                vec![sym("call"), "rt_acr_sys_epoll_ctl", sym("epfd"), 1, sym("evfd"), sym("ev_i")],
                                0
                            ],
                            vec![
                                sym("progn"),
                                vec![sym("sys-void"), sym("close"), sym("evfd")],
                                vec![sym("sys-void"), sym("close"), sym("epfd")],
                                vec![sym("call-void"), "rt_spin_unlock", sym("lk")],
                                vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "acr_d_msg_reactor_init_err"]],
                                vec![sym("ret")]
                            ]
                        ],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 8, sym("epfd")],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 16, sym("evfd")]
                    ]
                ]
            ]
        ],
        vec![sym("set!"), sym("si"), vec![sym("+"), sym("si"), 1]]
    ], vec![
        sym("impl"),
        vec![sym("apple"), vec![sym("progn")]],
        vec![sym("android"), vec![sym("progn")]],
        vec![
            sym("portable"),
            vec![
                sym("if"),
                vec![sym("and"), vec![sym("!="), sym("uring_req"), 0], vec![sym("=="), sym("inline_ring"), 0]],
                vec![sym("call-void"), "rt_acr_uring_init_shards", sym("shards"), sym("nshards")]
            ]
        ]
    ], vec![sym("set!"), sym("si"), 0], vec![
        sym("while"),
        vec![sym("<"), sym("si"), sym("nshards")],
        vec![
            sym("impl"),
            vec![
                sym("apple"),
                vec![
                    sym("let"),
                    vec![
                        vec![sym("sb"), sym("i64"), vec![sym("+"), sym("shards"), vec![sym("shl"), sym("si"), 7]]],
                        vec![sym("tc"), sym("i64"), vec![sym("call"), "rt_w2p_alloc_thread_tc", 0, 3, 0, 0, 0, 0, 0]],
                        vec![sym("tid_out"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 8]]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("tc"), 0],
                        vec![
                            sym("progn"),
                            vec![sym("call-void"), "rt_spin_unlock", sym("lk")],
                            vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "acr_d_msg_reactor_init_err"]],
                            vec![sym("ret")]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("<"),
                            vec![
                                sym("call"),
                                "rt_pal_thread_spawn_tc",
                                vec![sym("sym-addr"), "rt_acr_reactor_entry"],
                                sym("sb"),
                                sym("tc"),
                                sym("tid_out")
                            ],
                            0
                        ],
                        vec![
                            sym("progn"),
                            vec![sym("sys-void"), sym("munmap"), sym("tc"), 131072],
                            vec![sym("call-void"), "rt_spin_unlock", sym("lk")],
                            vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "acr_d_msg_reactor_init_err"]],
                            vec![sym("ret")]
                        ]
                    ]
                ]
            ],
            vec![
                sym("android"),
                vec![
                    sym("let"),
                    vec![
                        vec![sym("sb"), sym("i64"), vec![sym("+"), sym("shards"), vec![sym("shl"), sym("si"), 7]]],
                        vec![sym("tc"), sym("i64"), vec![sym("call"), "rt_w2p_alloc_thread_tc", 0, 3, 0, 0, 0, 0, 0]],
                        vec![sym("tid_out"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 8]]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("tc"), 0],
                        vec![
                            sym("progn"),
                            vec![sym("call-void"), "rt_spin_unlock", sym("lk")],
                            vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "acr_d_msg_reactor_init_err"]],
                            vec![sym("ret")]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("<"),
                            vec![
                                sym("call"),
                                "rt_pal_thread_spawn_tc",
                                vec![sym("sym-addr"), "rt_acr_reactor_entry"],
                                sym("sb"),
                                sym("tc"),
                                sym("tid_out")
                            ],
                            0
                        ],
                        vec![
                            sym("progn"),
                            vec![sym("sys-void"), sym("munmap"), sym("tc"), 131072],
                            vec![sym("call-void"), "rt_spin_unlock", sym("lk")],
                            vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "acr_d_msg_reactor_init_err"]],
                            vec![sym("ret")]
                        ]
                    ]
                ]
            ],
            vec![
                sym("portable"),
                vec![
                    sym("let"),
                    vec![
                        vec![sym("sb"), sym("i64"), vec![sym("+"), sym("shards"), vec![sym("shl"), sym("si"), 7]]],
                        vec![sym("stk"), sym("i64"), vec![sym("sys"), sym("mmap"), 0, 524288, 3, 34, -1, 0]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("or"), vec![sym("<="), sym("stk"), 0], vec![sym("u>"), sym("stk"), -4096]],
                        vec![
                            sym("progn"),
                            vec![sym("call-void"), "rt_spin_unlock", sym("lk")],
                            vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "acr_d_msg_reactor_init_err"]],
                            vec![sym("ret")]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("<"), vec![sym("sys"), sym("mprotect"), sym("stk"), 4096, 0], 0],
                        vec![
                            sym("progn"),
                            vec![sym("sys-void"), sym("munmap"), sym("stk"), 524288],
                            vec![sym("call-void"), "rt_spin_unlock", sym("lk")],
                            vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "acr_d_msg_reactor_init_err"]],
                            vec![sym("ret")]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("tc"),
                                sym("i64"),
                                vec![sym("call"), "rt_w2p_alloc_thread_tc", 0, 3, 0, vec![sym("+"), sym("stk"), 65536], 0, 0, 0]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("tc"), 0],
                            vec![
                                sym("progn"),
                                vec![sym("sys-void"), sym("munmap"), sym("stk"), 524288],
                                vec![sym("call-void"), "rt_spin_unlock", sym("lk")],
                                vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "acr_d_msg_reactor_init_err"]],
                                vec![sym("ret")]
                            ]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("ring"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 40]],
                                vec![
                                    sym("entry"),
                                    sym("i64"),
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), sym("ring"), 0],
                                        vec![sym("sym-addr"), "rt_acr_reactor_entry"],
                                        vec![sym("sym-addr"), "rt_acr_uring_entry"]
                                    ]
                                ],
                                vec![
                                    sym("tid"),
                                    sym("i64"),
                                    vec![
                                        sym("call"),
                                        "rt_clone_thread",
                                        sym("entry"),
                                        sym("sb"),
                                        vec![sym("+"), sym("stk"), 524272],
                                        sym("tc")
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("<"), sym("tid"), 0],
                                vec![
                                    sym("progn"),
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), sym("ring"), 0],
                                        vec![sym("call-void"), "rt_acr_uring_dispose", sym("ring")]
                                    ],
                                    vec![sym("sys-void"), sym("munmap"), sym("tc"), 131072],
                                    vec![sym("sys-void"), sym("munmap"), sym("stk"), 524288],
                                    vec![sym("call-void"), "rt_spin_unlock", sym("lk")],
                                    vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "acr_d_msg_reactor_init_err"]],
                                    vec![sym("ret")]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        vec![sym("set!"), sym("si"), vec![sym("+"), sym("si"), 1]]
    ]]
}

/// Emit the dedicated reactor thread loop and lazy reactor initialization.
// local
fn xa_acr_reactor_core_ensure_routines() -> Val {
    vec![vec![sym("routine"), "rt_acr_reactor_entry", vec![vec![sym("sb"), sym("i64")]], sym("->"), None, vec![sym("attrs"), sym("noguard")], vec![sym("let"), vec![vec![sym("epfd"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 8]], vec![sym("ev_buf"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 1024]]], vec![sym("ts"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 16]]], vec![sym("need_drain"), sym("i64"), 0], vec![sym("spin"), sym("i64"), 0], vec![sym("rspin"), sym("i64"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_reactor_rspin"]], 0]]], vec![sym("while"), vec![sym("=="), 1, 1], vec![sym("impl"), vec![sym("acr-lib"), vec![sym("if"), vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_lib_stopping"]], 0], 0], vec![sym("break")]]]], vec![sym("if"), vec![sym("!="), sym("need_drain"), 0], vec![sym("progn"), vec![sym("call-void"), "rt_acr_reactor_evfd_drain", sym("sb")], vec![sym("set!"), sym("need_drain"), 0]]], vec![sym("let*"), vec![vec![sym("next"), sym("i64"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 32]], vec![sym("now"), sym("i64"), vec![sym("if"), vec![sym("=="), sym("next"), 0], 0, vec![sym("call"), "rt_acr_now_ns"]]]], vec![sym("if"), vec![sym("and"), vec![sym("!="), sym("next"), 0], vec![sym("or"), vec![sym("<"), sym("now"), 0], vec![sym("<="), sym("next"), sym("now")]]], vec![sym("set!"), sym("next"), vec![sym("call"), "rt_acr_reactor_expire", sym("sb"), vec![sym("if"), vec![sym("<"), sym("now"), 0], 9223372036854775807, sym("now")]]]], vec![sym("let*"), vec![vec![sym("ns"), sym("i64"), vec![sym("if"), vec![sym(">"), sym("spin"), 0], 0, vec![sym("call"), "rt_acr_reactor_timeout_ns", sym("next"), sym("now")]]], vec![sym("n"), sym("i64"), vec![sym("call"), "rt_acr_reactor_epoll_wait", sym("epfd"), sym("ev_buf"), sym("ns"), sym("ts")]]], vec![sym("if"), vec![sym("and"), vec![sym("<"), sym("n"), 0], vec![sym("!="), sym("n"), -4]], vec![sym("progn"), vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("ts")], 0, 0], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("ts")], 8, 1000000], vec![sym("sys-void"), sym("nanosleep"), sym("ts"), 0]]], vec![sym("if"), vec![sym(">"), sym("n"), 0], vec![sym("progn"), vec![sym("set!"), sym("need_drain"), vec![sym("and"), vec![sym("call"), "rt_acr_reactor_dispatch", sym("sb"), sym("ev_buf"), sym("n")], 1]], vec![sym("set!"), sym("spin"), sym("rspin")]], vec![sym("if"), vec![sym(">"), sym("spin"), 0], vec![sym("set!"), sym("spin"), vec![sym("-"), sym("spin"), 1]]]]]]]]], vec![sym("routine"), "rt_acr_reactor_ensure", None, sym("->"), None, vec![sym("attrs"), sym("noguard")], vec![sym("if"), vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_reactor_inited"]], 0], 0], vec![sym("ret")]], vec![sym("call-void"), "rt_w2p_enter_multicore"], vec![sym("let"), vec![vec![sym("lk"), sym("i64"), vec![sym("sym-addr"), "acr_reactor_init_lock"]]], vec![sym("call-void"), "rt_spin_lock", sym("lk")], vec![sym("if"), vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_reactor_inited"]], 0], 0], vec![sym("progn"), vec![sym("call-void"), "rt_spin_unlock", sym("lk")], vec![sym("ret")]]], vec![sym("let*"), vec![vec![sym("uring_req"), sym("i64"), vec![sym("call"), "rt_acr_parse_env_u64", vec![sym("val->i64"), vec![sym("data"), "acr_d_env_uring"]], 19, 0, 0, 1]], vec![sym("explicit_n"), sym("i64"), vec![sym("call"), "rt_acr_parse_env_u64", vec![sym("val->i64"), vec![sym("data"), "acr_d_env_reactors"]], 19, 0, 1, 16]], vec![sym("sim_on"), sym("i64"), vec![sym("if"), vec![sym("or"), vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_sim_seed"]], 0], 0], vec![sym("!="), vec![sym("call"), "rt_acr_parse_sim_seed"], 0]], 1, 0]], vec![sym("inline_ring"), sym("i64"), vec![sym("if"), vec![sym("and"), vec![sym("!="), sym("uring_req"), 0], vec![sym("=="), sym("explicit_n"), 0], vec![sym("=="), sym("sim_on"), 0]], vec![sym("call"), "rt_acr_uring_choose_mode"], 0]], vec![sym("nshards"), sym("i64"), vec![sym("if"), vec![sym("!="), sym("explicit_n"), 0], sym("explicit_n"), vec![sym("if"), vec![sym("and"), vec![sym("!="), sym("uring_req"), 0], vec![sym("=="), sym("inline_ring"), 0]], 4, 1]]]], vec![sym("if"), vec![sym("=="), sym("inline_ring"), 12801], vec![sym("call"), "rt_acr_upb_choose"]], vec![sym("let"), vec![vec![sym("shards"), sym("i64"), vec![sym("sys"), sym("mmap"), 0, 4096, 3, 34, -1, 0]]], vec![sym("if"), vec![sym("or"), vec![sym("<="), sym("shards"), 0], vec![sym("u>"), sym("shards"), -4096]], vec![sym("progn"), vec![sym("call-void"), "rt_spin_unlock", sym("lk")], vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "acr_d_msg_reactor_init_err"]], vec![sym("ret")]]], vec![sym("let"), vec![vec![sym("fst"), sym("i64"), vec![sym("sys"), sym("mmap"), 0, 67108864, 3, 16418, -1, 0]]], vec![sym("if"), vec![sym("or"), vec![sym("<="), sym("fst"), 0], vec![sym("u>"), sym("fst"), -4096]], vec![sym("progn"), vec![sym("sys-void"), sym("munmap"), sym("shards"), 4096], vec![sym("call-void"), "rt_spin_unlock", sym("lk")], vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "acr_d_msg_reactor_init_err"]], vec![sym("ret")]]], vec![sym("impl"), vec![sym("linux-kernel"), vec![sym("call"), "rt_acr_madvise", sym("fst"), 67108864, 15]], vec![sym("portable"), vec![sym("progn")]]], vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_reactor_fdst"]], 0, sym("fst")], vec![sym("let"), vec![vec![sym("rspin_n"), sym("i64"), vec![sym("call"), "rt_acr_parse_env_u64", vec![sym("val->i64"), vec![sym("data"), "acr_d_env_rspin"]], 23, 0, 0, 4096]]], vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_reactor_rspin"]], 0, sym("rspin_n")]], vec![sym("let"), vec![vec![sym("si"), sym("i64"), 0], vec![sym("ev_i"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 16]]]], unquote_splicing(xa_acr_reactor_ensure_thread_forms()), unquote_splicing(xa_acr_reactor_ensure_worker_forms()), vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_reactor_nshards"]], 0, sym("nshards")], vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_reactor_shard_base"]], 0, sym("shards")], vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_reactor_inited"]], 0, 1], vec![sym("call-void"), "rt_spin_unlock", sym("lk")]]]]]]]]
}

/// Emit ring test counters, shard selection and the wait-fd entry points.
// local
fn xa_acr_reactor_core_wait_fd_routines() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_acr_uring_test_stat",
            vec![vec![sym("which"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("if"), vec![sym("=="), sym("which"), 5], vec![sym("tailcall"), "rt_acr_uring_probe_multi"]],
            vec![
                sym("if"),
                vec![sym("=="), sym("which"), 8],
                vec![
                    sym("ret"),
                    vec![
                        sym("load-acq"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_uring_eexist"]],
                        0
                    ]
                ]
            ],
            vec![
                sym("if"),
                vec![
                    sym("or"),
                    vec![sym("u>"), sym("which"), 13],
                    vec![
                        sym("=="),
                        vec![
                            sym("load-acq"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_reactor_inited"]],
                            0
                        ],
                        0
                    ]
                ],
                vec![sym("ret"), 0]
            ],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("ws"),
                        sym("i64"),
                        vec![
                            sym("load-acq"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_reactor_wshards"]],
                            0
                        ]
                    ],
                    vec![
                        sym("nw"),
                        sym("i64"),
                        vec![
                            sym("load-acq"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_reactor_nwshards"]],
                            0
                        ]
                    ],
                    vec![sym("i"), sym("i64"), 0],
                    vec![sym("n"), sym("i64"), 0]
                ],
                vec![
                    sym("while"),
                    vec![sym("and"), vec![sym("!="), sym("ws"), 0], vec![sym("<"), sym("i"), sym("nw")]],
                    vec![
                        sym("let"),
                        vec![vec![sym("sb"), sym("i64"), vec![sym("+"), sym("ws"), vec![sym("shl"), sym("i"), 7]]]],
                        vec![sym("call-void"), "rt_spin_lock", sym("sb")],
                        vec![
                            sym("let"),
                            vec![vec![sym("r"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 48]]],
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("r"), 0],
                                vec![
                                    sym("if"),
                                    vec![sym("or"), vec![sym("=="), sym("which"), 7], vec![sym("=="), sym("which"), 11]],
                                    vec![
                                        sym("if"),
                                        vec![
                                            sym("and"),
                                            vec![
                                                sym("!="),
                                                vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 240], 8192],
                                                0
                                            ],
                                            vec![
                                                sym("or"),
                                                vec![sym("=="), sym("which"), 7],
                                                vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 232], 0]
                                            ]
                                        ],
                                        vec![sym("set!"), sym("n"), vec![sym("+"), sym("n"), 1]]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym(">="), sym("which"), 9],
                                        vec![
                                            sym("set!"),
                                            sym("n"),
                                            vec![
                                                sym("+"),
                                                sym("n"),
                                                vec![
                                                    sym("load"),
                                                    sym("i64"),
                                                    vec![sym("i64->ptr"), sym("r")],
                                                    vec![
                                                        sym("if"),
                                                        vec![sym("=="), sym("which"), 12],
                                                        264,
                                                        vec![
                                                            sym("if"),
                                                            vec![sym("=="), sym("which"), 13],
                                                            312,
                                                            vec![sym("+"), 248, vec![sym("shl"), vec![sym("-"), sym("which"), 9], 3]]
                                                        ]
                                                    ]
                                                ]
                                            ]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym(">="), sym("which"), 4],
                                            vec![
                                                sym("let"),
                                                vec![vec![sym("sp"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 184]]],
                                                vec![
                                                    sym("while"),
                                                    vec![sym("!="), sym("sp"), 0],
                                                    vec![
                                                        sym("if"),
                                                        vec![
                                                            sym("or"),
                                                            vec![sym("=="), sym("which"), 4],
                                                            vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sp")], 56], 0]
                                                        ],
                                                        vec![sym("set!"), sym("n"), vec![sym("+"), sym("n"), 1]]
                                                    ],
                                                    vec![sym("set!"), sym("sp"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sp")], 40]]
                                                ]
                                            ],
                                            vec![
                                                sym("set!"),
                                                sym("n"),
                                                vec![
                                                    sym("+"),
                                                    sym("n"),
                                                    vec![
                                                        sym("if"),
                                                        vec![sym("=="), sym("which"), 0],
                                                        1,
                                                        vec![
                                                            sym("load"),
                                                            sym("i64"),
                                                            vec![sym("i64->ptr"), sym("r")],
                                                            vec![sym("+"), 184, vec![sym("shl"), sym("which"), 3]]
                                                        ]
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        vec![sym("call-void"), "rt_spin_unlock", sym("sb")]
                    ],
                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                ],
                vec![sym("ret"), sym("n")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_uring_shards",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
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
                vec![sym("ret"), 0]
            ],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("base"),
                        sym("i64"),
                        vec![
                            sym("load-acq"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_reactor_shard_base"]],
                            0
                        ]
                    ],
                    vec![
                        sym("ns"),
                        sym("i64"),
                        vec![
                            sym("load-acq"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_reactor_nshards"]],
                            0
                        ]
                    ],
                    vec![sym("i"), sym("i64"), 0],
                    vec![sym("n"), sym("i64"), 0]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("i"), sym("ns")],
                    vec![
                        sym("if"),
                        vec![
                            sym("!="),
                            vec![
                                sym("load-acq"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("+"), sym("base"), vec![sym("shl"), sym("i"), 7]]],
                                40
                            ],
                            0
                        ],
                        vec![sym("set!"), sym("n"), vec![sym("+"), sym("n"), 1]]
                    ],
                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("ws"),
                            sym("i64"),
                            vec![
                                sym("load-acq"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_reactor_wshards"]],
                                0
                            ]
                        ],
                        vec![
                            sym("nw"),
                            sym("i64"),
                            vec![
                                sym("load-acq"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_reactor_nwshards"]],
                                0
                            ]
                        ]
                    ],
                    vec![sym("set!"), sym("i"), 0],
                    vec![
                        sym("while"),
                        vec![sym("and"), vec![sym("!="), sym("ws"), 0], vec![sym("<"), sym("i"), sym("nw")]],
                        vec![
                            sym("if"),
                            vec![
                                sym("!="),
                                vec![
                                    sym("load-acq"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), vec![sym("+"), sym("ws"), vec![sym("shl"), sym("i"), 7]]],
                                    48
                                ],
                                0
                            ],
                            vec![sym("set!"), sym("n"), vec![sym("+"), sym("n"), 1]]
                        ],
                        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                    ]
                ],
                vec![sym("ret"), sym("n")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_reactor_wait_fd_key",
            vec![
                vec![sym("fd"), sym("i64")],
                vec![sym("events_mask"), sym("i64")],
                vec![sym("timeout_ms"), sym("i64")],
                vec![sym("close_key"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("if"), vec![sym("<"), sym("fd"), 0], vec![sym("ret"), -9]],
            vec![
                sym("if"),
                vec![sym("=="), sym("timeout_ms"), 0],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("pfd"), sym("ptr"), vec![sym("alloca"), 8]],
                        vec![sym("ts"), sym("ptr"), vec![sym("alloca"), 16]]
                    ],
                    vec![sym("store"), sym("i32"), sym("pfd"), 0, vec![sym("trunc"), sym("i32"), sym("fd")]],
                    vec![sym("store"), sym("i16"), sym("pfd"), 4, vec![sym("trunc"), sym("i16"), sym("events_mask")]],
                    vec![sym("store"), sym("i16"), sym("pfd"), 6, vec![sym("trunc"), sym("i16"), 0]],
                    vec![sym("store"), sym("i64"), sym("ts"), 0, 0],
                    vec![sym("store"), sym("i64"), sym("ts"), 8, 0],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("prc"),
                                sym("i64"),
                                vec![
                                    sym("sys"),
                                    sym("ppoll"),
                                    vec![sym("ptr->i64"), sym("pfd")],
                                    1,
                                    vec![sym("ptr->i64"), sym("ts")],
                                    0,
                                    8
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym(">"), sym("prc"), 0],
                            vec![
                                sym("ret"),
                                vec![sym("and"), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i16"), sym("pfd"), 6]], 65535]
                            ],
                            vec![sym("ret"), sym("prc")]
                        ]
                    ]
                ]
            ],
            vec![
                sym("let"),
                vec![vec![sym("dl"), sym("i64"), 0]],
                vec![
                    sym("if"),
                    vec![sym(">"), sym("timeout_ms"), 0],
                    vec![
                        sym("let"),
                        vec![vec![sym("now"), sym("i64"), vec![sym("call"), "rt_acr_now_ns"]]],
                        vec![sym("if"), vec![sym("<"), sym("now"), 0], vec![sym("ret"), sym("now")]],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("tc"),
                                    sym("i64"),
                                    vec![sym("if"), vec![sym(">"), sym("timeout_ms"), 86400000], 86400000, sym("timeout_ms")]
                                ]
                            ],
                            vec![sym("set!"), sym("dl"), vec![sym("+"), sym("now"), vec![sym("*"), sym("tc"), 1000000]]]
                        ]
                    ]
                ],
                vec![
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
        vec![
            sym("routine"),
            "rt_acr_reactor_wait_fd_dl",
            vec![
                vec![sym("fd"), sym("i64")],
                vec![sym("events_mask"), sym("i64")],
                vec![sym("dl_ns"), sym("i64")],
                vec![sym("close_key"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("if"), vec![sym("<"), sym("fd"), 0], vec![sym("ret"), -9]],
            vec![
                sym("tailcall"),
                "rt_acr_reactor_wait_impl",
                sym("fd"),
                sym("events_mask"),
                vec![sym("if"), vec![sym("<"), sym("dl_ns"), 0], 0, sym("dl_ns")],
                sym("close_key"),
                0,
                1
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_reactor_wait_fd_tok",
            vec![
                vec![sym("fd"), sym("i64")],
                vec![sym("events_mask"), sym("i64")],
                vec![sym("dl_ns"), sym("i64")],
                vec![sym("close_key"), sym("i64")],
                vec![sym("dtok"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("if"), vec![sym("<"), sym("fd"), 0], vec![sym("ret"), -9]],
            vec![
                sym("tailcall"),
                "rt_acr_reactor_wait_impl",
                sym("fd"),
                sym("events_mask"),
                vec![sym("if"), vec![sym("<"), sym("dl_ns"), 0], 0, sym("dl_ns")],
                sym("close_key"),
                0,
                vec![sym("or"), 1, vec![sym("shl"), sym("dtok"), 1]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_reactor_wait_fd_rel",
            vec![
                vec![sym("fd"), sym("i64")],
                vec![sym("events_mask"), sym("i64")],
                vec![sym("rel_p"), sym("i64")],
                vec![sym("close_key"), sym("i64")],
                vec![sym("dtok"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("if"), vec![sym("<"), sym("fd"), 0], vec![sym("ret"), -9]],
            vec![
                sym("tailcall"),
                "rt_acr_reactor_wait_impl",
                sym("fd"),
                sym("events_mask"),
                vec![sym("-"), 0, sym("rel_p")],
                sym("close_key"),
                0,
                vec![sym("or"), 1, vec![sym("shl"), sym("dtok"), 1]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_reactor_wait_op",
            vec![
                vec![sym("fd"), sym("i64")],
                vec![sym("events_mask"), sym("i64")],
                vec![sym("deadline"), sym("i64")],
                vec![sym("tmo_ms"), sym("i64")],
                vec![sym("close_key"), sym("i64")],
                vec![sym("key2"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64"), sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("if"), vec![sym("<"), sym("fd"), 0], vec![sym("ret"), -9, sym("deadline")]],
            vec![
                sym("if"),
                vec![sym("<"), sym("tmo_ms"), 0],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("r0"),
                            sym("i64"),
                            vec![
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
                    vec![sym("ret"), sym("r0"), sym("deadline")]
                ]
            ],
            vec![
                sym("let-mv"),
                vec![vec![sym("d2"), sym("i64")], vec![sym("w2"), sym("i64")]],
                vec![sym("call"), "rt_acr_net_wait_dl", sym("deadline"), sym("tmo_ms")],
                vec![sym("if"), vec![sym("<"), sym("w2"), 0], vec![sym("ret"), 0, sym("deadline")]],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("r2"),
                            sym("i64"),
                            vec![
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
                    vec![sym("ret"), sym("r2"), sym("d2")]
                ]
            ]
        ]
    ]
}

/// Emit epoll waiter linking, the wait core and waiter publication.
// local
fn xa_acr_reactor_core_publish_routines() -> Val {
    vec![vec![sym("routine"), "rt_acr_reactor_epoll_link_locked", vec![vec![sym("sb"), sym("i64")], vec![sym("w"), sym("i64")], vec![sym("persist"), sym("i64")]], sym("->"), vec![sym("i64")], vec![sym("attrs"), sym("noguard")], vec![
        sym("if"),
        vec![sym("<"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 16], 0],
        vec![
            sym("progn"),
            vec![sym("call-void"), "rt_acr_reactor_link_locked", vec![sym("+"), sym("sb"), 24], sym("w")],
            vec![sym("ret"), 0]
        ]
    ], vec![sym("let*"), vec![
        vec![sym("epfd"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 8]],
        vec![sym("whd"), sym("i64"), vec![sym("+"), sym("sb"), 24]],
        vec![sym("fd"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 16]],
        vec![sym("events"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 24]],
        vec![sym("ev"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 16]]]
    ], vec![
        sym("if"),
        vec![
            sym("or"),
            vec![sym("!="), sym("persist"), 0],
            vec![sym("!="), vec![sym("call"), "rt_acr_reactor_fd_et_locked", sym("fd")], 0]
        ],
        vec![
            sym("let*"),
            vec![
                vec![
                    sym("fdst"),
                    sym("i64"),
                    vec![
                        sym("if"),
                        vec![sym("u<"), sym("fd"), 1048576],
                        vec![
                            sym("load-acq"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_reactor_fdst"]],
                            0
                        ],
                        0
                    ]
                ],
                vec![
                    sym("sp"),
                    sym("i64"),
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("fdst"), 0],
                        vec![sym("+"), sym("fdst"), vec![sym("shl"), sym("fd"), 6]],
                        0
                    ]
                ],
                vec![
                    sym("st"),
                    sym("i64"),
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("sp"), 0],
                        0,
                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("sp")], 0]]
                    ]
                ]
            ],
            vec![sym("if"), vec![sym("=="), sym("sp"), 0], vec![sym("ret"), -9]],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("and"), sym("st"), 128], 0],
                vec![
                    sym("let*"),
                    vec![
                        vec![
                            sym("g1"),
                            sym("i64"),
                            vec![sym("and"), vec![sym("+"), vec![sym("shr"), sym("st"), 8], 1], 16777215]
                        ],
                        vec![sym("gen"), sym("i64"), vec![sym("if"), vec![sym("=="), sym("g1"), 0], 1, sym("g1")]]
                    ],
                    vec![
                        sym("call-void"),
                        "rt_acr_reactor_pack_ev",
                        sym("ev"),
                        2147491847,
                        vec![sym("or"), vec![sym("shl"), sym("gen"), 32], vec![sym("+"), sym("fd"), 1]]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("rc"),
                                sym("i64"),
                                vec![sym("call"), "rt_acr_sys_epoll_ctl", sym("epfd"), 1, sym("fd"), sym("ev")]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("rc"), -17],
                            vec![
                                sym("set!"),
                                sym("rc"),
                                vec![sym("call"), "rt_acr_sys_epoll_ctl", sym("epfd"), 3, sym("fd"), sym("ev")]
                            ]
                        ],
                        vec![sym("if"), vec![sym("<"), sym("rc"), 0], vec![sym("ret"), sym("rc")]]
                    ],
                    vec![
                        sym("store-rel"),
                        sym("i32"),
                        vec![sym("i64->ptr"), sym("sp")],
                        4,
                        vec![
                            sym("trunc"),
                            sym("i32"),
                            vec![
                                sym("and"),
                                vec![
                                    sym("+"),
                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("sp")], 4]],
                                    1
                                ],
                                2147483647
                            ]
                        ]
                    ],
                    vec![
                        sym("set!"),
                        sym("st"),
                        vec![
                            sym("or"),
                            vec![sym("shl"), sym("gen"), 8],
                            vec![sym("or"), 128, vec![sym("and"), sym("st"), 32]]
                        ]
                    ],
                    vec![
                        sym("store"),
                        sym("i32"),
                        vec![sym("i64->ptr"), sym("sp")],
                        0,
                        vec![sym("trunc"), sym("i32"), sym("st")]
                    ]
                ]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("mask"), sym("i64"), vec![sym("or"), vec![sym("and"), sym("events"), 5], 24]],
                    vec![sym("ready"), sym("i64"), vec![sym("and"), sym("st"), sym("mask")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("ready"), 0],
                    vec![
                        sym("progn"),
                        vec![
                            sym("store"),
                            sym("i32"),
                            vec![sym("i64->ptr"), sym("sp")],
                            0,
                            vec![sym("trunc"), sym("i32"), vec![sym("and"), sym("st"), vec![sym("xor"), sym("mask"), -1]]]
                        ],
                        vec![sym("ret"), sym("ready")]
                    ]
                ]
            ],
            vec![
                sym("let"),
                vec![
                    vec![sym("old_hd"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("whd")], 0]],
                    vec![sym("fh"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sp")], 8]],
                    vec![sym("owner"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 64]]
                ],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 0, sym("old_hd")],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 8, 0],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("old_hd"), 0],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("old_hd")], 8, sym("w")]
                ],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("whd")], 0, sym("w")],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 120, sym("fh")],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 128, 0],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("fh"), 0],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("fh")], 128, sym("w")]
                ],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("sp")], 8, sym("w")],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("owner"), 0],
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
                            vec![
                                sym("and"),
                                vec![sym("!="), sym("cw"), 0],
                                vec![
                                    sym("=="),
                                    vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cw")], 72], 1],
                                    sym("owner")
                                ]
                            ],
                            vec![
                                sym("store-rel"),
                                sym("i64"),
                                vec![sym("i64->ptr"), sym("sb")],
                                32,
                                vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 32], 1]
                            ],
                            vec![sym("xadd"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 32, 1]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("let"),
            vec![vec![sym("comb"), sym("i64"), sym("events")], vec![sym("gen"), sym("i64"), 0]],
            vec![
                sym("let-mv"),
                vec![vec![sym("s0"), sym("i64")], vec![sym("noff"), sym("i64")]],
                vec![sym("call"), "rt_acr_reactor_fd_iter", sym("whd"), sym("fd")],
                vec![
                    sym("let"),
                    vec![vec![sym("scan"), sym("i64"), sym("s0")]],
                    vec![
                        sym("while"),
                        vec![sym("!="), sym("scan"), 0],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("scan")], 16], sym("fd")],
                                vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("scan")], 112], 0]
                            ],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("set!"),
                                    sym("comb"),
                                    vec![sym("or"), sym("comb"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("scan")], 24]]
                                ],
                                vec![
                                    sym("set!"),
                                    sym("gen"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("scan")], 136]
                                ]
                            ]
                        ],
                        vec![
                            sym("set!"),
                            sym("scan"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("scan"), sym("noff")]], 0]
                        ]
                    ]
                ]
            ],
            vec![
                sym("if"),
                vec![sym("=="), sym("gen"), 0],
                vec![
                    sym("progn"),
                    vec![
                        sym("set!"),
                        sym("gen"),
                        vec![
                            sym("or"),
                            vec![
                                sym("and"),
                                vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 120], 1],
                                1073741823
                            ],
                            1073741824
                        ]
                    ],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 120, sym("gen")]
                ]
            ],
            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 136, sym("gen")],
            vec![
                sym("call-void"),
                "rt_acr_reactor_pack_ev",
                sym("ev"),
                vec![sym("or"), sym("comb"), 1073741824],
                vec![sym("or"), vec![sym("shl"), sym("gen"), 32], vec![sym("+"), sym("fd"), 1]]
            ],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("rc"),
                        sym("i64"),
                        vec![sym("call"), "rt_acr_sys_epoll_ctl", sym("epfd"), 1, sym("fd"), sym("ev")]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("rc"), -17],
                    vec![
                        sym("set!"),
                        sym("rc"),
                        vec![sym("call"), "rt_acr_sys_epoll_ctl", sym("epfd"), 3, sym("fd"), sym("ev")]
                    ]
                ],
                vec![sym("if"), vec![sym("<"), sym("rc"), 0], vec![sym("ret"), sym("rc")]]
            ],
            vec![sym("call-void"), "rt_acr_reactor_link_locked", sym("whd"), sym("w")]
        ]
    ], vec![sym("ret"), 0]]], vec![
        sym("routine"),
        "rt_acr_reactor_wait_impl",
        vec![
            vec![sym("fd"), sym("i64")],
            vec![sym("events_mask"), sym("i64")],
            vec![sym("dl0"), sym("i64")],
            vec![sym("close_key"), sym("i64")],
            vec![sym("key2"), sym("i64")],
            vec![sym("persist"), sym("i64")]
        ],
        sym("->"),
        vec![sym("i64")],
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("if"),
            vec![sym("=="), sym("key2"), 0],
            vec![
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
        vec![sym("xadd"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_reactor_k2n"]], 0, 1],
        vec![sym("fence")],
        vec![
            sym("let"),
            vec![
                vec![
                    sym("r"),
                    sym("i64"),
                    vec![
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
            vec![
                sym("xadd"),
                sym("i64"),
                vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_reactor_k2n"]],
                0,
                -1
            ],
            vec![sym("ret"), sym("r")]
        ]
    ], vec![
        sym("routine"),
        "rt_acr_reactor_publish_wait",
        vec![
            vec![sym("sb"), sym("i64")],
            vec![sym("owner"), sym("i64")],
            vec![sym("dl"), sym("i64")],
            vec![sym("on_ring"), sym("i64")]
        ],
        sym("->"),
        None,
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("let"),
            vec![
                vec![sym("earlier"), sym("i64"), 0],
                vec![sym("kick"), sym("i64"), 0],
                vec![sym("target"), sym("i64"), 0],
                vec![sym("mode"), sym("i64"), 0],
                vec![sym("wake_peer"), sym("i64"), 0]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("cw"),
                        sym("i64"),
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("owner"), 0],
                            0,
                            vec![
                                sym("load"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("+"), vec![sym("tc-load"), sym("base")], 122896]],
                                0
                            ]
                        ]
                    ],
                    vec![
                        sym("local"),
                        sym("i64"),
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("!="), sym("cw"), 0],
                                vec![
                                    sym("=="),
                                    vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cw")], 72], 1],
                                    sym("owner")
                                ]
                            ],
                            1,
                            0
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("dl"), 0],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("hint"),
                                sym("ptr"),
                                vec![
                                    sym("i64->ptr"),
                                    vec![sym("+"), sym("sb"), vec![sym("if"), vec![sym("=="), sym("owner"), 0], 32, 40]]
                                ]
                            ],
                            vec![sym("old"), sym("i64"), vec![sym("load"), sym("i64"), sym("hint"), 0]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("or"), vec![sym("=="), sym("old"), 0], vec![sym("<"), sym("dl"), sym("old")]],
                            vec![
                                sym("progn"),
                                vec![sym("set!"), sym("earlier"), 1],
                                vec![
                                    sym("if"),
                                    vec![sym("or"), vec![sym("=="), sym("owner"), 0], vec![sym("!="), sym("local"), 0]],
                                    vec![sym("store-rel"), sym("i64"), sym("hint"), 0, sym("dl")],
                                    vec![sym("xchg"), sym("i64"), sym("hint"), 0, sym("dl")]
                                ]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("owner"), 0],
                    vec![
                        sym("set!"),
                        sym("kick"),
                        vec![sym("if"), vec![sym("=="), sym("on_ring"), 0], sym("earlier"), 0]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("local"), 0],
                        vec![
                            sym("let"),
                            vec![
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
                                vec![sym("!="), sym("warr"), 0],
                                vec![
                                    sym("progn"),
                                    vec![
                                        sym("set!"),
                                        sym("target"),
                                        vec![sym("+"), sym("warr"), vec![sym("*"), vec![sym("-"), sym("owner"), 1], 192]]
                                    ],
                                    vec![
                                        sym("store-rel"),
                                        sym("i64"),
                                        vec![sym("i64->ptr"), sym("sb")],
                                        80,
                                        vec![sym("or"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 80], 1]
                                    ],
                                    vec![sym("set!"), sym("wake_peer"), 1],
                                    vec![
                                        sym("let"),
                                        vec![
                                            vec![
                                                sym("sleep_mode"),
                                                sym("i64"),
                                                vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("target")], 176]
                                            ]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("=="), sym("sleep_mode"), 1],
                                            vec![sym("set!"), sym("mode"), vec![sym("call"), "rt_acr_claim_worker_wake_ex", sym("target")]],
                                            vec![
                                                sym("if"),
                                                vec![sym("=="), sym("sleep_mode"), 2],
                                                vec![
                                                    sym("set!"),
                                                    sym("kick"),
                                                    vec![sym("or"), sym("earlier"), vec![sym("if"), vec![sym("=="), sym("on_ring"), 3], 1, 0]]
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
            vec![sym("call-void"), "rt_spin_unlock", sym("sb")],
            vec![
                sym("if"),
                vec![sym("!="), sym("mode"), 0],
                vec![sym("call-void"), "rt_acr_signal_worker", sym("target"), sym("mode")]
            ],
            vec![
                sym("if"),
                vec![sym("!="), sym("wake_peer"), 0],
                vec![
                    sym("progn"),
                    vec![sym("fence")],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![
                                sym("=="),
                                vec![
                                    sym("load-acq"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_steal_enabled"]],
                                    0
                                ],
                                0
                            ],
                            vec![
                                sym("!="),
                                vec![
                                    sym("load-acq"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_idle_sleepers"]],
                                    0
                                ],
                                0
                            ]
                        ],
                        vec![sym("call-void"), "rt_acr_signal_sleeping_peer", sym("target")]
                    ]
                ]
            ],
            vec![
                sym("impl"),
                vec![
                    sym("apple"),
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("kick"), 0],
                        vec![
                            sym("call-void"),
                            "rt_acr_kqueue_wake",
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 8]
                        ]
                    ]
                ],
                vec![
                    sym("portable"),
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("kick"), 0],
                        vec![sym("call-void"), "rt_acr_uring_kick", sym("sb")]
                    ]
                ]
            ]
        ]
    ]]
}

/// Return Alien-S v2 routines shared by the sharded reactor threads.
pub fn xa_acr_reactor_core_routines() -> Val {
    xa_acr_reactor_concat(
        vec![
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
}

/// Return the stack-pinned reactor wait_park routine (kept under the 150 LOC function cap).
// local
fn xa_acr_reactor_wait_park_routines() -> Val {
    vec![vec![sym("routine"), "rt_acr_reactor_wait_park", vec![
        vec![sym("fd"), sym("i64")],
        vec![sym("events_mask"), sym("i64")],
        vec![sym("dl0"), sym("i64")],
        vec![sym("close_key"), sym("i64")],
        vec![sym("key2"), sym("i64")],
        vec![sym("persist0"), sym("i64")]
    ], sym("->"), vec![sym("i64")], vec![sym("attrs"), sym("noguard")], vec![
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
    ], vec![sym("let*"), vec![
        vec![sym("persist"), sym("i64"), vec![sym("and"), sym("persist0"), 1]],
        vec![sym("dtok"), sym("i64"), vec![sym("shr"), sym("persist0"), 1]],
        vec![
            sym("rel_p"),
            sym("i64"),
            vec![sym("if"), vec![sym("<"), sym("dl0"), 0], vec![sym("-"), 0, sym("dl0")], 0]
        ],
        vec![
            sym("tns"),
            sym("i64"),
            vec![
                sym("if"),
                vec![sym("!="), sym("rel_p"), 0],
                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("rel_p")], 0],
                0
            ]
        ],
        vec![
            sym("act0"),
            sym("i64"),
            vec![
                sym("load"),
                sym("i64"),
                vec![sym("i64->ptr"), vec![sym("+"), vec![sym("tc-load"), sym("base")], 122888]],
                0
            ]
        ],
        vec![
            sym("act"),
            sym("i64"),
            vec![
                sym("if"),
                vec![sym("!="), sym("act0"), 0],
                sym("act0"),
                vec![sym("call"), "rt_acr_current_actor"]
            ]
        ],
        vec![sym("dl"), sym("i64"), vec![sym("if"), vec![sym("<="), sym("dl0"), 0], 0, sym("dl0")]],
        vec![
            sym("sb"),
            sym("i64"),
            vec![sym("call"), "rt_acr_reactor_lock_route", sym("fd"), sym("persist")]
        ],
        vec![sym("owner"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 64]],
        vec![sym("whd"), sym("i64"), vec![sym("+"), sym("sb"), 24]],
        vec![sym("w"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 152]]]
    ], vec![
        sym("if"),
        vec![sym("!="), sym("rel_p"), 0],
        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("rel_p")], 0, 0]
    ], vec![
        sym("if"),
        vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 192], 2],
        vec![
            sym("progn"),
            vec![sym("call-void"), "rt_spin_unlock", sym("sb")],
            vec![sym("call-void"), "rt_acr_tcp_fd_unpin_cur"],
            vec![sym("ret"), -4]
        ]
    ], vec![
        sym("if"),
        vec![sym("!="), sym("close_key"), 0],
        vec![
            sym("let"),
            vec![vec![sym("ux_bit"), sym("i64"), vec![sym("shl"), 1, 62]]],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("and"), sym("close_key"), sym("ux_bit")], 0],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("<"), sym("close_key"), 1048577],
                        vec![sym("u>"), sym("close_key"), 1152921504606846976],
                        vec![sym("=="), vec![sym("call"), "rt_acr_tcp_fd_live_p", vec![sym("-"), sym("close_key"), 1]], 0]
                    ],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_spin_unlock", sym("sb")],
                        vec![sym("call-void"), "rt_acr_tcp_fd_unpin_cur"],
                        vec![sym("ret"), -9]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("uh"),
                            sym("i64"),
                            vec![sym("-"), vec![sym("and"), sym("close_key"), vec![sym("-"), sym("ux_bit"), 1]], 1]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("<"), sym("uh"), 4096],
                            vec![
                                sym("!="),
                                vec![
                                    sym("load-acq"),
                                    sym("i64"),
                                    vec![
                                        sym("i64->ptr"),
                                        vec![
                                            sym("+"),
                                            vec![sym("sym-addr"), "rt_unix_fd_tab"],
                                            vec![sym("shl"), vec![sym("and"), sym("uh"), 4095], 3]
                                        ]
                                    ],
                                    0
                                ],
                                sym("uh")
                            ]
                        ],
                        vec![
                            sym("progn"),
                            vec![sym("call-void"), "rt_spin_unlock", sym("sb")],
                            vec![sym("call-void"), "rt_acr_tcp_fd_unpin_cur"],
                            vec![sym("ret"), -9]
                        ]
                    ]
                ]
            ]
        ]
    ], vec![
        sym("if"),
        vec![
            sym("and"),
            vec![sym("!="), sym("key2"), 0],
            vec![
                sym("or"),
                vec![sym("<"), sym("key2"), 1048577],
                vec![sym("u>"), sym("key2"), 1152921504606846976],
                vec![sym("=="), vec![sym("call"), "rt_acr_tcp_fd_live_p", vec![sym("-"), sym("key2"), 1]], 0]
            ]
        ],
        vec![
            sym("progn"),
            vec![sym("call-void"), "rt_spin_unlock", sym("sb")],
            vec![sym("call-void"), "rt_acr_tcp_fd_unpin_cur"],
            vec![sym("ret"), -9]
        ]
    ], vec![
        sym("if"),
        vec![sym("!="), sym("dtok"), 0],
        vec![
            sym("let*"),
            vec![
                vec![
                    sym("fdst_d"),
                    sym("i64"),
                    vec![
                        sym("if"),
                        vec![sym("u<"), sym("fd"), 1048576],
                        vec![
                            sym("load-acq"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_reactor_fdst"]],
                            0
                        ],
                        0
                    ]
                ],
                vec![
                    sym("epp"),
                    sym("i64"),
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("fdst_d"), 0],
                        vec![sym("+"), vec![sym("+"), sym("fdst_d"), 4], vec![sym("shl"), sym("fd"), 6]],
                        0
                    ]
                ]
            ],
            vec![
                sym("if"),
                vec![
                    sym("or"),
                    vec![sym("=="), sym("epp"), 0],
                    vec![
                        sym("!="),
                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("epp")], 0]],
                        vec![sym("-"), sym("dtok"), 1]
                    ]
                ],
                vec![
                    sym("progn"),
                    vec![sym("call-void"), "rt_spin_unlock", sym("sb")],
                    vec![sym("call-void"), "rt_acr_tcp_fd_unpin_cur"],
                    vec![sym("ret"), 1]
                ]
            ]
        ]
    ], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 144, 0], vec![
        sym("let"),
        vec![vec![sym("defer_rel"), sym("i64"), 0]],
        vec![
            sym("if"),
            vec![sym("!="), sym("rel_p"), 0],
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
                    vec![
                        sym("and"),
                        vec![sym("!="), sym("owner"), 0],
                        vec![sym("!="), sym("cw"), 0],
                        vec![
                            sym("=="),
                            vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cw")], 72], 1],
                            sym("owner")
                        ]
                    ],
                    vec![
                        sym("progn"),
                        vec![sym("set!"), sym("dl"), 1],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 144, sym("tns")],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![
                                    sym("or"),
                                    vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 48], 0],
                                    vec![sym("=="), sym("events_mask"), 1]
                                ],
                                vec![sym(">="), sym("tns"), 50000000]
                            ],
                            vec![
                                sym("let"),
                                vec![vec![sym("stc"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cw")], 48]]],
                                vec![sym("set!"), sym("defer_rel"), 1],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("=="),
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("stc"), 127512]], 0],
                                        0
                                    ],
                                    vec![
                                        sym("let"),
                                        vec![
                                            vec![
                                                sym("ln"),
                                                sym("i64"),
                                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("stc"), 126464]], 0]
                                            ]
                                        ],
                                        vec![
                                            sym("store"),
                                            sym("i64"),
                                            vec![sym("i64->ptr"), vec![sym("+"), sym("stc"), 127512]],
                                            0,
                                            vec![sym("if"), vec![sym(">"), sym("ln"), 0], sym("ln"), 1]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("now"), sym("i64"), vec![sym("call"), "rt_acr_now_ns"]]],
                        vec![
                            sym("if"),
                            vec![sym("<"), sym("now"), 0],
                            vec![
                                sym("progn"),
                                vec![sym("call-void"), "rt_spin_unlock", sym("sb")],
                                vec![sym("call-void"), "rt_acr_tcp_fd_unpin_cur"],
                                vec![sym("ret"), 0]
                            ]
                        ],
                        vec![sym("set!"), sym("dl"), vec![sym("+"), sym("now"), sym("tns")]]
                    ]
                ]
            ]
        ],
        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 16, sym("fd")],
        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 24, sym("events_mask")],
        vec![
            sym("store"),
            sym("i64"),
            vec![sym("i64->ptr"), sym("w")],
            32,
            vec![sym("if"), vec![sym("!="), sym("defer_rel"), 0], 0, sym("dl")]
        ],
        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 40, sym("act")],
        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 48, 0],
        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 56, 0],
        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 64, sym("close_key")],
        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 72, 0],
        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 80, sym("key2")],
        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 88, 0],
        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 104, 0],
        vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 216, 0],
        vec![
            sym("if"),
            vec![
                sym("and"),
                vec![sym("!="), sym("dl"), 0],
                vec![sym("=="), sym("defer_rel"), 0],
                vec![sym("<"), vec![sym("call"), "rt_acr_reactor_heap_push", sym("sb"), sym("w")], 0]
            ],
            vec![
                sym("progn"),
                vec![sym("call-void"), "rt_spin_unlock", sym("sb")],
                vec![sym("call-void"), "rt_acr_tcp_fd_unpin_cur"],
                vec![sym("ret"), -12]
            ]
        ],
        vec![
            sym("let*"),
            vec![
                vec![
                    sym("ring"),
                    sym("i64"),
                    vec![
                        sym("if"),
                        vec![sym("and"), vec![sym("!="), sym("owner"), 0], vec![sym("!="), sym("persist"), 0]],
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 48],
                        0
                    ]
                ],
                vec![
                    sym("sp"),
                    sym("i64"),
                    vec![
                        sym("if"),
                        vec![sym("and"), vec![sym("!="), sym("ring"), 0], vec![sym("u<"), sym("fd"), 65536]],
                        vec![sym("call"), "rt_acr_reactor_fdst_ptr", sym("fd")],
                        0
                    ]
                ],
                vec![
                    sym("on_ring"),
                    sym("i64"),
                    vec![
                        sym("if"),
                        vec![
                            sym("and"),
                            vec![sym("=="), sym("owner"), 0],
                            vec![sym("!="), sym("persist"), 0],
                            vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 40], 0]
                        ],
                        1,
                        0
                    ]
                ]
            ],
            vec![
                sym("if"),
                vec![sym("!="), sym("sp"), 0],
                vec![
                    sym("let*"),
                    vec![
                        vec![
                            sym("st"),
                            sym("i64"),
                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("sp")], 0]]
                        ],
                        vec![sym("mask"), sym("i64"), vec![sym("or"), vec![sym("and"), sym("events_mask"), 5], 24]],
                        vec![sym("ready"), sym("i64"), vec![sym("and"), sym("st"), sym("mask")]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), vec![sym("and"), sym("st"), 128], 0],
                        vec![
                            sym("progn"),
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("ready"), 0],
                                vec![
                                    sym("progn"),
                                    vec![
                                        sym("store"),
                                        sym("i32"),
                                        vec![sym("i64->ptr"), sym("sp")],
                                        0,
                                        vec![sym("trunc"), sym("i32"), vec![sym("and"), sym("st"), vec![sym("xor"), sym("mask"), -1]]]
                                    ],
                                    vec![sym("call-void"), "rt_acr_reactor_heap_remove", sym("sb"), sym("w")],
                                    vec![sym("call-void"), "rt_spin_unlock", sym("sb")],
                                    vec![sym("call-void"), "rt_acr_tcp_fd_unpin_cur"],
                                    vec![sym("ret"), sym("ready")]
                                ]
                            ],
                            vec![
                                sym("let"),
                                vec![vec![sym("out"), sym("i64"), vec![sym("and"), sym("events_mask"), 4]]],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("and"),
                                        vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sp")], 24], 0],
                                        vec![
                                            sym("or"),
                                            vec![sym("=="), sym("out"), 0],
                                            vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sp")], 56], 0]
                                        ]
                                    ],
                                    vec![sym("set!"), sym("on_ring"), 2],
                                    vec![
                                        sym("progn"),
                                        vec![sym("call"), "rt_acr_uring_watch_locked", sym("ring"), sym("sp"), sym("fd"), sym("out")],
                                        vec![sym("set!"), sym("on_ring"), 3]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ]
            ],
            vec![
                sym("store"),
                sym("i64"),
                vec![sym("i64->ptr"), sym("w")],
                112,
                vec![sym("if"), vec![sym("=="), sym("on_ring"), 3], 2, sym("on_ring")]
            ],
            vec![
                sym("if"),
                vec![sym("!="), sym("on_ring"), 0],
                vec![
                    sym("progn"),
                    vec![sym("call-void"), "rt_acr_reactor_link_locked", sym("whd"), sym("w")],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("on_ring"), 1],
                        vec![sym("call-void"), "rt_acr_uring_queue_locked", sym("sb"), sym("w")]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("rc"),
                            sym("i64"),
                            vec![sym("call"), "rt_acr_reactor_epoll_link_locked", sym("sb"), sym("w"), sym("persist")]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("rc"), 0],
                        vec![
                            sym("progn"),
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("defer_rel"), 0],
                                vec![sym("call-void"), "rt_acr_reactor_heap_remove", sym("sb"), sym("w")]
                            ],
                            vec![sym("call-void"), "rt_spin_unlock", sym("sb")],
                            vec![sym("call-void"), "rt_acr_tcp_fd_unpin_cur"],
                            vec![sym("ret"), sym("rc")]
                        ]
                    ]
                ]
            ],
            vec![
                sym("if"),
                vec![sym("!="), sym("defer_rel"), 0],
                vec![
                    sym("progn"),
                    vec![
                        sym("if"),
                        vec![
                            sym("=="),
                            vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 80], 2],
                            0
                        ],
                        vec![
                            sym("store-rel"),
                            sym("i64"),
                            vec![sym("i64->ptr"), sym("sb")],
                            80,
                            vec![sym("or"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 80], 2]
                        ]
                    ],
                    vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 0, 0]
                ],
                vec![
                    sym("call-void"),
                    "rt_acr_reactor_publish_wait",
                    sym("sb"),
                    sym("owner"),
                    sym("dl"),
                    sym("on_ring")
                ]
            ]
        ],
        vec![
            sym("let"),
            vec![
                vec![
                    sym("pins_u"),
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
                vec![sym("!="), sym("pins_u"), 0],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("cw_u"),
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
                        vec![sym("!="), sym("cw_u"), 0],
                        vec![
                            sym("store-rel"),
                            sym("i64"),
                            vec![
                                sym("i64->ptr"),
                                vec![
                                    sym("+"),
                                    sym("pins_u"),
                                    vec![sym("shl"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cw_u")], 72], 6]
                                ]
                            ],
                            0,
                            0
                        ]
                    ]
                ]
            ]
        ],
        vec![sym("call-void"), "rt_acr_park_wait_io", sym("act")],
        vec![
            sym("while"),
            vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 56], 0],
            vec![sym("call-void"), "rt_acr_park_wait_io", sym("act")]
        ],
        vec![
            sym("if"),
            vec![sym("!="), sym("rel_p"), 0],
            vec![
                sym("store"),
                sym("i64"),
                vec![sym("i64->ptr"), sym("rel_p")],
                0,
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 144], 0],
                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 32],
                    0
                ]
            ]
        ],
        vec![sym("ret"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 48]]
    ]]]]
}

/// Return the dedicated worker-local ET deferred EPOLLIN fast path for rt_acr_tcp_read_pinned.
// local
fn xa_acr_reactor_wait_park_fast_routines() -> Val {
    vec![vec![sym("routine"), "rt_acr_reactor_wait_park_fast", vec![vec![sym("fd"), sym("i64")], vec![sym("th"), sym("i64")], vec![sym("tslot"), sym("i64")], vec![sym("relp"), sym("i64")], vec![sym("cw"), sym("i64")], vec![sym("dtok"), sym("i64")]], sym("->"), vec![sym("i64")], vec![sym("attrs"), sym("noguard")], vec![sym("let*"), vec![vec![sym("fdst"), sym("i64"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_reactor_fdst"]], 0]], vec![sym("shs"), sym("i64"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_reactor_wshards"]], 0]], vec![sym("wid"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cw")], 72]], vec![sym("want"), sym("i64"), vec![sym("+"), sym("wid"), 1]], vec![sym("sp"), sym("i64"), vec![sym("if"), vec![sym("!="), sym("fdst"), 0], vec![sym("+"), sym("fdst"), vec![sym("shl"), sym("fd"), 6]], 0]]], vec![sym("if"), vec![sym("or"), vec![sym("=="), sym("sp"), 0], vec![sym("=="), sym("shs"), 0], vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("sp")], 16], sym("want")]], vec![sym("tailcall"), "rt_acr_reactor_wait_park", sym("fd"), 1, vec![sym("-"), 0, sym("relp")], vec![sym("+"), sym("th"), 1], 0, vec![sym("or"), 1, vec![sym("shl"), sym("dtok"), 1]]]], vec![sym("let"), vec![vec![sym("sb"), sym("i64"), vec![sym("+"), sym("shs"), vec![sym("shl"), sym("wid"), 7]]], vec![sym("w"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 152]]], vec![sym("tns"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("relp")], 0]], vec![sym("act"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), vec![sym("tc-load"), sym("base")], 122888]], 0]], vec![sym("pins_u"), sym("i64"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_tcp_fd_pins_raw"]], 0]]], vec![sym("let"), vec![vec![sym("wp0"), sym("ptr"), vec![sym("i64->ptr"), sym("w")]]], vec![sym("store"), sym("i64"), sym("wp0"), 8, 0], vec![sym("store"), sym("i64"), sym("wp0"), 16, sym("fd")], vec![sym("store"), sym("i64"), sym("wp0"), 24, 1], vec![sym("store"), sym("i64"), sym("wp0"), 32, 0], vec![sym("store"), sym("i64"), sym("wp0"), 40, sym("act")], vec![sym("store"), sym("i64"), sym("wp0"), 48, 0], vec![sym("store"), sym("i64"), sym("wp0"), 56, 0], vec![sym("store"), sym("i64"), sym("wp0"), 64, vec![sym("+"), sym("th"), 1]], vec![sym("store"), sym("i64"), sym("wp0"), 72, 0], vec![sym("store"), sym("i64"), sym("wp0"), 80, 0], vec![sym("store"), sym("i64"), sym("wp0"), 88, 0], vec![sym("store"), sym("i64"), sym("wp0"), 104, 0], vec![sym("store"), sym("i64"), sym("wp0"), 112, 0], vec![sym("store"), sym("i64"), sym("wp0"), 128, 0], vec![sym("store"), sym("i64"), sym("wp0"), 144, sym("tns")]], vec![sym("if"), vec![sym("!="), vec![sym("xchg"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 0, 1], 0], vec![sym("call-void"), "rt_spin_lock", sym("sb")]], vec![sym("let"), vec![vec![sym("st"), sym("i64"), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("sp")], 0]]]], vec![sym("if"), vec![sym("or"), vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("sp")], 16], sym("want")], vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 48], 0], vec![sym("=="), vec![sym("and"), sym("st"), 128], 0]], vec![sym("progn"), vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 0, 0], vec![sym("tailcall"), "rt_acr_reactor_wait_park", sym("fd"), 1, vec![sym("-"), 0, sym("relp")], vec![sym("+"), sym("th"), 1], 0, vec![sym("or"), 1, vec![sym("shl"), sym("dtok"), 1]]]]], vec![sym("let"), vec![vec![sym("ps_u"), sym("i64"), vec![sym("if"), vec![sym("!="), sym("pins_u"), 0], vec![sym("+"), sym("pins_u"), vec![sym("shl"), sym("wid"), 6]], 0]]], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("relp")], 0, 0], vec![sym("if"), vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 192], 2], vec![sym("progn"), vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 0, 0], vec![sym("if"), vec![sym("!="), sym("ps_u"), 0], vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("ps_u")], 0, 0]], vec![sym("ret"), -4]]], vec![sym("let"), vec![vec![sym("sth"), sym("i64"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("tslot")], 8]], vec![sym("genh"), sym("i64"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("tslot")], 0]]], vec![sym("if"), vec![sym("or"), vec![sym("=="), vec![sym("and"), sym("sth"), 2097151], 0], vec![sym("!="), vec![sym("and"), sym("sth"), 2097152], 0], vec![sym("!="), sym("genh"), vec![sym("shr"), sym("th"), 20]]], vec![sym("progn"), vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 0, 0], vec![sym("if"), vec![sym("!="), sym("ps_u"), 0], vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("ps_u")], 0, 0]], vec![sym("ret"), -9]]]], vec![sym("if"), vec![sym("and"), vec![sym("!="), sym("dtok"), 0], vec![sym("!="), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("sp")], 4]], vec![sym("-"), sym("dtok"), 1]]], vec![sym("progn"), vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 0, 0], vec![sym("if"), vec![sym("!="), sym("ps_u"), 0], vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("ps_u")], 0, 0]], vec![sym("ret"), 1]]], vec![sym("let"), vec![vec![sym("ready"), sym("i64"), vec![sym("and"), sym("st"), 25]]], vec![sym("if"), vec![sym("!="), sym("ready"), 0], vec![sym("progn"), vec![sym("store"), sym("i32"), vec![sym("i64->ptr"), sym("sp")], 0, vec![sym("trunc"), sym("i32"), vec![sym("and"), sym("st"), -26]]], vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 0, 0], vec![sym("if"), vec![sym("!="), sym("ps_u"), 0], vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("ps_u")], 0, 0]], vec![sym("ret"), sym("ready")]]]], vec![sym("let"), vec![vec![sym("wp"), sym("ptr"), vec![sym("i64->ptr"), sym("w")]], vec![sym("old_hd"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 24]], vec![sym("fh"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sp")], 8]]], vec![sym("store"), sym("i64"), sym("wp"), 0, sym("old_hd")], vec![sym("store"), sym("i64"), sym("wp"), 120, sym("fh")], vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 216, 0], vec![sym("if"), vec![sym("!="), sym("old_hd"), 0], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("old_hd")], 8, sym("w")]], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 24, sym("w")], vec![sym("if"), vec![sym("!="), sym("fh"), 0], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("fh")], 128, sym("w")]], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("sp")], 8, sym("w")], vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 32, vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 32], 1]]], vec![sym("let"), vec![vec![sym("sbf"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 80]]], vec![sym("if"), vec![sym("=="), vec![sym("and"), sym("sbf"), 2], 0], vec![sym("let"), vec![vec![sym("stc"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cw")], 48]]], vec![sym("if"), vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("stc"), 127512]], 0], 0], vec![sym("let"), vec![vec![sym("ln"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("stc"), 126464]], 0]]], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("stc"), 127512]], 0, vec![sym("if"), vec![sym(">"), sym("ln"), 0], sym("ln"), 1]]]], vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 80, vec![sym("or"), sym("sbf"), 2]]]]], vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 0, 0], vec![sym("if"), vec![sym("!="), sym("ps_u"), 0], vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("ps_u")], 0, 0]], xa_acr_links_io_fast_handoff_form(127), vec![sym("while"), vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 56], 0], vec![sym("call-void"), "rt_acr_park_wait_io", sym("act")]], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("relp")], 0, vec![sym("if"), vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 144], 0], vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 32], 0]], vec![sym("ret"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 48]]]]]]]]
}

/// Return the public wait-fd wrapper routines (placed right after rt_acr_reactor_wait_park in forms order).
// local
fn xa_acr_reactor_wait_entry_routines() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_acr_reactor_wait_fd",
            vec![
                vec![sym("fd"), sym("i64")],
                vec![sym("events_mask"), sym("i64")],
                vec![sym("timeout_ms"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("tailcall"),
                "rt_acr_reactor_wait_fd_key",
                sym("fd"),
                sym("events_mask"),
                sym("timeout_ms"),
                0
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_epoll_wait_fd",
            vec![
                vec![sym("fd"), sym("i64")],
                vec![sym("events"), sym("i64")],
                vec![sym("timeout_ms"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("tailcall"), "rt_acr_reactor_wait_fd", sym("fd"), sym("events"), sym("timeout_ms")]
        ]
    ]
}

/// Return the reactor park and wait-fd routines in exact signature order.
pub fn xa_acr_reactor_wait_routines() -> Val {
    xa_acr_reactor_concat(
        vec![
            xa_acr_reactor_wait_park_routines(),
            xa_acr_reactor_wait_park_fast_routines(),
            xa_acr_reactor_wait_entry_routines()
        ]
    )
}

/// Install opt-in shutdown signal handlers and consume their bits from a cooperative timer wait.
pub fn xa_acr_reactor_signal_routines() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_acr_signal_record",
            vec![vec![sym("raw_sig"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("sig"),
                        sym("i64"),
                        vec![sym("zext"), sym("i64"), vec![sym("trunc"), sym("i32"), sym("raw_sig")]]
                    ],
                    vec![sym("p"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_shutdown_pending"]]],
                    vec![sym("bit"), sym("i64"), vec![sym("if"), vec![sym("=="), sym("sig"), 2], 1, 2]]
                ],
                vec![
                    sym("if"),
                    vec![sym("and"), vec![sym("!="), sym("sig"), 2], vec![sym("!="), sym("sig"), 15]],
                    vec![sym("ret")]
                ],
                vec![
                    sym("while"),
                    vec![sym("=="), 1, 1],
                    vec![
                        sym("let"),
                        vec![vec![sym("old"), sym("i64"), vec![sym("load-acq"), sym("i64"), sym("p"), 0]]],
                        vec![
                            sym("let-mv"),
                            vec![vec![sym("_seen"), sym("i64")], vec![sym("ok"), sym("b1")]],
                            vec![sym("cas"), sym("i64"), sym("p"), 0, sym("old"), vec![sym("or"), sym("old"), sym("bit")]],
                            vec![sym("if"), sym("ok"), vec![sym("ret")]]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_signal_arm",
            None,
            sym("->"),
            vec![sym("val")],
            vec![sym("call-void"), "rt_w1s_chk_cap", 1],
            vec![
                sym("impl"),
                vec![sym("acr-lib"), vec![sym("ret"), vec![None]]],
                vec![sym("portable"), vec![sym("progn")]]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("lk"), sym("i64"), vec![sym("sym-addr"), "acr_shutdown_lock"]],
                    vec![sym("armed"), sym("i64"), vec![sym("sym-addr"), "acr_shutdown_armed"]]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("armed")], 0], 0],
                    vec![sym("ret"), vec![sym("true")]]
                ],
                vec![sym("call-void"), "rt_spin_lock", sym("lk")],
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("armed")], 0], 0],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("sa"), sym("ptr"), vec![sym("alloca"), 32]],
                            vec![sym("old"), sym("ptr"), vec![sym("alloca"), 32]]
                        ],
                        vec![sym("store"), sym("i64"), sym("sa"), 0, vec![sym("sym-addr"), "rt_acr_signal_record"]],
                        vec![sym("store"), sym("i64"), sym("sa"), 8, 268435456],
                        vec![sym("store"), sym("i64"), sym("sa"), 16, 0],
                        vec![sym("store"), sym("i64"), sym("sa"), 24, 16386],
                        vec![
                            sym("impl"),
                            vec![sym("apple"), vec![sym("progn")]],
                            vec![
                                sym("x86-64"),
                                vec![sym("store"), sym("i64"), sym("sa"), 8, 335544320],
                                vec![sym("store"), sym("i64"), sym("sa"), 16, vec![sym("sym-addr"), "rt_acr_signal_return"]]
                            ],
                            vec![sym("portable"), vec![sym("progn")]]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym(">="),
                                vec![
                                    sym("sys"),
                                    sym("rt_sigaction"),
                                    15,
                                    vec![sym("ptr->i64"), sym("sa")],
                                    vec![sym("ptr->i64"), sym("old")],
                                    8
                                ],
                                0
                            ],
                            vec![
                                sym("if"),
                                vec![sym(">="), vec![sym("sys"), sym("rt_sigaction"), 2, vec![sym("ptr->i64"), sym("sa")], 0, 8], 0],
                                vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("armed")], 0, 1],
                                vec![sym("sys-void"), sym("rt_sigaction"), 15, vec![sym("ptr->i64"), sym("old")], 0, 8]
                            ]
                        ]
                    ]
                ],
                vec![sym("call-void"), "rt_spin_unlock", sym("lk")],
                vec![
                    sym("ret"),
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("armed")], 0], 0],
                        vec![sym("true")],
                        vec![None]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_signal_take",
            None,
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("p"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_shutdown_pending"]]]],
                vec![
                    sym("while"),
                    vec![sym("=="), 1, 1],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("old"), sym("i64"), vec![sym("load-acq"), sym("i64"), sym("p"), 0]],
                            vec![
                                sym("bit"),
                                sym("i64"),
                                vec![sym("if"), vec![sym("!="), vec![sym("and"), sym("old"), 1], 0], 1, 2]
                            ]
                        ],
                        vec![sym("if"), vec![sym("=="), sym("old"), 0], vec![sym("ret"), vec![None]]],
                        vec![
                            sym("let-mv"),
                            vec![vec![sym("_seen"), sym("i64")], vec![sym("ok"), sym("b1")]],
                            vec![sym("cas"), sym("i64"), sym("p"), 0, sym("old"), vec![sym("xor"), sym("old"), sym("bit")]],
                            vec![
                                sym("if"),
                                sym("ok"),
                                vec![sym("ret"), vec![sym("fix-word"), vec![sym("if"), vec![sym("=="), sym("bit"), 1], 16, 120]]]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_signal_wait",
            vec![vec![sym("ms"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let"),
                vec![vec![sym("timeout"), sym("i64"), vec![sym("call"), "rt_val_to_raw_i64", sym("ms")]]],
                vec![
                    sym("if"),
                    vec![
                        sym("=="),
                        vec![sym("val->i64"), vec![sym("call"), "rt_acr_signal_arm"]],
                        vec![sym("val->i64"), vec![None]]
                    ],
                    vec![sym("ret"), vec![None]]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("first"), sym("val"), vec![sym("call"), "rt_acr_signal_take"]]],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("!="), vec![sym("val->i64"), sym("first")], vec![sym("val->i64"), vec![None]]],
                            vec![sym("=="), sym("timeout"), 0]
                        ],
                        vec![sym("ret"), sym("first")]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("now"), sym("i64"), vec![sym("call"), "rt_acr_now_ns"]],
                        vec![sym("cap"), sym("i64"), 9223372036854775807]
                    ],
                    vec![sym("if"), vec![sym("<"), sym("now"), 0], vec![sym("ret"), vec![None]]],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("ns"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    vec![sym("or"), vec![sym("<"), sym("timeout"), 0], vec![sym(">"), sym("timeout"), 9223372036854]],
                                    sym("cap"),
                                    vec![sym("*"), sym("timeout"), 1000000]
                                ]
                            ],
                            vec![
                                sym("dl"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    vec![sym(">"), sym("ns"), vec![sym("-"), sym("cap"), sym("now")]],
                                    sym("cap"),
                                    vec![sym("+"), sym("now"), sym("ns")]
                                ]
                            ]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("and"), vec![sym(">="), sym("now"), 0], vec![sym("<"), sym("now"), sym("dl")]],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("left"), sym("i64"), vec![sym("-"), sym("dl"), sym("now")]],
                                    vec![
                                        sym("slice"),
                                        sym("i64"),
                                        vec![
                                            sym("+"),
                                            sym("now"),
                                            vec![sym("if"), vec![sym("<"), sym("left"), 10000000], sym("left"), 10000000]
                                        ]
                                    ],
                                    vec![
                                        sym("rc"),
                                        sym("i64"),
                                        vec![sym("call"), "rt_acr_reactor_wait_park", -1, 0, sym("slice"), 0, 0, 0]
                                    ]
                                ],
                                vec![sym("if"), vec![sym("=="), sym("rc"), -4], vec![sym("call-void"), "rt_acr_poll_slow"]],
                                vec![sym("if"), vec![sym("<"), sym("rc"), 0], vec![sym("ret"), vec![None]]]
                            ],
                            vec![
                                sym("let"),
                                vec![vec![sym("sig"), sym("val"), vec![sym("call"), "rt_acr_signal_take"]]],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), vec![sym("val->i64"), sym("sig")], vec![sym("val->i64"), vec![None]]],
                                    vec![sym("ret"), sym("sig")]
                                ]
                            ],
                            vec![sym("set!"), sym("now"), vec![sym("call"), "rt_acr_now_ns"]]
                        ],
                        vec![sym("ret"), vec![None]]
                    ]
                ]
            ]
        ]
    ]
}

