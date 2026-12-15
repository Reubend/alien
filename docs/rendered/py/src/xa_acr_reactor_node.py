# [Alien pure view (python) | 16 fns, 0 structs | 0 effectful]
# Alien semantics helpers used below
class _AlSym:  # an Alien symbol: interned by name, so == / is / case compare symbols by name (never equal to a string)
    __slots__ = ("name",)
    def __init__(self, name): self.name = name
    def __repr__(self): return self.name
_al_syms = {}
def sym(s): return _al_syms.setdefault(s, _AlSym(s))

# Return additional static .data forms for distributed node diagnostics and ALNODE02 handshake labels.
def xa_acr_reactor_node_data_forms():
    return [
        [
            sym("data"),
            "acr_d_node_msg_cookie",
            "string",
            "node-listen/node-connect require env ALIEN_NODE_COOKIE (shared secret, 16..256 bytes)\n"
        ],
        [sym("data"), "acr_d_node_msg_net_err", "string", "ACR node network error\n"],
        [
            sym("data"),
            "acr_d_node_msg_no_peer",
            "string",
            "send: no node-connect connection to the destination node\n"
        ],
        [
            sym("data"),
            "acr_d_node_msg_send_err",
            "string",
            "send: remote node connection failed or stayed full for 1 s (dropped; node-connect again)\n"
        ],
        [
            sym("data"),
            "acr_d_node_msg_bind_err",
            "string",
            "node-listen: cannot bind or listen on the node port (address already in use?)\n"
        ],
        [
            sym("data"),
            "acr_d_node_msg_host",
            "string",
            "node-connect: host must be a dotted-quad IPv4 address or localhost\n"
        ],
        [
            sym("data"),
            "acr_d_node_msg_auth",
            "string",
            "node-connect: peer failed ALIEN_NODE_COOKIE authentication (wrong cookie, or not an Alien node)\n"
        ],
        [
            sym("data"),
            "acr_d_node_msg_nc_cap",
            "string",
            "node-connect: listener closed or refused the connection (listener at capacity, or not an Alien node); retry later\n"
        ],
        [
            sym("data"),
            "acr_d_node_msg_nc_to",
            "string",
            "node-connect: timed out waiting for the listener's handshake greeting (not an Alien node, or listener overloaded)\n"
        ],
        [
            sym("data"),
            "acr_d_node_msg_nc_sh",
            "string",
            "node-connect: truncated handshake greeting (listener closed the connection or timed out mid-greeting; not an Alien node?)\n"
        ],
        [
            sym("data"),
            "acr_d_node_msg_nc_rst",
            "string",
            "node-connect: network error during the handshake (connection reset)\n"
        ],
        [
            sym("data"),
            "acr_d_node_msg_nc_conn",
            "string",
            "node-connect: cannot reach the listener (connection refused, unreachable, or 10 s connect timeout)\n"
        ],
        [sym("data"), "acr_d_node_msg_clone_err", "string", "ACR node thread creation error\n"],
        [
            sym("data"),
            "acr_d_node_msg_relisten",
            "string",
            "node-listen: this node is already listening (a repeat call needs the same node-id and port 0 or the bound port)\n"
        ],
        [
            sym("data"),
            "acr_d_node_msg_id0",
            "string",
            "node-listen/node-connect: node ids 0 (the local alias of pids minted before node-listen) and 4294967295 (unroutable remote pids) are reserved; use 1..4294967294\n"
        ],
        [sym("data"), "acr_d_node_magic", "raw", [65, 76, 78, 79, 68, 69, 48, 50]],
        [sym("data"), "acr_d_node_lbl_c", "raw", [65, 76, 78, 79, 68, 69, 45, 67]],
        [sym("data"), "acr_d_node_lbl_s", "raw", [65, 76, 78, 79, 68, 69, 45, 83]]
    ]

# Emit node backoff, peer locking, deadline transfers and the client handshake.
# local
def xa_acr_reactor_node_hs_routines():
    return [
        [
            sym("routine"),
            "rt_acr_node_backoff",
            [[sym("wake_ns"), sym("i64")]],
            sym("->"),
            None,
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
                [
                    sym("if"),
                    [sym("=="), sym("act"), 0],
                    [
                        sym("let"),
                        [[sym("ts"), sym("ptr"), [sym("alloca"), 16]]],
                        [sym("store"), sym("i64"), sym("ts"), 0, 0],
                        [sym("store"), sym("i64"), sym("ts"), 8, 50000],
                        [sym("sys-void"), sym("nanosleep"), [sym("ptr->i64"), sym("ts")], 0],
                        [sym("ret")]
                    ]
                ],
                [
                    sym("let*"),
                    [
                        [
                            sym("w"),
                            sym("i64"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 122896]], 0]
                        ],
                        [sym("sched_rsp"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 40]],
                        [sym("sched_tc"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 48]]
                    ],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 122928]], 0, 2],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 122936]], 0, sym("wake_ns")],
                    [
                        sym("call-void"),
                        "rt_acr_ctx_switch",
                        [sym("+"), sym("act"), 24],
                        sym("sched_rsp"),
                        sym("sched_tc")
                    ],
                    [sym("call-void"), "rt_acr_finish_handoff"]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_node_lock_peer",
            [[sym("peer"), sym("i64")], [sym("dl_ns"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("lk"), sym("i64"), [sym("+"), sym("peer"), 16]]],
                [
                    sym("while"),
                    [sym("=="), 1, 1],
                    [
                        sym("if"),
                        [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("lk")], 0], 0],
                        [
                            sym("let-mv"),
                            [[sym("old"), sym("i64")], [sym("ok"), sym("b1")]],
                            [sym("cas"), sym("i64"), [sym("i64->ptr"), sym("lk")], 0, 0, 1],
                            [sym("if"), sym("ok"), [sym("ret"), 0]]
                        ]
                    ],
                    [
                        sym("let"),
                        [[sym("now"), sym("i64"), [sym("call"), "rt_acr_now_ns"]]],
                        [
                            sym("if"),
                            [sym("or"), [sym("<"), sym("now"), 0], [sym(">="), sym("now"), sym("dl_ns")]],
                            [sym("ret"), -1]
                        ],
                        [sym("call-void"), "rt_acr_node_backoff", [sym("+"), sym("now"), 50000]]
                    ]
                ],
                [sym("ret"), -1]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_node_wait_dl",
            [[sym("fd"), sym("i64")], [sym("events"), sym("i64")], [sym("dl_ns"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("now"), sym("i64"), [sym("call"), "rt_acr_now_ns"]]],
                [
                    sym("if"),
                    [sym("or"), [sym("<"), sym("now"), 0], [sym(">="), sym("now"), sym("dl_ns")]],
                    [sym("ret"), 0]
                ],
                [
                    sym("let"),
                    [
                        [
                            sym("wms"),
                            sym("i64"),
                            [sym("sdiv"), [sym("+"), [sym("-"), sym("dl_ns"), sym("now")], 999999], 1000000]
                        ]
                    ],
                    [
                        sym("tailcall"),
                        "rt_acr_reactor_wait_fd",
                        sym("fd"),
                        sym("events"),
                        [sym("if"), [sym("<"), sym("wms"), 1], 1, sym("wms")]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_node_xfer",
            [
                [sym("fd"), sym("i64")],
                [sym("buf"), sym("i64")],
                [sym("n"), sym("i64")],
                [sym("is_write"), sym("i64")],
                [sym("dl_ns"), sym("i64")]
            ],
            sym("->"),
            [sym("i64"), sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("off"), sym("i64"), 0], [sym("rc"), sym("i64"), 0]],
                [
                    sym("while"),
                    [sym("<"), sym("off"), sym("n")],
                    [
                        sym("if"),
                        [sym("!="), sym("is_write"), 0],
                        [
                            sym("set!"),
                            sym("rc"),
                            [
                                sym("sys"),
                                sym("sendto"),
                                sym("fd"),
                                [sym("+"), sym("buf"), sym("off")],
                                [sym("-"), sym("n"), sym("off")],
                                16448,
                                0,
                                0
                            ]
                        ],
                        [
                            sym("set!"),
                            sym("rc"),
                            [
                                sym("sys"),
                                sym("recvfrom"),
                                sym("fd"),
                                [sym("+"), sym("buf"), sym("off")],
                                [sym("-"), sym("n"), sym("off")],
                                64,
                                0,
                                0
                            ]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym(">"), sym("rc"), 0],
                        [sym("set!"), sym("off"), [sym("+"), sym("off"), sym("rc")]],
                        [
                            sym("if"),
                            [sym("!="), sym("rc"), -4],
                            [
                                sym("progn"),
                                [sym("if"), [sym("=="), sym("rc"), 0], [sym("ret"), sym("off"), 0]],
                                [sym("if"), [sym("!="), sym("rc"), -11], [sym("ret"), sym("off"), sym("rc")]],
                                [
                                    sym("let"),
                                    [
                                        [
                                            sym("wr"),
                                            sym("i64"),
                                            [
                                                sym("call"),
                                                "rt_acr_node_wait_dl",
                                                sym("fd"),
                                                [sym("if"), [sym("!="), sym("is_write"), 0], 4, 1],
                                                sym("dl_ns")
                                            ]
                                        ]
                                    ],
                                    [sym("if"), [sym("=="), sym("wr"), 0], [sym("ret"), sym("off"), -11]],
                                    [sym("if"), [sym("<"), sym("wr"), 0], [sym("ret"), sym("off"), sym("wr")]]
                                ]
                            ]
                        ]
                    ]
                ],
                [sym("ret"), sym("off"), 1]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_node_client_hs",
            [[sym("fd"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let-mv"),
                [[sym("ck_p"), sym("i64")], [sym("ck_l"), sym("i64")]],
                [sym("call"), "rt_w2p_cookie_get"],
                [sym("if"), [sym("=="), sym("ck_p"), 0], [sym("ret"), 0]]
            ],
            [
                sym("let*"),
                [
                    [sym("sbuf"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 40]]],
                    [sym("ns_p"), sym("i64"), [sym("+"), sym("sbuf"), 8]],
                    [sym("cbuf"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 64]]],
                    [sym("cmac_p"), sym("i64"), [sym("+"), sym("cbuf"), 32]],
                    [sym("smac_rx"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 32]]],
                    [sym("smac_exp"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 32]]],
                    [sym("now1"), sym("i64"), [sym("call"), "rt_acr_now_ns"]]
                ],
                [sym("if"), [sym("<"), sym("now1"), 0], [sym("ret"), 5]],
                [
                    sym("let-mv"),
                    [[sym("g1"), sym("i64")], [sym("s1"), sym("i64")]],
                    [
                        sym("call"),
                        "rt_acr_node_xfer",
                        sym("fd"),
                        sym("sbuf"),
                        40,
                        0,
                        [sym("+"), sym("now1"), 5000000000]
                    ],
                    [
                        sym("if"),
                        [sym("!="), sym("s1"), 1],
                        [
                            sym("progn"),
                            [sym("if"), [sym(">"), sym("g1"), 0], [sym("ret"), 4]],
                            [sym("if"), [sym("=="), sym("s1"), 0], [sym("ret"), 2]],
                            [sym("if"), [sym("=="), sym("s1"), -11], [sym("ret"), 3]],
                            [sym("ret"), 5]
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [
                        sym("!="),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sbuf")], 0],
                        [
                            sym("load"),
                            sym("i64"),
                            [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "acr_d_node_magic"]]],
                            0
                        ]
                    ],
                    [sym("ret"), 0]
                ],
                [sym("if"), [sym("!="), [sym("sys"), sym("getrandom"), sym("cbuf"), 32, 0], 32], [sym("ret"), 0]],
                [
                    sym("if"),
                    [
                        sym("=="),
                        [
                            sym("call"),
                            "rt_w2p_mac",
                            [sym("val->i64"), [sym("data"), "acr_d_node_lbl_c"]],
                            sym("ns_p"),
                            sym("cbuf"),
                            sym("cmac_p")
                        ],
                        0
                    ],
                    [sym("ret"), 0]
                ],
                [
                    sym("let"),
                    [[sym("now2"), sym("i64"), [sym("call"), "rt_acr_now_ns"]]],
                    [sym("if"), [sym("<"), sym("now2"), 0], [sym("ret"), 5]],
                    [
                        sym("let-mv"),
                        [[sym("g2"), sym("i64")], [sym("s2"), sym("i64")]],
                        [
                            sym("call"),
                            "rt_acr_node_xfer",
                            sym("fd"),
                            sym("cbuf"),
                            64,
                            1,
                            [sym("+"), sym("now2"), 5000000000]
                        ],
                        [sym("if"), [sym("!="), sym("s2"), 1], [sym("ret"), 5]]
                    ]
                ],
                [
                    sym("let"),
                    [[sym("now3"), sym("i64"), [sym("call"), "rt_acr_now_ns"]]],
                    [sym("if"), [sym("<"), sym("now3"), 0], [sym("ret"), 5]],
                    [
                        sym("let-mv"),
                        [[sym("g3"), sym("i64")], [sym("s3"), sym("i64")]],
                        [
                            sym("call"),
                            "rt_acr_node_xfer",
                            sym("fd"),
                            sym("smac_rx"),
                            32,
                            0,
                            [sym("+"), sym("now3"), 5000000000]
                        ],
                        [sym("if"), [sym("!="), sym("s3"), 1], [sym("ret"), [sym("if"), [sym(">"), sym("g3"), 0], 2, 0]]]
                    ]
                ],
                [
                    sym("if"),
                    [
                        sym("=="),
                        [
                            sym("call"),
                            "rt_w2p_mac",
                            [sym("val->i64"), [sym("data"), "acr_d_node_lbl_s"]],
                            sym("cbuf"),
                            sym("ns_p"),
                            sym("smac_exp")
                        ],
                        0
                    ],
                    [sym("ret"), 0]
                ],
                [
                    sym("if"),
                    [sym("=="), [sym("call"), "rt_w2p_ct_eq", sym("smac_exp"), sym("smac_rx"), 32], 0],
                    [sym("ret"), 0]
                ],
                [sym("ret"), 1]
            ]
        ]
    ]

# Emit node dialing, peer lookup and fd drop.
# local
def xa_acr_reactor_node_dial_routines():
    return [
        [
            sym("routine"),
            "rt_acr_node_dial",
            [[sym("fd"), sym("i64")], [sym("ip"), sym("i64")], [sym("pi"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("one"), sym("ptr"), [sym("alloca"), 8]], [sym("sa"), sym("ptr"), [sym("alloca"), 16]]],
                [sym("store"), sym("i32"), sym("one"), 0, [sym("trunc"), sym("i32"), 1]],
                [sym("sys-void"), sym("setsockopt"), sym("fd"), 6, 1, [sym("ptr->i64"), sym("one")], 4],
                [sym("memset"), sym("sa"), [sym("trunc"), sym("i8"), 0], 16],
                [sym("store"), sym("i16"), sym("sa"), 0, [sym("trunc"), sym("i16"), 2]],
                [sym("store"), sym("i8"), sym("sa"), 2, [sym("trunc"), sym("i8"), [sym("shr"), sym("pi"), 8]]],
                [sym("store"), sym("i8"), sym("sa"), 3, [sym("trunc"), sym("i8"), sym("pi")]],
                [sym("store"), sym("i32"), sym("sa"), 4, [sym("trunc"), sym("i32"), sym("ip")]],
                [
                    sym("let"),
                    [[sym("rc"), sym("i64"), [sym("sys"), sym("connect"), sym("fd"), [sym("ptr->i64"), sym("sa")], 16]]],
                    [
                        sym("if"),
                        [sym("!="), sym("rc"), 0],
                        [
                            sym("progn"),
                            [
                                sym("if"),
                                [sym("and"), [sym("!="), sym("rc"), -115], [sym("!="), sym("rc"), -114], [sym("!="), sym("rc"), -4]],
                                [sym("ret"), 6]
                            ],
                            [
                                sym("let"),
                                [[sym("now"), sym("i64"), [sym("call"), "rt_acr_now_ns"]]],
                                [sym("if"), [sym("<"), sym("now"), 0], [sym("ret"), 6]],
                                [
                                    sym("if"),
                                    [
                                        sym("=="),
                                        [sym("call"), "rt_acr_connect_wait", sym("fd"), 10000, [sym("+"), sym("now"), 10000000000]],
                                        0
                                    ],
                                    [sym("ret"), 6]
                                ]
                            ]
                        ]
                    ]
                ],
                [sym("tailcall"), "rt_acr_node_client_hs", sym("fd")]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_node_peer_get",
            [[sym("ni"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("plk"), sym("i64"), [sym("sym-addr"), "rt_peer_lock"]],
                    [sym("bkt"), sym("i64"), [sym("and"), sym("ni"), 255]],
                    [sym("bkts_i"), sym("i64"), [sym("sym-addr"), "rt_peer_buckets"]],
                    [sym("peer"), sym("i64"), 0]
                ],
                [sym("call-void"), "rt_spin_lock", sym("plk")],
                [sym("call-void"), "rt_w2p_tc_lock_set", 64],
                [
                    sym("let"),
                    [
                        [
                            sym("cur"),
                            sym("i64"),
                            [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("bkts_i")], sym("bkt"), 8, 0]
                        ]
                    ],
                    [
                        sym("while"),
                        [sym("!="), sym("cur"), 0],
                        [
                            sym("if"),
                            [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0], sym("ni")],
                            [sym("break")]
                        ],
                        [sym("set!"), sym("cur"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 24]]
                    ],
                    [
                        sym("if"),
                        [sym("!="), sym("cur"), 0],
                        [sym("set!"), sym("peer"), sym("cur")],
                        [
                            sym("let"),
                            [[sym("new_p"), sym("i64"), [sym("call"), "rt_perm_alloc_try", 48]]],
                            [
                                sym("if"),
                                [sym("!="), sym("new_p"), 0],
                                [
                                    sym("let"),
                                    [[sym("np"), sym("ptr"), [sym("i64->ptr"), sym("new_p")]]],
                                    [sym("store"), sym("i64"), sym("np"), 0, sym("ni")],
                                    [sym("store-rel"), sym("i64"), sym("np"), 8, -1],
                                    [sym("store"), sym("i64"), sym("np"), 16, 0],
                                    [
                                        sym("store"),
                                        sym("i64"),
                                        sym("np"),
                                        24,
                                        [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("bkts_i")], sym("bkt"), 8, 0]
                                    ],
                                    [sym("store-rel"), sym("i64"), sym("np"), 32, 0],
                                    [sym("store"), sym("i64"), sym("np"), 40, 0],
                                    [sym("storex"), sym("i64"), [sym("i64->ptr"), sym("bkts_i")], sym("bkt"), 8, 0, sym("new_p")],
                                    [sym("set!"), sym("peer"), sym("new_p")]
                                ]
                            ]
                        ]
                    ]
                ],
                [sym("call-void"), "rt_w2p_tc_lock_clr", 64],
                [sym("call-void"), "rt_spin_unlock", sym("plk")],
                [sym("ret"), sym("peer")]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_node_drop_fd_locked",
            [[sym("peer"), sym("i64")], [sym("fd"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [sym("call-void"), "rt_acr_reactor_del_fd", sym("fd"), 0],
            [sym("sys-void"), sym("shutdown"), sym("fd"), 2],
            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("peer")], 8, -1]
        ]
    ]

# Emit frame writes and remote sends.
# local
def xa_acr_reactor_node_send_routines():
    return [
        [
            sym("routine"),
            "rt_acr_node_write_frame",
            [
                [sym("peer"), sym("i64")],
                [sym("hdr"), sym("i64")],
                [sym("enc"), sym("i64")],
                [sym("plen"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("mh"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 56]]],
                    [sym("iov"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 32]]],
                    [sym("lk"), sym("i64"), [sym("+"), sym("peer"), 16]],
                    [sym("total"), sym("i64"), [sym("+"), sym("plen"), 12]],
                    [sym("dl"), sym("i64"), 0],
                    [sym("off"), sym("i64"), 0],
                    [sym("got"), sym("i64"), 0],
                    [sym("fd"), sym("i64"), -1]
                ],
                [sym("memset"), [sym("i64->ptr"), sym("mh")], [sym("trunc"), sym("i8"), 0], 56],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("mh")], 16, sym("iov")],
                [
                    sym("while"),
                    [sym("=="), sym("got"), 0],
                    [
                        sym("if"),
                        [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("lk")], 0], 0],
                        [
                            sym("let-mv"),
                            [[sym("old"), sym("i64")], [sym("ok"), sym("b1")]],
                            [sym("cas"), sym("i64"), [sym("i64->ptr"), sym("lk")], 0, 0, 1],
                            [sym("if"), sym("ok"), [sym("set!"), sym("got"), 1]]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("=="), sym("got"), 0],
                        [
                            sym("let"),
                            [[sym("now"), sym("i64"), [sym("call"), "rt_acr_now_ns"]]],
                            [sym("if"), [sym("<"), sym("now"), 0], [sym("ret"), 1]],
                            [sym("if"), [sym("=="), sym("dl"), 0], [sym("set!"), sym("dl"), [sym("+"), sym("now"), 999999999]]],
                            [sym("if"), [sym(">="), sym("now"), sym("dl")], [sym("ret"), 1]],
                            [sym("call-void"), "rt_acr_node_backoff", [sym("+"), sym("now"), 50000]]
                        ]
                    ]
                ],
                [sym("set!"), sym("fd"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("peer")], 8]],
                [
                    sym("if"),
                    [sym("<"), sym("fd"), 0],
                    [sym("progn"), [sym("call-void"), "rt_spin_unlock", sym("lk")], [sym("ret"), 1]]
                ],
                [
                    sym("while"),
                    [sym("=="), 1, 1],
                    [
                        sym("if"),
                        [sym("<"), sym("off"), 12],
                        [
                            sym("progn"),
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("iov")], 0, [sym("+"), sym("hdr"), sym("off")]],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("iov")], 8, [sym("-"), 12, sym("off")]],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("iov")], 16, [sym("+"), sym("enc"), 24]],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("iov")], 24, sym("plen")],
                            [
                                sym("store"),
                                sym("i64"),
                                [sym("i64->ptr"), sym("mh")],
                                24,
                                [sym("if"), [sym(">"), sym("plen"), 0], 2, 1]
                            ]
                        ],
                        [
                            sym("progn"),
                            [
                                sym("store"),
                                sym("i64"),
                                [sym("i64->ptr"), sym("iov")],
                                0,
                                [sym("+"), [sym("+"), sym("enc"), 12], sym("off")]
                            ],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("iov")], 8, [sym("-"), sym("total"), sym("off")]],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("mh")], 24, 1]
                        ]
                    ],
                    [
                        sym("let"),
                        [[sym("rc"), sym("i64"), [sym("call"), "rt_acr_sys_sendmsg", sym("fd"), sym("mh"), 16448]]],
                        [
                            sym("if"),
                            [sym(">"), sym("rc"), 0],
                            [
                                sym("progn"),
                                [sym("set!"), sym("off"), [sym("+"), sym("off"), sym("rc")]],
                                [
                                    sym("if"),
                                    [sym(">="), sym("off"), sym("total")],
                                    [sym("progn"), [sym("call-void"), "rt_spin_unlock", sym("lk")], [sym("ret"), 0]]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("!="), sym("rc"), -4],
                                [
                                    sym("progn"),
                                    [
                                        sym("if"),
                                        [sym("=="), sym("rc"), -11],
                                        [
                                            sym("progn"),
                                            [
                                                sym("if"),
                                                [sym("=="), sym("dl"), 0],
                                                [
                                                    sym("let"),
                                                    [[sym("now0"), sym("i64"), [sym("call"), "rt_acr_now_ns"]]],
                                                    [
                                                        sym("set!"),
                                                        sym("dl"),
                                                        [sym("if"), [sym("<"), sym("now0"), 0], 1, [sym("+"), sym("now0"), 999999999]]
                                                    ]
                                                ]
                                            ],
                                            [
                                                sym("if"),
                                                [sym(">"), [sym("call"), "rt_acr_node_wait_dl", sym("fd"), 4, sym("dl")], 0],
                                                [sym("continue")]
                                            ]
                                        ]
                                    ],
                                    [
                                        sym("let"),
                                        [
                                            [sym("pnid"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("peer")], 0]],
                                            [sym("cgen"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("peer")], 32]]
                                        ],
                                        [sym("call-void"), "rt_acr_node_drop_fd_locked", sym("peer"), sym("fd")],
                                        [sym("call-void"), "rt_spin_unlock", sym("lk")],
                                        [sym("call-void"), "rt_acr_rmon_flush_node_gen", sym("pnid"), sym("cgen")],
                                        [sym("ret"), 1]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ],
                [sym("ret"), 1]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_node_send_remote",
            [[sym("raw_pid"), sym("i64")], [sym("dst_node"), sym("i64")], [sym("msg"), sym("val")]],
            sym("->"),
            [sym("val")],
            [
                sym("let"),
                [[sym("peer"), sym("i64"), [sym("call"), "rt_w2p_peer_lookup", sym("dst_node")]]],
                [
                    sym("if"),
                    [sym("=="), sym("peer"), 0],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_node_msg_no_peer"]],
                        [sym("ret"), [None]]
                    ]
                ],
                [sym("call-void"), "rt_acr_reactor_ensure"],
                [
                    sym("let*"),
                    [
                        [sym("enc"), sym("i64"), [sym("call"), "rt_wire_encode", sym("msg"), 1]],
                        [
                            sym("plen"),
                            sym("i64"),
                            [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("enc")], 16], 4294967295]
                        ],
                        [sym("hdr"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 16]]]
                    ],
                    [
                        sym("store"),
                        sym("i32"),
                        [sym("i64->ptr"), sym("hdr")],
                        0,
                        [sym("trunc"), sym("i32"), sym("plen")]
                    ],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("hdr")], 4, sym("raw_pid")],
                    [
                        sym("let"),
                        [
                            [
                                sym("st"),
                                sym("i64"),
                                [sym("call"), "rt_acr_node_write_frame", sym("peer"), sym("hdr"), sym("enc"), sym("plen")]
                            ]
                        ],
                        [sym("call-void"), "rt_w2p_msg_free", sym("enc")],
                        [
                            sym("if"),
                            [sym("!="), sym("st"), 0],
                            [
                                sym("progn"),
                                [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_node_msg_send_err"]],
                                [sym("ret"), [None]]
                            ]
                        ],
                        [sym("ret"), sym("msg")]
                    ]
                ]
            ]
        ]
    ]

# Emit monitor requests, deadline reads, control writes and control job allocation.
# local
def xa_acr_reactor_node_ctrl_io_routines():
    return [
        [
            sym("routine"),
            "rt_acr_node_send_mon_req",
            [
                [sym("raw_pid"), sym("i64")],
                [sym("dst_node"), sym("i64")],
                [sym("peer"), sym("i64")],
                [sym("my_node"), sym("i64")],
                [sym("my_lid"), sym("i64")],
                [sym("ref"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("now0"), sym("i64"), [sym("call"), "rt_acr_now_ns"]]],
                [sym("if"), [sym("<"), sym("now0"), 0], [sym("ret"), 0]],
                [
                    sym("let"),
                    [
                        [sym("dl"), sym("i64"), [sym("+"), sym("now0"), 999999999]],
                        [sym("lk"), sym("i64"), [sym("+"), sym("peer"), 16]]
                    ],
                    [
                        sym("if"),
                        [sym("!="), [sym("call"), "rt_acr_node_lock_peer", sym("peer"), sym("dl")], 0],
                        [sym("ret"), 0]
                    ],
                    [
                        sym("let"),
                        [
                            [sym("fd"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("peer")], 8]],
                            [sym("cgen"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("peer")], 32]]
                        ],
                        [
                            sym("if"),
                            [sym("or"), [sym("<"), sym("fd"), 0], [sym("<="), sym("cgen"), 0]],
                            [sym("progn"), [sym("call-void"), "rt_spin_unlock", sym("lk")], [sym("ret"), 0]]
                        ],
                        [
                            sym("if"),
                            [
                                sym("=="),
                                [
                                    sym("call"),
                                    "rt_acr_rmon_add",
                                    sym("ref"),
                                    sym("my_node"),
                                    sym("my_lid"),
                                    sym("raw_pid"),
                                    sym("dst_node"),
                                    sym("cgen")
                                ],
                                0
                            ],
                            [sym("progn"), [sym("call-void"), "rt_spin_unlock", sym("lk")], [sym("ret"), -1]]
                        ],
                        [
                            sym("let"),
                            [
                                [sym("cbuf"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 48]]],
                                [sym("mh"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 56]]],
                                [sym("iov"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 16]]],
                                [sym("off"), sym("i64"), 0]
                            ],
                            [
                                sym("store"),
                                sym("i32"),
                                [sym("i64->ptr"), sym("cbuf")],
                                0,
                                [sym("trunc"), sym("i32"), 2147483649]
                            ],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cbuf")], 4, sym("raw_pid")],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cbuf")], 12, sym("my_node")],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cbuf")], 20, sym("my_lid")],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cbuf")], 28, sym("ref")],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cbuf")], 36, 0],
                            [sym("memset"), [sym("i64->ptr"), sym("mh")], [sym("trunc"), sym("i8"), 0], 56],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("mh")], 16, sym("iov")],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("mh")], 24, 1],
                            [
                                sym("while"),
                                [sym("<"), sym("off"), 44],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("iov")], 0, [sym("+"), sym("cbuf"), sym("off")]],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("iov")], 8, [sym("-"), 44, sym("off")]],
                                [
                                    sym("let"),
                                    [[sym("rc"), sym("i64"), [sym("call"), "rt_acr_sys_sendmsg", sym("fd"), sym("mh"), 16448]]],
                                    [
                                        sym("if"),
                                        [sym(">"), sym("rc"), 0],
                                        [sym("set!"), sym("off"), [sym("+"), sym("off"), sym("rc")]],
                                        [
                                            sym("if"),
                                            [sym("!="), sym("rc"), -4],
                                            [
                                                sym("progn"),
                                                [
                                                    sym("if"),
                                                    [sym("=="), sym("rc"), -11],
                                                    [
                                                        sym("if"),
                                                        [sym(">"), [sym("call"), "rt_acr_node_wait_dl", sym("fd"), 4, sym("dl")], 0],
                                                        [sym("continue")]
                                                    ]
                                                ],
                                                [sym("call-void"), "rt_acr_node_drop_fd_locked", sym("peer"), sym("fd")],
                                                [sym("call-void"), "rt_spin_unlock", sym("lk")],
                                                [sym("call-void"), "rt_acr_rmon_flush_node_gen", sym("dst_node"), sym("cgen")],
                                                [sym("ret"), 2]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            [sym("call-void"), "rt_spin_unlock", sym("lk")],
                            [sym("ret"), 1]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_node_read_exact_dl",
            [
                [sym("fd"), sym("i64")],
                [sym("buf"), sym("i64")],
                [sym("n"), sym("i64")],
                [sym("timeout_ns"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("now0"), sym("i64"), [sym("call"), "rt_acr_now_ns"]]],
                [sym("if"), [sym("<"), sym("now0"), 0], [sym("ret"), 0]],
                [
                    sym("let"),
                    [
                        [sym("dl"), sym("i64"), [sym("+"), sym("now0"), sym("timeout_ns")]],
                        [sym("off"), sym("i64"), 0],
                        [sym("pfd_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8]]],
                        [sym("ts_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 16]]]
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
                                        sym("recvfrom"),
                                        sym("fd"),
                                        [sym("+"), sym("buf"), sym("off")],
                                        [sym("-"), sym("n"), sym("off")],
                                        64,
                                        0,
                                        0
                                    ]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym(">"), sym("rc"), 0],
                                [sym("set!"), sym("off"), [sym("+"), sym("off"), sym("rc")]],
                                [
                                    sym("if"),
                                    [sym("!="), sym("rc"), -4],
                                    [
                                        sym("progn"),
                                        [sym("if"), [sym("or"), [sym("=="), sym("rc"), 0], [sym("!="), sym("rc"), -11]], [sym("ret"), 0]],
                                        [
                                            sym("let"),
                                            [[sym("now"), sym("i64"), [sym("call"), "rt_acr_now_ns"]]],
                                            [
                                                sym("if"),
                                                [sym("or"), [sym("<"), sym("now"), 0], [sym(">="), sym("now"), sym("dl")]],
                                                [sym("ret"), 0]
                                            ],
                                            [
                                                sym("let"),
                                                [[sym("rem"), sym("i64"), [sym("-"), sym("dl"), sym("now")]]],
                                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ts_i")], 0, [sym("udiv"), sym("rem"), 1000000000]],
                                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ts_i")], 8, [sym("urem"), sym("rem"), 1000000000]],
                                                [
                                                    sym("store"),
                                                    sym("i32"),
                                                    [sym("i64->ptr"), sym("pfd_i")],
                                                    0,
                                                    [sym("trunc"), sym("i32"), sym("fd")]
                                                ],
                                                [sym("store"), sym("i16"), [sym("i64->ptr"), sym("pfd_i")], 4, [sym("trunc"), sym("i16"), 1]],
                                                [sym("store"), sym("i16"), [sym("i64->ptr"), sym("pfd_i")], 6, [sym("trunc"), sym("i16"), 0]],
                                                [
                                                    sym("let"),
                                                    [[sym("prc"), sym("i64"), [sym("sys"), sym("ppoll"), sym("pfd_i"), 1, sym("ts_i"), 0, 8]]],
                                                    [sym("if"), [sym("=="), sym("prc"), -4], [sym("continue")]],
                                                    [sym("if"), [sym("<="), sym("prc"), 0], [sym("ret"), 0]]
                                                ]
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    [sym("ret"), 1]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_ctrl_write_exact",
            [
                [sym("fd"), sym("i64")],
                [sym("buf"), sym("i64")],
                [sym("n"), sym("i64")],
                [sym("dl_ns"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("off"), sym("i64"), 0],
                    [sym("pfd_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8]]],
                    [sym("ts_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 16]]]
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
                                    [sym("+"), sym("buf"), sym("off")],
                                    [sym("-"), sym("n"), sym("off")],
                                    16448,
                                    0,
                                    0
                                ]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym(">"), sym("rc"), 0],
                            [sym("set!"), sym("off"), [sym("+"), sym("off"), sym("rc")]],
                            [
                                sym("if"),
                                [sym("!="), sym("rc"), -4],
                                [
                                    sym("progn"),
                                    [sym("if"), [sym("!="), sym("rc"), -11], [sym("ret"), -1]],
                                    [
                                        sym("let"),
                                        [[sym("now"), sym("i64"), [sym("call"), "rt_acr_now_ns"]]],
                                        [
                                            sym("if"),
                                            [sym("or"), [sym("<"), sym("now"), 0], [sym(">="), sym("now"), sym("dl_ns")]],
                                            [sym("ret"), [sym("if"), [sym(">"), sym("off"), 0], -1, 0]]
                                        ],
                                        [
                                            sym("let"),
                                            [[sym("rem"), sym("i64"), [sym("-"), sym("dl_ns"), sym("now")]]],
                                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ts_i")], 0, [sym("udiv"), sym("rem"), 1000000000]],
                                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ts_i")], 8, [sym("urem"), sym("rem"), 1000000000]],
                                            [
                                                sym("store"),
                                                sym("i32"),
                                                [sym("i64->ptr"), sym("pfd_i")],
                                                0,
                                                [sym("trunc"), sym("i32"), sym("fd")]
                                            ],
                                            [sym("store"), sym("i16"), [sym("i64->ptr"), sym("pfd_i")], 4, [sym("trunc"), sym("i16"), 4]],
                                            [sym("store"), sym("i16"), [sym("i64->ptr"), sym("pfd_i")], 6, [sym("trunc"), sym("i16"), 0]],
                                            [
                                                sym("let"),
                                                [[sym("prc"), sym("i64"), [sym("sys"), sym("ppoll"), sym("pfd_i"), 1, sym("ts_i"), 0, 8]]],
                                                [sym("if"), [sym("=="), sym("prc"), -4], [sym("continue")]],
                                                [sym("if"), [sym("=="), sym("prc"), 0], [sym("ret"), [sym("if"), [sym(">"), sym("off"), 0], -1, 0]]],
                                                [sym("if"), [sym("<"), sym("prc"), 0], [sym("ret"), -1]],
                                                [
                                                    sym("let"),
                                                    [
                                                        [
                                                            sym("rev"),
                                                            sym("i64"),
                                                            [
                                                                sym("and"),
                                                                [sym("zext"), sym("i64"), [sym("load"), sym("i16"), [sym("i64->ptr"), sym("pfd_i")], 6]],
                                                                65535
                                                            ]
                                                        ]
                                                    ],
                                                    [sym("if"), [sym("!="), [sym("and"), sym("rev"), 56], 0], [sym("ret"), -1]]
                                                ]
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ],
                [sym("ret"), 1]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_ctrl_alloc",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("lk"), sym("i64"), [sym("sym-addr"), "acr_ctrl_fl_lock"]],
                    [sym("fl"), sym("i64"), [sym("sym-addr"), "acr_ctrl_fl_head"]],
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
        ]
    ]

# Emit control job release and the control worker thread.
# local
def xa_acr_reactor_node_ctrl_worker_routines():
    return [[
        sym("routine"),
        "rt_acr_ctrl_free",
        [[sym("job"), sym("i64")]],
        sym("->"),
        None,
        [sym("attrs"), sym("noguard")],
        [sym("if"), [sym("=="), sym("job"), 0], [sym("ret")]],
        [
            sym("let"),
            [
                [sym("lk"), sym("i64"), [sym("sym-addr"), "acr_ctrl_fl_lock"]],
                [sym("fl"), sym("i64"), [sym("sym-addr"), "acr_ctrl_fl_head"]]
            ],
            [sym("call-void"), "rt_spin_lock", sym("lk")],
            [
                sym("store"),
                sym("i64"),
                [sym("i64->ptr"), sym("job")],
                0,
                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("fl")], 0]
            ],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("fl")], 0, sym("job")],
            [sym("call-void"), "rt_spin_unlock", sym("lk")]
        ]
    ], [sym("routine"), "rt_acr_ctrl_worker_entry", [[sym("unused"), sym("i64")]], sym("->"), None, [sym("attrs"), sym("noguard")], [sym("let"), [
        [sym("qlk"), sym("i64"), [sym("sym-addr"), "acr_ctrl_q_lock"]],
        [sym("qhd"), sym("i64"), [sym("sym-addr"), "acr_ctrl_q_head"]],
        [sym("qtl"), sym("i64"), [sym("sym-addr"), "acr_ctrl_q_tail"]],
        [sym("qft"), sym("i64"), [sym("sym-addr"), "acr_ctrl_q_futex"]],
        [sym("qln"), sym("i64"), [sym("sym-addr"), "acr_ctrl_q_len"]],
        [sym("fbuf"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 48]]]
    ], [sym("while"), [sym("=="), 1, 1], [
        sym("let"),
        [[sym("job"), sym("i64"), 0], [sym("seq"), sym("i64"), 0]],
        [sym("call-void"), "rt_spin_lock", sym("qlk")],
        [sym("set!"), sym("job"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("qhd")], 0]],
        [
            sym("if"),
            [sym("!="), sym("job"), 0],
            [
                sym("let"),
                [[sym("nxt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 0]]],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 0, 0],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("qhd")], 0, sym("nxt")],
                [
                    sym("if"),
                    [sym("=="), sym("nxt"), 0],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("qtl")], 0, 0]
                ],
                [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("qln")], 0, -1]
            ],
            [sym("set!"), sym("seq"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("qft")], 0]]
        ],
        [sym("call-void"), "rt_spin_unlock", sym("qlk")],
        [
            sym("if"),
            [sym("=="), sym("job"), 0],
            [
                sym("progn"),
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
                            [sym("break")]
                        ]
                    ]
                ],
                [sym("sys-void"), sym("futex"), sym("qft"), 128, sym("seq"), 0, 0, 0],
                [sym("continue")]
            ]
        ],
        [
            sym("let*"),
            [
                [sym("jp"), sym("ptr"), [sym("i64->ptr"), sym("job")]],
                [sym("kind"), sym("i64"), [sym("load"), sym("i64"), sym("jp"), 8]],
                [sym("a0"), sym("i64"), [sym("load"), sym("i64"), sym("jp"), 16]],
                [sym("a1"), sym("i64"), [sym("load"), sym("i64"), sym("jp"), 24]],
                [sym("a2"), sym("i64"), [sym("load"), sym("i64"), sym("jp"), 32]],
                [sym("a3"), sym("i64"), [sym("load"), sym("i64"), sym("jp"), 40]],
                [sym("a4"), sym("i64"), [sym("load"), sym("i64"), sym("jp"), 48]],
                [sym("a5"), sym("i64"), [sym("load"), sym("i64"), sym("jp"), 56]]
            ],
            [sym("call-void"), "rt_acr_ctrl_free", sym("job")],
            [
                sym("if"),
                [sym("=="), sym("kind"), 1],
                [
                    sym("let"),
                    [[sym("now"), sym("i64"), [sym("call"), "rt_acr_now_ns"]]],
                    [
                        sym("if"),
                        [sym("and"), [sym("!="), sym("a0"), 0], [sym(">="), sym("now"), 0]],
                        [
                            sym("let"),
                            [[sym("dl"), sym("i64"), [sym("+"), sym("now"), 250000000]]],
                            [
                                sym("store"),
                                sym("i32"),
                                [sym("i64->ptr"), sym("fbuf")],
                                0,
                                [sym("trunc"), sym("i32"), 2147483650]
                            ],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("fbuf")], 4, sym("a1")],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("fbuf")], 12, sym("a2")],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("fbuf")], 20, sym("a3")],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("fbuf")], 28, sym("a4")],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("fbuf")], 36, 0],
                            [sym("call-void"), "rt_spin_lock", sym("a0")],
                            [
                                sym("let"),
                                [[sym("cfd"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("a0")], 8]]],
                                [
                                    sym("if"),
                                    [sym(">="), sym("cfd"), 0],
                                    [
                                        sym("if"),
                                        [sym("<="), [sym("call"), "rt_acr_ctrl_write_exact", sym("cfd"), sym("fbuf"), 44, sym("dl")], 0],
                                        [sym("sys-void"), sym("shutdown"), sym("cfd"), 2]
                                    ]
                                ]
                            ],
                            [sym("call-void"), "rt_spin_unlock", sym("a0")]
                        ]
                    ],
                    [sym("if"), [sym("!="), sym("a0"), 0], [sym("call-void"), "rt_acr_conn_release", sym("a0")]]
                ]
            ],
            [
                sym("if"),
                [sym("=="), sym("kind"), 2],
                [
                    sym("let"),
                    [
                        [sym("peer"), sym("i64"), [sym("call"), "rt_w2p_peer_lookup", sym("a0")]],
                        [sym("now"), sym("i64"), [sym("call"), "rt_acr_now_ns"]]
                    ],
                    [
                        sym("if"),
                        [
                            sym("and"),
                            [sym("!="), sym("peer"), 0],
                            [sym(">="), sym("now"), 0],
                            [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("peer")], 32], sym("a5")],
                            [sym(">="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("peer")], 8], 0]
                        ],
                        [
                            sym("let"),
                            [[sym("dl"), sym("i64"), [sym("+"), sym("now"), 250000000]]],
                            [
                                sym("store"),
                                sym("i32"),
                                [sym("i64->ptr"), sym("fbuf")],
                                0,
                                [sym("trunc"), sym("i32"), 2147483651]
                            ],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("fbuf")], 4, sym("a1")],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("fbuf")], 12, sym("a4")],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("fbuf")], 20, sym("a2")],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("fbuf")], 28, sym("a3")],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("fbuf")], 36, 0],
                            [
                                sym("if"),
                                [sym("=="), [sym("call"), "rt_acr_node_lock_peer", sym("peer"), sym("dl")], 0],
                                [
                                    sym("let"),
                                    [
                                        [sym("pfd"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("peer")], 8]],
                                        [sym("pgen"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("peer")], 32]],
                                        [sym("dropped"), sym("i64"), 0]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("and"), [sym(">="), sym("pfd"), 0], [sym("=="), sym("pgen"), sym("a5")]],
                                        [
                                            sym("if"),
                                            [sym("<"), [sym("call"), "rt_acr_ctrl_write_exact", sym("pfd"), sym("fbuf"), 44, sym("dl")], 0],
                                            [
                                                sym("progn"),
                                                [sym("call-void"), "rt_acr_node_drop_fd_locked", sym("peer"), sym("pfd")],
                                                [sym("set!"), sym("dropped"), 1]
                                            ]
                                        ]
                                    ],
                                    [sym("call-void"), "rt_spin_unlock", [sym("+"), sym("peer"), 16]],
                                    [
                                        sym("if"),
                                        [sym("!="), sym("dropped"), 0],
                                        [sym("call-void"), "rt_acr_rmon_flush_node_gen", sym("a0"), sym("a5")]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]]]]]

# Emit control worker startup, job submission and async down/demonitor sends.
# local
def xa_acr_reactor_node_ctrl_submit_routines():
    return [
        [
            sym("routine"),
            "rt_acr_ctrl_ensure",
            None,
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [
                    sym("!="),
                    [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_ctrl_inited"]], 0],
                    0
                ],
                [sym("ret")]
            ],
            [
                sym("let"),
                [[sym("lk"), sym("i64"), [sym("sym-addr"), "acr_ctrl_init_lock"]]],
                [sym("call-void"), "rt_spin_lock", sym("lk")],
                [
                    sym("if"),
                    [
                        sym("!="),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_ctrl_inited"]], 0],
                        0
                    ],
                    [sym("progn"), [sym("call-void"), "rt_spin_unlock", sym("lk")], [sym("ret")]]
                ],
                [
                    sym("impl"),
                    [
                        sym("apple"),
                        [
                            sym("let"),
                            [
                                [sym("tc"), sym("i64"), [sym("call"), "rt_w2p_alloc_thread_tc", 0, 3, 0, 0, 0, 0, 0]],
                                [sym("tid_out"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8]]]
                            ],
                            [
                                sym("if"),
                                [sym("=="), sym("tc"), 0],
                                [sym("progn"), [sym("call-void"), "rt_spin_unlock", sym("lk")], [sym("ret")]]
                            ],
                            [
                                sym("if"),
                                [
                                    sym("<"),
                                    [
                                        sym("call"),
                                        "rt_pal_thread_spawn_tc",
                                        [sym("sym-addr"), "rt_acr_ctrl_worker_entry"],
                                        0,
                                        sym("tc"),
                                        sym("tid_out")
                                    ],
                                    0
                                ],
                                [
                                    sym("progn"),
                                    [sym("sys-void"), sym("munmap"), sym("tc"), 131072],
                                    [sym("call-void"), "rt_spin_unlock", sym("lk")],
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
                                [sym("tc"), sym("i64"), [sym("call"), "rt_w2p_alloc_thread_tc", 0, 3, 0, 0, 0, 0, 0]],
                                [sym("tid_out"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8]]]
                            ],
                            [
                                sym("if"),
                                [sym("=="), sym("tc"), 0],
                                [sym("progn"), [sym("call-void"), "rt_spin_unlock", sym("lk")], [sym("ret")]]
                            ],
                            [
                                sym("if"),
                                [
                                    sym("<"),
                                    [
                                        sym("call"),
                                        "rt_pal_thread_spawn_tc",
                                        [sym("sym-addr"), "rt_acr_ctrl_worker_entry"],
                                        0,
                                        sym("tc"),
                                        sym("tid_out")
                                    ],
                                    0
                                ],
                                [
                                    sym("progn"),
                                    [sym("sys-void"), sym("munmap"), sym("tc"), 131072],
                                    [sym("call-void"), "rt_spin_unlock", sym("lk")],
                                    [sym("ret")]
                                ]
                            ]
                        ]
                    ],
                    [
                        sym("portable"),
                        [
                            sym("let"),
                            [[sym("stk"), sym("i64"), [sym("sys"), sym("mmap"), 0, 524288, 3, 34, -1, 0]]],
                            [
                                sym("if"),
                                [sym("or"), [sym("<="), sym("stk"), 0], [sym("u>"), sym("stk"), -4096]],
                                [sym("progn"), [sym("call-void"), "rt_spin_unlock", sym("lk")], [sym("ret")]]
                            ],
                            [sym("sys-void"), sym("mprotect"), sym("stk"), 4096, 0],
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
                                        [sym("ret")]
                                    ]
                                ],
                                [
                                    sym("let"),
                                    [
                                        [
                                            sym("tid"),
                                            sym("i64"),
                                            [
                                                sym("call"),
                                                "rt_clone_thread",
                                                [sym("sym-addr"), "rt_acr_ctrl_worker_entry"],
                                                0,
                                                [sym("+"), sym("stk"), 524272],
                                                sym("tc")
                                            ]
                                        ]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("<"), sym("tid"), 0],
                                        [
                                            sym("progn"),
                                            [sym("sys-void"), sym("munmap"), sym("tc"), 131072],
                                            [sym("sys-void"), sym("munmap"), sym("stk"), 524288],
                                            [sym("call-void"), "rt_spin_unlock", sym("lk")],
                                            [sym("ret")]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ],
                [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_ctrl_inited"]], 0, 1],
                [sym("call-void"), "rt_spin_unlock", sym("lk")]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_ctrl_submit",
            [[sym("job"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("if"), [sym("=="), sym("job"), 0], [sym("ret"), 0]],
            [sym("call-void"), "rt_acr_ctrl_ensure"],
            [
                sym("if"),
                [
                    sym("=="),
                    [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_ctrl_inited"]], 0],
                    0
                ],
                [sym("ret"), 0]
            ],
            [
                sym("let"),
                [
                    [sym("qlk"), sym("i64"), [sym("sym-addr"), "acr_ctrl_q_lock"]],
                    [sym("qhd"), sym("i64"), [sym("sym-addr"), "acr_ctrl_q_head"]],
                    [sym("qtl"), sym("i64"), [sym("sym-addr"), "acr_ctrl_q_tail"]],
                    [sym("qft"), sym("i64"), [sym("sym-addr"), "acr_ctrl_q_futex"]],
                    [sym("qln"), sym("i64"), [sym("sym-addr"), "acr_ctrl_q_len"]]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 0, 0],
                [sym("call-void"), "rt_spin_lock", sym("qlk")],
                [
                    sym("if"),
                    [sym(">="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("qln")], 0], 16384],
                    [sym("progn"), [sym("call-void"), "rt_spin_unlock", sym("qlk")], [sym("ret"), 0]]
                ],
                [
                    sym("let"),
                    [[sym("tl"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("qtl")], 0]]],
                    [
                        sym("if"),
                        [sym("=="), sym("tl"), 0],
                        [
                            sym("progn"),
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("qhd")], 0, sym("job")],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("qtl")], 0, sym("job")]
                        ],
                        [
                            sym("progn"),
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tl")], 0, sym("job")],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("qtl")], 0, sym("job")]
                        ]
                    ]
                ],
                [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("qln")], 0, 1],
                [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("qft")], 0, 1],
                [sym("call-void"), "rt_spin_unlock", sym("qlk")],
                [sym("sys-void"), sym("futex"), sym("qft"), 129, 1, 0, 0, 0],
                [sym("ret"), 1]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_node_send_down_async",
            [
                [sym("conn"), sym("i64")],
                [sym("remote_pid"), sym("i64")],
                [sym("watcher_lid"), sym("i64")],
                [sym("ref"), sym("i64")],
                [sym("reason_code"), sym("i64")]
            ],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("job"), sym("i64"), [sym("call"), "rt_acr_ctrl_alloc"]]],
                [
                    sym("if"),
                    [sym("=="), sym("job"), 0],
                    [
                        sym("progn"),
                        [sym("if"), [sym("!="), sym("conn"), 0], [sym("call-void"), "rt_acr_conn_release", sym("conn")]],
                        [sym("ret")]
                    ]
                ],
                [
                    sym("let"),
                    [[sym("jp"), sym("ptr"), [sym("i64->ptr"), sym("job")]]],
                    [sym("store"), sym("i64"), sym("jp"), 8, 1],
                    [sym("store"), sym("i64"), sym("jp"), 16, sym("conn")],
                    [sym("store"), sym("i64"), sym("jp"), 24, sym("remote_pid")],
                    [sym("store"), sym("i64"), sym("jp"), 32, sym("watcher_lid")],
                    [sym("store"), sym("i64"), sym("jp"), 40, sym("ref")],
                    [sym("store"), sym("i64"), sym("jp"), 48, sym("reason_code")],
                    [sym("store"), sym("i64"), sym("jp"), 56, 0],
                    [
                        sym("if"),
                        [sym("=="), [sym("call"), "rt_acr_ctrl_submit", sym("job")], 0],
                        [
                            sym("progn"),
                            [sym("call-void"), "rt_acr_ctrl_free", sym("job")],
                            [sym("if"), [sym("!="), sym("conn"), 0], [sym("call-void"), "rt_acr_conn_release", sym("conn")]]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_node_send_demon_async",
            [
                [sym("raw_pid"), sym("i64")],
                [sym("dst_node"), sym("i64")],
                [sym("watcher_node"), sym("i64")],
                [sym("watcher_lid"), sym("i64")],
                [sym("ref"), sym("i64")],
                [sym("conn_gen"), sym("i64")]
            ],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("job"), sym("i64"), [sym("call"), "rt_acr_ctrl_alloc"]]],
                [sym("if"), [sym("=="), sym("job"), 0], [sym("ret")]],
                [
                    sym("let"),
                    [[sym("jp"), sym("ptr"), [sym("i64->ptr"), sym("job")]]],
                    [sym("store"), sym("i64"), sym("jp"), 8, 2],
                    [sym("store"), sym("i64"), sym("jp"), 16, sym("dst_node")],
                    [sym("store"), sym("i64"), sym("jp"), 24, sym("raw_pid")],
                    [sym("store"), sym("i64"), sym("jp"), 32, sym("watcher_lid")],
                    [sym("store"), sym("i64"), sym("jp"), 40, sym("ref")],
                    [sym("store"), sym("i64"), sym("jp"), 48, sym("watcher_node")],
                    [sym("store"), sym("i64"), sym("jp"), 56, sym("conn_gen")],
                    [
                        sym("if"),
                        [sym("=="), [sym("call"), "rt_acr_ctrl_submit", sym("job")], 0],
                        [sym("call-void"), "rt_acr_ctrl_free", sym("job")]
                    ]
                ]
            ]
        ]
    ]

# Emit the peer watch loop and frame header reads.
# local
def xa_acr_reactor_node_watch_routines():
    return [
        [
            sym("routine"),
            "rt_acr_peer_watch_read_hdr",
            [
                [sym("fd"), sym("i64")],
                [sym("buf"), sym("i64")],
                [sym("peer"), sym("i64")],
                [sym("my_gen"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("off"), sym("i64"), 0],
                    [sym("dl"), sym("i64"), 0],
                    [sym("pfd_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8]]],
                    [sym("ts_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 16]]]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("off"), 12],
                    [
                        sym("let"),
                        [
                            [
                                sym("rc"),
                                sym("i64"),
                                [
                                    sym("sys"),
                                    sym("recvfrom"),
                                    sym("fd"),
                                    [sym("+"), sym("buf"), sym("off")],
                                    [sym("-"), 12, sym("off")],
                                    64,
                                    0,
                                    0
                                ]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym(">"), sym("rc"), 0],
                            [
                                sym("progn"),
                                [
                                    sym("if"),
                                    [sym("=="), sym("off"), 0],
                                    [
                                        sym("let"),
                                        [[sym("now0"), sym("i64"), [sym("call"), "rt_acr_now_ns"]]],
                                        [sym("if"), [sym("<"), sym("now0"), 0], [sym("ret"), 0]],
                                        [sym("set!"), sym("dl"), [sym("+"), sym("now0"), 5000000000]]
                                    ]
                                ],
                                [sym("set!"), sym("off"), [sym("+"), sym("off"), sym("rc")]]
                            ],
                            [
                                sym("if"),
                                [sym("!="), sym("rc"), -4],
                                [
                                    sym("progn"),
                                    [sym("if"), [sym("or"), [sym("=="), sym("rc"), 0], [sym("!="), sym("rc"), -11]], [sym("ret"), 0]],
                                    [
                                        sym("if"),
                                        [sym("=="), sym("off"), 0],
                                        [
                                            sym("progn"),
                                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ts_i")], 0, 5],
                                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ts_i")], 8, 0]
                                        ],
                                        [
                                            sym("let"),
                                            [[sym("now"), sym("i64"), [sym("call"), "rt_acr_now_ns"]]],
                                            [
                                                sym("if"),
                                                [sym("or"), [sym("<"), sym("now"), 0], [sym(">="), sym("now"), sym("dl")]],
                                                [sym("ret"), 0]
                                            ],
                                            [
                                                sym("let"),
                                                [[sym("rem"), sym("i64"), [sym("-"), sym("dl"), sym("now")]]],
                                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ts_i")], 0, [sym("udiv"), sym("rem"), 1000000000]],
                                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ts_i")], 8, [sym("urem"), sym("rem"), 1000000000]]
                                            ]
                                        ]
                                    ],
                                    [
                                        sym("store"),
                                        sym("i32"),
                                        [sym("i64->ptr"), sym("pfd_i")],
                                        0,
                                        [sym("trunc"), sym("i32"), sym("fd")]
                                    ],
                                    [sym("store"), sym("i16"), [sym("i64->ptr"), sym("pfd_i")], 4, [sym("trunc"), sym("i16"), 1]],
                                    [sym("store"), sym("i16"), [sym("i64->ptr"), sym("pfd_i")], 6, [sym("trunc"), sym("i16"), 0]],
                                    [
                                        sym("let"),
                                        [[sym("prc"), sym("i64"), [sym("sys"), sym("ppoll"), sym("pfd_i"), 1, sym("ts_i"), 0, 8]]],
                                        [sym("if"), [sym("=="), sym("prc"), -4], [sym("continue")]],
                                        [sym("if"), [sym("<"), sym("prc"), 0], [sym("ret"), 0]],
                                        [
                                            sym("if"),
                                            [sym("=="), sym("prc"), 0],
                                            [
                                                sym("if"),
                                                [sym("!="), sym("off"), 0],
                                                [sym("ret"), 0],
                                                [
                                                    sym("if"),
                                                    [
                                                        sym("or"),
                                                        [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("peer")], 8], sym("fd")],
                                                        [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("peer")], 32], sym("my_gen")]
                                                    ],
                                                    [sym("ret"), 0]
                                                ]
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ],
                [sym("ret"), 1]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_peer_watch_loop",
            [[sym("ctx"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [sym("impl"), [sym("acr-lib"), [sym("call-void"), "rt_acr_lib_thr_forget"]]],
            [
                sym("let*"),
                [
                    [sym("my_fd"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ctx")], 0]],
                    [sym("peer"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ctx")], 8]],
                    [sym("peer_nid"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ctx")], 24]],
                    [sym("my_gen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ctx")], 32]],
                    [sym("hdr_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 16]]],
                    [sym("body_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 32]]]
                ],
                [sym("call-void"), "rt_acr_conn_release", sym("ctx")],
                [
                    sym("while"),
                    [sym("=="), 1, 1],
                    [
                        sym("if"),
                        [
                            sym("=="),
                            [sym("call"), "rt_acr_peer_watch_read_hdr", sym("my_fd"), sym("hdr_i"), sym("peer"), sym("my_gen")],
                            0
                        ],
                        [sym("break")]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("hp"), sym("ptr"), [sym("i64->ptr"), sym("hdr_i")]],
                            [sym("tag"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("hp"), 0]]],
                            [sym("rpid"), sym("i64"), [sym("load"), sym("i64"), sym("hp"), 4]]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("tag"), 2147483650],
                            [
                                sym("progn"),
                                [
                                    sym("if"),
                                    [
                                        sym("=="),
                                        [sym("call"), "rt_acr_node_read_exact_dl", sym("my_fd"), sym("body_i"), 32, 5000000000],
                                        0
                                    ],
                                    [sym("break")]
                                ],
                                [
                                    sym("let*"),
                                    [
                                        [sym("bp"), sym("ptr"), [sym("i64->ptr"), sym("body_i")]],
                                        [sym("ref"), sym("i64"), [sym("load"), sym("i64"), sym("bp"), 8]],
                                        [sym("reason"), sym("i64"), [sym("load"), sym("i64"), sym("bp"), 16]]
                                    ],
                                    [
                                        sym("call-void"),
                                        "rt_acr_rmon_handle_down",
                                        sym("peer_nid"),
                                        sym("my_gen"),
                                        sym("ref"),
                                        sym("rpid"),
                                        sym("reason")
                                    ]
                                ]
                            ],
                            [sym("break")]
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [
                        sym("and"),
                        [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("peer")], 8], sym("my_fd")],
                        [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("peer")], 32], sym("my_gen")]
                    ],
                    [
                        sym("let"),
                        [[sym("locked"), sym("i64"), 0]],
                        [
                            sym("while"),
                            [sym("=="), sym("locked"), 0],
                            [
                                sym("let"),
                                [[sym("now"), sym("i64"), [sym("call"), "rt_acr_now_ns"]]],
                                [
                                    sym("if"),
                                    [
                                        sym("=="),
                                        [
                                            sym("call"),
                                            "rt_acr_node_lock_peer",
                                            sym("peer"),
                                            [sym("if"), [sym("<"), sym("now"), 0], 1, [sym("+"), sym("now"), 1000000000]]
                                        ],
                                        0
                                    ],
                                    [sym("set!"), sym("locked"), 1],
                                    [
                                        sym("if"),
                                        [
                                            sym("or"),
                                            [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("peer")], 8], sym("my_fd")],
                                            [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("peer")], 32], sym("my_gen")]
                                        ],
                                        [sym("break")]
                                    ]
                                ]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("!="), sym("locked"), 0],
                            [
                                sym("progn"),
                                [
                                    sym("if"),
                                    [
                                        sym("and"),
                                        [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("peer")], 8], sym("my_fd")],
                                        [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("peer")], 32], sym("my_gen")]
                                    ],
                                    [
                                        sym("progn"),
                                        [sym("call-void"), "rt_acr_reactor_del_fd", sym("my_fd"), 0],
                                        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("peer")], 8, -1]
                                    ]
                                ],
                                [sym("call-void"), "rt_spin_unlock", [sym("+"), sym("peer"), 16]]
                            ]
                        ]
                    ]
                ],
                [sym("sys-void"), sym("close"), sym("my_fd")],
                [sym("call-void"), "rt_acr_rmon_flush_node_gen", sym("peer_nid"), sym("my_gen")],
                [
                    sym("let*"),
                    [
                        [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
                        [sym("sb"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 584]],
                        [sym("ssz"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 592]],
                        [sym("tid"), sym("i64"), [sym("sys"), sym("gettid")]]
                    ],
                    [
                        sym("impl"),
                        [
                            sym("apple"),
                            [
                                sym("if"),
                                [sym(">"), sym("tid"), 0],
                                [sym("call-void"), "rt_w2p_dead_push", sym("sb"), sym("ssz"), sym("tc"), sym("tid")]
                            ]
                        ],
                        [
                            sym("android"),
                            [
                                sym("if"),
                                [sym(">"), sym("tid"), 0],
                                [sym("call-void"), "rt_w2p_dead_push", sym("sb"), sym("ssz"), sym("tc"), sym("tid")]
                            ]
                        ],
                        [
                            sym("portable"),
                            [
                                sym("if"),
                                [sym("and"), [sym("!="), sym("sb"), 0], [sym(">"), sym("tid"), 0]],
                                [sym("call-void"), "rt_w2p_dead_push", sym("sb"), sym("ssz"), sym("tc"), sym("tid")]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_node_read_hdr",
            [[sym("fd"), sym("i64")], [sym("buf"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("off"), sym("i64"), 0], [sym("rc"), sym("i64"), 0]],
                [
                    sym("while"),
                    [sym("<"), sym("off"), 12],
                    [
                        sym("set!"),
                        sym("rc"),
                        [sym("sys"), sym("read"), sym("fd"), [sym("+"), sym("buf"), sym("off")], [sym("-"), 12, sym("off")]]
                    ],
                    [
                        sym("if"),
                        [sym(">"), sym("rc"), 0],
                        [sym("set!"), sym("off"), [sym("+"), sym("off"), sym("rc")]],
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym("!="), sym("rc"), -4],
                                [sym("or"), [sym("!="), sym("rc"), -11], [sym("!="), sym("off"), 0]]
                            ],
                            [sym("ret"), 0]
                        ]
                    ]
                ],
                [sym("ret"), 1]
            ]
        ]
    ]

# Emit the inbound monitor and demonitor control frame handlers, spliced into the frame loop's header scope.
# local
def xa_acr_reactor_node_conn_ctrl_forms():
    return [
        [
            sym("if"),
            [sym("=="), sym("plen"), 2147483649],
            [
                sym("progn"),
                [
                    sym("if"),
                    [sym("=="), [sym("call"), "rt_acr_node_read_exact_dl", sym("fd"), sym("body_i"), 32, 5000000000], 0],
                    [sym("break")]
                ],
                [
                    sym("let*"),
                    [
                        [sym("bp"), sym("ptr"), [sym("i64->ptr"), sym("body_i")]],
                        [sym("wn"), sym("i64"), [sym("load"), sym("i64"), sym("bp"), 0]],
                        [sym("wl"), sym("i64"), [sym("load"), sym("i64"), sym("bp"), 8]],
                        [sym("ref"), sym("i64"), [sym("load"), sym("i64"), sym("bp"), 16]],
                        [sym("dst_node"), sym("i64"), [sym("shr"), sym("dst_pid"), 32]],
                        [sym("dst_local"), sym("i64"), [sym("and"), sym("dst_pid"), 4294967295]],
                        [
                            sym("my_node"),
                            sym("i64"),
                            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_node_id"]], 0]
                        ],
                        [sym("cpn"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("conn")], 24]]
                    ],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("<"), sym("wn"), 0],
                            [sym("u>"), sym("wn"), 4294967295],
                            [sym("<="), sym("wl"), 0],
                            [sym("<="), sym("ref"), 0]
                        ],
                        [sym("break")]
                    ],
                    [
                        sym("if"),
                        [sym("<"), sym("cpn"), 0],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("conn")], 24, sym("wn")],
                        [sym("if"), [sym("!="), sym("cpn"), sym("wn")], [sym("break")]]
                    ],
                    [
                        sym("let"),
                        [
                            [
                                sym("st"),
                                sym("i64"),
                                [
                                    sym("if"),
                                    [sym("=="), sym("dst_node"), sym("my_node")],
                                    [
                                        sym("call"),
                                        "rt_acr_rwatch_attach",
                                        sym("dst_local"),
                                        sym("dst_pid"),
                                        sym("wn"),
                                        sym("wl"),
                                        sym("ref"),
                                        sym("conn")
                                    ],
                                    0
                                ]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("st"), 0],
                            [
                                sym("progn"),
                                [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("conn")], 16, 1],
                                [
                                    sym("call-void"),
                                    "rt_acr_node_send_down_async",
                                    sym("conn"),
                                    sym("dst_pid"),
                                    sym("wl"),
                                    sym("ref"),
                                    2
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("<"), sym("st"), 0],
                                [
                                    sym("progn"),
                                    [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("conn")], 16, 1],
                                    [
                                        sym("call-void"),
                                        "rt_acr_node_send_down_async",
                                        sym("conn"),
                                        sym("dst_pid"),
                                        sym("wl"),
                                        sym("ref"),
                                        3
                                    ]
                                ]
                            ]
                        ]
                    ]
                ],
                [sym("continue")]
            ]
        ],
        [
            sym("if"),
            [sym("=="), sym("plen"), 2147483651],
            [
                sym("progn"),
                [
                    sym("if"),
                    [sym("=="), [sym("call"), "rt_acr_node_read_exact_dl", sym("fd"), sym("body_i"), 32, 5000000000], 0],
                    [sym("break")]
                ],
                [
                    sym("let*"),
                    [
                        [sym("bp"), sym("ptr"), [sym("i64->ptr"), sym("body_i")]],
                        [sym("wn"), sym("i64"), [sym("load"), sym("i64"), sym("bp"), 0]],
                        [sym("wl"), sym("i64"), [sym("load"), sym("i64"), sym("bp"), 8]],
                        [sym("ref"), sym("i64"), [sym("load"), sym("i64"), sym("bp"), 16]],
                        [sym("dst_local"), sym("i64"), [sym("and"), sym("dst_pid"), 4294967295]],
                        [sym("cpn"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("conn")], 24]]
                    ],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("<"), sym("wn"), 0],
                            [sym("u>"), sym("wn"), 4294967295],
                            [sym("<="), sym("wl"), 0],
                            [sym("<="), sym("ref"), 0]
                        ],
                        [sym("break")]
                    ],
                    [
                        sym("if"),
                        [sym(">="), sym("cpn"), 0],
                        [
                            sym("if"),
                            [sym("!="), sym("cpn"), sym("wn")],
                            [sym("break")],
                            [
                                sym("call-void"),
                                "rt_acr_rwatch_remove",
                                sym("conn"),
                                sym("dst_local"),
                                sym("wn"),
                                sym("wl"),
                                sym("ref")
                            ]
                        ]
                    ]
                ],
                [sym("continue")]
            ]
        ]
    ]

# Emit the per-connection inbound frame loop.
# local
def xa_acr_reactor_node_conn_routines():
    return [[sym("routine"), "rt_acr_node_conn_loop", [[sym("fd"), sym("i64")]], sym("->"), None, [sym("attrs"), sym("noguard")], [sym("impl"), [sym("acr-lib"), [sym("call-void"), "rt_acr_lib_thr_forget"]]], [sym("let"), [[sym("hs_ok"), sym("i64"), 0], [sym("tok"), sym("i64"), 0], [sym("claimed"), sym("i64"), 0], [sym("conn"), sym("i64"), 0]], [sym("if"), [sym("u<"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_tcp_conn_cnt"]], 0], 128], [sym("set!"), sym("hs_ok"), [sym("call"), "rt_w2p_nsec_server_hs", sym("fd")]]], [sym("if"), [sym("!="), sym("hs_ok"), 1], [sym("call"), "rt_w2p_hs_rel", sym("fd")], [sym("progn"), [sym("set!"), sym("conn"), [sym("call"), "rt_acr_conn_alloc"]], [sym("if"), [sym("!="), sym("conn"), 0], [sym("progn"), [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("conn")], 8, sym("fd")], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("conn")], 24, -1], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("conn")], 32, 0], [sym("set!"), sym("tok"), [sym("call"), "rt_w2p_cpend_claim"]], [sym("set!"), sym("claimed"), 1], [sym("let"), [[sym("hdr_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 16]]], [sym("body_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 32]]], [sym("bgt_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 24]]]], [sym("while"), [sym("=="), 1, 1], [sym("if"), [sym("=="), [sym("call"), "rt_acr_node_read_hdr", sym("fd"), sym("hdr_i")], 0], [sym("break")]], [sym("let*"), [[sym("hp"), sym("ptr"), [sym("i64->ptr"), sym("hdr_i")]], [sym("plen"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("hp"), 0]]], [sym("dst_pid"), sym("i64"), [sym("load"), sym("i64"), sym("hp"), 4]]], *xa_acr_reactor_node_conn_ctrl_forms(), [sym("if"), [sym("u>"), sym("plen"), 16777216], [sym("break")]], [sym("if"), [sym("=="), [sym("call"), "rt_w2p_tcl_reserve", sym("fd"), sym("tok"), sym("plen")], 0], [sym("break")]], [sym("let"), [[sym("msg"), sym("i64"), [sym("call"), "rt_w2p_msg_alloc", sym("plen")]]], [sym("if"), [sym("=="), sym("msg"), 0], [sym("let*"), [[sym("raw_ab"), sym("i64"), [sym("and"), [sym("+"), sym("plen"), 4119], -4096]], [sym("nsz"), sym("i64"), [sym("if"), [sym("=="), [sym("arch-id")], 1], 16384, 4096]], [sym("ab"), sym("i64"), [sym("if"), [sym("<="), sym("raw_ab"), sym("nsz")], sym("nsz"), sym("raw_ab")]], [sym("cidx"), sym("i64"), [sym("and"), sym("tok"), 255]], [sym("cgen0"), sym("i64"), [sym("shr"), sym("tok"), 8]]], [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_remote_pend"]], 0, [sym("-"), 0, sym("ab")]], [sym("if"), [sym("!="), sym("cidx"), 0], [sym("let"), [[sym("csp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("sym-addr"), "rt_conn_pend"], [sym("shl"), sym("cidx"), 3]]]]], [sym("while"), [sym("=="), 1, 1], [sym("let*"), [[sym("cur"), sym("i64"), [sym("load-acq"), sym("i64"), sym("csp"), 0]], [sym("cg"), sym("i64"), [sym("and"), [sym("shr"), sym("cur"), 48], 8191]], [sym("cnt"), sym("i64"), [sym("and"), sym("cur"), 1099511627775]]], [sym("if"), [sym("or"), [sym("!="), sym("cg"), sym("cgen0")], [sym("u<"), sym("cnt"), sym("ab")]], [sym("break")]], [sym("let-mv"), [[sym("old"), sym("i64")], [sym("ok"), sym("b1")]], [sym("cas"), sym("i64"), sym("csp"), 0, sym("cur"), [sym("-"), sym("cur"), sym("ab")]], [sym("if"), sym("ok"), [sym("break")]]]]]]], [sym("break")]]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("msg")], 16, [sym("or"), [sym("shl"), 1, 62], [sym("shl"), 1, 61], [sym("shl"), sym("tok"), 32], sym("plen")]], [sym("if"), [sym("and"), [sym(">"), sym("plen"), 0], [sym("=="), [sym("call"), "rt_w2p_read_exact", sym("fd"), [sym("+"), sym("msg"), 24], sym("plen")], 0]], [sym("progn"), [sym("call-void"), "rt_w2p_msg_free", sym("msg")], [sym("break")]]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("bgt_i")], 0, 1024], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("bgt_i")], 8, 262144], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("bgt_i")], 16, 65536], [sym("let"), [[sym("vend"), sym("i64"), [sym("call"), "rt_w2p_validate_wire", [sym("+"), sym("msg"), 24], [sym("+"), [sym("+"), sym("msg"), 24], sym("plen")], 0, sym("bgt_i")]]], [sym("if"), [sym("!="), sym("vend"), [sym("+"), [sym("+"), sym("msg"), 24], sym("plen")]], [sym("progn"), [sym("call-void"), "rt_w2p_msg_free", sym("msg")], [sym("break")]]]], [sym("let"), [[sym("dst_node"), sym("i64"), [sym("shr"), sym("dst_pid"), 32]], [sym("dst_local"), sym("i64"), [sym("and"), sym("dst_pid"), 4294967295]], [sym("my_node"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_node_id"]], 0]]], [sym("if"), [sym("=="), sym("dst_node"), sym("my_node")], [sym("let"), [[sym("act"), sym("i64"), [sym("call"), "rt_acr_tbl_lookup", sym("dst_local")]]], [sym("if"), [sym("!="), sym("act"), 0], [sym("let"), [[sym("dres"), sym("i64"), [sym("call"), "rt_acr_deliver_msg", sym("act"), sym("msg"), 0]], [sym("tries"), sym("i64"), 0], [sym("bts_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 16]]]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("bts_i")], 0, 0], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("bts_i")], 8, 1000000], [sym("while"), [sym("and"), [sym("=="), sym("dres"), -1], [sym("<"), sym("tries"), 2000]], [sym("sys-void"), sym("nanosleep"), sym("bts_i"), 0], [sym("set!"), sym("dres"), [sym("call"), "rt_acr_deliver_msg", sym("act"), sym("msg"), 0]], [sym("set!"), sym("tries"), [sym("+"), sym("tries"), 1]]], [sym("call-void"), "rt_acr_desc_release", sym("act")], [sym("if"), [sym("<="), sym("dres"), 0], [sym("progn"), [sym("call-void"), "rt_w2p_msg_free", sym("msg")], [sym("if"), [sym("=="), sym("dres"), -1], [sym("break")]]]]], [sym("call-void"), "rt_w2p_msg_free", sym("msg")]]], [sym("call-void"), "rt_w2p_msg_free", sym("msg")]]]]]]]]]]], [sym("if"), [sym("and"), [sym("!="), sym("claimed"), 0], [sym("!="), [sym("and"), sym("tok"), 255], 0]], [sym("let*"), [[sym("idx"), sym("i64"), [sym("and"), sym("tok"), 255]], [sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("sym-addr"), "rt_conn_pend"], [sym("shl"), sym("idx"), 3]]]]], [sym("while"), [sym("=="), 1, 1], [sym("let"), [[sym("cur"), sym("i64"), [sym("load-acq"), sym("i64"), sym("sp"), 0]]], [sym("let-mv"), [[sym("old"), sym("i64")], [sym("ok"), sym("b1")]], [sym("cas"), sym("i64"), sym("sp"), 0, sym("cur"), [sym("and"), sym("cur"), [sym("xor"), -1, [sym("shl"), 1, 62]]]], [sym("if"), sym("ok"), [sym("break")]]]]]]], [sym("if"), [sym("=="), sym("hs_ok"), 1], [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_tcp_conn_cnt"]], 0, -1]], [sym("if"), [sym("!="), sym("conn"), 0], [sym("progn"), [sym("call-void"), "rt_acr_rwatch_purge_conn", sym("conn")], [sym("call-void"), "rt_acr_conn_close", sym("conn")], [sym("call-void"), "rt_acr_conn_release", sym("conn")]], [sym("sys-void"), sym("close"), sym("fd")]], [sym("let*"), [[sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]], [sym("sb"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 584]], [sym("ssz"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 592]], [sym("tid"), sym("i64"), [sym("sys"), sym("gettid")]]], [sym("impl"), [sym("apple"), [sym("if"), [sym(">"), sym("tid"), 0], [sym("call-void"), "rt_w2p_dead_push", sym("sb"), sym("ssz"), sym("tc"), sym("tid")]]], [sym("android"), [sym("if"), [sym(">"), sym("tid"), 0], [sym("call-void"), "rt_w2p_dead_push", sym("sb"), sym("ssz"), sym("tc"), sym("tid")]]], [sym("portable"), [sym("if"), [sym("and"), [sym("!="), sym("sb"), 0], [sym(">"), sym("tid"), 0]], [sym("call-void"), "rt_w2p_dead_push", sym("sb"), sym("ssz"), sym("tc"), sym("tid")]]]]]]]]

# Emit the inbound accept loop.
# local
def xa_acr_reactor_node_accept_routines():
    return [[sym("routine"), "rt_acr_node_accept_loop", [[sym("lfd"), sym("i64")]], sym("->"), None, [sym("attrs"), sym("noguard")], [sym("impl"), [sym("acr-lib"), [sym("call-void"), "rt_acr_lib_thr_forget"]]], [
        sym("let"),
        [
            [sym("one_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 4]]],
            [sym("ts_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 16]]]
        ],
        [sym("store"), sym("i32"), [sym("i64->ptr"), sym("one_i")], 0, [sym("trunc"), sym("i32"), 1]],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ts_i")], 0, 0],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ts_i")], 8, 50000000],
        [
            sym("while"),
            [sym("=="), 1, 1],
            [sym("call-void"), "rt_w2p_reap_dead_threads"],
            [
                sym("let"),
                [[sym("cfd"), sym("i64"), [sym("sys"), sym("accept4"), sym("lfd"), 0, 0, 524288]]],
                [sym("if"), [sym("=="), sym("cfd"), -4], [sym("continue")]],
                [
                    sym("if"),
                    [sym("<"), sym("cfd"), 0],
                    [
                        sym("progn"),
                        [
                            sym("if"),
                            [sym("or"), [sym("=="), sym("cfd"), -9], [sym("=="), sym("cfd"), -22], [sym("=="), sym("cfd"), -88]],
                            [sym("break")]
                        ],
                        [sym("sys-void"), sym("nanosleep"), sym("ts_i"), 0],
                        [sym("continue")]
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), [sym("call"), "rt_w2p_hs_reg", sym("cfd")], 0],
                    [sym("progn"), [sym("sys-void"), sym("close"), sym("cfd")], [sym("continue")]]
                ],
                [sym("sys-void"), sym("setsockopt"), sym("cfd"), 6, 1, sym("one_i"), 4],
                [
                    sym("impl"),
                    [
                        sym("apple"),
                        [
                            sym("let"),
                            [
                                [sym("tc"), sym("i64"), [sym("call"), "rt_w2p_alloc_thread_tc", 0, 3, 0, 0, 0, 0, 0]],
                                [sym("tid_out"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8]]]
                            ],
                            [
                                sym("if"),
                                [sym("=="), sym("tc"), 0],
                                [
                                    sym("progn"),
                                    [sym("call"), "rt_w2p_hs_rel", sym("cfd")],
                                    [sym("sys-void"), sym("close"), sym("cfd")],
                                    [sym("continue")]
                                ]
                            ],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 584, 0],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 592, 0],
                            [
                                sym("if"),
                                [
                                    sym("<"),
                                    [
                                        sym("call"),
                                        "rt_pal_thread_spawn_tc",
                                        [sym("sym-addr"), "rt_acr_node_conn_loop"],
                                        sym("cfd"),
                                        sym("tc"),
                                        sym("tid_out")
                                    ],
                                    0
                                ],
                                [
                                    sym("progn"),
                                    [sym("sys-void"), sym("munmap"), sym("tc"), 131072],
                                    [sym("call"), "rt_w2p_hs_rel", sym("cfd")],
                                    [sym("sys-void"), sym("close"), sym("cfd")]
                                ]
                            ]
                        ]
                    ],
                    [
                        sym("android"),
                        [
                            sym("let"),
                            [
                                [sym("tc"), sym("i64"), [sym("call"), "rt_w2p_alloc_thread_tc", 0, 3, 0, 0, 0, 0, 0]],
                                [sym("tid_out"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8]]]
                            ],
                            [
                                sym("if"),
                                [sym("=="), sym("tc"), 0],
                                [
                                    sym("progn"),
                                    [sym("call"), "rt_w2p_hs_rel", sym("cfd")],
                                    [sym("sys-void"), sym("close"), sym("cfd")],
                                    [sym("continue")]
                                ]
                            ],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 584, 0],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 592, 0],
                            [
                                sym("if"),
                                [
                                    sym("<"),
                                    [
                                        sym("call"),
                                        "rt_pal_thread_spawn_tc",
                                        [sym("sym-addr"), "rt_acr_node_conn_loop"],
                                        sym("cfd"),
                                        sym("tc"),
                                        sym("tid_out")
                                    ],
                                    0
                                ],
                                [
                                    sym("progn"),
                                    [sym("sys-void"), sym("munmap"), sym("tc"), 131072],
                                    [sym("call"), "rt_w2p_hs_rel", sym("cfd")],
                                    [sym("sys-void"), sym("close"), sym("cfd")]
                                ]
                            ]
                        ]
                    ],
                    [
                        sym("portable"),
                        [
                            sym("let"),
                            [[sym("stk"), sym("i64"), [sym("sys"), sym("mmap"), 0, 2097152, 3, 34, -1, 0]]],
                            [
                                sym("if"),
                                [sym("or"), [sym("<="), sym("stk"), 0], [sym("u>"), sym("stk"), -4096]],
                                [
                                    sym("progn"),
                                    [sym("call"), "rt_w2p_hs_rel", sym("cfd")],
                                    [sym("sys-void"), sym("close"), sym("cfd")],
                                    [sym("continue")]
                                ]
                            ],
                            [sym("sys-void"), sym("mprotect"), sym("stk"), 4096, 0],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("tc"),
                                        sym("i64"),
                                        [sym("call"), "rt_w2p_alloc_thread_tc", 0, 3, 0, [sym("+"), sym("stk"), 131072], 0, 0, 0]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("=="), sym("tc"), 0],
                                    [
                                        sym("progn"),
                                        [sym("sys-void"), sym("munmap"), sym("stk"), 2097152],
                                        [sym("call"), "rt_w2p_hs_rel", sym("cfd")],
                                        [sym("sys-void"), sym("close"), sym("cfd")],
                                        [sym("continue")]
                                    ]
                                ],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 584, sym("stk")],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 592, 2097152],
                                [
                                    sym("let"),
                                    [
                                        [
                                            sym("tid"),
                                            sym("i64"),
                                            [
                                                sym("call"),
                                                "rt_clone_thread",
                                                [sym("sym-addr"), "rt_acr_node_conn_loop"],
                                                sym("cfd"),
                                                [sym("+"), sym("stk"), 2097136],
                                                sym("tc")
                                            ]
                                        ]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("<"), sym("tid"), 0],
                                        [
                                            sym("progn"),
                                            [sym("sys-void"), sym("munmap"), sym("tc"), 131072],
                                            [sym("sys-void"), sym("munmap"), sym("stk"), 2097152],
                                            [sym("call"), "rt_w2p_hs_rel", sym("cfd")],
                                            [sym("sys-void"), sym("close"), sym("cfd")]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]]]

# Emit node-listen's Apple and Android impl arms, which start the accept loop on a libSystem or Bionic pthread.
# local
def xa_acr_reactor_node_listen_pthread_forms():
    return [
        [
            sym("apple"),
            [
                sym("let"),
                [
                    [sym("tc"), sym("i64"), [sym("call"), "rt_w2p_alloc_thread_tc", 0, 3, 0, 0, 0, 0, 0]],
                    [sym("tid_out"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8]]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("tc"), 0],
                    [
                        sym("progn"),
                        [sym("sys-void"), sym("close"), sym("fd")],
                        [
                            sym("store-rel"),
                            sym("i64"),
                            [sym("i64->ptr"), [sym("sym-addr"), "acr_node_listen_claimed"]],
                            0,
                            0
                        ],
                        [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_node_msg_clone_err"]],
                        [sym("ret"), [None]]
                    ]
                ],
                [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_node_id"]], 0, sym("ni")],
                [
                    sym("store-rel"),
                    sym("i64"),
                    [sym("i64->ptr"), [sym("sym-addr"), "rt_listen_port"]],
                    0,
                    sym("bport")
                ],
                [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_listen_fd"]], 0, sym("fd")],
                [
                    sym("if"),
                    [
                        sym("<"),
                        [
                            sym("call"),
                            "rt_pal_thread_spawn_tc",
                            [sym("sym-addr"), "rt_acr_node_accept_loop"],
                            sym("fd"),
                            sym("tc"),
                            sym("tid_out")
                        ],
                        0
                    ],
                    [
                        sym("progn"),
                        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_listen_fd"]], 0, -1],
                        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_listen_port"]], 0, 0],
                        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_node_id"]], 0, 0],
                        [sym("sys-void"), sym("munmap"), sym("tc"), 131072],
                        [sym("sys-void"), sym("close"), sym("fd")],
                        [
                            sym("store-rel"),
                            sym("i64"),
                            [sym("i64->ptr"), [sym("sym-addr"), "acr_node_listen_claimed"]],
                            0,
                            0
                        ],
                        [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_node_msg_clone_err"]],
                        [sym("ret"), [None]]
                    ]
                ]
            ],
            [
                sym("store-rel"),
                sym("i64"),
                [sym("i64->ptr"), [sym("sym-addr"), "acr_node_listen_claimed"]],
                0,
                2
            ],
            [sym("ret"), [sym("true")]]
        ],
        [
            sym("android"),
            [
                sym("let"),
                [
                    [sym("tc"), sym("i64"), [sym("call"), "rt_w2p_alloc_thread_tc", 0, 3, 0, 0, 0, 0, 0]],
                    [sym("tid_out"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8]]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("tc"), 0],
                    [
                        sym("progn"),
                        [sym("sys-void"), sym("close"), sym("fd")],
                        [
                            sym("store-rel"),
                            sym("i64"),
                            [sym("i64->ptr"), [sym("sym-addr"), "acr_node_listen_claimed"]],
                            0,
                            0
                        ],
                        [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_node_msg_clone_err"]],
                        [sym("ret"), [None]]
                    ]
                ],
                [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_node_id"]], 0, sym("ni")],
                [
                    sym("store-rel"),
                    sym("i64"),
                    [sym("i64->ptr"), [sym("sym-addr"), "rt_listen_port"]],
                    0,
                    sym("bport")
                ],
                [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_listen_fd"]], 0, sym("fd")],
                [
                    sym("if"),
                    [
                        sym("<"),
                        [
                            sym("call"),
                            "rt_pal_thread_spawn_tc",
                            [sym("sym-addr"), "rt_acr_node_accept_loop"],
                            sym("fd"),
                            sym("tc"),
                            sym("tid_out")
                        ],
                        0
                    ],
                    [
                        sym("progn"),
                        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_listen_fd"]], 0, -1],
                        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_listen_port"]], 0, 0],
                        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_node_id"]], 0, 0],
                        [sym("sys-void"), sym("munmap"), sym("tc"), 131072],
                        [sym("sys-void"), sym("close"), sym("fd")],
                        [
                            sym("store-rel"),
                            sym("i64"),
                            [sym("i64->ptr"), [sym("sym-addr"), "acr_node_listen_claimed"]],
                            0,
                            0
                        ],
                        [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_node_msg_clone_err"]],
                        [sym("ret"), [None]]
                    ]
                ]
            ],
            [
                sym("store-rel"),
                sym("i64"),
                [sym("i64->ptr"), [sym("sym-addr"), "acr_node_listen_claimed"]],
                0,
                2
            ],
            [sym("ret"), [sym("true")]]
        ]
    ]

# Emit node-listen.
# local
def xa_acr_reactor_node_listen_routines():
    return [[sym("routine"), "rt_acr_node_listen", [[sym("node_id"), sym("val")], [sym("port"), sym("val")]], sym("->"), [sym("val")], [sym("call-void"), "rt_w1s_chk_cap", 8], [sym("let"), [[sym("wn"), sym("i64"), [sym("val->i64"), sym("node_id")]], [sym("wp"), sym("i64"), [sym("val->i64"), sym("port")]]], [sym("if"), [sym("or"), [sym("!="), [sym("and"), sym("wn"), 7], 0], [sym("!="), [sym("and"), sym("wp"), 7], 0]], [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [None]]]], [sym("let"), [[sym("ni"), sym("i64"), [sym("sar"), sym("wn"), 3]], [sym("pi"), sym("i64"), [sym("sar"), sym("wp"), 3]]], [sym("if"), [sym("or"), [sym("=="), sym("ni"), 0], [sym("=="), sym("ni"), 4294967295]], [sym("progn"), [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_node_msg_id0"]], [sym("ret"), [None]]]], [sym("if"), [sym("or"), [sym("<"), sym("ni"), 0], [sym("u>"), sym("ni"), 4294967295], [sym("<"), sym("pi"), 0], [sym(">"), sym("pi"), 65535]], [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [None]]]], [sym("let-mv"), [[sym("ck_p"), sym("i64")], [sym("ck_l"), sym("i64")]], [sym("call"), "rt_w2p_cookie_get"], [sym("if"), [sym("=="), sym("ck_p"), 0], [sym("progn"), [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_node_msg_cookie"]], [sym("ret"), [None]]]]], [sym("let"), [[sym("baddr"), sym("i64"), [sym("call"), "rt_w2p_bind_addr"]], [sym("claim_a"), sym("i64"), [sym("sym-addr"), "acr_node_listen_claimed"]], [sym("wts_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 16]]], [sym("spins"), sym("i64"), 0]], [sym("call-void"), "rt_w2p_enter_multicore"], [sym("call-void"), "rt_acr_ensure_sched"], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("wts_i")], 0, 0], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("wts_i")], 8, 100000], [sym("while"), [sym("=="), 1, 1], [sym("let-mv"), [[sym("old_c"), sym("i64")], [sym("claimed_ok"), sym("b1")]], [sym("cas"), sym("i64"), [sym("i64->ptr"), sym("claim_a")], 0, 0, 1], [sym("if"), sym("claimed_ok"), [sym("break")]], [sym("if"), [sym("=="), sym("old_c"), 2], [sym("let"), [[sym("cur_nid"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_node_id"]], 0]], [sym("cur_port"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_listen_port"]], 0]]], [sym("if"), [sym("and"), [sym("=="), sym("ni"), sym("cur_nid")], [sym("or"), [sym("=="), sym("pi"), 0], [sym("=="), sym("pi"), sym("cur_port")]]], [sym("ret"), [sym("true")]], [sym("progn"), [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_node_msg_relisten"]], [sym("ret"), [None]]]]]], [sym("set!"), sym("spins"), [sym("+"), sym("spins"), 1]], [sym("if"), [sym(">"), sym("spins"), 100000], [sym("progn"), [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_node_msg_relisten"]], [sym("ret"), [None]]]], [sym("sys-void"), sym("nanosleep"), sym("wts_i"), 0]]], [sym("let"), [[sym("cur_nid"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_node_id"]], 0]], [sym("cur_lfd"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_listen_fd"]], 0]]], [sym("if"), [sym("or"), [sym("and"), [sym("!="), sym("cur_nid"), 0], [sym("!="), sym("cur_nid"), sym("ni")]], [sym(">="), sym("cur_lfd"), 0]], [sym("progn"), [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("claim_a")], 0, 0], [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_node_msg_relisten"]], [sym("ret"), [None]]]]], [sym("let"), [[sym("fd"), sym("i64"), [sym("sys"), sym("socket"), 2, 524289, 0]]], [sym("if"), [sym("<"), sym("fd"), 0], [sym("progn"), [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("claim_a")], 0, 0], [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_node_msg_net_err"]], [sym("ret"), [None]]]], [sym("let"), [[sym("one"), sym("ptr"), [sym("alloca"), 4]], [sym("sa"), sym("ptr"), [sym("alloca"), 16]], [sym("sa_out_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 16]]], [sym("alen_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8]]], [sym("bport"), sym("i64"), sym("pi")]], [sym("store"), sym("i32"), sym("one"), 0, [sym("trunc"), sym("i32"), 1]], [sym("sys-void"), sym("setsockopt"), sym("fd"), 1, 2, [sym("ptr->i64"), sym("one")], 4], [sym("memset"), sym("sa"), [sym("trunc"), sym("i8"), 0], 16], [sym("store"), sym("i16"), sym("sa"), 0, [sym("trunc"), sym("i16"), 2]], [sym("store"), sym("i8"), sym("sa"), 2, [sym("trunc"), sym("i8"), [sym("shr"), sym("pi"), 8]]], [sym("store"), sym("i8"), sym("sa"), 3, [sym("trunc"), sym("i8"), sym("pi")]], [sym("store"), sym("i32"), sym("sa"), 4, [sym("trunc"), sym("i32"), sym("baddr")]], [sym("if"), [sym("<"), [sym("sys"), sym("bind"), sym("fd"), [sym("ptr->i64"), sym("sa")], 16], 0], [sym("progn"), [sym("sys-void"), sym("close"), sym("fd")], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("claim_a")], 0, 0], [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_node_msg_bind_err"]], [sym("ret"), [None]]]], [sym("if"), [sym("<"), [sym("sys"), sym("listen"), sym("fd"), 64], 0], [sym("progn"), [sym("sys-void"), sym("close"), sym("fd")], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("claim_a")], 0, 0], [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_node_msg_bind_err"]], [sym("ret"), [None]]]], [sym("memset"), [sym("i64->ptr"), sym("sa_out_i")], [sym("trunc"), sym("i8"), 0], 16], [sym("store"), sym("i32"), [sym("i64->ptr"), sym("alen_i")], 0, [sym("trunc"), sym("i32"), 16]], [sym("if"), [sym(">="), [sym("call"), "rt_acr_sys_getsockname", sym("fd"), sym("sa_out_i"), sym("alen_i")], 0], [sym("set!"), sym("bport"), [sym("or"), [sym("shl"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("sa_out_i")], 2]], 8], [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("sa_out_i")], 3]]]]], [sym("impl"), *xa_acr_reactor_node_listen_pthread_forms(), [sym("portable"), [sym("let"), [[sym("stk"), sym("i64"), [sym("sys"), sym("mmap"), 0, 2097152, 3, 34, -1, 0]]], [sym("if"), [sym("or"), [sym("<="), sym("stk"), 0], [sym("u>"), sym("stk"), -4096]], [sym("progn"), [sym("sys-void"), sym("close"), sym("fd")], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_node_listen_claimed"]], 0, 0], [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_node_msg_clone_err"]], [sym("ret"), [None]]]], [sym("sys-void"), sym("mprotect"), sym("stk"), 4096, 0], [sym("let"), [[sym("tc"), sym("i64"), [sym("call"), "rt_w2p_alloc_thread_tc", 0, 3, 0, [sym("+"), sym("stk"), 131072], 0, 0, 0]]], [sym("if"), [sym("=="), sym("tc"), 0], [sym("progn"), [sym("sys-void"), sym("munmap"), sym("stk"), 2097152], [sym("sys-void"), sym("close"), sym("fd")], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_node_listen_claimed"]], 0, 0], [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_node_msg_clone_err"]], [sym("ret"), [None]]]], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_node_id"]], 0, sym("ni")], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_listen_port"]], 0, sym("bport")], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_listen_fd"]], 0, sym("fd")], [sym("let"), [[sym("tid"), sym("i64"), [sym("call"), "rt_clone_thread", [sym("sym-addr"), "rt_acr_node_accept_loop"], sym("fd"), [sym("+"), sym("stk"), 2097136], sym("tc")]]], [sym("if"), [sym("<"), sym("tid"), 0], [sym("progn"), [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_listen_fd"]], 0, -1], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_listen_port"]], 0, 0], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_node_id"]], 0, 0], [sym("sys-void"), sym("munmap"), sym("tc"), 131072], [sym("sys-void"), sym("munmap"), sym("stk"), 2097152], [sym("sys-void"), sym("close"), sym("fd")], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_node_listen_claimed"]], 0, 0], [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_node_msg_clone_err"]], [sym("ret"), [None]]]]]]], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_node_listen_claimed"]], 0, 2], [sym("ret"), [sym("true")]]]]]]]]]]]

# Emit node-connect's Apple and Android impl arms, which publish the connection and start its watcher on a pthread.
# local
def xa_acr_reactor_node_connect_pthread_forms():
    return [
        [
            sym("apple"),
            [
                sym("let"),
                [[sym("ctx"), sym("i64"), [sym("call"), "rt_acr_conn_alloc"]]],
                [
                    sym("if"),
                    [sym("=="), sym("ctx"), 0],
                    [
                        sym("progn"),
                        [sym("sys-void"), sym("close"), sym("fd")],
                        [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_node_msg_clone_err"]],
                        [sym("ret"), [None]]
                    ]
                ],
                [
                    sym("let"),
                    [
                        [sym("tc"), sym("i64"), [sym("call"), "rt_w2p_alloc_thread_tc", 0, 3, 0, 0, 0, 0, 0]],
                        [sym("tid_out"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8]]]
                    ],
                    [
                        sym("if"),
                        [sym("=="), sym("tc"), 0],
                        [
                            sym("progn"),
                            [sym("call-void"), "rt_acr_conn_release", sym("ctx")],
                            [sym("sys-void"), sym("close"), sym("fd")],
                            [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_node_msg_clone_err"]],
                            [sym("ret"), [None]]
                        ]
                    ],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 584, 0],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 592, 0],
                    [
                        sym("let"),
                        [[sym("now"), sym("i64"), [sym("call"), "rt_acr_now_ns"]]],
                        [
                            sym("if"),
                            [
                                sym("or"),
                                [sym("<"), sym("now"), 0],
                                [
                                    sym("!="),
                                    [sym("call"), "rt_acr_node_lock_peer", sym("peer"), [sym("+"), sym("now"), 10000000000]],
                                    0
                                ]
                            ],
                            [
                                sym("progn"),
                                [sym("call-void"), "rt_acr_conn_release", sym("ctx")],
                                [sym("sys-void"), sym("munmap"), sym("tc"), 131072],
                                [sym("sys-void"), sym("close"), sym("fd")],
                                [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_node_msg_net_err"]],
                                [sym("ret"), [None]]
                            ]
                        ]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("old_fd"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("peer")], 8]],
                            [sym("old_gen"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("peer")], 32]],
                            [sym("new_gen"), sym("i64"), [sym("+"), sym("old_gen"), 1]]
                        ],
                        [
                            sym("if"),
                            [sym(">="), sym("old_fd"), 0],
                            [
                                sym("progn"),
                                [sym("call-void"), "rt_acr_reactor_del_fd", sym("old_fd"), 0],
                                [sym("sys-void"), sym("shutdown"), sym("old_fd"), 2]
                            ]
                        ],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ctx")], 0, sym("fd")],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ctx")], 8, sym("peer")],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ctx")], 24, sym("ni")],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ctx")], 32, sym("new_gen")],
                        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("peer")], 32, sym("new_gen")],
                        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("peer")], 8, sym("fd")],
                        [
                            sym("let"),
                            [
                                [
                                    sym("sres"),
                                    sym("i64"),
                                    [
                                        sym("call"),
                                        "rt_pal_thread_spawn_tc",
                                        [sym("sym-addr"), "rt_acr_peer_watch_loop"],
                                        sym("ctx"),
                                        sym("tc"),
                                        sym("tid_out")
                                    ]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("<"), sym("sres"), 0],
                                [
                                    sym("progn"),
                                    [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("peer")], 8, -1],
                                    [sym("call-void"), "rt_spin_unlock", [sym("+"), sym("peer"), 16]],
                                    [
                                        sym("if"),
                                        [sym(">="), sym("old_fd"), 0],
                                        [sym("call-void"), "rt_acr_rmon_flush_node_gen", sym("ni"), sym("old_gen")]
                                    ],
                                    [sym("call-void"), "rt_acr_conn_release", sym("ctx")],
                                    [sym("sys-void"), sym("munmap"), sym("tc"), 131072],
                                    [sym("sys-void"), sym("close"), sym("fd")],
                                    [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_node_msg_clone_err"]],
                                    [sym("ret"), [None]]
                                ]
                            ],
                            [sym("call-void"), "rt_spin_unlock", [sym("+"), sym("peer"), 16]],
                            [
                                sym("if"),
                                [sym(">="), sym("old_fd"), 0],
                                [sym("call-void"), "rt_acr_rmon_flush_node_gen", sym("ni"), sym("old_gen")]
                            ]
                        ]
                    ],
                    [sym("ret"), [sym("true")]]
                ]
            ]
        ],
        [
            sym("android"),
            [
                sym("let"),
                [[sym("ctx"), sym("i64"), [sym("call"), "rt_acr_conn_alloc"]]],
                [
                    sym("if"),
                    [sym("=="), sym("ctx"), 0],
                    [
                        sym("progn"),
                        [sym("sys-void"), sym("close"), sym("fd")],
                        [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_node_msg_clone_err"]],
                        [sym("ret"), [None]]
                    ]
                ],
                [
                    sym("let"),
                    [
                        [sym("tc"), sym("i64"), [sym("call"), "rt_w2p_alloc_thread_tc", 0, 3, 0, 0, 0, 0, 0]],
                        [sym("tid_out"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8]]]
                    ],
                    [
                        sym("if"),
                        [sym("=="), sym("tc"), 0],
                        [
                            sym("progn"),
                            [sym("call-void"), "rt_acr_conn_release", sym("ctx")],
                            [sym("sys-void"), sym("close"), sym("fd")],
                            [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_node_msg_clone_err"]],
                            [sym("ret"), [None]]
                        ]
                    ],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 584, 0],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 592, 0],
                    [
                        sym("let"),
                        [[sym("now"), sym("i64"), [sym("call"), "rt_acr_now_ns"]]],
                        [
                            sym("if"),
                            [
                                sym("or"),
                                [sym("<"), sym("now"), 0],
                                [
                                    sym("!="),
                                    [sym("call"), "rt_acr_node_lock_peer", sym("peer"), [sym("+"), sym("now"), 10000000000]],
                                    0
                                ]
                            ],
                            [
                                sym("progn"),
                                [sym("call-void"), "rt_acr_conn_release", sym("ctx")],
                                [sym("sys-void"), sym("munmap"), sym("tc"), 131072],
                                [sym("sys-void"), sym("close"), sym("fd")],
                                [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_node_msg_net_err"]],
                                [sym("ret"), [None]]
                            ]
                        ]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("old_fd"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("peer")], 8]],
                            [sym("old_gen"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("peer")], 32]],
                            [sym("new_gen"), sym("i64"), [sym("+"), sym("old_gen"), 1]]
                        ],
                        [
                            sym("if"),
                            [sym(">="), sym("old_fd"), 0],
                            [
                                sym("progn"),
                                [sym("call-void"), "rt_acr_reactor_del_fd", sym("old_fd"), 0],
                                [sym("sys-void"), sym("shutdown"), sym("old_fd"), 2]
                            ]
                        ],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ctx")], 0, sym("fd")],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ctx")], 8, sym("peer")],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ctx")], 24, sym("ni")],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ctx")], 32, sym("new_gen")],
                        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("peer")], 32, sym("new_gen")],
                        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("peer")], 8, sym("fd")],
                        [
                            sym("let"),
                            [
                                [
                                    sym("sres"),
                                    sym("i64"),
                                    [
                                        sym("call"),
                                        "rt_pal_thread_spawn_tc",
                                        [sym("sym-addr"), "rt_acr_peer_watch_loop"],
                                        sym("ctx"),
                                        sym("tc"),
                                        sym("tid_out")
                                    ]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("<"), sym("sres"), 0],
                                [
                                    sym("progn"),
                                    [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("peer")], 8, -1],
                                    [sym("call-void"), "rt_spin_unlock", [sym("+"), sym("peer"), 16]],
                                    [
                                        sym("if"),
                                        [sym(">="), sym("old_fd"), 0],
                                        [sym("call-void"), "rt_acr_rmon_flush_node_gen", sym("ni"), sym("old_gen")]
                                    ],
                                    [sym("call-void"), "rt_acr_conn_release", sym("ctx")],
                                    [sym("sys-void"), sym("munmap"), sym("tc"), 131072],
                                    [sym("sys-void"), sym("close"), sym("fd")],
                                    [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_node_msg_clone_err"]],
                                    [sym("ret"), [None]]
                                ]
                            ],
                            [sym("call-void"), "rt_spin_unlock", [sym("+"), sym("peer"), 16]],
                            [
                                sym("if"),
                                [sym(">="), sym("old_fd"), 0],
                                [sym("call-void"), "rt_acr_rmon_flush_node_gen", sym("ni"), sym("old_gen")]
                            ]
                        ]
                    ],
                    [sym("ret"), [sym("true")]]
                ]
            ]
        ]
    ]

# Emit node-connect.
# local
def xa_acr_reactor_node_connect_routines():
    return [[sym("routine"), "rt_acr_node_connect", [[sym("node_id"), sym("val")], [sym("host"), sym("val")], [sym("port"), sym("val")]], sym("->"), [sym("val")], [sym("call-void"), "rt_w1s_chk_cap", 8], [sym("let"), [[sym("wn"), sym("i64"), [sym("val->i64"), sym("node_id")]], [sym("wh"), sym("i64"), [sym("val->i64"), sym("host")]], [sym("wp"), sym("i64"), [sym("val->i64"), sym("port")]]], [sym("if"), [sym("or"), [sym("!="), [sym("and"), sym("wn"), 7], 0], [sym("!="), [sym("and"), sym("wp"), 7], 0]], [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [None]]]], [sym("if"), [sym("!="), [sym("and"), sym("wh"), 7], 2], [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [None]]]], [sym("let"), [[sym("ni"), sym("i64"), [sym("sar"), sym("wn"), 3]], [sym("pi"), sym("i64"), [sym("sar"), sym("wp"), 3]]], [sym("if"), [sym("or"), [sym("=="), sym("ni"), 0], [sym("=="), sym("ni"), 4294967295]], [sym("progn"), [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_node_msg_id0"]], [sym("ret"), [None]]]], [sym("if"), [sym("or"), [sym("<"), sym("ni"), 0], [sym("u>"), sym("ni"), 4294967295], [sym("<"), sym("pi"), 1], [sym(">"), sym("pi"), 65535]], [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [None]]]], [sym("let-mv"), [[sym("ck_p"), sym("i64")], [sym("ck_l"), sym("i64")]], [sym("call"), "rt_w2p_cookie_get"], [sym("if"), [sym("=="), sym("ck_p"), 0], [sym("progn"), [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_node_msg_cookie"]], [sym("ret"), [None]]]]], [sym("call-void"), "rt_w2p_enter_multicore"], [sym("call-void"), "rt_acr_ensure_sched"], [sym("call-void"), "rt_acr_reactor_ensure"], [sym("let*"), [[sym("ho"), sym("i64"), [sym("-"), [sym("val->i64"), sym("host")], 2]], [sym("hlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ho")], 8]], [sym("ip"), sym("i64"), [sym("call"), "rt_w2p_parse_ipv4", [sym("+"), sym("ho"), 16], sym("hlen")]]], [sym("if"), [sym("<"), sym("ip"), 0], [sym("progn"), [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_node_msg_host"]], [sym("ret"), [None]]]], [sym("let"), [[sym("fd"), sym("i64"), [sym("sys"), sym("socket"), 2, 526337, 0]]], [sym("if"), [sym("<"), sym("fd"), 0], [sym("progn"), [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_node_msg_net_err"]], [sym("ret"), [None]]]], [sym("let"), [[sym("hrc"), sym("i64"), [sym("call"), "rt_acr_node_dial", sym("fd"), sym("ip"), sym("pi")]]], [sym("call-void"), "rt_acr_reactor_del_fd", sym("fd"), 0], [sym("if"), [sym("!="), sym("hrc"), 1], [sym("progn"), [sym("sys-void"), sym("close"), sym("fd")], [sym("let"), [[sym("emsg"), sym("val"), [sym("data"), "acr_d_node_msg_auth"]]], [sym("if"), [sym("=="), sym("hrc"), 2], [sym("set!"), sym("emsg"), [sym("data"), "acr_d_node_msg_nc_cap"]]], [sym("if"), [sym("=="), sym("hrc"), 3], [sym("set!"), sym("emsg"), [sym("data"), "acr_d_node_msg_nc_to"]]], [sym("if"), [sym("=="), sym("hrc"), 4], [sym("set!"), sym("emsg"), [sym("data"), "acr_d_node_msg_nc_sh"]]], [sym("if"), [sym("=="), sym("hrc"), 5], [sym("set!"), sym("emsg"), [sym("data"), "acr_d_node_msg_nc_rst"]]], [sym("if"), [sym("=="), sym("hrc"), 6], [sym("set!"), sym("emsg"), [sym("data"), "acr_d_node_msg_nc_conn"]]], [sym("call-void"), "rt_fatal_str", sym("emsg")]], [sym("ret"), [None]]]]], [sym("let"), [[sym("peer"), sym("i64"), [sym("call"), "rt_acr_node_peer_get", sym("ni")]]], [sym("if"), [sym("=="), sym("peer"), 0], [sym("progn"), [sym("sys-void"), sym("close"), sym("fd")], [sym("call-void"), "rt_gc_oom"], [sym("ret"), [None]]]], [sym("call-void"), "rt_w2p_reap_dead_threads"], [sym("impl"), *xa_acr_reactor_node_connect_pthread_forms(), [sym("portable"), [sym("let"), [[sym("ctx"), sym("i64"), [sym("call"), "rt_acr_conn_alloc"]], [sym("stk"), sym("i64"), [sym("sys"), sym("mmap"), 0, 524288, 3, 34, -1, 0]]], [sym("if"), [sym("or"), [sym("=="), sym("ctx"), 0], [sym("<="), sym("stk"), 0], [sym("u>"), sym("stk"), -4096]], [sym("progn"), [sym("if"), [sym("!="), sym("ctx"), 0], [sym("call-void"), "rt_acr_conn_release", sym("ctx")]], [sym("if"), [sym("and"), [sym(">"), sym("stk"), 0], [sym("u<="), sym("stk"), -4096]], [sym("sys-void"), sym("munmap"), sym("stk"), 524288]], [sym("sys-void"), sym("close"), sym("fd")], [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_node_msg_clone_err"]], [sym("ret"), [None]]]], [sym("sys-void"), sym("mprotect"), sym("stk"), 4096, 0], [sym("let"), [[sym("tc"), sym("i64"), [sym("call"), "rt_w2p_alloc_thread_tc", 0, 3, 0, [sym("+"), sym("stk"), 65536], 0, 0, 0]]], [sym("if"), [sym("=="), sym("tc"), 0], [sym("progn"), [sym("call-void"), "rt_acr_conn_release", sym("ctx")], [sym("sys-void"), sym("munmap"), sym("stk"), 524288], [sym("sys-void"), sym("close"), sym("fd")], [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_node_msg_clone_err"]], [sym("ret"), [None]]]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 584, sym("stk")], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 592, 524288], [sym("let"), [[sym("now"), sym("i64"), [sym("call"), "rt_acr_now_ns"]]], [sym("if"), [sym("or"), [sym("<"), sym("now"), 0], [sym("!="), [sym("call"), "rt_acr_node_lock_peer", sym("peer"), [sym("+"), sym("now"), 10000000000]], 0]], [sym("progn"), [sym("call-void"), "rt_acr_conn_release", sym("ctx")], [sym("sys-void"), sym("munmap"), sym("tc"), 131072], [sym("sys-void"), sym("munmap"), sym("stk"), 524288], [sym("sys-void"), sym("close"), sym("fd")], [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_node_msg_net_err"]], [sym("ret"), [None]]]]], [sym("let*"), [[sym("old_fd"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("peer")], 8]], [sym("old_gen"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("peer")], 32]], [sym("new_gen"), sym("i64"), [sym("+"), sym("old_gen"), 1]]], [sym("if"), [sym(">="), sym("old_fd"), 0], [sym("progn"), [sym("call-void"), "rt_acr_reactor_del_fd", sym("old_fd"), 0], [sym("sys-void"), sym("shutdown"), sym("old_fd"), 2]]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ctx")], 0, sym("fd")], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ctx")], 8, sym("peer")], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ctx")], 24, sym("ni")], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ctx")], 32, sym("new_gen")], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("peer")], 32, sym("new_gen")], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("peer")], 8, sym("fd")], [sym("let"), [[sym("tid"), sym("i64"), [sym("call"), "rt_clone_thread", [sym("sym-addr"), "rt_acr_peer_watch_loop"], sym("ctx"), [sym("+"), sym("stk"), 524272], sym("tc")]]], [sym("if"), [sym("<"), sym("tid"), 0], [sym("progn"), [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("peer")], 8, -1], [sym("call-void"), "rt_spin_unlock", [sym("+"), sym("peer"), 16]], [sym("if"), [sym(">="), sym("old_fd"), 0], [sym("call-void"), "rt_acr_rmon_flush_node_gen", sym("ni"), sym("old_gen")]], [sym("call-void"), "rt_acr_conn_release", sym("ctx")], [sym("sys-void"), sym("munmap"), sym("tc"), 131072], [sym("sys-void"), sym("munmap"), sym("stk"), 524288], [sym("sys-void"), sym("close"), sym("fd")], [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_node_msg_clone_err"]], [sym("ret"), [None]]]], [sym("call-void"), "rt_spin_unlock", [sym("+"), sym("peer"), 16]], [sym("if"), [sym(">="), sym("old_fd"), 0], [sym("call-void"), "rt_acr_rmon_flush_node_gen", sym("ni"), sym("old_gen")]]]], [sym("ret"), [sym("true")]]]]]]]]]]]]]

# Return Alien-S v2 routines for ACR distributed node-listen, node-connect and remote send primitives.
def xa_acr_reactor_node_routines():
    return xa_acr_reactor_concat(
        [
            xa_acr_reactor_node_hs_routines(),
            xa_acr_reactor_node_dial_routines(),
            xa_acr_reactor_node_send_routines(),
            xa_acr_reactor_node_ctrl_io_routines(),
            xa_acr_reactor_node_ctrl_worker_routines(),
            xa_acr_reactor_node_ctrl_submit_routines(),
            xa_acr_reactor_node_watch_routines(),
            xa_acr_reactor_node_conn_routines(),
            xa_acr_reactor_node_accept_routines(),
            xa_acr_reactor_node_listen_routines(),
            xa_acr_reactor_node_connect_routines()
        ]
    )

