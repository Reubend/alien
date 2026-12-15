// [Alien pure view (rust) | 16 fns, 0 structs | 0 effectful]

/// Return additional static .data forms for distributed node diagnostics and ALNODE02 handshake labels.
pub fn xa_acr_reactor_node_data_forms() -> Val {
    vec![
        vec![
            sym("data"),
            "acr_d_node_msg_cookie",
            "string",
            "node-listen/node-connect require env ALIEN_NODE_COOKIE (shared secret, 16..256 bytes)\n"
        ],
        vec![sym("data"), "acr_d_node_msg_net_err", "string", "ACR node network error\n"],
        vec![
            sym("data"),
            "acr_d_node_msg_no_peer",
            "string",
            "send: no node-connect connection to the destination node\n"
        ],
        vec![
            sym("data"),
            "acr_d_node_msg_send_err",
            "string",
            "send: remote node connection failed or stayed full for 1 s (dropped; node-connect again)\n"
        ],
        vec![
            sym("data"),
            "acr_d_node_msg_bind_err",
            "string",
            "node-listen: cannot bind or listen on the node port (address already in use?)\n"
        ],
        vec![
            sym("data"),
            "acr_d_node_msg_host",
            "string",
            "node-connect: host must be a dotted-quad IPv4 address or localhost\n"
        ],
        vec![
            sym("data"),
            "acr_d_node_msg_auth",
            "string",
            "node-connect: peer failed ALIEN_NODE_COOKIE authentication (wrong cookie, or not an Alien node)\n"
        ],
        vec![
            sym("data"),
            "acr_d_node_msg_nc_cap",
            "string",
            "node-connect: listener closed or refused the connection (listener at capacity, or not an Alien node); retry later\n"
        ],
        vec![
            sym("data"),
            "acr_d_node_msg_nc_to",
            "string",
            "node-connect: timed out waiting for the listener's handshake greeting (not an Alien node, or listener overloaded)\n"
        ],
        vec![
            sym("data"),
            "acr_d_node_msg_nc_sh",
            "string",
            "node-connect: truncated handshake greeting (listener closed the connection or timed out mid-greeting; not an Alien node?)\n"
        ],
        vec![
            sym("data"),
            "acr_d_node_msg_nc_rst",
            "string",
            "node-connect: network error during the handshake (connection reset)\n"
        ],
        vec![
            sym("data"),
            "acr_d_node_msg_nc_conn",
            "string",
            "node-connect: cannot reach the listener (connection refused, unreachable, or 10 s connect timeout)\n"
        ],
        vec![sym("data"), "acr_d_node_msg_clone_err", "string", "ACR node thread creation error\n"],
        vec![
            sym("data"),
            "acr_d_node_msg_relisten",
            "string",
            "node-listen: this node is already listening (a repeat call needs the same node-id and port 0 or the bound port)\n"
        ],
        vec![
            sym("data"),
            "acr_d_node_msg_id0",
            "string",
            "node-listen/node-connect: node ids 0 (the local alias of pids minted before node-listen) and 4294967295 (unroutable remote pids) are reserved; use 1..4294967294\n"
        ],
        vec![sym("data"), "acr_d_node_magic", "raw", vec![65, 76, 78, 79, 68, 69, 48, 50]],
        vec![sym("data"), "acr_d_node_lbl_c", "raw", vec![65, 76, 78, 79, 68, 69, 45, 67]],
        vec![sym("data"), "acr_d_node_lbl_s", "raw", vec![65, 76, 78, 79, 68, 69, 45, 83]]
    ]
}

/// Emit node backoff, peer locking, deadline transfers and the client handshake.
// local
fn xa_acr_reactor_node_hs_routines() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_acr_node_backoff",
            vec![vec![sym("wake_ns"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("tc"), sym("i64"), vec![sym("tc-load"), sym("base")]],
                    vec![
                        sym("act"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 122888]], 0]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("act"), 0],
                    vec![
                        sym("let"),
                        vec![vec![sym("ts"), sym("ptr"), vec![sym("alloca"), 16]]],
                        vec![sym("store"), sym("i64"), sym("ts"), 0, 0],
                        vec![sym("store"), sym("i64"), sym("ts"), 8, 50000],
                        vec![sym("sys-void"), sym("nanosleep"), vec![sym("ptr->i64"), sym("ts")], 0],
                        vec![sym("ret")]
                    ]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![
                            sym("w"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 122896]], 0]
                        ],
                        vec![
                            sym("sched_rsp"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 40]
                        ],
                        vec![
                            sym("sched_tc"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 48]
                        ]
                    ],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 122928]], 0, 2],
                    vec![
                        sym("store"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 122936]],
                        0,
                        sym("wake_ns")
                    ],
                    vec![
                        sym("call-void"),
                        "rt_acr_ctx_switch",
                        vec![sym("+"), sym("act"), 24],
                        sym("sched_rsp"),
                        sym("sched_tc")
                    ],
                    vec![sym("call-void"), "rt_acr_finish_handoff"]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_node_lock_peer",
            vec![vec![sym("peer"), sym("i64")], vec![sym("dl_ns"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("lk"), sym("i64"), vec![sym("+"), sym("peer"), 16]]],
                vec![
                    sym("while"),
                    vec![sym("=="), 1, 1],
                    vec![
                        sym("if"),
                        vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("lk")], 0], 0],
                        vec![
                            sym("let-mv"),
                            vec![vec![sym("old"), sym("i64")], vec![sym("ok"), sym("b1")]],
                            vec![sym("cas"), sym("i64"), vec![sym("i64->ptr"), sym("lk")], 0, 0, 1],
                            vec![sym("if"), sym("ok"), vec![sym("ret"), 0]]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("now"), sym("i64"), vec![sym("call"), "rt_acr_now_ns"]]],
                        vec![
                            sym("if"),
                            vec![sym("or"), vec![sym("<"), sym("now"), 0], vec![sym(">="), sym("now"), sym("dl_ns")]],
                            vec![sym("ret"), -1]
                        ],
                        vec![sym("call-void"), "rt_acr_node_backoff", vec![sym("+"), sym("now"), 50000]]
                    ]
                ],
                vec![sym("ret"), -1]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_node_wait_dl",
            vec![vec![sym("fd"), sym("i64")], vec![sym("events"), sym("i64")], vec![sym("dl_ns"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("now"), sym("i64"), vec![sym("call"), "rt_acr_now_ns"]]],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("<"), sym("now"), 0], vec![sym(">="), sym("now"), sym("dl_ns")]],
                    vec![sym("ret"), 0]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("wms"),
                            sym("i64"),
                            vec![sym("sdiv"), vec![sym("+"), vec![sym("-"), sym("dl_ns"), sym("now")], 999999], 1000000]
                        ]
                    ],
                    vec![
                        sym("tailcall"),
                        "rt_acr_reactor_wait_fd",
                        sym("fd"),
                        sym("events"),
                        vec![sym("if"), vec![sym("<"), sym("wms"), 1], 1, sym("wms")]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_node_xfer",
            vec![
                vec![sym("fd"), sym("i64")],
                vec![sym("buf"), sym("i64")],
                vec![sym("n"), sym("i64")],
                vec![sym("is_write"), sym("i64")],
                vec![sym("dl_ns"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64"), sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("off"), sym("i64"), 0], vec![sym("rc"), sym("i64"), 0]],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("off"), sym("n")],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("is_write"), 0],
                        vec![
                            sym("set!"),
                            sym("rc"),
                            vec![
                                sym("sys"),
                                sym("sendto"),
                                sym("fd"),
                                vec![sym("+"), sym("buf"), sym("off")],
                                vec![sym("-"), sym("n"), sym("off")],
                                16448,
                                0,
                                0
                            ]
                        ],
                        vec![
                            sym("set!"),
                            sym("rc"),
                            vec![
                                sym("sys"),
                                sym("recvfrom"),
                                sym("fd"),
                                vec![sym("+"), sym("buf"), sym("off")],
                                vec![sym("-"), sym("n"), sym("off")],
                                64,
                                0,
                                0
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym(">"), sym("rc"), 0],
                        vec![sym("set!"), sym("off"), vec![sym("+"), sym("off"), sym("rc")]],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("rc"), -4],
                            vec![
                                sym("progn"),
                                vec![sym("if"), vec![sym("=="), sym("rc"), 0], vec![sym("ret"), sym("off"), 0]],
                                vec![sym("if"), vec![sym("!="), sym("rc"), -11], vec![sym("ret"), sym("off"), sym("rc")]],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("wr"),
                                            sym("i64"),
                                            vec![
                                                sym("call"),
                                                "rt_acr_node_wait_dl",
                                                sym("fd"),
                                                vec![sym("if"), vec![sym("!="), sym("is_write"), 0], 4, 1],
                                                sym("dl_ns")
                                            ]
                                        ]
                                    ],
                                    vec![sym("if"), vec![sym("=="), sym("wr"), 0], vec![sym("ret"), sym("off"), -11]],
                                    vec![sym("if"), vec![sym("<"), sym("wr"), 0], vec![sym("ret"), sym("off"), sym("wr")]]
                                ]
                            ]
                        ]
                    ]
                ],
                vec![sym("ret"), sym("off"), 1]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_node_client_hs",
            vec![vec![sym("fd"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let-mv"),
                vec![vec![sym("ck_p"), sym("i64")], vec![sym("ck_l"), sym("i64")]],
                vec![sym("call"), "rt_w2p_cookie_get"],
                vec![sym("if"), vec![sym("=="), sym("ck_p"), 0], vec![sym("ret"), 0]]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("sbuf"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 40]]],
                    vec![sym("ns_p"), sym("i64"), vec![sym("+"), sym("sbuf"), 8]],
                    vec![sym("cbuf"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 64]]],
                    vec![sym("cmac_p"), sym("i64"), vec![sym("+"), sym("cbuf"), 32]],
                    vec![sym("smac_rx"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 32]]],
                    vec![sym("smac_exp"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 32]]],
                    vec![sym("now1"), sym("i64"), vec![sym("call"), "rt_acr_now_ns"]]
                ],
                vec![sym("if"), vec![sym("<"), sym("now1"), 0], vec![sym("ret"), 5]],
                vec![
                    sym("let-mv"),
                    vec![vec![sym("g1"), sym("i64")], vec![sym("s1"), sym("i64")]],
                    vec![
                        sym("call"),
                        "rt_acr_node_xfer",
                        sym("fd"),
                        sym("sbuf"),
                        40,
                        0,
                        vec![sym("+"), sym("now1"), 5000000000]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("s1"), 1],
                        vec![
                            sym("progn"),
                            vec![sym("if"), vec![sym(">"), sym("g1"), 0], vec![sym("ret"), 4]],
                            vec![sym("if"), vec![sym("=="), sym("s1"), 0], vec![sym("ret"), 2]],
                            vec![sym("if"), vec![sym("=="), sym("s1"), -11], vec![sym("ret"), 3]],
                            vec![sym("ret"), 5]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("!="),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sbuf")], 0],
                        vec![
                            sym("load"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("val->i64"), vec![sym("data"), "acr_d_node_magic"]]],
                            0
                        ]
                    ],
                    vec![sym("ret"), 0]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("sys"), sym("getrandom"), sym("cbuf"), 32, 0], 32],
                    vec![sym("ret"), 0]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("=="),
                        vec![
                            sym("call"),
                            "rt_w2p_mac",
                            vec![sym("val->i64"), vec![sym("data"), "acr_d_node_lbl_c"]],
                            sym("ns_p"),
                            sym("cbuf"),
                            sym("cmac_p")
                        ],
                        0
                    ],
                    vec![sym("ret"), 0]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("now2"), sym("i64"), vec![sym("call"), "rt_acr_now_ns"]]],
                    vec![sym("if"), vec![sym("<"), sym("now2"), 0], vec![sym("ret"), 5]],
                    vec![
                        sym("let-mv"),
                        vec![vec![sym("g2"), sym("i64")], vec![sym("s2"), sym("i64")]],
                        vec![
                            sym("call"),
                            "rt_acr_node_xfer",
                            sym("fd"),
                            sym("cbuf"),
                            64,
                            1,
                            vec![sym("+"), sym("now2"), 5000000000]
                        ],
                        vec![sym("if"), vec![sym("!="), sym("s2"), 1], vec![sym("ret"), 5]]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("now3"), sym("i64"), vec![sym("call"), "rt_acr_now_ns"]]],
                    vec![sym("if"), vec![sym("<"), sym("now3"), 0], vec![sym("ret"), 5]],
                    vec![
                        sym("let-mv"),
                        vec![vec![sym("g3"), sym("i64")], vec![sym("s3"), sym("i64")]],
                        vec![
                            sym("call"),
                            "rt_acr_node_xfer",
                            sym("fd"),
                            sym("smac_rx"),
                            32,
                            0,
                            vec![sym("+"), sym("now3"), 5000000000]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("s3"), 1],
                            vec![sym("ret"), vec![sym("if"), vec![sym(">"), sym("g3"), 0], 2, 0]]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("=="),
                        vec![
                            sym("call"),
                            "rt_w2p_mac",
                            vec![sym("val->i64"), vec![sym("data"), "acr_d_node_lbl_s"]],
                            sym("cbuf"),
                            sym("ns_p"),
                            sym("smac_exp")
                        ],
                        0
                    ],
                    vec![sym("ret"), 0]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("call"), "rt_w2p_ct_eq", sym("smac_exp"), sym("smac_rx"), 32], 0],
                    vec![sym("ret"), 0]
                ],
                vec![sym("ret"), 1]
            ]
        ]
    ]
}

/// Emit node dialing, peer lookup and fd drop.
// local
fn xa_acr_reactor_node_dial_routines() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_acr_node_dial",
            vec![vec![sym("fd"), sym("i64")], vec![sym("ip"), sym("i64")], vec![sym("pi"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("one"), sym("ptr"), vec![sym("alloca"), 8]],
                    vec![sym("sa"), sym("ptr"), vec![sym("alloca"), 16]]
                ],
                vec![sym("store"), sym("i32"), sym("one"), 0, vec![sym("trunc"), sym("i32"), 1]],
                vec![sym("sys-void"), sym("setsockopt"), sym("fd"), 6, 1, vec![sym("ptr->i64"), sym("one")], 4],
                vec![sym("memset"), sym("sa"), vec![sym("trunc"), sym("i8"), 0], 16],
                vec![sym("store"), sym("i16"), sym("sa"), 0, vec![sym("trunc"), sym("i16"), 2]],
                vec![
                    sym("store"),
                    sym("i8"),
                    sym("sa"),
                    2,
                    vec![sym("trunc"), sym("i8"), vec![sym("shr"), sym("pi"), 8]]
                ],
                vec![sym("store"), sym("i8"), sym("sa"), 3, vec![sym("trunc"), sym("i8"), sym("pi")]],
                vec![sym("store"), sym("i32"), sym("sa"), 4, vec![sym("trunc"), sym("i32"), sym("ip")]],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("rc"),
                            sym("i64"),
                            vec![sym("sys"), sym("connect"), sym("fd"), vec![sym("ptr->i64"), sym("sa")], 16]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("rc"), 0],
                        vec![
                            sym("progn"),
                            vec![
                                sym("if"),
                                vec![
                                    sym("and"),
                                    vec![sym("!="), sym("rc"), -115],
                                    vec![sym("!="), sym("rc"), -114],
                                    vec![sym("!="), sym("rc"), -4]
                                ],
                                vec![sym("ret"), 6]
                            ],
                            vec![
                                sym("let"),
                                vec![vec![sym("now"), sym("i64"), vec![sym("call"), "rt_acr_now_ns"]]],
                                vec![sym("if"), vec![sym("<"), sym("now"), 0], vec![sym("ret"), 6]],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("=="),
                                        vec![sym("call"), "rt_acr_connect_wait", sym("fd"), 10000, vec![sym("+"), sym("now"), 10000000000]],
                                        0
                                    ],
                                    vec![sym("ret"), 6]
                                ]
                            ]
                        ]
                    ]
                ],
                vec![sym("tailcall"), "rt_acr_node_client_hs", sym("fd")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_node_peer_get",
            vec![vec![sym("ni"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("plk"), sym("i64"), vec![sym("sym-addr"), "rt_peer_lock"]],
                    vec![sym("bkt"), sym("i64"), vec![sym("and"), sym("ni"), 255]],
                    vec![sym("bkts_i"), sym("i64"), vec![sym("sym-addr"), "rt_peer_buckets"]],
                    vec![sym("peer"), sym("i64"), 0]
                ],
                vec![sym("call-void"), "rt_spin_lock", sym("plk")],
                vec![sym("call-void"), "rt_w2p_tc_lock_set", 64],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("cur"),
                            sym("i64"),
                            vec![sym("loadx"), sym("i64"), vec![sym("i64->ptr"), sym("bkts_i")], sym("bkt"), 8, 0]
                        ]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("!="), sym("cur"), 0],
                        vec![
                            sym("if"),
                            vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 0], sym("ni")],
                            vec![sym("break")]
                        ],
                        vec![sym("set!"), sym("cur"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 24]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("cur"), 0],
                        vec![sym("set!"), sym("peer"), sym("cur")],
                        vec![
                            sym("let"),
                            vec![vec![sym("new_p"), sym("i64"), vec![sym("call"), "rt_perm_alloc_try", 48]]],
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("new_p"), 0],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("np"), sym("ptr"), vec![sym("i64->ptr"), sym("new_p")]]],
                                    vec![sym("store"), sym("i64"), sym("np"), 0, sym("ni")],
                                    vec![sym("store-rel"), sym("i64"), sym("np"), 8, -1],
                                    vec![sym("store"), sym("i64"), sym("np"), 16, 0],
                                    vec![
                                        sym("store"),
                                        sym("i64"),
                                        sym("np"),
                                        24,
                                        vec![sym("loadx"), sym("i64"), vec![sym("i64->ptr"), sym("bkts_i")], sym("bkt"), 8, 0]
                                    ],
                                    vec![sym("store-rel"), sym("i64"), sym("np"), 32, 0],
                                    vec![sym("store"), sym("i64"), sym("np"), 40, 0],
                                    vec![
                                        sym("storex"),
                                        sym("i64"),
                                        vec![sym("i64->ptr"), sym("bkts_i")],
                                        sym("bkt"),
                                        8,
                                        0,
                                        sym("new_p")
                                    ],
                                    vec![sym("set!"), sym("peer"), sym("new_p")]
                                ]
                            ]
                        ]
                    ]
                ],
                vec![sym("call-void"), "rt_w2p_tc_lock_clr", 64],
                vec![sym("call-void"), "rt_spin_unlock", sym("plk")],
                vec![sym("ret"), sym("peer")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_node_drop_fd_locked",
            vec![vec![sym("peer"), sym("i64")], vec![sym("fd"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![sym("call-void"), "rt_acr_reactor_del_fd", sym("fd"), 0],
            vec![sym("sys-void"), sym("shutdown"), sym("fd"), 2],
            vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("peer")], 8, -1]
        ]
    ]
}

/// Emit frame writes and remote sends.
// local
fn xa_acr_reactor_node_send_routines() -> Val {
    vec![vec![
        sym("routine"),
        "rt_acr_node_write_frame",
        vec![
            vec![sym("peer"), sym("i64")],
            vec![sym("hdr"), sym("i64")],
            vec![sym("enc"), sym("i64")],
            vec![sym("plen"), sym("i64")]
        ],
        sym("->"),
        vec![sym("i64")],
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("let"),
            vec![
                vec![sym("mh"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 56]]],
                vec![sym("iov"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 32]]],
                vec![sym("lk"), sym("i64"), vec![sym("+"), sym("peer"), 16]],
                vec![sym("total"), sym("i64"), vec![sym("+"), sym("plen"), 12]],
                vec![sym("dl"), sym("i64"), 0],
                vec![sym("off"), sym("i64"), 0],
                vec![sym("got"), sym("i64"), 0],
                vec![sym("fd"), sym("i64"), -1]
            ],
            vec![sym("memset"), vec![sym("i64->ptr"), sym("mh")], vec![sym("trunc"), sym("i8"), 0], 56],
            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("mh")], 16, sym("iov")],
            vec![
                sym("while"),
                vec![sym("=="), sym("got"), 0],
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("lk")], 0], 0],
                    vec![
                        sym("let-mv"),
                        vec![vec![sym("old"), sym("i64")], vec![sym("ok"), sym("b1")]],
                        vec![sym("cas"), sym("i64"), vec![sym("i64->ptr"), sym("lk")], 0, 0, 1],
                        vec![sym("if"), sym("ok"), vec![sym("set!"), sym("got"), 1]]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("got"), 0],
                    vec![
                        sym("let"),
                        vec![vec![sym("now"), sym("i64"), vec![sym("call"), "rt_acr_now_ns"]]],
                        vec![sym("if"), vec![sym("<"), sym("now"), 0], vec![sym("ret"), 1]],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("dl"), 0],
                            vec![sym("set!"), sym("dl"), vec![sym("+"), sym("now"), 999999999]]
                        ],
                        vec![sym("if"), vec![sym(">="), sym("now"), sym("dl")], vec![sym("ret"), 1]],
                        vec![sym("call-void"), "rt_acr_node_backoff", vec![sym("+"), sym("now"), 50000]]
                    ]
                ]
            ],
            vec![
                sym("set!"),
                sym("fd"),
                vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("peer")], 8]
            ],
            vec![
                sym("if"),
                vec![sym("<"), sym("fd"), 0],
                vec![sym("progn"), vec![sym("call-void"), "rt_spin_unlock", sym("lk")], vec![sym("ret"), 1]]
            ],
            vec![
                sym("while"),
                vec![sym("=="), 1, 1],
                vec![
                    sym("if"),
                    vec![sym("<"), sym("off"), 12],
                    vec![
                        sym("progn"),
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![sym("i64->ptr"), sym("iov")],
                            0,
                            vec![sym("+"), sym("hdr"), sym("off")]
                        ],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("iov")], 8, vec![sym("-"), 12, sym("off")]],
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![sym("i64->ptr"), sym("iov")],
                            16,
                            vec![sym("+"), sym("enc"), 24]
                        ],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("iov")], 24, sym("plen")],
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![sym("i64->ptr"), sym("mh")],
                            24,
                            vec![sym("if"), vec![sym(">"), sym("plen"), 0], 2, 1]
                        ]
                    ],
                    vec![
                        sym("progn"),
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![sym("i64->ptr"), sym("iov")],
                            0,
                            vec![sym("+"), vec![sym("+"), sym("enc"), 12], sym("off")]
                        ],
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![sym("i64->ptr"), sym("iov")],
                            8,
                            vec![sym("-"), sym("total"), sym("off")]
                        ],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("mh")], 24, 1]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("rc"), sym("i64"), vec![sym("call"), "rt_acr_sys_sendmsg", sym("fd"), sym("mh"), 16448]]],
                    vec![
                        sym("if"),
                        vec![sym(">"), sym("rc"), 0],
                        vec![
                            sym("progn"),
                            vec![sym("set!"), sym("off"), vec![sym("+"), sym("off"), sym("rc")]],
                            vec![
                                sym("if"),
                                vec![sym(">="), sym("off"), sym("total")],
                                vec![sym("progn"), vec![sym("call-void"), "rt_spin_unlock", sym("lk")], vec![sym("ret"), 0]]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("rc"), -4],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("rc"), -11],
                                    vec![
                                        sym("progn"),
                                        vec![
                                            sym("if"),
                                            vec![sym("=="), sym("dl"), 0],
                                            vec![
                                                sym("let"),
                                                vec![vec![sym("now0"), sym("i64"), vec![sym("call"), "rt_acr_now_ns"]]],
                                                vec![
                                                    sym("set!"),
                                                    sym("dl"),
                                                    vec![sym("if"), vec![sym("<"), sym("now0"), 0], 1, vec![sym("+"), sym("now0"), 999999999]]
                                                ]
                                            ]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym(">"), vec![sym("call"), "rt_acr_node_wait_dl", sym("fd"), 4, sym("dl")], 0],
                                            vec![sym("continue")]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![sym("pnid"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("peer")], 0]],
                                        vec![
                                            sym("cgen"),
                                            sym("i64"),
                                            vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("peer")], 32]
                                        ]
                                    ],
                                    vec![sym("call-void"), "rt_acr_node_drop_fd_locked", sym("peer"), sym("fd")],
                                    vec![sym("call-void"), "rt_spin_unlock", sym("lk")],
                                    vec![sym("call-void"), "rt_acr_rmon_flush_node_gen", sym("pnid"), sym("cgen")],
                                    vec![sym("ret"), 1]
                                ]
                            ]
                        ]
                    ]
                ]
            ],
            vec![sym("ret"), 1]
        ]
    ], vec![
        sym("routine"),
        "rt_acr_node_send_remote",
        vec![
            vec![sym("raw_pid"), sym("i64")],
            vec![sym("dst_node"), sym("i64")],
            vec![sym("msg"), sym("val")]
        ],
        sym("->"),
        vec![sym("val")],
        vec![
            sym("let"),
            vec![vec![sym("peer"), sym("i64"), vec![sym("call"), "rt_w2p_peer_lookup", sym("dst_node")]]],
            vec![
                sym("if"),
                vec![sym("=="), sym("peer"), 0],
                vec![
                    sym("progn"),
                    vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "acr_d_node_msg_no_peer"]],
                    vec![sym("ret"), vec![None]]
                ]
            ],
            vec![sym("call-void"), "rt_acr_reactor_ensure"],
            vec![
                sym("let*"),
                vec![
                    vec![sym("enc"), sym("i64"), vec![sym("call"), "rt_wire_encode", sym("msg"), 1]],
                    vec![
                        sym("plen"),
                        sym("i64"),
                        vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("enc")], 16], 4294967295]
                    ],
                    vec![sym("hdr"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 16]]]
                ],
                vec![
                    sym("store"),
                    sym("i32"),
                    vec![sym("i64->ptr"), sym("hdr")],
                    0,
                    vec![sym("trunc"), sym("i32"), sym("plen")]
                ],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("hdr")], 4, sym("raw_pid")],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("st"),
                            sym("i64"),
                            vec![sym("call"), "rt_acr_node_write_frame", sym("peer"), sym("hdr"), sym("enc"), sym("plen")]
                        ]
                    ],
                    vec![sym("call-void"), "rt_w2p_msg_free", sym("enc")],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("st"), 0],
                        vec![
                            sym("progn"),
                            vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "acr_d_node_msg_send_err"]],
                            vec![sym("ret"), vec![None]]
                        ]
                    ],
                    vec![sym("ret"), sym("msg")]
                ]
            ]
        ]
    ]]
}

/// Emit monitor requests, deadline reads, control writes and control job allocation.
// local
fn xa_acr_reactor_node_ctrl_io_routines() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_acr_node_send_mon_req",
            vec![
                vec![sym("raw_pid"), sym("i64")],
                vec![sym("dst_node"), sym("i64")],
                vec![sym("peer"), sym("i64")],
                vec![sym("my_node"), sym("i64")],
                vec![sym("my_lid"), sym("i64")],
                vec![sym("ref"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("now0"), sym("i64"), vec![sym("call"), "rt_acr_now_ns"]]],
                vec![sym("if"), vec![sym("<"), sym("now0"), 0], vec![sym("ret"), 0]],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("dl"), sym("i64"), vec![sym("+"), sym("now0"), 999999999]],
                        vec![sym("lk"), sym("i64"), vec![sym("+"), sym("peer"), 16]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("call"), "rt_acr_node_lock_peer", sym("peer"), sym("dl")], 0],
                        vec![sym("ret"), 0]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("fd"),
                                sym("i64"),
                                vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("peer")], 8]
                            ],
                            vec![
                                sym("cgen"),
                                sym("i64"),
                                vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("peer")], 32]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("or"), vec![sym("<"), sym("fd"), 0], vec![sym("<="), sym("cgen"), 0]],
                            vec![sym("progn"), vec![sym("call-void"), "rt_spin_unlock", sym("lk")], vec![sym("ret"), 0]]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("=="),
                                vec![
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
                            vec![sym("progn"), vec![sym("call-void"), "rt_spin_unlock", sym("lk")], vec![sym("ret"), -1]]
                        ],
                        vec![
                            sym("let"),
                            vec![
                                vec![sym("cbuf"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 48]]],
                                vec![sym("mh"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 56]]],
                                vec![sym("iov"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 16]]],
                                vec![sym("off"), sym("i64"), 0]
                            ],
                            vec![
                                sym("store"),
                                sym("i32"),
                                vec![sym("i64->ptr"), sym("cbuf")],
                                0,
                                vec![sym("trunc"), sym("i32"), 2147483649]
                            ],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("cbuf")], 4, sym("raw_pid")],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("cbuf")], 12, sym("my_node")],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("cbuf")], 20, sym("my_lid")],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("cbuf")], 28, sym("ref")],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("cbuf")], 36, 0],
                            vec![sym("memset"), vec![sym("i64->ptr"), sym("mh")], vec![sym("trunc"), sym("i8"), 0], 56],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("mh")], 16, sym("iov")],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("mh")], 24, 1],
                            vec![
                                sym("while"),
                                vec![sym("<"), sym("off"), 44],
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), sym("iov")],
                                    0,
                                    vec![sym("+"), sym("cbuf"), sym("off")]
                                ],
                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("iov")], 8, vec![sym("-"), 44, sym("off")]],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("rc"), sym("i64"), vec![sym("call"), "rt_acr_sys_sendmsg", sym("fd"), sym("mh"), 16448]]],
                                    vec![
                                        sym("if"),
                                        vec![sym(">"), sym("rc"), 0],
                                        vec![sym("set!"), sym("off"), vec![sym("+"), sym("off"), sym("rc")]],
                                        vec![
                                            sym("if"),
                                            vec![sym("!="), sym("rc"), -4],
                                            vec![
                                                sym("progn"),
                                                vec![
                                                    sym("if"),
                                                    vec![sym("=="), sym("rc"), -11],
                                                    vec![
                                                        sym("if"),
                                                        vec![sym(">"), vec![sym("call"), "rt_acr_node_wait_dl", sym("fd"), 4, sym("dl")], 0],
                                                        vec![sym("continue")]
                                                    ]
                                                ],
                                                vec![sym("call-void"), "rt_acr_node_drop_fd_locked", sym("peer"), sym("fd")],
                                                vec![sym("call-void"), "rt_spin_unlock", sym("lk")],
                                                vec![sym("call-void"), "rt_acr_rmon_flush_node_gen", sym("dst_node"), sym("cgen")],
                                                vec![sym("ret"), 2]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            vec![sym("call-void"), "rt_spin_unlock", sym("lk")],
                            vec![sym("ret"), 1]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_node_read_exact_dl",
            vec![
                vec![sym("fd"), sym("i64")],
                vec![sym("buf"), sym("i64")],
                vec![sym("n"), sym("i64")],
                vec![sym("timeout_ns"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("now0"), sym("i64"), vec![sym("call"), "rt_acr_now_ns"]]],
                vec![sym("if"), vec![sym("<"), sym("now0"), 0], vec![sym("ret"), 0]],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("dl"), sym("i64"), vec![sym("+"), sym("now0"), sym("timeout_ns")]],
                        vec![sym("off"), sym("i64"), 0],
                        vec![sym("pfd_i"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 8]]],
                        vec![sym("ts_i"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 16]]]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("off"), sym("n")],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("rc"),
                                    sym("i64"),
                                    vec![
                                        sym("sys"),
                                        sym("recvfrom"),
                                        sym("fd"),
                                        vec![sym("+"), sym("buf"), sym("off")],
                                        vec![sym("-"), sym("n"), sym("off")],
                                        64,
                                        0,
                                        0
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym(">"), sym("rc"), 0],
                                vec![sym("set!"), sym("off"), vec![sym("+"), sym("off"), sym("rc")]],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), sym("rc"), -4],
                                    vec![
                                        sym("progn"),
                                        vec![
                                            sym("if"),
                                            vec![sym("or"), vec![sym("=="), sym("rc"), 0], vec![sym("!="), sym("rc"), -11]],
                                            vec![sym("ret"), 0]
                                        ],
                                        vec![
                                            sym("let"),
                                            vec![vec![sym("now"), sym("i64"), vec![sym("call"), "rt_acr_now_ns"]]],
                                            vec![
                                                sym("if"),
                                                vec![sym("or"), vec![sym("<"), sym("now"), 0], vec![sym(">="), sym("now"), sym("dl")]],
                                                vec![sym("ret"), 0]
                                            ],
                                            vec![
                                                sym("let"),
                                                vec![vec![sym("rem"), sym("i64"), vec![sym("-"), sym("dl"), sym("now")]]],
                                                vec![
                                                    sym("store"),
                                                    sym("i64"),
                                                    vec![sym("i64->ptr"), sym("ts_i")],
                                                    0,
                                                    vec![sym("udiv"), sym("rem"), 1000000000]
                                                ],
                                                vec![
                                                    sym("store"),
                                                    sym("i64"),
                                                    vec![sym("i64->ptr"), sym("ts_i")],
                                                    8,
                                                    vec![sym("urem"), sym("rem"), 1000000000]
                                                ],
                                                vec![
                                                    sym("store"),
                                                    sym("i32"),
                                                    vec![sym("i64->ptr"), sym("pfd_i")],
                                                    0,
                                                    vec![sym("trunc"), sym("i32"), sym("fd")]
                                                ],
                                                vec![
                                                    sym("store"),
                                                    sym("i16"),
                                                    vec![sym("i64->ptr"), sym("pfd_i")],
                                                    4,
                                                    vec![sym("trunc"), sym("i16"), 1]
                                                ],
                                                vec![
                                                    sym("store"),
                                                    sym("i16"),
                                                    vec![sym("i64->ptr"), sym("pfd_i")],
                                                    6,
                                                    vec![sym("trunc"), sym("i16"), 0]
                                                ],
                                                vec![
                                                    sym("let"),
                                                    vec![vec![sym("prc"), sym("i64"), vec![sym("sys"), sym("ppoll"), sym("pfd_i"), 1, sym("ts_i"), 0, 8]]],
                                                    vec![sym("if"), vec![sym("=="), sym("prc"), -4], vec![sym("continue")]],
                                                    vec![sym("if"), vec![sym("<="), sym("prc"), 0], vec![sym("ret"), 0]]
                                                ]
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    vec![sym("ret"), 1]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_ctrl_write_exact",
            vec![
                vec![sym("fd"), sym("i64")],
                vec![sym("buf"), sym("i64")],
                vec![sym("n"), sym("i64")],
                vec![sym("dl_ns"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("off"), sym("i64"), 0],
                    vec![sym("pfd_i"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 8]]],
                    vec![sym("ts_i"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 16]]]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("off"), sym("n")],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("rc"),
                                sym("i64"),
                                vec![
                                    sym("sys"),
                                    sym("sendto"),
                                    sym("fd"),
                                    vec![sym("+"), sym("buf"), sym("off")],
                                    vec![sym("-"), sym("n"), sym("off")],
                                    16448,
                                    0,
                                    0
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym(">"), sym("rc"), 0],
                            vec![sym("set!"), sym("off"), vec![sym("+"), sym("off"), sym("rc")]],
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("rc"), -4],
                                vec![
                                    sym("progn"),
                                    vec![sym("if"), vec![sym("!="), sym("rc"), -11], vec![sym("ret"), -1]],
                                    vec![
                                        sym("let"),
                                        vec![vec![sym("now"), sym("i64"), vec![sym("call"), "rt_acr_now_ns"]]],
                                        vec![
                                            sym("if"),
                                            vec![sym("or"), vec![sym("<"), sym("now"), 0], vec![sym(">="), sym("now"), sym("dl_ns")]],
                                            vec![sym("ret"), vec![sym("if"), vec![sym(">"), sym("off"), 0], -1, 0]]
                                        ],
                                        vec![
                                            sym("let"),
                                            vec![vec![sym("rem"), sym("i64"), vec![sym("-"), sym("dl_ns"), sym("now")]]],
                                            vec![
                                                sym("store"),
                                                sym("i64"),
                                                vec![sym("i64->ptr"), sym("ts_i")],
                                                0,
                                                vec![sym("udiv"), sym("rem"), 1000000000]
                                            ],
                                            vec![
                                                sym("store"),
                                                sym("i64"),
                                                vec![sym("i64->ptr"), sym("ts_i")],
                                                8,
                                                vec![sym("urem"), sym("rem"), 1000000000]
                                            ],
                                            vec![
                                                sym("store"),
                                                sym("i32"),
                                                vec![sym("i64->ptr"), sym("pfd_i")],
                                                0,
                                                vec![sym("trunc"), sym("i32"), sym("fd")]
                                            ],
                                            vec![
                                                sym("store"),
                                                sym("i16"),
                                                vec![sym("i64->ptr"), sym("pfd_i")],
                                                4,
                                                vec![sym("trunc"), sym("i16"), 4]
                                            ],
                                            vec![
                                                sym("store"),
                                                sym("i16"),
                                                vec![sym("i64->ptr"), sym("pfd_i")],
                                                6,
                                                vec![sym("trunc"), sym("i16"), 0]
                                            ],
                                            vec![
                                                sym("let"),
                                                vec![vec![sym("prc"), sym("i64"), vec![sym("sys"), sym("ppoll"), sym("pfd_i"), 1, sym("ts_i"), 0, 8]]],
                                                vec![sym("if"), vec![sym("=="), sym("prc"), -4], vec![sym("continue")]],
                                                vec![
                                                    sym("if"),
                                                    vec![sym("=="), sym("prc"), 0],
                                                    vec![sym("ret"), vec![sym("if"), vec![sym(">"), sym("off"), 0], -1, 0]]
                                                ],
                                                vec![sym("if"), vec![sym("<"), sym("prc"), 0], vec![sym("ret"), -1]],
                                                vec![
                                                    sym("let"),
                                                    vec![
                                                        vec![
                                                            sym("rev"),
                                                            sym("i64"),
                                                            vec![
                                                                sym("and"),
                                                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i16"), vec![sym("i64->ptr"), sym("pfd_i")], 6]],
                                                                65535
                                                            ]
                                                        ]
                                                    ],
                                                    vec![sym("if"), vec![sym("!="), vec![sym("and"), sym("rev"), 56], 0], vec![sym("ret"), -1]]
                                                ]
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ],
                vec![sym("ret"), 1]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_ctrl_alloc",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("lk"), sym("i64"), vec![sym("sym-addr"), "acr_ctrl_fl_lock"]],
                    vec![sym("fl"), sym("i64"), vec![sym("sym-addr"), "acr_ctrl_fl_head"]],
                    vec![sym("n"), sym("i64"), 0]
                ],
                vec![sym("call-void"), "rt_spin_lock", sym("lk")],
                vec![sym("set!"), sym("n"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("fl")], 0]],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("n"), 0],
                    vec![
                        sym("store"),
                        sym("i64"),
                        vec![sym("i64->ptr"), sym("fl")],
                        0,
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("n")], 0]
                    ]
                ],
                vec![sym("call-void"), "rt_spin_unlock", sym("lk")],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("n"), 0],
                    vec![sym("set!"), sym("n"), vec![sym("call"), "rt_perm_alloc_try", 64]]
                ],
                vec![sym("ret"), sym("n")]
            ]
        ]
    ]
}

/// Emit control job release and the control worker thread.
// local
fn xa_acr_reactor_node_ctrl_worker_routines() -> Val {
    vec![vec![
        sym("routine"),
        "rt_acr_ctrl_free",
        vec![vec![sym("job"), sym("i64")]],
        sym("->"),
        None,
        vec![sym("attrs"), sym("noguard")],
        vec![sym("if"), vec![sym("=="), sym("job"), 0], vec![sym("ret")]],
        vec![
            sym("let"),
            vec![
                vec![sym("lk"), sym("i64"), vec![sym("sym-addr"), "acr_ctrl_fl_lock"]],
                vec![sym("fl"), sym("i64"), vec![sym("sym-addr"), "acr_ctrl_fl_head"]]
            ],
            vec![sym("call-void"), "rt_spin_lock", sym("lk")],
            vec![
                sym("store"),
                sym("i64"),
                vec![sym("i64->ptr"), sym("job")],
                0,
                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("fl")], 0]
            ],
            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("fl")], 0, sym("job")],
            vec![sym("call-void"), "rt_spin_unlock", sym("lk")]
        ]
    ], vec![sym("routine"), "rt_acr_ctrl_worker_entry", vec![vec![sym("unused"), sym("i64")]], sym("->"), None, vec![sym("attrs"), sym("noguard")], vec![sym("let"), vec![
        vec![sym("qlk"), sym("i64"), vec![sym("sym-addr"), "acr_ctrl_q_lock"]],
        vec![sym("qhd"), sym("i64"), vec![sym("sym-addr"), "acr_ctrl_q_head"]],
        vec![sym("qtl"), sym("i64"), vec![sym("sym-addr"), "acr_ctrl_q_tail"]],
        vec![sym("qft"), sym("i64"), vec![sym("sym-addr"), "acr_ctrl_q_futex"]],
        vec![sym("qln"), sym("i64"), vec![sym("sym-addr"), "acr_ctrl_q_len"]],
        vec![sym("fbuf"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 48]]]
    ], vec![sym("while"), vec![sym("=="), 1, 1], vec![
        sym("let"),
        vec![vec![sym("job"), sym("i64"), 0], vec![sym("seq"), sym("i64"), 0]],
        vec![sym("call-void"), "rt_spin_lock", sym("qlk")],
        vec![sym("set!"), sym("job"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("qhd")], 0]],
        vec![
            sym("if"),
            vec![sym("!="), sym("job"), 0],
            vec![
                sym("let"),
                vec![vec![sym("nxt"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("job")], 0]]],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("job")], 0, 0],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("qhd")], 0, sym("nxt")],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("nxt"), 0],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("qtl")], 0, 0]
                ],
                vec![sym("xadd"), sym("i64"), vec![sym("i64->ptr"), sym("qln")], 0, -1]
            ],
            vec![sym("set!"), sym("seq"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("qft")], 0]]
        ],
        vec![sym("call-void"), "rt_spin_unlock", sym("qlk")],
        vec![
            sym("if"),
            vec![sym("=="), sym("job"), 0],
            vec![
                sym("progn"),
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
                            vec![sym("break")]
                        ]
                    ]
                ],
                vec![sym("sys-void"), sym("futex"), sym("qft"), 128, sym("seq"), 0, 0, 0],
                vec![sym("continue")]
            ]
        ],
        vec![
            sym("let*"),
            vec![
                vec![sym("jp"), sym("ptr"), vec![sym("i64->ptr"), sym("job")]],
                vec![sym("kind"), sym("i64"), vec![sym("load"), sym("i64"), sym("jp"), 8]],
                vec![sym("a0"), sym("i64"), vec![sym("load"), sym("i64"), sym("jp"), 16]],
                vec![sym("a1"), sym("i64"), vec![sym("load"), sym("i64"), sym("jp"), 24]],
                vec![sym("a2"), sym("i64"), vec![sym("load"), sym("i64"), sym("jp"), 32]],
                vec![sym("a3"), sym("i64"), vec![sym("load"), sym("i64"), sym("jp"), 40]],
                vec![sym("a4"), sym("i64"), vec![sym("load"), sym("i64"), sym("jp"), 48]],
                vec![sym("a5"), sym("i64"), vec![sym("load"), sym("i64"), sym("jp"), 56]]
            ],
            vec![sym("call-void"), "rt_acr_ctrl_free", sym("job")],
            vec![
                sym("if"),
                vec![sym("=="), sym("kind"), 1],
                vec![
                    sym("let"),
                    vec![vec![sym("now"), sym("i64"), vec![sym("call"), "rt_acr_now_ns"]]],
                    vec![
                        sym("if"),
                        vec![sym("and"), vec![sym("!="), sym("a0"), 0], vec![sym(">="), sym("now"), 0]],
                        vec![
                            sym("let"),
                            vec![vec![sym("dl"), sym("i64"), vec![sym("+"), sym("now"), 250000000]]],
                            vec![
                                sym("store"),
                                sym("i32"),
                                vec![sym("i64->ptr"), sym("fbuf")],
                                0,
                                vec![sym("trunc"), sym("i32"), 2147483650]
                            ],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("fbuf")], 4, sym("a1")],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("fbuf")], 12, sym("a2")],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("fbuf")], 20, sym("a3")],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("fbuf")], 28, sym("a4")],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("fbuf")], 36, 0],
                            vec![sym("call-void"), "rt_spin_lock", sym("a0")],
                            vec![
                                sym("let"),
                                vec![vec![sym("cfd"), sym("i64"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("a0")], 8]]],
                                vec![
                                    sym("if"),
                                    vec![sym(">="), sym("cfd"), 0],
                                    vec![
                                        sym("if"),
                                        vec![
                                            sym("<="),
                                            vec![sym("call"), "rt_acr_ctrl_write_exact", sym("cfd"), sym("fbuf"), 44, sym("dl")],
                                            0
                                        ],
                                        vec![sym("sys-void"), sym("shutdown"), sym("cfd"), 2]
                                    ]
                                ]
                            ],
                            vec![sym("call-void"), "rt_spin_unlock", sym("a0")]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("a0"), 0],
                        vec![sym("call-void"), "rt_acr_conn_release", sym("a0")]
                    ]
                ]
            ],
            vec![
                sym("if"),
                vec![sym("=="), sym("kind"), 2],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("peer"), sym("i64"), vec![sym("call"), "rt_w2p_peer_lookup", sym("a0")]],
                        vec![sym("now"), sym("i64"), vec![sym("call"), "rt_acr_now_ns"]]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("and"),
                            vec![sym("!="), sym("peer"), 0],
                            vec![sym(">="), sym("now"), 0],
                            vec![
                                sym("=="),
                                vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("peer")], 32],
                                sym("a5")
                            ],
                            vec![sym(">="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("peer")], 8], 0]
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("dl"), sym("i64"), vec![sym("+"), sym("now"), 250000000]]],
                            vec![
                                sym("store"),
                                sym("i32"),
                                vec![sym("i64->ptr"), sym("fbuf")],
                                0,
                                vec![sym("trunc"), sym("i32"), 2147483651]
                            ],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("fbuf")], 4, sym("a1")],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("fbuf")], 12, sym("a4")],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("fbuf")], 20, sym("a2")],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("fbuf")], 28, sym("a3")],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("fbuf")], 36, 0],
                            vec![
                                sym("if"),
                                vec![sym("=="), vec![sym("call"), "rt_acr_node_lock_peer", sym("peer"), sym("dl")], 0],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("pfd"),
                                            sym("i64"),
                                            vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("peer")], 8]
                                        ],
                                        vec![
                                            sym("pgen"),
                                            sym("i64"),
                                            vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("peer")], 32]
                                        ],
                                        vec![sym("dropped"), sym("i64"), 0]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("and"), vec![sym(">="), sym("pfd"), 0], vec![sym("=="), sym("pgen"), sym("a5")]],
                                        vec![
                                            sym("if"),
                                            vec![
                                                sym("<"),
                                                vec![sym("call"), "rt_acr_ctrl_write_exact", sym("pfd"), sym("fbuf"), 44, sym("dl")],
                                                0
                                            ],
                                            vec![
                                                sym("progn"),
                                                vec![sym("call-void"), "rt_acr_node_drop_fd_locked", sym("peer"), sym("pfd")],
                                                vec![sym("set!"), sym("dropped"), 1]
                                            ]
                                        ]
                                    ],
                                    vec![sym("call-void"), "rt_spin_unlock", vec![sym("+"), sym("peer"), 16]],
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), sym("dropped"), 0],
                                        vec![sym("call-void"), "rt_acr_rmon_flush_node_gen", sym("a0"), sym("a5")]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]]]]]
}

/// Emit control worker startup, job submission and async down/demonitor sends.
// local
fn xa_acr_reactor_node_ctrl_submit_routines() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_acr_ctrl_ensure",
            None,
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![
                    sym("!="),
                    vec![
                        sym("load-acq"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_ctrl_inited"]],
                        0
                    ],
                    0
                ],
                vec![sym("ret")]
            ],
            vec![
                sym("let"),
                vec![vec![sym("lk"), sym("i64"), vec![sym("sym-addr"), "acr_ctrl_init_lock"]]],
                vec![sym("call-void"), "rt_spin_lock", sym("lk")],
                vec![
                    sym("if"),
                    vec![
                        sym("!="),
                        vec![
                            sym("load-acq"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_ctrl_inited"]],
                            0
                        ],
                        0
                    ],
                    vec![sym("progn"), vec![sym("call-void"), "rt_spin_unlock", sym("lk")], vec![sym("ret")]]
                ],
                vec![
                    sym("impl"),
                    vec![
                        sym("apple"),
                        vec![
                            sym("let"),
                            vec![
                                vec![sym("tc"), sym("i64"), vec![sym("call"), "rt_w2p_alloc_thread_tc", 0, 3, 0, 0, 0, 0, 0]],
                                vec![sym("tid_out"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 8]]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("tc"), 0],
                                vec![sym("progn"), vec![sym("call-void"), "rt_spin_unlock", sym("lk")], vec![sym("ret")]]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("<"),
                                    vec![
                                        sym("call"),
                                        "rt_pal_thread_spawn_tc",
                                        vec![sym("sym-addr"), "rt_acr_ctrl_worker_entry"],
                                        0,
                                        sym("tc"),
                                        sym("tid_out")
                                    ],
                                    0
                                ],
                                vec![
                                    sym("progn"),
                                    vec![sym("sys-void"), sym("munmap"), sym("tc"), 131072],
                                    vec![sym("call-void"), "rt_spin_unlock", sym("lk")],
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
                                vec![sym("tc"), sym("i64"), vec![sym("call"), "rt_w2p_alloc_thread_tc", 0, 3, 0, 0, 0, 0, 0]],
                                vec![sym("tid_out"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 8]]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("tc"), 0],
                                vec![sym("progn"), vec![sym("call-void"), "rt_spin_unlock", sym("lk")], vec![sym("ret")]]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("<"),
                                    vec![
                                        sym("call"),
                                        "rt_pal_thread_spawn_tc",
                                        vec![sym("sym-addr"), "rt_acr_ctrl_worker_entry"],
                                        0,
                                        sym("tc"),
                                        sym("tid_out")
                                    ],
                                    0
                                ],
                                vec![
                                    sym("progn"),
                                    vec![sym("sys-void"), sym("munmap"), sym("tc"), 131072],
                                    vec![sym("call-void"), "rt_spin_unlock", sym("lk")],
                                    vec![sym("ret")]
                                ]
                            ]
                        ]
                    ],
                    vec![
                        sym("portable"),
                        vec![
                            sym("let"),
                            vec![vec![sym("stk"), sym("i64"), vec![sym("sys"), sym("mmap"), 0, 524288, 3, 34, -1, 0]]],
                            vec![
                                sym("if"),
                                vec![sym("or"), vec![sym("<="), sym("stk"), 0], vec![sym("u>"), sym("stk"), -4096]],
                                vec![sym("progn"), vec![sym("call-void"), "rt_spin_unlock", sym("lk")], vec![sym("ret")]]
                            ],
                            vec![sym("sys-void"), sym("mprotect"), sym("stk"), 4096, 0],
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
                                        vec![sym("ret")]
                                    ]
                                ],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("tid"),
                                            sym("i64"),
                                            vec![
                                                sym("call"),
                                                "rt_clone_thread",
                                                vec![sym("sym-addr"), "rt_acr_ctrl_worker_entry"],
                                                0,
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
                                            vec![sym("sys-void"), sym("munmap"), sym("tc"), 131072],
                                            vec![sym("sys-void"), sym("munmap"), sym("stk"), 524288],
                                            vec![sym("call-void"), "rt_spin_unlock", sym("lk")],
                                            vec![sym("ret")]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("store-rel"),
                    sym("i64"),
                    vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_ctrl_inited"]],
                    0,
                    1
                ],
                vec![sym("call-void"), "rt_spin_unlock", sym("lk")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_ctrl_submit",
            vec![vec![sym("job"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("if"), vec![sym("=="), sym("job"), 0], vec![sym("ret"), 0]],
            vec![sym("call-void"), "rt_acr_ctrl_ensure"],
            vec![
                sym("if"),
                vec![
                    sym("=="),
                    vec![
                        sym("load-acq"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_ctrl_inited"]],
                        0
                    ],
                    0
                ],
                vec![sym("ret"), 0]
            ],
            vec![
                sym("let"),
                vec![
                    vec![sym("qlk"), sym("i64"), vec![sym("sym-addr"), "acr_ctrl_q_lock"]],
                    vec![sym("qhd"), sym("i64"), vec![sym("sym-addr"), "acr_ctrl_q_head"]],
                    vec![sym("qtl"), sym("i64"), vec![sym("sym-addr"), "acr_ctrl_q_tail"]],
                    vec![sym("qft"), sym("i64"), vec![sym("sym-addr"), "acr_ctrl_q_futex"]],
                    vec![sym("qln"), sym("i64"), vec![sym("sym-addr"), "acr_ctrl_q_len"]]
                ],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("job")], 0, 0],
                vec![sym("call-void"), "rt_spin_lock", sym("qlk")],
                vec![
                    sym("if"),
                    vec![sym(">="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("qln")], 0], 16384],
                    vec![sym("progn"), vec![sym("call-void"), "rt_spin_unlock", sym("qlk")], vec![sym("ret"), 0]]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("tl"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("qtl")], 0]]],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("tl"), 0],
                        vec![
                            sym("progn"),
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("qhd")], 0, sym("job")],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("qtl")], 0, sym("job")]
                        ],
                        vec![
                            sym("progn"),
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("tl")], 0, sym("job")],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("qtl")], 0, sym("job")]
                        ]
                    ]
                ],
                vec![sym("xadd"), sym("i64"), vec![sym("i64->ptr"), sym("qln")], 0, 1],
                vec![sym("xadd"), sym("i64"), vec![sym("i64->ptr"), sym("qft")], 0, 1],
                vec![sym("call-void"), "rt_spin_unlock", sym("qlk")],
                vec![sym("sys-void"), sym("futex"), sym("qft"), 129, 1, 0, 0, 0],
                vec![sym("ret"), 1]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_node_send_down_async",
            vec![
                vec![sym("conn"), sym("i64")],
                vec![sym("remote_pid"), sym("i64")],
                vec![sym("watcher_lid"), sym("i64")],
                vec![sym("ref"), sym("i64")],
                vec![sym("reason_code"), sym("i64")]
            ],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("job"), sym("i64"), vec![sym("call"), "rt_acr_ctrl_alloc"]]],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("job"), 0],
                    vec![
                        sym("progn"),
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("conn"), 0],
                            vec![sym("call-void"), "rt_acr_conn_release", sym("conn")]
                        ],
                        vec![sym("ret")]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("jp"), sym("ptr"), vec![sym("i64->ptr"), sym("job")]]],
                    vec![sym("store"), sym("i64"), sym("jp"), 8, 1],
                    vec![sym("store"), sym("i64"), sym("jp"), 16, sym("conn")],
                    vec![sym("store"), sym("i64"), sym("jp"), 24, sym("remote_pid")],
                    vec![sym("store"), sym("i64"), sym("jp"), 32, sym("watcher_lid")],
                    vec![sym("store"), sym("i64"), sym("jp"), 40, sym("ref")],
                    vec![sym("store"), sym("i64"), sym("jp"), 48, sym("reason_code")],
                    vec![sym("store"), sym("i64"), sym("jp"), 56, 0],
                    vec![
                        sym("if"),
                        vec![sym("=="), vec![sym("call"), "rt_acr_ctrl_submit", sym("job")], 0],
                        vec![
                            sym("progn"),
                            vec![sym("call-void"), "rt_acr_ctrl_free", sym("job")],
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("conn"), 0],
                                vec![sym("call-void"), "rt_acr_conn_release", sym("conn")]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_node_send_demon_async",
            vec![
                vec![sym("raw_pid"), sym("i64")],
                vec![sym("dst_node"), sym("i64")],
                vec![sym("watcher_node"), sym("i64")],
                vec![sym("watcher_lid"), sym("i64")],
                vec![sym("ref"), sym("i64")],
                vec![sym("conn_gen"), sym("i64")]
            ],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("job"), sym("i64"), vec![sym("call"), "rt_acr_ctrl_alloc"]]],
                vec![sym("if"), vec![sym("=="), sym("job"), 0], vec![sym("ret")]],
                vec![
                    sym("let"),
                    vec![vec![sym("jp"), sym("ptr"), vec![sym("i64->ptr"), sym("job")]]],
                    vec![sym("store"), sym("i64"), sym("jp"), 8, 2],
                    vec![sym("store"), sym("i64"), sym("jp"), 16, sym("dst_node")],
                    vec![sym("store"), sym("i64"), sym("jp"), 24, sym("raw_pid")],
                    vec![sym("store"), sym("i64"), sym("jp"), 32, sym("watcher_lid")],
                    vec![sym("store"), sym("i64"), sym("jp"), 40, sym("ref")],
                    vec![sym("store"), sym("i64"), sym("jp"), 48, sym("watcher_node")],
                    vec![sym("store"), sym("i64"), sym("jp"), 56, sym("conn_gen")],
                    vec![
                        sym("if"),
                        vec![sym("=="), vec![sym("call"), "rt_acr_ctrl_submit", sym("job")], 0],
                        vec![sym("call-void"), "rt_acr_ctrl_free", sym("job")]
                    ]
                ]
            ]
        ]
    ]
}

/// Emit the peer watch loop and frame header reads.
// local
fn xa_acr_reactor_node_watch_routines() -> Val {
    vec![vec![
        sym("routine"),
        "rt_acr_peer_watch_read_hdr",
        vec![
            vec![sym("fd"), sym("i64")],
            vec![sym("buf"), sym("i64")],
            vec![sym("peer"), sym("i64")],
            vec![sym("my_gen"), sym("i64")]
        ],
        sym("->"),
        vec![sym("i64")],
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("let"),
            vec![
                vec![sym("off"), sym("i64"), 0],
                vec![sym("dl"), sym("i64"), 0],
                vec![sym("pfd_i"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 8]]],
                vec![sym("ts_i"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 16]]]
            ],
            vec![
                sym("while"),
                vec![sym("<"), sym("off"), 12],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("rc"),
                            sym("i64"),
                            vec![
                                sym("sys"),
                                sym("recvfrom"),
                                sym("fd"),
                                vec![sym("+"), sym("buf"), sym("off")],
                                vec![sym("-"), 12, sym("off")],
                                64,
                                0,
                                0
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym(">"), sym("rc"), 0],
                        vec![
                            sym("progn"),
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("off"), 0],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("now0"), sym("i64"), vec![sym("call"), "rt_acr_now_ns"]]],
                                    vec![sym("if"), vec![sym("<"), sym("now0"), 0], vec![sym("ret"), 0]],
                                    vec![sym("set!"), sym("dl"), vec![sym("+"), sym("now0"), 5000000000]]
                                ]
                            ],
                            vec![sym("set!"), sym("off"), vec![sym("+"), sym("off"), sym("rc")]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("rc"), -4],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("if"),
                                    vec![sym("or"), vec![sym("=="), sym("rc"), 0], vec![sym("!="), sym("rc"), -11]],
                                    vec![sym("ret"), 0]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("off"), 0],
                                    vec![
                                        sym("progn"),
                                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("ts_i")], 0, 5],
                                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("ts_i")], 8, 0]
                                    ],
                                    vec![
                                        sym("let"),
                                        vec![vec![sym("now"), sym("i64"), vec![sym("call"), "rt_acr_now_ns"]]],
                                        vec![
                                            sym("if"),
                                            vec![sym("or"), vec![sym("<"), sym("now"), 0], vec![sym(">="), sym("now"), sym("dl")]],
                                            vec![sym("ret"), 0]
                                        ],
                                        vec![
                                            sym("let"),
                                            vec![vec![sym("rem"), sym("i64"), vec![sym("-"), sym("dl"), sym("now")]]],
                                            vec![
                                                sym("store"),
                                                sym("i64"),
                                                vec![sym("i64->ptr"), sym("ts_i")],
                                                0,
                                                vec![sym("udiv"), sym("rem"), 1000000000]
                                            ],
                                            vec![
                                                sym("store"),
                                                sym("i64"),
                                                vec![sym("i64->ptr"), sym("ts_i")],
                                                8,
                                                vec![sym("urem"), sym("rem"), 1000000000]
                                            ]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("store"),
                                    sym("i32"),
                                    vec![sym("i64->ptr"), sym("pfd_i")],
                                    0,
                                    vec![sym("trunc"), sym("i32"), sym("fd")]
                                ],
                                vec![
                                    sym("store"),
                                    sym("i16"),
                                    vec![sym("i64->ptr"), sym("pfd_i")],
                                    4,
                                    vec![sym("trunc"), sym("i16"), 1]
                                ],
                                vec![
                                    sym("store"),
                                    sym("i16"),
                                    vec![sym("i64->ptr"), sym("pfd_i")],
                                    6,
                                    vec![sym("trunc"), sym("i16"), 0]
                                ],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("prc"), sym("i64"), vec![sym("sys"), sym("ppoll"), sym("pfd_i"), 1, sym("ts_i"), 0, 8]]],
                                    vec![sym("if"), vec![sym("=="), sym("prc"), -4], vec![sym("continue")]],
                                    vec![sym("if"), vec![sym("<"), sym("prc"), 0], vec![sym("ret"), 0]],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), sym("prc"), 0],
                                        vec![
                                            sym("if"),
                                            vec![sym("!="), sym("off"), 0],
                                            vec![sym("ret"), 0],
                                            vec![
                                                sym("if"),
                                                vec![
                                                    sym("or"),
                                                    vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("peer")], 8], sym("fd")],
                                                    vec![
                                                        sym("!="),
                                                        vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("peer")], 32],
                                                        sym("my_gen")
                                                    ]
                                                ],
                                                vec![sym("ret"), 0]
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ]
            ],
            vec![sym("ret"), 1]
        ]
    ], vec![sym("routine"), "rt_acr_peer_watch_loop", vec![vec![sym("ctx"), sym("i64")]], sym("->"), None, vec![sym("attrs"), sym("noguard")], vec![sym("impl"), vec![sym("acr-lib"), vec![sym("call-void"), "rt_acr_lib_thr_forget"]]], vec![
        sym("let*"),
        vec![
            vec![sym("my_fd"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ctx")], 0]],
            vec![sym("peer"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ctx")], 8]],
            vec![
                sym("peer_nid"),
                sym("i64"),
                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ctx")], 24]
            ],
            vec![
                sym("my_gen"),
                sym("i64"),
                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ctx")], 32]
            ],
            vec![sym("hdr_i"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 16]]],
            vec![sym("body_i"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 32]]]
        ],
        vec![sym("call-void"), "rt_acr_conn_release", sym("ctx")],
        vec![
            sym("while"),
            vec![sym("=="), 1, 1],
            vec![
                sym("if"),
                vec![
                    sym("=="),
                    vec![
                        sym("call"),
                        "rt_acr_peer_watch_read_hdr",
                        sym("my_fd"),
                        sym("hdr_i"),
                        sym("peer"),
                        sym("my_gen")
                    ],
                    0
                ],
                vec![sym("break")]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("hp"), sym("ptr"), vec![sym("i64->ptr"), sym("hdr_i")]],
                    vec![
                        sym("tag"),
                        sym("i64"),
                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("hp"), 0]]
                    ],
                    vec![sym("rpid"), sym("i64"), vec![sym("load"), sym("i64"), sym("hp"), 4]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("tag"), 2147483650],
                    vec![
                        sym("progn"),
                        vec![
                            sym("if"),
                            vec![
                                sym("=="),
                                vec![sym("call"), "rt_acr_node_read_exact_dl", sym("my_fd"), sym("body_i"), 32, 5000000000],
                                0
                            ],
                            vec![sym("break")]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("bp"), sym("ptr"), vec![sym("i64->ptr"), sym("body_i")]],
                                vec![sym("ref"), sym("i64"), vec![sym("load"), sym("i64"), sym("bp"), 8]],
                                vec![sym("reason"), sym("i64"), vec![sym("load"), sym("i64"), sym("bp"), 16]]
                            ],
                            vec![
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
                    vec![sym("break")]
                ]
            ]
        ],
        vec![
            sym("if"),
            vec![
                sym("and"),
                vec![
                    sym("=="),
                    vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("peer")], 8],
                    sym("my_fd")
                ],
                vec![
                    sym("=="),
                    vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("peer")], 32],
                    sym("my_gen")
                ]
            ],
            vec![
                sym("let"),
                vec![vec![sym("locked"), sym("i64"), 0]],
                vec![
                    sym("while"),
                    vec![sym("=="), sym("locked"), 0],
                    vec![
                        sym("let"),
                        vec![vec![sym("now"), sym("i64"), vec![sym("call"), "rt_acr_now_ns"]]],
                        vec![
                            sym("if"),
                            vec![
                                sym("=="),
                                vec![
                                    sym("call"),
                                    "rt_acr_node_lock_peer",
                                    sym("peer"),
                                    vec![sym("if"), vec![sym("<"), sym("now"), 0], 1, vec![sym("+"), sym("now"), 1000000000]]
                                ],
                                0
                            ],
                            vec![sym("set!"), sym("locked"), 1],
                            vec![
                                sym("if"),
                                vec![
                                    sym("or"),
                                    vec![
                                        sym("!="),
                                        vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("peer")], 8],
                                        sym("my_fd")
                                    ],
                                    vec![
                                        sym("!="),
                                        vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("peer")], 32],
                                        sym("my_gen")
                                    ]
                                ],
                                vec![sym("break")]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("locked"), 0],
                    vec![
                        sym("progn"),
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![
                                    sym("=="),
                                    vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("peer")], 8],
                                    sym("my_fd")
                                ],
                                vec![
                                    sym("=="),
                                    vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("peer")], 32],
                                    sym("my_gen")
                                ]
                            ],
                            vec![
                                sym("progn"),
                                vec![sym("call-void"), "rt_acr_reactor_del_fd", sym("my_fd"), 0],
                                vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("peer")], 8, -1]
                            ]
                        ],
                        vec![sym("call-void"), "rt_spin_unlock", vec![sym("+"), sym("peer"), 16]]
                    ]
                ]
            ]
        ],
        vec![sym("sys-void"), sym("close"), sym("my_fd")],
        vec![sym("call-void"), "rt_acr_rmon_flush_node_gen", sym("peer_nid"), sym("my_gen")],
        vec![
            sym("let*"),
            vec![
                vec![sym("tc"), sym("i64"), vec![sym("tc-load"), sym("base")]],
                vec![sym("sb"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("tc")], 584]],
                vec![sym("ssz"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("tc")], 592]],
                vec![sym("tid"), sym("i64"), vec![sym("sys"), sym("gettid")]]
            ],
            vec![
                sym("impl"),
                vec![
                    sym("apple"),
                    vec![
                        sym("if"),
                        vec![sym(">"), sym("tid"), 0],
                        vec![sym("call-void"), "rt_w2p_dead_push", sym("sb"), sym("ssz"), sym("tc"), sym("tid")]
                    ]
                ],
                vec![
                    sym("android"),
                    vec![
                        sym("if"),
                        vec![sym(">"), sym("tid"), 0],
                        vec![sym("call-void"), "rt_w2p_dead_push", sym("sb"), sym("ssz"), sym("tc"), sym("tid")]
                    ]
                ],
                vec![
                    sym("portable"),
                    vec![
                        sym("if"),
                        vec![sym("and"), vec![sym("!="), sym("sb"), 0], vec![sym(">"), sym("tid"), 0]],
                        vec![sym("call-void"), "rt_w2p_dead_push", sym("sb"), sym("ssz"), sym("tc"), sym("tid")]
                    ]
                ]
            ]
        ]
    ]], vec![
        sym("routine"),
        "rt_acr_node_read_hdr",
        vec![vec![sym("fd"), sym("i64")], vec![sym("buf"), sym("i64")]],
        sym("->"),
        vec![sym("i64")],
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("let"),
            vec![vec![sym("off"), sym("i64"), 0], vec![sym("rc"), sym("i64"), 0]],
            vec![
                sym("while"),
                vec![sym("<"), sym("off"), 12],
                vec![
                    sym("set!"),
                    sym("rc"),
                    vec![
                        sym("sys"),
                        sym("read"),
                        sym("fd"),
                        vec![sym("+"), sym("buf"), sym("off")],
                        vec![sym("-"), 12, sym("off")]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym(">"), sym("rc"), 0],
                    vec![sym("set!"), sym("off"), vec![sym("+"), sym("off"), sym("rc")]],
                    vec![
                        sym("if"),
                        vec![
                            sym("and"),
                            vec![sym("!="), sym("rc"), -4],
                            vec![sym("or"), vec![sym("!="), sym("rc"), -11], vec![sym("!="), sym("off"), 0]]
                        ],
                        vec![sym("ret"), 0]
                    ]
                ]
            ],
            vec![sym("ret"), 1]
        ]
    ]]
}

/// Emit the inbound monitor and demonitor control frame handlers, spliced into the frame loop's header scope.
// local
fn xa_acr_reactor_node_conn_ctrl_forms() -> Val {
    vec![
        vec![
            sym("if"),
            vec![sym("=="), sym("plen"), 2147483649],
            vec![
                sym("progn"),
                vec![
                    sym("if"),
                    vec![
                        sym("=="),
                        vec![sym("call"), "rt_acr_node_read_exact_dl", sym("fd"), sym("body_i"), 32, 5000000000],
                        0
                    ],
                    vec![sym("break")]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("bp"), sym("ptr"), vec![sym("i64->ptr"), sym("body_i")]],
                        vec![sym("wn"), sym("i64"), vec![sym("load"), sym("i64"), sym("bp"), 0]],
                        vec![sym("wl"), sym("i64"), vec![sym("load"), sym("i64"), sym("bp"), 8]],
                        vec![sym("ref"), sym("i64"), vec![sym("load"), sym("i64"), sym("bp"), 16]],
                        vec![sym("dst_node"), sym("i64"), vec![sym("shr"), sym("dst_pid"), 32]],
                        vec![sym("dst_local"), sym("i64"), vec![sym("and"), sym("dst_pid"), 4294967295]],
                        vec![
                            sym("my_node"),
                            sym("i64"),
                            vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_node_id"]], 0]
                        ],
                        vec![sym("cpn"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("conn")], 24]]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("<"), sym("wn"), 0],
                            vec![sym("u>"), sym("wn"), 4294967295],
                            vec![sym("<="), sym("wl"), 0],
                            vec![sym("<="), sym("ref"), 0]
                        ],
                        vec![sym("break")]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("<"), sym("cpn"), 0],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("conn")], 24, sym("wn")],
                        vec![sym("if"), vec![sym("!="), sym("cpn"), sym("wn")], vec![sym("break")]]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("st"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("dst_node"), sym("my_node")],
                                    vec![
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
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("st"), 0],
                            vec![
                                sym("progn"),
                                vec![sym("xadd"), sym("i64"), vec![sym("i64->ptr"), sym("conn")], 16, 1],
                                vec![
                                    sym("call-void"),
                                    "rt_acr_node_send_down_async",
                                    sym("conn"),
                                    sym("dst_pid"),
                                    sym("wl"),
                                    sym("ref"),
                                    2
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("<"), sym("st"), 0],
                                vec![
                                    sym("progn"),
                                    vec![sym("xadd"), sym("i64"), vec![sym("i64->ptr"), sym("conn")], 16, 1],
                                    vec![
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
                vec![sym("continue")]
            ]
        ],
        vec![
            sym("if"),
            vec![sym("=="), sym("plen"), 2147483651],
            vec![
                sym("progn"),
                vec![
                    sym("if"),
                    vec![
                        sym("=="),
                        vec![sym("call"), "rt_acr_node_read_exact_dl", sym("fd"), sym("body_i"), 32, 5000000000],
                        0
                    ],
                    vec![sym("break")]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("bp"), sym("ptr"), vec![sym("i64->ptr"), sym("body_i")]],
                        vec![sym("wn"), sym("i64"), vec![sym("load"), sym("i64"), sym("bp"), 0]],
                        vec![sym("wl"), sym("i64"), vec![sym("load"), sym("i64"), sym("bp"), 8]],
                        vec![sym("ref"), sym("i64"), vec![sym("load"), sym("i64"), sym("bp"), 16]],
                        vec![sym("dst_local"), sym("i64"), vec![sym("and"), sym("dst_pid"), 4294967295]],
                        vec![sym("cpn"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("conn")], 24]]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("<"), sym("wn"), 0],
                            vec![sym("u>"), sym("wn"), 4294967295],
                            vec![sym("<="), sym("wl"), 0],
                            vec![sym("<="), sym("ref"), 0]
                        ],
                        vec![sym("break")]
                    ],
                    vec![
                        sym("if"),
                        vec![sym(">="), sym("cpn"), 0],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("cpn"), sym("wn")],
                            vec![sym("break")],
                            vec![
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
                vec![sym("continue")]
            ]
        ]
    ]
}

/// Emit the per-connection inbound frame loop.
// local
fn xa_acr_reactor_node_conn_routines() -> Val {
    vec![vec![sym("routine"), "rt_acr_node_conn_loop", vec![vec![sym("fd"), sym("i64")]], sym("->"), None, vec![sym("attrs"), sym("noguard")], vec![sym("impl"), vec![sym("acr-lib"), vec![sym("call-void"), "rt_acr_lib_thr_forget"]]], vec![sym("let"), vec![vec![sym("hs_ok"), sym("i64"), 0], vec![sym("tok"), sym("i64"), 0], vec![sym("claimed"), sym("i64"), 0], vec![sym("conn"), sym("i64"), 0]], vec![sym("if"), vec![sym("u<"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_tcp_conn_cnt"]], 0], 128], vec![sym("set!"), sym("hs_ok"), vec![sym("call"), "rt_w2p_nsec_server_hs", sym("fd")]]], vec![sym("if"), vec![sym("!="), sym("hs_ok"), 1], vec![sym("call"), "rt_w2p_hs_rel", sym("fd")], vec![sym("progn"), vec![sym("set!"), sym("conn"), vec![sym("call"), "rt_acr_conn_alloc"]], vec![sym("if"), vec![sym("!="), sym("conn"), 0], vec![sym("progn"), vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("conn")], 8, sym("fd")], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("conn")], 24, -1], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("conn")], 32, 0], vec![sym("set!"), sym("tok"), vec![sym("call"), "rt_w2p_cpend_claim"]], vec![sym("set!"), sym("claimed"), 1], vec![sym("let"), vec![vec![sym("hdr_i"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 16]]], vec![sym("body_i"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 32]]], vec![sym("bgt_i"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 24]]]], vec![sym("while"), vec![sym("=="), 1, 1], vec![sym("if"), vec![sym("=="), vec![sym("call"), "rt_acr_node_read_hdr", sym("fd"), sym("hdr_i")], 0], vec![sym("break")]], vec![sym("let*"), vec![vec![sym("hp"), sym("ptr"), vec![sym("i64->ptr"), sym("hdr_i")]], vec![sym("plen"), sym("i64"), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("hp"), 0]]], vec![sym("dst_pid"), sym("i64"), vec![sym("load"), sym("i64"), sym("hp"), 4]]], unquote_splicing(xa_acr_reactor_node_conn_ctrl_forms()), vec![sym("if"), vec![sym("u>"), sym("plen"), 16777216], vec![sym("break")]], vec![sym("if"), vec![sym("=="), vec![sym("call"), "rt_w2p_tcl_reserve", sym("fd"), sym("tok"), sym("plen")], 0], vec![sym("break")]], vec![sym("let"), vec![vec![sym("msg"), sym("i64"), vec![sym("call"), "rt_w2p_msg_alloc", sym("plen")]]], vec![sym("if"), vec![sym("=="), sym("msg"), 0], vec![sym("let*"), vec![vec![sym("raw_ab"), sym("i64"), vec![sym("and"), vec![sym("+"), sym("plen"), 4119], -4096]], vec![sym("nsz"), sym("i64"), vec![sym("if"), vec![sym("=="), vec![sym("arch-id")], 1], 16384, 4096]], vec![sym("ab"), sym("i64"), vec![sym("if"), vec![sym("<="), sym("raw_ab"), sym("nsz")], sym("nsz"), sym("raw_ab")]], vec![sym("cidx"), sym("i64"), vec![sym("and"), sym("tok"), 255]], vec![sym("cgen0"), sym("i64"), vec![sym("shr"), sym("tok"), 8]]], vec![sym("xadd"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_remote_pend"]], 0, vec![sym("-"), 0, sym("ab")]], vec![sym("if"), vec![sym("!="), sym("cidx"), 0], vec![sym("let"), vec![vec![sym("csp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), vec![sym("sym-addr"), "rt_conn_pend"], vec![sym("shl"), sym("cidx"), 3]]]]], vec![sym("while"), vec![sym("=="), 1, 1], vec![sym("let*"), vec![vec![sym("cur"), sym("i64"), vec![sym("load-acq"), sym("i64"), sym("csp"), 0]], vec![sym("cg"), sym("i64"), vec![sym("and"), vec![sym("shr"), sym("cur"), 48], 8191]], vec![sym("cnt"), sym("i64"), vec![sym("and"), sym("cur"), 1099511627775]]], vec![sym("if"), vec![sym("or"), vec![sym("!="), sym("cg"), sym("cgen0")], vec![sym("u<"), sym("cnt"), sym("ab")]], vec![sym("break")]], vec![sym("let-mv"), vec![vec![sym("old"), sym("i64")], vec![sym("ok"), sym("b1")]], vec![sym("cas"), sym("i64"), sym("csp"), 0, sym("cur"), vec![sym("-"), sym("cur"), sym("ab")]], vec![sym("if"), sym("ok"), vec![sym("break")]]]]]]], vec![sym("break")]]], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("msg")], 16, vec![sym("or"), vec![sym("shl"), 1, 62], vec![sym("shl"), 1, 61], vec![sym("shl"), sym("tok"), 32], sym("plen")]], vec![sym("if"), vec![sym("and"), vec![sym(">"), sym("plen"), 0], vec![sym("=="), vec![sym("call"), "rt_w2p_read_exact", sym("fd"), vec![sym("+"), sym("msg"), 24], sym("plen")], 0]], vec![sym("progn"), vec![sym("call-void"), "rt_w2p_msg_free", sym("msg")], vec![sym("break")]]], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("bgt_i")], 0, 1024], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("bgt_i")], 8, 262144], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("bgt_i")], 16, 65536], vec![sym("let"), vec![vec![sym("vend"), sym("i64"), vec![sym("call"), "rt_w2p_validate_wire", vec![sym("+"), sym("msg"), 24], vec![sym("+"), vec![sym("+"), sym("msg"), 24], sym("plen")], 0, sym("bgt_i")]]], vec![sym("if"), vec![sym("!="), sym("vend"), vec![sym("+"), vec![sym("+"), sym("msg"), 24], sym("plen")]], vec![sym("progn"), vec![sym("call-void"), "rt_w2p_msg_free", sym("msg")], vec![sym("break")]]]], vec![sym("let"), vec![vec![sym("dst_node"), sym("i64"), vec![sym("shr"), sym("dst_pid"), 32]], vec![sym("dst_local"), sym("i64"), vec![sym("and"), sym("dst_pid"), 4294967295]], vec![sym("my_node"), sym("i64"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_node_id"]], 0]]], vec![sym("if"), vec![sym("=="), sym("dst_node"), sym("my_node")], vec![sym("let"), vec![vec![sym("act"), sym("i64"), vec![sym("call"), "rt_acr_tbl_lookup", sym("dst_local")]]], vec![sym("if"), vec![sym("!="), sym("act"), 0], vec![sym("let"), vec![vec![sym("dres"), sym("i64"), vec![sym("call"), "rt_acr_deliver_msg", sym("act"), sym("msg"), 0]], vec![sym("tries"), sym("i64"), 0], vec![sym("bts_i"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 16]]]], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("bts_i")], 0, 0], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("bts_i")], 8, 1000000], vec![sym("while"), vec![sym("and"), vec![sym("=="), sym("dres"), -1], vec![sym("<"), sym("tries"), 2000]], vec![sym("sys-void"), sym("nanosleep"), sym("bts_i"), 0], vec![sym("set!"), sym("dres"), vec![sym("call"), "rt_acr_deliver_msg", sym("act"), sym("msg"), 0]], vec![sym("set!"), sym("tries"), vec![sym("+"), sym("tries"), 1]]], vec![sym("call-void"), "rt_acr_desc_release", sym("act")], vec![sym("if"), vec![sym("<="), sym("dres"), 0], vec![sym("progn"), vec![sym("call-void"), "rt_w2p_msg_free", sym("msg")], vec![sym("if"), vec![sym("=="), sym("dres"), -1], vec![sym("break")]]]]], vec![sym("call-void"), "rt_w2p_msg_free", sym("msg")]]], vec![sym("call-void"), "rt_w2p_msg_free", sym("msg")]]]]]]]]]]], vec![sym("if"), vec![sym("and"), vec![sym("!="), sym("claimed"), 0], vec![sym("!="), vec![sym("and"), sym("tok"), 255], 0]], vec![sym("let*"), vec![vec![sym("idx"), sym("i64"), vec![sym("and"), sym("tok"), 255]], vec![sym("sp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), vec![sym("sym-addr"), "rt_conn_pend"], vec![sym("shl"), sym("idx"), 3]]]]], vec![sym("while"), vec![sym("=="), 1, 1], vec![sym("let"), vec![vec![sym("cur"), sym("i64"), vec![sym("load-acq"), sym("i64"), sym("sp"), 0]]], vec![sym("let-mv"), vec![vec![sym("old"), sym("i64")], vec![sym("ok"), sym("b1")]], vec![sym("cas"), sym("i64"), sym("sp"), 0, sym("cur"), vec![sym("and"), sym("cur"), vec![sym("xor"), -1, vec![sym("shl"), 1, 62]]]], vec![sym("if"), sym("ok"), vec![sym("break")]]]]]]], vec![sym("if"), vec![sym("=="), sym("hs_ok"), 1], vec![sym("xadd"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_tcp_conn_cnt"]], 0, -1]], vec![sym("if"), vec![sym("!="), sym("conn"), 0], vec![sym("progn"), vec![sym("call-void"), "rt_acr_rwatch_purge_conn", sym("conn")], vec![sym("call-void"), "rt_acr_conn_close", sym("conn")], vec![sym("call-void"), "rt_acr_conn_release", sym("conn")]], vec![sym("sys-void"), sym("close"), sym("fd")]], vec![sym("let*"), vec![vec![sym("tc"), sym("i64"), vec![sym("tc-load"), sym("base")]], vec![sym("sb"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("tc")], 584]], vec![sym("ssz"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("tc")], 592]], vec![sym("tid"), sym("i64"), vec![sym("sys"), sym("gettid")]]], vec![sym("impl"), vec![sym("apple"), vec![sym("if"), vec![sym(">"), sym("tid"), 0], vec![sym("call-void"), "rt_w2p_dead_push", sym("sb"), sym("ssz"), sym("tc"), sym("tid")]]], vec![sym("android"), vec![sym("if"), vec![sym(">"), sym("tid"), 0], vec![sym("call-void"), "rt_w2p_dead_push", sym("sb"), sym("ssz"), sym("tc"), sym("tid")]]], vec![sym("portable"), vec![sym("if"), vec![sym("and"), vec![sym("!="), sym("sb"), 0], vec![sym(">"), sym("tid"), 0]], vec![sym("call-void"), "rt_w2p_dead_push", sym("sb"), sym("ssz"), sym("tc"), sym("tid")]]]]]]]]
}

/// Emit the inbound accept loop.
// local
fn xa_acr_reactor_node_accept_routines() -> Val {
    vec![vec![sym("routine"), "rt_acr_node_accept_loop", vec![vec![sym("lfd"), sym("i64")]], sym("->"), None, vec![sym("attrs"), sym("noguard")], vec![sym("impl"), vec![sym("acr-lib"), vec![sym("call-void"), "rt_acr_lib_thr_forget"]]], vec![sym("let"), vec![
        vec![sym("one_i"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 4]]],
        vec![sym("ts_i"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 16]]]
    ], vec![
        sym("store"),
        sym("i32"),
        vec![sym("i64->ptr"), sym("one_i")],
        0,
        vec![sym("trunc"), sym("i32"), 1]
    ], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("ts_i")], 0, 0], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("ts_i")], 8, 50000000], vec![
        sym("while"),
        vec![sym("=="), 1, 1],
        vec![sym("call-void"), "rt_w2p_reap_dead_threads"],
        vec![
            sym("let"),
            vec![vec![sym("cfd"), sym("i64"), vec![sym("sys"), sym("accept4"), sym("lfd"), 0, 0, 524288]]],
            vec![sym("if"), vec![sym("=="), sym("cfd"), -4], vec![sym("continue")]],
            vec![
                sym("if"),
                vec![sym("<"), sym("cfd"), 0],
                vec![
                    sym("progn"),
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("=="), sym("cfd"), -9],
                            vec![sym("=="), sym("cfd"), -22],
                            vec![sym("=="), sym("cfd"), -88]
                        ],
                        vec![sym("break")]
                    ],
                    vec![sym("sys-void"), sym("nanosleep"), sym("ts_i"), 0],
                    vec![sym("continue")]
                ]
            ],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("call"), "rt_w2p_hs_reg", sym("cfd")], 0],
                vec![sym("progn"), vec![sym("sys-void"), sym("close"), sym("cfd")], vec![sym("continue")]]
            ],
            vec![sym("sys-void"), sym("setsockopt"), sym("cfd"), 6, 1, sym("one_i"), 4],
            vec![
                sym("impl"),
                vec![
                    sym("apple"),
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("tc"), sym("i64"), vec![sym("call"), "rt_w2p_alloc_thread_tc", 0, 3, 0, 0, 0, 0, 0]],
                            vec![sym("tid_out"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 8]]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("tc"), 0],
                            vec![
                                sym("progn"),
                                vec![sym("call"), "rt_w2p_hs_rel", sym("cfd")],
                                vec![sym("sys-void"), sym("close"), sym("cfd")],
                                vec![sym("continue")]
                            ]
                        ],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("tc")], 584, 0],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("tc")], 592, 0],
                        vec![
                            sym("if"),
                            vec![
                                sym("<"),
                                vec![
                                    sym("call"),
                                    "rt_pal_thread_spawn_tc",
                                    vec![sym("sym-addr"), "rt_acr_node_conn_loop"],
                                    sym("cfd"),
                                    sym("tc"),
                                    sym("tid_out")
                                ],
                                0
                            ],
                            vec![
                                sym("progn"),
                                vec![sym("sys-void"), sym("munmap"), sym("tc"), 131072],
                                vec![sym("call"), "rt_w2p_hs_rel", sym("cfd")],
                                vec![sym("sys-void"), sym("close"), sym("cfd")]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("android"),
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("tc"), sym("i64"), vec![sym("call"), "rt_w2p_alloc_thread_tc", 0, 3, 0, 0, 0, 0, 0]],
                            vec![sym("tid_out"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 8]]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("tc"), 0],
                            vec![
                                sym("progn"),
                                vec![sym("call"), "rt_w2p_hs_rel", sym("cfd")],
                                vec![sym("sys-void"), sym("close"), sym("cfd")],
                                vec![sym("continue")]
                            ]
                        ],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("tc")], 584, 0],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("tc")], 592, 0],
                        vec![
                            sym("if"),
                            vec![
                                sym("<"),
                                vec![
                                    sym("call"),
                                    "rt_pal_thread_spawn_tc",
                                    vec![sym("sym-addr"), "rt_acr_node_conn_loop"],
                                    sym("cfd"),
                                    sym("tc"),
                                    sym("tid_out")
                                ],
                                0
                            ],
                            vec![
                                sym("progn"),
                                vec![sym("sys-void"), sym("munmap"), sym("tc"), 131072],
                                vec![sym("call"), "rt_w2p_hs_rel", sym("cfd")],
                                vec![sym("sys-void"), sym("close"), sym("cfd")]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("portable"),
                    vec![
                        sym("let"),
                        vec![vec![sym("stk"), sym("i64"), vec![sym("sys"), sym("mmap"), 0, 2097152, 3, 34, -1, 0]]],
                        vec![
                            sym("if"),
                            vec![sym("or"), vec![sym("<="), sym("stk"), 0], vec![sym("u>"), sym("stk"), -4096]],
                            vec![
                                sym("progn"),
                                vec![sym("call"), "rt_w2p_hs_rel", sym("cfd")],
                                vec![sym("sys-void"), sym("close"), sym("cfd")],
                                vec![sym("continue")]
                            ]
                        ],
                        vec![sym("sys-void"), sym("mprotect"), sym("stk"), 4096, 0],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("tc"),
                                    sym("i64"),
                                    vec![sym("call"), "rt_w2p_alloc_thread_tc", 0, 3, 0, vec![sym("+"), sym("stk"), 131072], 0, 0, 0]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("tc"), 0],
                                vec![
                                    sym("progn"),
                                    vec![sym("sys-void"), sym("munmap"), sym("stk"), 2097152],
                                    vec![sym("call"), "rt_w2p_hs_rel", sym("cfd")],
                                    vec![sym("sys-void"), sym("close"), sym("cfd")],
                                    vec![sym("continue")]
                                ]
                            ],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("tc")], 584, sym("stk")],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("tc")], 592, 2097152],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("tid"),
                                        sym("i64"),
                                        vec![
                                            sym("call"),
                                            "rt_clone_thread",
                                            vec![sym("sym-addr"), "rt_acr_node_conn_loop"],
                                            sym("cfd"),
                                            vec![sym("+"), sym("stk"), 2097136],
                                            sym("tc")
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("<"), sym("tid"), 0],
                                    vec![
                                        sym("progn"),
                                        vec![sym("sys-void"), sym("munmap"), sym("tc"), 131072],
                                        vec![sym("sys-void"), sym("munmap"), sym("stk"), 2097152],
                                        vec![sym("call"), "rt_w2p_hs_rel", sym("cfd")],
                                        vec![sym("sys-void"), sym("close"), sym("cfd")]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]]]]
}

/// Emit node-listen's Apple and Android impl arms, which start the accept loop on a libSystem or Bionic pthread.
// local
fn xa_acr_reactor_node_listen_pthread_forms() -> Val {
    vec![
        vec![
            sym("apple"),
            vec![
                sym("let"),
                vec![
                    vec![sym("tc"), sym("i64"), vec![sym("call"), "rt_w2p_alloc_thread_tc", 0, 3, 0, 0, 0, 0, 0]],
                    vec![sym("tid_out"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 8]]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("tc"), 0],
                    vec![
                        sym("progn"),
                        vec![sym("sys-void"), sym("close"), sym("fd")],
                        vec![
                            sym("store-rel"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_node_listen_claimed"]],
                            0,
                            0
                        ],
                        vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "acr_d_node_msg_clone_err"]],
                        vec![sym("ret"), vec![None]]
                    ]
                ],
                vec![
                    sym("store-rel"),
                    sym("i64"),
                    vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_node_id"]],
                    0,
                    sym("ni")
                ],
                vec![
                    sym("store-rel"),
                    sym("i64"),
                    vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_listen_port"]],
                    0,
                    sym("bport")
                ],
                vec![
                    sym("store-rel"),
                    sym("i64"),
                    vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_listen_fd"]],
                    0,
                    sym("fd")
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("<"),
                        vec![
                            sym("call"),
                            "rt_pal_thread_spawn_tc",
                            vec![sym("sym-addr"), "rt_acr_node_accept_loop"],
                            sym("fd"),
                            sym("tc"),
                            sym("tid_out")
                        ],
                        0
                    ],
                    vec![
                        sym("progn"),
                        vec![
                            sym("store-rel"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_listen_fd"]],
                            0,
                            -1
                        ],
                        vec![
                            sym("store-rel"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_listen_port"]],
                            0,
                            0
                        ],
                        vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_node_id"]], 0, 0],
                        vec![sym("sys-void"), sym("munmap"), sym("tc"), 131072],
                        vec![sym("sys-void"), sym("close"), sym("fd")],
                        vec![
                            sym("store-rel"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_node_listen_claimed"]],
                            0,
                            0
                        ],
                        vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "acr_d_node_msg_clone_err"]],
                        vec![sym("ret"), vec![None]]
                    ]
                ]
            ],
            vec![
                sym("store-rel"),
                sym("i64"),
                vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_node_listen_claimed"]],
                0,
                2
            ],
            vec![sym("ret"), vec![sym("true")]]
        ],
        vec![
            sym("android"),
            vec![
                sym("let"),
                vec![
                    vec![sym("tc"), sym("i64"), vec![sym("call"), "rt_w2p_alloc_thread_tc", 0, 3, 0, 0, 0, 0, 0]],
                    vec![sym("tid_out"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 8]]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("tc"), 0],
                    vec![
                        sym("progn"),
                        vec![sym("sys-void"), sym("close"), sym("fd")],
                        vec![
                            sym("store-rel"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_node_listen_claimed"]],
                            0,
                            0
                        ],
                        vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "acr_d_node_msg_clone_err"]],
                        vec![sym("ret"), vec![None]]
                    ]
                ],
                vec![
                    sym("store-rel"),
                    sym("i64"),
                    vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_node_id"]],
                    0,
                    sym("ni")
                ],
                vec![
                    sym("store-rel"),
                    sym("i64"),
                    vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_listen_port"]],
                    0,
                    sym("bport")
                ],
                vec![
                    sym("store-rel"),
                    sym("i64"),
                    vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_listen_fd"]],
                    0,
                    sym("fd")
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("<"),
                        vec![
                            sym("call"),
                            "rt_pal_thread_spawn_tc",
                            vec![sym("sym-addr"), "rt_acr_node_accept_loop"],
                            sym("fd"),
                            sym("tc"),
                            sym("tid_out")
                        ],
                        0
                    ],
                    vec![
                        sym("progn"),
                        vec![
                            sym("store-rel"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_listen_fd"]],
                            0,
                            -1
                        ],
                        vec![
                            sym("store-rel"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_listen_port"]],
                            0,
                            0
                        ],
                        vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_node_id"]], 0, 0],
                        vec![sym("sys-void"), sym("munmap"), sym("tc"), 131072],
                        vec![sym("sys-void"), sym("close"), sym("fd")],
                        vec![
                            sym("store-rel"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_node_listen_claimed"]],
                            0,
                            0
                        ],
                        vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "acr_d_node_msg_clone_err"]],
                        vec![sym("ret"), vec![None]]
                    ]
                ]
            ],
            vec![
                sym("store-rel"),
                sym("i64"),
                vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_node_listen_claimed"]],
                0,
                2
            ],
            vec![sym("ret"), vec![sym("true")]]
        ]
    ]
}

/// Emit node-listen.
// local
fn xa_acr_reactor_node_listen_routines() -> Val {
    vec![vec![sym("routine"), "rt_acr_node_listen", vec![vec![sym("node_id"), sym("val")], vec![sym("port"), sym("val")]], sym("->"), vec![sym("val")], vec![sym("call-void"), "rt_w1s_chk_cap", 8], vec![sym("let"), vec![vec![sym("wn"), sym("i64"), vec![sym("val->i64"), sym("node_id")]], vec![sym("wp"), sym("i64"), vec![sym("val->i64"), sym("port")]]], vec![sym("if"), vec![sym("or"), vec![sym("!="), vec![sym("and"), sym("wn"), 7], 0], vec![sym("!="), vec![sym("and"), sym("wp"), 7], 0]], vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), vec![None]]]], vec![sym("let"), vec![vec![sym("ni"), sym("i64"), vec![sym("sar"), sym("wn"), 3]], vec![sym("pi"), sym("i64"), vec![sym("sar"), sym("wp"), 3]]], vec![sym("if"), vec![sym("or"), vec![sym("=="), sym("ni"), 0], vec![sym("=="), sym("ni"), 4294967295]], vec![sym("progn"), vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "acr_d_node_msg_id0"]], vec![sym("ret"), vec![None]]]], vec![sym("if"), vec![sym("or"), vec![sym("<"), sym("ni"), 0], vec![sym("u>"), sym("ni"), 4294967295], vec![sym("<"), sym("pi"), 0], vec![sym(">"), sym("pi"), 65535]], vec![sym("progn"), vec![sym("call-void"), "rt_prim_oob"], vec![sym("ret"), vec![None]]]], vec![sym("let-mv"), vec![vec![sym("ck_p"), sym("i64")], vec![sym("ck_l"), sym("i64")]], vec![sym("call"), "rt_w2p_cookie_get"], vec![sym("if"), vec![sym("=="), sym("ck_p"), 0], vec![sym("progn"), vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "acr_d_node_msg_cookie"]], vec![sym("ret"), vec![None]]]]], vec![sym("let"), vec![vec![sym("baddr"), sym("i64"), vec![sym("call"), "rt_w2p_bind_addr"]], vec![sym("claim_a"), sym("i64"), vec![sym("sym-addr"), "acr_node_listen_claimed"]], vec![sym("wts_i"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 16]]], vec![sym("spins"), sym("i64"), 0]], vec![sym("call-void"), "rt_w2p_enter_multicore"], vec![sym("call-void"), "rt_acr_ensure_sched"], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("wts_i")], 0, 0], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("wts_i")], 8, 100000], vec![sym("while"), vec![sym("=="), 1, 1], vec![sym("let-mv"), vec![vec![sym("old_c"), sym("i64")], vec![sym("claimed_ok"), sym("b1")]], vec![sym("cas"), sym("i64"), vec![sym("i64->ptr"), sym("claim_a")], 0, 0, 1], vec![sym("if"), sym("claimed_ok"), vec![sym("break")]], vec![sym("if"), vec![sym("=="), sym("old_c"), 2], vec![sym("let"), vec![vec![sym("cur_nid"), sym("i64"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_node_id"]], 0]], vec![sym("cur_port"), sym("i64"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_listen_port"]], 0]]], vec![sym("if"), vec![sym("and"), vec![sym("=="), sym("ni"), sym("cur_nid")], vec![sym("or"), vec![sym("=="), sym("pi"), 0], vec![sym("=="), sym("pi"), sym("cur_port")]]], vec![sym("ret"), vec![sym("true")]], vec![sym("progn"), vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "acr_d_node_msg_relisten"]], vec![sym("ret"), vec![None]]]]]], vec![sym("set!"), sym("spins"), vec![sym("+"), sym("spins"), 1]], vec![sym("if"), vec![sym(">"), sym("spins"), 100000], vec![sym("progn"), vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "acr_d_node_msg_relisten"]], vec![sym("ret"), vec![None]]]], vec![sym("sys-void"), sym("nanosleep"), sym("wts_i"), 0]]], vec![sym("let"), vec![vec![sym("cur_nid"), sym("i64"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_node_id"]], 0]], vec![sym("cur_lfd"), sym("i64"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_listen_fd"]], 0]]], vec![sym("if"), vec![sym("or"), vec![sym("and"), vec![sym("!="), sym("cur_nid"), 0], vec![sym("!="), sym("cur_nid"), sym("ni")]], vec![sym(">="), sym("cur_lfd"), 0]], vec![sym("progn"), vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("claim_a")], 0, 0], vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "acr_d_node_msg_relisten"]], vec![sym("ret"), vec![None]]]]], vec![sym("let"), vec![vec![sym("fd"), sym("i64"), vec![sym("sys"), sym("socket"), 2, 524289, 0]]], vec![sym("if"), vec![sym("<"), sym("fd"), 0], vec![sym("progn"), vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("claim_a")], 0, 0], vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "acr_d_node_msg_net_err"]], vec![sym("ret"), vec![None]]]], vec![sym("let"), vec![vec![sym("one"), sym("ptr"), vec![sym("alloca"), 4]], vec![sym("sa"), sym("ptr"), vec![sym("alloca"), 16]], vec![sym("sa_out_i"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 16]]], vec![sym("alen_i"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 8]]], vec![sym("bport"), sym("i64"), sym("pi")]], vec![sym("store"), sym("i32"), sym("one"), 0, vec![sym("trunc"), sym("i32"), 1]], vec![sym("sys-void"), sym("setsockopt"), sym("fd"), 1, 2, vec![sym("ptr->i64"), sym("one")], 4], vec![sym("memset"), sym("sa"), vec![sym("trunc"), sym("i8"), 0], 16], vec![sym("store"), sym("i16"), sym("sa"), 0, vec![sym("trunc"), sym("i16"), 2]], vec![sym("store"), sym("i8"), sym("sa"), 2, vec![sym("trunc"), sym("i8"), vec![sym("shr"), sym("pi"), 8]]], vec![sym("store"), sym("i8"), sym("sa"), 3, vec![sym("trunc"), sym("i8"), sym("pi")]], vec![sym("store"), sym("i32"), sym("sa"), 4, vec![sym("trunc"), sym("i32"), sym("baddr")]], vec![sym("if"), vec![sym("<"), vec![sym("sys"), sym("bind"), sym("fd"), vec![sym("ptr->i64"), sym("sa")], 16], 0], vec![sym("progn"), vec![sym("sys-void"), sym("close"), sym("fd")], vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("claim_a")], 0, 0], vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "acr_d_node_msg_bind_err"]], vec![sym("ret"), vec![None]]]], vec![sym("if"), vec![sym("<"), vec![sym("sys"), sym("listen"), sym("fd"), 64], 0], vec![sym("progn"), vec![sym("sys-void"), sym("close"), sym("fd")], vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("claim_a")], 0, 0], vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "acr_d_node_msg_bind_err"]], vec![sym("ret"), vec![None]]]], vec![sym("memset"), vec![sym("i64->ptr"), sym("sa_out_i")], vec![sym("trunc"), sym("i8"), 0], 16], vec![sym("store"), sym("i32"), vec![sym("i64->ptr"), sym("alen_i")], 0, vec![sym("trunc"), sym("i32"), 16]], vec![sym("if"), vec![sym(">="), vec![sym("call"), "rt_acr_sys_getsockname", sym("fd"), sym("sa_out_i"), sym("alen_i")], 0], vec![sym("set!"), sym("bport"), vec![sym("or"), vec![sym("shl"), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("sa_out_i")], 2]], 8], vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("sa_out_i")], 3]]]]], vec![sym("impl"), unquote_splicing(xa_acr_reactor_node_listen_pthread_forms()), vec![sym("portable"), vec![sym("let"), vec![vec![sym("stk"), sym("i64"), vec![sym("sys"), sym("mmap"), 0, 2097152, 3, 34, -1, 0]]], vec![sym("if"), vec![sym("or"), vec![sym("<="), sym("stk"), 0], vec![sym("u>"), sym("stk"), -4096]], vec![sym("progn"), vec![sym("sys-void"), sym("close"), sym("fd")], vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_node_listen_claimed"]], 0, 0], vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "acr_d_node_msg_clone_err"]], vec![sym("ret"), vec![None]]]], vec![sym("sys-void"), sym("mprotect"), sym("stk"), 4096, 0], vec![sym("let"), vec![vec![sym("tc"), sym("i64"), vec![sym("call"), "rt_w2p_alloc_thread_tc", 0, 3, 0, vec![sym("+"), sym("stk"), 131072], 0, 0, 0]]], vec![sym("if"), vec![sym("=="), sym("tc"), 0], vec![sym("progn"), vec![sym("sys-void"), sym("munmap"), sym("stk"), 2097152], vec![sym("sys-void"), sym("close"), sym("fd")], vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_node_listen_claimed"]], 0, 0], vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "acr_d_node_msg_clone_err"]], vec![sym("ret"), vec![None]]]], vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_node_id"]], 0, sym("ni")], vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_listen_port"]], 0, sym("bport")], vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_listen_fd"]], 0, sym("fd")], vec![sym("let"), vec![vec![sym("tid"), sym("i64"), vec![sym("call"), "rt_clone_thread", vec![sym("sym-addr"), "rt_acr_node_accept_loop"], sym("fd"), vec![sym("+"), sym("stk"), 2097136], sym("tc")]]], vec![sym("if"), vec![sym("<"), sym("tid"), 0], vec![sym("progn"), vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_listen_fd"]], 0, -1], vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_listen_port"]], 0, 0], vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_node_id"]], 0, 0], vec![sym("sys-void"), sym("munmap"), sym("tc"), 131072], vec![sym("sys-void"), sym("munmap"), sym("stk"), 2097152], vec![sym("sys-void"), sym("close"), sym("fd")], vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_node_listen_claimed"]], 0, 0], vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "acr_d_node_msg_clone_err"]], vec![sym("ret"), vec![None]]]]]]], vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_node_listen_claimed"]], 0, 2], vec![sym("ret"), vec![sym("true")]]]]]]]]]]]
}

/// Emit node-connect's Apple and Android impl arms, which publish the connection and start its watcher on a pthread.
// local
fn xa_acr_reactor_node_connect_pthread_forms() -> Val {
    vec![
        vec![
            sym("apple"),
            vec![
                sym("let"),
                vec![vec![sym("ctx"), sym("i64"), vec![sym("call"), "rt_acr_conn_alloc"]]],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("ctx"), 0],
                    vec![
                        sym("progn"),
                        vec![sym("sys-void"), sym("close"), sym("fd")],
                        vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "acr_d_node_msg_clone_err"]],
                        vec![sym("ret"), vec![None]]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("tc"), sym("i64"), vec![sym("call"), "rt_w2p_alloc_thread_tc", 0, 3, 0, 0, 0, 0, 0]],
                        vec![sym("tid_out"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 8]]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("tc"), 0],
                        vec![
                            sym("progn"),
                            vec![sym("call-void"), "rt_acr_conn_release", sym("ctx")],
                            vec![sym("sys-void"), sym("close"), sym("fd")],
                            vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "acr_d_node_msg_clone_err"]],
                            vec![sym("ret"), vec![None]]
                        ]
                    ],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("tc")], 584, 0],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("tc")], 592, 0],
                    vec![
                        sym("let"),
                        vec![vec![sym("now"), sym("i64"), vec![sym("call"), "rt_acr_now_ns"]]],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("<"), sym("now"), 0],
                                vec![
                                    sym("!="),
                                    vec![sym("call"), "rt_acr_node_lock_peer", sym("peer"), vec![sym("+"), sym("now"), 10000000000]],
                                    0
                                ]
                            ],
                            vec![
                                sym("progn"),
                                vec![sym("call-void"), "rt_acr_conn_release", sym("ctx")],
                                vec![sym("sys-void"), sym("munmap"), sym("tc"), 131072],
                                vec![sym("sys-void"), sym("close"), sym("fd")],
                                vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "acr_d_node_msg_net_err"]],
                                vec![sym("ret"), vec![None]]
                            ]
                        ]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("old_fd"),
                                sym("i64"),
                                vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("peer")], 8]
                            ],
                            vec![
                                sym("old_gen"),
                                sym("i64"),
                                vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("peer")], 32]
                            ],
                            vec![sym("new_gen"), sym("i64"), vec![sym("+"), sym("old_gen"), 1]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym(">="), sym("old_fd"), 0],
                            vec![
                                sym("progn"),
                                vec![sym("call-void"), "rt_acr_reactor_del_fd", sym("old_fd"), 0],
                                vec![sym("sys-void"), sym("shutdown"), sym("old_fd"), 2]
                            ]
                        ],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("ctx")], 0, sym("fd")],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("ctx")], 8, sym("peer")],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("ctx")], 24, sym("ni")],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("ctx")], 32, sym("new_gen")],
                        vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("peer")], 32, sym("new_gen")],
                        vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("peer")], 8, sym("fd")],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("sres"),
                                    sym("i64"),
                                    vec![
                                        sym("call"),
                                        "rt_pal_thread_spawn_tc",
                                        vec![sym("sym-addr"), "rt_acr_peer_watch_loop"],
                                        sym("ctx"),
                                        sym("tc"),
                                        sym("tid_out")
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("<"), sym("sres"), 0],
                                vec![
                                    sym("progn"),
                                    vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("peer")], 8, -1],
                                    vec![sym("call-void"), "rt_spin_unlock", vec![sym("+"), sym("peer"), 16]],
                                    vec![
                                        sym("if"),
                                        vec![sym(">="), sym("old_fd"), 0],
                                        vec![sym("call-void"), "rt_acr_rmon_flush_node_gen", sym("ni"), sym("old_gen")]
                                    ],
                                    vec![sym("call-void"), "rt_acr_conn_release", sym("ctx")],
                                    vec![sym("sys-void"), sym("munmap"), sym("tc"), 131072],
                                    vec![sym("sys-void"), sym("close"), sym("fd")],
                                    vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "acr_d_node_msg_clone_err"]],
                                    vec![sym("ret"), vec![None]]
                                ]
                            ],
                            vec![sym("call-void"), "rt_spin_unlock", vec![sym("+"), sym("peer"), 16]],
                            vec![
                                sym("if"),
                                vec![sym(">="), sym("old_fd"), 0],
                                vec![sym("call-void"), "rt_acr_rmon_flush_node_gen", sym("ni"), sym("old_gen")]
                            ]
                        ]
                    ],
                    vec![sym("ret"), vec![sym("true")]]
                ]
            ]
        ],
        vec![
            sym("android"),
            vec![
                sym("let"),
                vec![vec![sym("ctx"), sym("i64"), vec![sym("call"), "rt_acr_conn_alloc"]]],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("ctx"), 0],
                    vec![
                        sym("progn"),
                        vec![sym("sys-void"), sym("close"), sym("fd")],
                        vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "acr_d_node_msg_clone_err"]],
                        vec![sym("ret"), vec![None]]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("tc"), sym("i64"), vec![sym("call"), "rt_w2p_alloc_thread_tc", 0, 3, 0, 0, 0, 0, 0]],
                        vec![sym("tid_out"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 8]]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("tc"), 0],
                        vec![
                            sym("progn"),
                            vec![sym("call-void"), "rt_acr_conn_release", sym("ctx")],
                            vec![sym("sys-void"), sym("close"), sym("fd")],
                            vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "acr_d_node_msg_clone_err"]],
                            vec![sym("ret"), vec![None]]
                        ]
                    ],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("tc")], 584, 0],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("tc")], 592, 0],
                    vec![
                        sym("let"),
                        vec![vec![sym("now"), sym("i64"), vec![sym("call"), "rt_acr_now_ns"]]],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("<"), sym("now"), 0],
                                vec![
                                    sym("!="),
                                    vec![sym("call"), "rt_acr_node_lock_peer", sym("peer"), vec![sym("+"), sym("now"), 10000000000]],
                                    0
                                ]
                            ],
                            vec![
                                sym("progn"),
                                vec![sym("call-void"), "rt_acr_conn_release", sym("ctx")],
                                vec![sym("sys-void"), sym("munmap"), sym("tc"), 131072],
                                vec![sym("sys-void"), sym("close"), sym("fd")],
                                vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "acr_d_node_msg_net_err"]],
                                vec![sym("ret"), vec![None]]
                            ]
                        ]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("old_fd"),
                                sym("i64"),
                                vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("peer")], 8]
                            ],
                            vec![
                                sym("old_gen"),
                                sym("i64"),
                                vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("peer")], 32]
                            ],
                            vec![sym("new_gen"), sym("i64"), vec![sym("+"), sym("old_gen"), 1]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym(">="), sym("old_fd"), 0],
                            vec![
                                sym("progn"),
                                vec![sym("call-void"), "rt_acr_reactor_del_fd", sym("old_fd"), 0],
                                vec![sym("sys-void"), sym("shutdown"), sym("old_fd"), 2]
                            ]
                        ],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("ctx")], 0, sym("fd")],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("ctx")], 8, sym("peer")],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("ctx")], 24, sym("ni")],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("ctx")], 32, sym("new_gen")],
                        vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("peer")], 32, sym("new_gen")],
                        vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("peer")], 8, sym("fd")],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("sres"),
                                    sym("i64"),
                                    vec![
                                        sym("call"),
                                        "rt_pal_thread_spawn_tc",
                                        vec![sym("sym-addr"), "rt_acr_peer_watch_loop"],
                                        sym("ctx"),
                                        sym("tc"),
                                        sym("tid_out")
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("<"), sym("sres"), 0],
                                vec![
                                    sym("progn"),
                                    vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("peer")], 8, -1],
                                    vec![sym("call-void"), "rt_spin_unlock", vec![sym("+"), sym("peer"), 16]],
                                    vec![
                                        sym("if"),
                                        vec![sym(">="), sym("old_fd"), 0],
                                        vec![sym("call-void"), "rt_acr_rmon_flush_node_gen", sym("ni"), sym("old_gen")]
                                    ],
                                    vec![sym("call-void"), "rt_acr_conn_release", sym("ctx")],
                                    vec![sym("sys-void"), sym("munmap"), sym("tc"), 131072],
                                    vec![sym("sys-void"), sym("close"), sym("fd")],
                                    vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "acr_d_node_msg_clone_err"]],
                                    vec![sym("ret"), vec![None]]
                                ]
                            ],
                            vec![sym("call-void"), "rt_spin_unlock", vec![sym("+"), sym("peer"), 16]],
                            vec![
                                sym("if"),
                                vec![sym(">="), sym("old_fd"), 0],
                                vec![sym("call-void"), "rt_acr_rmon_flush_node_gen", sym("ni"), sym("old_gen")]
                            ]
                        ]
                    ],
                    vec![sym("ret"), vec![sym("true")]]
                ]
            ]
        ]
    ]
}

/// Emit node-connect.
// local
fn xa_acr_reactor_node_connect_routines() -> Val {
    vec![vec![sym("routine"), "rt_acr_node_connect", vec![vec![sym("node_id"), sym("val")], vec![sym("host"), sym("val")], vec![sym("port"), sym("val")]], sym("->"), vec![sym("val")], vec![sym("call-void"), "rt_w1s_chk_cap", 8], vec![sym("let"), vec![vec![sym("wn"), sym("i64"), vec![sym("val->i64"), sym("node_id")]], vec![sym("wh"), sym("i64"), vec![sym("val->i64"), sym("host")]], vec![sym("wp"), sym("i64"), vec![sym("val->i64"), sym("port")]]], vec![sym("if"), vec![sym("or"), vec![sym("!="), vec![sym("and"), sym("wn"), 7], 0], vec![sym("!="), vec![sym("and"), sym("wp"), 7], 0]], vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), vec![None]]]], vec![sym("if"), vec![sym("!="), vec![sym("and"), sym("wh"), 7], 2], vec![sym("progn"), vec![sym("call-void"), "rt_err_not_str"], vec![sym("ret"), vec![None]]]], vec![sym("let"), vec![vec![sym("ni"), sym("i64"), vec![sym("sar"), sym("wn"), 3]], vec![sym("pi"), sym("i64"), vec![sym("sar"), sym("wp"), 3]]], vec![sym("if"), vec![sym("or"), vec![sym("=="), sym("ni"), 0], vec![sym("=="), sym("ni"), 4294967295]], vec![sym("progn"), vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "acr_d_node_msg_id0"]], vec![sym("ret"), vec![None]]]], vec![sym("if"), vec![sym("or"), vec![sym("<"), sym("ni"), 0], vec![sym("u>"), sym("ni"), 4294967295], vec![sym("<"), sym("pi"), 1], vec![sym(">"), sym("pi"), 65535]], vec![sym("progn"), vec![sym("call-void"), "rt_prim_oob"], vec![sym("ret"), vec![None]]]], vec![sym("let-mv"), vec![vec![sym("ck_p"), sym("i64")], vec![sym("ck_l"), sym("i64")]], vec![sym("call"), "rt_w2p_cookie_get"], vec![sym("if"), vec![sym("=="), sym("ck_p"), 0], vec![sym("progn"), vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "acr_d_node_msg_cookie"]], vec![sym("ret"), vec![None]]]]], vec![sym("call-void"), "rt_w2p_enter_multicore"], vec![sym("call-void"), "rt_acr_ensure_sched"], vec![sym("call-void"), "rt_acr_reactor_ensure"], vec![sym("let*"), vec![vec![sym("ho"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("host")], 2]], vec![sym("hlen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ho")], 8]], vec![sym("ip"), sym("i64"), vec![sym("call"), "rt_w2p_parse_ipv4", vec![sym("+"), sym("ho"), 16], sym("hlen")]]], vec![sym("if"), vec![sym("<"), sym("ip"), 0], vec![sym("progn"), vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "acr_d_node_msg_host"]], vec![sym("ret"), vec![None]]]], vec![sym("let"), vec![vec![sym("fd"), sym("i64"), vec![sym("sys"), sym("socket"), 2, 526337, 0]]], vec![sym("if"), vec![sym("<"), sym("fd"), 0], vec![sym("progn"), vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "acr_d_node_msg_net_err"]], vec![sym("ret"), vec![None]]]], vec![sym("let"), vec![vec![sym("hrc"), sym("i64"), vec![sym("call"), "rt_acr_node_dial", sym("fd"), sym("ip"), sym("pi")]]], vec![sym("call-void"), "rt_acr_reactor_del_fd", sym("fd"), 0], vec![sym("if"), vec![sym("!="), sym("hrc"), 1], vec![sym("progn"), vec![sym("sys-void"), sym("close"), sym("fd")], vec![sym("let"), vec![vec![sym("emsg"), sym("val"), vec![sym("data"), "acr_d_node_msg_auth"]]], vec![sym("if"), vec![sym("=="), sym("hrc"), 2], vec![sym("set!"), sym("emsg"), vec![sym("data"), "acr_d_node_msg_nc_cap"]]], vec![sym("if"), vec![sym("=="), sym("hrc"), 3], vec![sym("set!"), sym("emsg"), vec![sym("data"), "acr_d_node_msg_nc_to"]]], vec![sym("if"), vec![sym("=="), sym("hrc"), 4], vec![sym("set!"), sym("emsg"), vec![sym("data"), "acr_d_node_msg_nc_sh"]]], vec![sym("if"), vec![sym("=="), sym("hrc"), 5], vec![sym("set!"), sym("emsg"), vec![sym("data"), "acr_d_node_msg_nc_rst"]]], vec![sym("if"), vec![sym("=="), sym("hrc"), 6], vec![sym("set!"), sym("emsg"), vec![sym("data"), "acr_d_node_msg_nc_conn"]]], vec![sym("call-void"), "rt_fatal_str", sym("emsg")]], vec![sym("ret"), vec![None]]]]], vec![sym("let"), vec![vec![sym("peer"), sym("i64"), vec![sym("call"), "rt_acr_node_peer_get", sym("ni")]]], vec![sym("if"), vec![sym("=="), sym("peer"), 0], vec![sym("progn"), vec![sym("sys-void"), sym("close"), sym("fd")], vec![sym("call-void"), "rt_gc_oom"], vec![sym("ret"), vec![None]]]], vec![sym("call-void"), "rt_w2p_reap_dead_threads"], vec![sym("impl"), unquote_splicing(xa_acr_reactor_node_connect_pthread_forms()), vec![sym("portable"), vec![sym("let"), vec![vec![sym("ctx"), sym("i64"), vec![sym("call"), "rt_acr_conn_alloc"]], vec![sym("stk"), sym("i64"), vec![sym("sys"), sym("mmap"), 0, 524288, 3, 34, -1, 0]]], vec![sym("if"), vec![sym("or"), vec![sym("=="), sym("ctx"), 0], vec![sym("<="), sym("stk"), 0], vec![sym("u>"), sym("stk"), -4096]], vec![sym("progn"), vec![sym("if"), vec![sym("!="), sym("ctx"), 0], vec![sym("call-void"), "rt_acr_conn_release", sym("ctx")]], vec![sym("if"), vec![sym("and"), vec![sym(">"), sym("stk"), 0], vec![sym("u<="), sym("stk"), -4096]], vec![sym("sys-void"), sym("munmap"), sym("stk"), 524288]], vec![sym("sys-void"), sym("close"), sym("fd")], vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "acr_d_node_msg_clone_err"]], vec![sym("ret"), vec![None]]]], vec![sym("sys-void"), sym("mprotect"), sym("stk"), 4096, 0], vec![sym("let"), vec![vec![sym("tc"), sym("i64"), vec![sym("call"), "rt_w2p_alloc_thread_tc", 0, 3, 0, vec![sym("+"), sym("stk"), 65536], 0, 0, 0]]], vec![sym("if"), vec![sym("=="), sym("tc"), 0], vec![sym("progn"), vec![sym("call-void"), "rt_acr_conn_release", sym("ctx")], vec![sym("sys-void"), sym("munmap"), sym("stk"), 524288], vec![sym("sys-void"), sym("close"), sym("fd")], vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "acr_d_node_msg_clone_err"]], vec![sym("ret"), vec![None]]]], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("tc")], 584, sym("stk")], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("tc")], 592, 524288], vec![sym("let"), vec![vec![sym("now"), sym("i64"), vec![sym("call"), "rt_acr_now_ns"]]], vec![sym("if"), vec![sym("or"), vec![sym("<"), sym("now"), 0], vec![sym("!="), vec![sym("call"), "rt_acr_node_lock_peer", sym("peer"), vec![sym("+"), sym("now"), 10000000000]], 0]], vec![sym("progn"), vec![sym("call-void"), "rt_acr_conn_release", sym("ctx")], vec![sym("sys-void"), sym("munmap"), sym("tc"), 131072], vec![sym("sys-void"), sym("munmap"), sym("stk"), 524288], vec![sym("sys-void"), sym("close"), sym("fd")], vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "acr_d_node_msg_net_err"]], vec![sym("ret"), vec![None]]]]], vec![sym("let*"), vec![vec![sym("old_fd"), sym("i64"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("peer")], 8]], vec![sym("old_gen"), sym("i64"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("peer")], 32]], vec![sym("new_gen"), sym("i64"), vec![sym("+"), sym("old_gen"), 1]]], vec![sym("if"), vec![sym(">="), sym("old_fd"), 0], vec![sym("progn"), vec![sym("call-void"), "rt_acr_reactor_del_fd", sym("old_fd"), 0], vec![sym("sys-void"), sym("shutdown"), sym("old_fd"), 2]]], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("ctx")], 0, sym("fd")], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("ctx")], 8, sym("peer")], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("ctx")], 24, sym("ni")], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("ctx")], 32, sym("new_gen")], vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("peer")], 32, sym("new_gen")], vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("peer")], 8, sym("fd")], vec![sym("let"), vec![vec![sym("tid"), sym("i64"), vec![sym("call"), "rt_clone_thread", vec![sym("sym-addr"), "rt_acr_peer_watch_loop"], sym("ctx"), vec![sym("+"), sym("stk"), 524272], sym("tc")]]], vec![sym("if"), vec![sym("<"), sym("tid"), 0], vec![sym("progn"), vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("peer")], 8, -1], vec![sym("call-void"), "rt_spin_unlock", vec![sym("+"), sym("peer"), 16]], vec![sym("if"), vec![sym(">="), sym("old_fd"), 0], vec![sym("call-void"), "rt_acr_rmon_flush_node_gen", sym("ni"), sym("old_gen")]], vec![sym("call-void"), "rt_acr_conn_release", sym("ctx")], vec![sym("sys-void"), sym("munmap"), sym("tc"), 131072], vec![sym("sys-void"), sym("munmap"), sym("stk"), 524288], vec![sym("sys-void"), sym("close"), sym("fd")], vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "acr_d_node_msg_clone_err"]], vec![sym("ret"), vec![None]]]], vec![sym("call-void"), "rt_spin_unlock", vec![sym("+"), sym("peer"), 16]], vec![sym("if"), vec![sym(">="), sym("old_fd"), 0], vec![sym("call-void"), "rt_acr_rmon_flush_node_gen", sym("ni"), sym("old_gen")]]]], vec![sym("ret"), vec![sym("true")]]]]]]]]]]]]]
}

/// Return Alien-S v2 routines for ACR distributed node-listen, node-connect and remote send primitives.
pub fn xa_acr_reactor_node_routines() -> Val {
    xa_acr_reactor_concat(
        vec![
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
}

