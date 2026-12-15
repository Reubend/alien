# [Alien pure view (python) | 32 fns, 0 structs | 0 effectful]
# Alien semantics helpers used below
class _AlSym:  # an Alien symbol: interned by name, so == / is / case compare symbols by name (never equal to a string)
    __slots__ = ("name",)
    def __init__(self, name): self.name = name
    def __repr__(self): return self.name
_al_syms = {}
def sym(s): return _al_syms.setdefault(s, _AlSym(s))
def al_truthy(x): return x is not None and x is not False  # only nil is false (0, "", [] are true)

# Return static AIR (data ...) forms for supervision exit symbols and error diagnostics.
def xa_acr_links_data_forms():
    return [
        [sym("data"), "acr_d_sym_exit", "string", "exit"],
        [sym("data"), "acr_d_sym_kill", "string", "kill"],
        [sym("data"), "acr_d_msg_noproc", "string", "link: target process does not exist\n"],
        [sym("data"), "acr_d_msg_killed", "string", "actor exited by signal\n"]
    ]

# Collect the locked link-list operations that manage peer pins and in-flight nodes.
# local
def xa_acr_links_link_nodes():
    return [
        [
            sym("routine"),
            "rt_acr_otp_link_has_locked",
            [[sym("act"), sym("i64")], [sym("peer"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("cur"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 176]]],
                [
                    sym("while"),
                    [sym("!="), sym("cur"), 0],
                    [
                        sym("if"),
                        [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0], sym("peer")],
                        [sym("ret"), 1]
                    ],
                    [sym("set!"), sym("cur"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 8]]
                ],
                [sym("ret"), 0]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_otp_link_remove_locked",
            [[sym("act"), sym("i64")], [sym("peer"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("cur"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 176]],
                    [sym("prev"), sym("i64"), 0]
                ],
                [
                    sym("while"),
                    [sym("!="), sym("cur"), 0],
                    [
                        sym("let"),
                        [[sym("nxt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 8]]],
                        [
                            sym("if"),
                            [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0], sym("peer")],
                            [
                                sym("progn"),
                                [
                                    sym("if"),
                                    [sym("=="), sym("prev"), 0],
                                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("act")], 176, sym("nxt")],
                                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("prev")], 8, sym("nxt")]
                                ],
                                [sym("call-void"), "rt_w2p_mon_free", sym("cur")],
                                [sym("call-void"), "rt_acr_desc_release", sym("peer")],
                                [sym("ret"), 1]
                            ]
                        ],
                        [sym("set!"), sym("prev"), sym("cur")],
                        [sym("set!"), sym("cur"), sym("nxt")]
                    ]
                ],
                [sym("ret"), 0]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_otp_link_remove_lid_locked",
            [[sym("act"), sym("i64")], [sym("lid"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("cur"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 176]],
                    [sym("prev"), sym("i64"), 0]
                ],
                [
                    sym("while"),
                    [sym("!="), sym("cur"), 0],
                    [
                        sym("let*"),
                        [
                            [sym("nxt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 8]],
                            [sym("praw"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0]],
                            [sym("peer"), sym("i64"), [sym("and"), sym("praw"), -2]]
                        ],
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym("!="), sym("peer"), 0],
                                [
                                    sym("=="),
                                    [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("peer")], 0], 4294967295],
                                    sym("lid")
                                ]
                            ],
                            [
                                sym("progn"),
                                [sym("if"), [sym("!="), [sym("and"), sym("praw"), 1], 0], [sym("ret"), 2]],
                                [
                                    sym("if"),
                                    [sym("=="), sym("prev"), 0],
                                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("act")], 176, sym("nxt")],
                                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("prev")], 8, sym("nxt")]
                                ],
                                [sym("call-void"), "rt_w2p_mon_free", sym("cur")],
                                [sym("call-void"), "rt_acr_desc_release", sym("peer")],
                                [sym("ret"), 1]
                            ]
                        ],
                        [sym("set!"), sym("prev"), sym("cur")],
                        [sym("set!"), sym("cur"), sym("nxt")]
                    ]
                ],
                [sym("ret"), 0]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_otp_link_mark_locked",
            [[sym("act"), sym("i64")], [sym("peer"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("cur"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 176]]],
                [
                    sym("while"),
                    [sym("!="), sym("cur"), 0],
                    [
                        sym("if"),
                        [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0], sym("peer")],
                        [
                            sym("progn"),
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0, [sym("or"), sym("peer"), 1]],
                            [sym("ret"), 1]
                        ]
                    ],
                    [sym("set!"), sym("cur"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 8]]
                ],
                [sym("ret"), 0]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_otp_link_unmark_locked",
            [[sym("act"), sym("i64")], [sym("peer"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("cur"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 176]],
                    [sym("prev"), sym("i64"), 0],
                    [sym("tag"), sym("i64"), [sym("or"), sym("peer"), 1]]
                ],
                [
                    sym("while"),
                    [sym("!="), sym("cur"), 0],
                    [
                        sym("let"),
                        [[sym("nxt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 8]]],
                        [
                            sym("if"),
                            [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0], sym("tag")],
                            [
                                sym("progn"),
                                [
                                    sym("if"),
                                    [sym("=="), sym("prev"), 0],
                                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("act")], 176, sym("nxt")],
                                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("prev")], 8, sym("nxt")]
                                ],
                                [sym("call-void"), "rt_w2p_mon_free", sym("cur")],
                                [sym("call-void"), "rt_acr_desc_release", sym("peer")],
                                [sym("ret"), 1]
                            ]
                        ],
                        [sym("set!"), sym("prev"), sym("cur")],
                        [sym("set!"), sym("cur"), sym("nxt")]
                    ]
                ],
                [sym("ret"), 0]
            ]
        ]
    ]

# Collect helpers to force a local exit or deliver a detached exit message.
# local
def xa_acr_links_exit_delivery():
    return [
        [
            sym("routine"),
            "rt_acr_otp_force_exit",
            [[sym("target"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("widx"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("target")], 8]]],
                [sym("if"), [sym("<"), sym("widx"), 0], [sym("ret")]],
                [
                    sym("let"),
                    [
                        [
                            sym("warr"),
                            sym("i64"),
                            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_workers_ptr"]], 0]
                        ]
                    ],
                    [sym("if"), [sym("=="), sym("warr"), 0], [sym("ret")]],
                    [
                        sym("let"),
                        [
                            [sym("mlk"), sym("i64"), [sym("+"), sym("target"), 64]],
                            [sym("w"), sym("i64"), 0],
                            [sym("need_wake"), sym("i64"), 0],
                            [sym("pushed"), sym("i64"), 0],
                            [sym("marked"), sym("i64"), 0]
                        ],
                        [sym("call-void"), "rt_spin_lock", sym("mlk")],
                        [
                            sym("if"),
                            [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("target")], 88], 0],
                            [
                                sym("progn"),
                                [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("target")], 192, 2],
                                [
                                    sym("let"),
                                    [[sym("tc"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("target")], 32]]],
                                    [
                                        sym("if"),
                                        [sym("!="), sym("tc"), 0],
                                        [
                                            sym("let"),
                                            [
                                                [
                                                    sym("job"),
                                                    sym("i64"),
                                                    [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 122984]], 0]
                                                ]
                                            ],
                                            [
                                                sym("if"),
                                                [sym("!="), sym("job"), 0],
                                                [
                                                    sym("let"),
                                                    [[sym("child_pid"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("job")], 120]]],
                                                    [sym("if"), [sym(">"), sym("child_pid"), 1], [sym("sys-void"), sym("kill"), sym("child_pid"), 9]]
                                                ]
                                            ]
                                        ]
                                    ]
                                ],
                                [sym("set!"), sym("marked"), 1],
                                [sym("set!"), sym("widx"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("target")], 8]],
                                [
                                    sym("if"),
                                    [sym(">="), sym("widx"), 0],
                                    [
                                        sym("while"),
                                        [sym("=="), 1, 1],
                                        [sym("set!"), sym("w"), [sym("+"), sym("warr"), [sym("*"), sym("widx"), 192]]],
                                        [sym("call-void"), "rt_spin_lock", sym("w")],
                                        [
                                            sym("let"),
                                            [[sym("widx2"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("target")], 8]]],
                                            [
                                                sym("if"),
                                                [sym("=="), sym("widx2"), sym("widx")],
                                                [
                                                    sym("progn"),
                                                    [
                                                        sym("if"),
                                                        [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("target")], 16], 4],
                                                        [
                                                            sym("let-mv"),
                                                            [[sym("_old_fe"), sym("i64")], [sym("fe_ok"), sym("b1")]],
                                                            [sym("cas"), sym("i64"), [sym("i64->ptr"), sym("target")], 16, 4, 0],
                                                            [
                                                                sym("if"),
                                                                sym("fe_ok"),
                                                                [
                                                                    sym("progn"),
                                                                    [sym("call-void"), "rt_acr_timer_remove_locked", sym("w"), sym("target")],
                                                                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("target")], 128, 0],
                                                                    [sym("call-void"), "rt_acr_runq_push_locked", sym("w"), sym("target")],
                                                                    [sym("set!"), sym("pushed"), 1],
                                                                    [sym("set!"), sym("need_wake"), [sym("call"), "rt_acr_claim_worker_wake_ex", sym("w")]]
                                                                ]
                                                            ]
                                                        ]
                                                    ],
                                                    [sym("call-void"), "rt_spin_unlock", sym("w")],
                                                    [sym("break")]
                                                ],
                                                [
                                                    sym("progn"),
                                                    [sym("call-void"), "rt_spin_unlock", sym("w")],
                                                    [sym("set!"), sym("widx"), sym("widx2")],
                                                    [sym("if"), [sym("<"), sym("widx"), 0], [sym("break")]]
                                                ]
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        [sym("call-void"), "rt_spin_unlock", sym("mlk")],
                        [
                            sym("if"),
                            [sym("!="), sym("need_wake"), 0],
                            [sym("call-void"), "rt_acr_signal_worker", sym("w"), sym("need_wake")],
                            [
                                sym("if"),
                                [sym("!="), sym("pushed"), 0],
                                [sym("call-void"), "rt_acr_wake_sleeping_peer", sym("w")]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("!="), sym("marked"), 0],
                            [sym("call-void"), "rt_acr_reactor_cancel_actor", sym("target")]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_otp_deliver_exit_sym",
            [[sym("dst_act"), sym("i64")], [sym("raw_pid"), sym("i64")], [sym("kind"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("enc"), sym("i64"), [sym("call"), "rt_w2p_msg_alloc", 0]]],
                [sym("if"), [sym("=="), sym("enc"), 0], [sym("ret")]],
                [
                    sym("let"),
                    [
                        [sym("p"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("enc"), 24]]],
                        [sym("plen"), sym("i64"), 33]
                    ],
                    [sym("store"), sym("i8"), sym("p"), 0, [sym("trunc"), sym("i8"), 5]],
                    [sym("store"), sym("i8"), sym("p"), 1, [sym("trunc"), sym("i8"), 4]],
                    [sym("store"), sym("i32"), sym("p"), 2, [sym("trunc"), sym("i32"), 4]],
                    [sym("store"), sym("i8"), sym("p"), 6, [sym("trunc"), sym("i8"), 101]],
                    [sym("store"), sym("i8"), sym("p"), 7, [sym("trunc"), sym("i8"), 120]],
                    [sym("store"), sym("i8"), sym("p"), 8, [sym("trunc"), sym("i8"), 105]],
                    [sym("store"), sym("i8"), sym("p"), 9, [sym("trunc"), sym("i8"), 116]],
                    [sym("store"), sym("i8"), sym("p"), 10, [sym("trunc"), sym("i8"), 5]],
                    [sym("store"), sym("i8"), sym("p"), 11, [sym("trunc"), sym("i8"), 8]],
                    [sym("store"), sym("i64"), sym("p"), 12, sym("raw_pid")],
                    [sym("store"), sym("i8"), sym("p"), 20, [sym("trunc"), sym("i8"), 5]],
                    [sym("store"), sym("i8"), sym("p"), 21, [sym("trunc"), sym("i8"), 4]],
                    [
                        sym("if"),
                        [sym("=="), sym("kind"), 0],
                        [
                            sym("progn"),
                            [sym("store"), sym("i32"), sym("p"), 22, [sym("trunc"), sym("i32"), 6]],
                            [sym("store"), sym("i8"), sym("p"), 26, [sym("trunc"), sym("i8"), 110]],
                            [sym("store"), sym("i8"), sym("p"), 27, [sym("trunc"), sym("i8"), 111]],
                            [sym("store"), sym("i8"), sym("p"), 28, [sym("trunc"), sym("i8"), 114]],
                            [sym("store"), sym("i8"), sym("p"), 29, [sym("trunc"), sym("i8"), 109]],
                            [sym("store"), sym("i8"), sym("p"), 30, [sym("trunc"), sym("i8"), 97]],
                            [sym("store"), sym("i8"), sym("p"), 31, [sym("trunc"), sym("i8"), 108]],
                            [sym("store"), sym("i8"), sym("p"), 32, [sym("trunc"), sym("i8"), 0]],
                            [sym("set!"), sym("plen"), 33]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("kind"), 3],
                            [
                                sym("progn"),
                                [sym("store"), sym("i32"), sym("p"), 22, [sym("trunc"), sym("i32"), 6]],
                                [sym("store"), sym("i8"), sym("p"), 26, [sym("trunc"), sym("i8"), 110]],
                                [sym("store"), sym("i8"), sym("p"), 27, [sym("trunc"), sym("i8"), 111]],
                                [sym("store"), sym("i8"), sym("p"), 28, [sym("trunc"), sym("i8"), 112]],
                                [sym("store"), sym("i8"), sym("p"), 29, [sym("trunc"), sym("i8"), 114]],
                                [sym("store"), sym("i8"), sym("p"), 30, [sym("trunc"), sym("i8"), 111]],
                                [sym("store"), sym("i8"), sym("p"), 31, [sym("trunc"), sym("i8"), 99]],
                                [sym("store"), sym("i8"), sym("p"), 32, [sym("trunc"), sym("i8"), 0]],
                                [sym("set!"), sym("plen"), 33]
                            ],
                            [
                                sym("progn"),
                                [sym("store"), sym("i32"), sym("p"), 22, [sym("trunc"), sym("i32"), 5]],
                                [sym("store"), sym("i8"), sym("p"), 26, [sym("trunc"), sym("i8"), 101]],
                                [sym("store"), sym("i8"), sym("p"), 27, [sym("trunc"), sym("i8"), 114]],
                                [sym("store"), sym("i8"), sym("p"), 28, [sym("trunc"), sym("i8"), 114]],
                                [sym("store"), sym("i8"), sym("p"), 29, [sym("trunc"), sym("i8"), 111]],
                                [sym("store"), sym("i8"), sym("p"), 30, [sym("trunc"), sym("i8"), 114]],
                                [sym("store"), sym("i8"), sym("p"), 31, [sym("trunc"), sym("i8"), 0]],
                                [sym("set!"), sym("plen"), 32]
                            ]
                        ]
                    ],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("enc")], 16, sym("plen")],
                    [
                        sym("if"),
                        [sym("<="), [sym("call"), "rt_acr_deliver_msg", sym("dst_act"), sym("enc"), 0], 0],
                        [sym("call-void"), "rt_w2p_msg_free", sym("enc")]
                    ]
                ]
            ]
        ]
    ]

# Collect local link, unlink, liveness and trap-exit entry points.
# local
def xa_acr_links_link_api():
    return [[
        sym("routine"),
        "rt_acr_link",
        [[sym("target_pid_val"), sym("val")]],
        sym("->"),
        [sym("val")],
        [sym("call-void"), "rt_w1s_chk_cap", 32],
        [
            sym("let"),
            [[sym("wp"), sym("i64"), [sym("val->i64"), sym("target_pid_val")]]],
            [
                sym("if"),
                [
                    sym("or"),
                    [sym("!="), [sym("and"), sym("wp"), 7], 5],
                    [
                        sym("!="),
                        [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wp"), 5]], 0], 248],
                        72
                    ]
                ],
                [
                    sym("progn"),
                    [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_msg_not_pid"]],
                    [sym("ret"), [None]]
                ]
            ],
            [sym("call-void"), "rt_w2p_enter_multicore"],
            [
                sym("let*"),
                [
                    [sym("self_act"), sym("i64"), [sym("call"), "rt_acr_current_actor"]],
                    [
                        sym("raw_pid"),
                        sym("i64"),
                        [
                            sym("load"),
                            sym("i64"),
                            [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("target_pid_val")], 5]],
                            8
                        ]
                    ],
                    [sym("dst_node"), sym("i64"), [sym("shr"), sym("raw_pid"), 32]],
                    [sym("dst_local"), sym("i64"), [sym("and"), sym("raw_pid"), 4294967295]],
                    [
                        sym("my_node"),
                        sym("i64"),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_node_id"]], 0]
                    ]
                ],
                [
                    sym("if"),
                    [sym("or"), [sym("=="), sym("dst_node"), sym("my_node")], [sym("=="), sym("dst_node"), 0]],
                    [
                        sym("let"),
                        [[sym("target"), sym("i64"), [sym("call"), "rt_acr_tbl_lookup", sym("dst_local")]]],
                        [
                            sym("if"),
                            [sym("=="), sym("target"), sym("self_act")],
                            [
                                sym("progn"),
                                [sym("call-void"), "rt_acr_desc_release", sym("target")],
                                [sym("ret"), [sym("true")]]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("!="), sym("target"), 0],
                            [
                                sym("let"),
                                [
                                    [sym("n1"), sym("i64"), [sym("call"), "rt_w2p_mon_alloc"]],
                                    [sym("n2"), sym("i64"), [sym("call"), "rt_w2p_mon_alloc"]]
                                ],
                                [
                                    sym("if"),
                                    [sym("or"), [sym("=="), sym("n1"), 0], [sym("=="), sym("n2"), 0]],
                                    [
                                        sym("progn"),
                                        [sym("if"), [sym("!="), sym("n1"), 0], [sym("call-void"), "rt_w2p_mon_free", sym("n1")]],
                                        [sym("if"), [sym("!="), sym("n2"), 0], [sym("call-void"), "rt_w2p_mon_free", sym("n2")]],
                                        [sym("call-void"), "rt_acr_desc_release", sym("target")],
                                        [sym("call-void"), "rt_gc_oom"],
                                        [sym("ret"), [None]]
                                    ]
                                ],
                                [
                                    sym("let*"),
                                    [
                                        [
                                            sym("lo"),
                                            sym("i64"),
                                            [sym("if"), [sym("u<"), sym("self_act"), sym("target")], sym("self_act"), sym("target")]
                                        ],
                                        [
                                            sym("hi"),
                                            sym("i64"),
                                            [sym("if"), [sym("u<"), sym("self_act"), sym("target")], sym("target"), sym("self_act")]
                                        ],
                                        [sym("lo_lk"), sym("i64"), [sym("+"), sym("lo"), 64]],
                                        [sym("hi_lk"), sym("i64"), [sym("+"), sym("hi"), 64]],
                                        [sym("linked"), sym("i64"), 0]
                                    ],
                                    [sym("call-void"), "rt_spin_lock", sym("lo_lk")],
                                    [sym("call-void"), "rt_spin_lock", sym("hi_lk")],
                                    [
                                        sym("if"),
                                        [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("target")], 88], 0],
                                        [
                                            sym("progn"),
                                            [sym("set!"), sym("linked"), 1],
                                            [
                                                sym("if"),
                                                [sym("=="), [sym("call"), "rt_acr_otp_link_has_locked", sym("self_act"), sym("target")], 0],
                                                [
                                                    sym("progn"),
                                                    [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("self_act")], 208, 1],
                                                    [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("target")], 208, 1],
                                                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("n1")], 0, sym("target")],
                                                    [
                                                        sym("store"),
                                                        sym("i64"),
                                                        [sym("i64->ptr"), sym("n1")],
                                                        8,
                                                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("self_act")], 176]
                                                    ],
                                                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("self_act")], 176, sym("n1")],
                                                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("n2")], 0, sym("self_act")],
                                                    [
                                                        sym("store"),
                                                        sym("i64"),
                                                        [sym("i64->ptr"), sym("n2")],
                                                        8,
                                                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("target")], 176]
                                                    ],
                                                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("target")], 176, sym("n2")],
                                                    [sym("set!"), sym("n1"), 0],
                                                    [sym("set!"), sym("n2"), 0]
                                                ]
                                            ]
                                        ]
                                    ],
                                    [sym("call-void"), "rt_spin_unlock", sym("hi_lk")],
                                    [sym("call-void"), "rt_spin_unlock", sym("lo_lk")],
                                    [sym("if"), [sym("!="), sym("n1"), 0], [sym("call-void"), "rt_w2p_mon_free", sym("n1")]],
                                    [sym("if"), [sym("!="), sym("n2"), 0], [sym("call-void"), "rt_w2p_mon_free", sym("n2")]],
                                    [sym("call-void"), "rt_acr_desc_release", sym("target")],
                                    [sym("if"), [sym("!="), sym("linked"), 0], [sym("ret"), [sym("true")]]]
                                ]
                            ]
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("self_act")], 184], 0],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_acr_otp_deliver_exit_sym", sym("self_act"), sym("raw_pid"), 3],
                        [sym("ret"), [sym("true")]]
                    ],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_msg_noproc"]],
                        [sym("ret"), [None]]
                    ]
                ]
            ]
        ]
    ], [
        sym("routine"),
        "rt_acr_unlink",
        [[sym("target_pid_val"), sym("val")]],
        sym("->"),
        [sym("val")],
        [sym("call-void"), "rt_w1s_chk_cap", 32],
        [
            sym("let"),
            [[sym("wp"), sym("i64"), [sym("val->i64"), sym("target_pid_val")]]],
            [
                sym("if"),
                [
                    sym("or"),
                    [sym("!="), [sym("and"), sym("wp"), 7], 5],
                    [
                        sym("!="),
                        [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wp"), 5]], 0], 248],
                        72
                    ]
                ],
                [
                    sym("progn"),
                    [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_msg_not_pid"]],
                    [sym("ret"), [None]]
                ]
            ],
            [sym("call-void"), "rt_w2p_enter_multicore"],
            [
                sym("let*"),
                [
                    [sym("self_act"), sym("i64"), [sym("call"), "rt_acr_current_actor"]],
                    [
                        sym("raw_pid"),
                        sym("i64"),
                        [
                            sym("load"),
                            sym("i64"),
                            [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("target_pid_val")], 5]],
                            8
                        ]
                    ],
                    [sym("dst_node"), sym("i64"), [sym("shr"), sym("raw_pid"), 32]],
                    [sym("dst_local"), sym("i64"), [sym("and"), sym("raw_pid"), 4294967295]],
                    [
                        sym("my_node"),
                        sym("i64"),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_node_id"]], 0]
                    ]
                ],
                [
                    sym("if"),
                    [sym("or"), [sym("=="), sym("dst_node"), sym("my_node")], [sym("=="), sym("dst_node"), 0]],
                    [
                        sym("let"),
                        [[sym("target"), sym("i64"), [sym("call"), "rt_acr_tbl_lookup", sym("dst_local")]]],
                        [
                            sym("if"),
                            [sym("and"), [sym("!="), sym("target"), 0], [sym("!="), sym("target"), sym("self_act")]],
                            [
                                sym("let*"),
                                [
                                    [
                                        sym("lo"),
                                        sym("i64"),
                                        [sym("if"), [sym("u<"), sym("self_act"), sym("target")], sym("self_act"), sym("target")]
                                    ],
                                    [
                                        sym("hi"),
                                        sym("i64"),
                                        [sym("if"), [sym("u<"), sym("self_act"), sym("target")], sym("target"), sym("self_act")]
                                    ],
                                    [sym("lo_lk"), sym("i64"), [sym("+"), sym("lo"), 64]],
                                    [sym("hi_lk"), sym("i64"), [sym("+"), sym("hi"), 64]]
                                ],
                                [sym("call-void"), "rt_spin_lock", sym("lo_lk")],
                                [sym("call-void"), "rt_spin_lock", sym("hi_lk")],
                                [
                                    sym("let"),
                                    [
                                        [
                                            sym("_r1"),
                                            sym("i64"),
                                            [sym("call"), "rt_acr_otp_link_remove_locked", sym("self_act"), sym("target")]
                                        ],
                                        [
                                            sym("_r2"),
                                            sym("i64"),
                                            [sym("call"), "rt_acr_otp_link_remove_locked", sym("target"), sym("self_act")]
                                        ]
                                    ],
                                    [sym("call-void"), "rt_spin_unlock", sym("hi_lk")],
                                    [sym("call-void"), "rt_spin_unlock", sym("lo_lk")]
                                ]
                            ]
                        ],
                        [sym("if"), [sym("!="), sym("target"), 0], [sym("call-void"), "rt_acr_desc_release", sym("target")]],
                        [
                            sym("if"),
                            [sym("!="), sym("target"), sym("self_act")],
                            [
                                sym("let"),
                                [[sym("mlk"), sym("i64"), [sym("+"), sym("self_act"), 64]], [sym("st"), sym("i64"), 0]],
                                [
                                    sym("while"),
                                    [sym("=="), 1, 1],
                                    [sym("call-void"), "rt_spin_lock", sym("mlk")],
                                    [
                                        sym("set!"),
                                        sym("st"),
                                        [sym("call"), "rt_acr_otp_link_remove_lid_locked", sym("self_act"), sym("dst_local")]
                                    ],
                                    [sym("call-void"), "rt_spin_unlock", sym("mlk")],
                                    [sym("if"), [sym("!="), sym("st"), 2], [sym("break")]],
                                    [sym("sys-void"), sym("sched_yield")]
                                ]
                            ]
                        ]
                    ]
                ],
                [sym("ret"), [sym("true")]]
            ]
        ]
    ], [
        sym("routine"),
        "rt_acr_pid_alive",
        [[sym("target_pid_val"), sym("val")]],
        sym("->"),
        [sym("val")],
        [sym("call-void"), "rt_w1s_chk_cap", 32],
        [
            sym("let"),
            [[sym("wp"), sym("i64"), [sym("val->i64"), sym("target_pid_val")]]],
            [
                sym("if"),
                [
                    sym("or"),
                    [sym("!="), [sym("and"), sym("wp"), 7], 5],
                    [
                        sym("!="),
                        [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wp"), 5]], 0], 248],
                        72
                    ]
                ],
                [
                    sym("progn"),
                    [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_msg_not_pid"]],
                    [sym("ret"), [None]]
                ]
            ],
            [
                sym("let*"),
                [
                    [
                        sym("raw_pid"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wp"), 5]], 8]
                    ],
                    [sym("dst_node"), sym("i64"), [sym("shr"), sym("raw_pid"), 32]],
                    [sym("dst_local"), sym("i64"), [sym("and"), sym("raw_pid"), 4294967295]],
                    [
                        sym("my_node"),
                        sym("i64"),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_node_id"]], 0]
                    ]
                ],
                [
                    sym("if"),
                    [sym("and"), [sym("!="), sym("dst_node"), sym("my_node")], [sym("!="), sym("dst_node"), 0]],
                    [sym("ret"), [sym("true")]]
                ],
                [
                    sym("let"),
                    [[sym("lf"), sym("i64"), [sym("call"), "rt_acr_tbl_alive_lf", sym("dst_local")]]],
                    [
                        sym("if"),
                        [sym(">="), sym("lf"), 0],
                        [sym("ret"), [sym("if"), [sym("!="), sym("lf"), 0], [sym("true")], [None]]]
                    ]
                ],
                [
                    sym("let"),
                    [[sym("target"), sym("i64"), [sym("call"), "rt_acr_tbl_lookup", sym("dst_local")]]],
                    [sym("if"), [sym("=="), sym("target"), 0], [sym("ret"), [None]]],
                    [
                        sym("let"),
                        [[sym("live"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("target")], 88]]],
                        [sym("call-void"), "rt_acr_desc_release", sym("target")],
                        [sym("ret"), [sym("if"), [sym("!="), sym("live"), 0], [sym("true")], [None]]]
                    ]
                ]
            ]
        ]
    ], [
        sym("routine"),
        "rt_acr_trap_exit",
        [[sym("flag_val"), sym("val")]],
        sym("->"),
        [sym("val")],
        [
            sym("let*"),
            [
                [sym("self_act"), sym("i64"), [sym("call"), "rt_acr_current_actor"]],
                [sym("new_f"), sym("i64"), [sym("if"), [sym("=="), [sym("val->i64"), sym("flag_val")], 7], 0, 1]],
                [sym("mlk"), sym("i64"), [sym("+"), sym("self_act"), 64]],
                [sym("prev"), sym("i64"), 0]
            ],
            [sym("call-void"), "rt_spin_lock", sym("mlk")],
            [sym("set!"), sym("prev"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("self_act")], 184]],
            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("self_act")], 184, sym("new_f")],
            [sym("call-void"), "rt_spin_unlock", sym("mlk")],
            [sym("ret"), [sym("if"), [sym("!="), sym("prev"), 0], [sym("true")], [None]]]
        ]
    ]]

# Collect the explicit exit-signal entry point and the reaper propagation hook.
# local
def xa_acr_links_exit_propagation():
    return [[sym("routine"), "rt_acr_exit_signal", [[sym("target_pid_val"), sym("val")], [sym("reason_val"), sym("val")]], sym("->"), [sym("val")], [sym("call-void"), "rt_w1s_chk_cap", 32], [sym("let"), [[sym("wp"), sym("i64"), [sym("val->i64"), sym("target_pid_val")]]], [
        sym("if"),
        [
            sym("or"),
            [sym("!="), [sym("and"), sym("wp"), 7], 5],
            [
                sym("!="),
                [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wp"), 5]], 0], 248],
                72
            ]
        ],
        [
            sym("progn"),
            [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_msg_not_pid"]],
            [sym("ret"), [None]]
        ]
    ], [sym("call-void"), "rt_w2p_enter_multicore"], [
        sym("let*"),
        [
            [sym("pid_keep"), sym("val"), sym("target_pid_val")],
            [sym("reason_keep"), sym("val"), sym("reason_val")],
            [
                sym("kill_sym"),
                sym("val"),
                [sym("call"), "rt_b_string_to_symbol", [sym("data"), "acr_d_sym_kill"]]
            ],
            [
                sym("norm_sym"),
                sym("val"),
                [sym("call"), "rt_b_string_to_symbol", [sym("data"), "acr_d_sym_normal"]]
            ],
            [
                sym("is_kill"),
                sym("i64"),
                [
                    sym("if"),
                    [sym("=="), [sym("val->i64"), sym("reason_keep")], [sym("val->i64"), sym("kill_sym")]],
                    1,
                    0
                ]
            ],
            [
                sym("is_norm"),
                sym("i64"),
                [
                    sym("if"),
                    [sym("=="), [sym("val->i64"), sym("reason_keep")], [sym("val->i64"), sym("norm_sym")]],
                    1,
                    0
                ]
            ],
            [
                sym("raw_pid"),
                sym("i64"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("pid_keep")], 5]], 8]
            ],
            [sym("dst_node"), sym("i64"), [sym("shr"), sym("raw_pid"), 32]],
            [sym("dst_local"), sym("i64"), [sym("and"), sym("raw_pid"), 4294967295]],
            [
                sym("my_node"),
                sym("i64"),
                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_node_id"]], 0]
            ]
        ],
        [
            sym("let"),
            [[sym("self_act"), sym("i64"), [sym("call"), "rt_acr_current_actor"]]],
            [
                sym("if"),
                [sym("and"), [sym("!="), sym("dst_node"), sym("my_node")], [sym("!="), sym("dst_node"), 0]],
                [sym("ret"), [sym("true")]]
            ],
            [
                sym("let"),
                [[sym("target"), sym("i64"), [sym("call"), "rt_acr_tbl_lookup", sym("dst_local")]]],
                [sym("if"), [sym("=="), sym("target"), 0], [sym("ret"), [sym("true")]]],
                [
                    sym("if"),
                    [sym("!="), sym("is_kill"), 0],
                    [
                        sym("progn"),
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym("=="), sym("target"), sym("self_act")],
                                [sym(">="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("target")], 8], 0]
                            ],
                            [
                                sym("progn"),
                                [sym("call-void"), "rt_acr_desc_release", sym("target")],
                                [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_msg_killed"]],
                                [sym("ret"), [sym("true")]]
                            ]
                        ],
                        [sym("call-void"), "rt_acr_otp_force_exit", sym("target")],
                        [sym("call-void"), "rt_acr_desc_release", sym("target")],
                        [sym("ret"), [sym("true")]]
                    ]
                ],
                [
                    sym("let"),
                    [[sym("trap"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("target")], 184]]],
                    [
                        sym("if"),
                        [sym("=="), sym("trap"), 0],
                        [
                            sym("progn"),
                            [
                                sym("if"),
                                [sym("=="), sym("is_norm"), 0],
                                [
                                    sym("progn"),
                                    [
                                        sym("if"),
                                        [
                                            sym("and"),
                                            [sym("=="), sym("target"), sym("self_act")],
                                            [sym(">="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("target")], 8], 0]
                                        ],
                                        [
                                            sym("progn"),
                                            [sym("call-void"), "rt_acr_desc_release", sym("target")],
                                            [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_msg_killed"]],
                                            [sym("ret"), [sym("true")]]
                                        ]
                                    ],
                                    [sym("call-void"), "rt_acr_otp_force_exit", sym("target")]
                                ]
                            ],
                            [sym("call-void"), "rt_acr_desc_release", sym("target")],
                            [sym("ret"), [sym("true")]]
                        ]
                    ]
                ],
                [sym("call-void"), "rt_acr_desc_release", sym("target")],
                [
                    sym("let*"),
                    [
                        [sym("sender_pid"), sym("val"), [sym("call"), "rt_acr_self"]],
                        [
                            sym("exit_sym"),
                            sym("val"),
                            [sym("call"), "rt_b_string_to_symbol", [sym("data"), "acr_d_sym_exit"]]
                        ],
                        [sym("tail1"), sym("val"), [sym("call"), "rt_b_cons", sym("reason_keep"), [None]]],
                        [sym("tail2"), sym("val"), [sym("call"), "rt_b_cons", sym("sender_pid"), sym("tail1")]],
                        [sym("msg_val"), sym("val"), [sym("call"), "rt_b_cons", sym("exit_sym"), sym("tail2")]],
                        [sym("enc"), sym("i64"), [sym("call"), "rt_wire_encode", sym("msg_val"), 256]]
                    ],
                    [
                        sym("if"),
                        [sym("!="), sym("enc"), 0],
                        [
                            sym("let"),
                            [
                                [sym("dst"), sym("i64"), [sym("call"), "rt_acr_tbl_lookup", sym("dst_local")]],
                                [sym("delivered"), sym("i64"), 0]
                            ],
                            [
                                sym("if"),
                                [sym("!="), sym("dst"), 0],
                                [
                                    sym("progn"),
                                    [
                                        sym("if"),
                                        [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("dst")], 184], 0],
                                        [sym("set!"), sym("delivered"), [sym("call"), "rt_acr_deliver_msg", sym("dst"), sym("enc"), 0]],
                                        [
                                            sym("if"),
                                            [sym("=="), sym("is_norm"), 0],
                                            [
                                                sym("if"),
                                                [
                                                    sym("and"),
                                                    [sym("=="), sym("dst"), sym("self_act")],
                                                    [sym(">="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("dst")], 8], 0]
                                                ],
                                                [
                                                    sym("progn"),
                                                    [sym("call-void"), "rt_w2p_msg_free", sym("enc")],
                                                    [sym("set!"), sym("enc"), 0],
                                                    [sym("call-void"), "rt_acr_desc_release", sym("dst")],
                                                    [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_msg_killed"]],
                                                    [sym("ret"), [sym("true")]]
                                                ],
                                                [sym("call-void"), "rt_acr_otp_force_exit", sym("dst")]
                                            ]
                                        ]
                                    ],
                                    [sym("call-void"), "rt_acr_desc_release", sym("dst")]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("and"), [sym("!="), sym("enc"), 0], [sym("<="), sym("delivered"), 0]],
                                [sym("call-void"), "rt_w2p_msg_free", sym("enc")]
                            ]
                        ]
                    ],
                    [sym("ret"), [sym("true")]]
                ]
            ]
        ]
    ]]], [
        sym("routine"),
        "rt_acr_propagate_links",
        [[sym("dying_act"), sym("i64")], [sym("is_err"), sym("i64")]],
        sym("->"),
        None,
        [sym("attrs"), sym("noguard")],
        [
            sym("let"),
            [[sym("mlk"), sym("i64"), [sym("+"), sym("dying_act"), 64]], [sym("links"), sym("i64"), 0]],
            [sym("call-void"), "rt_spin_lock", sym("mlk")],
            [sym("set!"), sym("links"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dying_act")], 176]],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("dying_act")], 176, 0],
            [sym("call-void"), "rt_spin_unlock", sym("mlk")],
            [sym("if"), [sym("=="), sym("links"), 0], [sym("ret")]],
            [
                sym("let*"),
                [
                    [
                        sym("nid"),
                        sym("i64"),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_node_id"]], 0]
                    ],
                    [
                        sym("lid"),
                        sym("i64"),
                        [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dying_act")], 0], 4294967295]
                    ],
                    [sym("raw_pid"), sym("i64"), [sym("or"), [sym("shl"), sym("nid"), 32], sym("lid")]],
                    [sym("cur"), sym("i64"), sym("links")]
                ],
                [
                    sym("while"),
                    [sym("!="), sym("cur"), 0],
                    [
                        sym("let"),
                        [
                            [
                                sym("peer"),
                                sym("i64"),
                                [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0], -2]
                            ],
                            [sym("nxt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 8]]
                        ],
                        [sym("call-void"), "rt_w2p_mon_free", sym("cur")],
                        [
                            sym("if"),
                            [sym("and"), [sym("!="), sym("peer"), 0], [sym("!="), sym("peer"), sym("dying_act")]],
                            [
                                sym("let"),
                                [
                                    [sym("plk"), sym("i64"), [sym("+"), sym("peer"), 64]],
                                    [sym("marked"), sym("i64"), 0],
                                    [sym("palive"), sym("i64"), 0],
                                    [sym("ptrap"), sym("i64"), 0]
                                ],
                                [sym("call-void"), "rt_spin_lock", sym("plk")],
                                [
                                    sym("set!"),
                                    sym("marked"),
                                    [sym("call"), "rt_acr_otp_link_mark_locked", sym("peer"), sym("dying_act")]
                                ],
                                [sym("set!"), sym("palive"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("peer")], 88]],
                                [sym("set!"), sym("ptrap"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("peer")], 184]],
                                [sym("call-void"), "rt_spin_unlock", sym("plk")],
                                [
                                    sym("if"),
                                    [sym("and"), [sym("!="), sym("marked"), 0], [sym("!="), sym("palive"), 0]],
                                    [
                                        sym("if"),
                                        [sym("!="), sym("ptrap"), 0],
                                        [
                                            sym("call-void"),
                                            "rt_acr_otp_deliver_exit_sym",
                                            sym("peer"),
                                            sym("raw_pid"),
                                            [sym("if"), [sym("=="), sym("is_err"), 0], 0, 1]
                                        ],
                                        [sym("if"), [sym("!="), sym("is_err"), 0], [sym("call-void"), "rt_acr_otp_force_exit", sym("peer")]]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("!="), sym("marked"), 0],
                                    [
                                        sym("progn"),
                                        [sym("call-void"), "rt_spin_lock", sym("plk")],
                                        [
                                            sym("let"),
                                            [
                                                [
                                                    sym("_r"),
                                                    sym("i64"),
                                                    [sym("call"), "rt_acr_otp_link_unmark_locked", sym("peer"), sym("dying_act")]
                                                ]
                                            ],
                                            [sym("call-void"), "rt_spin_unlock", sym("plk")]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        [sym("call-void"), "rt_acr_desc_release", sym("peer")],
                        [sym("set!"), sym("cur"), sym("nxt")]
                    ]
                ]
            ]
        ]
    ]]

# Collect connection lifecycle and outgoing remote-monitor bookkeeping routines.
# local
def xa_acr_links_remote_monitor_nodes():
    return [
        [
            sym("routine"),
            "rt_acr_conn_alloc",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("lk"), sym("i64"), [sym("sym-addr"), "acr_conn_fl_lock"]],
                    [sym("fl"), sym("i64"), [sym("sym-addr"), "acr_conn_fl_head"]],
                    [sym("n"), sym("i64"), 0]
                ],
                [sym("call-void"), "rt_spin_lock", sym("lk")],
                [sym("set!"), sym("n"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("fl")], 0]],
                [
                    sym("if"),
                    [sym("!="), sym("n"), 0],
                    [
                        sym("store"),
                        sym("i64"),
                        [sym("i64->ptr"), sym("fl")],
                        0,
                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("n")], 0]
                    ]
                ],
                [sym("call-void"), "rt_spin_unlock", sym("lk")],
                [
                    sym("if"),
                    [sym("=="), sym("n"), 0],
                    [sym("set!"), sym("n"), [sym("call"), "rt_perm_alloc_try", 48]]
                ],
                [
                    sym("if"),
                    [sym("!="), sym("n"), 0],
                    [
                        sym("let"),
                        [[sym("np"), sym("ptr"), [sym("i64->ptr"), sym("n")]]],
                        [sym("store"), sym("i64"), sym("np"), 0, 0],
                        [sym("store-rel"), sym("i64"), sym("np"), 8, -1],
                        [sym("store-rel"), sym("i64"), sym("np"), 16, 1],
                        [sym("store"), sym("i64"), sym("np"), 24, -1],
                        [sym("store"), sym("i64"), sym("np"), 32, 0],
                        [sym("store"), sym("i64"), sym("np"), 40, 0]
                    ]
                ],
                [sym("ret"), sym("n")]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_conn_release",
            [[sym("conn"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [sym("if"), [sym("=="), sym("conn"), 0], [sym("ret")]],
            [
                sym("let"),
                [[sym("prev"), sym("i64"), [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("conn")], 16, -1]]],
                [
                    sym("if"),
                    [sym("=="), sym("prev"), 1],
                    [
                        sym("let"),
                        [
                            [sym("lk"), sym("i64"), [sym("sym-addr"), "acr_conn_fl_lock"]],
                            [sym("fl"), sym("i64"), [sym("sym-addr"), "acr_conn_fl_head"]]
                        ],
                        [sym("call-void"), "rt_spin_lock", sym("lk")],
                        [
                            sym("store"),
                            sym("i64"),
                            [sym("i64->ptr"), sym("conn")],
                            0,
                            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("fl")], 0]
                        ],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("fl")], 0, sym("conn")],
                        [sym("call-void"), "rt_spin_unlock", sym("lk")]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_conn_close",
            [[sym("conn"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [sym("if"), [sym("=="), sym("conn"), 0], [sym("ret")]],
            [
                sym("let"),
                [[sym("old_fd"), sym("i64"), -1]],
                [sym("call-void"), "rt_spin_lock", sym("conn")],
                [sym("set!"), sym("old_fd"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("conn")], 8]],
                [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("conn")], 8, -1],
                [sym("call-void"), "rt_spin_unlock", sym("conn")],
                [sym("if"), [sym(">="), sym("old_fd"), 0], [sym("sys-void"), sym("close"), sym("old_fd")]]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_rmon_alloc",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("lk"), sym("i64"), [sym("sym-addr"), "acr_rmon_fl_lock"]],
                    [sym("fl"), sym("i64"), [sym("sym-addr"), "acr_rmon_fl_head"]],
                    [sym("n"), sym("i64"), 0]
                ],
                [sym("call-void"), "rt_spin_lock", sym("lk")],
                [sym("set!"), sym("n"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("fl")], 0]],
                [
                    sym("if"),
                    [sym("!="), sym("n"), 0],
                    [
                        sym("store"),
                        sym("i64"),
                        [sym("i64->ptr"), sym("fl")],
                        0,
                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("n")], 0]
                    ]
                ],
                [sym("call-void"), "rt_spin_unlock", sym("lk")],
                [
                    sym("if"),
                    [sym("=="), sym("n"), 0],
                    [sym("set!"), sym("n"), [sym("call"), "rt_perm_alloc_try", 64]]
                ],
                [sym("ret"), sym("n")]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_rmon_free",
            [[sym("n"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [sym("if"), [sym("=="), sym("n"), 0], [sym("ret")]],
            [
                sym("let"),
                [
                    [sym("lk"), sym("i64"), [sym("sym-addr"), "acr_rmon_fl_lock"]],
                    [sym("fl"), sym("i64"), [sym("sym-addr"), "acr_rmon_fl_head"]]
                ],
                [sym("call-void"), "rt_spin_lock", sym("lk")],
                [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), sym("n")],
                    0,
                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("fl")], 0]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("fl")], 0, sym("n")],
                [sym("call-void"), "rt_spin_unlock", sym("lk")]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_rmon_add",
            [
                [sym("ref"), sym("i64")],
                [sym("watcher_node"), sym("i64")],
                [sym("watcher_lid"), sym("i64")],
                [sym("remote_pid"), sym("i64")],
                [sym("target_node"), sym("i64")],
                [sym("conn_gen"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("n"), sym("i64"), [sym("call"), "rt_acr_rmon_alloc"]]],
                [sym("if"), [sym("=="), sym("n"), 0], [sym("ret"), 0]],
                [
                    sym("let"),
                    [
                        [sym("lk"), sym("i64"), [sym("sym-addr"), "acr_rmon_lock"]],
                        [sym("hd"), sym("i64"), [sym("sym-addr"), "acr_rmon_head"]]
                    ],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("n")], 8, sym("ref")],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("n")], 16, sym("watcher_lid")],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("n")], 24, sym("remote_pid")],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("n")], 32, sym("target_node")],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("n")], 40, sym("conn_gen")],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("n")], 48, sym("watcher_node")],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("n")], 56, 0],
                    [sym("call-void"), "rt_spin_lock", sym("lk")],
                    [
                        sym("store"),
                        sym("i64"),
                        [sym("i64->ptr"), sym("n")],
                        0,
                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("hd")], 0]
                    ],
                    [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("hd")], 0, sym("n")],
                    [sym("call-void"), "rt_spin_unlock", sym("lk")],
                    [sym("ret"), 1]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_rmon_take_node",
            [[sym("ref"), sym("i64")], [sym("req_owner"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("lk"), sym("i64"), [sym("sym-addr"), "acr_rmon_lock"]],
                    [sym("hd"), sym("i64"), [sym("sym-addr"), "acr_rmon_head"]],
                    [sym("node"), sym("i64"), 0]
                ],
                [sym("call-void"), "rt_spin_lock", sym("lk")],
                [
                    sym("let"),
                    [
                        [sym("cur"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("hd")], 0]],
                        [sym("prev"), sym("i64"), 0]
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
                                    sym("and"),
                                    [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 8], sym("ref")],
                                    [
                                        sym("or"),
                                        [sym("=="), sym("req_owner"), 0],
                                        [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 16], sym("req_owner")]
                                    ]
                                ],
                                [
                                    sym("progn"),
                                    [
                                        sym("if"),
                                        [sym("=="), sym("prev"), 0],
                                        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("hd")], 0, sym("nxt")],
                                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("prev")], 0, sym("nxt")]
                                    ],
                                    [sym("set!"), sym("node"), sym("cur")],
                                    [sym("break")]
                                ]
                            ],
                            [sym("set!"), sym("prev"), sym("cur")],
                            [sym("set!"), sym("cur"), sym("nxt")]
                        ]
                    ]
                ],
                [sym("call-void"), "rt_spin_unlock", sym("lk")],
                [sym("ret"), sym("node")]
            ]
        ]
    ]

# Collect the encoding and authenticated delivery routines for remote DOWN messages.
# local
def xa_acr_links_remote_monitor_delivery():
    return [
        [
            sym("routine"),
            "rt_acr_deliver_rmon_down",
            [
                [sym("dst_act"), sym("i64")],
                [sym("ref"), sym("i64")],
                [sym("remote_pid"), sym("i64")],
                [sym("reason_code"), sym("i64")]
            ],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("enc"), sym("i64"), [sym("call"), "rt_w2p_msg_alloc", 0]]],
                [sym("if"), [sym("=="), sym("enc"), 0], [sym("ret")]],
                [
                    sym("let"),
                    [
                        [sym("p"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("enc"), 24]]],
                        [sym("plen"), sym("i64"), 44]
                    ],
                    [sym("store"), sym("i8"), sym("p"), 0, [sym("trunc"), sym("i8"), 5]],
                    [sym("store"), sym("i8"), sym("p"), 1, [sym("trunc"), sym("i8"), 4]],
                    [sym("store"), sym("i32"), sym("p"), 2, [sym("trunc"), sym("i32"), 5]],
                    [sym("store"), sym("i8"), sym("p"), 6, [sym("trunc"), sym("i8"), 58]],
                    [sym("store"), sym("i8"), sym("p"), 7, [sym("trunc"), sym("i8"), 100]],
                    [sym("store"), sym("i8"), sym("p"), 8, [sym("trunc"), sym("i8"), 111]],
                    [sym("store"), sym("i8"), sym("p"), 9, [sym("trunc"), sym("i8"), 119]],
                    [sym("store"), sym("i8"), sym("p"), 10, [sym("trunc"), sym("i8"), 110]],
                    [sym("store"), sym("i8"), sym("p"), 11, [sym("trunc"), sym("i8"), 5]],
                    [sym("store"), sym("i8"), sym("p"), 12, [sym("trunc"), sym("i8"), 1]],
                    [sym("store"), sym("i64"), sym("p"), 13, sym("ref")],
                    [sym("store"), sym("i8"), sym("p"), 21, [sym("trunc"), sym("i8"), 5]],
                    [sym("store"), sym("i8"), sym("p"), 22, [sym("trunc"), sym("i8"), 8]],
                    [sym("store"), sym("i64"), sym("p"), 23, sym("remote_pid")],
                    [sym("store"), sym("i8"), sym("p"), 31, [sym("trunc"), sym("i8"), 5]],
                    [sym("store"), sym("i8"), sym("p"), 32, [sym("trunc"), sym("i8"), 4]],
                    [
                        sym("if"),
                        [sym("=="), sym("reason_code"), 0],
                        [
                            sym("progn"),
                            [sym("store"), sym("i32"), sym("p"), 33, [sym("trunc"), sym("i32"), 6]],
                            [sym("store"), sym("i8"), sym("p"), 37, [sym("trunc"), sym("i8"), 110]],
                            [sym("store"), sym("i8"), sym("p"), 38, [sym("trunc"), sym("i8"), 111]],
                            [sym("store"), sym("i8"), sym("p"), 39, [sym("trunc"), sym("i8"), 114]],
                            [sym("store"), sym("i8"), sym("p"), 40, [sym("trunc"), sym("i8"), 109]],
                            [sym("store"), sym("i8"), sym("p"), 41, [sym("trunc"), sym("i8"), 97]],
                            [sym("store"), sym("i8"), sym("p"), 42, [sym("trunc"), sym("i8"), 108]],
                            [sym("store"), sym("i8"), sym("p"), 43, [sym("trunc"), sym("i8"), 0]],
                            [sym("set!"), sym("plen"), 44]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("reason_code"), 1],
                            [
                                sym("progn"),
                                [sym("store"), sym("i32"), sym("p"), 33, [sym("trunc"), sym("i32"), 5]],
                                [sym("store"), sym("i8"), sym("p"), 37, [sym("trunc"), sym("i8"), 101]],
                                [sym("store"), sym("i8"), sym("p"), 38, [sym("trunc"), sym("i8"), 114]],
                                [sym("store"), sym("i8"), sym("p"), 39, [sym("trunc"), sym("i8"), 114]],
                                [sym("store"), sym("i8"), sym("p"), 40, [sym("trunc"), sym("i8"), 111]],
                                [sym("store"), sym("i8"), sym("p"), 41, [sym("trunc"), sym("i8"), 114]],
                                [sym("store"), sym("i8"), sym("p"), 42, [sym("trunc"), sym("i8"), 0]],
                                [sym("set!"), sym("plen"), 43]
                            ],
                            [
                                sym("if"),
                                [sym("=="), sym("reason_code"), 2],
                                [
                                    sym("progn"),
                                    [sym("store"), sym("i32"), sym("p"), 33, [sym("trunc"), sym("i32"), 6]],
                                    [sym("store"), sym("i8"), sym("p"), 37, [sym("trunc"), sym("i8"), 110]],
                                    [sym("store"), sym("i8"), sym("p"), 38, [sym("trunc"), sym("i8"), 111]],
                                    [sym("store"), sym("i8"), sym("p"), 39, [sym("trunc"), sym("i8"), 112]],
                                    [sym("store"), sym("i8"), sym("p"), 40, [sym("trunc"), sym("i8"), 114]],
                                    [sym("store"), sym("i8"), sym("p"), 41, [sym("trunc"), sym("i8"), 111]],
                                    [sym("store"), sym("i8"), sym("p"), 42, [sym("trunc"), sym("i8"), 99]],
                                    [sym("store"), sym("i8"), sym("p"), 43, [sym("trunc"), sym("i8"), 0]],
                                    [sym("set!"), sym("plen"), 44]
                                ],
                                [
                                    sym("progn"),
                                    [sym("store"), sym("i32"), sym("p"), 33, [sym("trunc"), sym("i32"), 13]],
                                    [sym("store"), sym("i8"), sym("p"), 37, [sym("trunc"), sym("i8"), 58]],
                                    [sym("store"), sym("i8"), sym("p"), 38, [sym("trunc"), sym("i8"), 110]],
                                    [sym("store"), sym("i8"), sym("p"), 39, [sym("trunc"), sym("i8"), 111]],
                                    [sym("store"), sym("i8"), sym("p"), 40, [sym("trunc"), sym("i8"), 99]],
                                    [sym("store"), sym("i8"), sym("p"), 41, [sym("trunc"), sym("i8"), 111]],
                                    [sym("store"), sym("i8"), sym("p"), 42, [sym("trunc"), sym("i8"), 110]],
                                    [sym("store"), sym("i8"), sym("p"), 43, [sym("trunc"), sym("i8"), 110]],
                                    [sym("store"), sym("i8"), sym("p"), 44, [sym("trunc"), sym("i8"), 101]],
                                    [sym("store"), sym("i8"), sym("p"), 45, [sym("trunc"), sym("i8"), 99]],
                                    [sym("store"), sym("i8"), sym("p"), 46, [sym("trunc"), sym("i8"), 116]],
                                    [sym("store"), sym("i8"), sym("p"), 47, [sym("trunc"), sym("i8"), 105]],
                                    [sym("store"), sym("i8"), sym("p"), 48, [sym("trunc"), sym("i8"), 111]],
                                    [sym("store"), sym("i8"), sym("p"), 49, [sym("trunc"), sym("i8"), 110]],
                                    [sym("store"), sym("i8"), sym("p"), 50, [sym("trunc"), sym("i8"), 0]],
                                    [sym("set!"), sym("plen"), 51]
                                ]
                            ]
                        ]
                    ],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("enc")], 16, sym("plen")],
                    [
                        sym("if"),
                        [sym("<="), [sym("call"), "rt_acr_deliver_msg", sym("dst_act"), sym("enc"), 0], 0],
                        [sym("call-void"), "rt_w2p_msg_free", sym("enc")]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_rmon_handle_down",
            [
                [sym("peer_node"), sym("i64")],
                [sym("conn_gen"), sym("i64")],
                [sym("ref"), sym("i64")],
                [sym("remote_pid"), sym("i64")],
                [sym("reason_code"), sym("i64")]
            ],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [
                    sym("or"),
                    [sym("<"), sym("reason_code"), 0],
                    [sym(">"), sym("reason_code"), 3],
                    [sym("!="), [sym("shr"), sym("remote_pid"), 32], sym("peer_node")]
                ],
                [sym("ret")]
            ],
            [
                sym("let"),
                [
                    [sym("lk"), sym("i64"), [sym("sym-addr"), "acr_rmon_lock"]],
                    [sym("hd"), sym("i64"), [sym("sym-addr"), "acr_rmon_head"]],
                    [sym("wl"), sym("i64"), 0],
                    [sym("node"), sym("i64"), 0]
                ],
                [sym("call-void"), "rt_spin_lock", sym("lk")],
                [
                    sym("let"),
                    [
                        [sym("cur"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("hd")], 0]],
                        [sym("prev"), sym("i64"), 0]
                    ],
                    [
                        sym("while"),
                        [sym("!="), sym("cur"), 0],
                        [
                            sym("let"),
                            [
                                [sym("nxt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0]],
                                [sym("cp"), sym("ptr"), [sym("i64->ptr"), sym("cur")]]
                            ],
                            [
                                sym("if"),
                                [
                                    sym("and"),
                                    [sym("=="), [sym("load"), sym("i64"), sym("cp"), 8], sym("ref")],
                                    [sym("=="), [sym("load"), sym("i64"), sym("cp"), 24], sym("remote_pid")],
                                    [sym("=="), [sym("load"), sym("i64"), sym("cp"), 32], sym("peer_node")],
                                    [sym("=="), [sym("load"), sym("i64"), sym("cp"), 40], sym("conn_gen")]
                                ],
                                [
                                    sym("progn"),
                                    [
                                        sym("if"),
                                        [sym("=="), sym("prev"), 0],
                                        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("hd")], 0, sym("nxt")],
                                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("prev")], 0, sym("nxt")]
                                    ],
                                    [sym("set!"), sym("wl"), [sym("load"), sym("i64"), sym("cp"), 16]],
                                    [sym("set!"), sym("node"), sym("cur")],
                                    [sym("break")]
                                ]
                            ],
                            [sym("set!"), sym("prev"), sym("cur")],
                            [sym("set!"), sym("cur"), sym("nxt")]
                        ]
                    ]
                ],
                [sym("call-void"), "rt_spin_unlock", sym("lk")],
                [
                    sym("if"),
                    [sym("!="), sym("node"), 0],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_acr_rmon_free", sym("node")],
                        [
                            sym("let"),
                            [[sym("wact"), sym("i64"), [sym("call"), "rt_acr_tbl_lookup", sym("wl")]]],
                            [
                                sym("if"),
                                [sym("!="), sym("wact"), 0],
                                [
                                    sym("progn"),
                                    [
                                        sym("call-void"),
                                        "rt_acr_deliver_rmon_down",
                                        sym("wact"),
                                        sym("ref"),
                                        sym("remote_pid"),
                                        sym("reason_code")
                                    ],
                                    [sym("call-void"), "rt_acr_desc_release", sym("wact")]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Collect generation-scoped remote-monitor cleanup and incoming watcher allocation.
# local
def xa_acr_links_remote_monitor_cleanup():
    return [
        [
            sym("routine"),
            "rt_acr_rmon_flush_node_gen",
            [[sym("peer_node"), sym("i64")], [sym("conn_gen"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [
                    sym("=="),
                    [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_rmon_head"]], 0],
                    0
                ],
                [sym("ret")]
            ],
            [
                sym("let"),
                [
                    [sym("lk"), sym("i64"), [sym("sym-addr"), "acr_rmon_lock"]],
                    [sym("hd"), sym("i64"), [sym("sym-addr"), "acr_rmon_head"]],
                    [sym("detached"), sym("i64"), 0]
                ],
                [sym("call-void"), "rt_spin_lock", sym("lk")],
                [
                    sym("let"),
                    [
                        [sym("cur"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("hd")], 0]],
                        [sym("prev"), sym("i64"), 0]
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
                                    sym("and"),
                                    [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 32], sym("peer_node")],
                                    [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 40], sym("conn_gen")]
                                ],
                                [
                                    sym("progn"),
                                    [
                                        sym("if"),
                                        [sym("=="), sym("prev"), 0],
                                        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("hd")], 0, sym("nxt")],
                                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("prev")], 0, sym("nxt")]
                                    ],
                                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0, sym("detached")],
                                    [sym("set!"), sym("detached"), sym("cur")]
                                ],
                                [sym("set!"), sym("prev"), sym("cur")]
                            ],
                            [sym("set!"), sym("cur"), sym("nxt")]
                        ]
                    ]
                ],
                [sym("call-void"), "rt_spin_unlock", sym("lk")],
                [
                    sym("let"),
                    [[sym("c"), sym("i64"), sym("detached")]],
                    [
                        sym("while"),
                        [sym("!="), sym("c"), 0],
                        [
                            sym("let"),
                            [
                                [sym("nxt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("c")], 0]],
                                [sym("ref"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("c")], 8]],
                                [sym("wl"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("c")], 16]],
                                [sym("rp"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("c")], 24]]
                            ],
                            [sym("call-void"), "rt_acr_rmon_free", sym("c")],
                            [
                                sym("let"),
                                [[sym("wact"), sym("i64"), [sym("call"), "rt_acr_tbl_lookup", sym("wl")]]],
                                [
                                    sym("if"),
                                    [sym("!="), sym("wact"), 0],
                                    [
                                        sym("progn"),
                                        [sym("call-void"), "rt_acr_deliver_rmon_down", sym("wact"), sym("ref"), sym("rp"), 3],
                                        [sym("call-void"), "rt_acr_desc_release", sym("wact")]
                                    ]
                                ]
                            ],
                            [sym("set!"), sym("c"), sym("nxt")]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_rmon_purge_watcher",
            [[sym("watcher_lid"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("lk"), sym("i64"), [sym("sym-addr"), "acr_rmon_lock"]],
                    [sym("hd"), sym("i64"), [sym("sym-addr"), "acr_rmon_head"]],
                    [sym("detached"), sym("i64"), 0]
                ],
                [sym("call-void"), "rt_spin_lock", sym("lk")],
                [
                    sym("let"),
                    [
                        [sym("cur"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("hd")], 0]],
                        [sym("prev"), sym("i64"), 0]
                    ],
                    [
                        sym("while"),
                        [sym("!="), sym("cur"), 0],
                        [
                            sym("let"),
                            [[sym("nxt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0]]],
                            [
                                sym("if"),
                                [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 16], sym("watcher_lid")],
                                [
                                    sym("progn"),
                                    [
                                        sym("if"),
                                        [sym("=="), sym("prev"), 0],
                                        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("hd")], 0, sym("nxt")],
                                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("prev")], 0, sym("nxt")]
                                    ],
                                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0, sym("detached")],
                                    [sym("set!"), sym("detached"), sym("cur")]
                                ],
                                [sym("set!"), sym("prev"), sym("cur")]
                            ],
                            [sym("set!"), sym("cur"), sym("nxt")]
                        ]
                    ]
                ],
                [sym("call-void"), "rt_spin_unlock", sym("lk")],
                [
                    sym("let"),
                    [[sym("c"), sym("i64"), sym("detached")]],
                    [
                        sym("while"),
                        [sym("!="), sym("c"), 0],
                        [
                            sym("let*"),
                            [
                                [sym("cp"), sym("ptr"), [sym("i64->ptr"), sym("c")]],
                                [sym("nxt"), sym("i64"), [sym("load"), sym("i64"), sym("cp"), 0]],
                                [sym("ref"), sym("i64"), [sym("load"), sym("i64"), sym("cp"), 8]],
                                [sym("rp"), sym("i64"), [sym("load"), sym("i64"), sym("cp"), 24]],
                                [sym("tn"), sym("i64"), [sym("load"), sym("i64"), sym("cp"), 32]],
                                [sym("cgen"), sym("i64"), [sym("load"), sym("i64"), sym("cp"), 40]],
                                [sym("wn"), sym("i64"), [sym("load"), sym("i64"), sym("cp"), 48]]
                            ],
                            [sym("call-void"), "rt_acr_rmon_free", sym("c")],
                            [
                                sym("call-void"),
                                "rt_acr_node_send_demon_async",
                                sym("rp"),
                                sym("tn"),
                                sym("wn"),
                                sym("watcher_lid"),
                                sym("ref"),
                                sym("cgen")
                            ],
                            [sym("set!"), sym("c"), sym("nxt")]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_rwatch_alloc",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("lk"), sym("i64"), [sym("sym-addr"), "acr_rwatch_fl_lock"]],
                    [sym("fl"), sym("i64"), [sym("sym-addr"), "acr_rwatch_fl_head"]],
                    [sym("n"), sym("i64"), 0]
                ],
                [sym("call-void"), "rt_spin_lock", sym("lk")],
                [sym("set!"), sym("n"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("fl")], 0]],
                [
                    sym("if"),
                    [sym("!="), sym("n"), 0],
                    [
                        sym("store"),
                        sym("i64"),
                        [sym("i64->ptr"), sym("fl")],
                        0,
                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("n")], 0]
                    ]
                ],
                [sym("call-void"), "rt_spin_unlock", sym("lk")],
                [
                    sym("if"),
                    [sym("=="), sym("n"), 0],
                    [sym("set!"), sym("n"), [sym("call"), "rt_perm_alloc_try", 64]]
                ],
                [sym("ret"), sym("n")]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_rwatch_free",
            [[sym("n"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [sym("if"), [sym("=="), sym("n"), 0], [sym("ret")]],
            [
                sym("let"),
                [
                    [sym("lk"), sym("i64"), [sym("sym-addr"), "acr_rwatch_fl_lock"]],
                    [sym("fl"), sym("i64"), [sym("sym-addr"), "acr_rwatch_fl_head"]]
                ],
                [sym("call-void"), "rt_spin_lock", sym("lk")],
                [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), sym("n")],
                    0,
                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("fl")], 0]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("fl")], 0, sym("n")],
                [sym("call-void"), "rt_spin_unlock", sym("lk")]
            ]
        ]
    ]

# Collect the operations that attach, remove and purge incoming watchers.
# local
def xa_acr_links_remote_watcher_registry():
    return [
        [
            sym("routine"),
            "rt_acr_rwatch_attach",
            [
                [sym("target_lid"), sym("i64")],
                [sym("remote_pid"), sym("i64")],
                [sym("watcher_node"), sym("i64")],
                [sym("watcher_lid"), sym("i64")],
                [sym("ref"), sym("i64")],
                [sym("conn"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("if"), [sym("=="), sym("conn"), 0], [sym("ret"), -1]],
            [
                sym("let"),
                [[sym("target"), sym("i64"), [sym("call"), "rt_acr_tbl_lookup", sym("target_lid")]]],
                [sym("if"), [sym("=="), sym("target"), 0], [sym("ret"), 0]],
                [
                    sym("let"),
                    [[sym("rn"), sym("i64"), [sym("call"), "rt_acr_rwatch_alloc"]]],
                    [
                        sym("if"),
                        [sym("=="), sym("rn"), 0],
                        [sym("progn"), [sym("call-void"), "rt_acr_desc_release", sym("target")], [sym("ret"), -1]]
                    ],
                    [
                        sym("let"),
                        [[sym("mlk"), sym("i64"), [sym("+"), sym("target"), 64]], [sym("status"), sym("i64"), 0]],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("rn")], 8, sym("target_lid")],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("rn")], 16, sym("remote_pid")],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("rn")], 24, sym("watcher_node")],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("rn")], 32, sym("watcher_lid")],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("rn")], 40, sym("ref")],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("rn")], 48, sym("conn")],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("rn")], 56, 0],
                        [sym("call-void"), "rt_spin_lock", sym("mlk")],
                        [
                            sym("if"),
                            [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("target")], 88], 0],
                            [
                                sym("let"),
                                [
                                    [sym("rlk"), sym("i64"), [sym("sym-addr"), "acr_rwatch_lock"]],
                                    [sym("rhd"), sym("i64"), [sym("sym-addr"), "acr_rwatch_head"]],
                                    [sym("dup"), sym("i64"), 0]
                                ],
                                [sym("call-void"), "rt_spin_lock", sym("rlk")],
                                [
                                    sym("let"),
                                    [[sym("cur"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rhd")], 0]]],
                                    [
                                        sym("while"),
                                        [sym("!="), sym("cur"), 0],
                                        [
                                            sym("let"),
                                            [[sym("cp"), sym("ptr"), [sym("i64->ptr"), sym("cur")]]],
                                            [
                                                sym("if"),
                                                [
                                                    sym("and"),
                                                    [sym("=="), [sym("load"), sym("i64"), sym("cp"), 24], sym("watcher_node")],
                                                    [sym("=="), [sym("load"), sym("i64"), sym("cp"), 32], sym("watcher_lid")],
                                                    [sym("=="), [sym("load"), sym("i64"), sym("cp"), 40], sym("ref")]
                                                ],
                                                [sym("progn"), [sym("set!"), sym("dup"), 1], [sym("break")]]
                                            ]
                                        ],
                                        [sym("set!"), sym("cur"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0]]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("!="), sym("dup"), 0],
                                    [sym("set!"), sym("status"), 2],
                                    [
                                        sym("let"),
                                        [
                                            [
                                                sym("gcnt"),
                                                sym("i64"),
                                                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_rwatch_cnt"]], 0]
                                            ],
                                            [sym("ccnt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("conn")], 32]]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("or"), [sym(">="), sym("ccnt"), 4096], [sym(">="), sym("gcnt"), 16384]],
                                            [sym("set!"), sym("status"), -1],
                                            [
                                                sym("progn"),
                                                [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("conn")], 16, 1],
                                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("conn")], 32, [sym("+"), sym("ccnt"), 1]],
                                                [
                                                    sym("store"),
                                                    sym("i64"),
                                                    [sym("i64->ptr"), sym("rn")],
                                                    0,
                                                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rhd")], 0]
                                                ],
                                                [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("rhd")], 0, sym("rn")],
                                                [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_rwatch_cnt"]], 0, 1],
                                                [sym("set!"), sym("status"), 1]
                                            ]
                                        ]
                                    ]
                                ],
                                [sym("call-void"), "rt_spin_unlock", sym("rlk")]
                            ]
                        ],
                        [sym("call-void"), "rt_spin_unlock", sym("mlk")],
                        [sym("call-void"), "rt_acr_desc_release", sym("target")],
                        [sym("if"), [sym("!="), sym("status"), 1], [sym("call-void"), "rt_acr_rwatch_free", sym("rn")]],
                        [sym("ret"), sym("status")]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_rwatch_remove",
            [
                [sym("conn"), sym("i64")],
                [sym("target_lid"), sym("i64")],
                [sym("watcher_node"), sym("i64")],
                [sym("watcher_lid"), sym("i64")],
                [sym("ref"), sym("i64")]
            ],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [
                    sym("or"),
                    [sym("=="), sym("conn"), 0],
                    [
                        sym("=="),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_rwatch_cnt"]], 0],
                        0
                    ]
                ],
                [sym("ret")]
            ],
            [
                sym("let"),
                [
                    [sym("rlk"), sym("i64"), [sym("sym-addr"), "acr_rwatch_lock"]],
                    [sym("rhd"), sym("i64"), [sym("sym-addr"), "acr_rwatch_head"]],
                    [sym("found"), sym("i64"), 0]
                ],
                [sym("call-void"), "rt_spin_lock", sym("rlk")],
                [
                    sym("let"),
                    [
                        [sym("cur"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rhd")], 0]],
                        [sym("prev"), sym("i64"), 0]
                    ],
                    [
                        sym("while"),
                        [sym("!="), sym("cur"), 0],
                        [
                            sym("let"),
                            [
                                [sym("nxt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0]],
                                [sym("cp"), sym("ptr"), [sym("i64->ptr"), sym("cur")]]
                            ],
                            [
                                sym("if"),
                                [
                                    sym("and"),
                                    [sym("=="), [sym("load"), sym("i64"), sym("cp"), 48], sym("conn")],
                                    [sym("=="), [sym("load"), sym("i64"), sym("cp"), 8], sym("target_lid")],
                                    [sym("=="), [sym("load"), sym("i64"), sym("cp"), 24], sym("watcher_node")],
                                    [sym("=="), [sym("load"), sym("i64"), sym("cp"), 32], sym("watcher_lid")],
                                    [sym("=="), [sym("load"), sym("i64"), sym("cp"), 40], sym("ref")]
                                ],
                                [
                                    sym("progn"),
                                    [
                                        sym("if"),
                                        [sym("=="), sym("prev"), 0],
                                        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("rhd")], 0, sym("nxt")],
                                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("prev")], 0, sym("nxt")]
                                    ],
                                    [
                                        sym("store"),
                                        sym("i64"),
                                        [sym("i64->ptr"), sym("conn")],
                                        32,
                                        [sym("-"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("conn")], 32], 1]
                                    ],
                                    [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_rwatch_cnt"]], 0, -1],
                                    [sym("set!"), sym("found"), sym("cur")],
                                    [sym("break")]
                                ]
                            ],
                            [sym("set!"), sym("prev"), sym("cur")],
                            [sym("set!"), sym("cur"), sym("nxt")]
                        ]
                    ]
                ],
                [sym("call-void"), "rt_spin_unlock", sym("rlk")],
                [
                    sym("if"),
                    [sym("!="), sym("found"), 0],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_acr_rwatch_free", sym("found")],
                        [sym("call-void"), "rt_acr_conn_release", sym("conn")]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_rwatch_purge_conn",
            [[sym("conn"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [
                    sym("or"),
                    [sym("=="), sym("conn"), 0],
                    [
                        sym("=="),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_rwatch_cnt"]], 0],
                        0
                    ]
                ],
                [sym("ret")]
            ],
            [
                sym("let"),
                [
                    [sym("rlk"), sym("i64"), [sym("sym-addr"), "acr_rwatch_lock"]],
                    [sym("rhd"), sym("i64"), [sym("sym-addr"), "acr_rwatch_head"]],
                    [sym("detached"), sym("i64"), 0],
                    [sym("removed"), sym("i64"), 0]
                ],
                [sym("call-void"), "rt_spin_lock", sym("rlk")],
                [
                    sym("let"),
                    [
                        [sym("cur"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rhd")], 0]],
                        [sym("prev"), sym("i64"), 0]
                    ],
                    [
                        sym("while"),
                        [sym("!="), sym("cur"), 0],
                        [
                            sym("let"),
                            [[sym("nxt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0]]],
                            [
                                sym("if"),
                                [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 48], sym("conn")],
                                [
                                    sym("progn"),
                                    [
                                        sym("if"),
                                        [sym("=="), sym("prev"), 0],
                                        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("rhd")], 0, sym("nxt")],
                                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("prev")], 0, sym("nxt")]
                                    ],
                                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0, sym("detached")],
                                    [sym("set!"), sym("detached"), sym("cur")],
                                    [sym("set!"), sym("removed"), [sym("+"), sym("removed"), 1]]
                                ],
                                [sym("set!"), sym("prev"), sym("cur")]
                            ],
                            [sym("set!"), sym("cur"), sym("nxt")]
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [sym(">"), sym("removed"), 0],
                    [
                        sym("progn"),
                        [
                            sym("store"),
                            sym("i64"),
                            [sym("i64->ptr"), sym("conn")],
                            32,
                            [sym("-"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("conn")], 32], sym("removed")]
                        ],
                        [
                            sym("xadd"),
                            sym("i64"),
                            [sym("i64->ptr"), [sym("sym-addr"), "acr_rwatch_cnt"]],
                            0,
                            [sym("-"), 0, sym("removed")]
                        ]
                    ]
                ],
                [sym("call-void"), "rt_spin_unlock", sym("rlk")],
                [
                    sym("let"),
                    [[sym("c"), sym("i64"), sym("detached")]],
                    [
                        sym("while"),
                        [sym("!="), sym("c"), 0],
                        [
                            sym("let"),
                            [[sym("nxt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("c")], 0]]],
                            [sym("call-void"), "rt_acr_rwatch_free", sym("c")],
                            [sym("call-void"), "rt_acr_conn_release", sym("conn")],
                            [sym("set!"), sym("c"), sym("nxt")]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Collect the reaper notification and outgoing demonitor routines.
# local
def xa_acr_links_remote_watch_exit():
    return [
        [
            sym("routine"),
            "rt_acr_rwatch_on_exit",
            [[sym("target_lid"), sym("i64")], [sym("is_err"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("rlk"), sym("i64"), [sym("sym-addr"), "acr_rwatch_lock"]],
                    [sym("rhd"), sym("i64"), [sym("sym-addr"), "acr_rwatch_head"]],
                    [sym("detached"), sym("i64"), 0],
                    [sym("removed"), sym("i64"), 0]
                ],
                [sym("call-void"), "rt_spin_lock", sym("rlk")],
                [
                    sym("let"),
                    [
                        [sym("cur"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rhd")], 0]],
                        [sym("prev"), sym("i64"), 0]
                    ],
                    [
                        sym("while"),
                        [sym("!="), sym("cur"), 0],
                        [
                            sym("let"),
                            [[sym("nxt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0]]],
                            [
                                sym("if"),
                                [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 8], sym("target_lid")],
                                [
                                    sym("let"),
                                    [[sym("cn"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 48]]],
                                    [
                                        sym("if"),
                                        [sym("=="), sym("prev"), 0],
                                        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("rhd")], 0, sym("nxt")],
                                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("prev")], 0, sym("nxt")]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("!="), sym("cn"), 0],
                                        [
                                            sym("store"),
                                            sym("i64"),
                                            [sym("i64->ptr"), sym("cn")],
                                            32,
                                            [sym("-"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cn")], 32], 1]
                                        ]
                                    ],
                                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0, sym("detached")],
                                    [sym("set!"), sym("detached"), sym("cur")],
                                    [sym("set!"), sym("removed"), [sym("+"), sym("removed"), 1]]
                                ],
                                [sym("set!"), sym("prev"), sym("cur")]
                            ],
                            [sym("set!"), sym("cur"), sym("nxt")]
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [sym(">"), sym("removed"), 0],
                    [
                        sym("xadd"),
                        sym("i64"),
                        [sym("i64->ptr"), [sym("sym-addr"), "acr_rwatch_cnt"]],
                        0,
                        [sym("-"), 0, sym("removed")]
                    ]
                ],
                [sym("call-void"), "rt_spin_unlock", sym("rlk")],
                [
                    sym("let"),
                    [
                        [sym("c"), sym("i64"), sym("detached")],
                        [sym("rc"), sym("i64"), [sym("if"), [sym("=="), sym("is_err"), 0], 0, 1]]
                    ],
                    [
                        sym("while"),
                        [sym("!="), sym("c"), 0],
                        [
                            sym("let*"),
                            [
                                [sym("nxt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("c")], 0]],
                                [sym("rpid"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("c")], 16]],
                                [sym("wl"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("c")], 32]],
                                [sym("ref"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("c")], 40]],
                                [sym("conn"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("c")], 48]]
                            ],
                            [sym("call-void"), "rt_acr_rwatch_free", sym("c")],
                            [
                                sym("call-void"),
                                "rt_acr_node_send_down_async",
                                sym("conn"),
                                sym("rpid"),
                                sym("wl"),
                                sym("ref"),
                                sym("rc")
                            ],
                            [sym("set!"), sym("c"), sym("nxt")]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_demonitor",
            [[sym("ref_val"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("call-void"), "rt_w1s_chk_cap", 32],
            [
                sym("let"),
                [[sym("w"), sym("i64"), [sym("val->i64"), sym("ref_val")]]],
                [sym("if"), [sym("!="), [sym("and"), sym("w"), 7], 0], [sym("ret"), [sym("true")]]],
                [
                    sym("let"),
                    [[sym("ref"), sym("i64"), [sym("sar"), sym("w"), 3]]],
                    [sym("if"), [sym("<="), sym("ref"), 0], [sym("ret"), [sym("true")]]],
                    [sym("call-void"), "rt_w2p_enter_multicore"],
                    [
                        sym("let*"),
                        [
                            [sym("self_act"), sym("i64"), [sym("call"), "rt_acr_current_actor"]],
                            [
                                sym("my_lid"),
                                sym("i64"),
                                [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("self_act")], 0], 4294967295]
                            ],
                            [sym("node"), sym("i64"), [sym("call"), "rt_acr_rmon_take_node", sym("ref"), sym("my_lid")]]
                        ],
                        [
                            sym("if"),
                            [sym("!="), sym("node"), 0],
                            [
                                sym("let*"),
                                [
                                    [sym("np"), sym("ptr"), [sym("i64->ptr"), sym("node")]],
                                    [sym("rpid"), sym("i64"), [sym("load"), sym("i64"), sym("np"), 24]],
                                    [sym("tn"), sym("i64"), [sym("load"), sym("i64"), sym("np"), 32]],
                                    [sym("cgen"), sym("i64"), [sym("load"), sym("i64"), sym("np"), 40]],
                                    [sym("wn"), sym("i64"), [sym("load"), sym("i64"), sym("np"), 48]]
                                ],
                                [sym("call-void"), "rt_acr_rmon_free", sym("node")],
                                [
                                    sym("call-void"),
                                    "rt_acr_node_send_demon_async",
                                    sym("rpid"),
                                    sym("tn"),
                                    sym("wn"),
                                    sym("my_lid"),
                                    sym("ref"),
                                    sym("cgen")
                                ]
                            ]
                        ],
                        [sym("ret"), [sym("true")]]
                    ]
                ]
            ]
        ]
    ]

# Emit the per-word delta pack and relative-word recheck routines for template-delta parked images.
def xa_acr_links_dimg_pack():
    return [[sym("routine"), "rt_acr_dimg_pack", [
        [sym("p"), sym("i64")],
        [sym("n"), sym("i64")],
        [sym("bit0"), sym("i64")],
        [sym("d"), sym("i64")],
        [sym("ctx"), sym("i64")]
    ], sym("->"), [sym("i64")], [sym("attrs"), sym("noguard")], [sym("if"), [sym("=="), sym("d"), 0], [sym("ret"), 0]], [sym("let"), [
        [True, sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ctx")], 16]],
        [sym("i"), sym("i64"), 0],
        [sym("q"), sym("i64"), sym("d")]
    ], [sym("while"), [sym("<"), sym("i"), sym("n")], [
        sym("let*"),
        [
            [sym("idx"), sym("i64"), [sym("+"), sym("bit0"), sym("i")]],
            [sym("sh"), sym("i64"), [sym("and"), sym("idx"), 63]],
            [sym("room"), sym("i64"), [sym("-"), 64, sym("sh")]],
            [
                sym("take"),
                sym("i64"),
                [
                    sym("if"),
                    [sym("<"), [sym("-"), sym("n"), sym("i")], sym("room")],
                    [sym("-"), sym("n"), sym("i")],
                    sym("room")
                ]
            ],
            [
                sym("msk"),
                sym("i64"),
                [sym("if"), [sym("<"), sym("take"), 64], [sym("-"), [sym("shl"), 1, sym("take")], 1], -1]
            ],
            [sym("wo"), sym("i64"), [sym("+"), True, [sym("shl"), [sym("shr"), sym("idx"), 6], 3]]],
            [
                sym("rtw"),
                sym("i64"),
                [
                    sym("and"),
                    [sym("shr"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wo")], 32], sym("sh")],
                    sym("msk")
                ]
            ],
            [
                sym("raw"),
                sym("i64"),
                [
                    sym("and"),
                    [sym("shr"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wo")], 80], sym("sh")],
                    sym("msk")
                ]
            ],
            [sym("mm"), sym("i64"), 0],
            [sym("k"), sym("i64"), 0],
            [sym("pp"), sym("i64"), [sym("+"), sym("p"), [sym("shl"), sym("i"), 3]]],
            [sym("tp"), sym("i64"), [sym("+"), [sym("+"), True, 176], [sym("shl"), sym("idx"), 3]]],
            [sym("bit"), sym("i64"), 1]
        ],
        [
            sym("while"),
            [sym("<="), [sym("+"), sym("k"), 4], sym("take")],
            [
                sym("let"),
                [
                    [sym("pp_p"), sym("ptr"), [sym("i64->ptr"), sym("pp")]],
                    [sym("tp_p"), sym("ptr"), [sym("i64->ptr"), sym("tp")]]
                ],
                [
                    sym("if"),
                    [
                        sym("!="),
                        [
                            sym("or"),
                            [
                                sym("or"),
                                [sym("xor"), [sym("load"), sym("i64"), sym("pp_p"), 0], [sym("load"), sym("i64"), sym("tp_p"), 0]],
                                [sym("xor"), [sym("load"), sym("i64"), sym("pp_p"), 8], [sym("load"), sym("i64"), sym("tp_p"), 8]]
                            ],
                            [
                                sym("or"),
                                [sym("xor"), [sym("load"), sym("i64"), sym("pp_p"), 16], [sym("load"), sym("i64"), sym("tp_p"), 16]],
                                [sym("xor"), [sym("load"), sym("i64"), sym("pp_p"), 24], [sym("load"), sym("i64"), sym("tp_p"), 24]]
                            ]
                        ],
                        0
                    ],
                    [
                        sym("progn"),
                        [
                            sym("if"),
                            [sym("!="), [sym("load"), sym("i64"), sym("pp_p"), 0], [sym("load"), sym("i64"), sym("tp_p"), 0]],
                            [sym("set!"), sym("mm"), [sym("or"), sym("mm"), sym("bit")]]
                        ],
                        [
                            sym("if"),
                            [sym("!="), [sym("load"), sym("i64"), sym("pp_p"), 8], [sym("load"), sym("i64"), sym("tp_p"), 8]],
                            [sym("set!"), sym("mm"), [sym("or"), sym("mm"), [sym("shl"), sym("bit"), 1]]]
                        ],
                        [
                            sym("if"),
                            [sym("!="), [sym("load"), sym("i64"), sym("pp_p"), 16], [sym("load"), sym("i64"), sym("tp_p"), 16]],
                            [sym("set!"), sym("mm"), [sym("or"), sym("mm"), [sym("shl"), sym("bit"), 2]]]
                        ],
                        [
                            sym("if"),
                            [sym("!="), [sym("load"), sym("i64"), sym("pp_p"), 24], [sym("load"), sym("i64"), sym("tp_p"), 24]],
                            [sym("set!"), sym("mm"), [sym("or"), sym("mm"), [sym("shl"), sym("bit"), 3]]]
                        ]
                    ]
                ]
            ],
            [sym("set!"), sym("pp"), [sym("+"), sym("pp"), 32]],
            [sym("set!"), sym("tp"), [sym("+"), sym("tp"), 32]],
            [sym("set!"), sym("bit"), [sym("shl"), sym("bit"), 4]],
            [sym("set!"), sym("k"), [sym("+"), sym("k"), 4]]
        ],
        [
            sym("while"),
            [sym("<"), sym("k"), sym("take")],
            [
                sym("if"),
                [
                    sym("!="),
                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pp")], 0],
                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tp")], 0]
                ],
                [sym("set!"), sym("mm"), [sym("or"), sym("mm"), sym("bit")]]
            ],
            [sym("set!"), sym("pp"), [sym("+"), sym("pp"), 8]],
            [sym("set!"), sym("tp"), [sym("+"), sym("tp"), 8]],
            [sym("set!"), sym("bit"), [sym("shl"), sym("bit"), 1]],
            [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]
        ],
        [
            sym("if"),
            [sym("!="), sym("rtw"), 0],
            [
                sym("let"),
                [
                    [sym("otop"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ctx")], 24]],
                    [sym("pp0"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("p"), [sym("shl"), sym("i"), 3]]]],
                    [
                        sym("tp0"),
                        sym("ptr"),
                        [sym("i64->ptr"), [sym("+"), [sym("+"), True, 176], [sym("shl"), sym("idx"), 3]]]
                    ]
                ],
                [
                    sym("while"),
                    [sym("!="), sym("rtw"), 0],
                    [
                        sym("let*"),
                        [
                            [sym("rk"), sym("i64"), [sym("ctz"), sym("rtw")]],
                            [sym("rb"), sym("i64"), [sym("shl"), 1, sym("rk")]]
                        ],
                        [
                            sym("if"),
                            [
                                sym("=="),
                                [sym("loadx"), sym("i64"), sym("pp0"), sym("rk"), 8, 0],
                                [sym("+"), [sym("loadx"), sym("i64"), sym("tp0"), sym("rk"), 8, 0], sym("otop")]
                            ],
                            [sym("set!"), sym("mm"), [sym("and"), sym("mm"), [sym("xor"), sym("rb"), -1]]],
                            [sym("set!"), sym("mm"), [sym("or"), sym("mm"), sym("rb")]]
                        ],
                        [sym("set!"), sym("rtw"), [sym("and"), sym("rtw"), [sym("-"), sym("rtw"), 1]]]
                    ]
                ]
            ]
        ],
        [
            sym("if"),
            [sym("!="), sym("raw"), 0],
            [
                sym("let"),
                [
                    [sym("act"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ctx")], 32]],
                    [sym("pp0"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("p"), [sym("shl"), sym("i"), 3]]]],
                    [
                        sym("tp0"),
                        sym("ptr"),
                        [sym("i64->ptr"), [sym("+"), [sym("+"), True, 176], [sym("shl"), sym("idx"), 3]]]
                    ]
                ],
                [
                    sym("while"),
                    [sym("!="), sym("raw"), 0],
                    [
                        sym("let*"),
                        [
                            [sym("rk"), sym("i64"), [sym("ctz"), sym("raw")]],
                            [sym("rb"), sym("i64"), [sym("shl"), 1, sym("rk")]]
                        ],
                        [
                            sym("if"),
                            [
                                sym("=="),
                                [sym("loadx"), sym("i64"), sym("pp0"), sym("rk"), 8, 0],
                                [sym("+"), [sym("loadx"), sym("i64"), sym("tp0"), sym("rk"), 8, 0], sym("act")]
                            ],
                            [sym("set!"), sym("mm"), [sym("and"), sym("mm"), [sym("xor"), sym("rb"), -1]]],
                            [sym("set!"), sym("mm"), [sym("or"), sym("mm"), sym("rb")]]
                        ],
                        [sym("set!"), sym("raw"), [sym("and"), sym("raw"), [sym("-"), sym("raw"), 1]]]
                    ]
                ]
            ]
        ],
        [
            sym("if"),
            [sym("!="), sym("mm"), 0],
            [
                sym("let"),
                [
                    [
                        sym("bp"),
                        sym("ptr"),
                        [
                            sym("i64->ptr"),
                            [
                                sym("+"),
                                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ctx")], 0],
                                [sym("shl"), [sym("shr"), sym("idx"), 6], 3]
                            ]
                        ]
                    ],
                    [sym("lim"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ctx")], 8]],
                    [sym("pp0"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("p"), [sym("shl"), sym("i"), 3]]]]
                ],
                [
                    sym("store"),
                    sym("i64"),
                    sym("bp"),
                    0,
                    [sym("or"), [sym("load"), sym("i64"), sym("bp"), 0], [sym("shl"), sym("mm"), sym("sh")]]
                ],
                [
                    sym("while"),
                    [sym("!="), sym("mm"), 0],
                    [sym("if"), [sym("u>"), [sym("+"), sym("q"), 8], sym("lim")], [sym("ret"), 0]],
                    [
                        sym("store"),
                        sym("i64"),
                        [sym("i64->ptr"), sym("q")],
                        0,
                        [sym("loadx"), sym("i64"), sym("pp0"), [sym("ctz"), sym("mm")], 8, 0]
                    ],
                    [sym("set!"), sym("q"), [sym("+"), sym("q"), 8]],
                    [sym("set!"), sym("mm"), [sym("and"), sym("mm"), [sym("-"), sym("mm"), 1]]]
                ]
            ]
        ],
        [sym("set!"), sym("i"), [sym("+"), sym("i"), sym("take")]]
    ]], [sym("ret"), sym("q")]]]]

# Emit the per-word delta unpack and whole-image trial pack for template-delta parked images.
def xa_acr_links_dimg_unpack():
    return [[sym("routine"), "rt_acr_dimg_unpack", [
        [sym("p"), sym("i64")],
        [sym("n"), sym("i64")],
        [sym("bit0"), sym("i64")],
        [sym("q0"), sym("i64")],
        [sym("ctx"), sym("i64")],
        [sym("skipz"), sym("i64")]
    ], sym("->"), [sym("i64")], [sym("attrs"), sym("noguard")], [
        sym("let"),
        [
            [True, sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ctx")], 16]],
            [sym("i"), sym("i64"), 0],
            [sym("q"), sym("i64"), sym("q0")]
        ],
        [
            sym("if"),
            [sym("=="), sym("skipz"), 0],
            [
                sym("if"),
                [sym(">="), sym("n"), 16],
                [
                    sym("memcpy"),
                    [sym("i64->ptr"), sym("p")],
                    [sym("i64->ptr"), [sym("+"), [sym("+"), True, 176], [sym("shl"), sym("bit0"), 3]]],
                    [sym("shl"), sym("n"), 3]
                ],
                [
                    sym("let"),
                    [
                        [sym("dst"), sym("i64"), sym("p")],
                        [sym("src"), sym("i64"), [sym("+"), [sym("+"), True, 176], [sym("shl"), sym("bit0"), 3]]],
                        [sym("rem"), sym("i64"), sym("n")]
                    ],
                    [
                        sym("while"),
                        [sym(">="), sym("rem"), 4],
                        [
                            sym("let"),
                            [
                                [sym("dp"), sym("ptr"), [sym("i64->ptr"), sym("dst")]],
                                [sym("sp"), sym("ptr"), [sym("i64->ptr"), sym("src")]]
                            ],
                            [sym("store"), sym("i64"), sym("dp"), 0, [sym("load"), sym("i64"), sym("sp"), 0]],
                            [sym("store"), sym("i64"), sym("dp"), 8, [sym("load"), sym("i64"), sym("sp"), 8]],
                            [sym("store"), sym("i64"), sym("dp"), 16, [sym("load"), sym("i64"), sym("sp"), 16]],
                            [sym("store"), sym("i64"), sym("dp"), 24, [sym("load"), sym("i64"), sym("sp"), 24]]
                        ],
                        [sym("set!"), sym("dst"), [sym("+"), sym("dst"), 32]],
                        [sym("set!"), sym("src"), [sym("+"), sym("src"), 32]],
                        [sym("set!"), sym("rem"), [sym("-"), sym("rem"), 4]]
                    ],
                    [
                        sym("while"),
                        [sym(">"), sym("rem"), 0],
                        [
                            sym("store"),
                            sym("i64"),
                            [sym("i64->ptr"), sym("dst")],
                            0,
                            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("src")], 0]
                        ],
                        [sym("set!"), sym("dst"), [sym("+"), sym("dst"), 8]],
                        [sym("set!"), sym("src"), [sym("+"), sym("src"), 8]],
                        [sym("set!"), sym("rem"), [sym("-"), sym("rem"), 1]]
                    ]
                ]
            ]
        ],
        [
            sym("while"),
            [sym("<"), sym("i"), sym("n")],
            [
                sym("let*"),
                [
                    [sym("idx"), sym("i64"), [sym("+"), sym("bit0"), sym("i")]],
                    [sym("sh"), sym("i64"), [sym("and"), sym("idx"), 63]],
                    [sym("room"), sym("i64"), [sym("-"), 64, sym("sh")]],
                    [
                        sym("take"),
                        sym("i64"),
                        [
                            sym("if"),
                            [sym("<"), [sym("-"), sym("n"), sym("i")], sym("room")],
                            [sym("-"), sym("n"), sym("i")],
                            sym("room")
                        ]
                    ],
                    [
                        sym("msk"),
                        sym("i64"),
                        [sym("if"), [sym("<"), sym("take"), 64], [sym("-"), [sym("shl"), 1, sym("take")], 1], -1]
                    ],
                    [sym("widx"), sym("i64"), [sym("shl"), [sym("shr"), sym("idx"), 6], 3]],
                    [sym("wo"), sym("i64"), [sym("+"), True, sym("widx")]],
                    [
                        sym("bw"),
                        sym("i64"),
                        [
                            sym("and"),
                            [
                                sym("shr"),
                                [
                                    sym("load"),
                                    sym("i64"),
                                    [
                                        sym("i64->ptr"),
                                        [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ctx")], 0], sym("widx")]
                                    ],
                                    0
                                ],
                                sym("sh")
                            ],
                            sym("msk")
                        ]
                    ],
                    [sym("nbw"), sym("i64"), [sym("xor"), sym("bw"), -1]],
                    [
                        sym("rtw"),
                        sym("i64"),
                        [
                            sym("and"),
                            [
                                sym("and"),
                                [sym("shr"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wo")], 32], sym("sh")],
                                sym("msk")
                            ],
                            sym("nbw")
                        ]
                    ],
                    [
                        sym("raw"),
                        sym("i64"),
                        [
                            sym("and"),
                            [
                                sym("and"),
                                [sym("shr"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wo")], 80], sym("sh")],
                                sym("msk")
                            ],
                            sym("nbw")
                        ]
                    ],
                    [sym("pp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("p"), [sym("shl"), sym("i"), 3]]]],
                    [
                        sym("tp"),
                        sym("ptr"),
                        [sym("i64->ptr"), [sym("+"), [sym("+"), True, 176], [sym("shl"), sym("idx"), 3]]]
                    ]
                ],
                [
                    sym("if"),
                    [sym("!="), sym("skipz"), 0],
                    [
                        sym("let"),
                        [
                            [
                                sym("nzw"),
                                sym("i64"),
                                [
                                    sym("and"),
                                    [
                                        sym("and"),
                                        [sym("shr"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wo")], 128], sym("sh")],
                                        sym("msk")
                                    ],
                                    sym("nbw")
                                ]
                            ]
                        ],
                        [
                            sym("while"),
                            [sym("!="), sym("nzw"), 0],
                            [
                                sym("let"),
                                [[sym("k"), sym("i64"), [sym("ctz"), sym("nzw")]]],
                                [
                                    sym("storex"),
                                    sym("i64"),
                                    sym("pp"),
                                    sym("k"),
                                    8,
                                    0,
                                    [sym("loadx"), sym("i64"), sym("tp"), sym("k"), 8, 0]
                                ],
                                [sym("set!"), sym("nzw"), [sym("and"), sym("nzw"), [sym("-"), sym("nzw"), 1]]]
                            ]
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("or"), [sym("or"), sym("rtw"), sym("raw")], sym("bw")], 0],
                    [
                        sym("progn"),
                        [
                            sym("if"),
                            [sym("!="), sym("rtw"), 0],
                            [
                                sym("let"),
                                [[sym("otop"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ctx")], 24]]],
                                [
                                    sym("while"),
                                    [sym("!="), sym("rtw"), 0],
                                    [
                                        sym("let"),
                                        [[sym("k"), sym("i64"), [sym("ctz"), sym("rtw")]]],
                                        [
                                            sym("storex"),
                                            sym("i64"),
                                            sym("pp"),
                                            sym("k"),
                                            8,
                                            0,
                                            [sym("+"), [sym("loadx"), sym("i64"), sym("tp"), sym("k"), 8, 0], sym("otop")]
                                        ],
                                        [sym("set!"), sym("rtw"), [sym("and"), sym("rtw"), [sym("-"), sym("rtw"), 1]]]
                                    ]
                                ]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("!="), sym("raw"), 0],
                            [
                                sym("let"),
                                [[sym("act"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ctx")], 32]]],
                                [
                                    sym("while"),
                                    [sym("!="), sym("raw"), 0],
                                    [
                                        sym("let"),
                                        [[sym("k"), sym("i64"), [sym("ctz"), sym("raw")]]],
                                        [
                                            sym("storex"),
                                            sym("i64"),
                                            sym("pp"),
                                            sym("k"),
                                            8,
                                            0,
                                            [sym("+"), [sym("loadx"), sym("i64"), sym("tp"), sym("k"), 8, 0], sym("act")]
                                        ],
                                        [sym("set!"), sym("raw"), [sym("and"), sym("raw"), [sym("-"), sym("raw"), 1]]]
                                    ]
                                ]
                            ]
                        ],
                        [
                            sym("while"),
                            [sym("!="), sym("bw"), 0],
                            [
                                sym("storex"),
                                sym("i64"),
                                sym("pp"),
                                [sym("ctz"), sym("bw")],
                                8,
                                0,
                                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("q")], 0]
                            ],
                            [sym("set!"), sym("q"), [sym("+"), sym("q"), 8]],
                            [sym("set!"), sym("bw"), [sym("and"), sym("bw"), [sym("-"), sym("bw"), 1]]]
                        ]
                    ]
                ],
                [sym("set!"), sym("i"), [sym("+"), sym("i"), sym("take")]]
            ]
        ],
        [sym("ret"), sym("q")]
    ]], [
        sym("routine"),
        "rt_acr_dimg_try",
        [
            [True, sym("i64")],
            [sym("tc"), sym("i64")],
            [sym("srsp"), sym("i64")],
            [sym("used"), sym("i64")],
            [sym("bm"), sym("i64")],
            [sym("nbw"), sym("i64")],
            [sym("lim"), sym("i64")],
            [sym("otop"), sym("i64")],
            [sym("act"), sym("i64")]
        ],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard")],
        [
            sym("memset"),
            [sym("i64->ptr"), sym("bm")],
            [sym("trunc"), sym("i8"), 0],
            [sym("shl"), sym("nbw"), 3]
        ],
        [
            sym("let"),
            [[sym("ctx"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 40]]]],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ctx")], 0, sym("bm")],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ctx")], 8, sym("lim")],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ctx")], 16, True],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ctx")], 24, sym("otop")],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ctx")], 32, sym("act")],
            [
                sym("let*"),
                [
                    [
                        sym("q0"),
                        sym("i64"),
                        [
                            sym("call"),
                            "rt_acr_dimg_pack",
                            [sym("+"), sym("tc"), 122880],
                            14,
                            0,
                            [sym("+"), sym("bm"), [sym("shl"), sym("nbw"), 3]],
                            sym("ctx")
                        ]
                    ],
                    [
                        sym("q1"),
                        sym("i64"),
                        [sym("call"), "rt_acr_dimg_pack", [sym("+"), sym("tc"), 8], 63, 14, sym("q0"), sym("ctx")]
                    ],
                    [
                        sym("q2"),
                        sym("i64"),
                        [sym("call"), "rt_acr_dimg_pack", [sym("+"), sym("tc"), 63392], 4, 77, sym("q1"), sym("ctx")]
                    ],
                    [
                        sym("q3"),
                        sym("i64"),
                        [sym("call"), "rt_acr_dimg_pack", [sym("+"), sym("tc"), 65472], 8, 81, sym("q2"), sym("ctx")]
                    ],
                    [
                        sym("q4"),
                        sym("i64"),
                        [sym("call"), "rt_acr_dimg_pack", [sym("+"), sym("tc"), 69632], 21, 89, sym("q3"), sym("ctx")]
                    ]
                ],
                [
                    sym("ret"),
                    [
                        sym("call"),
                        "rt_acr_dimg_pack",
                        sym("srsp"),
                        [sym("shr"), sym("used"), 3],
                        110,
                        sym("q4"),
                        sym("ctx")
                    ]
                ]
            ]
        ]
    ]]

# Emit the lock-free fan-in lane of native main's mailbox: green senders on workers push single immediate words onto
# a Treiber stack instead of contending for main's mailbox lock. Every locked delivery to main first spills the lane
# into the queue, and main takes the lane under its lock only once the queue is empty. The head word packs the
# newest node with the lane depth in bits 48..63; nodes are 16 bytes (+0 next, +8 word) from worker magazines
# (sched TC+127696) refilled from the worker return batch (slot+8) or the shared free stack acr_mlane_free.
def xa_acr_links_mlane():
    return [
        [
            sym("routine"),
            "rt_acr_mlane_node",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [
                        sym("mw"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 122896]], 0]
                    ],
                    [
                        sym("slot"),
                        sym("i64"),
                        [
                            sym("if"),
                            [sym("!="), sym("mw"), 0],
                            [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("mw")], 48], 127696],
                            0
                        ]
                    ]
                ],
                [sym("if"), [sym("=="), sym("slot"), 0], [sym("ret"), 0]],
                [
                    sym("let"),
                    [[sym("h"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("slot")], 0]]],
                    [
                        sym("if"),
                        [sym("=="), sym("h"), 0],
                        [
                            sym("progn"),
                            [sym("set!"), sym("h"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("slot")], 8]],
                            [
                                sym("if"),
                                [sym("!="), sym("h"), 0],
                                [
                                    sym("progn"),
                                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("slot")], 8, 0],
                                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("slot")], 16, 0],
                                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("slot")], 24, 0]
                                ],
                                [
                                    sym("set!"),
                                    sym("h"),
                                    [sym("xchg"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_mlane_free"]], 0, 0]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("=="), sym("h"), 0],
                                [
                                    sym("let"),
                                    [
                                        [sym("m"), sym("i64"), [sym("sys"), sym("mmap"), 0, 65536, 3, 34, -1, 0]],
                                        [sym("i"), sym("i64"), 1]
                                    ],
                                    [sym("if"), [sym("or"), [sym("<="), sym("m"), 0], [sym("u>"), sym("m"), -4096]], [sym("ret"), 0]],
                                    [
                                        sym("while"),
                                        [sym("<"), sym("i"), 4096],
                                        [
                                            sym("store"),
                                            sym("i64"),
                                            [sym("i64->ptr"), [sym("+"), sym("m"), [sym("shl"), sym("i"), 4]]],
                                            0,
                                            [
                                                sym("if"),
                                                [sym("<"), sym("i"), 4095],
                                                [sym("+"), sym("m"), [sym("shl"), [sym("+"), sym("i"), 1], 4]],
                                                0
                                            ]
                                        ],
                                        [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                                    ],
                                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("m")], 0, [sym("+"), sym("m"), 16]],
                                    [sym("set!"), sym("h"), sym("m")]
                                ]
                            ]
                        ]
                    ],
                    [
                        sym("store"),
                        sym("i64"),
                        [sym("i64->ptr"), sym("slot")],
                        0,
                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("h")], 0]
                    ],
                    [sym("ret"), sym("h")]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_mlane_free_chain",
            [[sym("first"), sym("i64")], [sym("last"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("fp"), sym("i64"), [sym("sym-addr"), "acr_mlane_free"]], [sym("done"), sym("i64"), 0]],
                [
                    sym("while"),
                    [sym("=="), sym("done"), 0],
                    [
                        sym("let"),
                        [[sym("old"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("fp")], 0]]],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("last")], 0, sym("old")],
                        [
                            sym("let-mv"),
                            [[sym("_seen"), sym("i64")], [sym("ok"), sym("b1")]],
                            [sym("cas"), sym("i64"), [sym("i64->ptr"), sym("fp")], 0, sym("old"), sym("first")],
                            [sym("if"), sym("ok"), [sym("set!"), sym("done"), 1]]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_mlane_push",
            [[sym("act"), sym("i64")], [sym("word"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("impl"), [sym("acr-lib"), [sym("ret"), 0]]],
            [
                sym("if"),
                [
                    sym("!="),
                    [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_sim_seed"]], 0],
                    0
                ],
                [sym("ret"), 0]
            ],
            [
                sym("let*"),
                [
                    [
                        sym("mcap"),
                        sym("i64"),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_max_mbox"]], 0]
                    ],
                    [sym("hp"), sym("i64"), [sym("sym-addr"), "acr_mlane_head"]],
                    [sym("h"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("hp")], 0]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("<"), sym("mcap"), 65536],
                        [
                            sym(">="),
                            [
                                sym("+"),
                                [
                                    sym("+"),
                                    [
                                        sym("+"),
                                        [sym("shr"), sym("h"), 48],
                                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("act")], 168]
                                    ],
                                    [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("act")], 224]
                                ],
                                8192
                            ],
                            sym("mcap")
                        ]
                    ],
                    [sym("ret"), 0]
                ],
                [
                    sym("if"),
                    [sym(">="), [sym("shr"), sym("h"), 48], 64],
                    [
                        sym("let"),
                        [[sym("mlk"), sym("i64"), [sym("+"), sym("act"), 64]]],
                        [
                            sym("if"),
                            [sym("=="), [sym("xchg"), sym("i64"), [sym("i64->ptr"), sym("mlk")], 0, 1], 0],
                            [
                                sym("let"),
                                [[sym("sr"), sym("i64"), [sym("call"), "rt_acr_mlane_spill_locked", sym("act")]]],
                                [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("mlk")], 0, 0],
                                [sym("if"), [sym("<"), sym("sr"), 0], [sym("ret"), 0]],
                                [sym("set!"), sym("h"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("hp")], 0]]
                            ]
                        ]
                    ]
                ],
                [sym("if"), [sym(">="), [sym("shr"), sym("h"), 48], 4096], [sym("ret"), 0]],
                [
                    sym("let"),
                    [[sym("n"), sym("i64"), [sym("call"), "rt_acr_mlane_node"]], [sym("done"), sym("i64"), 0]],
                    [sym("if"), [sym("=="), sym("n"), 0], [sym("ret"), 0]],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("n")], 8, sym("word")],
                    [
                        sym("while"),
                        [sym("=="), sym("done"), 0],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("n")], 0, [sym("and"), sym("h"), 281474976710655]],
                        [
                            sym("let-mv"),
                            [[sym("seen"), sym("i64")], [sym("ok"), sym("b1")]],
                            [
                                sym("cas"),
                                sym("i64"),
                                [sym("i64->ptr"), sym("hp")],
                                0,
                                sym("h"),
                                [sym("or"), sym("n"), [sym("shl"), [sym("+"), [sym("shr"), sym("h"), 48], 1], 48]]
                            ],
                            [
                                sym("if"),
                                sym("ok"),
                                [sym("set!"), sym("done"), 1],
                                [
                                    sym("progn"),
                                    [sym("set!"), sym("h"), sym("seen")],
                                    [
                                        sym("if"),
                                        [sym(">="), [sym("shr"), sym("h"), 48], 4096],
                                        [
                                            sym("let"),
                                            [[sym("slot"), sym("i64"), [sym("call"), "rt_acr_mag_slot", 127696]]],
                                            [
                                                sym("store"),
                                                sym("i64"),
                                                [sym("i64->ptr"), sym("n")],
                                                0,
                                                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("slot")], 0]
                                            ],
                                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("slot")], 0, sym("n")],
                                            [sym("ret"), 0]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    [
                        sym("if"),
                        [
                            sym("and"),
                            [sym("=="), sym("h"), 0],
                            [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("act")], 120], 0]
                        ],
                        [
                            sym("progn"),
                            [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("act")], 152, 1],
                            [sym("sys-void"), sym("futex"), [sym("+"), sym("act"), 152], 129, 1, 0, 0, 0]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_wake_stats"]], 0], 1],
                        [sym("call-void"), "rt_acr_wake_stat_k", 6]
                    ],
                    [sym("ret"), 1]
                ]
            ]
        ]
    ]

# Emit lock-free per-green-actor immediate fan-in lane (act+152) and worker return-batch helpers.
# local
def xa_acr_links_glane_routines():
    return [
        [
            sym("routine"),
            "rt_acr_mlane_ret_one",
            [[sym("node"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [
                        sym("mw"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 122896]], 0]
                    ],
                    [
                        sym("slot"),
                        sym("i64"),
                        [
                            sym("if"),
                            [sym("!="), sym("mw"), 0],
                            [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("mw")], 48], 127696],
                            0
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("slot"), 0],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_acr_mlane_free_chain", sym("node"), sym("node")],
                        [sym("ret")]
                    ]
                ],
                [
                    sym("let"),
                    [
                        [sym("hd"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("slot")], 8]],
                        [
                            sym("cnt"),
                            sym("i64"),
                            [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("slot")], 24], 1]
                        ]
                    ],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("node")], 0, sym("hd")],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("slot")], 8, sym("node")],
                    [
                        sym("if"),
                        [sym("=="), sym("hd"), 0],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("slot")], 16, sym("node")]
                    ],
                    [
                        sym("if"),
                        [sym(">="), sym("cnt"), 256],
                        [
                            sym("let"),
                            [[sym("tl"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("slot")], 16]]],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("slot")], 8, 0],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("slot")], 16, 0],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("slot")], 24, 0],
                            [sym("call-void"), "rt_acr_mlane_free_chain", sym("node"), sym("tl")]
                        ],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("slot")], 24, sym("cnt")]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_mlane_free_list",
            [[sym("first"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [sym("if"), [sym("=="), sym("first"), 0], [sym("ret")]],
            [
                sym("let"),
                [[sym("p"), sym("i64"), sym("first")], [sym("last"), sym("i64"), sym("first")]],
                [
                    sym("while"),
                    [sym("!="), sym("p"), 0],
                    [sym("set!"), sym("last"), sym("p")],
                    [sym("set!"), sym("p"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("p")], 0]]
                ],
                [sym("call-void"), "rt_acr_mlane_free_chain", sym("first"), sym("last")]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_glane_wake",
            [[sym("act"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("mlk"), sym("i64"), [sym("+"), sym("act"), 64]],
                    [
                        sym("warr"),
                        sym("i64"),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_workers_ptr"]], 0]
                    ],
                    [
                        sym("cur_w"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 122896]], 0]
                    ],
                    [sym("w"), sym("i64"), 0],
                    [sym("need_wake"), sym("i64"), 0],
                    [sym("wake_peer"), sym("i64"), 0]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("xchg"), sym("i64"), [sym("i64->ptr"), sym("mlk")], 0, 1], 0],
                    [sym("call-void"), "rt_spin_lock", sym("mlk")]
                ],
                [
                    sym("if"),
                    [
                        sym("and"),
                        [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 88], 0],
                        [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("act")], 16], 4],
                        [sym("!="), sym("warr"), 0]
                    ],
                    [
                        sym("let"),
                        [[sym("widx"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("act")], 8]]],
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym(">="), sym("widx"), 0],
                                [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("act")], 128], 0],
                                [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("act")], 144], 0],
                                [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("act")], 16], 4],
                                [
                                    sym("=="),
                                    [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_sim_seed"]], 0],
                                    0
                                ]
                            ],
                            [
                                sym("let*"),
                                [
                                    [sym("tw"), sym("i64"), [sym("+"), sym("warr"), [sym("*"), sym("widx"), 192]]],
                                    [sym("tstc"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("tw")], 48]]
                                ],
                                [
                                    sym("if"),
                                    [sym("!="), sym("tstc"), 0],
                                    [
                                        sym("progn"),
                                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("act")], 16, 0],
                                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("act")], 128, 0],
                                        [
                                            sym("let"),
                                            [[sym("ir"), sym("i64"), [sym("call"), "rt_acr_inbox_push", sym("tw"), sym("act"), 0]]],
                                            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("mlk")], 0, 0],
                                            [sym("call-void"), "rt_acr_inbox_wake", sym("tw"), sym("ir")],
                                            [sym("ret")]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        [
                            sym("while"),
                            [sym(">="), sym("widx"), 0],
                            [sym("set!"), sym("w"), [sym("+"), sym("warr"), [sym("*"), sym("widx"), 192]]],
                            [
                                sym("if"),
                                [sym("!="), [sym("xchg"), sym("i64"), [sym("i64->ptr"), sym("w")], 0, 1], 0],
                                [sym("call-void"), "rt_spin_lock", sym("w")]
                            ],
                            [
                                sym("let"),
                                [[sym("widx2"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("act")], 8]]],
                                [
                                    sym("if"),
                                    [sym("=="), sym("widx2"), sym("widx")],
                                    [
                                        sym("progn"),
                                        [
                                            sym("if"),
                                            [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 16], 4],
                                            [
                                                sym("progn"),
                                                [
                                                    sym("if"),
                                                    [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 144], 0],
                                                    [sym("call-void"), "rt_acr_timer_remove_locked", sym("w"), sym("act")]
                                                ],
                                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("act")], 16, 0],
                                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("act")], 128, 0],
                                                [sym("call-void"), "rt_acr_runq_push_locked", sym("w"), sym("act")],
                                                [sym("set!"), sym("wake_peer"), 1],
                                                [
                                                    sym("if"),
                                                    [sym("!="), sym("w"), sym("cur_w")],
                                                    [sym("set!"), sym("need_wake"), [sym("call"), "rt_acr_claim_worker_wake_ex", sym("w")]]
                                                ]
                                            ]
                                        ],
                                        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("w")], 0, 0],
                                        [sym("break")]
                                    ],
                                    [
                                        sym("progn"),
                                        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("w")], 0, 0],
                                        [sym("set!"), sym("widx"), sym("widx2")]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ],
                [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("mlk")], 0, 0],
                [
                    sym("if"),
                    [sym("!="), sym("need_wake"), 0],
                    [sym("call-void"), "rt_acr_signal_worker", sym("w"), sym("need_wake")]
                ],
                [
                    sym("if"),
                    [sym("and"), [sym("!="), sym("wake_peer"), 0], [sym("=="), sym("need_wake"), 0]],
                    [sym("call-void"), "rt_acr_wake_sleeping_peer", sym("w")]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_glane_push",
            [[sym("act"), sym("i64")], [sym("word"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("impl"), [sym("acr-lib"), [sym("ret"), 0]]],
            [
                sym("let*"),
                [
                    [
                        sym("mcap"),
                        sym("i64"),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_max_mbox"]], 0]
                    ],
                    [sym("hp"), sym("i64"), [sym("+"), sym("act"), 152]],
                    [sym("h"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("hp")], 0]]
                ],
                [sym("if"), [sym("!="), [sym("and"), sym("h"), 1], 0], [sym("ret"), -3]],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("=="), [sym("and"), sym("h"), 2], 0],
                        [sym("<"), sym("mcap"), 65536],
                        [sym(">="), [sym("shr"), sym("h"), 48], 4096]
                    ],
                    [sym("ret"), 0]
                ],
                [
                    sym("let"),
                    [
                        [
                            sym("dm"),
                            sym("i64"),
                            [
                                sym("+"),
                                [sym("shr"), sym("h"), 48],
                                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("act")], 168]
                            ]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym(">="), [sym("+"), sym("dm"), 12288], sym("mcap")],
                        [
                            sym("let"),
                            [
                                [
                                    sym("plen"),
                                    sym("i64"),
                                    [
                                        sym("if"),
                                        [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("act")], 112], 0],
                                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("act")], 224],
                                        0
                                    ]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym(">="), [sym("+"), [sym("+"), sym("dm"), sym("plen")], 8192], sym("mcap")],
                                [sym("ret"), 0]
                            ]
                        ]
                    ]
                ],
                [
                    sym("let*"),
                    [
                        [
                            sym("mw"),
                            sym("i64"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 122896]], 0]
                        ],
                        [
                            sym("slot"),
                            sym("i64"),
                            [
                                sym("if"),
                                [sym("!="), sym("mw"), 0],
                                [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("mw")], 48], 127696],
                                0
                            ]
                        ],
                        [
                            sym("n"),
                            sym("i64"),
                            [
                                sym("if"),
                                [sym("!="), sym("slot"), 0],
                                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("slot")], 0],
                                0
                            ]
                        ],
                        [sym("done"), sym("i64"), 0]
                    ],
                    [
                        sym("if"),
                        [sym("!="), sym("n"), 0],
                        [
                            sym("store"),
                            sym("i64"),
                            [sym("i64->ptr"), sym("slot")],
                            0,
                            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("n")], 0]
                        ],
                        [sym("set!"), sym("n"), [sym("call"), "rt_acr_mlane_node"]]
                    ],
                    [sym("if"), [sym("=="), sym("n"), 0], [sym("ret"), 0]],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("n")], 8, sym("word")],
                    [
                        sym("while"),
                        [sym("=="), sym("done"), 0],
                        [
                            sym("if"),
                            [sym("!="), [sym("and"), sym("h"), 3], 2],
                            [
                                sym("progn"),
                                [
                                    sym("store"),
                                    sym("i64"),
                                    [sym("i64->ptr"), sym("n")],
                                    0,
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("slot")], 0]
                                ],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("slot")], 0, sym("n")],
                                [sym("ret"), [sym("if"), [sym("!="), [sym("and"), sym("h"), 1], 0], -3, 0]]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym(">="), [sym("shr"), sym("h"), 48], 4096],
                            [
                                sym("progn"),
                                [
                                    sym("store"),
                                    sym("i64"),
                                    [sym("i64->ptr"), sym("n")],
                                    0,
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("slot")], 0]
                                ],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("slot")], 0, sym("n")],
                                [sym("ret"), 0]
                            ]
                        ],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("n")], 0, [sym("and"), sym("h"), 281474976710652]],
                        [
                            sym("let-mv"),
                            [[sym("seen"), sym("i64")], [sym("ok"), sym("b1")]],
                            [
                                sym("cas"),
                                sym("i64"),
                                [sym("i64->ptr"), sym("hp")],
                                0,
                                sym("h"),
                                [sym("or"), [sym("or"), sym("n"), 2], [sym("shl"), [sym("+"), [sym("shr"), sym("h"), 48], 1], 48]]
                            ],
                            [
                                sym("if"),
                                sym("ok"),
                                [sym("set!"), sym("done"), 1],
                                [sym("progn"), [sym("spin-hint")], [sym("set!"), sym("h"), sym("seen")]]
                            ]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("act")], 16], 4],
                        [sym("call-void"), "rt_acr_glane_wake", sym("act")]
                    ],
                    [sym("ret"), 1]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_glane_spill_locked",
            [[sym("act"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("hp"), sym("i64"), [sym("+"), sym("act"), 152]],
                    [sym("h0"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("hp")], 0]]
                ],
                [
                    sym("if"),
                    [sym("or"), [sym("=="), [sym("shr"), sym("h0"), 48], 0], [sym("!="), [sym("and"), sym("h0"), 1], 0]],
                    [sym("ret"), 0]
                ],
                [
                    sym("let"),
                    [[sym("c"), sym("i64"), [sym("xchg"), sym("i64"), [sym("i64->ptr"), sym("hp")], 0, 2]]],
                    [sym("if"), [sym("=="), [sym("shr"), sym("c"), 48], 0], [sym("ret"), 0]],
                    [
                        sym("let"),
                        [
                            [
                                sym("rem"),
                                sym("i64"),
                                [
                                    sym("call"),
                                    "rt_acr_mlane_append_chain",
                                    sym("act"),
                                    [sym("call"), "rt_acr_mlane_reverse", [sym("and"), sym("c"), 281474976710652]]
                                ]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("!="), sym("rem"), 0],
                            [sym("progn"), [sym("call-void"), "rt_acr_mlane_free_list", sym("rem")], [sym("ret"), -2]]
                        ],
                        [sym("ret"), 0]
                    ]
                ]
            ]
        ]
    ]

# Emit batched worker local ID allocation and worker send-target cache helpers.
# local
def xa_acr_links_fast_helpers():
    return [
        [
            sym("routine"),
            "rt_acr_alloc_lid",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [
                    sym("and"),
                    [
                        sym(">"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_live_actors"]], 0],
                        256
                    ],
                    [
                        sym("=="),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_sim_seed"]], 0],
                        0
                    ]
                ],
                [
                    sym("let*"),
                    [
                        [
                            sym("mw"),
                            sym("i64"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 122896]], 0]
                        ],
                        [
                            sym("slot"),
                            sym("i64"),
                            [
                                sym("if"),
                                [sym("!="), sym("mw"), 0],
                                [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("mw")], 48], 127552],
                                0
                            ]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("!="), sym("slot"), 0],
                        [
                            sym("let"),
                            [
                                [sym("cur"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("slot")], 0]],
                                [sym("end"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("slot")], 8]]
                            ],
                            [
                                sym("if"),
                                [sym("<"), sym("cur"), sym("end")],
                                [
                                    sym("progn"),
                                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("slot")], 0, [sym("+"), sym("cur"), 1]],
                                    [sym("ret"), sym("cur")]
                                ]
                            ],
                            [
                                sym("let"),
                                [[sym("ap"), sym("ptr"), [sym("i64->ptr"), [sym("sym-addr"), "rt_next_local_id"]]]],
                                [
                                    sym("while"),
                                    [sym("=="), 1, 1],
                                    [
                                        sym("let*"),
                                        [
                                            [sym("g"), sym("i64"), [sym("load-acq"), sym("i64"), sym("ap"), 0]],
                                            [sym("base"), sym("i64"), [sym("if"), [sym("<"), sym("g"), 2], 2, sym("g")]]
                                        ],
                                        [sym("if"), [sym("u>="), sym("base"), 4294967230], [sym("break")]],
                                        [
                                            sym("let-mv"),
                                            [[sym("_old"), sym("i64")], [sym("ok"), sym("b1")]],
                                            [sym("cas"), sym("i64"), sym("ap"), 0, sym("g"), [sym("+"), sym("base"), 64]],
                                            [
                                                sym("if"),
                                                sym("ok"),
                                                [
                                                    sym("progn"),
                                                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("slot")], 0, [sym("+"), sym("base"), 1]],
                                                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("slot")], 8, [sym("+"), sym("base"), 64]],
                                                    [sym("ret"), sym("base")]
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
            [sym("tailcall"), "rt_w2p_alloc_local_id"]
        ],
        [
            sym("routine"),
            "rt_acr_wsc_set",
            [[sym("w"), sym("i64")], [sym("act"), sym("i64")], [sym("lid"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("stc"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 48]],
                    [
                        sym("old"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc"), 127536]], 0]
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("old"), sym("act")],
                    [sym("progn"), [sym("call-void"), "rt_acr_desc_release", sym("act")], [sym("ret")]]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc"), 127536]], 0, sym("act")],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc"), 127544]], 0, sym("lid")],
                [sym("if"), [sym("!="), sym("old"), 0], [sym("call-void"), "rt_acr_desc_release", sym("old")]]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_wsc_clear",
            [[sym("stc"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [
                        sym("old"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc"), 127536]], 0]
                    ]
                ],
                [
                    sym("if"),
                    [sym("!="), sym("old"), 0],
                    [
                        sym("progn"),
                        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc"), 127536]], 0, 0],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc"), 127544]], 0, 0],
                        [sym("call-void"), "rt_acr_desc_release", sym("old")]
                    ]
                ]
            ]
        ]
    ]

# Emit zero-GC scheduler-side direct park evacuation for small pid/pair-only nurseries (inverse of park_heap_direct).
# local
def xa_acr_links_park_direct():
    return [[
        sym("routine"),
        "rt_acr_nursery_direct_p",
        [[sym("tc"), sym("i64")], [sym("cns"), sym("i64")], [sym("used"), sym("i64")]],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard")],
        [
            sym("if"),
            [
                sym("or"),
                [sym("<"), sym("used"), 0],
                [sym(">"), sym("used"), 128],
                [sym("!="), [sym("and"), sym("used"), 7], 0]
            ],
            [sym("ret"), 0]
        ],
        [
            sym("let"),
            [[sym("tp"), sym("ptr"), [sym("i64->ptr"), sym("tc")]]],
            [
                sym("if"),
                [
                    sym("or"),
                    [sym("!="), [sym("load"), sym("i64"), sym("tp"), 40], 0],
                    [sym("!="), [sym("load"), sym("i64"), sym("tp"), 64], 0],
                    [sym("!="), [sym("load"), sym("i64"), sym("tp"), 72], 0],
                    [sym("!="), [sym("load"), sym("i64"), sym("tp"), 96], 0],
                    [sym("!="), [sym("load"), sym("i64"), sym("tp"), 104], 0],
                    [sym("!="), [sym("load"), sym("i64"), sym("tp"), 112], 0],
                    [sym("!="), [sym("load"), sym("i64"), sym("tp"), 128], 0],
                    [sym("!="), [sym("load"), sym("i64"), sym("tp"), 200], 0],
                    [sym("=="), [sym("load"), sym("i64"), sym("tp"), 272], 0],
                    [sym("!="), [sym("load"), sym("i64"), sym("tp"), 280], 0],
                    [sym("!="), [sym("load"), sym("i64"), sym("tp"), 320], 0],
                    [sym("!="), [sym("load"), sym("i64"), sym("tp"), 400], 0],
                    [sym("!="), [sym("load"), sym("i64"), sym("tp"), 480], 0],
                    [sym("!="), [sym("load"), sym("i64"), sym("tp"), 65496], 0],
                    [sym("!="), [sym("load"), sym("i64"), sym("tp"), 69648], 0],
                    [sym("!="), [sym("load"), sym("i64"), sym("tp"), 69720], 0],
                    [sym("!="), [sym("load"), sym("i64"), sym("tp"), 70056], 0],
                    [sym("!="), [sym("load"), sym("i64"), sym("tp"), 73696], 0],
                    [sym("!="), [sym("load"), sym("i64"), sym("tp"), 73704], 0]
                ],
                [sym("ret"), 0]
            ]
        ],
        [
            sym("let"),
            [[sym("p"), sym("i64"), sym("cns")], [sym("end"), sym("i64"), [sym("+"), sym("cns"), sym("used")]]],
            [
                sym("while"),
                [sym("u<"), sym("p"), sym("end")],
                [
                    sym("let"),
                    [[sym("h"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("p")], 0]]],
                    [
                        sym("if"),
                        [sym("=="), sym("h"), 4168],
                        [sym("set!"), sym("p"), [sym("+"), sym("p"), 16]],
                        [
                            sym("if"),
                            [sym("=="), sym("h"), 6152],
                            [sym("set!"), sym("p"), [sym("+"), sym("p"), 24]],
                            [sym("ret"), 0]
                        ]
                    ]
                ]
            ],
            [sym("ret"), [sym("if"), [sym("=="), sym("p"), sym("end")], 1, 0]]
        ]
    ], [sym("routine"), "rt_acr_park_evac_direct", [[sym("act"), sym("i64")], [sym("atc"), sym("i64")]], sym("->"), [sym("i64")], [sym("attrs"), sym("noguard")], [
        sym("let*"),
        [
            [sym("stk"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 40]],
            [sym("ssz"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 48]],
            [sym("srsp"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 24]],
            [sym("top"), sym("i64"), [sym("+"), [sym("+"), sym("stk"), sym("ssz")], 2560]],
            [sym("cns"), sym("i64"), [sym("+"), sym("top"), 896]],
            [
                sym("nsz"),
                sym("i64"),
                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_nursery_bytes"]], 0]
            ],
            [sym("x64"), sym("i64"), [sym("if"), [sym("=="), [sym("arch-id")], 0], 1, 0]]
        ],
        [
            sym("if"),
            [
                sym("or"),
                [sym("=="), sym("stk"), 0],
                [sym("=="), sym("srsp"), 0],
                [sym("=="), sym("atc"), [sym("+"), sym("stk"), sym("ssz")]]
            ],
            [sym("ret"), 0]
        ],
        [
            sym("if"),
            [
                sym("or"),
                [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("atc")], 16], sym("cns")],
                [
                    sym("!="),
                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("atc")], 24],
                    [sym("+"), sym("cns"), sym("nsz")]
                ],
                [
                    sym("!="),
                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("atc")], 120],
                    [sym("+"), sym("cns"), sym("nsz")]
                ],
                [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("atc")], 136], 512]
            ],
            [sym("ret"), 0]
        ],
        [
            sym("if"),
            [
                sym("or"),
                [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("atc")], 344], 0],
                [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("atc")], 352], 0],
                [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("atc")], 360], 0],
                [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("atc")], 376], 0],
                [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("atc")], 384], 0],
                [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("atc")], 392], 0]
            ],
            [sym("ret"), 0]
        ],
        [
            sym("let"),
            [
                [
                    sym("sv"),
                    sym("i64"),
                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("atc"), 122920]], 0]
                ]
            ],
            [
                sym("if"),
                [sym("or"), [sym("u<"), sym("sv"), sym("srsp")], [sym("u>"), [sym("+"), sym("sv"), 48], sym("top")]],
                [sym("ret"), 0]
            ],
            [
                sym("if"),
                [
                    sym("or"),
                    [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sv")], 0], 0],
                    [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sv")], 8], 0],
                    [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sv")], 16], 0],
                    [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sv")], 24], 0],
                    [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sv")], 32], 0],
                    [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sv")], 40], 0]
                ],
                [sym("ret"), 0]
            ]
        ],
        [
            sym("let*"),
            [
                [sym("hp_off"), sym("i64"), [sym("if"), [sym("!="), sym("x64"), 0], 24, 80]],
                [
                    sym("saved_hp"),
                    sym("i64"),
                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("srsp"), sym("hp_off")]], 0]
                ],
                [sym("hlen"), sym("i64"), [sym("-"), sym("saved_hp"), sym("cns")]],
                [sym("stk_u"), sym("i64"), [sym("-"), sym("top"), sym("srsp")]]
            ],
            [
                sym("if"),
                [
                    sym("or"),
                    [sym("<="), sym("stk_u"), 0],
                    [sym(">"), [sym("+"), 96, sym("stk_u")], 2048],
                    [sym("!="), [sym("and"), sym("stk_u"), 7], 0]
                ],
                [sym("ret"), 0]
            ],
            [
                sym("if"),
                [sym("=="), [sym("call"), "rt_acr_nursery_direct_p", sym("atc"), sym("cns"), sym("hlen")], 0],
                [sym("ret"), 0]
            ],
            [
                sym("let*"),
                [
                    [sym("soff"), sym("i64"), [sym("+"), 64, [sym("and"), [sym("+"), sym("hlen"), 15], -16]]],
                    [sym("hkey"), sym("i64"), [sym("+"), [sym("shl"), sym("stk_u"), 16], sym("hlen")]],
                    [sym("hc"), sym("i64"), [sym("call"), "rt_acr_dimg_hint", sym("hkey"), 32]],
                    [
                        sym("cls"),
                        sym("i64"),
                        [
                            sym("if"),
                            [sym("<"), sym("hc"), 32],
                            sym("hc"),
                            [
                                sym("shr"),
                                [
                                    sym("-"),
                                    [
                                        sym("+"),
                                        [sym("+"), sym("soff"), [sym("call"), "rt_acr_park_snap_bytes", sym("atc")]],
                                        sym("stk_u")
                                    ],
                                    1
                                ],
                                6
                            ]
                        ]
                    ],
                    [
                        sym("blk"),
                        sym("i64"),
                        [sym("if"), [sym("<="), sym("cls"), 31], [sym("call"), "rt_acr_cblk_alloc", sym("cls")], 0]
                    ]
                ],
                [sym("if"), [sym("=="), sym("blk"), 0], [sym("ret"), 0]],
                [
                    sym("if"),
                    [sym(">"), sym("hlen"), 0],
                    [
                        sym("let*"),
                        [
                            [sym("hb"), sym("i64"), [sym("+"), sym("blk"), 64]],
                            [sym("delta"), sym("i64"), [sym("-"), sym("hb"), sym("cns")]],
                            [sym("rs"), sym("i64"), [sym("+"), sym("srsp"), [sym("if"), [sym("!="), sym("x64"), 0], 0, 16]]],
                            [
                                sym("fp"),
                                sym("i64"),
                                [
                                    sym("load"),
                                    sym("i64"),
                                    [sym("i64->ptr"), [sym("+"), sym("srsp"), [sym("if"), [sym("!="), sym("x64"), 0], 40, 0]]],
                                    0
                                ]
                            ]
                        ],
                        [sym("memcpy"), [sym("i64->ptr"), sym("hb")], [sym("i64->ptr"), sym("cns")], sym("hlen")],
                        [
                            sym("call-void"),
                            "rt_acr_rebase_range",
                            sym("rs"),
                            [sym("+"), sym("rs"), [sym("if"), [sym("!="), sym("x64"), 0], 16, 32]],
                            sym("cns"),
                            sym("hlen"),
                            sym("delta")
                        ],
                        [
                            sym("if"),
                            [sym("!="), sym("x64"), 0],
                            [
                                sym("call-void"),
                                "rt_acr_rebase_range",
                                [sym("+"), sym("srsp"), 32],
                                [sym("+"), sym("srsp"), 40],
                                sym("cns"),
                                sym("hlen"),
                                sym("delta")
                            ]
                        ],
                        [
                            sym("while"),
                            [sym("and"), [sym("!="), sym("fp"), 0], [sym("=="), [sym("and"), sym("fp"), 7], 0]],
                            [
                                sym("let"),
                                [[sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("fp"), 8]], 0]]],
                                [
                                    sym("if"),
                                    [sym("and"), [sym(">"), sym("n"), 0], [sym("<"), sym("n"), 65536]],
                                    [
                                        sym("call-void"),
                                        "rt_acr_rebase_range",
                                        [sym("-"), sym("fp"), [sym("shl"), [sym("+"), sym("n"), 1], 3]],
                                        [sym("-"), sym("fp"), 8],
                                        sym("cns"),
                                        sym("hlen"),
                                        sym("delta")
                                    ]
                                ]
                            ],
                            [sym("set!"), sym("fp"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("fp")], 0]]
                        ],
                        [
                            sym("call-void"),
                            "rt_acr_rebase_range",
                            [sym("+"), sym("atc"), 232],
                            [sym("+"), sym("atc"), 264],
                            sym("cns"),
                            sym("hlen"),
                            sym("delta")
                        ],
                        [
                            sym("call-void"),
                            "rt_acr_rebase_range",
                            [sym("+"), sym("atc"), 65480],
                            [sym("+"), sym("atc"), 65488],
                            sym("cns"),
                            sym("hlen"),
                            sym("delta")
                        ],
                        [
                            sym("call-void"),
                            "rt_acr_rebase_range",
                            [sym("+"), sym("atc"), 69744],
                            [sym("+"), sym("atc"), 69800],
                            sym("cns"),
                            sym("hlen"),
                            sym("delta")
                        ],
                        [
                            sym("call-void"),
                            "rt_acr_rebase_pairs",
                            sym("hb"),
                            [sym("+"), sym("hb"), sym("hlen")],
                            sym("cns"),
                            sym("hlen"),
                            sym("delta")
                        ],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("srsp"), sym("hp_off")]], 0, sym("cns")]
                    ]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("blk")], 0, sym("cls")],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("blk")], 8, 0],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("blk")], 16, sym("hlen")],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("blk")], 24, 0],
                [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), sym("blk")],
                    56,
                    [sym("or"), sym("hkey"), [sym("if"), [sym("<"), sym("hc"), 32], [sym("shl"), 1, 40], 0]]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("act")], 248, sym("blk")],
                [sym("ret"), sym("blk")]
            ]
        ]
    ]]]

# Emit frameless leaf local green immediate delivery and dTLB-clean recv-match stash helpers.
# local
def xa_acr_links_fast_msg():
    return [[sym("routine"), "rt_acr_deliver_imm_wake", [[sym("cur_w"), sym("i64")], [sym("mlk"), sym("i64")], [sym("old_rn"), sym("i64")]], sym("->"), [sym("i64")], [sym("attrs"), sym("noguard")], [sym("if"), [sym("!="), sym("old_rn"), 0], [sym("progn"), xa_acr_cl_push_pub_form(sym("cur_w"), sym("old_rn"), None), [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("mlk")], 0, 0], [sym("call-void"), "rt_acr_wake_sleeping_peer", sym("cur_w")], [sym("ret"), 1]]], [sym("call-void"), "rt_acr_signal_sleeping_peer", sym("cur_w")], [sym("ret"), 1]], [sym("routine"), "rt_acr_deliver_imm_fast", [[sym("act"), sym("i64")], [sym("payload"), sym("i64")], [sym("cur_w"), sym("i64")]], sym("->"), [sym("i64")], [sym("attrs"), sym("noguard")], [sym("if"), [sym("or"), [sym("=="), sym("cur_w"), 0], [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_glane_any"]], 0], 0], [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_sim_seed"]], 0], 0], [sym("<="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_max_mbox"]], 0], 1], [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur_w")], 80], 0], [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("cur_w")], 8], 0]], [sym("tailcall"), "rt_acr_deliver_msg", sym("act"), sym("payload"), 1]], [sym("let"), [[sym("cl_em0"), sym("i64"), 0]], xa_acr_cl_owner_empty_form(sym("cur_w"), sym("cl_em0")), [sym("if"), [sym("=="), sym("cl_em0"), 0], [sym("tailcall"), "rt_acr_deliver_msg", sym("act"), sym("payload"), 1]]], [sym("let"), [[sym("mlk"), sym("i64"), [sym("+"), sym("act"), 64]]], [sym("if"), [sym("!="), [sym("xchg"), sym("i64"), [sym("i64->ptr"), sym("mlk")], 0, 1], 0], [sym("tailcall"), "rt_acr_deliver_msg", sym("act"), sym("payload"), 1]], [sym("let"), [[sym("btc"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 32]]], [sym("if"), [sym("or"), [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 88], 0], [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("act")], 16], 4], [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 168], 0], [sym("and"), [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("act")], 112], 0], [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("act")], 224], 0]], [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 144], 0], [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 128], -2], [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("act")], 8], [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur_w")], 72]], [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("act")], 152], 0], [sym("=="), sym("btc"), 0], [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 24], 0], [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 248], 0], [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("btc"), 122960]], 0], 0]], [sym("progn"), [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("mlk")], 0, 0], [sym("tailcall"), "rt_acr_deliver_msg", sym("act"), sym("payload"), 1]]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("act")], 16, 0], [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("btc"), 122960]], 0, [sym("xor"), sym("payload"), 3]], [sym("let"), [[sym("old_rn"), sym("i64"), [sym("xchg"), sym("i64"), [sym("i64->ptr"), sym("cur_w")], 80, sym("act")]]], [sym("if"), [sym("!="), sym("old_rn"), 0], [sym("tailcall"), "rt_acr_deliver_imm_wake", sym("cur_w"), sym("mlk"), sym("old_rn")]], [sym("let"), [[sym("wake_i"), sym("i64"), [sym("if"), [sym("and"), [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_idle_nappers"]], 0], 0], [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_idle_sleepers"]], 0], 0]], 1, 0]]], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("mlk")], 0, 0], [sym("if"), [sym("!="), sym("wake_i"), 0], [sym("tailcall"), "rt_acr_deliver_imm_wake", sym("cur_w"), 0, 0]], [sym("ret"), 1]]]]]], [sym("routine"), "rt_acr_recv_stash_take", None, sym("->"), [sym("val")], [sym("attrs"), sym("noguard")], [sym("if"), [sym("and"), [sym("=="), [sym("tc-load"), sym("sandbox")], 2], [sym("=="), [sym("and"), [sym("tc-load"), sym("caps-mask")], 32], 0]], [sym("tailcall"), "rt_w2p_sb_cap_err_val"]], [sym("if"), [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 122968]], 0], 0], [sym("ret"), [None]]], [sym("let"), [[sym("st"), sym("val"), [sym("tc-load"), sym("root-stash")]]], [sym("tc-store"), sym("root-stash"), [None]], [sym("ret"), [sym("if"), [sym("=="), [sym("val->i64"), sym("st")], 0], [None], sym("st")]]]], [sym("routine"), "rt_acr_recv_stash_put", [[sym("lst"), sym("val")]], sym("->"), [sym("val")], [sym("attrs"), sym("noguard")], [sym("if"), [sym("and"), [sym("=="), [sym("tc-load"), sym("sandbox")], 2], [sym("=="), [sym("and"), [sym("tc-load"), sym("caps-mask")], 32], 0]], [sym("tailcall"), "rt_w2p_sb_cap_err_val"]], [sym("let"), [[sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]]], [sym("if"), [sym("!="), [sym("val->i64"), sym("lst")], 7], [sym("progn"), [sym("if"), [sym("!="), [sym("and"), [sym("val->i64"), sym("lst")], 7], 1], [sym("tailcall"), "rt_w2p_err_type_val"]], [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 122968]], 0, 1], [sym("let"), [[sym("ad"), sym("i64"), [sym("tc-load"), sym("arena-depth")]]], [sym("if"), [sym(">"), sym("ad"), 0], [sym("let"), [[sym("obj"), sym("i64"), [sym("-"), [sym("val->i64"), sym("lst")], 1]], [sym("a0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 63424]], 0]], [sym("cur_hp"), sym("i64"), [sym("hp-get")]]], [sym("if"), [sym("and"), [sym("u>="), sym("obj"), sym("a0")], [sym("u<"), sym("obj"), sym("cur_hp")]], [sym("let"), [[sym("top"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("+"), sym("tc"), 63424], [sym("shl"), [sym("-"), sym("ad"), 1], 5]]]]], [sym("store"), sym("i64"), sym("top"), 16, [sym("or"), [sym("load"), sym("i64"), sym("top"), 16], 1]]]]]]]]], [sym("if"), [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 122968]], 0], 0], [sym("tc-store"), sym("root-stash"), sym("lst")]], [sym("ret"), [None]]]], [sym("routine"), "rt_acr_pool_lock", [[sym("lk"), sym("i64")]], sym("->"), None, [sym("attrs"), sym("noguard")], [sym("let"), [[sym("lp"), sym("ptr"), [sym("i64->ptr"), sym("lk")]]], [sym("if"), [sym("=="), [sym("xchg"), sym("i64"), sym("lp"), 0, 1], 0], [sym("ret")]], [sym("let"), [[sym("sp"), sym("i64"), 0]], [sym("while"), [sym("=="), 1, 1], [sym("while"), [sym("!="), [sym("load-acq"), sym("i64"), sym("lp"), 0], 0], [sym("set!"), sym("sp"), [sym("+"), sym("sp"), 1]], [sym("if"), [sym(">="), sym("sp"), 64], [sym("progn"), [sym("sys-void"), sym("sched_yield")], [sym("set!"), sym("sp"), 0]], [sym("spin-hint")]]], [sym("if"), [sym("=="), [sym("xchg"), sym("i64"), sym("lp"), 0, 1], 0], [sym("ret")]]]]]]]

# Emit native-main actor bootstrap and current-actor lookup (shared by xa-acr-rt-core-routines).
def xa_acr_rt_core_main_actor():
    return [
        [
            sym("routine"),
            "rt_acr_no_thp_main",
            None,
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [
                    sym("linux-kernel"),
                    [
                        sym("store"),
                        sym("i64"),
                        [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 123000]],
                        0,
                        1
                    ],
                    [
                        sym("if"),
                        [
                            sym("and"),
                            [
                                sym("=="),
                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_opt_sbworker"]], 0],
                                0
                            ],
                            [sym("!="), [sym("tc-load"), sym("sandbox")], 2]
                        ],
                        [
                            sym("let*"),
                            [
                                [sym("ns"), sym("i64"), [sym("tc-load"), sym("nursery-start")]],
                                [
                                    sym("rb"),
                                    sym("i64"),
                                    [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_nur_rsv_base"]], 0]
                                ],
                                [
                                    sym("re"),
                                    sym("i64"),
                                    [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_nur_rsv_end"]], 0]
                                ],
                                [sym("os"), sym("i64"), [sym("tc-load"), sym("old-start")]],
                                [sym("oe"), sym("i64"), [sym("tc-load"), sym("old-end")]],
                                [sym("as"), sym("i64"), [sym("tc-load"), sym("old-alt-start")]],
                                [sym("ae"), sym("i64"), [sym("tc-load"), sym("old-alt-end")]]
                            ],
                            [
                                sym("if"),
                                [
                                    sym("and"),
                                    [sym("!="), sym("rb"), 0],
                                    [sym("=="), sym("rb"), sym("ns")],
                                    [sym("u>"), sym("re"), sym("rb")]
                                ],
                                [sym("sys-void"), sym("madvise"), sym("rb"), [sym("-"), sym("re"), sym("rb")], 15]
                            ],
                            [
                                sym("if"),
                                [sym("!="), [sym("and"), sym("as"), 1], 0],
                                [
                                    sym("let*"),
                                    [
                                        [sym("sb"), sym("i64"), [sym("and"), sym("as"), -2]],
                                        [sym("rr"), sym("i64"), [sym("-"), sym("ae"), sym("sb")]]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("and"), [sym("!="), sym("os"), 0], [sym("u>"), sym("rr"), 0]],
                                        [sym("sys-void"), sym("madvise"), sym("os"), sym("rr"), 15]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("and"), [sym("!="), sym("sb"), 0], [sym("u>"), sym("rr"), 0]],
                                        [sym("sys-void"), sym("madvise"), sym("sb"), sym("rr"), 15]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("and"), [sym("!="), sym("os"), 0], [sym("u>"), sym("oe"), sym("os")]],
                                    [sym("sys-void"), sym("madvise"), sym("os"), [sym("-"), sym("oe"), sym("os")], 15]
                                ]
                            ]
                        ]
                    ]
                ],
                [sym("portable"), [sym("ret")]]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_ensure_main",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("mp"), sym("i64"), [sym("sym-addr"), "acr_main_act"]],
                    [sym("cur"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("mp")], 0]]
                ],
                [sym("if"), [sym("!="), sym("cur"), 0], [sym("ret"), sym("cur")]],
                [
                    sym("let"),
                    [[sym("lk"), sym("i64"), [sym("sym-addr"), "acr_main_lock"]]],
                    [sym("call-void"), "rt_spin_lock", sym("lk")],
                    [sym("set!"), sym("cur"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("mp")], 0]],
                    [
                        sym("if"),
                        [sym("!="), sym("cur"), 0],
                        [sym("progn"), [sym("call-void"), "rt_spin_unlock", sym("lk")], [sym("ret"), sym("cur")]]
                    ],
                    [
                        sym("let"),
                        [[sym("act"), sym("i64"), [sym("call"), "rt_acr_desc_alloc"]]],
                        [
                            sym("if"),
                            [sym("=="), sym("act"), 0],
                            [
                                sym("progn"),
                                [sym("call-void"), "rt_spin_unlock", sym("lk")],
                                [sym("call-void"), "rt_gc_oom"],
                                [sym("ret"), 0]
                            ]
                        ],
                        [
                            sym("let"),
                            [[sym("ap"), sym("ptr"), [sym("i64->ptr"), sym("act")]]],
                            [sym("store"), sym("i64"), sym("ap"), 0, 1],
                            [sym("store"), sym("i64"), sym("ap"), 8, -1],
                            [sym("store"), sym("i64"), sym("ap"), 16, 7],
                            [sym("store"), sym("i64"), sym("ap"), 32, 0],
                            [sym("store-rel"), sym("i64"), sym("ap"), 88, 1],
                            [sym("store"), sym("val"), sym("ap"), 104, [None]]
                        ],
                        [
                            sym("let"),
                            [[sym("tk"), sym("i64"), [sym("tc-load"), sym("thread-kind")]]],
                            [
                                sym("if"),
                                [sym("=="), [sym("and"), sym("tk"), 4294967295], 0],
                                [
                                    sym("let"),
                                    [
                                        [
                                            sym("nid"),
                                            sym("i64"),
                                            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_node_id"]], 0]
                                        ]
                                    ],
                                    [sym("tc-store"), sym("thread-kind"), [sym("or"), [sym("shl"), sym("nid"), 32], 1]]
                                ]
                            ]
                        ],
                        [sym("call-void"), "rt_acr_tbl_insert", sym("act")],
                        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("mp")], 0, sym("act")],
                        [sym("call-void"), "rt_spin_unlock", sym("lk")],
                        [sym("call-void"), "rt_acr_no_thp_main"],
                        [
                            sym("if"),
                            [
                                sym("=="),
                                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_msg_cap"]], 0],
                                0
                            ],
                            [
                                sym("let*"),
                                [
                                    [sym("mdef"), sym("i64"), [sym("if"), [sym("=="), [sym("arch-id")], 1], 1024, 4096]],
                                    [
                                        sym("mcap"),
                                        sym("i64"),
                                        [
                                            sym("call"),
                                            "rt_acr_parse_env_u64",
                                            [sym("val->i64"), [sym("data"), "acr_d_env_msg_pool_cap"]],
                                            23,
                                            sym("mdef"),
                                            0,
                                            65536
                                        ]
                                    ]
                                ],
                                [
                                    sym("store-rel"),
                                    sym("i64"),
                                    [sym("i64->ptr"), [sym("sym-addr"), "acr_msg_cap"]],
                                    0,
                                    [sym("+"), sym("mcap"), 1]
                                ]
                            ]
                        ],
                        [
                            sym("if"),
                            [
                                sym("<="),
                                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_old_pool_cap"]], 0],
                                0
                            ],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("ocap"),
                                        sym("i64"),
                                        [
                                            sym("call"),
                                            "rt_acr_parse_env_u64",
                                            [sym("val->i64"), [sym("data"), "acr_d_env_old_pool_cap"]],
                                            23,
                                            67108864,
                                            0,
                                            1073741824
                                        ]
                                    ]
                                ],
                                [
                                    sym("store-rel"),
                                    sym("i64"),
                                    [sym("i64->ptr"), [sym("sym-addr"), "acr_old_pool_cap"]],
                                    0,
                                    [sym("+"), sym("ocap"), 1]
                                ]
                            ]
                        ],
                        [sym("ret"), sym("act")]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_current_actor",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
                    [
                        sym("act"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 122888]], 0]
                    ]
                ],
                [sym("if"), [sym("!="), sym("act"), 0], [sym("ret"), sym("act")]],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 122896]], 0], 0],
                        [
                            sym("and"),
                            [sym("!="), [sym("tc-load"), sym("thread-kind")], 0],
                            [sym("!="), [sym("and"), [sym("tc-load"), sym("thread-kind")], 4294967295], 1]
                        ]
                    ],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_msg_not_actor"]],
                        [sym("ret"), 0]
                    ]
                ],
                [sym("tailcall"), "rt_acr_ensure_main"]
            ]
        ]
    ]

# Emit rt_acr_stpl_alloc with mmap outside acr_stpl_lock so 128..256 workers never convoy on first detach.
def xa_acr_links_stpl_alloc():
    return [
        [
            sym("routine"),
            "rt_acr_stpl_alloc",
            [[sym("sz"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("lk"), sym("i64"), [sym("sym-addr"), "acr_stpl_lock"]],
                    [sym("r"), sym("i64"), 0],
                    [sym("drop_m"), sym("i64"), 0]
                ],
                [sym("call-void"), "rt_acr_pool_lock", sym("lk")],
                [
                    sym("let"),
                    [
                        [
                            sym("p"),
                            sym("i64"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_stpl_ptr"]], 0]
                        ],
                        [
                            sym("e"),
                            sym("i64"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_stpl_end"]], 0]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("or"), [sym("=="), sym("p"), 0], [sym("u>"), [sym("+"), sym("p"), sym("sz")], sym("e")]],
                        [
                            sym("if"),
                            [
                                sym("<"),
                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_stpl_bytes"]], 0],
                                4194304
                            ],
                            [
                                sym("progn"),
                                [sym("call-void"), "rt_spin_unlock", sym("lk")],
                                [
                                    sym("let"),
                                    [[sym("m"), sym("i64"), [sym("sys"), sym("mmap"), 0, 65536, 3, 34, -1, 0]]],
                                    [sym("if"), [sym("or"), [sym("<="), sym("m"), 0], [sym("u>"), sym("m"), -4096]], [sym("ret"), 0]],
                                    [sym("call-void"), "rt_acr_pool_lock", sym("lk")],
                                    [
                                        sym("set!"),
                                        sym("p"),
                                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_stpl_ptr"]], 0]
                                    ],
                                    [
                                        sym("set!"),
                                        sym("e"),
                                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_stpl_end"]], 0]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("and"), [sym("!="), sym("p"), 0], [sym("u<="), [sym("+"), sym("p"), sym("sz")], sym("e")]],
                                        [sym("set!"), sym("drop_m"), sym("m")],
                                        [
                                            sym("if"),
                                            [
                                                sym("<"),
                                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_stpl_bytes"]], 0],
                                                4194304
                                            ],
                                            [
                                                sym("progn"),
                                                [sym("impl"), [sym("acr-lib"), [sym("call-void"), "rt_acr_lib_track", sym("m"), 65536]]],
                                                [
                                                    sym("store"),
                                                    sym("i64"),
                                                    [sym("i64->ptr"), [sym("sym-addr"), "acr_stpl_bytes"]],
                                                    0,
                                                    [
                                                        sym("+"),
                                                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_stpl_bytes"]], 0],
                                                        65536
                                                    ]
                                                ],
                                                [sym("set!"), sym("p"), sym("m")],
                                                [
                                                    sym("store"),
                                                    sym("i64"),
                                                    [sym("i64->ptr"), [sym("sym-addr"), "acr_stpl_end"]],
                                                    0,
                                                    [sym("+"), sym("m"), 65536]
                                                ]
                                            ],
                                            [sym("progn"), [sym("set!"), sym("drop_m"), sym("m")], [sym("set!"), sym("p"), 0]]
                                        ]
                                    ]
                                ]
                            ],
                            [sym("set!"), sym("p"), 0]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("!="), sym("p"), 0],
                        [
                            sym("progn"),
                            [
                                sym("store"),
                                sym("i64"),
                                [sym("i64->ptr"), [sym("sym-addr"), "acr_stpl_ptr"]],
                                0,
                                [sym("+"), sym("p"), sym("sz")]
                            ],
                            [sym("set!"), sym("r"), sym("p")]
                        ]
                    ]
                ],
                [sym("call-void"), "rt_spin_unlock", sym("lk")],
                [sym("if"), [sym("!="), sym("drop_m"), 0], [sym("sys-void"), sym("munmap"), sym("drop_m"), 65536]],
                [sym("ret"), sym("r")]
            ]
        ]
    ]

# Emit static .data globals for the grown-nursery slab pool, chunk-grow serialization and idle-trim hysteresis.
def xa_acr_links_data_ir(acc):
    return xa_asm(
        acc,
        label("acr_slab_growing"),
        quad_data(0),
        label("acr_tcp_growing"),
        quad_data(0),
        label("acr_slab_act"),
        quad_data(0),
        label("acr_slab_trim_seen"),
        quad_data(0),
        label("acr_slab_trim_ns"),
        quad_data(0),
        label("acr_cap_act"),
        quad_data(0),
        label("acr_cap_trim_seen"),
        quad_data(0),
        label("acr_cap_trim_ns"),
        quad_data(0),
        label("acr_nur_pool_lock"),
        quad_data(0),
        label("acr_nur_pool_free"),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        label("acr_nur_pool_cnt"),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        label("acr_nur_pool_cap"),
        quad_data(0),
        label("acr_nur_pool_bytes"),
        quad_data(0),
        label("acr_nur_bkt_act"),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        label("acr_nur_bkt_seen"),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        label("acr_nur_bkt_ns"),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0)
    )

# Return the static .data labels emitted by xa-acr-links-data-ir.
def xa_acr_links_data_labels():
    return [
        "acr_slab_growing",
        "acr_tcp_growing",
        "acr_slab_act",
        "acr_slab_trim_seen",
        "acr_slab_trim_ns",
        "acr_cap_act",
        "acr_cap_trim_seen",
        "acr_cap_trim_ns",
        "acr_nur_pool_lock",
        "acr_nur_pool_free",
        "acr_nur_pool_cnt",
        "acr_nur_pool_cap",
        "acr_nur_pool_bytes",
        "acr_nur_bkt_act",
        "acr_nur_bkt_seen",
        "acr_nur_bkt_ns"
    ]

# Emit grown-nursery pool allocation and release (32K, 64K, 128K, 256K; lock-free worker mags at TC+130176).
# local
def xa_acr_links_nur_pool_core():
    return [
        [
            sym("routine"),
            "rt_acr_nur_bucket",
            [[sym("sz"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("if"), [sym("=="), sym("sz"), 32768], [sym("ret"), 0]],
            [sym("if"), [sym("=="), sym("sz"), 65536], [sym("ret"), 1]],
            [sym("if"), [sym("=="), sym("sz"), 131072], [sym("ret"), 2]],
            [sym("if"), [sym("=="), sym("sz"), 262144], [sym("ret"), 3]],
            [sym("ret"), -1]
        ],
        [
            sym("routine"),
            "rt_acr_nur_pool_cap",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [
                    sym("<"),
                    [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_nur_pool_cap"]], 0],
                    0
                ],
                [sym("ret"), 0]
            ],
            [
                sym("if"),
                [
                    sym("<="),
                    [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_pool_cap"]], 0],
                    0
                ],
                [sym("ret"), 0]
            ],
            [
                sym("let"),
                [
                    [
                        sym("bud"),
                        sym("i64"),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_nur_budget"]], 0]
                    ]
                ],
                [
                    sym("ret"),
                    [
                        sym("if"),
                        [sym("<"), sym("bud"), 33554432],
                        33554432,
                        [sym("if"), [sym(">"), sym("bud"), 268435456], 268435456, sym("bud")]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_nur_pool_reserve",
            [[sym("sz"), sym("i64")], [sym("cap"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("bp"), sym("ptr"), [sym("i64->ptr"), [sym("sym-addr"), "acr_nur_pool_bytes"]]]],
                [
                    sym("while"),
                    [sym("=="), 1, 1],
                    [
                        sym("let"),
                        [[sym("cur"), sym("i64"), [sym("load-acq"), sym("i64"), sym("bp"), 0]]],
                        [
                            sym("if"),
                            [sym("or"), [sym("<"), sym("cur"), 0], [sym("u>"), [sym("+"), sym("cur"), sym("sz")], sym("cap")]],
                            [sym("ret"), 0]
                        ],
                        [
                            sym("let-mv"),
                            [[sym("_old"), sym("i64")], [sym("ok"), sym("b1")]],
                            [sym("cas"), sym("i64"), sym("bp"), 0, sym("cur"), [sym("+"), sym("cur"), sym("sz")]],
                            [sym("if"), sym("ok"), [sym("ret"), 1]]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_nur_alloc",
            [[sym("sz"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("b"), sym("i64"), [sym("call"), "rt_acr_nur_bucket", sym("sz")]],
                    [
                        sym("cap"),
                        sym("i64"),
                        [sym("if"), [sym(">="), sym("b"), 0], [sym("call"), "rt_acr_nur_pool_cap"], 0]
                    ]
                ],
                [
                    sym("if"),
                    [sym("and"), [sym(">="), sym("b"), 0], [sym(">"), sym("cap"), 0]],
                    [
                        sym("progn"),
                        [
                            sym("let"),
                            [
                                [
                                    sym("mslot"),
                                    sym("i64"),
                                    [sym("call"), "rt_acr_mag_slot", [sym("+"), 130176, [sym("shl"), sym("b"), 4]]]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("!="), sym("mslot"), 0],
                                [
                                    sym("let"),
                                    [[sym("hd"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("mslot")], 0]]],
                                    [
                                        sym("if"),
                                        [sym("!="), sym("hd"), 0],
                                        [
                                            sym("progn"),
                                            [
                                                sym("store"),
                                                sym("i64"),
                                                [sym("i64->ptr"), sym("mslot")],
                                                0,
                                                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("hd")], 0]
                                            ],
                                            [
                                                sym("store"),
                                                sym("i64"),
                                                [sym("i64->ptr"), sym("mslot")],
                                                8,
                                                [sym("-"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("mslot")], 8], 1]
                                            ],
                                            [sym("ret"), sym("hd")]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        [
                            sym("let*"),
                            [
                                [sym("lk"), sym("i64"), [sym("sym-addr"), "acr_nur_pool_lock"]],
                                [
                                    sym("fp"),
                                    sym("i64"),
                                    [sym("+"), [sym("sym-addr"), "acr_nur_pool_free"], [sym("shl"), sym("b"), 3]]
                                ],
                                [
                                    sym("cp"),
                                    sym("i64"),
                                    [sym("+"), [sym("sym-addr"), "acr_nur_pool_cnt"], [sym("shl"), sym("b"), 3]]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("fp")], 0], 0],
                                [
                                    sym("progn"),
                                    [
                                        sym("if"),
                                        [sym("!="), [sym("xchg"), sym("i64"), [sym("i64->ptr"), sym("lk")], 0, 1], 0],
                                        [sym("call-void"), "rt_spin_lock", sym("lk")]
                                    ],
                                    [
                                        sym("let"),
                                        [[sym("hd"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("fp")], 0]]],
                                        [
                                            sym("if"),
                                            [sym("!="), sym("hd"), 0],
                                            [
                                                sym("progn"),
                                                [
                                                    sym("store"),
                                                    sym("i64"),
                                                    [sym("i64->ptr"), sym("fp")],
                                                    0,
                                                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("hd")], 0]
                                                ],
                                                [
                                                    sym("store"),
                                                    sym("i64"),
                                                    [sym("i64->ptr"), sym("cp")],
                                                    0,
                                                    [sym("-"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cp")], 0], 1]
                                                ],
                                                [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("lk")], 0, 0],
                                                [
                                                    sym("xadd"),
                                                    sym("i64"),
                                                    [sym("i64->ptr"), [sym("sym-addr"), "acr_nur_pool_bytes"]],
                                                    0,
                                                    [sym("-"), 0, sym("sz")]
                                                ],
                                                [
                                                    sym("xadd"),
                                                    sym("i64"),
                                                    [sym("i64->ptr"), [sym("+"), [sym("sym-addr"), "acr_nur_bkt_act"], [sym("shl"), sym("b"), 3]]],
                                                    0,
                                                    1
                                                ],
                                                [sym("ret"), sym("hd")]
                                            ]
                                        ]
                                    ],
                                    [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("lk")], 0, 0]
                                ]
                            ]
                        ],
                        [
                            sym("xadd"),
                            sym("i64"),
                            [sym("i64->ptr"), [sym("+"), [sym("sym-addr"), "acr_nur_bkt_act"], [sym("shl"), sym("b"), 3]]],
                            0,
                            1
                        ]
                    ]
                ],
                [sym("ret"), [sym("sys"), sym("mmap"), 0, sym("sz"), 3, 34, -1, 0]]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_nur_free",
            [[sym("p"), sym("i64")], [sym("sz"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [sym("if"), [sym("or"), [sym("=="), sym("p"), 0], [sym("<="), sym("sz"), 0]], [sym("ret")]],
            [
                sym("let*"),
                [
                    [sym("b"), sym("i64"), [sym("call"), "rt_acr_nur_bucket", sym("sz")]],
                    [
                        sym("cap"),
                        sym("i64"),
                        [sym("if"), [sym(">="), sym("b"), 0], [sym("call"), "rt_acr_nur_pool_cap"], 0]
                    ]
                ],
                [
                    sym("if"),
                    [sym("and"), [sym(">="), sym("b"), 0], [sym(">"), sym("cap"), 0]],
                    [
                        sym("let"),
                        [
                            [
                                sym("mslot"),
                                sym("i64"),
                                [sym("call"), "rt_acr_mag_slot", [sym("+"), 130176, [sym("shl"), sym("b"), 4]]]
                            ],
                            [sym("wcap"), sym("i64"), [sym("shr"), 8, sym("b")]]
                        ],
                        [
                            sym("if"),
                            [sym("!="), sym("mslot"), 0],
                            [
                                sym("let"),
                                [[sym("cnt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("mslot")], 8]]],
                                [
                                    sym("if"),
                                    [sym("<"), sym("cnt"), sym("wcap")],
                                    [
                                        sym("progn"),
                                        [
                                            sym("store"),
                                            sym("i64"),
                                            [sym("i64->ptr"), sym("p")],
                                            0,
                                            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("mslot")], 0]
                                        ],
                                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("mslot")], 0, sym("p")],
                                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("mslot")], 8, [sym("+"), sym("cnt"), 1]],
                                        [
                                            sym("if"),
                                            [sym("=="), sym("cnt"), [sym("if"), [sym("=="), sym("b"), 0], 1, 0]],
                                            [
                                                sym("xadd"),
                                                sym("i64"),
                                                [sym("i64->ptr"), [sym("+"), [sym("sym-addr"), "acr_nur_bkt_act"], [sym("shl"), sym("b"), 3]]],
                                                0,
                                                1
                                            ]
                                        ],
                                        [sym("ret")]
                                    ]
                                ]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("!="), [sym("call"), "rt_acr_nur_pool_reserve", sym("sz"), sym("cap")], 0],
                            [
                                sym("let*"),
                                [
                                    [sym("lk"), sym("i64"), [sym("sym-addr"), "acr_nur_pool_lock"]],
                                    [
                                        sym("fp"),
                                        sym("i64"),
                                        [sym("+"), [sym("sym-addr"), "acr_nur_pool_free"], [sym("shl"), sym("b"), 3]]
                                    ],
                                    [
                                        sym("cp"),
                                        sym("i64"),
                                        [sym("+"), [sym("sym-addr"), "acr_nur_pool_cnt"], [sym("shl"), sym("b"), 3]]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("!="), [sym("xchg"), sym("i64"), [sym("i64->ptr"), sym("lk")], 0, 1], 0],
                                    [sym("call-void"), "rt_spin_lock", sym("lk")]
                                ],
                                [
                                    sym("store"),
                                    sym("i64"),
                                    [sym("i64->ptr"), sym("p")],
                                    0,
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("fp")], 0]
                                ],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("fp")], 0, sym("p")],
                                [
                                    sym("store"),
                                    sym("i64"),
                                    [sym("i64->ptr"), sym("cp")],
                                    0,
                                    [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cp")], 0], 1]
                                ],
                                [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("lk")], 0, 0],
                                [
                                    sym("xadd"),
                                    sym("i64"),
                                    [sym("i64->ptr"), [sym("+"), [sym("sym-addr"), "acr_nur_bkt_act"], [sym("shl"), sym("b"), 3]]],
                                    0,
                                    1
                                ],
                                [sym("ret")]
                            ]
                        ]
                    ]
                ],
                [sym("sys-void"), sym("munmap"), sym("p"), sym("sz")],
                [sym("ret")]
            ]
        ]
    ]

# Emit grown-nursery pool idle trimming (250 ms hysteresis) and --lib no-TC drain.
# local
def xa_acr_links_nur_pool_maint():
    return [[
        sym("routine"),
        "rt_acr_nur_keep_floor",
        None,
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard")],
        [
            sym("let"),
            [
                [
                    sym("pcap"),
                    sym("i64"),
                    [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_pool_cap"]], 0]
                ]
            ],
            [sym("ret"), [sym("if"), [sym("<="), sym("pcap"), 16], 0, 2097152]]
        ]
    ], [
        sym("routine"),
        "rt_acr_nur_bkt_idle",
        [[sym("b"), sym("i64")], [sym("now"), sym("i64")]],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard")],
        [
            sym("let*"),
            [
                [sym("o"), sym("i64"), [sym("shl"), sym("b"), 3]],
                [
                    sym("act"),
                    sym("i64"),
                    [
                        sym("load-acq"),
                        sym("i64"),
                        [sym("i64->ptr"), [sym("+"), [sym("sym-addr"), "acr_nur_bkt_act"], sym("o")]],
                        0
                    ]
                ],
                [sym("sp"), sym("i64"), [sym("+"), [sym("sym-addr"), "acr_nur_bkt_seen"], sym("o")]],
                [sym("tp"), sym("i64"), [sym("+"), [sym("sym-addr"), "acr_nur_bkt_ns"], sym("o")]],
                [sym("ts"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("tp")], 0]]
            ],
            [sym("if"), [sym("<="), sym("now"), 0], [sym("ret"), 1]],
            [
                sym("if"),
                [
                    sym("or"),
                    [sym("=="), sym("ts"), 0],
                    [sym("!="), sym("act"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("sp")], 0]]
                ],
                [
                    sym("progn"),
                    [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("sp")], 0, sym("act")],
                    [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("tp")], 0, sym("now")],
                    [sym("ret"), 0]
                ]
            ],
            [sym("ret"), [sym("if"), [sym(">="), [sym("-"), sym("now"), sym("ts")], 250000000], 1, 0]]
        ]
    ], [
        sym("routine"),
        "rt_acr_nur_trim_due",
        None,
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard")],
        [
            sym("let"),
            [
                [sym("keep_b"), sym("i64"), [sym("call"), "rt_acr_nur_keep_floor"]],
                [
                    sym("bytes"),
                    sym("i64"),
                    [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_nur_pool_bytes"]], 0]
                ]
            ],
            [sym("if"), [sym("=="), sym("keep_b"), 0], [sym("ret"), 0]],
            [
                sym("let"),
                [[sym("b"), sym("i64"), 0], [sym("ts"), sym("i64"), 0]],
                [
                    sym("while"),
                    [sym("<"), sym("b"), 4],
                    [
                        sym("let"),
                        [
                            [
                                sym("bt"),
                                sym("i64"),
                                [
                                    sym("load-acq"),
                                    sym("i64"),
                                    [sym("i64->ptr"), [sym("+"), [sym("sym-addr"), "acr_nur_bkt_ns"], [sym("shl"), sym("b"), 3]]],
                                    0
                                ]
                            ],
                            [
                                sym("ms"),
                                sym("i64"),
                                [sym("call"), "rt_acr_mag_slot", [sym("+"), 130176, [sym("shl"), sym("b"), 4]]]
                            ]
                        ],
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym("!="), sym("bt"), 0],
                                [sym("or"), [sym("=="), sym("ts"), 0], [sym("<"), sym("bt"), sym("ts")]],
                                [
                                    sym("or"),
                                    [
                                        sym("and"),
                                        [sym(">"), sym("bytes"), sym("keep_b")],
                                        [
                                            sym("!="),
                                            [
                                                sym("load-acq"),
                                                sym("i64"),
                                                [sym("i64->ptr"), [sym("+"), [sym("sym-addr"), "acr_nur_pool_cnt"], [sym("shl"), sym("b"), 3]]],
                                                0
                                            ],
                                            0
                                        ]
                                    ],
                                    [
                                        sym("and"),
                                        [sym("!="), sym("ms"), 0],
                                        [
                                            sym(">"),
                                            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ms")], 8],
                                            [sym("if"), [sym("=="), sym("b"), 0], 1, 0]
                                        ]
                                    ]
                                ]
                            ],
                            [sym("set!"), sym("ts"), sym("bt")]
                        ]
                    ],
                    [sym("set!"), sym("b"), [sym("+"), sym("b"), 1]]
                ],
                [sym("if"), [sym("=="), sym("ts"), 0], [sym("ret"), 0]],
                [
                    sym("let"),
                    [
                        [sym("now"), sym("i64"), [sym("call"), "rt_acr_now_ns"]],
                        [sym("due"), sym("i64"), [sym("+"), sym("ts"), 251000000]]
                    ],
                    [sym("if"), [sym("<="), sym("now"), 0], [sym("ret"), 0]],
                    [
                        sym("ret"),
                        [sym("if"), [sym(">"), sym("due"), sym("now")], sym("due"), [sym("+"), sym("now"), 10000000]]
                    ]
                ]
            ]
        ]
    ], [sym("routine"), "rt_acr_nur_pool_trim_idle", [
        [sym("w"), sym("i64")],
        [sym("wseq_s"), sym("i64")],
        [sym("dl"), sym("i64")],
        [sym("epfd"), sym("i64")]
    ], sym("->"), None, [sym("attrs"), sym("noguard")], [
        sym("let*"),
        [
            [sym("keep_b"), sym("i64"), [sym("call"), "rt_acr_nur_keep_floor"]],
            [sym("ba"), sym("i64"), [sym("sym-addr"), "acr_nur_pool_bytes"]],
            [sym("lk"), sym("i64"), [sym("sym-addr"), "acr_nur_pool_lock"]],
            [sym("now"), sym("i64"), 0]
        ],
        [
            sym("if"),
            [
                sym("and"),
                [sym("!="), sym("keep_b"), 0],
                [sym("<="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("ba")], 0], sym("keep_b")]
            ],
            [
                sym("progn"),
                [
                    sym("if"),
                    [sym("!="), sym("w"), 0],
                    [
                        sym("let"),
                        [[sym("has_m"), sym("i64"), 0], [sym("bm"), sym("i64"), 0]],
                        [
                            sym("while"),
                            [sym("<"), sym("bm"), 4],
                            [
                                sym("if"),
                                [
                                    sym(">"),
                                    [
                                        sym("load"),
                                        sym("i64"),
                                        [
                                            sym("i64->ptr"),
                                            [
                                                sym("+"),
                                                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 48],
                                                [sym("+"), 130176, [sym("shl"), sym("bm"), 4]]
                                            ]
                                        ],
                                        8
                                    ],
                                    [sym("if"), [sym("=="), sym("bm"), 0], 1, 0]
                                ],
                                [sym("set!"), sym("has_m"), 1]
                            ],
                            [sym("set!"), sym("bm"), [sym("+"), sym("bm"), 1]]
                        ],
                        [sym("if"), [sym("=="), sym("has_m"), 0], [sym("ret")]]
                    ],
                    [sym("ret")]
                ]
            ]
        ],
        [
            sym("if"),
            [sym("!="), sym("keep_b"), 0],
            [sym("set!"), sym("now"), [sym("call"), "rt_acr_now_ns"]]
        ],
        [
            sym("if"),
            [
                sym("and"),
                [sym("!="), sym("w"), 0],
                [sym("or"), [sym("=="), sym("keep_b"), 0], [sym("!="), sym("now"), 0]]
            ],
            [
                sym("let"),
                [[sym("b"), sym("i64"), 0]],
                [
                    sym("while"),
                    [sym("<"), sym("b"), 4],
                    [
                        sym("let"),
                        [
                            [
                                sym("mslot"),
                                sym("i64"),
                                [
                                    sym("+"),
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 48],
                                    [sym("+"), 130176, [sym("shl"), sym("b"), 4]]
                                ]
                            ],
                            [sym("sz"), sym("i64"), [sym("shl"), 32768, sym("b")]],
                            [
                                sym("mkeep"),
                                sym("i64"),
                                [sym("if"), [sym("or"), [sym("=="), sym("keep_b"), 0], [sym(">"), sym("b"), 0]], 0, 1]
                            ]
                        ],
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym(">"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("mslot")], 8], sym("mkeep")],
                                [
                                    sym("or"),
                                    [sym("=="), sym("keep_b"), 0],
                                    [sym("!="), [sym("call"), "rt_acr_nur_bkt_idle", sym("b"), sym("now")], 0]
                                ]
                            ],
                            [
                                sym("while"),
                                [
                                    sym("and"),
                                    [sym(">"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("mslot")], 8], sym("mkeep")],
                                    [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("mslot")], 0], 0],
                                    [
                                        sym("=="),
                                        [sym("call"), "rt_acr_slab_reclaim_yield", sym("w"), sym("wseq_s"), sym("dl"), sym("epfd")],
                                        0
                                    ]
                                ],
                                [
                                    sym("let*"),
                                    [
                                        [sym("hd"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("mslot")], 0]],
                                        [sym("nx"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("hd")], 0]]
                                    ],
                                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("mslot")], 0, sym("nx")],
                                    [
                                        sym("store"),
                                        sym("i64"),
                                        [sym("i64->ptr"), sym("mslot")],
                                        8,
                                        [sym("-"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("mslot")], 8], 1]
                                    ],
                                    [sym("sys-void"), sym("munmap"), sym("hd"), sym("sz")]
                                ]
                            ]
                        ]
                    ],
                    [sym("set!"), sym("b"), [sym("+"), sym("b"), 1]]
                ]
            ]
        ],
        [
            sym("while"),
            [sym(">"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("ba")], 0], sym("keep_b")],
            [
                sym("if"),
                [
                    sym("and"),
                    [sym("!="), sym("w"), 0],
                    [
                        sym("!="),
                        [sym("call"), "rt_acr_slab_reclaim_yield", sym("w"), sym("wseq_s"), sym("dl"), sym("epfd")],
                        0
                    ]
                ],
                [sym("ret")]
            ],
            [
                sym("let"),
                [[sym("b"), sym("i64"), 3], [sym("popped"), sym("i64"), 0]],
                [
                    sym("while"),
                    [sym(">="), sym("b"), 0],
                    [
                        sym("let*"),
                        [
                            [sym("sz"), sym("i64"), [sym("shl"), 32768, sym("b")]],
                            [
                                sym("fp"),
                                sym("i64"),
                                [sym("+"), [sym("sym-addr"), "acr_nur_pool_free"], [sym("shl"), sym("b"), 3]]
                            ],
                            [
                                sym("cp"),
                                sym("i64"),
                                [sym("+"), [sym("sym-addr"), "acr_nur_pool_cnt"], [sym("shl"), sym("b"), 3]]
                            ],
                            [sym("batch"), sym("i64"), 0],
                            [sym("n"), sym("i64"), 0]
                        ],
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("fp")], 0], 0],
                                [
                                    sym("or"),
                                    [sym("=="), sym("keep_b"), 0],
                                    [sym("!="), [sym("call"), "rt_acr_nur_bkt_idle", sym("b"), sym("now")], 0]
                                ]
                            ],
                            [
                                sym("progn"),
                                [
                                    sym("if"),
                                    [sym("!="), [sym("xchg"), sym("i64"), [sym("i64->ptr"), sym("lk")], 0, 1], 0],
                                    [sym("call-void"), "rt_spin_lock", sym("lk")]
                                ],
                                [
                                    sym("let"),
                                    [
                                        [sym("cur_b"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("ba")], 0]],
                                        [sym("cur"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("fp")], 0]],
                                        [sym("cnt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cp")], 0]]
                                    ],
                                    [
                                        sym("if"),
                                        [
                                            sym("or"),
                                            [sym("=="), sym("w"), 0],
                                            [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("w")], 32], sym("wseq_s")]
                                        ],
                                        [
                                            sym("while"),
                                            [
                                                sym("and"),
                                                [sym(">"), sym("cur_b"), sym("keep_b")],
                                                [sym("!="), sym("cur"), 0],
                                                [sym("<"), sym("n"), 8]
                                            ],
                                            [
                                                sym("let"),
                                                [[sym("nx"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0]]],
                                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0, sym("batch")],
                                                [sym("set!"), sym("batch"), sym("cur")],
                                                [sym("set!"), sym("cur"), sym("nx")],
                                                [sym("set!"), sym("cnt"), [sym("-"), sym("cnt"), 1]],
                                                [sym("set!"), sym("cur_b"), [sym("-"), sym("cur_b"), sym("sz")]],
                                                [sym("set!"), sym("n"), [sym("+"), sym("n"), 1]]
                                            ]
                                        ]
                                    ],
                                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("fp")], 0, sym("cur")],
                                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cp")], 0, sym("cnt")]
                                ],
                                [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("lk")], 0, 0],
                                [
                                    sym("if"),
                                    [sym(">"), sym("n"), 0],
                                    [
                                        sym("progn"),
                                        [
                                            sym("xadd"),
                                            sym("i64"),
                                            [sym("i64->ptr"), sym("ba")],
                                            0,
                                            [sym("-"), 0, [sym("*"), sym("n"), sym("sz")]]
                                        ],
                                        [sym("set!"), sym("popped"), [sym("+"), sym("popped"), sym("n")]],
                                        [
                                            sym("while"),
                                            [sym("!="), sym("batch"), 0],
                                            [
                                                sym("let"),
                                                [[sym("nx"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("batch")], 0]]],
                                                [sym("sys-void"), sym("munmap"), sym("batch"), sym("sz")],
                                                [sym("set!"), sym("batch"), sym("nx")]
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    [sym("set!"), sym("b"), [sym("-"), sym("b"), 1]]
                ],
                [sym("if"), [sym("=="), sym("popped"), 0], [sym("ret")]]
            ]
        ]
    ]], [
        sym("routine"),
        "rt_acr_nur_pool_drain",
        None,
        sym("->"),
        None,
        [sym("attrs"), sym("noguard"), sym("no-tc")],
        [
            sym("let*"),
            [
                [sym("lp"), sym("ptr"), [sym("i64->ptr"), [sym("sym-addr"), "acr_nur_pool_lock"]]],
                [sym("fbase"), sym("i64"), [sym("sym-addr"), "acr_nur_pool_free"]],
                [sym("cbase"), sym("i64"), [sym("sym-addr"), "acr_nur_pool_cnt"]],
                [sym("hds"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 32]]],
                [sym("b"), sym("i64"), 0]
            ],
            [
                sym("while"),
                [sym("!="), [sym("xchg"), sym("i64"), sym("lp"), 0, 1], 0],
                [sym("while"), [sym("!="), [sym("load-acq"), sym("i64"), sym("lp"), 0], 0], [sym("spin-hint")]]
            ],
            [
                sym("while"),
                [sym("<"), sym("b"), 4],
                [
                    sym("storex"),
                    sym("i64"),
                    [sym("i64->ptr"), sym("hds")],
                    sym("b"),
                    8,
                    0,
                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("fbase"), [sym("shl"), sym("b"), 3]]], 0]
                ],
                [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), [sym("+"), sym("fbase"), [sym("shl"), sym("b"), 3]]],
                    0,
                    0
                ],
                [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), [sym("+"), sym("cbase"), [sym("shl"), sym("b"), 3]]],
                    0,
                    0
                ],
                [
                    sym("store-rel"),
                    sym("i64"),
                    [sym("i64->ptr"), [sym("+"), [sym("sym-addr"), "acr_nur_bkt_seen"], [sym("shl"), sym("b"), 3]]],
                    0,
                    [
                        sym("load-acq"),
                        sym("i64"),
                        [sym("i64->ptr"), [sym("+"), [sym("sym-addr"), "acr_nur_bkt_act"], [sym("shl"), sym("b"), 3]]],
                        0
                    ]
                ],
                [
                    sym("store-rel"),
                    sym("i64"),
                    [sym("i64->ptr"), [sym("+"), [sym("sym-addr"), "acr_nur_bkt_ns"], [sym("shl"), sym("b"), 3]]],
                    0,
                    0
                ],
                [sym("set!"), sym("b"), [sym("+"), sym("b"), 1]]
            ],
            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_nur_pool_bytes"]], 0, 0],
            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_nur_pool_cap"]], 0, -1],
            [sym("store-rel"), sym("i64"), sym("lp"), 0, 0],
            [sym("set!"), sym("b"), 0],
            [
                sym("while"),
                [sym("<"), sym("b"), 4],
                [
                    sym("let"),
                    [
                        [sym("cur"), sym("i64"), [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("hds")], sym("b"), 8, 0]],
                        [sym("sz"), sym("i64"), [sym("shl"), 32768, sym("b")]]
                    ],
                    [
                        sym("while"),
                        [sym("!="), sym("cur"), 0],
                        [
                            sym("let"),
                            [[sym("nx"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0]]],
                            [sym("call-void"), "rt_pal_munmap_raw", sym("cur"), sym("sz")],
                            [sym("set!"), sym("cur"), sym("nx")]
                        ]
                    ]
                ],
                [sym("set!"), sym("b"), [sym("+"), sym("b"), 1]]
            ],
            [sym("ret")]
        ]
    ]]

# Emit idle-trim hysteresis for slab slots/TC batches (20 ms), capture blocks (250 ms), and combined trim deadline.
# local
def xa_acr_links_slab_hyst():
    return [
        [
            sym("routine"),
            "rt_acr_slab_trim_ready",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [
                    sym("<="),
                    [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_pool_cap"]], 0],
                    16
                ],
                [sym("ret"), 1]
            ],
            [
                sym("let"),
                [
                    [
                        sym("act"),
                        sym("i64"),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_slab_act"]], 0]
                    ],
                    [sym("now"), sym("i64"), [sym("call"), "rt_acr_now_ns"]],
                    [
                        sym("ts"),
                        sym("i64"),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_slab_trim_ns"]], 0]
                    ]
                ],
                [sym("if"), [sym("<="), sym("now"), 0], [sym("ret"), 1]],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("=="), sym("ts"), 0],
                        [
                            sym("!="),
                            sym("act"),
                            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_slab_trim_seen"]], 0]
                        ]
                    ],
                    [
                        sym("progn"),
                        [
                            sym("store-rel"),
                            sym("i64"),
                            [sym("i64->ptr"), [sym("sym-addr"), "acr_slab_trim_seen"]],
                            0,
                            sym("act")
                        ],
                        [
                            sym("store-rel"),
                            sym("i64"),
                            [sym("i64->ptr"), [sym("sym-addr"), "acr_slab_trim_ns"]],
                            0,
                            sym("now")
                        ],
                        [sym("ret"), 0]
                    ]
                ],
                [sym("ret"), [sym("if"), [sym(">="), [sym("-"), sym("now"), sym("ts")], 20000000], 1, 0]]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_slab_trim_due",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [
                        sym("pcap"),
                        sym("i64"),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_pool_cap"]], 0]
                    ],
                    [
                        sym("nw"),
                        sym("i64"),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_nworkers"]], 0]
                    ],
                    [
                        sym("keep"),
                        sym("i64"),
                        [
                            sym("if"),
                            [sym("<="), sym("pcap"), 16],
                            0,
                            [sym("if"), [sym(">"), sym("nw"), 16], [sym("shl"), sym("nw"), 2], 64]
                        ]
                    ],
                    [
                        sym("ts"),
                        sym("i64"),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_slab_trim_ns"]], 0]
                    ]
                ],
                [sym("if"), [sym("or"), [sym("=="), sym("ts"), 0], [sym("<="), sym("pcap"), 16]], [sym("ret"), 0]],
                [
                    sym("if"),
                    [
                        sym("and"),
                        [
                            sym("<="),
                            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_slab_warm_count"]], 0],
                            sym("keep")
                        ],
                        [
                            sym("=="),
                            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tcp_batches"]], 0],
                            0
                        ]
                    ],
                    [sym("ret"), 0]
                ],
                [
                    sym("let"),
                    [
                        [sym("now"), sym("i64"), [sym("call"), "rt_acr_now_ns"]],
                        [sym("due"), sym("i64"), [sym("+"), sym("ts"), 21000000]]
                    ],
                    [sym("if"), [sym("<="), sym("now"), 0], [sym("ret"), 0]],
                    [
                        sym("ret"),
                        [sym("if"), [sym(">"), sym("due"), sym("now")], sym("due"), [sym("+"), sym("now"), 10000000]]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_cap_trim_ready",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [
                    sym("<="),
                    [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_pool_cap"]], 0],
                    16
                ],
                [sym("ret"), 1]
            ],
            [
                sym("let"),
                [
                    [
                        sym("act"),
                        sym("i64"),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_cap_act"]], 0]
                    ],
                    [sym("now"), sym("i64"), [sym("call"), "rt_acr_now_ns"]],
                    [
                        sym("ts"),
                        sym("i64"),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_cap_trim_ns"]], 0]
                    ]
                ],
                [sym("if"), [sym("<="), sym("now"), 0], [sym("ret"), 1]],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("=="), sym("ts"), 0],
                        [
                            sym("!="),
                            sym("act"),
                            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_cap_trim_seen"]], 0]
                        ]
                    ],
                    [
                        sym("progn"),
                        [
                            sym("store-rel"),
                            sym("i64"),
                            [sym("i64->ptr"), [sym("sym-addr"), "acr_cap_trim_seen"]],
                            0,
                            sym("act")
                        ],
                        [
                            sym("store-rel"),
                            sym("i64"),
                            [sym("i64->ptr"), [sym("sym-addr"), "acr_cap_trim_ns"]],
                            0,
                            sym("now")
                        ],
                        [sym("ret"), 0]
                    ]
                ],
                [sym("ret"), [sym("if"), [sym(">="), [sym("-"), sym("now"), sym("ts")], 250000000], 1, 0]]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_cap_trim_due",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [
                        sym("pcap"),
                        sym("i64"),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_pool_cap"]], 0]
                    ],
                    [
                        sym("ts"),
                        sym("i64"),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_cap_trim_ns"]], 0]
                    ],
                    [sym("ms"), sym("i64"), [sym("call"), "rt_acr_mag_slot", 127520]]
                ],
                [sym("if"), [sym("or"), [sym("=="), sym("ts"), 0], [sym("<="), sym("pcap"), 16]], [sym("ret"), 0]],
                [
                    sym("if"),
                    [
                        sym("and"),
                        [
                            sym("<="),
                            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_cap_cnt"]], 0],
                            4
                        ],
                        [
                            sym("or"),
                            [sym("=="), sym("ms"), 0],
                            [sym("<="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ms")], 8], 4]
                        ]
                    ],
                    [sym("ret"), 0]
                ],
                [
                    sym("let"),
                    [
                        [sym("now"), sym("i64"), [sym("call"), "rt_acr_now_ns"]],
                        [sym("due"), sym("i64"), [sym("+"), sym("ts"), 251000000]]
                    ],
                    [sym("if"), [sym("<="), sym("now"), 0], [sym("ret"), 0]],
                    [
                        sym("ret"),
                        [sym("if"), [sym(">"), sym("due"), sym("now")], sym("due"), [sym("+"), sym("now"), 10000000]]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_all_trim_due",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("best"), sym("i64"), [sym("call"), "rt_acr_msg_trim_due"]],
                    [sym("d1"), sym("i64"), [sym("call"), "rt_acr_old_trim_due"]],
                    [sym("d2"), sym("i64"), [sym("call"), "rt_acr_nur_trim_due"]],
                    [sym("d3"), sym("i64"), [sym("call"), "rt_acr_slab_trim_due"]],
                    [sym("d4"), sym("i64"), [sym("call"), "rt_acr_cap_trim_due"]]
                ],
                [
                    sym("if"),
                    [
                        sym("and"),
                        [sym(">"), sym("d1"), 0],
                        [sym("or"), [sym("=="), sym("best"), 0], [sym("<"), sym("d1"), sym("best")]]
                    ],
                    [sym("set!"), sym("best"), sym("d1")]
                ],
                [
                    sym("if"),
                    [
                        sym("and"),
                        [sym(">"), sym("d2"), 0],
                        [sym("or"), [sym("=="), sym("best"), 0], [sym("<"), sym("d2"), sym("best")]]
                    ],
                    [sym("set!"), sym("best"), sym("d2")]
                ],
                [
                    sym("if"),
                    [
                        sym("and"),
                        [sym(">"), sym("d3"), 0],
                        [sym("or"), [sym("=="), sym("best"), 0], [sym("<"), sym("d3"), sym("best")]]
                    ],
                    [sym("set!"), sym("best"), sym("d3")]
                ],
                [
                    sym("if"),
                    [
                        sym("and"),
                        [sym(">"), sym("d4"), 0],
                        [sym("or"), [sym("=="), sym("best"), 0], [sym("<"), sym("d4"), sym("best")]]
                    ],
                    [sym("set!"), sym("best"), sym("d4")]
                ],
                [sym("ret"), sym("best")]
            ]
        ]
    ]

# Return the shared lock-free Treiber MPSC inbox CAS push form (sets res_sym to 1 on 0->non-empty, 2 otherwise).
# local
def xa_acr_links_inbox_push_form(stc_sym, act_sym, ld_sym, res_sym):
    return [sym("progn"), [sym("if"), [sym("!="), ld_sym, 0], [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("+"), stc_sym, 130312]], 0, ld_sym]], [sym("let*"), [[sym("hp"), sym("i64"), [sym("+"), stc_sym, 130304]], [sym("old"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("hp")], 0]]], [sym("while"), [sym("=="), 1, 1], [sym("store"), sym("i64"), [sym("i64->ptr"), act_sym], 56, sym("old")], [sym("let-mv"), [[sym("seen"), sym("i64")], [sym("ok"), sym("b1")]], [sym("cas"), sym("i64"), [sym("i64->ptr"), sym("hp")], 0, sym("old"), act_sym], [sym("if"), sym("ok"), [sym("progn"), [sym("set!"), res_sym, [sym("if"), [sym("=="), sym("old"), 0], 1, 2]], [sym("break")]]], [sym("spin-hint")], [sym("set!"), sym("old"), sym("seen")]]]]]

# Emit lock-free intrusive MPSC remote inbox push, wake, owner drain, and work-stealing routines (sched TC +130304/+130312).
# local
def xa_acr_links_inbox_core():
    return [[sym("routine"), "rt_acr_inbox_push", [[sym("w"), sym("i64")], [sym("act"), sym("i64")], [sym("ld"), sym("i64")]], sym("->"), [sym("i64")], [sym("attrs"), sym("noguard")], [sym("let"), [[sym("stc"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("w")], 48]], [sym("ires"), sym("i64"), -1]], [sym("if"), [sym("=="), sym("stc"), 0], [sym("ret"), -1]], xa_acr_links_inbox_push_form(sym("stc"), sym("act"), sym("ld"), sym("ires")), [sym("ret"), sym("ires")]]], [sym("routine"), "rt_acr_inbox_wake", [[sym("w"), sym("i64")], [sym("ires"), sym("i64")]], sym("->"), None, [sym("attrs"), sym("noguard")], [sym("if"), [sym("<="), sym("ires"), 0], [sym("ret")]], [sym("fence")], [sym("let"), [[sym("need"), sym("i64"), 0]], [sym("if"), [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("w")], 176], 0], [sym("set!"), sym("need"), [sym("call"), "rt_acr_claim_worker_wake_ex", sym("w")]]], [sym("if"), [sym("!="), sym("need"), 0], [sym("progn"), [sym("call-void"), "rt_acr_signal_worker", sym("w"), sym("need")], [sym("ret")]]], [sym("if"), [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_idle_sleepers"]], 0], 0], [sym("call-void"), "rt_acr_signal_sleeping_peer", sym("w")]]]], [sym("routine"), "rt_acr_inbox_drain", [[sym("w"), sym("i64")], [sym("tc"), sym("i64")]], sym("->"), [sym("i64")], [sym("attrs"), sym("noguard")], [sym("let"), [[sym("hp"), sym("i64"), [sym("+"), sym("tc"), 130304]]], [sym("if"), [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("hp")], 0], 0], [sym("ret"), 0]], [sym("let"), [[sym("raw"), sym("i64"), [sym("xchg"), sym("i64"), [sym("i64->ptr"), sym("hp")], 0, 0]]], [sym("if"), [sym("=="), sym("raw"), 0], [sym("ret"), 0]], [sym("if"), [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 130312]], 0], 0], [sym("let"), [[sym("ld"), sym("i64"), [sym("xchg"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 130312]], 0, 0]]], [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 127576]], 0, [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 127576]], 0], sym("ld")]]]], [sym("let"), [[sym("prev"), sym("i64"), 0], [sym("p"), sym("i64"), sym("raw")], [sym("cnt"), sym("i64"), 0]], [sym("while"), [sym("!="), sym("p"), 0], [sym("let"), [[sym("nx"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("p")], 56]]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("p")], 56, sym("prev")], [sym("set!"), sym("prev"), sym("p")], [sym("set!"), sym("p"), sym("nx")], [sym("set!"), sym("cnt"), [sym("+"), sym("cnt"), 1]]]], [sym("let*"), [[sym("first"), sym("i64"), sym("prev")], [sym("rest"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("first")], 56]]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("first")], 56, 0], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("first")], 16, 1], [sym("if"), [sym("=="), sym("rest"), 0], [sym("progn"), [sym("if"), [sym("and"), [sym("<="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 128064]], 0], [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 128072]], 0]], [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("w")], 152], 0]], [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("w")], 160, 1]], [sym("ret"), sym("first")]]], [sym("let*"), [[sym("cl_b"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 128064]], 0]], [sym("cl_t"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 128072]], 0]]], [sym("if"), [sym("<"), [sym("-"), 256, [sym("-"), sym("cl_b"), sym("cl_t")]], [sym("-"), sym("cnt"), 1]], [sym("progn"), [sym("set!"), sym("cl_t"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 127936]], 0]], [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 128072]], 0, sym("cl_t")]]], [sym("let"), [[sym("room"), sym("i64"), [sym("-"), 256, [sym("-"), sym("cl_b"), sym("cl_t")]]], [sym("pushed"), sym("i64"), 0]], [sym("while"), [sym("and"), [sym("!="), sym("rest"), 0], [sym("<"), sym("pushed"), sym("room")]], [sym("let"), [[sym("nx2"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rest")], 56]]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("rest")], 56, 0], [sym("storex"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 128128]], [sym("and"), [sym("+"), sym("cl_b"), sym("pushed")], 255], 8, 0, sym("rest")], [sym("set!"), sym("pushed"), [sym("+"), sym("pushed"), 1]], [sym("set!"), sym("rest"), sym("nx2")]]], [sym("if"), [sym(">"), sym("pushed"), 0], [sym("let"), [[sym("nb"), sym("i64"), [sym("+"), sym("cl_b"), sym("pushed")]]], [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 128064]], 0, sym("nb")], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 128000]], 0, sym("nb")]]]]], [sym("if"), [sym("!="), sym("rest"), 0], [sym("let"), [[sym("rtail"), sym("i64"), sym("rest")], [sym("rcnt"), sym("i64"), 1]], [sym("while"), [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rtail")], 56], 0], [sym("set!"), sym("rtail"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rtail")], 56]], [sym("set!"), sym("rcnt"), [sym("+"), sym("rcnt"), 1]]], [sym("if"), [sym("!="), [sym("xchg"), sym("i64"), [sym("i64->ptr"), sym("w")], 0, 1], 0], [sym("call-void"), "rt_spin_lock", sym("w")]], [sym("let"), [[sym("tl"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 16]]], [sym("if"), [sym("=="), sym("tl"), 0], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 8, sym("rest")], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tl")], 56, sym("rest")]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 16, sym("rtail")], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 152, [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 152], sym("rcnt")]]], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("w")], 0, 0]]], [sym("fence")], [sym("if"), [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_idle_sleepers"]], 0], 0], [sym("call-void"), "rt_acr_wake_sleeping_peer", sym("w")]], [sym("ret"), sym("first")]]]]]], [sym("routine"), "rt_acr_inbox_steal", [[sym("w"), sym("i64")], [sym("wid"), sym("i64")], [sym("victim"), sym("i64")], [sym("v_stc"), sym("i64")], [sym("snap"), sym("i64")]], sym("->"), [sym("i64")], [sym("attrs"), sym("noguard")], [sym("let"), [[sym("raw"), sym("i64"), [sym("xchg"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("v_stc"), 130304]], 0, 0]]], [sym("if"), [sym("=="), sym("raw"), 0], [sym("ret"), 0]], [sym("let"), [[sym("prev"), sym("i64"), 0], [sym("p"), sym("i64"), sym("raw")], [sym("got"), sym("i64"), 0]], [sym("while"), [sym("!="), sym("p"), 0], [sym("let"), [[sym("nx"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("p")], 56]]], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("p")], 8, sym("wid")], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("p")], 56, sym("prev")], [sym("set!"), sym("prev"), sym("p")], [sym("set!"), sym("p"), sym("nx")], [sym("set!"), sym("got"), [sym("+"), sym("got"), 1]]]], [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("v_stc"), 127944]], 0, sym("got")], [sym("let"), [[sym("ldp"), sym("i64"), [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 48], 127576]]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ldp")], 0, [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ldp")], 0], sym("got")]]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("snap")], 8, 0], [sym("let*"), [[sym("first"), sym("i64"), sym("prev")], [sym("rest"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("first")], 56]]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("first")], 56, 0], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("first")], 16, 1], [sym("while"), [sym("!="), sym("rest"), 0], [sym("let"), [[sym("nx2"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rest")], 56]]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("rest")], 56, 0], xa_acr_cl_push_pub_form(sym("w"), sym("rest"), None), [sym("set!"), sym("rest"), sym("nx2")]]], [sym("if"), [sym(">"), sym("got"), 1], [sym("call-void"), "rt_acr_wake_sleeping_peer", sym("w")]], [sym("ret"), sym("first")]]]]]]

# Emit lock-free remote delivery wake and spawn enqueue helpers using the MPSC remote inbox.
# local
def xa_acr_links_inbox_ops():
    return [[sym("routine"), "rt_acr_deliver_remote_lf", [[sym("act"), sym("i64")], [sym("mlk"), sym("i64")], [sym("w"), sym("i64")], [sym("cur_w"), sym("i64")], [sym("cur_act"), sym("i64")], [sym("can_direct"), sym("i64")], [sym("payload"), sym("i64")], [sym("offload"), sym("i64")]], sym("->"), [sym("i64")], [sym("attrs"), sym("noguard")], [sym("let"), [[sym("steal_en"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_steal_enabled"]], 0]], [sym("tw"), sym("i64"), sym("w")], [sym("ld"), sym("i64"), 0]], [sym("if"), [sym("and"), [sym("=="), sym("offload"), 0], [sym("!="), sym("cur_act"), 0], [sym("!="), sym("cur_w"), 0], [sym("!="), sym("steal_en"), 0], [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur_w")], 80], 0], [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("cur_w")], 8], 0]], [sym("let"), [[sym("cl_em"), sym("i64"), 0], [sym("w_stc"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("w")], 48]]], xa_acr_cl_owner_empty_form(sym("cur_w"), sym("cl_em")), [sym("if"), [sym("and"), [sym("!="), sym("cl_em"), 0], [sym("!="), sym("w_stc"), 0]], [sym("progn"), [sym("store"), sym("i64"), [sym("i64->ptr"), sym("act")], 16, 0], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("act")], 128, 0], [sym("if"), [sym("!="), sym("can_direct"), 0], [sym("let"), [[sym("btc"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 32]]], [sym("if"), [sym("and"), [sym("!="), sym("btc"), 0], [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 24], 0], [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 248], 0], [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("btc"), 122960]], 0], 0]], [sym("progn"), [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("btc"), 122960]], 0, [sym("xor"), sym("payload"), 3]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("act")], 200, 0], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("act")], 168, 0]]]]], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("act")], 8, [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur_w")], 72]], [sym("let"), [[sym("ldp"), sym("i64"), [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur_w")], 48], 127576]]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ldp")], 0, [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ldp")], 0], 1]]], [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("w_stc"), 127944]], 0, 1], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("act")], 56, 0], [sym("let"), [[sym("old_rn"), sym("i64"), [sym("xchg"), sym("i64"), [sym("i64->ptr"), sym("cur_w")], 80, sym("act")]]], [sym("if"), [sym("!="), sym("old_rn"), 0], xa_acr_cl_push_pub_form(sym("cur_w"), sym("old_rn"), None)], [sym("let"), [[sym("wake_i"), sym("i64"), [sym("if"), [sym("and"), [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_idle_nappers"]], 0], 0], [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_idle_sleepers"]], 0], 0]], 1, 0]]], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("mlk")], 0, 0], [sym("if"), [sym("!="), sym("old_rn"), 0], [sym("call-void"), "rt_acr_wake_sleeping_peer", sym("cur_w")], [sym("if"), [sym("!="), sym("wake_i"), 0], [sym("call-void"), "rt_acr_signal_sleeping_peer", sym("cur_w")]]], [sym("ret"), 1]]]]]]], [sym("let"), [[sym("tstc"), sym("i64"), 0]], [sym("if"), [sym("!="), sym("offload"), 0], [sym("let*"), [[sym("nw"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_nworkers"]], 0]], [sym("warr"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_workers_ptr"]], 0]]], [sym("if"), [sym("<="), sym("nw"), 1], [sym("ret"), 0]], [sym("let*"), [[sym("cidx"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur_w")], 72]], [sym("aid"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 0]], [sym("nmask"), sym("i64"), [sym("-"), sym("nw"), 1]], [sym("r"), sym("i64"), [sym("and"), sym("aid"), sym("nmask")]], [sym("oidx"), sym("i64"), [sym("if"), [sym("=="), [sym("and"), sym("nw"), sym("nmask")], 0], [sym("if"), [sym("=="), sym("r"), sym("cidx")], [sym("and"), [sym("+"), sym("r"), 1], sym("nmask")], sym("r")], [sym("urem"), [sym("+"), [sym("+"), sym("cidx"), 1], [sym("urem"), sym("aid"), sym("nmask")]], sym("nw")]]]], [sym("set!"), sym("tw"), [sym("+"), sym("warr"), [sym("*"), sym("oidx"), 192]]], [sym("set!"), sym("tstc"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("tw")], 48]], [sym("if"), [sym("=="), sym("tstc"), 0], [sym("ret"), 0]], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("act")], 8, sym("oidx")], [sym("let"), [[sym("ldp"), sym("i64"), [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur_w")], 48], 127576]]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ldp")], 0, [sym("-"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ldp")], 0], 1]]], [sym("set!"), sym("ld"), 1]]], [sym("progn"), [sym("set!"), sym("tstc"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("tw")], 48]], [sym("if"), [sym("=="), sym("tstc"), 0], [sym("ret"), 0]]]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("act")], 16, 0], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("act")], 128, 0], [sym("if"), [sym("!="), sym("can_direct"), 0], [sym("let"), [[sym("btc"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 32]]], [sym("if"), [sym("and"), [sym("!="), sym("btc"), 0], [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 24], 0], [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 248], 0], [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("btc"), 122960]], 0], 0]], [sym("progn"), [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("btc"), 122960]], 0, [sym("xor"), sym("payload"), 3]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("act")], 200, 0], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("act")], 168, 0]]]]], [sym("let"), [[sym("ir"), sym("i64"), 0]], xa_acr_links_inbox_push_form(sym("tstc"), sym("act"), sym("ld"), sym("ir")), [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("mlk")], 0, 0], [sym("fence")], [sym("let"), [[sym("need"), sym("i64"), 0]], [sym("if"), [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("tw")], 176], 0], [sym("set!"), sym("need"), [sym("call"), "rt_acr_claim_worker_wake_ex", sym("tw")]]], [sym("if"), [sym("!="), sym("need"), 0], [sym("call-void"), "rt_acr_signal_worker", sym("tw"), sym("need")], [sym("if"), [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_idle_sleepers"]], 0], 0], [sym("call-void"), "rt_acr_signal_sleeping_peer", sym("tw")]]]], [sym("ret"), 1]]]]], [sym("routine"), "rt_acr_spawn_enqueue", [[sym("w"), sym("i64")], [sym("cur_w"), sym("i64")], [sym("act"), sym("i64")]], sym("->"), None, [sym("attrs"), sym("noguard")], [sym("if"), [sym("and"), [sym("!="), sym("cur_w"), 0], [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_sim_seed"]], 0], 0]], [sym("if"), [sym("=="), sym("w"), sym("cur_w")], [sym("let"), [[sym("ldp"), sym("i64"), [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur_w")], 48], 127576]]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ldp")], 0, [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ldp")], 0], 1]], xa_acr_cl_push_pub_form(sym("cur_w"), sym("act"), None), [sym("let"), [[sym("ql_s"), sym("i64"), 0]], xa_acr_cl_len_set_form(sym("cur_w"), sym("ql_s")), [sym("if"), [sym("or"), [sym("=="), sym("ql_s"), 1], [sym("=="), sym("ql_s"), 2], [sym("and"), [sym(">="), sym("ql_s"), 256], [sym("=="), [sym("and"), sym("ql_s"), 255], 0]]], [sym("progn"), [sym("fence")], [sym("if"), [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_idle_sleepers"]], 0], 0], [sym("call-void"), "rt_acr_signal_sleeping_peer", sym("cur_w")]]]]], [sym("ret")]], [sym("let"), [[sym("ir"), sym("i64"), [sym("call"), "rt_acr_inbox_push", sym("w"), sym("act"), 1]]], [sym("if"), [sym(">"), sym("ir"), 0], [sym("progn"), [sym("call-void"), "rt_acr_inbox_wake", sym("w"), sym("ir")], [sym("ret")]]]]]], [sym("if"), [sym("!="), [sym("xchg"), sym("i64"), [sym("i64->ptr"), sym("w")], 0, 1], 0], [sym("call-void"), "rt_spin_lock", sym("w")]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 56, [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 56], 1]], [sym("call-void"), "rt_acr_runq_push_locked", sym("w"), sym("act")], [sym("let"), [[sym("sim_main"), sym("b1"), [sym("and"), [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_sim_seed"]], 0], 0], [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 122888]], 0], 0], [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_sim_started"]], 0], 0]]], [sym("ql"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 152]]], [sym("let"), [[sym("wake"), sym("i64"), [sym("if"), [sym("or"), sym("sim_main"), [sym("=="), sym("w"), sym("cur_w")], [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("w")], 176], 0]], 0, [sym("call"), "rt_acr_claim_worker_wake_ex", sym("w")]]]], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("w")], 0, 0], [sym("if"), [sym("!="), sym("wake"), 0], [sym("call-void"), "rt_acr_signal_worker", sym("w"), sym("wake")]], [sym("if"), [sym("and"), [sym("or"), [sym(">"), sym("ql"), 1], [sym("=="), sym("wake"), 0]], [sym("or"), [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_idle_sleepers"]], 0], 0], [sym("if"), [sym(">"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_live_actors"]], 0], 256], [sym("or"), [sym("<="), sym("ql"), 2], [sym("=="), [sym("and"), sym("ql"), 255], 0]], [sym("or"), [sym("<="), sym("ql"), 4], [sym("=="), [sym("and"), sym("ql"), 15], 0]]]]], [sym("call-void"), "rt_acr_wake_sleeping_peer", sym("w")]]]]]]

# Return the lock-free glane private-batch pop form (odd-tagged act+232 chain); mv_p selects (ret v 1) vs (ret v).
def xa_acr_links_recv_pbatch_form(mv_p):
    return [sym("let"), [[sym("sp_r"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 232]]], [sym("if"), [sym("and"), [sym("!="), sym("sp_r"), 0], [sym("!="), [sym("and"), sym("sp_r"), 1], 0]], [sym("let*"), [[sym("c_r"), sym("i64"), [sym("-"), sym("sp_r"), 1]], [sym("w_r"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("c_r")], 8]], [sym("nx_r"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("c_r")], 0]]], [sym("if"), [sym("!="), sym("nx_r"), 0], [sym("progn"), [sym("store"), sym("i64"), [sym("i64->ptr"), sym("act")], 232, [sym("or"), sym("nx_r"), 1]], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("act")], 224, [sym("-"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 224], 1]]], [sym("progn"), [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("act")], 224, 0], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("act")], 232, 0]]], [sym("call-void"), "rt_acr_mlane_ret_one", sym("c_r")], [sym("if"), [sym("=="), [sym("and"), sym("w_r"), 7], 0], (
        [sym("ret"), [sym("i64->val"), sym("w_r")], 1]
        if al_truthy(mv_p)
        else [sym("ret"), [sym("i64->val"), sym("w_r")]]
    )], [sym("if"), [sym("=="), [sym("and"), sym("w_r"), 7], 2], (
        [sym("ret"), [sym("call"), "rt_acr_decode_local_down", sym("w_r")], 1]
        if al_truthy(mv_p)
        else [sym("ret"), [sym("call"), "rt_acr_decode_local_down", sym("w_r")]]
    )], (
        [
            sym("ret"),
            [sym("if"), [sym("=="), sym("w_r"), 6], [sym("true")], [sym("i64->val"), sym("w_r")]],
            1
        ]
        if al_truthy(mv_p)
        else [sym("ret"), [sym("if"), [sym("=="), sym("w_r"), 6], [sym("true")], [sym("i64->val"), sym("w_r")]]]
    )]]]

# Return the shared inline w+8 direct actor->actor handoff form for I/O waiters (max_slm caps consecutive handoffs).
def xa_acr_links_io_fast_handoff_form(max_slm):
    return [sym("let"), [[sym("handed_io"), sym("i64"), 0]], [sym("if"), [sym("and"), [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("cw")], 8], 0], [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cw")], 184], 0], [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 144], 0], [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("act")], 216], 0]], [sym("let*"), [[sym("stc_io"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cw")], 48]], [sym("th_io"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("cw")], 24]], [sym("stk_io"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cw")], 120]], [sym("slm_io"), sym("i64"), [sym("if"), [sym("or"), [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc_io"), 126472]], 0], 0], [sym("and"), [sym("!="), sym("th_io"), 0], [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("th_io")], 0], 0]]], 15, [sym("if"), [sym("and"), [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("cw")], 80], 0], [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc_io"), 130304]], 0], 0]], max_slm, 63]]]], [sym("if"), [sym("<"), sym("stk_io"), sym("slm_io")], [sym("progn"), [sym("if"), [sym("!="), [sym("xchg"), sym("i64"), [sym("i64->ptr"), sym("cw")], 0, 1], 0], [sym("call-void"), "rt_spin_lock", sym("cw")]], [sym("if"), [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("act")], 216], 0], [sym("let"), [[sym("nx_a"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cw")], 8]]], [sym("if"), [sym("and"), [sym("!="), sym("nx_a"), 0], [sym("!="), sym("nx_a"), sym("act")], [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("nx_a")], 24], 0], [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("nx_a")], 32], 0]], [sym("let*"), [[sym("nx2"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("nx_a")], 56]], [sym("ql_io"), sym("i64"), [sym("-"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cw")], 152], 1]], [sym("ntc_io"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("nx_a")], 32]]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("nx_a")], 56, 0], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cw")], 8, sym("nx2")], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cw")], 152, sym("ql_io")], [sym("if"), [sym("=="), sym("ql_io"), 0], [sym("if"), [sym("and"), [sym("<="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc_io"), 128064]], 0], [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc_io"), 127936]], 0]], [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc_io"), 130304]], 0], 0]], [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("cw")], 160, 1]]], [sym("if"), [sym("=="), sym("nx2"), 0], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cw")], 16, 0]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("act")], 16, 5], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("act")], 120, [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 120], 1]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("act")], 128, 0], [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("ntc_io"), 122896]], 0, sym("cw")], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("nx_a")], 16, 1], [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("ntc_io"), 122912]], 0, 0], [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("ntc_io"), 122928]], 0, 0], [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("ntc_io"), 122880]], 0, [sym("if"), [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("nx_a")], 192], 2], 0, [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_slice_budget"]], 0]]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cw")], 88, sym("nx_a")], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cw")], 96, [sym("-"), sym("cw"), 64]], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("cw")], 120, [sym("+"), sym("stk_io"), 1]], [sym("set!"), sym("handed_io"), 1], [sym("call-void"), "rt_acr_ctx_switch", [sym("+"), sym("act"), 24], [sym("load"), sym("i64"), [sym("i64->ptr"), sym("nx_a")], 24], sym("ntc_io")], [sym("let"), [[sym("w2_io"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 122896]], 0]]], [sym("if"), [sym("!="), sym("w2_io"), 0], [sym("let"), [[sym("pr_io"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w2_io")], 96]]], [sym("if"), [sym("!="), sym("pr_io"), 0], [sym("progn"), [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w2_io")], 96, 0], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("pr_io")], 64, 0]]]]]], [sym("if"), [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 128], 0], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("act")], 128, 0], [sym("if"), [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("act")], 216], 0], [sym("xchg"), sym("i64"), [sym("i64->ptr"), sym("act")], 216, 0]]], [sym("if"), [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("act")], 192], 2], [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 122880]], 0, 0]]], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("cw")], 0, 0]]], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("cw")], 0, 0]]]]]], [sym("if"), [sym("=="), sym("handed_io"), 0], [sym("call-void"), "rt_acr_park_wait_io", sym("act")]]]

# Return the adaptive post-run spin form (brief <=8w pre-spin + single-spinner acr_idle_spinner slot).
def xa_acr_links_worker_spin():
    return [
        sym("if"),
        [sym("and"), [sym("=="), sym("act"), 0], [sym("!="), sym("ran"), 0], [sym("=="), sym("sim"), 0]],
        [
            sym("let"),
            [[sym("spin_ok"), sym("i64"), 1]],
            [
                sym("impl"),
                [sym("acr-no-reactor"), [sym("progn")]],
                [
                    sym("portable"),
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("!="), [sym("call"), "rt_acr_reactor_shard_has_waiters", sym("w")], 0],
                            [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pdl_i")], 0], 0]
                        ],
                        [sym("set!"), sym("spin_ok"), 0]
                    ]
                ]
            ],
            [
                sym("if"),
                [sym("!="), sym("spin_ok"), 0],
                [
                    sym("let"),
                    [
                        [sym("sp"), sym("i64"), 0],
                        [
                            sym("nw_sp"),
                            sym("i64"),
                            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_nworkers"]], 0]
                        ],
                        [sym("spa"), sym("i64"), [sym("sym-addr"), "acr_idle_spinner"]]
                    ],
                    [
                        sym("if"),
                        [sym("and"), [sym(">"), sym("nw_sp"), 1], [sym("<="), sym("nw_sp"), 8]],
                        [
                            sym("let"),
                            [[sym("ps"), sym("i64"), 0]],
                            [
                                sym("while"),
                                [sym("<"), sym("ps"), 512],
                                [
                                    sym("if"),
                                    [
                                        sym("or"),
                                        [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("w")], 80], 0],
                                        [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("w")], 8], 0],
                                        [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 130304]], 0], 0],
                                        [
                                            sym(">"),
                                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 128064]], 0],
                                            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 127936]], 0]
                                        ]
                                    ],
                                    [sym("break")]
                                ],
                                [sym("spin-hint")],
                                [sym("set!"), sym("ps"), [sym("+"), sym("ps"), 1]]
                            ],
                            [
                                sym("if"),
                                [
                                    sym("or"),
                                    [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("w")], 80], 0],
                                    [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("w")], 8], 0],
                                    [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 130304]], 0], 0],
                                    [
                                        sym(">"),
                                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 128064]], 0],
                                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 127936]], 0]
                                    ]
                                ],
                                [sym("continue")]
                            ]
                        ]
                    ],
                    [sym("xchg"), sym("i64"), [sym("i64->ptr"), sym("spa")], 0, sym("w")],
                    [
                        sym("while"),
                        [sym("<"), sym("sp"), 4096],
                        [
                            sym("if"),
                            [
                                sym("or"),
                                [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("w")], 80], 0],
                                [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("w")], 8], 0],
                                [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 130304]], 0], 0],
                                [
                                    sym(">"),
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 128064]], 0],
                                    [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 127936]], 0]
                                ],
                                [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("spa")], 0], sym("w")]
                            ],
                            [sym("break")]
                        ],
                        [sym("spin-hint")],
                        [
                            sym("if"),
                            [sym("=="), [sym("and"), sym("sp"), 255], 255],
                            [
                                sym("progn"),
                                [sym("set!"), sym("act"), [sym("call"), "rt_acr_try_steal", sym("w"), 0]],
                                [sym("if"), [sym("!="), sym("act"), 0], [sym("break")]]
                            ]
                        ],
                        [sym("set!"), sym("sp"), [sym("+"), sym("sp"), 1]]
                    ],
                    [
                        sym("let-mv"),
                        [[sym("_sp_old"), sym("i64")], [sym("_sp_ok"), sym("b1")]],
                        [sym("cas"), sym("i64"), [sym("i64->ptr"), sym("spa")], 0, sym("w"), 0],
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym("=="), sym("act"), 0],
                                [
                                    sym("or"),
                                    [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("w")], 80], 0],
                                    [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("w")], 8], 0],
                                    [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 130304]], 0], 0],
                                    [
                                        sym(">"),
                                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 128064]], 0],
                                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 127936]], 0]
                                    ]
                                ]
                            ],
                            [sym("continue")]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Return the ACR supervision and remote-monitor runtime routines in manifest order.
def xa_acr_links_routines():
    return xa_append_fast(
        xa_acr_links_link_nodes(),
        xa_append_fast(
            xa_acr_links_exit_delivery(),
            xa_append_fast(
                xa_acr_links_link_api(),
                xa_append_fast(
                    xa_acr_links_exit_propagation(),
                    xa_append_fast(
                        xa_acr_links_remote_monitor_nodes(),
                        xa_append_fast(
                            xa_acr_links_remote_monitor_delivery(),
                            xa_append_fast(
                                xa_acr_links_remote_monitor_cleanup(),
                                xa_append_fast(
                                    xa_acr_links_remote_watcher_registry(),
                                    xa_append_fast(
                                        xa_acr_links_remote_watch_exit(),
                                        xa_append_fast(
                                            xa_acr_links_glane_routines(),
                                            xa_append_fast(
                                                xa_acr_links_fast_helpers(),
                                                xa_append_fast(
                                                    xa_acr_links_park_direct(),
                                                    xa_append_fast(
                                                        xa_acr_links_fast_msg(),
                                                        xa_append_fast(
                                                            xa_acr_links_nur_pool_core(),
                                                            xa_append_fast(
                                                                xa_acr_links_nur_pool_maint(),
                                                                xa_append_fast(
                                                                    xa_acr_links_slab_hyst(),
                                                                    xa_append_fast(xa_acr_links_inbox_core(), xa_acr_links_inbox_ops())
                                                                )
                                                            )
                                                        )
                                                    )
                                                )
                                            )
                                        )
                                    )
                                )
                            )
                        )
                    )
                )
            )
        )
    )

# Return the exact signature allowlist matching every (routine ...) in xa-acr-links-routines.
def xa_acr_links_expected_sigs():
    return [
        ["rt_acr_otp_link_has_locked", ["i64", "i64"], ["i64"]],
        ["rt_acr_otp_link_remove_locked", ["i64", "i64"], ["i64"]],
        ["rt_acr_otp_link_remove_lid_locked", ["i64", "i64"], ["i64"]],
        ["rt_acr_otp_link_mark_locked", ["i64", "i64"], ["i64"]],
        ["rt_acr_otp_link_unmark_locked", ["i64", "i64"], ["i64"]],
        ["rt_acr_otp_force_exit", ["i64"], None],
        ["rt_acr_otp_deliver_exit_sym", ["i64", "i64", "i64"], None],
        ["rt_acr_link", ["val"], ["val"]],
        ["rt_acr_unlink", ["val"], ["val"]],
        ["rt_acr_pid_alive", ["val"], ["val"]],
        ["rt_acr_trap_exit", ["val"], ["val"]],
        ["rt_acr_exit_signal", ["val", "val"], ["val"]],
        ["rt_acr_propagate_links", ["i64", "i64"], None],
        ["rt_acr_conn_alloc", None, ["i64"]],
        ["rt_acr_conn_release", ["i64"], None],
        ["rt_acr_conn_close", ["i64"], None],
        ["rt_acr_rmon_alloc", None, ["i64"]],
        ["rt_acr_rmon_free", ["i64"], None],
        ["rt_acr_rmon_add", ["i64", "i64", "i64", "i64", "i64", "i64"], ["i64"]],
        ["rt_acr_rmon_take_node", ["i64", "i64"], ["i64"]],
        ["rt_acr_deliver_rmon_down", ["i64", "i64", "i64", "i64"], None],
        ["rt_acr_rmon_handle_down", ["i64", "i64", "i64", "i64", "i64"], None],
        ["rt_acr_rmon_flush_node_gen", ["i64", "i64"], None],
        ["rt_acr_rmon_purge_watcher", ["i64"], None],
        ["rt_acr_rwatch_alloc", None, ["i64"]],
        ["rt_acr_rwatch_free", ["i64"], None],
        ["rt_acr_rwatch_attach", ["i64", "i64", "i64", "i64", "i64", "i64"], ["i64"]],
        ["rt_acr_rwatch_remove", ["i64", "i64", "i64", "i64", "i64"], None],
        ["rt_acr_rwatch_purge_conn", ["i64"], None],
        ["rt_acr_rwatch_on_exit", ["i64", "i64"], None],
        ["rt_acr_demonitor", ["val"], ["val"]],
        ["rt_acr_mlane_ret_one", ["i64"], None],
        ["rt_acr_mlane_free_list", ["i64"], None],
        ["rt_acr_glane_wake", ["i64"], None],
        ["rt_acr_glane_push", ["i64", "i64"], ["i64"]],
        ["rt_acr_glane_spill_locked", ["i64"], ["i64"]],
        ["rt_acr_alloc_lid", None, ["i64"]],
        ["rt_acr_wsc_set", ["i64", "i64", "i64"], None],
        ["rt_acr_wsc_clear", ["i64"], None],
        ["rt_acr_nursery_direct_p", ["i64", "i64", "i64"], ["i64"]],
        ["rt_acr_park_evac_direct", ["i64", "i64"], ["i64"]],
        ["rt_acr_deliver_imm_wake", ["i64", "i64", "i64"], ["i64"]],
        ["rt_acr_deliver_imm_fast", ["i64", "i64", "i64"], ["i64"]],
        ["rt_acr_recv_stash_take", None, ["val"]],
        ["rt_acr_recv_stash_put", ["val"], ["val"]],
        ["rt_acr_pool_lock", ["i64"], None],
        ["rt_acr_nur_bucket", ["i64"], ["i64"]],
        ["rt_acr_nur_pool_cap", None, ["i64"]],
        ["rt_acr_nur_pool_reserve", ["i64", "i64"], ["i64"]],
        ["rt_acr_nur_alloc", ["i64"], ["i64"]],
        ["rt_acr_nur_free", ["i64", "i64"], None],
        ["rt_acr_nur_keep_floor", None, ["i64"]],
        ["rt_acr_nur_bkt_idle", ["i64", "i64"], ["i64"]],
        ["rt_acr_nur_trim_due", None, ["i64"]],
        ["rt_acr_nur_pool_trim_idle", ["i64", "i64", "i64", "i64"], None],
        ["rt_acr_nur_pool_drain", None, None],
        ["rt_acr_slab_trim_ready", None, ["i64"]],
        ["rt_acr_slab_trim_due", None, ["i64"]],
        ["rt_acr_cap_trim_ready", None, ["i64"]],
        ["rt_acr_cap_trim_due", None, ["i64"]],
        ["rt_acr_all_trim_due", None, ["i64"]],
        ["rt_acr_inbox_push", ["i64", "i64", "i64"], ["i64"]],
        ["rt_acr_inbox_wake", ["i64", "i64"], None],
        ["rt_acr_inbox_drain", ["i64", "i64"], ["i64"]],
        ["rt_acr_inbox_steal", ["i64", "i64", "i64", "i64", "i64"], ["i64"]],
        ["rt_acr_deliver_remote_lf", ["i64", "i64", "i64", "i64", "i64", "i64", "i64", "i64"], ["i64"]],
        ["rt_acr_spawn_enqueue", ["i64", "i64", "i64"], None]
    ]

