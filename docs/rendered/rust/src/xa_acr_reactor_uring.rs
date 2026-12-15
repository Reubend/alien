// [Alien pure view (rust) | 18 fns, 0 structs | 0 effectful]

/// Emit the Phase 3 feature probe and counters. Masks 2 and 4 are active capabilities.
pub fn xa_acr_p3_probe_routines() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_acr_p3_stat",
            vec![vec![sym("r"), sym("i64")], vec![sym("which"), sym("i64")], vec![sym("delta"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("p"),
                        sym("ptr"),
                        vec![
                            sym("i64->ptr"),
                            vec![
                                sym("+"),
                                vec![sym("+"), sym("r"), 4352],
                                vec![sym("shl"), vec![sym("-"), sym("which"), 43], 3]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("store"),
                    sym("i64"),
                    sym("p"),
                    0,
                    vec![sym("+"), vec![sym("load"), sym("i64"), sym("p"), 0], sym("delta")]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_p3_stat_retire",
            vec![vec![sym("r"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("i"), sym("i64"), 0],
                    vec![sym("base"), sym("i64"), vec![sym("sym-addr"), "acr_uring_p3_stats"]]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("i"), 14],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("n"),
                                sym("i64"),
                                vec![
                                    sym("load"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), vec![sym("+"), sym("r"), 4352]],
                                    vec![sym("shl"), sym("i"), 3]
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("n"), 0],
                            vec![
                                sym("xadd"),
                                sym("i64"),
                                vec![sym("i64->ptr"), sym("base")],
                                vec![sym("shl"), sym("i"), 3],
                                sym("n")
                            ]
                        ]
                    ],
                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_p3_stat_read",
            vec![vec![sym("which"), sym("i64")]],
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
                        vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_uring_p3_ok"]],
                        0
                    ],
                    0
                ],
                vec![sym("ret"), 0]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("off"), sym("i64"), vec![sym("shl"), vec![sym("-"), sym("which"), 43], 3]],
                    vec![sym("p"), sym("i64"), vec![sym("+"), vec![sym("sym-addr"), "acr_uring_p3_stats"], sym("off")]],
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
                vec![
                    sym("while"),
                    vec![sym("=="), 1, 1],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("retired"),
                                sym("i64"),
                                vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("p")], 0]
                            ],
                            vec![sym("n"), sym("i64"), sym("retired")],
                            vec![sym("i"), sym("i64"), 0]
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
                                            sym("set!"),
                                            sym("n"),
                                            vec![
                                                sym("+"),
                                                sym("n"),
                                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("r"), 4352]], sym("off")]
                                            ]
                                        ]
                                    ]
                                ],
                                vec![sym("call-void"), "rt_spin_unlock", sym("sb")]
                            ],
                            vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("=="),
                                sym("retired"),
                                vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("p")], 0]
                            ],
                            vec![sym("ret"), sym("n")]
                        ]
                    ]
                ],
                vec![sym("ret"), 0]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_p3_probe",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![sym("apple"), vec![sym("ret"), 0]],
                vec![sym("android"), vec![sym("ret"), 0]],
                vec![sym("acr-lib"), vec![sym("ret"), 0]],
                vec![
                    sym("portable"),
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("zc"),
                                sym("i64"),
                                vec![
                                    sym("call"),
                                    "rt_acr_parse_env_u64",
                                    vec![sym("val->i64"), vec![sym("data"), "acr_d_env_uring_send_zc"]],
                                    24,
                                    0,
                                    0,
                                    1
                                ]
                            ],
                            vec![
                                sym("udp"),
                                sym("i64"),
                                vec![
                                    sym("call"),
                                    "rt_acr_parse_env_u64",
                                    vec![sym("val->i64"), vec![sym("data"), "acr_d_env_uring_udp_mshot"]],
                                    26,
                                    0,
                                    0,
                                    1
                                ]
                            ]
                        ],
                        vec![sym("if"), vec![sym("=="), vec![sym("or"), sym("zc"), sym("udp")], 0], vec![sym("ret"), 0]],
                        vec![sym("tailcall"), "rt_acr_p3_probe_requested", sym("zc"), sym("udp")]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_p3_probe_requested",
            vec![vec![sym("zc"), sym("i64")], vec![sym("udp"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("r"), sym("i64"), vec![sym("call"), "rt_acr_uring_open", 1, 12800]],
                    vec![sym("probe"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 400]]],
                    vec![sym("bits"), sym("i64"), 0]
                ],
                vec![sym("if"), vec![sym("=="), sym("r"), 0], vec![sym("ret"), 0]],
                vec![sym("memset"), vec![sym("i64->ptr"), sym("probe")], 0, 400],
                vec![
                    sym("if"),
                    vec![
                        sym(">="),
                        vec![
                            sym("call"),
                            "rt_acr_sys_io_uring_register",
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 0],
                            8,
                            sym("probe"),
                            48
                        ],
                        0
                    ],
                    vec![
                        sym("progn"),
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("!="), sym("zc"), 0],
                                vec![
                                    sym("!="),
                                    vec![
                                        sym("and"),
                                        vec![
                                            sym("zext"),
                                            sym("i64"),
                                            vec![sym("load"), sym("i16"), vec![sym("i64->ptr"), sym("probe")], 394]
                                        ],
                                        1
                                    ],
                                    0
                                ]
                            ],
                            vec![sym("set!"), sym("bits"), 4]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("!="), sym("udp"), 0],
                                vec![
                                    sym("!="),
                                    vec![
                                        sym("and"),
                                        vec![
                                            sym("zext"),
                                            sym("i64"),
                                            vec![sym("load"), sym("i16"), vec![sym("i64->ptr"), sym("probe")], 98]
                                        ],
                                        1
                                    ],
                                    0
                                ],
                                vec![sym("!="), vec![sym("call"), "rt_acr_uring_enable_locked", sym("r")], 0],
                                vec![sym("!="), vec![sym("call"), "rt_acr_udp_probe", sym("r")], 0]
                            ],
                            vec![sym("set!"), sym("bits"), vec![sym("or"), sym("bits"), 2]]
                        ]
                    ]
                ],
                vec![sym("call-void"), "rt_acr_uring_dispose", sym("r")],
                vec![sym("ret"), sym("bits")]
            ]
        ]
    ]
}

/// Emit the UDP provided-buffer group, separate from the TCP group's 4 KiB buffers.
pub fn xa_acr_udp_ring_routines() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_acr_udp_ring_setup",
            vec![vec![sym("r"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("old"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4280]]],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("old"), 0],
                    vec![sym("ret"), vec![sym("if"), vec![sym("<"), sym("old"), 0], 0, 1]]
                ]
            ],
            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4280, -1],
            vec![
                sym("let"),
                vec![vec![sym("br"), sym("i64"), vec![sym("sys"), sym("mmap"), 0, 4096, 3, 34, -1, 0]]],
                vec![sym("if"), vec![sym("<="), sym("br"), 0], vec![sym("ret"), 0]],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("base"), sym("i64"), vec![sym("sys"), sym("mmap"), 0, 17825792, 3, 34, -1, 0]],
                        vec![sym("reg"), sym("ptr"), vec![sym("alloca"), 40]],
                        vec![sym("i"), sym("i64"), 0]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("<="), sym("base"), 0],
                        vec![sym("progn"), vec![sym("sys-void"), sym("munmap"), sym("br"), 4096], vec![sym("ret"), 0]]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("i"), 256],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("p"),
                                    sym("ptr"),
                                    vec![sym("i64->ptr"), vec![sym("+"), sym("br"), vec![sym("shl"), sym("i"), 4]]]
                                ]
                            ],
                            vec![
                                sym("store"),
                                sym("i64"),
                                sym("p"),
                                0,
                                vec![sym("+"), sym("base"), vec![sym("*"), sym("i"), 69632]]
                            ],
                            vec![sym("store"), sym("i32"), sym("p"), 8, vec![sym("trunc"), sym("i32"), 69632]],
                            vec![sym("store"), sym("i16"), sym("p"), 12, vec![sym("trunc"), sym("i16"), sym("i")]]
                        ],
                        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                    ],
                    vec![
                        sym("store-rel"),
                        sym("i16"),
                        vec![sym("i64->ptr"), sym("br")],
                        14,
                        vec![sym("trunc"), sym("i16"), 256]
                    ],
                    vec![sym("memset"), sym("reg"), 0, 40],
                    vec![sym("store"), sym("i64"), sym("reg"), 0, sym("br")],
                    vec![sym("store"), sym("i32"), sym("reg"), 8, vec![sym("trunc"), sym("i32"), 256]],
                    vec![sym("store"), sym("i16"), sym("reg"), 12, vec![sym("trunc"), sym("i16"), 2]],
                    vec![
                        sym("if"),
                        vec![
                            sym("<"),
                            vec![
                                sym("call"),
                                "rt_acr_sys_io_uring_register",
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 0],
                                22,
                                vec![sym("ptr->i64"), sym("reg")],
                                1
                            ],
                            0
                        ],
                        vec![
                            sym("progn"),
                            vec![sym("sys-void"), sym("munmap"), sym("base"), 17825792],
                            vec![sym("sys-void"), sym("munmap"), sym("br"), 4096],
                            vec![sym("ret"), 0]
                        ]
                    ],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4288, sym("base")],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4296, 256],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4280, sym("br")],
                    vec![sym("ret"), 1]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_udp_recycle",
            vec![vec![sym("r"), sym("i64")], vec![sym("bid"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("br"),
                        sym("ptr"),
                        vec![sym("i64->ptr"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4280]]
                    ],
                    vec![sym("tail"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4296]],
                    vec![
                        sym("p"),
                        sym("ptr"),
                        vec![
                            sym("i64->ptr"),
                            vec![
                                sym("+"),
                                vec![sym("ptr->i64"), sym("br")],
                                vec![sym("shl"), vec![sym("and"), sym("tail"), 255], 4]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("store"),
                    sym("i64"),
                    sym("p"),
                    0,
                    vec![
                        sym("+"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4288],
                        vec![sym("*"), sym("bid"), 69632]
                    ]
                ],
                vec![sym("store"), sym("i32"), sym("p"), 8, vec![sym("trunc"), sym("i32"), 69632]],
                vec![sym("store"), sym("i16"), sym("p"), 12, vec![sym("trunc"), sym("i16"), sym("bid")]],
                vec![
                    sym("store"),
                    sym("i64"),
                    vec![sym("i64->ptr"), sym("r")],
                    4296,
                    vec![sym("and"), vec![sym("+"), sym("tail"), 1], 65535]
                ],
                vec![
                    sym("store-rel"),
                    sym("i16"),
                    sym("br"),
                    14,
                    vec![sym("trunc"), sym("i16"), vec![sym("+"), sym("tail"), 1]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_udp_sqe",
            vec![
                vec![sym("r"), sym("i64")],
                vec![sym("fd"), sym("i64")],
                vec![sym("msg"), sym("i64")],
                vec![sym("id"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![
                    sym("and"),
                    vec![
                        sym(">="),
                        vec![sym("call"), "rt_acr_uring_pending", sym("r")],
                        vec![sym("call"), "rt_acr_uring_batch_limit", sym("r")]
                    ],
                    vec![sym("=="), vec![sym("call"), "rt_acr_uring_flush_locked", sym("r")], 0]
                ],
                vec![sym("ret"), 0]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("st"),
                        sym("ptr"),
                        vec![sym("i64->ptr"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 64]]
                    ],
                    vec![
                        sym("seq"),
                        sym("i64"),
                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("st"), 0]]
                    ],
                    vec![
                        sym("slot"),
                        sym("i64"),
                        vec![sym("and"), sym("seq"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 80]]
                    ],
                    vec![
                        sym("p"),
                        sym("ptr"),
                        vec![
                            sym("i64->ptr"),
                            vec![
                                sym("+"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 24],
                                vec![sym("shl"), sym("slot"), 6]
                            ]
                        ]
                    ]
                ],
                vec![sym("memset"), sym("p"), 0, 64],
                vec![
                    sym("store"),
                    sym("i64"),
                    sym("p"),
                    0,
                    vec![sym("or"), 139274, vec![sym("shl"), sym("fd"), 32]]
                ],
                vec![sym("store"), sym("i64"), sym("p"), 16, sym("msg")],
                vec![sym("store"), sym("i32"), sym("p"), 24, vec![sym("trunc"), sym("i32"), 1]],
                vec![sym("store"), sym("i64"), sym("p"), 32, sym("id")],
                vec![sym("store"), sym("i16"), sym("p"), 40, vec![sym("trunc"), sym("i16"), 2]],
                vec![
                    sym("store"),
                    sym("i32"),
                    vec![
                        sym("i64->ptr"),
                        vec![
                            sym("+"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 72],
                            vec![sym("shl"), sym("slot"), 2]
                        ]
                    ],
                    0,
                    vec![sym("trunc"), sym("i32"), sym("slot")]
                ],
                vec![
                    sym("store-rel"),
                    sym("i32"),
                    sym("st"),
                    0,
                    vec![sym("trunc"), sym("i32"), vec![sym("+"), sym("seq"), 1]]
                ],
                vec![sym("ret"), 1]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_udp_ring_dispose",
            vec![vec![sym("r"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("a"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4256]],
                    vec![sym("br"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4280]],
                    vec![sym("idx"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4272]]
                ],
                vec![
                    sym("while"),
                    vec![sym("!="), sym("a"), 0],
                    vec![
                        sym("let"),
                        vec![vec![sym("next"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 0]]],
                        vec![sym("call-void"), "rt_acr_udp_release_msg", sym("a")],
                        vec![sym("call-void"), "rt_acr_udp_free_fifo", sym("a")],
                        vec![sym("set!"), sym("a"), sym("next")]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("idx"), 0],
                    vec![sym("sys-void"), sym("munmap"), sym("idx"), 524288]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym(">"), sym("br"), 0],
                        vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4264], 0]
                    ],
                    vec![
                        sym("progn"),
                        vec![
                            sym("sys-void"),
                            sym("munmap"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4288],
                            17825792
                        ],
                        vec![sym("sys-void"), sym("munmap"), sym("br"), 4096]
                    ]
                ]
            ]
        ]
    ]
}

/// Emit a live loopback probe so kernels with only single-shot RECVMSG retain readiness I/O.
pub fn xa_acr_udp_probe_routines() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_acr_udp_probe",
            vec![vec![sym("r"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("fd"), sym("i64"), vec![sym("sys"), sym("socket"), 2, 526338, 0]]],
                vec![sym("if"), vec![sym("<"), sym("fd"), 0], vec![sym("ret"), 0]],
                vec![
                    sym("let"),
                    vec![vec![sym("ok"), sym("i64"), vec![sym("call"), "rt_acr_udp_probe_fd", sym("r"), sym("fd")]]],
                    vec![sym("sys-void"), sym("close"), sym("fd")],
                    vec![sym("ret"), sym("ok")]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_udp_probe_fd",
            vec![vec![sym("r"), sym("i64")], vec![sym("fd"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("sa"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 16]]],
                    vec![sym("alen"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 8]]]
                ],
                vec![
                    sym("store"),
                    sym("i64"),
                    vec![sym("i64->ptr"), sym("sa")],
                    0,
                    vec![sym("or"), 2, vec![sym("shl"), 16777343, 32]]
                ],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("sa")], 8, 0],
                vec![
                    sym("store"),
                    sym("i32"),
                    vec![sym("i64->ptr"), sym("alen")],
                    0,
                    vec![sym("trunc"), sym("i32"), 16]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("<"), vec![sym("sys"), sym("bind"), sym("fd"), sym("sa"), 16], 0],
                        vec![sym("<"), vec![sym("call"), "rt_acr_sys_getsockname", sym("fd"), sym("sa"), sym("alen")], 0],
                        vec![sym("!="), vec![sym("sys"), sym("sendto"), sym("fd"), sym("sa"), 1, 16448, sym("sa"), 16], 1],
                        vec![sym("=="), vec![sym("call"), "rt_acr_udp_ring_setup", sym("r")], 0]
                    ],
                    vec![sym("ret"), 0]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("m"), sym("i64"), vec![sym("sys"), sym("mmap"), 0, 4096, 3, 34, -1, 0]]],
                    vec![sym("if"), vec![sym("<="), sym("m"), 0], vec![sym("ret"), 0]],
                    vec![
                        sym("store"),
                        sym("i32"),
                        vec![sym("i64->ptr"), sym("m")],
                        8,
                        vec![sym("trunc"), sym("i32"), 28]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("bits"), sym("i64"), 0], vec![sym("i"), sym("i64"), 0]],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("call"), "rt_acr_udp_sqe", sym("r"), sym("fd"), sym("m"), 1], 0],
                            vec![
                                sym("progn"),
                                vec![sym("call-void"), "rt_acr_uring_submit_wait", sym("r"), 1, 100000000],
                                vec![sym("set!"), sym("bits"), vec![sym("call"), "rt_acr_udp_probe_cq", sym("r"), 0]],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), vec![sym("and"), sym("bits"), 2], 0],
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), vec![sym("call"), "rt_acr_uring_put_locked", sym("r"), 14, -1, 1, 2], 0],
                                        vec![
                                            sym("while"),
                                            vec![sym("and"), vec![sym("<"), sym("i"), 3], vec![sym("=="), vec![sym("and"), sym("bits"), 2], 0]],
                                            vec![
                                                sym("call-void"),
                                                "rt_acr_uring_submit_wait",
                                                sym("r"),
                                                vec![sym("call"), "rt_acr_uring_pending", sym("r")],
                                                10000000
                                            ],
                                            vec![sym("set!"), sym("bits"), vec![sym("call"), "rt_acr_udp_probe_cq", sym("r"), sym("bits")]],
                                            vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), sym("bits"), 2], 0],
                            vec![sym("sys-void"), sym("munmap"), sym("m"), 4096],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4264, 1]
                        ],
                        vec![sym("ret"), vec![sym("if"), vec![sym("=="), sym("bits"), 3], 1, 0]]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_udp_probe_cq",
            vec![vec![sym("r"), sym("i64")], vec![sym("bits0"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("ch"),
                        sym("ptr"),
                        vec![sym("i64->ptr"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 96]]
                    ],
                    vec![
                        sym("h"),
                        sym("i64"),
                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("ch"), 0]]
                    ],
                    vec![
                        sym("end"),
                        sym("i64"),
                        vec![
                            sym("zext"),
                            sym("i64"),
                            vec![
                                sym("load-acq"),
                                sym("i32"),
                                vec![sym("i64->ptr"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 104]],
                                0
                            ]
                        ]
                    ],
                    vec![sym("cq"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 112]],
                    vec![sym("bits"), sym("i64"), sym("bits0")]
                ],
                vec![
                    sym("while"),
                    vec![sym("!="), sym("h"), sym("end")],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("p"),
                                sym("ptr"),
                                vec![
                                    sym("i64->ptr"),
                                    vec![
                                        sym("+"),
                                        sym("cq"),
                                        vec![
                                            sym("shl"),
                                            vec![sym("and"), sym("h"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 120]],
                                            4
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), vec![sym("load"), sym("i64"), sym("p"), 0], 1],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("flags"),
                                        sym("i64"),
                                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("p"), 12]]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), vec![sym("and"), sym("flags"), 2], 0],
                                    vec![sym("set!"), sym("bits"), vec![sym("or"), sym("bits"), 2]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("and"),
                                        vec![sym("=="), vec![sym("and"), sym("flags"), 3], 3],
                                        vec![sym(">="), vec![sym("sext"), sym("i64"), vec![sym("load"), sym("i32"), sym("p"), 8]], 45]
                                    ],
                                    vec![sym("set!"), sym("bits"), vec![sym("or"), sym("bits"), 1]]
                                ]
                            ]
                        ]
                    ],
                    vec![sym("set!"), sym("h"), vec![sym("and"), vec![sym("+"), sym("h"), 1], 4294967295]]
                ],
                vec![sym("store-rel"), sym("i32"), sym("ch"), 0, vec![sym("trunc"), sym("i32"), sym("h")]],
                vec![sym("ret"), sym("bits")]
            ]
        ]
    ]
}

/// Emit the issuer's bounded drain before it destroys a Phase 3 ring.
pub fn xa_acr_p3_retire_routines() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_acr_p3_discard_sq",
            vec![vec![sym("r"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![
                    sym("and"),
                    vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4240], 0],
                    vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4256], 0]
                ],
                vec![sym("ret")]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("head"),
                        sym("ptr"),
                        vec![sym("i64->ptr"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 56]]
                    ],
                    vec![
                        sym("tail"),
                        sym("ptr"),
                        vec![sym("i64->ptr"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 64]]
                    ],
                    vec![
                        sym("i"),
                        sym("i64"),
                        vec![sym("zext"), sym("i64"), vec![sym("load-acq"), sym("i32"), sym("head"), 0]]
                    ],
                    vec![
                        sym("end"),
                        sym("i64"),
                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("tail"), 0]]
                    ]
                ],
                vec![
                    sym("while"),
                    vec![sym("!="), sym("i"), sym("end")],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("slot"),
                                sym("i64"),
                                vec![sym("and"), sym("i"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 80]]
                            ],
                            vec![
                                sym("p"),
                                sym("ptr"),
                                vec![
                                    sym("i64->ptr"),
                                    vec![
                                        sym("+"),
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 24],
                                        vec![sym("shl"), sym("slot"), 6]
                                    ]
                                ]
                            ],
                            vec![
                                sym("op"),
                                sym("i64"),
                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("p"), 0]]
                            ],
                            vec![sym("id"), sym("i64"), vec![sym("load"), sym("i64"), sym("p"), 32]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("op"), 47],
                            vec![sym("call"), "rt_acr_zc_cqe", sym("r"), sym("id"), -125, 0]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("op"), 10],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("a"),
                                        sym("i64"),
                                        vec![
                                            sym("call"),
                                            "rt_acr_udp_cqe_record",
                                            sym("r"),
                                            vec![sym("-"), vec![sym("and"), sym("id"), 131071], 1],
                                            sym("id")
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), sym("a"), 0],
                                    vec![
                                        sym("progn"),
                                        vec![
                                            sym("store"),
                                            sym("i64"),
                                            vec![sym("i64->ptr"), sym("a")],
                                            32,
                                            vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 32], 12]
                                        ],
                                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 24, 0],
                                        vec![
                                            sym("store"),
                                            sym("i64"),
                                            vec![sym("i64->ptr"), sym("r")],
                                            4264,
                                            vec![sym("-"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4264], 1]
                                        ],
                                        vec![sym("call-void"), "rt_acr_p3_stat", sym("r"), 46, -1]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    vec![sym("set!"), sym("i"), vec![sym("and"), vec![sym("+"), sym("i"), 1], 4294967295]]
                ],
                vec![
                    sym("store-rel"),
                    sym("i32"),
                    sym("tail"),
                    0,
                    vec![sym("load-acq"), sym("i32"), sym("head"), 0]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_p3_cancel",
            vec![
                vec![sym("sb"), sym("i64")],
                vec![sym("r"), sym("i64")],
                vec![sym("id"), sym("i64")],
                vec![sym("wake0"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("head"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 56]],
                    vec![sym("tail"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 64]],
                    vec![
                        sym("seq"),
                        sym("i64"),
                        vec![
                            sym("zext"),
                            sym("i64"),
                            vec![sym("load-acq"), sym("i32"), vec![sym("i64->ptr"), sym("head")], 0]
                        ]
                    ],
                    vec![sym("wake"), sym("i64"), sym("wake0")],
                    vec![sym("retry"), sym("i64"), 0]
                ],
                vec![
                    sym("call-void"),
                    "rt_acr_uring_sqe",
                    sym("r"),
                    sym("seq"),
                    14,
                    -1,
                    sym("id"),
                    vec![sym("xor"), sym("id"), -1]
                ],
                vec![
                    sym("store"),
                    sym("i64"),
                    vec![sym("i64->ptr"), sym("r")],
                    256,
                    vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 256], 1]
                ],
                vec![
                    sym("store-rel"),
                    sym("i32"),
                    vec![sym("i64->ptr"), sym("tail")],
                    0,
                    vec![sym("trunc"), sym("i32"), vec![sym("+"), sym("seq"), 1]]
                ],
                vec![
                    sym("while"),
                    vec![
                        sym("and"),
                        vec![sym("<"), sym("retry"), 4],
                        vec![sym("!="), vec![sym("call"), "rt_acr_uring_pending", sym("r")], 0]
                    ],
                    vec![sym("call"), "rt_acr_uring_enter", sym("r"), 1, 0, 1, 0, 0],
                    vec![
                        sym("set!"),
                        sym("wake"),
                        vec![sym("call"), "rt_acr_uring_harvest_locked", sym("sb"), sym("r"), sym("wake")]
                    ],
                    vec![sym("set!"), sym("retry"), vec![sym("+"), sym("retry"), 1]]
                ],
                vec![
                    sym("store-rel"),
                    sym("i32"),
                    vec![sym("i64->ptr"), sym("tail")],
                    0,
                    vec![sym("load-acq"), sym("i32"), vec![sym("i64->ptr"), sym("head")], 0]
                ],
                vec![sym("ret"), sym("wake")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_p3_cancel_writes",
            vec![vec![sym("sb"), sym("i64")], vec![sym("r"), sym("i64")], vec![sym("wake0"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("p"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4240]],
                    vec![sym("wake"), sym("i64"), sym("wake0")]
                ],
                vec![
                    sym("while"),
                    vec![sym("!="), sym("p"), 0],
                    vec![
                        sym("if"),
                        vec![
                            sym("and"),
                            vec![
                                sym("!="),
                                vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("p")], 16], 1],
                                0
                            ],
                            vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("p")], 24], 0]
                        ],
                        vec![
                            sym("progn"),
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("p")], 24, 1],
                            vec![
                                sym("set!"),
                                sym("wake"),
                                vec![
                                    sym("call"),
                                    "rt_acr_p3_cancel",
                                    sym("sb"),
                                    sym("r"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("p")], 8],
                                    sym("wake")
                                ]
                            ],
                            vec![sym("set!"), sym("p"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4240]]
                        ],
                        vec![sym("set!"), sym("p"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("p")], 0]]
                    ]
                ],
                vec![sym("ret"), sym("wake")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_p3_retire",
            vec![vec![sym("sb"), sym("i64")], vec![sym("r"), sym("i64")], vec![sym("wake0"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![
                    sym("and"),
                    vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4240], 0],
                    vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4264], 0]
                ],
                vec![
                    sym("progn"),
                    vec![sym("call-void"), "rt_acr_udp_spill_all", sym("r")],
                    vec![sym("ret"), sym("wake0")]
                ]
            ],
            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4304, 1],
            vec![
                sym("if"),
                vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4312], 0],
                vec![
                    sym("progn"),
                    vec![sym("call-void"), "rt_acr_udp_spill_all", sym("r")],
                    vec![sym("ret"), sym("wake0")]
                ]
            ],
            vec![
                sym("let"),
                vec![
                    vec![sym("a"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4256]],
                    vec![sym("wake"), sym("i64"), sym("wake0")],
                    vec![sym("i"), sym("i64"), 0]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("call"), "rt_acr_uring_cq_ready", sym("r")], 0],
                    vec![
                        sym("set!"),
                        sym("wake"),
                        vec![sym("call"), "rt_acr_uring_harvest_locked", sym("sb"), sym("r"), sym("wake")]
                    ]
                ],
                vec![
                    sym("set!"),
                    sym("wake"),
                    vec![sym("call"), "rt_acr_p3_cancel_writes", sym("sb"), sym("r"), sym("wake")]
                ],
                vec![
                    sym("while"),
                    vec![sym("!="), sym("a"), 0],
                    vec![
                        sym("if"),
                        vec![
                            sym("!="),
                            vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 32], 1],
                            0
                        ],
                        vec![
                            sym("set!"),
                            sym("wake"),
                            vec![
                                sym("call"),
                                "rt_acr_p3_cancel",
                                sym("sb"),
                                sym("r"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 24],
                                sym("wake")
                            ]
                        ]
                    ],
                    vec![sym("set!"), sym("a"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("a")], 0]]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("i"), 8],
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("call"), "rt_acr_uring_cq_ready", sym("r")], 0],
                        vec![
                            sym("set!"),
                            sym("wake"),
                            vec![sym("call"), "rt_acr_uring_harvest_locked", sym("sb"), sym("r"), sym("wake")]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("and"),
                            vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4240], 0],
                            vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4264], 0]
                        ],
                        vec![sym("break")]
                    ],
                    vec![sym("call-void"), "rt_acr_uring_wait", sym("r"), 10000000],
                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("call"), "rt_acr_uring_cq_ready", sym("r")], 0],
                    vec![
                        sym("set!"),
                        sym("wake"),
                        vec![sym("call"), "rt_acr_uring_harvest_locked", sym("sb"), sym("r"), sym("wake")]
                    ]
                ],
                vec![sym("call-void"), "rt_acr_udp_spill_all", sym("r")],
                vec![sym("ret"), sym("wake")]
            ]
        ]
    ]
}

/// Emit ring creation, per-shard ring setup, queue reset and deferred ring enable.
// local
fn xa_acr_reactor_uring_setup_routines() -> Val {
    vec![vec![sym("routine"), "rt_acr_uring_open", vec![vec![sym("multi"), sym("i64")], vec![sym("mode"), sym("i64")]], sym("->"), vec![sym("i64")], vec![sym("attrs"), sym("noguard")], vec![sym("let*"), vec![
        vec![
            sym("test_gen"),
            sym("i64"),
            vec![
                sym("call"),
                "rt_acr_parse_env_u64",
                vec![sym("val->i64"), vec![sym("data"), "acr_d_env_uring_test_gen"]],
                25,
                0,
                0,
                2147483646
            ]
        ],
        vec![
            sym("test_fail"),
            sym("i64"),
            vec![
                sym("call"),
                "rt_acr_parse_env_u64",
                vec![sym("val->i64"), vec![sym("data"), "acr_d_env_uring_test_fail"]],
                32,
                0,
                0,
                2147483646
            ]
        ],
        vec![sym("p"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 120]]],
        vec![sym("probe"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 136]]],
        vec![sym("ops"), sym("i64"), vec![sym("if"), vec![sym("!="), sym("multi"), 0], 15, 8]],
        vec![sym("i"), sym("i64"), 0]
    ], vec![
        sym("while"),
        vec![sym("<"), sym("i"), 120],
        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("p")], sym("i"), 0],
        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 8]]
    ], vec![
        sym("if"),
        vec![sym("!="), sym("mode"), 0],
        vec![
            sym("store"),
            sym("i32"),
            vec![sym("i64->ptr"), sym("p")],
            8,
            vec![sym("trunc"), sym("i32"), vec![sym("or"), sym("mode"), 64]]
        ]
    ], vec![sym("let*"), vec![
        vec![sym("fd"), sym("i64"), vec![sym("call"), "rt_acr_sys_io_uring_setup", 256, sym("p")]],
        vec![
            sym("feat"),
            sym("i64"),
            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("p")], 20]]
        ]
    ], vec![sym("if"), vec![sym("<"), sym("fd"), 0], vec![sym("ret"), 0]], vec![sym("set!"), sym("i"), 0], vec![
        sym("while"),
        vec![sym("<"), sym("i"), vec![sym("+"), 16, vec![sym("shl"), sym("ops"), 3]]],
        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("probe")], sym("i"), 0],
        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 8]]
    ], vec![
        sym("let*"),
        vec![
            vec![sym("cancel"), sym("i64"), vec![sym("-"), sym("ops"), 1]],
            vec![sym("off"), sym("i64"), vec![sym("+"), 16, vec![sym("shl"), sym("cancel"), 3]]]
        ],
        vec![
            sym("if"),
            vec![
                sym("or"),
                vec![sym("!="), vec![sym("and"), sym("feat"), 258], 258],
                vec![
                    sym("<"),
                    vec![sym("call"), "rt_acr_sys_io_uring_register", sym("fd"), 8, sym("probe"), sym("ops")],
                    0
                ],
                vec![
                    sym("<"),
                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("probe")], 1]],
                    sym("ops")
                ],
                vec![
                    sym("!="),
                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("probe")], 64]],
                    6
                ],
                vec![
                    sym("!="),
                    vec![
                        sym("zext"),
                        sym("i64"),
                        vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("probe")], sym("off")]
                    ],
                    sym("cancel")
                ],
                vec![
                    sym("=="),
                    vec![
                        sym("and"),
                        vec![
                            sym("zext"),
                            sym("i64"),
                            vec![sym("load"), sym("i16"), vec![sym("i64->ptr"), sym("probe")], 66]
                        ],
                        1
                    ],
                    0
                ],
                vec![
                    sym("=="),
                    vec![
                        sym("and"),
                        vec![
                            sym("zext"),
                            sym("i64"),
                            vec![sym("load"), sym("i16"), vec![sym("i64->ptr"), sym("probe")], vec![sym("+"), sym("off"), 2]]
                        ],
                        1
                    ],
                    0
                ],
                vec![
                    sym("and"),
                    vec![sym("=="), sym("mode"), 0],
                    vec![sym("<"), vec![sym("call"), "rt_acr_sys_io_uring_enter", sym("fd"), 0, 0, 0, 0, 0], 0]
                ]
            ],
            vec![sym("progn"), vec![sym("sys-void"), sym("close"), sym("fd")], vec![sym("ret"), 0]]
        ]
    ], vec![
        sym("let*"),
        vec![
            vec![
                sym("ne"),
                sym("i64"),
                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("p")], 0]]
            ],
            vec![
                sym("nc"),
                sym("i64"),
                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("p")], 4]]
            ],
            vec![
                sym("arr"),
                sym("i64"),
                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("p")], 64]]
            ],
            vec![
                sym("cqe"),
                sym("i64"),
                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("p")], 100]]
            ],
            vec![sym("sl"), sym("i64"), vec![sym("+"), sym("arr"), vec![sym("*"), sym("ne"), 4]]],
            vec![sym("cl"), sym("i64"), vec![sym("+"), sym("cqe"), vec![sym("*"), sym("nc"), 16]]],
            vec![sym("one"), sym("i64"), vec![sym("and"), sym("feat"), 1]],
            vec![
                sym("slen"),
                sym("i64"),
                vec![
                    sym("if"),
                    vec![sym("and"), vec![sym("!="), sym("one"), 0], vec![sym(">"), sym("cl"), sym("sl")]],
                    sym("cl"),
                    sym("sl")
                ]
            ],
            vec![sym("elen"), sym("i64"), vec![sym("*"), sym("ne"), 64]],
            vec![sym("r"), sym("i64"), 0]
        ],
        vec![
            sym("if"),
            vec![
                sym("or"),
                vec![sym("<="), sym("ne"), 0],
                vec![sym(">"), sym("ne"), 256],
                vec![sym("!="), vec![sym("and"), sym("ne"), vec![sym("-"), sym("ne"), 1]], 0],
                vec![sym("<"), sym("nc"), sym("ne")],
                vec![sym("!="), vec![sym("and"), sym("nc"), vec![sym("-"), sym("nc"), 1]], 0]
            ],
            vec![sym("progn"), vec![sym("sys-void"), sym("close"), sym("fd")], vec![sym("ret"), 0]]
        ],
        vec![sym("set!"), sym("r"), vec![sym("sys"), sym("mmap"), 0, 8192, 3, 34, -1, 0]],
        vec![
            sym("if"),
            vec![sym("<="), sym("r"), 0],
            vec![sym("progn"), vec![sym("sys-void"), sym("close"), sym("fd")], vec![sym("ret"), 0]]
        ],
        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 0, sym("fd")],
        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 32, sym("slen")],
        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 40, sym("cl")],
        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 48, sym("elen")],
        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 224, vec![sym("+"), sym("r"), 384]],
        vec![
            sym("store"),
            sym("i64"),
            vec![sym("i64->ptr"), sym("r")],
            232,
            vec![sym("if"), vec![sym("=="), sym("mode"), 0], 1, 0]
        ],
        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 240, sym("mode")],
        vec![
            sym("if"),
            vec![sym("!="), vec![sym("and"), sym("mode"), 8192], 0],
            vec![
                sym("store"),
                sym("i64"),
                vec![sym("i64->ptr"), sym("r")],
                4184,
                vec![
                    sym("load-acq"),
                    sym("i64"),
                    vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_uring_batch_on"]],
                    0
                ]
            ]
        ],
        vec![
            sym("let"),
            vec![vec![sym("sq"), sym("i64"), vec![sym("sys"), sym("mmap"), 0, sym("slen"), 3, 1, sym("fd"), 0]]],
            vec![
                sym("if"),
                vec![sym("<="), sym("sq"), 0],
                vec![sym("progn"), vec![sym("call-void"), "rt_acr_uring_dispose", sym("r")], vec![sym("ret"), 0]]
            ],
            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 8, sym("sq")],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("cq"),
                        sym("i64"),
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("one"), 0],
                            sym("sq"),
                            vec![sym("sys"), sym("mmap"), 0, sym("cl"), 3, 1, sym("fd"), 134217728]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("<="), sym("cq"), 0],
                    vec![sym("progn"), vec![sym("call-void"), "rt_acr_uring_dispose", sym("r")], vec![sym("ret"), 0]]
                ],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 16, sym("cq")],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("es"),
                            sym("i64"),
                            vec![sym("sys"), sym("mmap"), 0, sym("elen"), 3, 1, sym("fd"), 268435456]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("<="), sym("es"), 0],
                        vec![sym("progn"), vec![sym("call-void"), "rt_acr_uring_dispose", sym("r")], vec![sym("ret"), 0]]
                    ],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 24, sym("es")]
                ]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("cq"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 16]],
                    vec![
                        sym("sm"),
                        sym("i64"),
                        vec![
                            sym("zext"),
                            sym("i64"),
                            vec![
                                sym("load"),
                                sym("i32"),
                                vec![
                                    sym("i64->ptr"),
                                    vec![
                                        sym("+"),
                                        sym("sq"),
                                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("p")], 48]]
                                    ]
                                ],
                                0
                            ]
                        ]
                    ],
                    vec![
                        sym("cm"),
                        sym("i64"),
                        vec![
                            sym("zext"),
                            sym("i64"),
                            vec![
                                sym("load"),
                                sym("i32"),
                                vec![
                                    sym("i64->ptr"),
                                    vec![
                                        sym("+"),
                                        sym("cq"),
                                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("p")], 88]]
                                    ]
                                ],
                                0
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), sym("sm"), vec![sym("-"), sym("ne"), 1]],
                        vec![sym("!="), sym("cm"), vec![sym("-"), sym("nc"), 1]],
                        vec![
                            sym("!="),
                            vec![
                                sym("zext"),
                                sym("i64"),
                                vec![
                                    sym("load"),
                                    sym("i32"),
                                    vec![
                                        sym("i64->ptr"),
                                        vec![
                                            sym("+"),
                                            sym("sq"),
                                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("p")], 52]]
                                        ]
                                    ],
                                    0
                                ]
                            ],
                            sym("ne")
                        ],
                        vec![
                            sym("!="),
                            vec![
                                sym("zext"),
                                sym("i64"),
                                vec![
                                    sym("load"),
                                    sym("i32"),
                                    vec![
                                        sym("i64->ptr"),
                                        vec![
                                            sym("+"),
                                            sym("cq"),
                                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("p")], 92]]
                                        ]
                                    ],
                                    0
                                ]
                            ],
                            sym("nc")
                        ]
                    ],
                    vec![sym("progn"), vec![sym("call-void"), "rt_acr_uring_dispose", sym("r")], vec![sym("ret"), 0]]
                ],
                vec![
                    sym("store"),
                    sym("i64"),
                    vec![sym("i64->ptr"), sym("r")],
                    56,
                    vec![
                        sym("+"),
                        sym("sq"),
                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("p")], 40]]
                    ]
                ],
                vec![
                    sym("store"),
                    sym("i64"),
                    vec![sym("i64->ptr"), sym("r")],
                    64,
                    vec![
                        sym("+"),
                        sym("sq"),
                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("p")], 44]]
                    ]
                ],
                vec![
                    sym("store"),
                    sym("i64"),
                    vec![sym("i64->ptr"), sym("r")],
                    168,
                    vec![
                        sym("+"),
                        sym("sq"),
                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("p")], 56]]
                    ]
                ],
                vec![
                    sym("store"),
                    sym("i64"),
                    vec![sym("i64->ptr"), sym("r")],
                    72,
                    vec![sym("+"), sym("sq"), sym("arr")]
                ],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 80, sym("sm")],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 88, sym("ne")],
                vec![
                    sym("store"),
                    sym("i64"),
                    vec![sym("i64->ptr"), sym("r")],
                    96,
                    vec![
                        sym("+"),
                        sym("cq"),
                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("p")], 80]]
                    ]
                ],
                vec![
                    sym("store"),
                    sym("i64"),
                    vec![sym("i64->ptr"), sym("r")],
                    104,
                    vec![
                        sym("+"),
                        sym("cq"),
                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("p")], 84]]
                    ]
                ],
                vec![
                    sym("store"),
                    sym("i64"),
                    vec![sym("i64->ptr"), sym("r")],
                    112,
                    vec![sym("+"), sym("cq"), sym("cqe")]
                ],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 120, sym("cm")],
                vec![
                    sym("store"),
                    sym("i64"),
                    vec![sym("i64->ptr"), sym("r")],
                    136,
                    vec![
                        sym("+"),
                        sym("cq"),
                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("p")], 96]]
                    ]
                ]
            ],
            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 128, sym("test_gen")],
            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 160, sym("test_fail")],
            vec![sym("ret"), sym("r")]
        ]
    ]]]], vec![
        sym("routine"),
        "rt_acr_uring_init_shards",
        vec![vec![sym("shards"), sym("i64")], vec![sym("ns"), sym("i64")]],
        sym("->"),
        None,
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("let"),
            vec![vec![sym("i"), sym("i64"), 0]],
            vec![
                sym("while"),
                vec![sym("<"), sym("i"), sym("ns")],
                vec![
                    sym("let"),
                    vec![vec![sym("ring"), sym("i64"), vec![sym("call"), "rt_acr_uring_open", 0, 0]]],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("ring"), 0],
                        vec![
                            sym("progn"),
                            vec![
                                sym("while"),
                                vec![sym(">"), sym("i"), 0],
                                vec![sym("set!"), sym("i"), vec![sym("-"), sym("i"), 1]],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("sb"), sym("i64"), vec![sym("+"), sym("shards"), vec![sym("shl"), sym("i"), 7]]]],
                                    vec![
                                        sym("call-void"),
                                        "rt_acr_uring_dispose",
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 40]
                                    ],
                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 40, 0]
                                ]
                            ],
                            vec![sym("ret")]
                        ]
                    ],
                    vec![
                        sym("store"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("+"), sym("shards"), vec![sym("shl"), sym("i"), 7]]],
                        40,
                        sym("ring")
                    ]
                ],
                vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
            ]
        ]
    ], vec![
        sym("routine"),
        "rt_acr_uring_queue_locked",
        vec![vec![sym("sb"), sym("i64")], vec![sym("w"), sym("i64")]],
        sym("->"),
        None,
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("let"),
            vec![vec![sym("last"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 56]]],
            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 96, 0],
            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 56, sym("w")],
            vec![
                sym("if"),
                vec![sym("=="), sym("last"), 0],
                vec![
                    sym("progn"),
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 48, sym("w")],
                    vec![sym("call-void"), "rt_acr_uring_kick", sym("sb")]
                ],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("last")], 96, sym("w")]
            ]
        ]
    ], vec![
        sym("routine"),
        "rt_acr_uring_enable_locked",
        vec![vec![sym("r"), sym("i64")]],
        sym("->"),
        vec![sym("i64")],
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("if"),
            vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 232], 0],
            vec![sym("ret"), 1]
        ],
        vec![
            sym("let"),
            vec![
                vec![
                    sym("rc"),
                    sym("i64"),
                    vec![
                        sym("call"),
                        "rt_acr_sys_io_uring_register",
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 0],
                        12,
                        0,
                        0
                    ]
                ]
            ],
            vec![
                sym("if"),
                vec![sym("<"), sym("rc"), 0],
                vec![
                    sym("progn"),
                    vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 216, 1],
                    vec![sym("ret"), 0]
                ]
            ]
        ],
        vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 232, 1],
        vec![sym("ret"), 1]
    ]]
}

/// Emit ring mode probing, SQE reservation, flushing and the overflow SQ queue.
// local
fn xa_acr_reactor_uring_queue_routines() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_acr_uring_probe_mode",
            vec![vec![sym("mode"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![sym("apple"), vec![sym("ret"), 0]],
                vec![sym("android"), vec![sym("ret"), 0]],
                vec![
                    sym("portable"),
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("r"), sym("i64"), vec![sym("call"), "rt_acr_uring_open", 1, sym("mode")]],
                            vec![sym("ok"), sym("i64"), 0]
                        ],
                        vec![sym("if"), vec![sym("=="), sym("r"), 0], vec![sym("ret"), 0]],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("ev"),
                                    sym("i64"),
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), vec![sym("call"), "rt_acr_uring_enable_locked", sym("r")], 0],
                                        vec![sym("call"), "rt_acr_sys_eventfd2", 1, 526336],
                                        -1
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym(">="), sym("ev"), 0],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![sym("ts"), sym("ptr"), vec![sym("alloca"), 16]],
                                        vec![sym("arg"), sym("ptr"), vec![sym("alloca"), 24]]
                                    ],
                                    vec![sym("call-void"), "rt_acr_uring_sqe", sym("r"), 0, 6, sym("ev"), 4294967297, 1],
                                    vec![
                                        sym("store-rel"),
                                        sym("i32"),
                                        vec![sym("i64->ptr"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 64]],
                                        0,
                                        vec![sym("trunc"), sym("i32"), 1]
                                    ],
                                    vec![sym("store"), sym("i64"), sym("ts"), 0, 0],
                                    vec![sym("store"), sym("i64"), sym("ts"), 8, 100000000],
                                    vec![sym("store"), sym("i64"), sym("arg"), 0, 0],
                                    vec![sym("store"), sym("i64"), sym("arg"), 8, 0],
                                    vec![sym("store"), sym("i64"), sym("arg"), 16, vec![sym("ptr->i64"), sym("ts")]],
                                    vec![
                                        sym("if"),
                                        vec![
                                            sym("and"),
                                            vec![
                                                sym(">="),
                                                vec![
                                                    sym("call"),
                                                    "rt_acr_sys_io_uring_enter",
                                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 0],
                                                    1,
                                                    1,
                                                    9,
                                                    vec![sym("ptr->i64"), sym("arg")],
                                                    24
                                                ],
                                                0
                                            ],
                                            vec![
                                                sym("!="),
                                                vec![
                                                    sym("load-acq"),
                                                    sym("i32"),
                                                    vec![sym("i64->ptr"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 104]],
                                                    0
                                                ],
                                                vec![sym("trunc"), sym("i32"), 0]
                                            ]
                                        ],
                                        vec![
                                            sym("let"),
                                            vec![
                                                vec![
                                                    sym("c"),
                                                    sym("ptr"),
                                                    vec![sym("i64->ptr"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 112]]
                                                ]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![
                                                    sym("and"),
                                                    vec![sym("=="), vec![sym("load"), sym("i64"), sym("c"), 0], 1],
                                                    vec![
                                                        sym("!="),
                                                        vec![sym("and"), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("c"), 12]], 2],
                                                        0
                                                    ]
                                                ],
                                                vec![sym("set!"), sym("ok"), 1]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            vec![sym("call-void"), "rt_acr_uring_dispose", sym("r")],
                            vec![sym("if"), vec![sym(">="), sym("ev"), 0], vec![sym("sys-void"), sym("close"), sym("ev")]]
                        ],
                        vec![sym("ret"), sym("ok")]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_uring_choose_mode",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![
                    sym("and"),
                    vec![
                        sym("!="),
                        vec![
                            sym("call"),
                            "rt_acr_parse_env_u64",
                            vec![sym("val->i64"), vec![sym("data"), "acr_d_env_uring_defer"]],
                            25,
                            1,
                            0,
                            1
                        ],
                        0
                    ],
                    vec![sym("!="), vec![sym("call"), "rt_acr_uring_probe_mode", 12800], 0]
                ],
                vec![sym("ret"), 12801]
            ],
            vec![
                sym("if"),
                vec![sym("!="), vec![sym("call"), "rt_acr_uring_probe_mode", 768], 0],
                vec![sym("ret"), 769]
            ],
            vec![sym("ret"), vec![sym("call"), "rt_acr_uring_probe_mode", 0]]
        ],
        vec![
            sym("routine"),
            "rt_acr_uring_probe_multi",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("ret"),
                vec![sym("if"), vec![sym("!="), vec![sym("call"), "rt_acr_uring_choose_mode"], 0], 1, 0]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_uring_put_locked",
            vec![
                vec![sym("r"), sym("i64")],
                vec![sym("op"), sym("i64")],
                vec![sym("fd"), sym("i64")],
                vec![sym("arg"), sym("i64")],
                vec![sym("id"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 216], 0],
                vec![sym("ret"), 0]
            ],
            vec![
                sym("if"),
                vec![
                    sym("and"),
                    vec![
                        sym(">="),
                        vec![sym("call"), "rt_acr_uring_pending", sym("r")],
                        vec![sym("call"), "rt_acr_uring_batch_limit", sym("r")]
                    ],
                    vec![sym("=="), vec![sym("call"), "rt_acr_uring_flush_locked", sym("r")], 0]
                ],
                vec![sym("ret"), 0]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("st"),
                        sym("ptr"),
                        vec![sym("i64->ptr"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 64]]
                    ],
                    vec![
                        sym("tail"),
                        sym("i64"),
                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("st"), 0]]
                    ]
                ],
                vec![
                    sym("call-void"),
                    "rt_acr_uring_sqe",
                    sym("r"),
                    sym("tail"),
                    sym("op"),
                    sym("fd"),
                    sym("arg"),
                    sym("id")
                ],
                vec![
                    sym("store-rel"),
                    sym("i32"),
                    sym("st"),
                    0,
                    vec![sym("trunc"), sym("i32"), vec![sym("+"), sym("tail"), 1]]
                ],
                vec![sym("ret"), vec![sym("+"), sym("tail"), 1]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_uring_pending",
            vec![vec![sym("r"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("ret"),
                vec![
                    sym("and"),
                    vec![
                        sym("-"),
                        vec![
                            sym("zext"),
                            sym("i64"),
                            vec![
                                sym("load-acq"),
                                sym("i32"),
                                vec![sym("i64->ptr"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 64]],
                                0
                            ]
                        ],
                        vec![
                            sym("zext"),
                            sym("i64"),
                            vec![
                                sym("load-acq"),
                                sym("i32"),
                                vec![sym("i64->ptr"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 56]],
                                0
                            ]
                        ]
                    ],
                    4294967295
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_uring_batch_limit",
            vec![vec![sym("r"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("ret"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 88]]
        ],
        vec![
            sym("routine"),
            "rt_acr_uring_enter",
            vec![
                vec![sym("r"), sym("i64")],
                vec![sym("n"), sym("i64")],
                vec![sym("minc"), sym("i64")],
                vec![sym("flags"), sym("i64")],
                vec![sym("arg"), sym("i64")],
                vec![sym("len"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("rc"),
                        sym("i64"),
                        vec![
                            sym("call"),
                            "rt_acr_sys_io_uring_enter",
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 0],
                            sym("n"),
                            sym("minc"),
                            sym("flags"),
                            sym("arg"),
                            sym("len")
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("rc"), -17],
                    vec![
                        sym("xadd"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_uring_eexist"]],
                        0,
                        1
                    ]
                ],
                vec![sym("ret"), sym("rc")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_uring_flush_locked",
            vec![vec![sym("r"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 216], 0],
                vec![sym("ret"), 0]
            ],
            vec![
                sym("let"),
                vec![vec![sym("n"), sym("i64"), vec![sym("call"), "rt_acr_uring_pending", sym("r")]]],
                vec![
                    sym("while"),
                    vec![sym("!="), sym("n"), 0],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("rc"),
                                sym("i64"),
                                vec![
                                    sym("call"),
                                    "rt_acr_uring_enter",
                                    sym("r"),
                                    sym("n"),
                                    0,
                                    vec![
                                        sym("if"),
                                        vec![sym(">"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 256], 0],
                                        1,
                                        0
                                    ],
                                    0,
                                    0
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("rc"), -16],
                            vec![
                                sym("set!"),
                                sym("rc"),
                                vec![sym("call"), "rt_acr_uring_enter", sym("r"), sym("n"), 0, 1, 0, 0]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("and"), vec![sym("<"), sym("rc"), 0], vec![sym("!="), sym("rc"), -4]],
                            vec![
                                sym("progn"),
                                vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 216, 1],
                                vec![sym("ret"), 0]
                            ]
                        ]
                    ],
                    vec![sym("set!"), sym("n"), vec![sym("call"), "rt_acr_uring_pending", sym("r")]]
                ],
                vec![sym("ret"), 1]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_uring_clear_queue",
            vec![vec![sym("r"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("first"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("r"), 384]]],
                    vec![sym("b"), sym("i64"), vec![sym("load"), sym("i64"), sym("first"), 0]]
                ],
                vec![
                    sym("while"),
                    vec![sym("!="), sym("b"), 0],
                    vec![
                        sym("let"),
                        vec![vec![sym("next"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("b")], 0]]],
                        vec![sym("sys-void"), sym("munmap"), sym("b"), 4096],
                        vec![sym("set!"), sym("b"), sym("next")]
                    ]
                ],
                vec![sym("store"), sym("i64"), sym("first"), 0, 0],
                vec![sym("store-rel"), sym("i64"), sym("first"), 8, 0],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 224, vec![sym("+"), sym("r"), 384]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_uring_enqueue_locked",
            vec![vec![sym("r"), sym("i64")], vec![sym("id"), sym("i64")], vec![sym("out"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 216], 0],
                vec![sym("ret"), 0]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("b"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 224]],
                    vec![sym("n"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("b")], 8]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("=="),
                        sym("n"),
                        vec![sym("if"), vec![sym("=="), sym("b"), vec![sym("+"), sym("r"), 384]], 229, 255]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("next"), sym("i64"), vec![sym("sys"), sym("mmap"), 0, 4096, 3, 34, -1, 0]]],
                        vec![
                            sym("if"),
                            vec![sym("<="), sym("next"), 0],
                            vec![
                                sym("progn"),
                                vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 216, 1],
                                vec![sym("ret"), 0]
                            ]
                        ],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("b")], 0, sym("next")],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 224, sym("next")],
                        vec![sym("set!"), sym("b"), sym("next")],
                        vec![sym("set!"), sym("n"), 0]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("entry"),
                            sym("ptr"),
                            vec![sym("i64->ptr"), vec![sym("+"), vec![sym("+"), sym("b"), 16], vec![sym("shl"), sym("n"), 4]]]
                        ]
                    ],
                    vec![sym("store"), sym("i64"), sym("entry"), 0, sym("id")],
                    vec![sym("store"), sym("i64"), sym("entry"), 8, sym("out")]
                ],
                vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("b")], 8, vec![sym("+"), sym("n"), 1]],
                vec![
                    sym("if"),
                    vec![sym("<"), sym("id"), 0],
                    vec![
                        sym("store"),
                        sym("i64"),
                        vec![sym("i64->ptr"), sym("r")],
                        256,
                        vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 256], 1]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("<"), sym("id"), 0],
                    vec![
                        sym("store-rel"),
                        sym("i64"),
                        vec![sym("i64->ptr"), sym("r")],
                        288,
                        vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 288], 1]
                    ]
                ],
                vec![sym("ret"), 1]
            ]
        ]
    ]
}

/// Emit submission, cross-thread kicks, eventfd draining and fd unwatch/forget.
// local
fn xa_acr_reactor_uring_submit_routines() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_acr_uring_stage_batch_locked",
            vec![vec![sym("sb"), sym("i64")], vec![sym("r"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 216], 0],
                vec![sym("ret"), 0]
            ],
            vec![
                sym("let"),
                vec![
                    vec![sym("b"), sym("i64"), vec![sym("+"), sym("r"), 384]],
                    vec![sym("owner"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 64]],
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
                vec![
                    sym("while"),
                    vec![sym("!="), sym("b"), 0],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("i"), sym("i64"), 0],
                            vec![sym("n"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("b")], 8]]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("i"), sym("n")],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![
                                        sym("entry"),
                                        sym("ptr"),
                                        vec![sym("i64->ptr"), vec![sym("+"), vec![sym("+"), sym("b"), 16], vec![sym("shl"), sym("i"), 4]]]
                                    ],
                                    vec![sym("id"), sym("i64"), vec![sym("load"), sym("i64"), sym("entry"), 0]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("<"), sym("id"), 0],
                                    vec![
                                        sym("if"),
                                        vec![
                                            sym("=="),
                                            vec![
                                                sym("call"),
                                                "rt_acr_uring_put_locked",
                                                sym("r"),
                                                14,
                                                -1,
                                                vec![sym("xor"), sym("id"), -1],
                                                sym("id")
                                            ],
                                            0
                                        ],
                                        vec![sym("ret"), 0]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), vec![sym("and"), sym("id"), 4611686018427387904], 0],
                                        vec![
                                            sym("if"),
                                            vec![
                                                sym("=="),
                                                vec![
                                                    sym("call"),
                                                    "rt_acr_upb_sqe_locked",
                                                    sym("r"),
                                                    sym("id"),
                                                    vec![sym("load"), sym("i64"), sym("entry"), 8]
                                                ],
                                                0
                                            ],
                                            vec![sym("ret"), 0]
                                        ],
                                        vec![
                                            sym("let*"),
                                            vec![
                                                vec![sym("fd"), sym("i64"), vec![sym("-"), vec![sym("and"), sym("id"), 131071], 1]],
                                                vec![sym("sp"), sym("i64"), vec![sym("+"), sym("tbl"), vec![sym("shl"), sym("fd"), 6]]]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![
                                                    sym("and"),
                                                    vec![
                                                        sym("=="),
                                                        vec![sym("and"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("sp")], 16], 65535],
                                                        sym("owner")
                                                    ],
                                                    vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sp")], 24], sym("id")]
                                                ],
                                                vec![
                                                    sym("let"),
                                                    vec![
                                                        vec![
                                                            sym("arg"),
                                                            sym("i64"),
                                                            vec![
                                                                sym("or"),
                                                                vec![sym("shl"), vec![sym("or"), 8219, vec![sym("load"), sym("i64"), sym("entry"), 8]], 32],
                                                                1
                                                            ]
                                                        ]
                                                    ],
                                                    vec![
                                                        sym("if"),
                                                        vec![
                                                            sym("=="),
                                                            vec![sym("call"), "rt_acr_uring_put_locked", sym("r"), 6, sym("fd"), sym("arg"), sym("id")],
                                                            0
                                                        ],
                                                        vec![sym("ret"), 0]
                                                    ],
                                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("sp")], 48, 1],
                                                    vec![
                                                        sym("store"),
                                                        sym("i64"),
                                                        vec![sym("i64->ptr"), sym("r")],
                                                        264,
                                                        vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 264], 1]
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ]
                                ],
                                vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                            ]
                        ]
                    ],
                    vec![sym("set!"), sym("b"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("b")], 0]]
                ],
                vec![sym("call-void"), "rt_acr_uring_clear_queue", sym("r")],
                vec![sym("ret"), 1]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_uring_submit_locked",
            vec![vec![sym("sb"), sym("i64")], vec![sym("r"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("tk"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 288]]],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("=="), vec![sym("call"), "rt_acr_uring_stage_batch_locked", sym("sb"), sym("r")], 0],
                        vec![sym("=="), vec![sym("call"), "rt_acr_uring_flush_locked", sym("r")], 0]
                    ],
                    vec![sym("ret"), 0]
                ],
                vec![sym("tailcall"), "rt_acr_uring_drain_locked", sym("r"), sym("tk")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_uring_poll_submit_locked",
            vec![vec![sym("sb"), sym("i64")], vec![sym("r"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![
                    sym("or"),
                    vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4184], 0],
                    vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 256], 0],
                    vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 312], 0]
                ],
                vec![sym("tailcall"), "rt_acr_uring_submit_locked", sym("sb"), sym("r")]
            ],
            vec![sym("tailcall"), "rt_acr_uring_stage_batch_locked", sym("sb"), sym("r")]
        ],
        vec![
            sym("routine"),
            "rt_acr_uring_local_p",
            vec![vec![sym("sb"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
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
                    sym("ret"),
                    vec![
                        sym("if"),
                        vec![
                            sym("and"),
                            vec![sym("!="), sym("cw"), 0],
                            vec![
                                sym("=="),
                                vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cw")], 72], 1],
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 64]
                            ]
                        ],
                        1,
                        0
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_uring_kick",
            vec![vec![sym("sb"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("owner"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 64]]],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("owner"), 0],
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
                                sym("let"),
                                vec![
                                    vec![
                                        sym("target"),
                                        sym("i64"),
                                        vec![sym("+"), sym("warr"), vec![sym("*"), vec![sym("-"), sym("owner"), 1], 192]]
                                    ]
                                ],
                                vec![sym("fence")],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("target")], 176], 1],
                                    vec![
                                        sym("let"),
                                        vec![vec![sym("mode"), sym("i64"), vec![sym("call"), "rt_acr_claim_worker_wake_ex", sym("target")]]],
                                        vec![
                                            sym("if"),
                                            vec![sym("!="), sym("mode"), 0],
                                            vec![sym("call-void"), "rt_acr_signal_worker", sym("target"), sym("mode")]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ]
            ],
            vec![
                sym("let"),
                vec![
                    vec![sym("one"), sym("ptr"), vec![sym("alloca"), 8]],
                    vec![sym("fd"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 16]]
                ],
                vec![sym("store"), sym("i64"), sym("one"), 0, 1],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("rc"),
                            sym("i64"),
                            vec![sym("sys"), sym("write"), sym("fd"), vec![sym("ptr->i64"), sym("one")], 8]
                        ]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("=="), sym("rc"), -4],
                        vec![
                            sym("set!"),
                            sym("rc"),
                            vec![sym("sys"), sym("write"), sym("fd"), vec![sym("ptr->i64"), sym("one")], 8]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_reactor_evfd_drain",
            vec![vec![sym("sb"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("buf"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 8]]],
                    vec![sym("fd"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 16]],
                    vec![sym("rc"), sym("i64"), vec![sym("sys"), sym("read"), sym("fd"), sym("buf"), 8]]
                ],
                vec![
                    sym("while"),
                    vec![sym("=="), sym("rc"), -4],
                    vec![sym("set!"), sym("rc"), vec![sym("sys"), sym("read"), sym("fd"), sym("buf"), 8]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_uring_unwatch_locked",
            vec![vec![sym("r"), sym("i64")], vec![sym("sp"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("p"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sp")], 32]],
                    vec![sym("n"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sp")], 40]]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("p"), 0],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("p")], 40, sym("n")],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 184, sym("n")]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("n"), 0],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("n")], 32, sym("p")]
                ],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("sp")], 24, 0],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("sp")], 48, 0],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("sp")], 56, 0]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_uring_cancel_token_locked",
            vec![vec![sym("r"), sym("i64")], vec![sym("id"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("tailcall"), "rt_acr_uring_enqueue_locked", sym("r"), vec![sym("xor"), sym("id"), -1], 0]
        ],
        vec![
            sym("routine"),
            "rt_acr_uring_forget_locked",
            vec![vec![sym("sb"), sym("i64")], vec![sym("fd"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("owner"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 64]],
                    vec![
                        sym("r"),
                        sym("i64"),
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("owner"), 0],
                            0,
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 48]
                        ]
                    ],
                    vec![sym("sp"), sym("i64"), vec![sym("call"), "rt_acr_reactor_fdst_ptr", sym("fd")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("=="), sym("r"), 0],
                        vec![sym("=="), sym("sp"), 0],
                        vec![sym("u>="), sym("fd"), 65536]
                    ],
                    vec![sym("ret"), 0]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("id"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sp")], 24]],
                        vec![sym("armed"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sp")], 48]],
                        vec![
                            sym("q"),
                            sym("i64"),
                            vec![sym("call"), "rt_acr_upb_forget_locked", sym("sb"), sym("r"), sym("fd")]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4272], 0],
                        vec![
                            sym("set!"),
                            sym("q"),
                            vec![sym("or"), sym("q"), vec![sym("call"), "rt_acr_udp_forget", sym("sb"), sym("r"), sym("fd")]]
                        ]
                    ],
                    vec![sym("if"), vec![sym("!="), vec![sym("and"), sym("q"), 2], 0], vec![sym("ret"), 1]],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("id"), 0],
                        vec![
                            sym("progn"),
                            vec![
                                sym("if"),
                                vec![
                                    sym("and"),
                                    vec![sym("=="), sym("q"), 1],
                                    vec![sym("=="), vec![sym("call"), "rt_acr_uring_submit_locked", sym("sb"), sym("r")], 0]
                                ],
                                vec![sym("ret"), 1]
                            ],
                            vec![sym("ret"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 216]]
                        ]
                    ],
                    vec![sym("call-void"), "rt_acr_uring_unwatch_locked", sym("r"), sym("sp")],
                    vec![
                        sym("store"),
                        sym("i64"),
                        vec![sym("i64->ptr"), sym("r")],
                        208,
                        vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 208], 1]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("armed"), 0],
                        vec![
                            sym("progn"),
                            vec![
                                sym("if"),
                                vec![sym("=="), vec![sym("call"), "rt_acr_uring_cancel_token_locked", sym("r"), sym("id")], 0],
                                vec![sym("ret"), 1]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("!="), vec![sym("call"), "rt_acr_uring_local_p", sym("sb")], 0],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), vec![sym("call"), "rt_acr_uring_submit_locked", sym("sb"), sym("r")], 0],
                                    vec![sym("ret"), 1]
                                ],
                                vec![
                                    sym("progn"),
                                    vec![
                                        sym("store"),
                                        sym("i64"),
                                        vec![sym("i64->ptr"), sym("r")],
                                        248,
                                        vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 248], 1]
                                    ],
                                    vec![sym("call-void"), "rt_acr_uring_kick", sym("sb")]
                                ]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("and"),
                            vec![sym("=="), sym("q"), 1],
                            vec![sym("=="), sym("armed"), 0],
                            vec![sym("=="), vec![sym("call"), "rt_acr_uring_submit_locked", sym("sb"), sym("r")], 0]
                        ],
                        vec![sym("ret"), 1]
                    ],
                    vec![sym("ret"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 216]]
                ]
            ]
        ]
    ]
}

/// Emit multishot watch arming, refresh, writer release and ring migration.
// local
fn xa_acr_reactor_uring_watch_routines() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_acr_uring_watch_locked",
            vec![
                vec![sym("r"), sym("i64")],
                vec![sym("sp"), sym("i64")],
                vec![sym("fd"), sym("i64")],
                vec![sym("out"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("if"), vec![sym("u>="), sym("fd"), 65536], vec![sym("ret"), 0]],
            vec![
                sym("let"),
                vec![vec![sym("old_id"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sp")], 24]]],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("old_id"), 0],
                    vec![
                        sym("progn"),
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("out"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sp")], 56]],
                            vec![sym("ret"), 1]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sp")], 48], 0],
                                vec![sym("=="), vec![sym("call"), "rt_acr_uring_cancel_token_locked", sym("r"), sym("old_id")], 0]
                            ],
                            vec![sym("ret"), 0]
                        ]
                    ]
                ]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("gen"),
                        sym("i64"),
                        vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 128], 1]
                    ],
                    vec![
                        sym("id"),
                        sym("i64"),
                        vec![sym("or"), vec![sym("shl"), sym("gen"), 17], vec![sym("+"), sym("fd"), 1]]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym(">="), sym("gen"), 8796093022208],
                    vec![
                        sym("progn"),
                        vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 216, 1],
                        vec![sym("ret"), 0]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("=="),
                        vec![sym("call"), "rt_acr_uring_enqueue_locked", sym("r"), sym("id"), sym("out")],
                        0
                    ],
                    vec![sym("ret"), 0]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("st"),
                            sym("i64"),
                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("sp")], 0]]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sp")], 24], 0],
                        vec![
                            sym("let"),
                            vec![vec![sym("old"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 184]]],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("sp")], 32, 0],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("sp")], 40, sym("old")],
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("old"), 0],
                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("old")], 32, sym("sp")]
                            ],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 184, sym("sp")]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), vec![sym("and"), sym("st"), 64], 0],
                        vec![
                            sym("progn"),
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
                                sym("store"),
                                sym("i32"),
                                vec![sym("i64->ptr"), sym("sp")],
                                0,
                                vec![sym("trunc"), sym("i32"), vec![sym("or"), sym("st"), 64]]
                            ]
                        ]
                    ],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("sp")], 24, sym("id")],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("sp")], 48, 0],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("sp")], 56, sym("out")]
                ],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 128, sym("gen")],
                vec![
                    sym("store"),
                    sym("i64"),
                    vec![sym("i64->ptr"), sym("r")],
                    192,
                    vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 192], 1]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("inject"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 160]]],
                    vec![
                        sym("if"),
                        vec![sym(">"), sym("inject"), 0],
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![sym("i64->ptr"), sym("r")],
                            160,
                            vec![sym("if"), vec![sym("=="), sym("inject"), 1], -1, vec![sym("-"), sym("inject"), 1]]
                        ]
                    ]
                ],
                vec![sym("ret"), 1]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_uring_refresh_locked",
            vec![
                vec![sym("r"), sym("i64")],
                vec![sym("sp"), sym("i64")],
                vec![sym("fd"), sym("i64")],
                vec![sym("more"), sym("i64")]
            ],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("w"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sp")], 8]],
                    vec![sym("active"), sym("i64"), 0],
                    vec![sym("out"), sym("i64"), 0]
                ],
                vec![
                    sym("while"),
                    vec![sym("!="), sym("w"), 0],
                    vec![
                        sym("if"),
                        vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 112], 2],
                        vec![
                            sym("progn"),
                            vec![sym("set!"), sym("active"), 1],
                            vec![
                                sym("set!"),
                                sym("out"),
                                vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 24], 4]
                            ],
                            vec![sym("if"), vec![sym("!="), sym("out"), 0], vec![sym("break")]]
                        ]
                    ],
                    vec![sym("set!"), sym("w"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 120]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("more"), 0],
                    vec![sym("call-void"), "rt_acr_uring_unwatch_locked", sym("r"), sym("sp")]
                ],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("!="), sym("more"), 0], vec![sym("!="), sym("active"), 0]],
                    vec![sym("call"), "rt_acr_uring_watch_locked", sym("r"), sym("sp"), sym("fd"), sym("out")]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_uring_writer_left_locked",
            vec![vec![sym("sb"), sym("i64")], vec![sym("w"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![
                    sym("and"),
                    vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 112], 2],
                    vec![
                        sym("!="),
                        vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 24], 4],
                        0
                    ]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("r"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 48]],
                        vec![sym("fd"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 16]],
                        vec![sym("sp"), sym("i64"), vec![sym("call"), "rt_acr_reactor_fdst_ptr", sym("fd")]]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("and"),
                            vec![sym("!="), sym("r"), 0],
                            vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sp")], 56], 0]
                        ],
                        vec![
                            sym("progn"),
                            vec![sym("call-void"), "rt_acr_uring_refresh_locked", sym("r"), sym("sp"), sym("fd"), 2],
                            vec![
                                sym("if"),
                                vec![sym("=="), vec![sym("call"), "rt_acr_uring_local_p", sym("sb")], 0],
                                vec![sym("call-void"), "rt_acr_uring_kick", sym("sb")]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_uring_migrate_locked",
            vec![vec![sym("sb"), sym("i64")], vec![sym("r"), sym("i64")], vec![sym("wake0"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![
                    sym("and"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4104], 0],
                        vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4240], 0],
                        vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4256], 0]
                    ],
                    vec![sym("=="), vec![sym("call"), "rt_acr_uring_local_p", sym("sb")], 0]
                ],
                vec![
                    sym("progn"),
                    vec![sym("call-void"), "rt_acr_uring_kick", sym("sb")],
                    vec![sym("ret"), sym("wake0")]
                ]
            ],
            vec![
                sym("let"),
                vec![
                    vec![sym("wake"), sym("i64"), sym("wake0")],
                    vec![sym("whd"), sym("i64"), vec![sym("+"), sym("sb"), 24]],
                    vec![sym("sp"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 184]]
                ],
                vec![
                    sym("while"),
                    vec![sym("!="), sym("sp"), 0],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("sp")], 24, 0],
                    vec![
                        sym("store"),
                        sym("i32"),
                        vec![sym("i64->ptr"), sym("sp")],
                        0,
                        vec![
                            sym("trunc"),
                            sym("i32"),
                            vec![
                                sym("and"),
                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("sp")], 0]],
                                -224
                            ]
                        ]
                    ],
                    vec![sym("set!"), sym("sp"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sp")], 40]]
                ],
                vec![
                    sym("set!"),
                    sym("wake"),
                    vec![sym("call"), "rt_acr_upb_retire_locked", sym("sb"), sym("r"), sym("wake")]
                ],
                vec![sym("call-void"), "rt_acr_uring_dispose", sym("r")],
                vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 48, 0],
                vec![
                    sym("let"),
                    vec![vec![sym("w"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("whd")], 0]]],
                    vec![
                        sym("while"),
                        vec![sym("!="), sym("w"), 0],
                        vec![
                            sym("let"),
                            vec![vec![sym("n"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 0]]],
                            vec![
                                sym("if"),
                                vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 112], 2],
                                vec![
                                    sym("progn"),
                                    vec![sym("call-void"), "rt_acr_reactor_unlink_locked", sym("whd"), sym("w")],
                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 112, 0],
                                    vec![
                                        sym("let"),
                                        vec![
                                            vec![
                                                sym("rc"),
                                                sym("i64"),
                                                vec![sym("call"), "rt_acr_reactor_epoll_link_locked", sym("sb"), sym("w"), 1]
                                            ]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("!="), sym("rc"), 0],
                                            vec![
                                                sym("progn"),
                                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 48, sym("rc")],
                                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 0, sym("wake")],
                                                vec![sym("set!"), sym("wake"), sym("w")]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 32], 0],
                                                vec![sym("call"), "rt_acr_reactor_heap_push", sym("sb"), sym("w")]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            vec![sym("set!"), sym("w"), sym("n")]
                        ]
                    ]
                ],
                vec![
                    sym("store-rel"),
                    sym("i64"),
                    vec![sym("i64->ptr"), sym("sb")],
                    40,
                    vec![
                        sym("if"),
                        vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 104], 0],
                        0,
                        vec![
                            sym("load"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 96]],
                            0
                        ]
                    ]
                ],
                vec![sym("ret"), sym("wake")]
            ]
        ]
    ]
}

/// Emit CQE harvesting, ring retirement, the bridge poll and completion readiness probes.
// local
fn xa_acr_reactor_uring_harvest_routines() -> Val {
    vec![vec![sym("routine"), "rt_acr_uring_harvest_locked", vec![vec![sym("sb"), sym("i64")], vec![sym("r"), sym("i64")], vec![sym("wake0"), sym("i64")]], sym("->"), vec![sym("i64")], vec![sym("attrs"), sym("noguard")], vec![sym("let*"), vec![
        vec![sym("ch"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 96]],
        vec![
            sym("h"),
            sym("i64"),
            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("ch")], 0]]
        ],
        vec![
            sym("end"),
            sym("i64"),
            vec![
                sym("zext"),
                sym("i64"),
                vec![
                    sym("load-acq"),
                    sym("i32"),
                    vec![sym("i64->ptr"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 104]],
                    0
                ]
            ]
        ],
        vec![sym("cq"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 112]],
        vec![sym("cm"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 120]],
        vec![sym("whd"), sym("i64"), vec![sym("+"), sym("sb"), 24]],
        vec![sym("owner"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 64]],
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
        vec![sym("more_count"), sym("i64"), 0],
        vec![sym("wake"), sym("i64"), sym("wake0")]
    ], vec![
        sym("while"),
        vec![sym("!="), sym("h"), sym("end")],
        vec![
            sym("let*"),
            vec![
                vec![
                    sym("p"),
                    sym("ptr"),
                    vec![
                        sym("i64->ptr"),
                        vec![sym("+"), sym("cq"), vec![sym("shl"), vec![sym("and"), sym("h"), sym("cm")], 4]]
                    ]
                ],
                vec![sym("id"), sym("i64"), vec![sym("load"), sym("i64"), sym("p"), 0]],
                vec![
                    sym("rev"),
                    sym("i64"),
                    vec![sym("sext"), sym("i64"), vec![sym("load"), sym("i32"), sym("p"), 8]]
                ],
                vec![
                    sym("more"),
                    sym("i64"),
                    vec![sym("and"), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("p"), 12]], 2]
                ]
            ],
            vec![sym("set!"), sym("h"), vec![sym("and"), vec![sym("+"), sym("h"), 1], 4294967295]],
            vec![
                sym("if"),
                vec![sym("=="), sym("id"), 0],
                vec![
                    sym("progn"),
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 176, 2],
                    vec![
                        sym("if"),
                        vec![sym("<"), sym("rev"), 0],
                        vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 216, 1]
                    ],
                    vec![sym("continue")]
                ]
            ],
            vec![
                sym("if"),
                vec![sym("<"), sym("id"), 0],
                vec![
                    sym("progn"),
                    vec![
                        sym("store"),
                        sym("i64"),
                        vec![sym("i64->ptr"), sym("r")],
                        256,
                        vec![sym("-"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 256], 1]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("rev"), -114],
                        vec![sym("call"), "rt_acr_uring_cancel_token_locked", sym("r"), vec![sym("xor"), sym("id"), -1]],
                        vec![
                            sym("if"),
                            vec![sym("and"), vec![sym("<"), sym("rev"), 0], vec![sym("!="), sym("rev"), -2]],
                            vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 216, 1]
                        ]
                    ],
                    vec![sym("continue")]
                ]
            ],
            vec![
                sym("if"),
                vec![sym("!="), vec![sym("and"), sym("id"), 4611686018427387904], 0],
                vec![
                    sym("progn"),
                    vec![
                        sym("set!"),
                        sym("wake"),
                        vec![
                            sym("call"),
                            "rt_acr_upb_cqe_locked",
                            sym("sb"),
                            sym("r"),
                            sym("id"),
                            sym("rev"),
                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("p"), 12]],
                            sym("wake")
                        ]
                    ],
                    vec![sym("continue")]
                ]
            ],
            vec![
                sym("if"),
                vec![sym("=="), sym("more"), 0],
                vec![
                    sym("store"),
                    sym("i64"),
                    vec![sym("i64->ptr"), sym("r")],
                    264,
                    vec![sym("-"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 264], 1]
                ]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("fd"), sym("i64"), vec![sym("-"), vec![sym("and"), sym("id"), 131071], 1]],
                    vec![
                        sym("sp"),
                        sym("i64"),
                        vec![
                            sym("if"),
                            vec![sym("u<"), sym("fd"), 65536],
                            vec![sym("+"), sym("tbl"), vec![sym("shl"), sym("fd"), 6]],
                            0
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("=="), sym("sp"), 0],
                        vec![
                            sym("!="),
                            vec![sym("and"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("sp")], 16], 65535],
                            sym("owner")
                        ],
                        vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sp")], 24], sym("id")]
                    ],
                    vec![sym("continue")]
                ],
                vec![
                    sym("if"),
                    vec![sym("<"), sym("rev"), 0],
                    vec![
                        sym("progn"),
                        vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 216, 1],
                        vec![sym("break")]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("more"), 0],
                    vec![sym("set!"), sym("more_count"), vec![sym("+"), sym("more_count"), 1]]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("w"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sp")], 8]],
                        vec![sym("taken"), sym("i64"), 0]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("!="), sym("w"), 0],
                        vec![
                            sym("let"),
                            vec![
                                vec![sym("n"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 120]],
                                vec![sym("em"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 24]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 112], 2],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("or"),
                                        vec![sym("!="), vec![sym("and"), sym("em"), sym("rev")], 0],
                                        vec![sym("!="), vec![sym("and"), sym("rev"), 24], 0],
                                        vec![
                                            sym("and"),
                                            vec![sym("!="), vec![sym("and"), sym("em"), 1], 0],
                                            vec![sym("!="), vec![sym("and"), sym("rev"), 8192], 0]
                                        ]
                                    ],
                                    vec![
                                        sym("progn"),
                                        vec![sym("set!"), sym("taken"), vec![sym("or"), sym("taken"), sym("em")]],
                                        vec![sym("call-void"), "rt_acr_reactor_unlink_locked", sym("whd"), sym("w")],
                                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 48, sym("rev")],
                                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 0, sym("wake")],
                                        vec![sym("set!"), sym("wake"), sym("w")]
                                    ]
                                ]
                            ],
                            vec![sym("set!"), sym("w"), sym("n")]
                        ]
                    ],
                    vec![
                        sym("call-void"),
                        "rt_acr_reactor_cache_edge_locked",
                        sym("sp"),
                        vec![sym("and"), sym("rev"), -5],
                        sym("taken")
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("=="), sym("more"), 0],
                            vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sp")], 56], 0]
                        ],
                        vec![sym("call-void"), "rt_acr_uring_refresh_locked", sym("r"), sym("sp"), sym("fd"), sym("more")]
                    ]
                ]
            ]
        ]
    ], vec![
        sym("set!"),
        sym("wake"),
        vec![sym("call"), "rt_acr_upb_flush_dirty_locked", sym("sb"), sym("r"), sym("wake")]
    ], vec![
        sym("if"),
        vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4328], 0],
        vec![
            sym("set!"),
            sym("wake"),
            vec![sym("call"), "rt_acr_udp_flush", sym("sb"), sym("r"), sym("wake")]
        ]
    ], vec![
        sym("if"),
        vec![sym("!="), sym("more_count"), 0],
        vec![
            sym("progn"),
            vec![
                sym("store"),
                sym("i64"),
                vec![sym("i64->ptr"), sym("r")],
                200,
                vec![
                    sym("+"),
                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 200],
                    sym("more_count")
                ]
            ],
            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 272, 1]
        ]
    ], vec![
        sym("store-rel"),
        sym("i32"),
        vec![sym("i64->ptr"), sym("ch")],
        0,
        vec![sym("trunc"), sym("i32"), sym("h")]
    ], vec![sym("ret"), sym("wake")]]], vec![
        sym("routine"),
        "rt_acr_uring_retire",
        vec![vec![sym("sb"), sym("i64")]],
        sym("->"),
        None,
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("let"),
            vec![vec![sym("held"), sym("i64"), 0], vec![sym("wake"), sym("i64"), 0]],
            vec![sym("call-void"), "rt_acr_uring_kick", sym("sb")],
            vec![
                sym("while"),
                vec![sym("=="), sym("held"), 0],
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 48], 0],
                    vec![sym("ret")]
                ],
                vec![
                    sym("let-mv"),
                    vec![vec![sym("_old"), sym("i64")], vec![sym("ok"), sym("b1")]],
                    vec![sym("cas"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 88, 0, 1],
                    vec![sym("if"), sym("ok"), vec![sym("set!"), sym("held"), 1], vec![sym("spin-hint")]]
                ]
            ],
            vec![sym("call-void"), "rt_spin_lock", sym("sb")],
            vec![
                sym("let"),
                vec![vec![sym("r"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 48]]],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym("!="), sym("r"), 0],
                        vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 216], 0]
                    ],
                    vec![
                        sym("set!"),
                        sym("wake"),
                        vec![sym("call"), "rt_acr_uring_migrate_locked", sym("sb"), sym("r"), 0]
                    ]
                ]
            ],
            vec![sym("call-void"), "rt_spin_unlock", sym("sb")],
            vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 88, 0],
            vec![sym("call-void"), "rt_acr_upb_accept_release", sym("sb")],
            vec![sym("call-void"), "rt_acr_reactor_wake_list", sym("wake")]
        ]
    ], vec![
        sym("routine"),
        "rt_acr_uring_bridge_locked",
        vec![vec![sym("sb"), sym("i64")], vec![sym("r"), sym("i64")], vec![sym("wake0"), sym("i64")]],
        sym("->"),
        vec![sym("i64")],
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("let"),
            vec![vec![sym("bridge"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 176]]],
            vec![sym("if"), vec![sym("=="), sym("bridge"), 1], vec![sym("ret"), sym("wake0")]],
            vec![
                sym("let*"),
                vec![
                    vec![sym("epfd"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 8]],
                    vec![sym("buf"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 1024]]],
                    vec![sym("wake"), sym("i64"), sym("wake0")],
                    vec![
                        sym("n"),
                        sym("i64"),
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("bridge"), 0],
                            0,
                            vec![sym("call"), "rt_acr_sys_epoll_pwait", sym("epfd"), sym("buf"), 64, 0, 0, 8]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym(">"), sym("n"), 0],
                    vec![
                        sym("let-mv"),
                        vec![vec![sym("ready"), sym("i64")], vec![sym("info"), sym("i64")]],
                        vec![sym("call"), "rt_acr_reactor_dispatch_locked", sym("sb"), sym("buf"), sym("n"), sym("wake")],
                        vec![sym("set!"), sym("wake"), sym("ready")],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), sym("info"), 1], 0],
                            vec![sym("call-void"), "rt_acr_reactor_evfd_drain", sym("sb")]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("!="),
                        vec![sym("call"), "rt_acr_uring_put_locked", sym("r"), 6, sym("epfd"), vec![sym("shl"), 1, 32], 0],
                        0
                    ],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 176, 1]
                ],
                vec![sym("ret"), sym("wake")]
            ]
        ]
    ], vec![
        sym("routine"),
        "rt_acr_uring_cq_ready",
        vec![vec![sym("r"), sym("i64")]],
        sym("->"),
        vec![sym("i64")],
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("ret"),
            vec![
                sym("if"),
                vec![
                    sym("!="),
                    vec![
                        sym("load"),
                        sym("i32"),
                        vec![sym("i64->ptr"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 96]],
                        0
                    ],
                    vec![
                        sym("load-acq"),
                        sym("i32"),
                        vec![sym("i64->ptr"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 104]],
                        0
                    ]
                ],
                1,
                0
            ]
        ]
    ], vec![
        sym("routine"),
        "rt_acr_uring_needs_enter",
        vec![vec![sym("r"), sym("i64")]],
        sym("->"),
        vec![sym("i64")],
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("ret"),
            vec![
                sym("and"),
                vec![
                    sym("zext"),
                    sym("i64"),
                    vec![
                        sym("load-acq"),
                        sym("i32"),
                        vec![sym("i64->ptr"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 168]],
                        0
                    ]
                ],
                6
            ]
        ]
    ]]
}

/// Emit the GETEVENTS wait, the bounded spin and peer ring polling.
// local
fn xa_acr_reactor_uring_wait_routines() -> Val {
    vec![vec![
        sym("routine"),
        "rt_acr_uring_wait",
        vec![vec![sym("r"), sym("i64")], vec![sym("ns"), sym("i64")]],
        sym("->"),
        None,
        vec![sym("attrs"), sym("noguard")],
        vec![sym("tailcall"), "rt_acr_uring_submit_wait", sym("r"), 0, sym("ns")]
    ], vec![
        sym("routine"),
        "rt_acr_uring_submit_wait",
        vec![vec![sym("r"), sym("i64")], vec![sym("n"), sym("i64")], vec![sym("ns"), sym("i64")]],
        sym("->"),
        None,
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("let"),
            vec![vec![sym("rc"), sym("i64"), 0]],
            vec![
                sym("if"),
                vec![sym(">"), sym("ns"), 0],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("ts"), sym("ptr"), vec![sym("alloca"), 16]],
                        vec![sym("arg"), sym("ptr"), vec![sym("alloca"), 24]]
                    ],
                    vec![sym("store"), sym("i64"), sym("ts"), 0, vec![sym("sdiv"), sym("ns"), 1000000000]],
                    vec![sym("store"), sym("i64"), sym("ts"), 8, vec![sym("urem"), sym("ns"), 1000000000]],
                    vec![sym("store"), sym("i64"), sym("arg"), 0, 0],
                    vec![sym("store"), sym("i64"), sym("arg"), 8, 0],
                    vec![sym("store"), sym("i64"), sym("arg"), 16, vec![sym("ptr->i64"), sym("ts")]],
                    vec![
                        sym("set!"),
                        sym("rc"),
                        vec![
                            sym("call"),
                            "rt_acr_uring_enter",
                            sym("r"),
                            sym("n"),
                            1,
                            9,
                            vec![sym("ptr->i64"), sym("arg")],
                            24
                        ]
                    ]
                ],
                vec![
                    sym("set!"),
                    sym("rc"),
                    vec![
                        sym("call"),
                        "rt_acr_uring_enter",
                        sym("r"),
                        sym("n"),
                        vec![sym("if"), vec![sym("=="), sym("ns"), 0], 0, 1],
                        1,
                        0,
                        0
                    ]
                ]
            ],
            vec![
                sym("if"),
                vec![
                    sym("and"),
                    vec![sym("<"), sym("rc"), 0],
                    vec![sym("!="), sym("rc"), -4],
                    vec![sym("!="), sym("rc"), -62],
                    vec![sym("!="), sym("rc"), -11],
                    vec![sym("!="), sym("rc"), -16]
                ],
                vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 216, 1]
            ]
        ]
    ], vec![
        sym("routine"),
        "rt_acr_uring_handoff_locked",
        vec![vec![sym("sb"), sym("i64")]],
        sym("->"),
        vec![sym("i64")],
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("if"),
            vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 64], 0],
            vec![sym("ret"), 0]
        ],
        vec![
            sym("let"),
            vec![vec![sym("r"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 48]]],
            vec![
                sym("ret"),
                vec![
                    sym("if"),
                    vec![sym("=="), sym("r"), 0],
                    0,
                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4112]
                ]
            ]
        ]
    ], vec![
        sym("routine"),
        "rt_acr_uring_batch_wait_locked",
        vec![
            vec![sym("sb"), sym("i64")],
            vec![sym("r"), sym("i64")],
            vec![sym("n"), sym("i64")],
            vec![sym("ns"), sym("i64")]
        ],
        sym("->"),
        None,
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("store"),
            sym("i64"),
            vec![sym("i64->ptr"), sym("r")],
            4160,
            vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4160], 1]
        ],
        vec![
            sym("store"),
            sym("i64"),
            vec![sym("i64->ptr"), sym("r")],
            4168,
            vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4168], sym("n")]
        ],
        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4112, 1],
        vec![sym("call-void"), "rt_spin_unlock", sym("sb")],
        vec![
            sym("call-void"),
            "rt_acr_uring_submit_wait",
            sym("r"),
            sym("n"),
            vec![
                sym("if"),
                vec![sym("or"), vec![sym("<"), sym("ns"), 0], vec![sym(">"), sym("ns"), 1000000]],
                1000000,
                sym("ns")
            ]
        ],
        vec![
            sym("let"),
            vec![vec![sym("left"), sym("i64"), vec![sym("call"), "rt_acr_uring_pending", sym("r")]]],
            vec![
                sym("if"),
                vec![
                    sym("and"),
                    vec![sym("!="), sym("left"), 0],
                    vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 216], 0]
                ],
                vec![sym("call-void"), "rt_acr_uring_submit_wait", sym("r"), sym("left"), 0]
            ]
        ],
        vec![sym("call-void"), "rt_spin_lock", sym("sb")],
        vec![
            sym("if"),
            vec![sym("!="), vec![sym("call"), "rt_acr_uring_pending", sym("r")], 0],
            vec![
                sym("progn"),
                vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 216, 1],
                vec![sym("call-void"), "rt_acr_p3_discard_sq", sym("r")],
                vec![
                    sym("store-rel"),
                    sym("i32"),
                    vec![sym("i64->ptr"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 64]],
                    0,
                    vec![
                        sym("load-acq"),
                        sym("i32"),
                        vec![sym("i64->ptr"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 56]],
                        0
                    ]
                ]
            ]
        ],
        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4112, 0]
    ], vec![
        sym("routine"),
        "rt_acr_uring_spin",
        vec![vec![sym("r"), sym("i64")], vec![sym("ns"), sym("i64")]],
        sym("->"),
        None,
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("if"),
            vec![
                sym("or"),
                vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 272], 0],
                vec![sym("and"), vec![sym(">="), sym("ns"), 0], vec![sym("<"), sym("ns"), 50000]]
            ],
            vec![sym("ret")]
        ],
        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 272, 0],
        vec![
            sym("let"),
            vec![
                vec![
                    sym("ch"),
                    sym("ptr"),
                    vec![sym("i64->ptr"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 96]]
                ],
                vec![
                    sym("ct"),
                    sym("ptr"),
                    vec![sym("i64->ptr"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 104]]
                ],
                vec![
                    sym("sqf"),
                    sym("ptr"),
                    vec![sym("i64->ptr"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 168]]
                ],
                vec![sym("i"), sym("i64"), 0]
            ],
            vec![
                sym("while"),
                vec![
                    sym("and"),
                    vec![sym("<"), sym("i"), 8],
                    vec![
                        sym("=="),
                        vec![sym("load"), sym("i32"), sym("ch"), 0],
                        vec![sym("load-acq"), sym("i32"), sym("ct"), 0]
                    ],
                    vec![
                        sym("=="),
                        vec![sym("and"), vec![sym("zext"), sym("i64"), vec![sym("load-acq"), sym("i32"), sym("sqf"), 0]], 6],
                        0
                    ]
                ],
                vec![sym("spin-hint")],
                vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
            ]
        ]
    ], vec![sym("routine"), "rt_acr_uring_peer_locked", vec![vec![sym("sb"), sym("i64")], vec![sym("r"), sym("i64")]], sym("->"), vec![sym("i64")], vec![sym("attrs"), sym("noguard")], vec![sym("let"), vec![
        vec![sym("wake"), sym("i64"), 0],
        vec![
            sym("raw"),
            sym("i64"),
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 176], 1],
                0,
                1
            ]
        ]
    ], vec![
        sym("let*"),
        vec![
            vec![sym("whd"), sym("i64"), vec![sym("+"), sym("sb"), 24]],
            vec![sym("cursor"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 280]],
            vec![
                sym("w"),
                sym("i64"),
                vec![
                    sym("if"),
                    vec![sym("=="), sym("cursor"), 0],
                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("whd")], 0],
                    sym("cursor")
                ]
            ],
            vec![sym("pfds"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 512]]],
            vec![sym("waiters"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 512]]],
            vec![sym("ts"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 16]]],
            vec![sym("n"), sym("i64"), 0],
            vec![sym("visited"), sym("i64"), 0]
        ],
        vec![
            sym("while"),
            vec![sym("and"), vec![sym("!="), sym("w"), 0], vec![sym("<"), sym("visited"), 64]],
            vec![
                sym("let"),
                vec![vec![sym("kind"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 112]]],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("=="), sym("kind"), 2],
                        vec![sym("=="), sym("kind"), 6],
                        vec![
                            sym("and"),
                            vec![sym("=="), sym("kind"), 8],
                            vec![
                                sym("!="),
                                vec![
                                    sym("call"),
                                    "rt_acr_udp_peer_p",
                                    sym("r"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 16]
                                ],
                                0
                            ]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("off"), sym("i64"), vec![sym("shl"), sym("n"), 3]],
                            vec![
                                sym("em"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("kind"), 2],
                                    vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 24], 65535],
                                    1
                                ]
                            ]
                        ],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("waiters")], sym("off"), sym("w")],
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![sym("i64->ptr"), sym("pfds")],
                            sym("off"),
                            vec![
                                sym("or"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 16],
                                vec![
                                    sym("shl"),
                                    vec![
                                        sym("or"),
                                        sym("em"),
                                        vec![
                                            sym("if"),
                                            vec![
                                                sym("and"),
                                                vec![sym("=="), sym("kind"), 2],
                                                vec![sym("!="), vec![sym("and"), sym("em"), 1], 0]
                                            ],
                                            8192,
                                            0
                                        ]
                                    ],
                                    32
                                ]
                            ]
                        ],
                        vec![sym("set!"), sym("n"), vec![sym("+"), sym("n"), 1]]
                    ],
                    vec![sym("set!"), sym("raw"), 1]
                ]
            ],
            vec![sym("set!"), sym("w"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 0]],
            vec![sym("set!"), sym("visited"), vec![sym("+"), sym("visited"), 1]]
        ],
        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 280, sym("w")],
        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("ts")], 0, 0],
        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("ts")], 8, 0],
        vec![
            sym("if"),
            vec![
                sym("and"),
                vec![sym("!="), sym("n"), 0],
                vec![sym(">"), vec![sym("sys"), sym("ppoll"), sym("pfds"), sym("n"), sym("ts"), 0, 8], 0]
            ],
            vec![
                sym("let"),
                vec![vec![sym("i"), sym("i64"), 0]],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("i"), sym("n")],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("rev"),
                                sym("i64"),
                                vec![
                                    sym("zext"),
                                    sym("i64"),
                                    vec![
                                        sym("load"),
                                        sym("i16"),
                                        vec![sym("i64->ptr"), sym("pfds")],
                                        vec![sym("+"), vec![sym("shl"), sym("i"), 3], 6]
                                    ]
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("rev"), 0],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("ready"),
                                        sym("i64"),
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("waiters")], vec![sym("shl"), sym("i"), 3]]
                                    ]
                                ],
                                vec![sym("call-void"), "rt_acr_reactor_unlink_locked", sym("whd"), sym("ready")],
                                vec![sym("call-void"), "rt_acr_uring_writer_left_locked", sym("sb"), sym("ready")],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ready")], 112], 8],
                                    vec![
                                        sym("call-void"),
                                        "rt_acr_udp_peer_fallback",
                                        sym("sb"),
                                        sym("r"),
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ready")], 16],
                                        vec![sym("-"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ready")], 64], 1]
                                    ]
                                ],
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), sym("ready")],
                                    48,
                                    vec![
                                        sym("if"),
                                        vec![
                                            sym("or"),
                                            vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ready")], 112], 6],
                                            vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ready")], 112], 8]
                                        ],
                                        vec![sym("if"), vec![sym("!="), vec![sym("and"), sym("rev"), 1], 0], -1000, -9],
                                        vec![sym("if"), vec![sym("!="), vec![sym("and"), sym("rev"), 32], 0], -9, sym("rev")]
                                    ]
                                ],
                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("ready")], 0, sym("wake")],
                                vec![sym("set!"), sym("wake"), sym("ready")]
                            ]
                        ]
                    ],
                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                ]
            ]
        ]
    ], vec![
        sym("if"),
        vec![sym("!="), sym("raw"), 0],
        vec![
            sym("let*"),
            vec![
                vec![sym("buf"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 1024]]],
                vec![
                    sym("n"),
                    sym("i64"),
                    vec![
                        sym("call"),
                        "rt_acr_sys_epoll_pwait",
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 8],
                        sym("buf"),
                        64,
                        0,
                        0,
                        8
                    ]
                ]
            ],
            vec![
                sym("if"),
                vec![sym(">"), sym("n"), 0],
                vec![
                    sym("let-mv"),
                    vec![vec![sym("ready"), sym("i64")], vec![sym("_info"), sym("i64")]],
                    vec![sym("call"), "rt_acr_reactor_dispatch_locked", sym("sb"), sym("buf"), sym("n"), sym("wake")],
                    vec![sym("set!"), sym("wake"), sym("ready")]
                ]
            ]
        ]
    ], vec![sym("ret"), sym("wake")]]]]
}

/// Emit hit-adaptive zero-syscall micro-recheck for active green actors parking on an inline io_uring shard.
// local
fn xa_acr_reactor_uring_repoll_routines() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_acr_uring_repoll",
            vec![vec![sym("w"), sym("i64")], vec![sym("r"), sym("i64")], vec![sym("self_act"), sym("i64")]],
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
                        vec![sym("set!"), sym("bud"), 2]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("ch"),
                            sym("ptr"),
                            vec![sym("i64->ptr"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 96]]
                        ],
                        vec![
                            sym("ct"),
                            sym("ptr"),
                            vec![sym("i64->ptr"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 104]]
                        ],
                        vec![
                            sym("sqf"),
                            sym("ptr"),
                            vec![sym("i64->ptr"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 168]]
                        ],
                        vec![sym("round"), sym("i64"), 0]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("round"), sym("bud")],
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
                                        vec![
                                            sym(">"),
                                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("stc"), 128064]], 0],
                                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("stc"), 128072]], 0]
                                        ],
                                        vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("self_act")], 216], 0],
                                        vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("self_act")], 192], 2]
                                    ],
                                    vec![sym("ret"), 0]
                                ],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("cqr"),
                                            sym("i64"),
                                            vec![
                                                sym("if"),
                                                vec![
                                                    sym("!="),
                                                    vec![sym("load"), sym("i32"), sym("ch"), 0],
                                                    vec![sym("load-acq"), sym("i32"), sym("ct"), 0]
                                                ],
                                                1,
                                                0
                                            ]
                                        ],
                                        vec![
                                            sym("ne"),
                                            sym("i64"),
                                            vec![sym("and"), vec![sym("zext"), sym("i64"), vec![sym("load-acq"), sym("i32"), sym("sqf"), 0]], 6]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("or"), vec![sym("!="), sym("cqr"), 0], vec![sym("!="), sym("ne"), 0]],
                                        vec![
                                            sym("progn"),
                                            vec![
                                                sym("store"),
                                                sym("i64"),
                                                vec![sym("i64->ptr"), vec![sym("+"), sym("stc"), 128088]],
                                                0,
                                                vec![sym("if"), vec![sym("<"), sym("bud"), 3], vec![sym("+"), sym("bud"), 1], 3]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![sym("=="), sym("cqr"), 0],
                                                vec![sym("call-void"), "rt_acr_uring_wait", sym("r"), 0]
                                            ],
                                            vec![sym("ret"), 1]
                                        ]
                                    ]
                                ],
                                vec![sym("spin-hint")],
                                vec![sym("spin-hint")],
                                vec![sym("spin-hint")],
                                vec![sym("spin-hint")],
                                vec![sym("set!"), sym("s"), vec![sym("+"), sym("s"), 1]]
                            ]
                        ],
                        vec![sym("set!"), sym("round"), vec![sym("+"), sym("round"), 1]]
                    ]
                ],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("stc"), 128088]], 0, 0],
                vec![sym("ret"), 0]
            ]
        ]
    ]
}

/// Emit the worker inline poll, cancel slots, SQE fill and waiter token lookup.
// local
fn xa_acr_reactor_uring_inline_routines() -> Val {
    vec![vec![sym("routine"), "rt_acr_uring_inline_poll", vec![
        vec![sym("sb"), sym("i64")],
        vec![sym("r"), sym("i64")],
        vec![sym("ns"), sym("i64")],
        vec![sym("own"), sym("i64")]
    ], sym("->"), vec![sym("i64")], vec![sym("attrs"), sym("noguard")], vec![
        sym("let"),
        vec![
            vec![sym("wake"), sym("i64"), 0],
            vec![sym("may_wait"), sym("i64"), sym("ns")],
            vec![sym("pass"), sym("i64"), 0]
        ],
        vec![
            sym("if"),
            vec![
                sym("and"),
                vec![sym("!="), sym("own"), 0],
                vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 176], 1],
                vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 392], 0],
                vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 312], 0],
                vec![
                    sym("or"),
                    vec![sym("=="), sym("ns"), 0],
                    vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4200], 0]
                ],
                vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 216], 0],
                vec![
                    sym("=="),
                    vec![
                        sym("load-acq"),
                        sym("i32"),
                        vec![sym("i64->ptr"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 136]],
                        0
                    ],
                    vec![sym("trunc"), sym("i32"), 0]
                ],
                vec![sym("=="), vec![sym("call"), "rt_acr_uring_cq_ready", sym("r")], 0]
            ],
            vec![
                sym("progn"),
                vec![
                    sym("if"),
                    vec![sym("!="), sym("ns"), 0],
                    vec![sym("call-void"), "rt_acr_uring_spin", sym("r"), sym("ns")]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym("=="), vec![sym("call"), "rt_acr_uring_cq_ready", sym("r")], 0],
                        vec![sym("!="), vec![sym("call"), "rt_acr_uring_needs_enter", sym("r")], 0]
                    ],
                    vec![sym("call-void"), "rt_acr_uring_wait", sym("r"), 0]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("call"), "rt_acr_uring_cq_ready", sym("r")], 0],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("ns"), 0],
                        vec![sym("call-void"), "rt_acr_uring_wait", sym("r"), sym("ns")],
                        vec![sym("ret"), 0]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym("=="), vec![sym("call"), "rt_acr_uring_cq_ready", sym("r")], 0],
                        vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 216], 0],
                        vec![
                            sym("=="),
                            vec![
                                sym("load-acq"),
                                sym("i32"),
                                vec![sym("i64->ptr"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 136]],
                                0
                            ],
                            vec![sym("trunc"), sym("i32"), 0]
                        ]
                    ],
                    vec![sym("ret"), 0]
                ],
                vec![sym("set!"), sym("may_wait"), 0]
            ]
        ],
        vec![
            sym("while"),
            vec![sym("<"), sym("pass"), 2],
            vec![sym("call-void"), "rt_spin_lock", sym("sb")],
            vec![
                sym("if"),
                vec![sym("!="), vec![sym("call"), "rt_acr_uring_cq_ready", sym("r")], 0],
                vec![
                    sym("set!"),
                    sym("wake"),
                    vec![sym("call"), "rt_acr_uring_harvest_locked", sym("sb"), sym("r"), sym("wake")]
                ]
            ],
            vec![
                sym("if"),
                vec![
                    sym("and"),
                    vec![sym("!="), sym("own"), 0],
                    vec![sym("!="), sym("may_wait"), 0],
                    vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 216], 0]
                ],
                vec![sym("call-void"), "rt_acr_upb_accept_idle_locked", sym("sb"), sym("r")]
            ],
            vec![
                sym("if"),
                vec![
                    sym("and"),
                    vec![sym("!="), sym("own"), 0],
                    vec![sym("!="), sym("pass"), 0],
                    vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 4184], 0],
                    vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 392], 0]
                ],
                vec![sym("call"), "rt_acr_uring_submit_locked", sym("sb"), sym("r")]
            ],
            vec![
                sym("if"),
                vec![
                    sym("and"),
                    vec![sym("!="), sym("own"), 0],
                    vec![sym("=="), sym("pass"), 0],
                    vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 216], 0],
                    vec![sym(">="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 160], 0],
                    vec![sym("!="), vec![sym("call"), "rt_acr_uring_enable_locked", sym("r")], 0]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("bridge"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 176]],
                        vec![sym("queued"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 392]]
                    ],
                    vec![sym("if"), vec![sym("=="), sym("bridge"), 2], vec![sym("set!"), sym("may_wait"), 0]],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("bridge"), 1],
                        vec![
                            sym("set!"),
                            sym("wake"),
                            vec![sym("call"), "rt_acr_uring_bridge_locked", sym("sb"), sym("r"), sym("wake")]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("!="), sym("queued"), 0],
                            vec![sym("!="), sym("bridge"), 1],
                            vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 312], 0]
                        ],
                        vec![sym("call"), "rt_acr_uring_poll_submit_locked", sym("sb"), sym("r")]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("n"), sym("i64"), vec![sym("call"), "rt_acr_uring_pending", sym("r")]]],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("!="), sym("n"), 0],
                                vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 216], 0]
                            ],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("call-void"),
                                    "rt_acr_uring_batch_wait_locked",
                                    sym("sb"),
                                    sym("r"),
                                    sym("n"),
                                    vec![sym("if"), vec![sym("=="), sym("wake"), 0], sym("may_wait"), 0]
                                ],
                                vec![sym("set!"), sym("may_wait"), 0],
                                vec![sym("set!"), sym("pass"), 1]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("and"),
                            vec![sym("!="), vec![sym("call"), "rt_acr_uring_cq_ready", sym("r")], 0],
                            vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 216], 0]
                        ],
                        vec![
                            sym("progn"),
                            vec![
                                sym("set!"),
                                sym("wake"),
                                vec![sym("call"), "rt_acr_uring_harvest_locked", sym("sb"), sym("r"), sym("wake")]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 176], 2],
                                vec![sym("set!"), sym("may_wait"), 0]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 392], 0],
                                vec![sym("call"), "rt_acr_uring_submit_locked", sym("sb"), sym("r")]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 392], 0],
                                vec![sym("set!"), sym("may_wait"), 0]
                            ]
                        ]
                    ]
                ]
            ],
            vec![
                sym("if"),
                vec![
                    sym("or"),
                    vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 216], 0],
                    vec![sym("<"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 160], 0],
                    vec![
                        sym("!="),
                        vec![
                            sym("load-acq"),
                            sym("i32"),
                            vec![sym("i64->ptr"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 136]],
                            0
                        ],
                        vec![sym("trunc"), sym("i32"), 0]
                    ]
                ],
                vec![
                    sym("progn"),
                    vec![
                        sym("set!"),
                        sym("wake"),
                        vec![sym("call"), "rt_acr_uring_migrate_locked", sym("sb"), sym("r"), sym("wake")]
                    ],
                    vec![sym("call-void"), "rt_spin_unlock", sym("sb")],
                    vec![sym("ret"), sym("wake")]
                ]
            ],
            vec![
                sym("if"),
                vec![
                    sym("and"),
                    vec![sym("=="), sym("own"), 0],
                    vec![sym("=="), sym("wake"), 0],
                    vec![sym(">"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 32], 0]
                ],
                vec![sym("set!"), sym("wake"), vec![sym("call"), "rt_acr_uring_peer_locked", sym("sb"), sym("r")]]
            ],
            vec![sym("call-void"), "rt_spin_unlock", sym("sb")],
            vec![
                sym("if"),
                vec![
                    sym("or"),
                    vec![sym("=="), sym("own"), 0],
                    vec![sym("!="), sym("pass"), 0],
                    vec![
                        sym("and"),
                        vec![sym("!="), sym("wake"), 0],
                        vec![sym("=="), vec![sym("call"), "rt_acr_uring_needs_enter", sym("r")], 0]
                    ]
                ],
                vec![sym("ret"), sym("wake")]
            ],
            vec![sym("if"), vec![sym("!="), sym("wake"), 0], vec![sym("set!"), sym("may_wait"), 0]],
            vec![
                sym("if"),
                vec![
                    sym("and"),
                    vec![sym("=="), vec![sym("call"), "rt_acr_uring_cq_ready", sym("r")], 0],
                    vec![sym("!="), vec![sym("call"), "rt_acr_uring_needs_enter", sym("r")], 0]
                ],
                vec![sym("call-void"), "rt_acr_uring_wait", sym("r"), 0]
            ],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("call"), "rt_acr_uring_cq_ready", sym("r")], 0],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("may_wait"), 0],
                    vec![sym("call-void"), "rt_acr_uring_wait", sym("r"), sym("may_wait")],
                    vec![sym("ret"), sym("wake")]
                ]
            ],
            vec![sym("set!"), sym("pass"), 1]
        ],
        vec![sym("ret"), sym("wake")]
    ]]]
}

/// Emit cancel slot lookup, SQE encoding and waiter token allocation.
// local
fn xa_acr_reactor_uring_token_routines() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_acr_uring_cancel_slot",
            vec![vec![sym("r"), sym("i64")], vec![sym("id"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("slot"), sym("i64"), vec![sym("+"), sym("r"), 144]]],
                vec![
                    sym("while"),
                    vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("slot")], 0], 0],
                    vec![
                        sym("let"),
                        vec![vec![sym("w"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("slot")], 0]]],
                        vec![
                            sym("if"),
                            vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 104], sym("id")],
                            vec![sym("ret"), sym("slot")]
                        ],
                        vec![sym("set!"), sym("slot"), sym("w")]
                    ]
                ],
                vec![sym("ret"), 0]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_uring_cancel_done",
            vec![vec![sym("slot"), sym("i64")], vec![sym("clear"), sym("i64")], vec![sym("wake"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("w"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("slot")], 0]],
                    vec![
                        sym("state"),
                        sym("i64"),
                        vec![
                            sym("and"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 72],
                            vec![sym("xor"), sym("clear"), -1]
                        ]
                    ]
                ],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 72, sym("state")],
                vec![sym("if"), vec![sym("!="), sym("state"), 0], vec![sym("ret"), sym("wake")]],
                vec![
                    sym("store"),
                    sym("i64"),
                    vec![sym("i64->ptr"), sym("slot")],
                    0,
                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 0]
                ],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 0, sym("wake")],
                vec![sym("ret"), sym("w")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_uring_sqe",
            vec![
                vec![sym("r"), sym("i64")],
                vec![sym("tail"), sym("i64")],
                vec![sym("op"), sym("i64")],
                vec![sym("fd"), sym("i64")],
                vec![sym("arg"), sym("i64")],
                vec![sym("id"), sym("i64")]
            ],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("slot"),
                        sym("i64"),
                        vec![sym("and"), sym("tail"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 80]]
                    ],
                    vec![
                        sym("p"),
                        sym("ptr"),
                        vec![
                            sym("i64->ptr"),
                            vec![
                                sym("+"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 24],
                                vec![sym("shl"), sym("slot"), 6]
                            ]
                        ]
                    ],
                    vec![
                        sym("arr"),
                        sym("ptr"),
                        vec![
                            sym("i64->ptr"),
                            vec![
                                sym("+"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 72],
                                vec![sym("shl"), sym("slot"), 2]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("store"),
                    sym("i64"),
                    sym("p"),
                    0,
                    vec![
                        sym("or"),
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("op"), 13],
                            vec![sym("or"), sym("op"), vec![sym("shl"), sym("arg"), 16]],
                            sym("op")
                        ],
                        vec![sym("shl"), sym("fd"), 32]
                    ]
                ],
                vec![sym("store"), sym("i64"), sym("p"), 8, 0],
                vec![
                    sym("store"),
                    sym("i64"),
                    sym("p"),
                    16,
                    vec![
                        sym("if"),
                        vec![sym("or"), vec![sym("=="), sym("op"), 7], vec![sym("=="), sym("op"), 14]],
                        sym("arg"),
                        0
                    ]
                ],
                vec![
                    sym("store"),
                    sym("i64"),
                    sym("p"),
                    24,
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("op"), 13],
                        vec![sym("shl"), 526336, 32],
                        vec![sym("if"), vec![sym("=="), sym("op"), 6], sym("arg"), 0]
                    ]
                ],
                vec![sym("store"), sym("i64"), sym("p"), 32, sym("id")],
                vec![sym("store"), sym("i64"), sym("p"), 40, 0],
                vec![sym("store"), sym("i64"), sym("p"), 48, 0],
                vec![sym("store"), sym("i64"), sym("p"), 56, 0],
                vec![sym("store"), sym("i32"), sym("arr"), 0, vec![sym("trunc"), sym("i32"), sym("slot")]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_uring_find_locked",
            vec![vec![sym("whd"), sym("i64")], vec![sym("id"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("fd"), sym("i64"), vec![sym("-"), vec![sym("and"), sym("id"), 4294967295], 1]]],
                vec![
                    sym("if"),
                    vec![
                        sym("!="),
                        vec![sym("call"), "rt_acr_reactor_shard_ptr", sym("fd")],
                        vec![sym("-"), sym("whd"), 24]
                    ],
                    vec![sym("ret"), 0]
                ],
                vec![
                    sym("let-mv"),
                    vec![vec![sym("c0"), sym("i64")], vec![sym("noff"), sym("i64")]],
                    vec![sym("call"), "rt_acr_reactor_fd_iter", sym("whd"), sym("fd")],
                    vec![
                        sym("let"),
                        vec![vec![sym("w"), sym("i64"), sym("c0")]],
                        vec![
                            sym("while"),
                            vec![sym("!="), sym("w"), 0],
                            vec![
                                sym("if"),
                                vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 104], sym("id")],
                                vec![sym("ret"), sym("w")]
                            ],
                            vec![
                                sym("set!"),
                                sym("w"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("w"), sym("noff")]], 0]
                            ]
                        ]
                    ]
                ],
                vec![sym("ret"), 0]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_uring_token_locked",
            vec![vec![sym("sb"), sym("i64")], vec![sym("r"), sym("i64")], vec![sym("fd"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("gen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 128]]],
                vec![
                    sym("while"),
                    vec![sym("=="), 1, 1],
                    vec![sym("set!"), sym("gen"), vec![sym("+"), sym("gen"), 1]],
                    vec![
                        sym("if"),
                        vec![sym(">"), sym("gen"), 2147483646],
                        vec![
                            sym("progn"),
                            vec![sym("set!"), sym("gen"), 1],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 152, 1]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("token"),
                                sym("i64"),
                                vec![sym("or"), vec![sym("shl"), sym("gen"), 32], vec![sym("+"), sym("fd"), 1]]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 152], 0],
                                vec![
                                    sym("and"),
                                    vec![
                                        sym("=="),
                                        vec![sym("call"), "rt_acr_uring_find_locked", vec![sym("+"), sym("sb"), 24], sym("token")],
                                        0
                                    ],
                                    vec![
                                        sym("=="),
                                        vec![sym("call"), "rt_acr_uring_cancel_slot", sym("r"), vec![sym("xor"), sym("token"), -1]],
                                        0
                                    ]
                                ]
                            ],
                            vec![
                                sym("progn"),
                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 128, sym("gen")],
                                vec![sym("ret"), sym("token")]
                            ]
                        ]
                    ]
                ],
                vec![sym("ret"), 0]
            ]
        ]
    ]
}

/// Emit deferred relative-timeout arming and shard deadline expiry under the shard lock.
// local
fn xa_acr_reactor_expire_routines() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_acr_reactor_arm_rel_locked",
            vec![vec![sym("sb"), sym("i64")], vec![sym("now"), sym("i64")], vec![sym("wake0"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("store-rel"),
                sym("i64"),
                vec![sym("i64->ptr"), sym("sb")],
                80,
                vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 80], -3]
            ],
            vec![
                sym("let"),
                vec![
                    vec![sym("whd"), sym("i64"), vec![sym("+"), sym("sb"), 24]],
                    vec![
                        sym("cur"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("sb"), 24]], 0]
                    ],
                    vec![sym("wake"), sym("i64"), sym("wake0")]
                ],
                vec![
                    sym("while"),
                    vec![sym("!="), sym("cur"), 0],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("nxt"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 0]],
                            vec![sym("tns"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 144]]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("!="), sym("tns"), 0],
                                vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 88], 0]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("<"), sym("now"), 4611686018427387904],
                                vec![
                                    sym("progn"),
                                    vec![
                                        sym("store"),
                                        sym("i64"),
                                        vec![sym("i64->ptr"), sym("cur")],
                                        32,
                                        vec![sym("+"), sym("now"), sym("tns")]
                                    ],
                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 144, 0],
                                    vec![
                                        sym("if"),
                                        vec![sym("<"), vec![sym("call"), "rt_acr_reactor_heap_push", sym("sb"), sym("cur")], 0],
                                        vec![
                                            sym("progn"),
                                            vec![sym("call-void"), "rt_acr_reactor_unlink_locked", sym("whd"), sym("cur")],
                                            vec![
                                                sym("if"),
                                                vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 112], 2],
                                                vec![sym("call-void"), "rt_acr_uring_writer_left_locked", sym("sb"), sym("cur")]
                                            ],
                                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 48, 0],
                                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 0, sym("wake")],
                                            vec![sym("set!"), sym("wake"), sym("cur")]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("progn"),
                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 144, 0],
                                    vec![sym("call-void"), "rt_acr_reactor_unlink_locked", sym("whd"), sym("cur")],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 112], 2],
                                        vec![sym("call-void"), "rt_acr_uring_writer_left_locked", sym("sb"), sym("cur")]
                                    ],
                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 48, 0],
                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 0, sym("wake")],
                                    vec![sym("set!"), sym("wake"), sym("cur")]
                                ]
                            ]
                        ],
                        vec![sym("set!"), sym("cur"), sym("nxt")]
                    ]
                ],
                vec![sym("ret"), sym("wake")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_reactor_expire_locked",
            vec![vec![sym("sb"), sym("i64")], vec![sym("now"), sym("i64")], vec![sym("wake0"), sym("i64")]],
            sym("->"),
            vec![sym("i64"), sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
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
                    ],
                    vec![sym("whd"), sym("i64"), vec![sym("+"), sym("sb"), 24]],
                    vec![
                        sym("wake"),
                        sym("i64"),
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 64], 0],
                                vec![
                                    sym("!="),
                                    vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 80], 2],
                                    0
                                ]
                            ],
                            vec![sym("call"), "rt_acr_reactor_arm_rel_locked", sym("sb"), sym("now"), sym("wake0")],
                            sym("wake0")
                        ]
                    ],
                    vec![sym("hp"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 96]],
                    vec![sym("cnt"), sym("i64"), 0]
                ],
                vec![
                    sym("while"),
                    vec![sym(">"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 104], 0],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym(">="), sym("cnt"), 256],
                            vec![sym(">"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("hp")], 0], sym("now")]
                        ],
                        vec![sym("break")]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("w"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("hp")], 8]]],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 144], 0],
                                vec![sym("<"), sym("now"), 4611686018427387904]
                            ],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("adl"),
                                        sym("i64"),
                                        vec![sym("+"), sym("now"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 144]]
                                    ]
                                ],
                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 32, sym("adl")],
                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 144, 0],
                                vec![
                                    sym("call-void"),
                                    "rt_acr_reactor_heap_down",
                                    sym("hp"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 104],
                                    0,
                                    sym("adl"),
                                    sym("w")
                                ],
                                vec![sym("set!"), sym("cnt"), vec![sym("+"), sym("cnt"), 1]],
                                vec![sym("continue")]
                            ]
                        ],
                        vec![sym("call-void"), "rt_acr_reactor_unlink_locked", sym("whd"), sym("w")],
                        vec![
                            sym("if"),
                            vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 112], 2],
                            vec![sym("call-void"), "rt_acr_uring_writer_left_locked", sym("sb"), sym("w")]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 112], 8],
                            vec![
                                sym("call-void"),
                                "rt_acr_udp_wait_cancelled",
                                sym("sb"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 16]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("!="),
                                vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 112], 1],
                                0
                            ],
                            vec![sym("call-void"), "rt_acr_uring_cancel_locked", sym("sb"), sym("w"), 0],
                            vec![
                                sym("let"),
                                vec![vec![sym("fd"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 16]]],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("and"),
                                        vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 112], 0],
                                        vec![sym("=="), vec![sym("call"), "rt_acr_reactor_fd_et_locked", sym("fd")], 0]
                                    ],
                                    vec![
                                        sym("call-void"),
                                        "rt_acr_reactor_rearm_or_del_locked",
                                        sym("whd"),
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 8],
                                        sym("fd")
                                    ]
                                ],
                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 48, 0],
                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 0, sym("wake")],
                                vec![sym("set!"), sym("wake"), sym("w")]
                            ]
                        ]
                    ],
                    vec![sym("set!"), sym("cnt"), vec![sym("+"), sym("cnt"), 1]]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("next"),
                            sym("i64"),
                            vec![
                                sym("if"),
                                vec![sym(">"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 104], 0],
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("hp")], 0],
                                0
                            ]
                        ]
                    ],
                    vec![
                        sym("store-rel"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("+"), sym("sb"), sym("hint")]],
                        0,
                        sym("next")
                    ],
                    vec![sym("ret"), sym("next"), sym("wake")]
                ]
            ]
        ]
    ]
}

/// Emit SQ staging of parked waiters and ring failure fallback under the shard lock.
// local
fn xa_acr_reactor_uring_stage_routines() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_acr_uring_stage_locked",
            vec![
                vec![sym("sb"), sym("i64")],
                vec![sym("r"), sym("i64")],
                vec![sym("tail0"), sym("i64")],
                vec![sym("arm"), sym("i64")],
                vec![sym("wake0"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64"), sym("i64"), sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("tail"), sym("i64"), sym("tail0")],
                    vec![sym("wake"), sym("i64"), sym("wake0")],
                    vec![sym("left"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 88]]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("arm"), 0],
                    vec![
                        sym("progn"),
                        vec![
                            sym("call-void"),
                            "rt_acr_uring_sqe",
                            sym("r"),
                            sym("tail"),
                            6,
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 8],
                            vec![sym("shl"), 1, 32],
                            0
                        ],
                        vec![sym("set!"), sym("tail"), vec![sym("+"), sym("tail"), 1]],
                        vec![sym("set!"), sym("left"), vec![sym("-"), sym("left"), 1]]
                    ]
                ],
                vec![
                    sym("while"),
                    vec![sym(">"), sym("left"), 0],
                    vec![
                        sym("let"),
                        vec![vec![sym("w"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 48]]],
                        vec![sym("if"), vec![sym("=="), sym("w"), 0], vec![sym("break")]],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("n"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 96]],
                                vec![sym("id"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 104]]
                            ],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 48, sym("n")],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("n"), 0],
                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 56, 0]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("<"), sym("id"), 0],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("id"), -1],
                                    vec![
                                        sym("progn"),
                                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 0, sym("wake")],
                                        vec![sym("set!"), sym("wake"), sym("w")]
                                    ],
                                    vec![
                                        sym("let"),
                                        vec![vec![sym("slot"), sym("i64"), vec![sym("call"), "rt_acr_uring_cancel_slot", sym("r"), sym("id")]]],
                                        vec![
                                            sym("if"),
                                            vec![
                                                sym("=="),
                                                vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 72], 1],
                                                0
                                            ],
                                            vec![
                                                sym("set!"),
                                                sym("wake"),
                                                vec![sym("call"), "rt_acr_uring_cancel_done", sym("slot"), 6, sym("wake")]
                                            ],
                                            vec![
                                                sym("progn"),
                                                vec![
                                                    sym("call-void"),
                                                    "rt_acr_uring_sqe",
                                                    sym("r"),
                                                    sym("tail"),
                                                    7,
                                                    -1,
                                                    vec![sym("xor"), sym("id"), -1],
                                                    sym("id")
                                                ],
                                                vec![sym("set!"), sym("tail"), vec![sym("+"), sym("tail"), 1]],
                                                vec![sym("set!"), sym("left"), vec![sym("-"), sym("left"), 1]],
                                                vec![
                                                    sym("set!"),
                                                    sym("wake"),
                                                    vec![sym("call"), "rt_acr_uring_cancel_done", sym("slot"), 4, sym("wake")]
                                                ]
                                            ]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("let*"),
                                    vec![
                                        vec![sym("fd"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 16]],
                                        vec![
                                            sym("token"),
                                            sym("i64"),
                                            vec![sym("call"), "rt_acr_uring_token_locked", sym("sb"), sym("r"), sym("fd")]
                                        ],
                                        vec![sym("inject"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 160]]
                                    ],
                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 104, sym("token")],
                                    vec![
                                        sym("call-void"),
                                        "rt_acr_uring_sqe",
                                        sym("r"),
                                        sym("tail"),
                                        6,
                                        sym("fd"),
                                        vec![
                                            sym("shl"),
                                            vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 24], 65535],
                                            32
                                        ],
                                        sym("token")
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym(">"), sym("inject"), 0],
                                        vec![
                                            sym("store"),
                                            sym("i64"),
                                            vec![sym("i64->ptr"), sym("r")],
                                            160,
                                            vec![sym("if"), vec![sym("=="), sym("inject"), 1], -1, vec![sym("-"), sym("inject"), 1]]
                                        ]
                                    ],
                                    vec![sym("set!"), sym("tail"), vec![sym("+"), sym("tail"), 1]],
                                    vec![sym("set!"), sym("left"), vec![sym("-"), sym("left"), 1]]
                                ]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("store-rel"),
                    sym("i32"),
                    vec![sym("i64->ptr"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 64]],
                    0,
                    vec![sym("trunc"), sym("i32"), sym("tail")]
                ],
                vec![
                    sym("ret"),
                    vec![sym("-"), sym("tail"), sym("tail0")],
                    sym("wake"),
                    vec![
                        sym("if"),
                        vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 48], 0],
                        0,
                        1
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_uring_fail",
            vec![vec![sym("sb"), sym("i64")], vec![sym("r"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("whd"), sym("i64"), vec![sym("+"), sym("sb"), 24]], vec![sym("wake"), sym("i64"), 0]],
                vec![sym("call-void"), "rt_spin_lock", sym("sb")],
                vec![
                    sym("let"),
                    vec![vec![sym("w"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 48]]],
                    vec![
                        sym("while"),
                        vec![sym("!="), sym("w"), 0],
                        vec![
                            sym("let"),
                            vec![vec![sym("n"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 96]]],
                            vec![
                                sym("if"),
                                vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 104], -1],
                                vec![
                                    sym("progn"),
                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 0, sym("wake")],
                                    vec![sym("set!"), sym("wake"), sym("w")]
                                ]
                            ],
                            vec![sym("set!"), sym("w"), sym("n")]
                        ]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("w"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 144]]],
                    vec![
                        sym("while"),
                        vec![sym("!="), sym("w"), 0],
                        vec![
                            sym("let"),
                            vec![vec![sym("n"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 0]]],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 0, sym("wake")],
                            vec![sym("set!"), sym("wake"), sym("w")],
                            vec![sym("set!"), sym("w"), sym("n")]
                        ]
                    ]
                ],
                vec![sym("call-void"), "rt_acr_uring_dispose", sym("r")],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 48, 0],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 56, 0],
                vec![
                    sym("let"),
                    vec![vec![sym("w"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("whd")], 0]]],
                    vec![
                        sym("while"),
                        vec![sym("!="), sym("w"), 0],
                        vec![
                            sym("let"),
                            vec![vec![sym("n"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 0]]],
                            vec![
                                sym("if"),
                                vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 112], 0],
                                vec![
                                    sym("progn"),
                                    vec![sym("call-void"), "rt_acr_reactor_unlink_locked", sym("whd"), sym("w")],
                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 112, 0],
                                    vec![
                                        sym("let"),
                                        vec![
                                            vec![
                                                sym("rc"),
                                                sym("i64"),
                                                vec![sym("call"), "rt_acr_reactor_epoll_link_locked", sym("sb"), sym("w"), 1]
                                            ]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("!="), sym("rc"), 0],
                                            vec![
                                                sym("progn"),
                                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 48, sym("rc")],
                                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 0, sym("wake")],
                                                vec![sym("set!"), sym("wake"), sym("w")]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 32], 0],
                                                vec![sym("call"), "rt_acr_reactor_heap_push", sym("sb"), sym("w")]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            vec![sym("set!"), sym("w"), sym("n")]
                        ]
                    ]
                ],
                vec![
                    sym("store-rel"),
                    sym("i64"),
                    vec![sym("i64->ptr"), sym("sb")],
                    32,
                    vec![
                        sym("if"),
                        vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 104], 0],
                        0,
                        vec![
                            sym("load"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 96]],
                            0
                        ]
                    ]
                ],
                vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 40, 0],
                vec![sym("call-void"), "rt_spin_unlock", sym("sb")],
                vec![sym("call-void"), "rt_acr_reactor_wake_list", sym("wake")]
            ]
        ]
    ]
}

/// Emit the dedicated oneshot ring reactor thread loop.
// local
fn xa_acr_reactor_uring_entry_routines() -> Val {
    vec![vec![sym("routine"), "rt_acr_uring_entry", vec![vec![sym("sb"), sym("i64")]], sym("->"), None, vec![sym("attrs"), sym("noguard")], vec![sym("let*"), vec![
        vec![sym("r"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 40]],
        vec![sym("fd"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 0]],
        vec![sym("epfd"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 8]],
        vec![sym("whd"), sym("i64"), vec![sym("+"), sym("sb"), 24]],
        vec![sym("sh"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 56]],
        vec![sym("st"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 64]],
        vec![sym("ch"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 96]],
        vec![sym("ct"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 104]],
        vec![sym("cq"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 112]],
        vec![sym("cm"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 120]],
        vec![
            sym("overflow"),
            sym("i64"),
            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 136]
        ],
        vec![sym("evbuf"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 1024]]],
        vec![sym("arg"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 24]]],
        vec![sym("ts"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 16]]],
        vec![sym("retry_ts"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 16]]],
        vec![sym("arm"), sym("i64"), 1],
        vec![sym("retries"), sym("i64"), 0],
        vec![sym("failed"), sym("i64"), 0]
    ], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("retry_ts")], 0, 0], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("retry_ts")], 8, 1000000], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("arg")], 0, 0], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("arg")], 8, 0], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("arg")], 16, sym("ts")], vec![sym("while"), vec![sym("=="), sym("failed"), 0], vec![
        sym("let"),
        vec![
            vec![sym("wake"), sym("i64"), 0],
            vec![sym("submit"), sym("i64"), 0],
            vec![sym("more"), sym("i64"), 0],
            vec![sym("next"), sym("i64"), 0]
        ],
        vec![sym("call-void"), "rt_spin_lock", sym("sb")],
        vec![
            sym("if"),
            vec![
                sym("!="),
                vec![sym("load-acq"), sym("i32"), vec![sym("i64->ptr"), sym("overflow")], 0],
                vec![sym("trunc"), sym("i32"), 0]
            ],
            vec![sym("set!"), sym("failed"), 1]
        ],
        vec![
            sym("let"),
            vec![
                vec![
                    sym("h"),
                    sym("i64"),
                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("ch")], 0]]
                ],
                vec![
                    sym("t0"),
                    sym("i64"),
                    vec![
                        sym("zext"),
                        sym("i64"),
                        vec![sym("load-acq"), sym("i32"), vec![sym("i64->ptr"), sym("ct")], 0]
                    ]
                ]
            ],
            vec![sym("if"), vec![sym("!="), sym("h"), sym("t0")], vec![sym("set!"), sym("retries"), 0]],
            vec![
                sym("while"),
                vec![sym("and"), vec![sym("=="), sym("failed"), 0], vec![sym("!="), sym("h"), sym("t0")]],
                vec![
                    sym("let*"),
                    vec![
                        vec![
                            sym("p"),
                            sym("ptr"),
                            vec![
                                sym("i64->ptr"),
                                vec![sym("+"), sym("cq"), vec![sym("shl"), vec![sym("and"), sym("h"), sym("cm")], 4]]
                            ]
                        ],
                        vec![sym("id"), sym("i64"), vec![sym("load"), sym("i64"), sym("p"), 0]],
                        vec![
                            sym("res"),
                            sym("i64"),
                            vec![sym("sext"), sym("i64"), vec![sym("load"), sym("i32"), sym("p"), 8]]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("id"), 0],
                        vec![
                            sym("if"),
                            vec![sym("<"), sym("res"), 0],
                            vec![sym("set!"), sym("failed"), 1],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("n"),
                                        sym("i64"),
                                        vec![sym("call"), "rt_acr_sys_epoll_pwait", sym("epfd"), sym("evbuf"), 64, 0, 0, 8]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym(">"), sym("n"), 0],
                                    vec![
                                        sym("let-mv"),
                                        vec![vec![sym("ready"), sym("i64")], vec![sym("info"), sym("i64")]],
                                        vec![sym("call"), "rt_acr_reactor_dispatch_locked", sym("sb"), sym("evbuf"), sym("n"), sym("wake")],
                                        vec![sym("set!"), sym("wake"), sym("ready")],
                                        vec![
                                            sym("if"),
                                            vec![sym("!="), vec![sym("and"), sym("info"), 1], 0],
                                            vec![sym("call-void"), "rt_acr_reactor_evfd_drain", sym("sb")]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("and"), vec![sym("<"), sym("n"), 0], vec![sym("!="), sym("n"), -4]],
                                        vec![sym("set!"), sym("failed"), 1]
                                    ]
                                ],
                                vec![sym("set!"), sym("arm"), 1]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("<"), sym("id"), 0],
                            vec![
                                sym("if"),
                                vec![
                                    sym("and"),
                                    vec![sym("<"), sym("res"), 0],
                                    vec![sym("!="), sym("res"), -2],
                                    vec![sym("!="), sym("res"), -114]
                                ],
                                vec![sym("set!"), sym("failed"), 1],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("slot"), sym("i64"), vec![sym("call"), "rt_acr_uring_cancel_slot", sym("r"), sym("id")]]],
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), sym("slot"), 0],
                                        vec![
                                            sym("set!"),
                                            sym("wake"),
                                            vec![sym("call"), "rt_acr_uring_cancel_done", sym("slot"), 2, sym("wake")]
                                        ]
                                    ]
                                ]
                            ],
                            vec![
                                sym("let"),
                                vec![vec![sym("w"), sym("i64"), vec![sym("call"), "rt_acr_uring_find_locked", sym("whd"), sym("id")]]],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), sym("w"), 0],
                                    vec![
                                        sym("if"),
                                        vec![sym("<"), sym("res"), 0],
                                        vec![sym("set!"), sym("failed"), 1],
                                        vec![
                                            sym("progn"),
                                            vec![sym("call-void"), "rt_acr_reactor_unlink_locked", sym("whd"), sym("w")],
                                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 48, sym("res")],
                                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 0, sym("wake")],
                                            vec![sym("set!"), sym("wake"), sym("w")]
                                        ]
                                    ],
                                    vec![
                                        sym("let"),
                                        vec![
                                            vec![
                                                sym("slot"),
                                                sym("i64"),
                                                vec![sym("call"), "rt_acr_uring_cancel_slot", sym("r"), vec![sym("xor"), sym("id"), -1]]
                                            ]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("!="), sym("slot"), 0],
                                            vec![
                                                sym("set!"),
                                                sym("wake"),
                                                vec![sym("call"), "rt_acr_uring_cancel_done", sym("slot"), 1, sym("wake")]
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ],
                vec![sym("set!"), sym("h"), vec![sym("and"), vec![sym("+"), sym("h"), 1], 4294967295]]
            ],
            vec![
                sym("store-rel"),
                sym("i32"),
                vec![sym("i64->ptr"), sym("ch")],
                0,
                vec![sym("trunc"), sym("i32"), sym("h")]
            ]
        ],
        vec![
            sym("if"),
            vec![sym("=="), sym("failed"), 0],
            vec![
                sym("progn"),
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 32], 0],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("now"), sym("i64"), vec![sym("call"), "rt_acr_now_ns"]],
                            vec![
                                sym("sample"),
                                sym("i64"),
                                vec![sym("if"), vec![sym("<"), sym("now"), 0], 9223372036854775807, sym("now")]
                            ]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("=="), 1, 1],
                            vec![
                                sym("let-mv"),
                                vec![vec![sym("deadline"), sym("i64")], vec![sym("ready"), sym("i64")]],
                                vec![sym("call"), "rt_acr_reactor_expire_locked", sym("sb"), sym("sample"), sym("wake")],
                                vec![sym("set!"), sym("next"), sym("deadline")],
                                vec![sym("set!"), sym("wake"), sym("ready")]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("or"), vec![sym("=="), sym("next"), 0], vec![sym(">"), sym("next"), sym("sample")]],
                                vec![sym("break")]
                            ],
                            vec![sym("call-void"), "rt_spin_unlock", sym("sb")],
                            vec![sym("call-void"), "rt_acr_reactor_wake_list", sym("wake")],
                            vec![sym("set!"), sym("wake"), 0],
                            vec![sym("call-void"), "rt_spin_lock", sym("sb")]
                        ]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("tail"),
                            sym("i64"),
                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("st")], 0]]
                        ],
                        vec![
                            sym("head"),
                            sym("i64"),
                            vec![
                                sym("zext"),
                                sym("i64"),
                                vec![sym("load-acq"), sym("i32"), vec![sym("i64->ptr"), sym("sh")], 0]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("head"), sym("tail")],
                        vec![
                            sym("if"),
                            vec![sym("<"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 160], 0],
                            vec![sym("set!"), sym("failed"), 1],
                            vec![
                                sym("let-mv"),
                                vec![
                                    vec![sym("count"), sym("i64")],
                                    vec![sym("ready"), sym("i64")],
                                    vec![sym("backlog"), sym("i64")]
                                ],
                                vec![
                                    sym("call"),
                                    "rt_acr_uring_stage_locked",
                                    sym("sb"),
                                    sym("r"),
                                    sym("tail"),
                                    sym("arm"),
                                    sym("wake")
                                ],
                                vec![sym("set!"), sym("submit"), sym("count")],
                                vec![sym("set!"), sym("wake"), sym("ready")],
                                vec![
                                    sym("set!"),
                                    sym("more"),
                                    vec![
                                        sym("if"),
                                        vec![sym("<"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 160], 0],
                                        1,
                                        sym("backlog")
                                    ]
                                ],
                                vec![sym("set!"), sym("arm"), 0]
                            ]
                        ],
                        vec![
                            sym("progn"),
                            vec![
                                sym("set!"),
                                sym("submit"),
                                vec![sym("and"), vec![sym("-"), sym("tail"), sym("head")], 4294967295]
                            ],
                            vec![sym("set!"), sym("more"), 1]
                        ]
                    ]
                ]
            ]
        ],
        vec![sym("call-void"), "rt_spin_unlock", sym("sb")],
        vec![sym("call-void"), "rt_acr_reactor_wake_list", sym("wake")],
        vec![
            sym("if"),
            vec![sym("=="), sym("failed"), 0],
            vec![
                sym("let"),
                vec![
                    vec![sym("flags"), sym("i64"), 1],
                    vec![sym("ap"), sym("i64"), 0],
                    vec![sym("alen"), sym("i64"), 0],
                    vec![sym("minc"), sym("i64"), vec![sym("if"), vec![sym("=="), sym("more"), 0], 1, 0]]
                ],
                vec![
                    sym("if"),
                    vec![sym("and"), vec![sym("!="), sym("minc"), 0], vec![sym("!="), sym("next"), 0]],
                    vec![
                        sym("let"),
                        vec![vec![sym("ns"), sym("i64"), vec![sym("-"), sym("next"), vec![sym("call"), "rt_acr_now_ns"]]]],
                        vec![
                            sym("if"),
                            vec![sym("<="), sym("ns"), 0],
                            vec![sym("set!"), sym("minc"), 0],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), sym("ts")],
                                    0,
                                    vec![sym("sdiv"), sym("ns"), 1000000000]
                                ],
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), sym("ts")],
                                    8,
                                    vec![sym("urem"), sym("ns"), 1000000000]
                                ],
                                vec![sym("set!"), sym("flags"), 9],
                                vec![sym("set!"), sym("ap"), sym("arg")],
                                vec![sym("set!"), sym("alen"), 24]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym("=="), sym("minc"), 0],
                        vec![sym("=="), sym("submit"), 0],
                        vec![
                            sym("=="),
                            vec![
                                sym("and"),
                                vec![
                                    sym("zext"),
                                    sym("i64"),
                                    vec![
                                        sym("load-acq"),
                                        sym("i32"),
                                        vec![sym("i64->ptr"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 168]],
                                        0
                                    ]
                                ],
                                6
                            ],
                            0
                        ]
                    ],
                    vec![sym("continue")]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("rc"),
                            sym("i64"),
                            vec![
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
                    vec![
                        sym("if"),
                        vec![sym("or"), vec![sym("=="), sym("rc"), -11], vec![sym("=="), sym("rc"), -16]],
                        vec![
                            sym("progn"),
                            vec![sym("set!"), sym("retries"), vec![sym("+"), sym("retries"), 1]],
                            vec![
                                sym("if"),
                                vec![sym(">="), sym("retries"), 64],
                                vec![sym("set!"), sym("failed"), 1],
                                vec![sym("sys-void"), sym("nanosleep"), sym("retry_ts"), 0]
                            ]
                        ],
                        vec![
                            sym("progn"),
                            vec![sym("set!"), sym("retries"), 0],
                            vec![
                                sym("if"),
                                vec![
                                    sym("and"),
                                    vec![sym("<"), sym("rc"), 0],
                                    vec![sym("!="), sym("rc"), -4],
                                    vec![sym("!="), sym("rc"), -62]
                                ],
                                vec![sym("set!"), sym("failed"), 1]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]], vec![sym("call-void"), "rt_acr_uring_fail", sym("sb"), sym("r")], vec![sym("tailcall"), "rt_acr_reactor_entry", sym("sb")]]]]
}

/// Return the optional ring backends: dedicated oneshot or worker-integrated multishot.
/// Inline ring metadata: +168 SQ flags pointer, +176 bridge (0 new, 1 armed, 2 ready), +184 watch list,
/// +192/+200/+208 ADD/MORE/forget counters, +216 retirement requested, +224 queue tail block,
/// +232 enabled, +240 setup flags, +248 foreign forgets, +256 undrained cancels, +264 live kernel polls,
/// +272 spin credit, +288/+296 cancel tickets taken/drained, +304 stalled-owner mark (drained ticket + 1),
/// +312 close drain requested, +320..+376 and +4064..+4088 completion I/O (src/xa_acr_uring_pbuf.aln),
/// +384 first queue block (229 entries, ending at +4064).
pub fn xa_acr_reactor_uring_routines() -> Val {
    xa_acr_reactor_concat(
        vec![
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
}

/// Return the close-release routines: a ring owner's multishot poll pins its socket until that owner runs the cancel.
pub fn xa_acr_reactor_close_routines() -> Val {
    vec![vec![
        sym("routine"),
        "rt_acr_uring_drain_locked",
        vec![vec![sym("r"), sym("i64")], vec![sym("tk"), sym("i64")]],
        sym("->"),
        vec![sym("i64")],
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("let*"),
            vec![
                vec![sym("live"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 264]],
                vec![
                    sym("left"),
                    sym("i64"),
                    vec![
                        sym("if"),
                        vec![
                            sym("=="),
                            vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 240], 8192],
                            0
                        ],
                        0,
                        vec![
                            sym("+"),
                            vec![sym("shr"), vec![sym("if"), vec![sym("<"), sym("live"), 0], 0, sym("live")], 3],
                            4
                        ]
                    ]
                ]
            ],
            vec![
                sym("if"),
                vec![
                    sym("and"),
                    vec![sym(">"), sym("left"), 0],
                    vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 312], 0]
                ],
                vec![sym("ret"), 1]
            ],
            vec![
                sym("while"),
                vec![
                    sym("and"),
                    vec![sym(">"), sym("left"), 0],
                    vec![sym("!="), vec![sym("and"), vec![sym("call"), "rt_acr_uring_needs_enter", sym("r")], 4], 0]
                ],
                vec![sym("call-void"), "rt_acr_uring_wait", sym("r"), 0],
                vec![sym("set!"), sym("left"), vec![sym("-"), sym("left"), 1]]
            ],
            vec![
                sym("if"),
                vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 216], 0],
                vec![sym("ret"), 0]
            ],
            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 312, 0],
            vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 296, sym("tk")],
            vec![sym("ret"), 1]
        ]
    ], vec![
        sym("routine"),
        "rt_acr_uring_close_sync",
        vec![vec![sym("sp"), sym("i64")], vec![sym("moved"), sym("i64")], vec![sym("req"), sym("i64")]],
        sym("->"),
        None,
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("let"),
            vec![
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
                    sym("n"),
                    sym("i64"),
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("moved"), 0],
                        1,
                        vec![
                            sym("load-acq"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_reactor_nwshards"]],
                            0
                        ]
                    ]
                ],
                vec![sym("i"), sym("i64"), 0]
            ],
            vec![
                sym("while"),
                vec![sym("<"), sym("i"), sym("n")],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("sb"),
                            sym("i64"),
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("moved"), 0],
                                sym("sp"),
                                vec![sym("+"), sym("shs"), vec![sym("shl"), sym("i"), 7]]
                            ]
                        ],
                        vec![sym("r"), sym("i64"), 0],
                        vec![sym("tk"), sym("i64"), 0],
                        vec![sym("own"), sym("i64"), 0],
                        vec![sym("bad"), sym("i64"), 0]
                    ],
                    vec![sym("call-void"), "rt_spin_lock", sym("sb")],
                    vec![
                        sym("set!"),
                        sym("r"),
                        vec![
                            sym("if"),
                            vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 64], 0],
                            0,
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 48]
                        ]
                    ],
                    vec![
                        sym("set!"),
                        sym("bad"),
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("!="), sym("r"), 0],
                                vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 216], 0]
                            ],
                            1,
                            0
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("and"),
                            vec![sym("=="), sym("bad"), 0],
                            vec![sym("!="), sym("r"), 0],
                            vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 232], 0]
                        ],
                        vec![
                            sym("progn"),
                            vec![
                                sym("if"),
                                vec![
                                    sym("and"),
                                    vec![sym("!="), sym("req"), 0],
                                    vec![
                                        sym("!="),
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 296],
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 288]
                                    ]
                                ],
                                vec![
                                    sym("progn"),
                                    vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 312, 1],
                                    vec![sym("set!"), sym("tk"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 288]]
                                ]
                            ],
                            vec![sym("set!"), sym("own"), vec![sym("call"), "rt_acr_uring_local_p", sym("sb")]],
                            vec![
                                sym("if"),
                                vec![sym("and"), vec![sym("=="), sym("own"), 0], vec![sym("!="), sym("tk"), 0]],
                                vec![sym("call-void"), "rt_acr_uring_kick", sym("sb")]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("and"),
                                    vec![sym("!="), sym("own"), 0],
                                    vec![
                                        sym("or"),
                                        vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 392], 0],
                                        vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 312], 0]
                                    ]
                                ],
                                vec![
                                    sym("set!"),
                                    sym("bad"),
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), vec![sym("call"), "rt_acr_uring_submit_locked", sym("sb"), sym("r")], 0],
                                        1,
                                        0
                                    ]
                                ]
                            ]
                        ]
                    ],
                    vec![sym("call-void"), "rt_spin_unlock", sym("sb")],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("bad"), 0],
                        vec![sym("call-void"), "rt_acr_uring_retire", sym("sb")]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("and"), vec![sym("!="), sym("tk"), 0], vec![sym("=="), sym("own"), 0]],
                        vec![sym("call-void"), "rt_acr_uring_await_ack", sym("sb"), sym("r"), sym("tk")]
                    ]
                ],
                vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
            ]
        ]
    ], vec![sym("routine"), "rt_acr_uring_await_ack", vec![vec![sym("sb"), sym("i64")], vec![sym("r"), sym("i64")], vec![sym("tk"), sym("i64")]], sym("->"), None, vec![sym("attrs"), sym("noguard")], vec![
        sym("let*"),
        vec![
            vec![sym("ts"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 16]]],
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
                sym("w"),
                sym("i64"),
                vec![
                    sym("if"),
                    vec![sym("=="), sym("warr"), 0],
                    0,
                    vec![
                        sym("+"),
                        sym("warr"),
                        vec![
                            sym("*"),
                            vec![sym("-"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 64], 1],
                            192
                        ]
                    ]
                ]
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
                sym("wid"),
                sym("i64"),
                vec![
                    sym("if"),
                    vec![sym("=="), sym("cw"), 0],
                    -1,
                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cw")], 72]
                ]
            ],
            vec![
                sym("me"),
                sym("i64"),
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("<"), sym("wid"), 0],
                        vec![
                            sym(">="),
                            sym("wid"),
                            vec![
                                sym("load-acq"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_reactor_nwshards"]],
                                0
                            ]
                        ]
                    ],
                    0,
                    vec![
                        sym("+"),
                        vec![
                            sym("load-acq"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_reactor_wshards"]],
                            0
                        ],
                        vec![sym("shl"), sym("wid"), 7]
                    ]
                ]
            ],
            vec![sym("i"), sym("i64"), 0],
            vec![sym("t0"), sym("i64"), 0],
            vec![sym("tp"), sym("i64"), 0],
            vec![sym("tick"), sym("i64"), -1],
            vec![sym("now"), sym("i64"), 0],
            vec![sym("bad"), sym("i64"), 0],
            vec![sym("done"), sym("i64"), 0]
        ],
        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("ts")], 0, 0],
        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("ts")], 8, 20000],
        vec![
            sym("while"),
            vec![sym("=="), sym("done"), 0],
            vec![
                sym("if"),
                vec![sym(">="), sym("i"), 64],
                vec![
                    sym("progn"),
                    vec![sym("set!"), sym("now"), vec![sym("call"), "rt_acr_now_ns"]],
                    vec![sym("if"), vec![sym("=="), sym("t0"), 0], vec![sym("set!"), sym("t0"), sym("now")]]
                ]
            ],
            vec![
                sym("if"),
                vec![
                    sym("and"),
                    vec![sym(">="), sym("i"), 64],
                    vec![
                        sym("or"),
                        vec![sym("=="), sym("w"), 0],
                        vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 176], 2],
                        vec![
                            sym("!="),
                            vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 144],
                            sym("tick")
                        ]
                    ]
                ],
                vec![
                    sym("progn"),
                    vec![sym("set!"), sym("tp"), sym("now")],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("w"), 0],
                        vec![
                            sym("set!"),
                            sym("tick"),
                            vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 144]
                        ]
                    ]
                ]
            ],
            vec![sym("call-void"), "rt_spin_lock", sym("sb")],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("on"),
                        sym("i64"),
                        vec![
                            sym("if"),
                            vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 48], sym("r")],
                            1,
                            0
                        ]
                    ],
                    vec![
                        sym("ack"),
                        sym("i64"),
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("on"), 0],
                            vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 296],
                            0
                        ]
                    ]
                ],
                vec![
                    sym("set!"),
                    sym("bad"),
                    vec![
                        sym("if"),
                        vec![
                            sym("and"),
                            vec![sym("!="), sym("on"), 0],
                            vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 216], 0]
                        ],
                        1,
                        0
                    ]
                ],
                vec![
                    sym("set!"),
                    sym("done"),
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("=="), sym("on"), 0],
                            vec![sym("!="), sym("bad"), 0],
                            vec![sym(">="), vec![sym("-"), sym("ack"), sym("tk")], 0],
                            vec![
                                sym("=="),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 304],
                                vec![sym("+"), sym("ack"), 1]
                            ]
                        ],
                        1,
                        0
                    ]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym("=="), sym("done"), 0],
                        vec![sym("!="), sym("t0"), 0],
                        vec![
                            sym("or"),
                            vec![sym("<"), sym("now"), sym("t0")],
                            vec![sym(">"), vec![sym("-"), sym("now"), sym("t0")], 1000000000],
                            vec![sym(">"), vec![sym("-"), sym("now"), sym("tp")], 50000000]
                        ]
                    ],
                    vec![
                        sym("progn"),
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 304, vec![sym("+"), sym("ack"), 1]],
                        vec![sym("set!"), sym("done"), 1]
                    ]
                ]
            ],
            vec![sym("call-void"), "rt_spin_unlock", sym("sb")],
            vec![
                sym("if"),
                vec![sym("!="), sym("bad"), 0],
                vec![sym("call-void"), "rt_acr_uring_retire", sym("sb")]
            ],
            vec![
                sym("if"),
                vec![sym("and"), vec![sym("=="), sym("done"), 0], vec![sym("!="), sym("me"), 0]],
                vec![sym("call-void"), "rt_acr_uring_close_sync", sym("me"), 0, 0]
            ],
            vec![
                sym("if"),
                vec![sym("and"), vec![sym("=="), sym("done"), 0], vec![sym("<"), sym("i"), 64]],
                vec![sym("spin-hint")]
            ],
            vec![
                sym("if"),
                vec![
                    sym("and"),
                    vec![sym("=="), sym("done"), 0],
                    vec![sym(">="), sym("i"), 64],
                    vec![sym("=="), vec![sym("and"), sym("i"), 255], 0]
                ],
                vec![sym("call-void"), "rt_acr_uring_kick", sym("sb")]
            ],
            vec![
                sym("if"),
                vec![sym("and"), vec![sym("=="), sym("done"), 0], vec![sym(">="), sym("i"), 64]],
                vec![sym("sys-void"), sym("nanosleep"), sym("ts"), 0]
            ],
            vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
        ]
    ]]]
}

