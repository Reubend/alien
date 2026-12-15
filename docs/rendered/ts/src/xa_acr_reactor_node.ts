// [Alien pure view (ts) | 16 fns, 0 structs | 0 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const sym = (s: string): symbol => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name

/** Return additional static .data forms for distributed node diagnostics and ALNODE02 handshake labels. */
export function xaAcrReactorNodeDataForms(): unknown {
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
    [sym("data"), "acr_d_node_magic", "raw", [65n, 76n, 78n, 79n, 68n, 69n, 48n, 50n]],
    [sym("data"), "acr_d_node_lbl_c", "raw", [65n, 76n, 78n, 79n, 68n, 69n, 45n, 67n]],
    [sym("data"), "acr_d_node_lbl_s", "raw", [65n, 76n, 78n, 79n, 68n, 69n, 45n, 83n]]
  ];
}

/** Emit node backoff, peer locking, deadline transfers and the client handshake. */
// local
function xaAcrReactorNodeHsRoutines(): unknown {
  return [
    [
      sym("routine"),
      "rt_acr_node_backoff",
      [[sym("wake_ns"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
          [
            sym("act"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 122888n]], 0n]
          ]
        ],
        [
          sym("if"),
          [sym("=="), sym("act"), 0n],
          [
            sym("let"),
            [[sym("ts"), sym("ptr"), [sym("alloca"), 16n]]],
            [sym("store"), sym("i64"), sym("ts"), 0n, 0n],
            [sym("store"), sym("i64"), sym("ts"), 8n, 50000n],
            [sym("sys-void"), sym("nanosleep"), [sym("ptr->i64"), sym("ts")], 0n],
            [sym("ret")]
          ]
        ],
        [
          sym("let*"),
          [
            [
              sym("w"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 122896n]], 0n]
            ],
            [sym("sched_rsp"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 40n]],
            [sym("sched_tc"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 48n]]
          ],
          [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 122928n]], 0n, 2n],
          [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 122936n]], 0n, sym("wake_ns")],
          [
            sym("call-void"),
            "rt_acr_ctx_switch",
            [sym("+"), sym("act"), 24n],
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
        [[sym("lk"), sym("i64"), [sym("+"), sym("peer"), 16n]]],
        [
          sym("while"),
          [sym("=="), 1n, 1n],
          [
            sym("if"),
            [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("lk")], 0n], 0n],
            [
              sym("let-mv"),
              [[sym("old"), sym("i64")], [sym("ok"), sym("b1")]],
              [sym("cas"), sym("i64"), [sym("i64->ptr"), sym("lk")], 0n, 0n, 1n],
              [sym("if"), sym("ok"), [sym("ret"), 0n]]
            ]
          ],
          [
            sym("let"),
            [[sym("now"), sym("i64"), [sym("call"), "rt_acr_now_ns"]]],
            [
              sym("if"),
              [sym("or"), [sym("<"), sym("now"), 0n], [sym(">="), sym("now"), sym("dl_ns")]],
              [sym("ret"), -1n]
            ],
            [sym("call-void"), "rt_acr_node_backoff", [sym("+"), sym("now"), 50000n]]
          ]
        ],
        [sym("ret"), -1n]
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
          [sym("or"), [sym("<"), sym("now"), 0n], [sym(">="), sym("now"), sym("dl_ns")]],
          [sym("ret"), 0n]
        ],
        [
          sym("let"),
          [
            [
              sym("wms"),
              sym("i64"),
              [sym("sdiv"), [sym("+"), [sym("-"), sym("dl_ns"), sym("now")], 999999n], 1000000n]
            ]
          ],
          [
            sym("tailcall"),
            "rt_acr_reactor_wait_fd",
            sym("fd"),
            sym("events"),
            [sym("if"), [sym("<"), sym("wms"), 1n], 1n, sym("wms")]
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
        [[sym("off"), sym("i64"), 0n], [sym("rc"), sym("i64"), 0n]],
        [
          sym("while"),
          [sym("<"), sym("off"), sym("n")],
          [
            sym("if"),
            [sym("!="), sym("is_write"), 0n],
            [
              sym("set!"),
              sym("rc"),
              [
                sym("sys"),
                sym("sendto"),
                sym("fd"),
                [sym("+"), sym("buf"), sym("off")],
                [sym("-"), sym("n"), sym("off")],
                16448n,
                0n,
                0n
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
                64n,
                0n,
                0n
              ]
            ]
          ],
          [
            sym("if"),
            [sym(">"), sym("rc"), 0n],
            [sym("set!"), sym("off"), [sym("+"), sym("off"), sym("rc")]],
            [
              sym("if"),
              [sym("!="), sym("rc"), -4n],
              [
                sym("progn"),
                [sym("if"), [sym("=="), sym("rc"), 0n], [sym("ret"), sym("off"), 0n]],
                [sym("if"), [sym("!="), sym("rc"), -11n], [sym("ret"), sym("off"), sym("rc")]],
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
                        [sym("if"), [sym("!="), sym("is_write"), 0n], 4n, 1n],
                        sym("dl_ns")
                      ]
                    ]
                  ],
                  [sym("if"), [sym("=="), sym("wr"), 0n], [sym("ret"), sym("off"), -11n]],
                  [sym("if"), [sym("<"), sym("wr"), 0n], [sym("ret"), sym("off"), sym("wr")]]
                ]
              ]
            ]
          ]
        ],
        [sym("ret"), sym("off"), 1n]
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
        [sym("if"), [sym("=="), sym("ck_p"), 0n], [sym("ret"), 0n]]
      ],
      [
        sym("let*"),
        [
          [sym("sbuf"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 40n]]],
          [sym("ns_p"), sym("i64"), [sym("+"), sym("sbuf"), 8n]],
          [sym("cbuf"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 64n]]],
          [sym("cmac_p"), sym("i64"), [sym("+"), sym("cbuf"), 32n]],
          [sym("smac_rx"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 32n]]],
          [sym("smac_exp"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 32n]]],
          [sym("now1"), sym("i64"), [sym("call"), "rt_acr_now_ns"]]
        ],
        [sym("if"), [sym("<"), sym("now1"), 0n], [sym("ret"), 5n]],
        [
          sym("let-mv"),
          [[sym("g1"), sym("i64")], [sym("s1"), sym("i64")]],
          [
            sym("call"),
            "rt_acr_node_xfer",
            sym("fd"),
            sym("sbuf"),
            40n,
            0n,
            [sym("+"), sym("now1"), 5000000000n]
          ],
          [
            sym("if"),
            [sym("!="), sym("s1"), 1n],
            [
              sym("progn"),
              [sym("if"), [sym(">"), sym("g1"), 0n], [sym("ret"), 4n]],
              [sym("if"), [sym("=="), sym("s1"), 0n], [sym("ret"), 2n]],
              [sym("if"), [sym("=="), sym("s1"), -11n], [sym("ret"), 3n]],
              [sym("ret"), 5n]
            ]
          ]
        ],
        [
          sym("if"),
          [
            sym("!="),
            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sbuf")], 0n],
            [
              sym("load"),
              sym("i64"),
              [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "acr_d_node_magic"]]],
              0n
            ]
          ],
          [sym("ret"), 0n]
        ],
        [
          sym("if"),
          [sym("!="), [sym("sys"), sym("getrandom"), sym("cbuf"), 32n, 0n], 32n],
          [sym("ret"), 0n]
        ],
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
            0n
          ],
          [sym("ret"), 0n]
        ],
        [
          sym("let"),
          [[sym("now2"), sym("i64"), [sym("call"), "rt_acr_now_ns"]]],
          [sym("if"), [sym("<"), sym("now2"), 0n], [sym("ret"), 5n]],
          [
            sym("let-mv"),
            [[sym("g2"), sym("i64")], [sym("s2"), sym("i64")]],
            [
              sym("call"),
              "rt_acr_node_xfer",
              sym("fd"),
              sym("cbuf"),
              64n,
              1n,
              [sym("+"), sym("now2"), 5000000000n]
            ],
            [sym("if"), [sym("!="), sym("s2"), 1n], [sym("ret"), 5n]]
          ]
        ],
        [
          sym("let"),
          [[sym("now3"), sym("i64"), [sym("call"), "rt_acr_now_ns"]]],
          [sym("if"), [sym("<"), sym("now3"), 0n], [sym("ret"), 5n]],
          [
            sym("let-mv"),
            [[sym("g3"), sym("i64")], [sym("s3"), sym("i64")]],
            [
              sym("call"),
              "rt_acr_node_xfer",
              sym("fd"),
              sym("smac_rx"),
              32n,
              0n,
              [sym("+"), sym("now3"), 5000000000n]
            ],
            [
              sym("if"),
              [sym("!="), sym("s3"), 1n],
              [sym("ret"), [sym("if"), [sym(">"), sym("g3"), 0n], 2n, 0n]]
            ]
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
            0n
          ],
          [sym("ret"), 0n]
        ],
        [
          sym("if"),
          [sym("=="), [sym("call"), "rt_w2p_ct_eq", sym("smac_exp"), sym("smac_rx"), 32n], 0n],
          [sym("ret"), 0n]
        ],
        [sym("ret"), 1n]
      ]
    ]
  ];
}

/** Emit node dialing, peer lookup and fd drop. */
// local
function xaAcrReactorNodeDialRoutines(): unknown {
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
        [[sym("one"), sym("ptr"), [sym("alloca"), 8n]], [sym("sa"), sym("ptr"), [sym("alloca"), 16n]]],
        [sym("store"), sym("i32"), sym("one"), 0n, [sym("trunc"), sym("i32"), 1n]],
        [sym("sys-void"), sym("setsockopt"), sym("fd"), 6n, 1n, [sym("ptr->i64"), sym("one")], 4n],
        [sym("memset"), sym("sa"), [sym("trunc"), sym("i8"), 0n], 16n],
        [sym("store"), sym("i16"), sym("sa"), 0n, [sym("trunc"), sym("i16"), 2n]],
        [sym("store"), sym("i8"), sym("sa"), 2n, [sym("trunc"), sym("i8"), [sym("shr"), sym("pi"), 8n]]],
        [sym("store"), sym("i8"), sym("sa"), 3n, [sym("trunc"), sym("i8"), sym("pi")]],
        [sym("store"), sym("i32"), sym("sa"), 4n, [sym("trunc"), sym("i32"), sym("ip")]],
        [
          sym("let"),
          [[sym("rc"), sym("i64"), [sym("sys"), sym("connect"), sym("fd"), [sym("ptr->i64"), sym("sa")], 16n]]],
          [
            sym("if"),
            [sym("!="), sym("rc"), 0n],
            [
              sym("progn"),
              [
                sym("if"),
                [
                  sym("and"),
                  [sym("!="), sym("rc"), -115n],
                  [sym("!="), sym("rc"), -114n],
                  [sym("!="), sym("rc"), -4n]
                ],
                [sym("ret"), 6n]
              ],
              [
                sym("let"),
                [[sym("now"), sym("i64"), [sym("call"), "rt_acr_now_ns"]]],
                [sym("if"), [sym("<"), sym("now"), 0n], [sym("ret"), 6n]],
                [
                  sym("if"),
                  [
                    sym("=="),
                    [sym("call"), "rt_acr_connect_wait", sym("fd"), 10000n, [sym("+"), sym("now"), 10000000000n]],
                    0n
                  ],
                  [sym("ret"), 6n]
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
          [sym("bkt"), sym("i64"), [sym("and"), sym("ni"), 255n]],
          [sym("bkts_i"), sym("i64"), [sym("sym-addr"), "rt_peer_buckets"]],
          [sym("peer"), sym("i64"), 0n]
        ],
        [sym("call-void"), "rt_spin_lock", sym("plk")],
        [sym("call-void"), "rt_w2p_tc_lock_set", 64n],
        [
          sym("let"),
          [
            [
              sym("cur"),
              sym("i64"),
              [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("bkts_i")], sym("bkt"), 8n, 0n]
            ]
          ],
          [
            sym("while"),
            [sym("!="), sym("cur"), 0n],
            [
              sym("if"),
              [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0n], sym("ni")],
              [sym("break")]
            ],
            [sym("set!"), sym("cur"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 24n]]
          ],
          [
            sym("if"),
            [sym("!="), sym("cur"), 0n],
            [sym("set!"), sym("peer"), sym("cur")],
            [
              sym("let"),
              [[sym("new_p"), sym("i64"), [sym("call"), "rt_perm_alloc_try", 48n]]],
              [
                sym("if"),
                [sym("!="), sym("new_p"), 0n],
                [
                  sym("let"),
                  [[sym("np"), sym("ptr"), [sym("i64->ptr"), sym("new_p")]]],
                  [sym("store"), sym("i64"), sym("np"), 0n, sym("ni")],
                  [sym("store-rel"), sym("i64"), sym("np"), 8n, -1n],
                  [sym("store"), sym("i64"), sym("np"), 16n, 0n],
                  [
                    sym("store"),
                    sym("i64"),
                    sym("np"),
                    24n,
                    [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("bkts_i")], sym("bkt"), 8n, 0n]
                  ],
                  [sym("store-rel"), sym("i64"), sym("np"), 32n, 0n],
                  [sym("store"), sym("i64"), sym("np"), 40n, 0n],
                  [sym("storex"), sym("i64"), [sym("i64->ptr"), sym("bkts_i")], sym("bkt"), 8n, 0n, sym("new_p")],
                  [sym("set!"), sym("peer"), sym("new_p")]
                ]
              ]
            ]
          ]
        ],
        [sym("call-void"), "rt_w2p_tc_lock_clr", 64n],
        [sym("call-void"), "rt_spin_unlock", sym("plk")],
        [sym("ret"), sym("peer")]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_node_drop_fd_locked",
      [[sym("peer"), sym("i64")], [sym("fd"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [sym("call-void"), "rt_acr_reactor_del_fd", sym("fd"), 0n],
      [sym("sys-void"), sym("shutdown"), sym("fd"), 2n],
      [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("peer")], 8n, -1n]
    ]
  ];
}

/** Emit frame writes and remote sends. */
// local
function xaAcrReactorNodeSendRoutines(): unknown {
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
          [sym("mh"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 56n]]],
          [sym("iov"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 32n]]],
          [sym("lk"), sym("i64"), [sym("+"), sym("peer"), 16n]],
          [sym("total"), sym("i64"), [sym("+"), sym("plen"), 12n]],
          [sym("dl"), sym("i64"), 0n],
          [sym("off"), sym("i64"), 0n],
          [sym("got"), sym("i64"), 0n],
          [sym("fd"), sym("i64"), -1n]
        ],
        [sym("memset"), [sym("i64->ptr"), sym("mh")], [sym("trunc"), sym("i8"), 0n], 56n],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("mh")], 16n, sym("iov")],
        [
          sym("while"),
          [sym("=="), sym("got"), 0n],
          [
            sym("if"),
            [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("lk")], 0n], 0n],
            [
              sym("let-mv"),
              [[sym("old"), sym("i64")], [sym("ok"), sym("b1")]],
              [sym("cas"), sym("i64"), [sym("i64->ptr"), sym("lk")], 0n, 0n, 1n],
              [sym("if"), sym("ok"), [sym("set!"), sym("got"), 1n]]
            ]
          ],
          [
            sym("if"),
            [sym("=="), sym("got"), 0n],
            [
              sym("let"),
              [[sym("now"), sym("i64"), [sym("call"), "rt_acr_now_ns"]]],
              [sym("if"), [sym("<"), sym("now"), 0n], [sym("ret"), 1n]],
              [
                sym("if"),
                [sym("=="), sym("dl"), 0n],
                [sym("set!"), sym("dl"), [sym("+"), sym("now"), 999999999n]]
              ],
              [sym("if"), [sym(">="), sym("now"), sym("dl")], [sym("ret"), 1n]],
              [sym("call-void"), "rt_acr_node_backoff", [sym("+"), sym("now"), 50000n]]
            ]
          ]
        ],
        [sym("set!"), sym("fd"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("peer")], 8n]],
        [
          sym("if"),
          [sym("<"), sym("fd"), 0n],
          [sym("progn"), [sym("call-void"), "rt_spin_unlock", sym("lk")], [sym("ret"), 1n]]
        ],
        [
          sym("while"),
          [sym("=="), 1n, 1n],
          [
            sym("if"),
            [sym("<"), sym("off"), 12n],
            [
              sym("progn"),
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("iov")], 0n, [sym("+"), sym("hdr"), sym("off")]],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("iov")], 8n, [sym("-"), 12n, sym("off")]],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("iov")], 16n, [sym("+"), sym("enc"), 24n]],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("iov")], 24n, sym("plen")],
              [
                sym("store"),
                sym("i64"),
                [sym("i64->ptr"), sym("mh")],
                24n,
                [sym("if"), [sym(">"), sym("plen"), 0n], 2n, 1n]
              ]
            ],
            [
              sym("progn"),
              [
                sym("store"),
                sym("i64"),
                [sym("i64->ptr"), sym("iov")],
                0n,
                [sym("+"), [sym("+"), sym("enc"), 12n], sym("off")]
              ],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("iov")], 8n, [sym("-"), sym("total"), sym("off")]],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("mh")], 24n, 1n]
            ]
          ],
          [
            sym("let"),
            [[sym("rc"), sym("i64"), [sym("call"), "rt_acr_sys_sendmsg", sym("fd"), sym("mh"), 16448n]]],
            [
              sym("if"),
              [sym(">"), sym("rc"), 0n],
              [
                sym("progn"),
                [sym("set!"), sym("off"), [sym("+"), sym("off"), sym("rc")]],
                [
                  sym("if"),
                  [sym(">="), sym("off"), sym("total")],
                  [sym("progn"), [sym("call-void"), "rt_spin_unlock", sym("lk")], [sym("ret"), 0n]]
                ]
              ],
              [
                sym("if"),
                [sym("!="), sym("rc"), -4n],
                [
                  sym("progn"),
                  [
                    sym("if"),
                    [sym("=="), sym("rc"), -11n],
                    [
                      sym("progn"),
                      [
                        sym("if"),
                        [sym("=="), sym("dl"), 0n],
                        [
                          sym("let"),
                          [[sym("now0"), sym("i64"), [sym("call"), "rt_acr_now_ns"]]],
                          [
                            sym("set!"),
                            sym("dl"),
                            [sym("if"), [sym("<"), sym("now0"), 0n], 1n, [sym("+"), sym("now0"), 999999999n]]
                          ]
                        ]
                      ],
                      [
                        sym("if"),
                        [sym(">"), [sym("call"), "rt_acr_node_wait_dl", sym("fd"), 4n, sym("dl")], 0n],
                        [sym("continue")]
                      ]
                    ]
                  ],
                  [
                    sym("let"),
                    [
                      [sym("pnid"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("peer")], 0n]],
                      [sym("cgen"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("peer")], 32n]]
                    ],
                    [sym("call-void"), "rt_acr_node_drop_fd_locked", sym("peer"), sym("fd")],
                    [sym("call-void"), "rt_spin_unlock", sym("lk")],
                    [sym("call-void"), "rt_acr_rmon_flush_node_gen", sym("pnid"), sym("cgen")],
                    [sym("ret"), 1n]
                  ]
                ]
              ]
            ]
          ]
        ],
        [sym("ret"), 1n]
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
          [sym("=="), sym("peer"), 0n],
          [
            sym("progn"),
            [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_node_msg_no_peer"]],
            [sym("ret"), [null]]
          ]
        ],
        [sym("call-void"), "rt_acr_reactor_ensure"],
        [
          sym("let*"),
          [
            [sym("enc"), sym("i64"), [sym("call"), "rt_wire_encode", sym("msg"), 1n]],
            [
              sym("plen"),
              sym("i64"),
              [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("enc")], 16n], 4294967295n]
            ],
            [sym("hdr"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 16n]]]
          ],
          [
            sym("store"),
            sym("i32"),
            [sym("i64->ptr"), sym("hdr")],
            0n,
            [sym("trunc"), sym("i32"), sym("plen")]
          ],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("hdr")], 4n, sym("raw_pid")],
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
              [sym("!="), sym("st"), 0n],
              [
                sym("progn"),
                [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_node_msg_send_err"]],
                [sym("ret"), [null]]
              ]
            ],
            [sym("ret"), sym("msg")]
          ]
        ]
      ]
    ]
  ];
}

/** Emit monitor requests, deadline reads, control writes and control job allocation. */
// local
function xaAcrReactorNodeCtrlIoRoutines(): unknown {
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
        [sym("if"), [sym("<"), sym("now0"), 0n], [sym("ret"), 0n]],
        [
          sym("let"),
          [
            [sym("dl"), sym("i64"), [sym("+"), sym("now0"), 999999999n]],
            [sym("lk"), sym("i64"), [sym("+"), sym("peer"), 16n]]
          ],
          [
            sym("if"),
            [sym("!="), [sym("call"), "rt_acr_node_lock_peer", sym("peer"), sym("dl")], 0n],
            [sym("ret"), 0n]
          ],
          [
            sym("let"),
            [
              [sym("fd"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("peer")], 8n]],
              [sym("cgen"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("peer")], 32n]]
            ],
            [
              sym("if"),
              [sym("or"), [sym("<"), sym("fd"), 0n], [sym("<="), sym("cgen"), 0n]],
              [sym("progn"), [sym("call-void"), "rt_spin_unlock", sym("lk")], [sym("ret"), 0n]]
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
                0n
              ],
              [sym("progn"), [sym("call-void"), "rt_spin_unlock", sym("lk")], [sym("ret"), -1n]]
            ],
            [
              sym("let"),
              [
                [sym("cbuf"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 48n]]],
                [sym("mh"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 56n]]],
                [sym("iov"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 16n]]],
                [sym("off"), sym("i64"), 0n]
              ],
              [
                sym("store"),
                sym("i32"),
                [sym("i64->ptr"), sym("cbuf")],
                0n,
                [sym("trunc"), sym("i32"), 2147483649n]
              ],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cbuf")], 4n, sym("raw_pid")],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cbuf")], 12n, sym("my_node")],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cbuf")], 20n, sym("my_lid")],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cbuf")], 28n, sym("ref")],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cbuf")], 36n, 0n],
              [sym("memset"), [sym("i64->ptr"), sym("mh")], [sym("trunc"), sym("i8"), 0n], 56n],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("mh")], 16n, sym("iov")],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("mh")], 24n, 1n],
              [
                sym("while"),
                [sym("<"), sym("off"), 44n],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("iov")], 0n, [sym("+"), sym("cbuf"), sym("off")]],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("iov")], 8n, [sym("-"), 44n, sym("off")]],
                [
                  sym("let"),
                  [[sym("rc"), sym("i64"), [sym("call"), "rt_acr_sys_sendmsg", sym("fd"), sym("mh"), 16448n]]],
                  [
                    sym("if"),
                    [sym(">"), sym("rc"), 0n],
                    [sym("set!"), sym("off"), [sym("+"), sym("off"), sym("rc")]],
                    [
                      sym("if"),
                      [sym("!="), sym("rc"), -4n],
                      [
                        sym("progn"),
                        [
                          sym("if"),
                          [sym("=="), sym("rc"), -11n],
                          [
                            sym("if"),
                            [sym(">"), [sym("call"), "rt_acr_node_wait_dl", sym("fd"), 4n, sym("dl")], 0n],
                            [sym("continue")]
                          ]
                        ],
                        [sym("call-void"), "rt_acr_node_drop_fd_locked", sym("peer"), sym("fd")],
                        [sym("call-void"), "rt_spin_unlock", sym("lk")],
                        [sym("call-void"), "rt_acr_rmon_flush_node_gen", sym("dst_node"), sym("cgen")],
                        [sym("ret"), 2n]
                      ]
                    ]
                  ]
                ]
              ],
              [sym("call-void"), "rt_spin_unlock", sym("lk")],
              [sym("ret"), 1n]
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
        [sym("if"), [sym("<"), sym("now0"), 0n], [sym("ret"), 0n]],
        [
          sym("let"),
          [
            [sym("dl"), sym("i64"), [sym("+"), sym("now0"), sym("timeout_ns")]],
            [sym("off"), sym("i64"), 0n],
            [sym("pfd_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8n]]],
            [sym("ts_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 16n]]]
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
                    64n,
                    0n,
                    0n
                  ]
                ]
              ],
              [
                sym("if"),
                [sym(">"), sym("rc"), 0n],
                [sym("set!"), sym("off"), [sym("+"), sym("off"), sym("rc")]],
                [
                  sym("if"),
                  [sym("!="), sym("rc"), -4n],
                  [
                    sym("progn"),
                    [sym("if"), [sym("or"), [sym("=="), sym("rc"), 0n], [sym("!="), sym("rc"), -11n]], [sym("ret"), 0n]],
                    [
                      sym("let"),
                      [[sym("now"), sym("i64"), [sym("call"), "rt_acr_now_ns"]]],
                      [
                        sym("if"),
                        [sym("or"), [sym("<"), sym("now"), 0n], [sym(">="), sym("now"), sym("dl")]],
                        [sym("ret"), 0n]
                      ],
                      [
                        sym("let"),
                        [[sym("rem"), sym("i64"), [sym("-"), sym("dl"), sym("now")]]],
                        [
                          sym("store"),
                          sym("i64"),
                          [sym("i64->ptr"), sym("ts_i")],
                          0n,
                          [sym("udiv"), sym("rem"), 1000000000n]
                        ],
                        [
                          sym("store"),
                          sym("i64"),
                          [sym("i64->ptr"), sym("ts_i")],
                          8n,
                          [sym("urem"), sym("rem"), 1000000000n]
                        ],
                        [
                          sym("store"),
                          sym("i32"),
                          [sym("i64->ptr"), sym("pfd_i")],
                          0n,
                          [sym("trunc"), sym("i32"), sym("fd")]
                        ],
                        [sym("store"), sym("i16"), [sym("i64->ptr"), sym("pfd_i")], 4n, [sym("trunc"), sym("i16"), 1n]],
                        [sym("store"), sym("i16"), [sym("i64->ptr"), sym("pfd_i")], 6n, [sym("trunc"), sym("i16"), 0n]],
                        [
                          sym("let"),
                          [[sym("prc"), sym("i64"), [sym("sys"), sym("ppoll"), sym("pfd_i"), 1n, sym("ts_i"), 0n, 8n]]],
                          [sym("if"), [sym("=="), sym("prc"), -4n], [sym("continue")]],
                          [sym("if"), [sym("<="), sym("prc"), 0n], [sym("ret"), 0n]]
                        ]
                      ]
                    ]
                  ]
                ]
              ]
            ]
          ],
          [sym("ret"), 1n]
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
          [sym("off"), sym("i64"), 0n],
          [sym("pfd_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8n]]],
          [sym("ts_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 16n]]]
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
                  16448n,
                  0n,
                  0n
                ]
              ]
            ],
            [
              sym("if"),
              [sym(">"), sym("rc"), 0n],
              [sym("set!"), sym("off"), [sym("+"), sym("off"), sym("rc")]],
              [
                sym("if"),
                [sym("!="), sym("rc"), -4n],
                [
                  sym("progn"),
                  [sym("if"), [sym("!="), sym("rc"), -11n], [sym("ret"), -1n]],
                  [
                    sym("let"),
                    [[sym("now"), sym("i64"), [sym("call"), "rt_acr_now_ns"]]],
                    [
                      sym("if"),
                      [sym("or"), [sym("<"), sym("now"), 0n], [sym(">="), sym("now"), sym("dl_ns")]],
                      [sym("ret"), [sym("if"), [sym(">"), sym("off"), 0n], -1n, 0n]]
                    ],
                    [
                      sym("let"),
                      [[sym("rem"), sym("i64"), [sym("-"), sym("dl_ns"), sym("now")]]],
                      [
                        sym("store"),
                        sym("i64"),
                        [sym("i64->ptr"), sym("ts_i")],
                        0n,
                        [sym("udiv"), sym("rem"), 1000000000n]
                      ],
                      [
                        sym("store"),
                        sym("i64"),
                        [sym("i64->ptr"), sym("ts_i")],
                        8n,
                        [sym("urem"), sym("rem"), 1000000000n]
                      ],
                      [
                        sym("store"),
                        sym("i32"),
                        [sym("i64->ptr"), sym("pfd_i")],
                        0n,
                        [sym("trunc"), sym("i32"), sym("fd")]
                      ],
                      [sym("store"), sym("i16"), [sym("i64->ptr"), sym("pfd_i")], 4n, [sym("trunc"), sym("i16"), 4n]],
                      [sym("store"), sym("i16"), [sym("i64->ptr"), sym("pfd_i")], 6n, [sym("trunc"), sym("i16"), 0n]],
                      [
                        sym("let"),
                        [[sym("prc"), sym("i64"), [sym("sys"), sym("ppoll"), sym("pfd_i"), 1n, sym("ts_i"), 0n, 8n]]],
                        [sym("if"), [sym("=="), sym("prc"), -4n], [sym("continue")]],
                        [
                          sym("if"),
                          [sym("=="), sym("prc"), 0n],
                          [sym("ret"), [sym("if"), [sym(">"), sym("off"), 0n], -1n, 0n]]
                        ],
                        [sym("if"), [sym("<"), sym("prc"), 0n], [sym("ret"), -1n]],
                        [
                          sym("let"),
                          [
                            [
                              sym("rev"),
                              sym("i64"),
                              [
                                sym("and"),
                                [sym("zext"), sym("i64"), [sym("load"), sym("i16"), [sym("i64->ptr"), sym("pfd_i")], 6n]],
                                65535n
                              ]
                            ]
                          ],
                          [sym("if"), [sym("!="), [sym("and"), sym("rev"), 56n], 0n], [sym("ret"), -1n]]
                        ]
                      ]
                    ]
                  ]
                ]
              ]
            ]
          ]
        ],
        [sym("ret"), 1n]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_ctrl_alloc",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("lk"), sym("i64"), [sym("sym-addr"), "acr_ctrl_fl_lock"]],
          [sym("fl"), sym("i64"), [sym("sym-addr"), "acr_ctrl_fl_head"]],
          [sym("n"), sym("i64"), 0n]
        ],
        [sym("call-void"), "rt_spin_lock", sym("lk")],
        [sym("set!"), sym("n"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("fl")], 0n]],
        [
          sym("if"),
          [sym("!="), sym("n"), 0n],
          [
            sym("store"),
            sym("i64"),
            [sym("i64->ptr"), sym("fl")],
            0n,
            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("n")], 0n]
          ]
        ],
        [sym("call-void"), "rt_spin_unlock", sym("lk")],
        [
          sym("if"),
          [sym("=="), sym("n"), 0n],
          [sym("set!"), sym("n"), [sym("call"), "rt_perm_alloc_try", 64n]]
        ],
        [sym("ret"), sym("n")]
      ]
    ]
  ];
}

/** Emit control job release and the control worker thread. */
// local
function xaAcrReactorNodeCtrlWorkerRoutines(): unknown {
  return [[
    sym("routine"),
    "rt_acr_ctrl_free",
    [[sym("job"), sym("i64")]],
    sym("->"),
    null,
    [sym("attrs"), sym("noguard")],
    [sym("if"), [sym("=="), sym("job"), 0n], [sym("ret")]],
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
        0n,
        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("fl")], 0n]
      ],
      [sym("store"), sym("i64"), [sym("i64->ptr"), sym("fl")], 0n, sym("job")],
      [sym("call-void"), "rt_spin_unlock", sym("lk")]
    ]
  ], [
    sym("routine"),
    "rt_acr_ctrl_worker_entry",
    [[sym("unused"), sym("i64")]],
    sym("->"),
    null,
    [sym("attrs"), sym("noguard")],
    [
      sym("let"),
      [
        [sym("qlk"), sym("i64"), [sym("sym-addr"), "acr_ctrl_q_lock"]],
        [sym("qhd"), sym("i64"), [sym("sym-addr"), "acr_ctrl_q_head"]],
        [sym("qtl"), sym("i64"), [sym("sym-addr"), "acr_ctrl_q_tail"]],
        [sym("qft"), sym("i64"), [sym("sym-addr"), "acr_ctrl_q_futex"]],
        [sym("qln"), sym("i64"), [sym("sym-addr"), "acr_ctrl_q_len"]],
        [sym("fbuf"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 48n]]]
      ],
      [
        sym("while"),
        [sym("=="), 1n, 1n],
        [
          sym("let"),
          [[sym("job"), sym("i64"), 0n], [sym("seq"), sym("i64"), 0n]],
          [sym("call-void"), "rt_spin_lock", sym("qlk")],
          [sym("set!"), sym("job"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("qhd")], 0n]],
          [
            sym("if"),
            [sym("!="), sym("job"), 0n],
            [
              sym("let"),
              [[sym("nxt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 0n]]],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 0n, 0n],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("qhd")], 0n, sym("nxt")],
              [
                sym("if"),
                [sym("=="), sym("nxt"), 0n],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("qtl")], 0n, 0n]
              ],
              [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("qln")], 0n, -1n]
            ],
            [sym("set!"), sym("seq"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("qft")], 0n]]
          ],
          [sym("call-void"), "rt_spin_unlock", sym("qlk")],
          [
            sym("if"),
            [sym("=="), sym("job"), 0n],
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
                      [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_lib_stopping"]], 0n],
                      0n
                    ],
                    [sym("break")]
                  ]
                ]
              ],
              [sym("sys-void"), sym("futex"), sym("qft"), 128n, sym("seq"), 0n, 0n, 0n],
              [sym("continue")]
            ]
          ],
          [
            sym("let*"),
            [
              [sym("jp"), sym("ptr"), [sym("i64->ptr"), sym("job")]],
              [sym("kind"), sym("i64"), [sym("load"), sym("i64"), sym("jp"), 8n]],
              [sym("a0"), sym("i64"), [sym("load"), sym("i64"), sym("jp"), 16n]],
              [sym("a1"), sym("i64"), [sym("load"), sym("i64"), sym("jp"), 24n]],
              [sym("a2"), sym("i64"), [sym("load"), sym("i64"), sym("jp"), 32n]],
              [sym("a3"), sym("i64"), [sym("load"), sym("i64"), sym("jp"), 40n]],
              [sym("a4"), sym("i64"), [sym("load"), sym("i64"), sym("jp"), 48n]],
              [sym("a5"), sym("i64"), [sym("load"), sym("i64"), sym("jp"), 56n]]
            ],
            [sym("call-void"), "rt_acr_ctrl_free", sym("job")],
            [
              sym("if"),
              [sym("=="), sym("kind"), 1n],
              [
                sym("let"),
                [[sym("now"), sym("i64"), [sym("call"), "rt_acr_now_ns"]]],
                [
                  sym("if"),
                  [sym("and"), [sym("!="), sym("a0"), 0n], [sym(">="), sym("now"), 0n]],
                  [
                    sym("let"),
                    [[sym("dl"), sym("i64"), [sym("+"), sym("now"), 250000000n]]],
                    [
                      sym("store"),
                      sym("i32"),
                      [sym("i64->ptr"), sym("fbuf")],
                      0n,
                      [sym("trunc"), sym("i32"), 2147483650n]
                    ],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("fbuf")], 4n, sym("a1")],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("fbuf")], 12n, sym("a2")],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("fbuf")], 20n, sym("a3")],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("fbuf")], 28n, sym("a4")],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("fbuf")], 36n, 0n],
                    [sym("call-void"), "rt_spin_lock", sym("a0")],
                    [
                      sym("let"),
                      [[sym("cfd"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("a0")], 8n]]],
                      [
                        sym("if"),
                        [sym(">="), sym("cfd"), 0n],
                        [
                          sym("if"),
                          [sym("<="), [sym("call"), "rt_acr_ctrl_write_exact", sym("cfd"), sym("fbuf"), 44n, sym("dl")], 0n],
                          [sym("sys-void"), sym("shutdown"), sym("cfd"), 2n]
                        ]
                      ]
                    ],
                    [sym("call-void"), "rt_spin_unlock", sym("a0")]
                  ]
                ],
                [sym("if"), [sym("!="), sym("a0"), 0n], [sym("call-void"), "rt_acr_conn_release", sym("a0")]]
              ]
            ],
            [
              sym("if"),
              [sym("=="), sym("kind"), 2n],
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
                    [sym("!="), sym("peer"), 0n],
                    [sym(">="), sym("now"), 0n],
                    [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("peer")], 32n], sym("a5")],
                    [sym(">="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("peer")], 8n], 0n]
                  ],
                  [
                    sym("let"),
                    [[sym("dl"), sym("i64"), [sym("+"), sym("now"), 250000000n]]],
                    [
                      sym("store"),
                      sym("i32"),
                      [sym("i64->ptr"), sym("fbuf")],
                      0n,
                      [sym("trunc"), sym("i32"), 2147483651n]
                    ],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("fbuf")], 4n, sym("a1")],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("fbuf")], 12n, sym("a4")],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("fbuf")], 20n, sym("a2")],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("fbuf")], 28n, sym("a3")],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("fbuf")], 36n, 0n],
                    [
                      sym("if"),
                      [sym("=="), [sym("call"), "rt_acr_node_lock_peer", sym("peer"), sym("dl")], 0n],
                      [
                        sym("let"),
                        [
                          [sym("pfd"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("peer")], 8n]],
                          [sym("pgen"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("peer")], 32n]],
                          [sym("dropped"), sym("i64"), 0n]
                        ],
                        [
                          sym("if"),
                          [sym("and"), [sym(">="), sym("pfd"), 0n], [sym("=="), sym("pgen"), sym("a5")]],
                          [
                            sym("if"),
                            [sym("<"), [sym("call"), "rt_acr_ctrl_write_exact", sym("pfd"), sym("fbuf"), 44n, sym("dl")], 0n],
                            [
                              sym("progn"),
                              [sym("call-void"), "rt_acr_node_drop_fd_locked", sym("peer"), sym("pfd")],
                              [sym("set!"), sym("dropped"), 1n]
                            ]
                          ]
                        ],
                        [sym("call-void"), "rt_spin_unlock", [sym("+"), sym("peer"), 16n]],
                        [
                          sym("if"),
                          [sym("!="), sym("dropped"), 0n],
                          [sym("call-void"), "rt_acr_rmon_flush_node_gen", sym("a0"), sym("a5")]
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
    ]
  ]];
}

/** Emit control worker startup, job submission and async down/demonitor sends. */
// local
function xaAcrReactorNodeCtrlSubmitRoutines(): unknown {
  return [
    [
      sym("routine"),
      "rt_acr_ctrl_ensure",
      null,
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [
          sym("!="),
          [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_ctrl_inited"]], 0n],
          0n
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
            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_ctrl_inited"]], 0n],
            0n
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
                [sym("tc"), sym("i64"), [sym("call"), "rt_w2p_alloc_thread_tc", 0n, 3n, 0n, 0n, 0n, 0n, 0n]],
                [sym("tid_out"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8n]]]
              ],
              [
                sym("if"),
                [sym("=="), sym("tc"), 0n],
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
                    0n,
                    sym("tc"),
                    sym("tid_out")
                  ],
                  0n
                ],
                [
                  sym("progn"),
                  [sym("sys-void"), sym("munmap"), sym("tc"), 131072n],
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
                [sym("tc"), sym("i64"), [sym("call"), "rt_w2p_alloc_thread_tc", 0n, 3n, 0n, 0n, 0n, 0n, 0n]],
                [sym("tid_out"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8n]]]
              ],
              [
                sym("if"),
                [sym("=="), sym("tc"), 0n],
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
                    0n,
                    sym("tc"),
                    sym("tid_out")
                  ],
                  0n
                ],
                [
                  sym("progn"),
                  [sym("sys-void"), sym("munmap"), sym("tc"), 131072n],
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
              [[sym("stk"), sym("i64"), [sym("sys"), sym("mmap"), 0n, 524288n, 3n, 34n, -1n, 0n]]],
              [
                sym("if"),
                [sym("or"), [sym("<="), sym("stk"), 0n], [sym("u>"), sym("stk"), -4096n]],
                [sym("progn"), [sym("call-void"), "rt_spin_unlock", sym("lk")], [sym("ret")]]
              ],
              [sym("sys-void"), sym("mprotect"), sym("stk"), 4096n, 0n],
              [
                sym("let"),
                [
                  [
                    sym("tc"),
                    sym("i64"),
                    [sym("call"), "rt_w2p_alloc_thread_tc", 0n, 3n, 0n, [sym("+"), sym("stk"), 65536n], 0n, 0n, 0n]
                  ]
                ],
                [
                  sym("if"),
                  [sym("=="), sym("tc"), 0n],
                  [
                    sym("progn"),
                    [sym("sys-void"), sym("munmap"), sym("stk"), 524288n],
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
                        0n,
                        [sym("+"), sym("stk"), 524272n],
                        sym("tc")
                      ]
                    ]
                  ],
                  [
                    sym("if"),
                    [sym("<"), sym("tid"), 0n],
                    [
                      sym("progn"),
                      [sym("sys-void"), sym("munmap"), sym("tc"), 131072n],
                      [sym("sys-void"), sym("munmap"), sym("stk"), 524288n],
                      [sym("call-void"), "rt_spin_unlock", sym("lk")],
                      [sym("ret")]
                    ]
                  ]
                ]
              ]
            ]
          ]
        ],
        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_ctrl_inited"]], 0n, 1n],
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
      [sym("if"), [sym("=="), sym("job"), 0n], [sym("ret"), 0n]],
      [sym("call-void"), "rt_acr_ctrl_ensure"],
      [
        sym("if"),
        [
          sym("=="),
          [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_ctrl_inited"]], 0n],
          0n
        ],
        [sym("ret"), 0n]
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
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 0n, 0n],
        [sym("call-void"), "rt_spin_lock", sym("qlk")],
        [
          sym("if"),
          [sym(">="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("qln")], 0n], 16384n],
          [sym("progn"), [sym("call-void"), "rt_spin_unlock", sym("qlk")], [sym("ret"), 0n]]
        ],
        [
          sym("let"),
          [[sym("tl"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("qtl")], 0n]]],
          [
            sym("if"),
            [sym("=="), sym("tl"), 0n],
            [
              sym("progn"),
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("qhd")], 0n, sym("job")],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("qtl")], 0n, sym("job")]
            ],
            [
              sym("progn"),
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tl")], 0n, sym("job")],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("qtl")], 0n, sym("job")]
            ]
          ]
        ],
        [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("qln")], 0n, 1n],
        [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("qft")], 0n, 1n],
        [sym("call-void"), "rt_spin_unlock", sym("qlk")],
        [sym("sys-void"), sym("futex"), sym("qft"), 129n, 1n, 0n, 0n, 0n],
        [sym("ret"), 1n]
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
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("job"), sym("i64"), [sym("call"), "rt_acr_ctrl_alloc"]]],
        [
          sym("if"),
          [sym("=="), sym("job"), 0n],
          [
            sym("progn"),
            [sym("if"), [sym("!="), sym("conn"), 0n], [sym("call-void"), "rt_acr_conn_release", sym("conn")]],
            [sym("ret")]
          ]
        ],
        [
          sym("let"),
          [[sym("jp"), sym("ptr"), [sym("i64->ptr"), sym("job")]]],
          [sym("store"), sym("i64"), sym("jp"), 8n, 1n],
          [sym("store"), sym("i64"), sym("jp"), 16n, sym("conn")],
          [sym("store"), sym("i64"), sym("jp"), 24n, sym("remote_pid")],
          [sym("store"), sym("i64"), sym("jp"), 32n, sym("watcher_lid")],
          [sym("store"), sym("i64"), sym("jp"), 40n, sym("ref")],
          [sym("store"), sym("i64"), sym("jp"), 48n, sym("reason_code")],
          [sym("store"), sym("i64"), sym("jp"), 56n, 0n],
          [
            sym("if"),
            [sym("=="), [sym("call"), "rt_acr_ctrl_submit", sym("job")], 0n],
            [
              sym("progn"),
              [sym("call-void"), "rt_acr_ctrl_free", sym("job")],
              [sym("if"), [sym("!="), sym("conn"), 0n], [sym("call-void"), "rt_acr_conn_release", sym("conn")]]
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
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("job"), sym("i64"), [sym("call"), "rt_acr_ctrl_alloc"]]],
        [sym("if"), [sym("=="), sym("job"), 0n], [sym("ret")]],
        [
          sym("let"),
          [[sym("jp"), sym("ptr"), [sym("i64->ptr"), sym("job")]]],
          [sym("store"), sym("i64"), sym("jp"), 8n, 2n],
          [sym("store"), sym("i64"), sym("jp"), 16n, sym("dst_node")],
          [sym("store"), sym("i64"), sym("jp"), 24n, sym("raw_pid")],
          [sym("store"), sym("i64"), sym("jp"), 32n, sym("watcher_lid")],
          [sym("store"), sym("i64"), sym("jp"), 40n, sym("ref")],
          [sym("store"), sym("i64"), sym("jp"), 48n, sym("watcher_node")],
          [sym("store"), sym("i64"), sym("jp"), 56n, sym("conn_gen")],
          [
            sym("if"),
            [sym("=="), [sym("call"), "rt_acr_ctrl_submit", sym("job")], 0n],
            [sym("call-void"), "rt_acr_ctrl_free", sym("job")]
          ]
        ]
      ]
    ]
  ];
}

/** Emit the peer watch loop and frame header reads. */
// local
function xaAcrReactorNodeWatchRoutines(): unknown {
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
          [sym("off"), sym("i64"), 0n],
          [sym("dl"), sym("i64"), 0n],
          [sym("pfd_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8n]]],
          [sym("ts_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 16n]]]
        ],
        [
          sym("while"),
          [sym("<"), sym("off"), 12n],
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
                  [sym("-"), 12n, sym("off")],
                  64n,
                  0n,
                  0n
                ]
              ]
            ],
            [
              sym("if"),
              [sym(">"), sym("rc"), 0n],
              [
                sym("progn"),
                [
                  sym("if"),
                  [sym("=="), sym("off"), 0n],
                  [
                    sym("let"),
                    [[sym("now0"), sym("i64"), [sym("call"), "rt_acr_now_ns"]]],
                    [sym("if"), [sym("<"), sym("now0"), 0n], [sym("ret"), 0n]],
                    [sym("set!"), sym("dl"), [sym("+"), sym("now0"), 5000000000n]]
                  ]
                ],
                [sym("set!"), sym("off"), [sym("+"), sym("off"), sym("rc")]]
              ],
              [
                sym("if"),
                [sym("!="), sym("rc"), -4n],
                [
                  sym("progn"),
                  [sym("if"), [sym("or"), [sym("=="), sym("rc"), 0n], [sym("!="), sym("rc"), -11n]], [sym("ret"), 0n]],
                  [
                    sym("if"),
                    [sym("=="), sym("off"), 0n],
                    [
                      sym("progn"),
                      [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ts_i")], 0n, 5n],
                      [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ts_i")], 8n, 0n]
                    ],
                    [
                      sym("let"),
                      [[sym("now"), sym("i64"), [sym("call"), "rt_acr_now_ns"]]],
                      [
                        sym("if"),
                        [sym("or"), [sym("<"), sym("now"), 0n], [sym(">="), sym("now"), sym("dl")]],
                        [sym("ret"), 0n]
                      ],
                      [
                        sym("let"),
                        [[sym("rem"), sym("i64"), [sym("-"), sym("dl"), sym("now")]]],
                        [
                          sym("store"),
                          sym("i64"),
                          [sym("i64->ptr"), sym("ts_i")],
                          0n,
                          [sym("udiv"), sym("rem"), 1000000000n]
                        ],
                        [
                          sym("store"),
                          sym("i64"),
                          [sym("i64->ptr"), sym("ts_i")],
                          8n,
                          [sym("urem"), sym("rem"), 1000000000n]
                        ]
                      ]
                    ]
                  ],
                  [
                    sym("store"),
                    sym("i32"),
                    [sym("i64->ptr"), sym("pfd_i")],
                    0n,
                    [sym("trunc"), sym("i32"), sym("fd")]
                  ],
                  [sym("store"), sym("i16"), [sym("i64->ptr"), sym("pfd_i")], 4n, [sym("trunc"), sym("i16"), 1n]],
                  [sym("store"), sym("i16"), [sym("i64->ptr"), sym("pfd_i")], 6n, [sym("trunc"), sym("i16"), 0n]],
                  [
                    sym("let"),
                    [[sym("prc"), sym("i64"), [sym("sys"), sym("ppoll"), sym("pfd_i"), 1n, sym("ts_i"), 0n, 8n]]],
                    [sym("if"), [sym("=="), sym("prc"), -4n], [sym("continue")]],
                    [sym("if"), [sym("<"), sym("prc"), 0n], [sym("ret"), 0n]],
                    [
                      sym("if"),
                      [sym("=="), sym("prc"), 0n],
                      [
                        sym("if"),
                        [sym("!="), sym("off"), 0n],
                        [sym("ret"), 0n],
                        [
                          sym("if"),
                          [
                            sym("or"),
                            [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("peer")], 8n], sym("fd")],
                            [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("peer")], 32n], sym("my_gen")]
                          ],
                          [sym("ret"), 0n]
                        ]
                      ]
                    ]
                  ]
                ]
              ]
            ]
          ]
        ],
        [sym("ret"), 1n]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_peer_watch_loop",
      [[sym("ctx"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [sym("impl"), [sym("acr-lib"), [sym("call-void"), "rt_acr_lib_thr_forget"]]],
      [
        sym("let*"),
        [
          [sym("my_fd"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ctx")], 0n]],
          [sym("peer"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ctx")], 8n]],
          [sym("peer_nid"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ctx")], 24n]],
          [sym("my_gen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ctx")], 32n]],
          [sym("hdr_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 16n]]],
          [sym("body_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 32n]]]
        ],
        [sym("call-void"), "rt_acr_conn_release", sym("ctx")],
        [
          sym("while"),
          [sym("=="), 1n, 1n],
          [
            sym("if"),
            [
              sym("=="),
              [sym("call"), "rt_acr_peer_watch_read_hdr", sym("my_fd"), sym("hdr_i"), sym("peer"), sym("my_gen")],
              0n
            ],
            [sym("break")]
          ],
          [
            sym("let*"),
            [
              [sym("hp"), sym("ptr"), [sym("i64->ptr"), sym("hdr_i")]],
              [sym("tag"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("hp"), 0n]]],
              [sym("rpid"), sym("i64"), [sym("load"), sym("i64"), sym("hp"), 4n]]
            ],
            [
              sym("if"),
              [sym("=="), sym("tag"), 2147483650n],
              [
                sym("progn"),
                [
                  sym("if"),
                  [
                    sym("=="),
                    [sym("call"), "rt_acr_node_read_exact_dl", sym("my_fd"), sym("body_i"), 32n, 5000000000n],
                    0n
                  ],
                  [sym("break")]
                ],
                [
                  sym("let*"),
                  [
                    [sym("bp"), sym("ptr"), [sym("i64->ptr"), sym("body_i")]],
                    [sym("ref"), sym("i64"), [sym("load"), sym("i64"), sym("bp"), 8n]],
                    [sym("reason"), sym("i64"), [sym("load"), sym("i64"), sym("bp"), 16n]]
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
            [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("peer")], 8n], sym("my_fd")],
            [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("peer")], 32n], sym("my_gen")]
          ],
          [
            sym("let"),
            [[sym("locked"), sym("i64"), 0n]],
            [
              sym("while"),
              [sym("=="), sym("locked"), 0n],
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
                      [sym("if"), [sym("<"), sym("now"), 0n], 1n, [sym("+"), sym("now"), 1000000000n]]
                    ],
                    0n
                  ],
                  [sym("set!"), sym("locked"), 1n],
                  [
                    sym("if"),
                    [
                      sym("or"),
                      [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("peer")], 8n], sym("my_fd")],
                      [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("peer")], 32n], sym("my_gen")]
                    ],
                    [sym("break")]
                  ]
                ]
              ]
            ],
            [
              sym("if"),
              [sym("!="), sym("locked"), 0n],
              [
                sym("progn"),
                [
                  sym("if"),
                  [
                    sym("and"),
                    [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("peer")], 8n], sym("my_fd")],
                    [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("peer")], 32n], sym("my_gen")]
                  ],
                  [
                    sym("progn"),
                    [sym("call-void"), "rt_acr_reactor_del_fd", sym("my_fd"), 0n],
                    [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("peer")], 8n, -1n]
                  ]
                ],
                [sym("call-void"), "rt_spin_unlock", [sym("+"), sym("peer"), 16n]]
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
            [sym("sb"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 584n]],
            [sym("ssz"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 592n]],
            [sym("tid"), sym("i64"), [sym("sys"), sym("gettid")]]
          ],
          [
            sym("impl"),
            [
              sym("apple"),
              [
                sym("if"),
                [sym(">"), sym("tid"), 0n],
                [sym("call-void"), "rt_w2p_dead_push", sym("sb"), sym("ssz"), sym("tc"), sym("tid")]
              ]
            ],
            [
              sym("android"),
              [
                sym("if"),
                [sym(">"), sym("tid"), 0n],
                [sym("call-void"), "rt_w2p_dead_push", sym("sb"), sym("ssz"), sym("tc"), sym("tid")]
              ]
            ],
            [
              sym("portable"),
              [
                sym("if"),
                [sym("and"), [sym("!="), sym("sb"), 0n], [sym(">"), sym("tid"), 0n]],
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
        [[sym("off"), sym("i64"), 0n], [sym("rc"), sym("i64"), 0n]],
        [
          sym("while"),
          [sym("<"), sym("off"), 12n],
          [
            sym("set!"),
            sym("rc"),
            [
              sym("sys"),
              sym("read"),
              sym("fd"),
              [sym("+"), sym("buf"), sym("off")],
              [sym("-"), 12n, sym("off")]
            ]
          ],
          [
            sym("if"),
            [sym(">"), sym("rc"), 0n],
            [sym("set!"), sym("off"), [sym("+"), sym("off"), sym("rc")]],
            [
              sym("if"),
              [
                sym("and"),
                [sym("!="), sym("rc"), -4n],
                [sym("or"), [sym("!="), sym("rc"), -11n], [sym("!="), sym("off"), 0n]]
              ],
              [sym("ret"), 0n]
            ]
          ]
        ],
        [sym("ret"), 1n]
      ]
    ]
  ];
}

/** Emit the inbound monitor and demonitor control frame handlers, spliced into the frame loop's header scope. */
// local
function xaAcrReactorNodeConnCtrlForms(): unknown {
  return [
    [
      sym("if"),
      [sym("=="), sym("plen"), 2147483649n],
      [
        sym("progn"),
        [
          sym("if"),
          [
            sym("=="),
            [sym("call"), "rt_acr_node_read_exact_dl", sym("fd"), sym("body_i"), 32n, 5000000000n],
            0n
          ],
          [sym("break")]
        ],
        [
          sym("let*"),
          [
            [sym("bp"), sym("ptr"), [sym("i64->ptr"), sym("body_i")]],
            [sym("wn"), sym("i64"), [sym("load"), sym("i64"), sym("bp"), 0n]],
            [sym("wl"), sym("i64"), [sym("load"), sym("i64"), sym("bp"), 8n]],
            [sym("ref"), sym("i64"), [sym("load"), sym("i64"), sym("bp"), 16n]],
            [sym("dst_node"), sym("i64"), [sym("shr"), sym("dst_pid"), 32n]],
            [sym("dst_local"), sym("i64"), [sym("and"), sym("dst_pid"), 4294967295n]],
            [
              sym("my_node"),
              sym("i64"),
              [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_node_id"]], 0n]
            ],
            [sym("cpn"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("conn")], 24n]]
          ],
          [
            sym("if"),
            [
              sym("or"),
              [sym("<"), sym("wn"), 0n],
              [sym("u>"), sym("wn"), 4294967295n],
              [sym("<="), sym("wl"), 0n],
              [sym("<="), sym("ref"), 0n]
            ],
            [sym("break")]
          ],
          [
            sym("if"),
            [sym("<"), sym("cpn"), 0n],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("conn")], 24n, sym("wn")],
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
                  0n
                ]
              ]
            ],
            [
              sym("if"),
              [sym("=="), sym("st"), 0n],
              [
                sym("progn"),
                [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("conn")], 16n, 1n],
                [
                  sym("call-void"),
                  "rt_acr_node_send_down_async",
                  sym("conn"),
                  sym("dst_pid"),
                  sym("wl"),
                  sym("ref"),
                  2n
                ]
              ],
              [
                sym("if"),
                [sym("<"), sym("st"), 0n],
                [
                  sym("progn"),
                  [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("conn")], 16n, 1n],
                  [
                    sym("call-void"),
                    "rt_acr_node_send_down_async",
                    sym("conn"),
                    sym("dst_pid"),
                    sym("wl"),
                    sym("ref"),
                    3n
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
      [sym("=="), sym("plen"), 2147483651n],
      [
        sym("progn"),
        [
          sym("if"),
          [
            sym("=="),
            [sym("call"), "rt_acr_node_read_exact_dl", sym("fd"), sym("body_i"), 32n, 5000000000n],
            0n
          ],
          [sym("break")]
        ],
        [
          sym("let*"),
          [
            [sym("bp"), sym("ptr"), [sym("i64->ptr"), sym("body_i")]],
            [sym("wn"), sym("i64"), [sym("load"), sym("i64"), sym("bp"), 0n]],
            [sym("wl"), sym("i64"), [sym("load"), sym("i64"), sym("bp"), 8n]],
            [sym("ref"), sym("i64"), [sym("load"), sym("i64"), sym("bp"), 16n]],
            [sym("dst_local"), sym("i64"), [sym("and"), sym("dst_pid"), 4294967295n]],
            [sym("cpn"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("conn")], 24n]]
          ],
          [
            sym("if"),
            [
              sym("or"),
              [sym("<"), sym("wn"), 0n],
              [sym("u>"), sym("wn"), 4294967295n],
              [sym("<="), sym("wl"), 0n],
              [sym("<="), sym("ref"), 0n]
            ],
            [sym("break")]
          ],
          [
            sym("if"),
            [sym(">="), sym("cpn"), 0n],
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
  ];
}

/** Emit the per-connection inbound frame loop. */
// local
function xaAcrReactorNodeConnRoutines(): unknown {
  return [[sym("routine"), "rt_acr_node_conn_loop", [[sym("fd"), sym("i64")]], sym("->"), null, [sym("attrs"), sym("noguard")], [sym("impl"), [sym("acr-lib"), [sym("call-void"), "rt_acr_lib_thr_forget"]]], [sym("let"), [[sym("hs_ok"), sym("i64"), 0n], [sym("tok"), sym("i64"), 0n], [sym("claimed"), sym("i64"), 0n], [sym("conn"), sym("i64"), 0n]], [sym("if"), [sym("u<"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_tcp_conn_cnt"]], 0n], 128n], [sym("set!"), sym("hs_ok"), [sym("call"), "rt_w2p_nsec_server_hs", sym("fd")]]], [sym("if"), [sym("!="), sym("hs_ok"), 1n], [sym("call"), "rt_w2p_hs_rel", sym("fd")], [sym("progn"), [sym("set!"), sym("conn"), [sym("call"), "rt_acr_conn_alloc"]], [sym("if"), [sym("!="), sym("conn"), 0n], [sym("progn"), [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("conn")], 8n, sym("fd")], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("conn")], 24n, -1n], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("conn")], 32n, 0n], [sym("set!"), sym("tok"), [sym("call"), "rt_w2p_cpend_claim"]], [sym("set!"), sym("claimed"), 1n], [sym("let"), [[sym("hdr_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 16n]]], [sym("body_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 32n]]], [sym("bgt_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 24n]]]], [sym("while"), [sym("=="), 1n, 1n], [sym("if"), [sym("=="), [sym("call"), "rt_acr_node_read_hdr", sym("fd"), sym("hdr_i")], 0n], [sym("break")]], [sym("let*"), [[sym("hp"), sym("ptr"), [sym("i64->ptr"), sym("hdr_i")]], [sym("plen"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("hp"), 0n]]], [sym("dst_pid"), sym("i64"), [sym("load"), sym("i64"), sym("hp"), 4n]]], ...xaAcrReactorNodeConnCtrlForms(), [sym("if"), [sym("u>"), sym("plen"), 16777216n], [sym("break")]], [sym("if"), [sym("=="), [sym("call"), "rt_w2p_tcl_reserve", sym("fd"), sym("tok"), sym("plen")], 0n], [sym("break")]], [sym("let"), [[sym("msg"), sym("i64"), [sym("call"), "rt_w2p_msg_alloc", sym("plen")]]], [sym("if"), [sym("=="), sym("msg"), 0n], [sym("let*"), [[sym("raw_ab"), sym("i64"), [sym("and"), [sym("+"), sym("plen"), 4119n], -4096n]], [sym("nsz"), sym("i64"), [sym("if"), [sym("=="), [sym("arch-id")], 1n], 16384n, 4096n]], [sym("ab"), sym("i64"), [sym("if"), [sym("<="), sym("raw_ab"), sym("nsz")], sym("nsz"), sym("raw_ab")]], [sym("cidx"), sym("i64"), [sym("and"), sym("tok"), 255n]], [sym("cgen0"), sym("i64"), [sym("shr"), sym("tok"), 8n]]], [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_remote_pend"]], 0n, [sym("-"), 0n, sym("ab")]], [sym("if"), [sym("!="), sym("cidx"), 0n], [sym("let"), [[sym("csp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("sym-addr"), "rt_conn_pend"], [sym("shl"), sym("cidx"), 3n]]]]], [sym("while"), [sym("=="), 1n, 1n], [sym("let*"), [[sym("cur"), sym("i64"), [sym("load-acq"), sym("i64"), sym("csp"), 0n]], [sym("cg"), sym("i64"), [sym("and"), [sym("shr"), sym("cur"), 48n], 8191n]], [sym("cnt"), sym("i64"), [sym("and"), sym("cur"), 1099511627775n]]], [sym("if"), [sym("or"), [sym("!="), sym("cg"), sym("cgen0")], [sym("u<"), sym("cnt"), sym("ab")]], [sym("break")]], [sym("let-mv"), [[sym("old"), sym("i64")], [sym("ok"), sym("b1")]], [sym("cas"), sym("i64"), sym("csp"), 0n, sym("cur"), [sym("-"), sym("cur"), sym("ab")]], [sym("if"), sym("ok"), [sym("break")]]]]]]], [sym("break")]]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("msg")], 16n, [sym("or"), [sym("shl"), 1n, 62n], [sym("shl"), 1n, 61n], [sym("shl"), sym("tok"), 32n], sym("plen")]], [sym("if"), [sym("and"), [sym(">"), sym("plen"), 0n], [sym("=="), [sym("call"), "rt_w2p_read_exact", sym("fd"), [sym("+"), sym("msg"), 24n], sym("plen")], 0n]], [sym("progn"), [sym("call-void"), "rt_w2p_msg_free", sym("msg")], [sym("break")]]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("bgt_i")], 0n, 1024n], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("bgt_i")], 8n, 262144n], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("bgt_i")], 16n, 65536n], [sym("let"), [[sym("vend"), sym("i64"), [sym("call"), "rt_w2p_validate_wire", [sym("+"), sym("msg"), 24n], [sym("+"), [sym("+"), sym("msg"), 24n], sym("plen")], 0n, sym("bgt_i")]]], [sym("if"), [sym("!="), sym("vend"), [sym("+"), [sym("+"), sym("msg"), 24n], sym("plen")]], [sym("progn"), [sym("call-void"), "rt_w2p_msg_free", sym("msg")], [sym("break")]]]], [sym("let"), [[sym("dst_node"), sym("i64"), [sym("shr"), sym("dst_pid"), 32n]], [sym("dst_local"), sym("i64"), [sym("and"), sym("dst_pid"), 4294967295n]], [sym("my_node"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_node_id"]], 0n]]], [sym("if"), [sym("=="), sym("dst_node"), sym("my_node")], [sym("let"), [[sym("act"), sym("i64"), [sym("call"), "rt_acr_tbl_lookup", sym("dst_local")]]], [sym("if"), [sym("!="), sym("act"), 0n], [sym("let"), [[sym("dres"), sym("i64"), [sym("call"), "rt_acr_deliver_msg", sym("act"), sym("msg"), 0n]], [sym("tries"), sym("i64"), 0n], [sym("bts_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 16n]]]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("bts_i")], 0n, 0n], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("bts_i")], 8n, 1000000n], [sym("while"), [sym("and"), [sym("=="), sym("dres"), -1n], [sym("<"), sym("tries"), 2000n]], [sym("sys-void"), sym("nanosleep"), sym("bts_i"), 0n], [sym("set!"), sym("dres"), [sym("call"), "rt_acr_deliver_msg", sym("act"), sym("msg"), 0n]], [sym("set!"), sym("tries"), [sym("+"), sym("tries"), 1n]]], [sym("call-void"), "rt_acr_desc_release", sym("act")], [sym("if"), [sym("<="), sym("dres"), 0n], [sym("progn"), [sym("call-void"), "rt_w2p_msg_free", sym("msg")], [sym("if"), [sym("=="), sym("dres"), -1n], [sym("break")]]]]], [sym("call-void"), "rt_w2p_msg_free", sym("msg")]]], [sym("call-void"), "rt_w2p_msg_free", sym("msg")]]]]]]]]]]], [sym("if"), [sym("and"), [sym("!="), sym("claimed"), 0n], [sym("!="), [sym("and"), sym("tok"), 255n], 0n]], [sym("let*"), [[sym("idx"), sym("i64"), [sym("and"), sym("tok"), 255n]], [sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("sym-addr"), "rt_conn_pend"], [sym("shl"), sym("idx"), 3n]]]]], [sym("while"), [sym("=="), 1n, 1n], [sym("let"), [[sym("cur"), sym("i64"), [sym("load-acq"), sym("i64"), sym("sp"), 0n]]], [sym("let-mv"), [[sym("old"), sym("i64")], [sym("ok"), sym("b1")]], [sym("cas"), sym("i64"), sym("sp"), 0n, sym("cur"), [sym("and"), sym("cur"), [sym("xor"), -1n, [sym("shl"), 1n, 62n]]]], [sym("if"), sym("ok"), [sym("break")]]]]]]], [sym("if"), [sym("=="), sym("hs_ok"), 1n], [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_tcp_conn_cnt"]], 0n, -1n]], [sym("if"), [sym("!="), sym("conn"), 0n], [sym("progn"), [sym("call-void"), "rt_acr_rwatch_purge_conn", sym("conn")], [sym("call-void"), "rt_acr_conn_close", sym("conn")], [sym("call-void"), "rt_acr_conn_release", sym("conn")]], [sym("sys-void"), sym("close"), sym("fd")]], [sym("let*"), [[sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]], [sym("sb"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 584n]], [sym("ssz"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 592n]], [sym("tid"), sym("i64"), [sym("sys"), sym("gettid")]]], [sym("impl"), [sym("apple"), [sym("if"), [sym(">"), sym("tid"), 0n], [sym("call-void"), "rt_w2p_dead_push", sym("sb"), sym("ssz"), sym("tc"), sym("tid")]]], [sym("android"), [sym("if"), [sym(">"), sym("tid"), 0n], [sym("call-void"), "rt_w2p_dead_push", sym("sb"), sym("ssz"), sym("tc"), sym("tid")]]], [sym("portable"), [sym("if"), [sym("and"), [sym("!="), sym("sb"), 0n], [sym(">"), sym("tid"), 0n]], [sym("call-void"), "rt_w2p_dead_push", sym("sb"), sym("ssz"), sym("tc"), sym("tid")]]]]]]]];
}

/** Emit the inbound accept loop. */
// local
function xaAcrReactorNodeAcceptRoutines(): unknown {
  return [
    [
      sym("routine"),
      "rt_acr_node_accept_loop",
      [[sym("lfd"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [sym("impl"), [sym("acr-lib"), [sym("call-void"), "rt_acr_lib_thr_forget"]]],
      [
        sym("let"),
        [
          [sym("one_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 4n]]],
          [sym("ts_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 16n]]]
        ],
        [sym("store"), sym("i32"), [sym("i64->ptr"), sym("one_i")], 0n, [sym("trunc"), sym("i32"), 1n]],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ts_i")], 0n, 0n],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ts_i")], 8n, 50000000n],
        [
          sym("while"),
          [sym("=="), 1n, 1n],
          [sym("call-void"), "rt_w2p_reap_dead_threads"],
          [
            sym("let"),
            [[sym("cfd"), sym("i64"), [sym("sys"), sym("accept4"), sym("lfd"), 0n, 0n, 524288n]]],
            [sym("if"), [sym("=="), sym("cfd"), -4n], [sym("continue")]],
            [
              sym("if"),
              [sym("<"), sym("cfd"), 0n],
              [
                sym("progn"),
                [
                  sym("if"),
                  [
                    sym("or"),
                    [sym("=="), sym("cfd"), -9n],
                    [sym("=="), sym("cfd"), -22n],
                    [sym("=="), sym("cfd"), -88n]
                  ],
                  [sym("break")]
                ],
                [sym("sys-void"), sym("nanosleep"), sym("ts_i"), 0n],
                [sym("continue")]
              ]
            ],
            [
              sym("if"),
              [sym("=="), [sym("call"), "rt_w2p_hs_reg", sym("cfd")], 0n],
              [sym("progn"), [sym("sys-void"), sym("close"), sym("cfd")], [sym("continue")]]
            ],
            [sym("sys-void"), sym("setsockopt"), sym("cfd"), 6n, 1n, sym("one_i"), 4n],
            [
              sym("impl"),
              [
                sym("apple"),
                [
                  sym("let"),
                  [
                    [sym("tc"), sym("i64"), [sym("call"), "rt_w2p_alloc_thread_tc", 0n, 3n, 0n, 0n, 0n, 0n, 0n]],
                    [sym("tid_out"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8n]]]
                  ],
                  [
                    sym("if"),
                    [sym("=="), sym("tc"), 0n],
                    [
                      sym("progn"),
                      [sym("call"), "rt_w2p_hs_rel", sym("cfd")],
                      [sym("sys-void"), sym("close"), sym("cfd")],
                      [sym("continue")]
                    ]
                  ],
                  [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 584n, 0n],
                  [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 592n, 0n],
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
                      0n
                    ],
                    [
                      sym("progn"),
                      [sym("sys-void"), sym("munmap"), sym("tc"), 131072n],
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
                    [sym("tc"), sym("i64"), [sym("call"), "rt_w2p_alloc_thread_tc", 0n, 3n, 0n, 0n, 0n, 0n, 0n]],
                    [sym("tid_out"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8n]]]
                  ],
                  [
                    sym("if"),
                    [sym("=="), sym("tc"), 0n],
                    [
                      sym("progn"),
                      [sym("call"), "rt_w2p_hs_rel", sym("cfd")],
                      [sym("sys-void"), sym("close"), sym("cfd")],
                      [sym("continue")]
                    ]
                  ],
                  [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 584n, 0n],
                  [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 592n, 0n],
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
                      0n
                    ],
                    [
                      sym("progn"),
                      [sym("sys-void"), sym("munmap"), sym("tc"), 131072n],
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
                  [[sym("stk"), sym("i64"), [sym("sys"), sym("mmap"), 0n, 2097152n, 3n, 34n, -1n, 0n]]],
                  [
                    sym("if"),
                    [sym("or"), [sym("<="), sym("stk"), 0n], [sym("u>"), sym("stk"), -4096n]],
                    [
                      sym("progn"),
                      [sym("call"), "rt_w2p_hs_rel", sym("cfd")],
                      [sym("sys-void"), sym("close"), sym("cfd")],
                      [sym("continue")]
                    ]
                  ],
                  [sym("sys-void"), sym("mprotect"), sym("stk"), 4096n, 0n],
                  [
                    sym("let"),
                    [
                      [
                        sym("tc"),
                        sym("i64"),
                        [sym("call"), "rt_w2p_alloc_thread_tc", 0n, 3n, 0n, [sym("+"), sym("stk"), 131072n], 0n, 0n, 0n]
                      ]
                    ],
                    [
                      sym("if"),
                      [sym("=="), sym("tc"), 0n],
                      [
                        sym("progn"),
                        [sym("sys-void"), sym("munmap"), sym("stk"), 2097152n],
                        [sym("call"), "rt_w2p_hs_rel", sym("cfd")],
                        [sym("sys-void"), sym("close"), sym("cfd")],
                        [sym("continue")]
                      ]
                    ],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 584n, sym("stk")],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 592n, 2097152n],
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
                            [sym("+"), sym("stk"), 2097136n],
                            sym("tc")
                          ]
                        ]
                      ],
                      [
                        sym("if"),
                        [sym("<"), sym("tid"), 0n],
                        [
                          sym("progn"),
                          [sym("sys-void"), sym("munmap"), sym("tc"), 131072n],
                          [sym("sys-void"), sym("munmap"), sym("stk"), 2097152n],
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
      ]
    ]
  ];
}

/** Emit node-listen's Apple and Android impl arms, which start the accept loop on a libSystem or Bionic pthread. */
// local
function xaAcrReactorNodeListenPthreadForms(): unknown {
  return [
    [
      sym("apple"),
      [
        sym("let"),
        [
          [sym("tc"), sym("i64"), [sym("call"), "rt_w2p_alloc_thread_tc", 0n, 3n, 0n, 0n, 0n, 0n, 0n]],
          [sym("tid_out"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8n]]]
        ],
        [
          sym("if"),
          [sym("=="), sym("tc"), 0n],
          [
            sym("progn"),
            [sym("sys-void"), sym("close"), sym("fd")],
            [
              sym("store-rel"),
              sym("i64"),
              [sym("i64->ptr"), [sym("sym-addr"), "acr_node_listen_claimed"]],
              0n,
              0n
            ],
            [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_node_msg_clone_err"]],
            [sym("ret"), [null]]
          ]
        ],
        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_node_id"]], 0n, sym("ni")],
        [
          sym("store-rel"),
          sym("i64"),
          [sym("i64->ptr"), [sym("sym-addr"), "rt_listen_port"]],
          0n,
          sym("bport")
        ],
        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_listen_fd"]], 0n, sym("fd")],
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
            0n
          ],
          [
            sym("progn"),
            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_listen_fd"]], 0n, -1n],
            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_listen_port"]], 0n, 0n],
            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_node_id"]], 0n, 0n],
            [sym("sys-void"), sym("munmap"), sym("tc"), 131072n],
            [sym("sys-void"), sym("close"), sym("fd")],
            [
              sym("store-rel"),
              sym("i64"),
              [sym("i64->ptr"), [sym("sym-addr"), "acr_node_listen_claimed"]],
              0n,
              0n
            ],
            [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_node_msg_clone_err"]],
            [sym("ret"), [null]]
          ]
        ]
      ],
      [
        sym("store-rel"),
        sym("i64"),
        [sym("i64->ptr"), [sym("sym-addr"), "acr_node_listen_claimed"]],
        0n,
        2n
      ],
      [sym("ret"), [sym("true")]]
    ],
    [
      sym("android"),
      [
        sym("let"),
        [
          [sym("tc"), sym("i64"), [sym("call"), "rt_w2p_alloc_thread_tc", 0n, 3n, 0n, 0n, 0n, 0n, 0n]],
          [sym("tid_out"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8n]]]
        ],
        [
          sym("if"),
          [sym("=="), sym("tc"), 0n],
          [
            sym("progn"),
            [sym("sys-void"), sym("close"), sym("fd")],
            [
              sym("store-rel"),
              sym("i64"),
              [sym("i64->ptr"), [sym("sym-addr"), "acr_node_listen_claimed"]],
              0n,
              0n
            ],
            [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_node_msg_clone_err"]],
            [sym("ret"), [null]]
          ]
        ],
        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_node_id"]], 0n, sym("ni")],
        [
          sym("store-rel"),
          sym("i64"),
          [sym("i64->ptr"), [sym("sym-addr"), "rt_listen_port"]],
          0n,
          sym("bport")
        ],
        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_listen_fd"]], 0n, sym("fd")],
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
            0n
          ],
          [
            sym("progn"),
            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_listen_fd"]], 0n, -1n],
            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_listen_port"]], 0n, 0n],
            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_node_id"]], 0n, 0n],
            [sym("sys-void"), sym("munmap"), sym("tc"), 131072n],
            [sym("sys-void"), sym("close"), sym("fd")],
            [
              sym("store-rel"),
              sym("i64"),
              [sym("i64->ptr"), [sym("sym-addr"), "acr_node_listen_claimed"]],
              0n,
              0n
            ],
            [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_node_msg_clone_err"]],
            [sym("ret"), [null]]
          ]
        ]
      ],
      [
        sym("store-rel"),
        sym("i64"),
        [sym("i64->ptr"), [sym("sym-addr"), "acr_node_listen_claimed"]],
        0n,
        2n
      ],
      [sym("ret"), [sym("true")]]
    ]
  ];
}

/** Emit node-listen. */
// local
function xaAcrReactorNodeListenRoutines(): unknown {
  return [[sym("routine"), "rt_acr_node_listen", [[sym("node_id"), sym("val")], [sym("port"), sym("val")]], sym("->"), [sym("val")], [sym("call-void"), "rt_w1s_chk_cap", 8n], [sym("let"), [[sym("wn"), sym("i64"), [sym("val->i64"), sym("node_id")]], [sym("wp"), sym("i64"), [sym("val->i64"), sym("port")]]], [sym("if"), [sym("or"), [sym("!="), [sym("and"), sym("wn"), 7n], 0n], [sym("!="), [sym("and"), sym("wp"), 7n], 0n]], [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [null]]]], [sym("let"), [[sym("ni"), sym("i64"), [sym("sar"), sym("wn"), 3n]], [sym("pi"), sym("i64"), [sym("sar"), sym("wp"), 3n]]], [sym("if"), [sym("or"), [sym("=="), sym("ni"), 0n], [sym("=="), sym("ni"), 4294967295n]], [sym("progn"), [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_node_msg_id0"]], [sym("ret"), [null]]]], [sym("if"), [sym("or"), [sym("<"), sym("ni"), 0n], [sym("u>"), sym("ni"), 4294967295n], [sym("<"), sym("pi"), 0n], [sym(">"), sym("pi"), 65535n]], [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [null]]]], [sym("let-mv"), [[sym("ck_p"), sym("i64")], [sym("ck_l"), sym("i64")]], [sym("call"), "rt_w2p_cookie_get"], [sym("if"), [sym("=="), sym("ck_p"), 0n], [sym("progn"), [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_node_msg_cookie"]], [sym("ret"), [null]]]]], [sym("let"), [[sym("baddr"), sym("i64"), [sym("call"), "rt_w2p_bind_addr"]], [sym("claim_a"), sym("i64"), [sym("sym-addr"), "acr_node_listen_claimed"]], [sym("wts_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 16n]]], [sym("spins"), sym("i64"), 0n]], [sym("call-void"), "rt_w2p_enter_multicore"], [sym("call-void"), "rt_acr_ensure_sched"], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("wts_i")], 0n, 0n], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("wts_i")], 8n, 100000n], [sym("while"), [sym("=="), 1n, 1n], [sym("let-mv"), [[sym("old_c"), sym("i64")], [sym("claimed_ok"), sym("b1")]], [sym("cas"), sym("i64"), [sym("i64->ptr"), sym("claim_a")], 0n, 0n, 1n], [sym("if"), sym("claimed_ok"), [sym("break")]], [sym("if"), [sym("=="), sym("old_c"), 2n], [sym("let"), [[sym("cur_nid"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_node_id"]], 0n]], [sym("cur_port"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_listen_port"]], 0n]]], [sym("if"), [sym("and"), [sym("=="), sym("ni"), sym("cur_nid")], [sym("or"), [sym("=="), sym("pi"), 0n], [sym("=="), sym("pi"), sym("cur_port")]]], [sym("ret"), [sym("true")]], [sym("progn"), [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_node_msg_relisten"]], [sym("ret"), [null]]]]]], [sym("set!"), sym("spins"), [sym("+"), sym("spins"), 1n]], [sym("if"), [sym(">"), sym("spins"), 100000n], [sym("progn"), [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_node_msg_relisten"]], [sym("ret"), [null]]]], [sym("sys-void"), sym("nanosleep"), sym("wts_i"), 0n]]], [sym("let"), [[sym("cur_nid"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_node_id"]], 0n]], [sym("cur_lfd"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_listen_fd"]], 0n]]], [sym("if"), [sym("or"), [sym("and"), [sym("!="), sym("cur_nid"), 0n], [sym("!="), sym("cur_nid"), sym("ni")]], [sym(">="), sym("cur_lfd"), 0n]], [sym("progn"), [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("claim_a")], 0n, 0n], [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_node_msg_relisten"]], [sym("ret"), [null]]]]], [sym("let"), [[sym("fd"), sym("i64"), [sym("sys"), sym("socket"), 2n, 524289n, 0n]]], [sym("if"), [sym("<"), sym("fd"), 0n], [sym("progn"), [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("claim_a")], 0n, 0n], [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_node_msg_net_err"]], [sym("ret"), [null]]]], [sym("let"), [[sym("one"), sym("ptr"), [sym("alloca"), 4n]], [sym("sa"), sym("ptr"), [sym("alloca"), 16n]], [sym("sa_out_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 16n]]], [sym("alen_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8n]]], [sym("bport"), sym("i64"), sym("pi")]], [sym("store"), sym("i32"), sym("one"), 0n, [sym("trunc"), sym("i32"), 1n]], [sym("sys-void"), sym("setsockopt"), sym("fd"), 1n, 2n, [sym("ptr->i64"), sym("one")], 4n], [sym("memset"), sym("sa"), [sym("trunc"), sym("i8"), 0n], 16n], [sym("store"), sym("i16"), sym("sa"), 0n, [sym("trunc"), sym("i16"), 2n]], [sym("store"), sym("i8"), sym("sa"), 2n, [sym("trunc"), sym("i8"), [sym("shr"), sym("pi"), 8n]]], [sym("store"), sym("i8"), sym("sa"), 3n, [sym("trunc"), sym("i8"), sym("pi")]], [sym("store"), sym("i32"), sym("sa"), 4n, [sym("trunc"), sym("i32"), sym("baddr")]], [sym("if"), [sym("<"), [sym("sys"), sym("bind"), sym("fd"), [sym("ptr->i64"), sym("sa")], 16n], 0n], [sym("progn"), [sym("sys-void"), sym("close"), sym("fd")], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("claim_a")], 0n, 0n], [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_node_msg_bind_err"]], [sym("ret"), [null]]]], [sym("if"), [sym("<"), [sym("sys"), sym("listen"), sym("fd"), 64n], 0n], [sym("progn"), [sym("sys-void"), sym("close"), sym("fd")], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("claim_a")], 0n, 0n], [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_node_msg_bind_err"]], [sym("ret"), [null]]]], [sym("memset"), [sym("i64->ptr"), sym("sa_out_i")], [sym("trunc"), sym("i8"), 0n], 16n], [sym("store"), sym("i32"), [sym("i64->ptr"), sym("alen_i")], 0n, [sym("trunc"), sym("i32"), 16n]], [sym("if"), [sym(">="), [sym("call"), "rt_acr_sys_getsockname", sym("fd"), sym("sa_out_i"), sym("alen_i")], 0n], [sym("set!"), sym("bport"), [sym("or"), [sym("shl"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("sa_out_i")], 2n]], 8n], [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("sa_out_i")], 3n]]]]], [sym("impl"), ...xaAcrReactorNodeListenPthreadForms(), [sym("portable"), [sym("let"), [[sym("stk"), sym("i64"), [sym("sys"), sym("mmap"), 0n, 2097152n, 3n, 34n, -1n, 0n]]], [sym("if"), [sym("or"), [sym("<="), sym("stk"), 0n], [sym("u>"), sym("stk"), -4096n]], [sym("progn"), [sym("sys-void"), sym("close"), sym("fd")], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_node_listen_claimed"]], 0n, 0n], [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_node_msg_clone_err"]], [sym("ret"), [null]]]], [sym("sys-void"), sym("mprotect"), sym("stk"), 4096n, 0n], [sym("let"), [[sym("tc"), sym("i64"), [sym("call"), "rt_w2p_alloc_thread_tc", 0n, 3n, 0n, [sym("+"), sym("stk"), 131072n], 0n, 0n, 0n]]], [sym("if"), [sym("=="), sym("tc"), 0n], [sym("progn"), [sym("sys-void"), sym("munmap"), sym("stk"), 2097152n], [sym("sys-void"), sym("close"), sym("fd")], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_node_listen_claimed"]], 0n, 0n], [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_node_msg_clone_err"]], [sym("ret"), [null]]]], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_node_id"]], 0n, sym("ni")], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_listen_port"]], 0n, sym("bport")], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_listen_fd"]], 0n, sym("fd")], [sym("let"), [[sym("tid"), sym("i64"), [sym("call"), "rt_clone_thread", [sym("sym-addr"), "rt_acr_node_accept_loop"], sym("fd"), [sym("+"), sym("stk"), 2097136n], sym("tc")]]], [sym("if"), [sym("<"), sym("tid"), 0n], [sym("progn"), [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_listen_fd"]], 0n, -1n], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_listen_port"]], 0n, 0n], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_node_id"]], 0n, 0n], [sym("sys-void"), sym("munmap"), sym("tc"), 131072n], [sym("sys-void"), sym("munmap"), sym("stk"), 2097152n], [sym("sys-void"), sym("close"), sym("fd")], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_node_listen_claimed"]], 0n, 0n], [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_node_msg_clone_err"]], [sym("ret"), [null]]]]]]], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_node_listen_claimed"]], 0n, 2n], [sym("ret"), [sym("true")]]]]]]]]]]];
}

/** Emit node-connect's Apple and Android impl arms, which publish the connection and start its watcher on a pthread. */
// local
function xaAcrReactorNodeConnectPthreadForms(): unknown {
  return [
    [
      sym("apple"),
      [
        sym("let"),
        [[sym("ctx"), sym("i64"), [sym("call"), "rt_acr_conn_alloc"]]],
        [
          sym("if"),
          [sym("=="), sym("ctx"), 0n],
          [
            sym("progn"),
            [sym("sys-void"), sym("close"), sym("fd")],
            [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_node_msg_clone_err"]],
            [sym("ret"), [null]]
          ]
        ],
        [
          sym("let"),
          [
            [sym("tc"), sym("i64"), [sym("call"), "rt_w2p_alloc_thread_tc", 0n, 3n, 0n, 0n, 0n, 0n, 0n]],
            [sym("tid_out"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8n]]]
          ],
          [
            sym("if"),
            [sym("=="), sym("tc"), 0n],
            [
              sym("progn"),
              [sym("call-void"), "rt_acr_conn_release", sym("ctx")],
              [sym("sys-void"), sym("close"), sym("fd")],
              [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_node_msg_clone_err"]],
              [sym("ret"), [null]]
            ]
          ],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 584n, 0n],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 592n, 0n],
          [
            sym("let"),
            [[sym("now"), sym("i64"), [sym("call"), "rt_acr_now_ns"]]],
            [
              sym("if"),
              [
                sym("or"),
                [sym("<"), sym("now"), 0n],
                [
                  sym("!="),
                  [sym("call"), "rt_acr_node_lock_peer", sym("peer"), [sym("+"), sym("now"), 10000000000n]],
                  0n
                ]
              ],
              [
                sym("progn"),
                [sym("call-void"), "rt_acr_conn_release", sym("ctx")],
                [sym("sys-void"), sym("munmap"), sym("tc"), 131072n],
                [sym("sys-void"), sym("close"), sym("fd")],
                [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_node_msg_net_err"]],
                [sym("ret"), [null]]
              ]
            ]
          ],
          [
            sym("let*"),
            [
              [sym("old_fd"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("peer")], 8n]],
              [sym("old_gen"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("peer")], 32n]],
              [sym("new_gen"), sym("i64"), [sym("+"), sym("old_gen"), 1n]]
            ],
            [
              sym("if"),
              [sym(">="), sym("old_fd"), 0n],
              [
                sym("progn"),
                [sym("call-void"), "rt_acr_reactor_del_fd", sym("old_fd"), 0n],
                [sym("sys-void"), sym("shutdown"), sym("old_fd"), 2n]
              ]
            ],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ctx")], 0n, sym("fd")],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ctx")], 8n, sym("peer")],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ctx")], 24n, sym("ni")],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ctx")], 32n, sym("new_gen")],
            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("peer")], 32n, sym("new_gen")],
            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("peer")], 8n, sym("fd")],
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
                [sym("<"), sym("sres"), 0n],
                [
                  sym("progn"),
                  [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("peer")], 8n, -1n],
                  [sym("call-void"), "rt_spin_unlock", [sym("+"), sym("peer"), 16n]],
                  [
                    sym("if"),
                    [sym(">="), sym("old_fd"), 0n],
                    [sym("call-void"), "rt_acr_rmon_flush_node_gen", sym("ni"), sym("old_gen")]
                  ],
                  [sym("call-void"), "rt_acr_conn_release", sym("ctx")],
                  [sym("sys-void"), sym("munmap"), sym("tc"), 131072n],
                  [sym("sys-void"), sym("close"), sym("fd")],
                  [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_node_msg_clone_err"]],
                  [sym("ret"), [null]]
                ]
              ],
              [sym("call-void"), "rt_spin_unlock", [sym("+"), sym("peer"), 16n]],
              [
                sym("if"),
                [sym(">="), sym("old_fd"), 0n],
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
          [sym("=="), sym("ctx"), 0n],
          [
            sym("progn"),
            [sym("sys-void"), sym("close"), sym("fd")],
            [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_node_msg_clone_err"]],
            [sym("ret"), [null]]
          ]
        ],
        [
          sym("let"),
          [
            [sym("tc"), sym("i64"), [sym("call"), "rt_w2p_alloc_thread_tc", 0n, 3n, 0n, 0n, 0n, 0n, 0n]],
            [sym("tid_out"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8n]]]
          ],
          [
            sym("if"),
            [sym("=="), sym("tc"), 0n],
            [
              sym("progn"),
              [sym("call-void"), "rt_acr_conn_release", sym("ctx")],
              [sym("sys-void"), sym("close"), sym("fd")],
              [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_node_msg_clone_err"]],
              [sym("ret"), [null]]
            ]
          ],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 584n, 0n],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 592n, 0n],
          [
            sym("let"),
            [[sym("now"), sym("i64"), [sym("call"), "rt_acr_now_ns"]]],
            [
              sym("if"),
              [
                sym("or"),
                [sym("<"), sym("now"), 0n],
                [
                  sym("!="),
                  [sym("call"), "rt_acr_node_lock_peer", sym("peer"), [sym("+"), sym("now"), 10000000000n]],
                  0n
                ]
              ],
              [
                sym("progn"),
                [sym("call-void"), "rt_acr_conn_release", sym("ctx")],
                [sym("sys-void"), sym("munmap"), sym("tc"), 131072n],
                [sym("sys-void"), sym("close"), sym("fd")],
                [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_node_msg_net_err"]],
                [sym("ret"), [null]]
              ]
            ]
          ],
          [
            sym("let*"),
            [
              [sym("old_fd"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("peer")], 8n]],
              [sym("old_gen"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("peer")], 32n]],
              [sym("new_gen"), sym("i64"), [sym("+"), sym("old_gen"), 1n]]
            ],
            [
              sym("if"),
              [sym(">="), sym("old_fd"), 0n],
              [
                sym("progn"),
                [sym("call-void"), "rt_acr_reactor_del_fd", sym("old_fd"), 0n],
                [sym("sys-void"), sym("shutdown"), sym("old_fd"), 2n]
              ]
            ],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ctx")], 0n, sym("fd")],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ctx")], 8n, sym("peer")],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ctx")], 24n, sym("ni")],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ctx")], 32n, sym("new_gen")],
            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("peer")], 32n, sym("new_gen")],
            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("peer")], 8n, sym("fd")],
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
                [sym("<"), sym("sres"), 0n],
                [
                  sym("progn"),
                  [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("peer")], 8n, -1n],
                  [sym("call-void"), "rt_spin_unlock", [sym("+"), sym("peer"), 16n]],
                  [
                    sym("if"),
                    [sym(">="), sym("old_fd"), 0n],
                    [sym("call-void"), "rt_acr_rmon_flush_node_gen", sym("ni"), sym("old_gen")]
                  ],
                  [sym("call-void"), "rt_acr_conn_release", sym("ctx")],
                  [sym("sys-void"), sym("munmap"), sym("tc"), 131072n],
                  [sym("sys-void"), sym("close"), sym("fd")],
                  [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_node_msg_clone_err"]],
                  [sym("ret"), [null]]
                ]
              ],
              [sym("call-void"), "rt_spin_unlock", [sym("+"), sym("peer"), 16n]],
              [
                sym("if"),
                [sym(">="), sym("old_fd"), 0n],
                [sym("call-void"), "rt_acr_rmon_flush_node_gen", sym("ni"), sym("old_gen")]
              ]
            ]
          ],
          [sym("ret"), [sym("true")]]
        ]
      ]
    ]
  ];
}

/** Emit node-connect. */
// local
function xaAcrReactorNodeConnectRoutines(): unknown {
  return [[sym("routine"), "rt_acr_node_connect", [[sym("node_id"), sym("val")], [sym("host"), sym("val")], [sym("port"), sym("val")]], sym("->"), [sym("val")], [sym("call-void"), "rt_w1s_chk_cap", 8n], [sym("let"), [[sym("wn"), sym("i64"), [sym("val->i64"), sym("node_id")]], [sym("wh"), sym("i64"), [sym("val->i64"), sym("host")]], [sym("wp"), sym("i64"), [sym("val->i64"), sym("port")]]], [sym("if"), [sym("or"), [sym("!="), [sym("and"), sym("wn"), 7n], 0n], [sym("!="), [sym("and"), sym("wp"), 7n], 0n]], [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [null]]]], [sym("if"), [sym("!="), [sym("and"), sym("wh"), 7n], 2n], [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [null]]]], [sym("let"), [[sym("ni"), sym("i64"), [sym("sar"), sym("wn"), 3n]], [sym("pi"), sym("i64"), [sym("sar"), sym("wp"), 3n]]], [sym("if"), [sym("or"), [sym("=="), sym("ni"), 0n], [sym("=="), sym("ni"), 4294967295n]], [sym("progn"), [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_node_msg_id0"]], [sym("ret"), [null]]]], [sym("if"), [sym("or"), [sym("<"), sym("ni"), 0n], [sym("u>"), sym("ni"), 4294967295n], [sym("<"), sym("pi"), 1n], [sym(">"), sym("pi"), 65535n]], [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [null]]]], [sym("let-mv"), [[sym("ck_p"), sym("i64")], [sym("ck_l"), sym("i64")]], [sym("call"), "rt_w2p_cookie_get"], [sym("if"), [sym("=="), sym("ck_p"), 0n], [sym("progn"), [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_node_msg_cookie"]], [sym("ret"), [null]]]]], [sym("call-void"), "rt_w2p_enter_multicore"], [sym("call-void"), "rt_acr_ensure_sched"], [sym("call-void"), "rt_acr_reactor_ensure"], [sym("let*"), [[sym("ho"), sym("i64"), [sym("-"), [sym("val->i64"), sym("host")], 2n]], [sym("hlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ho")], 8n]], [sym("ip"), sym("i64"), [sym("call"), "rt_w2p_parse_ipv4", [sym("+"), sym("ho"), 16n], sym("hlen")]]], [sym("if"), [sym("<"), sym("ip"), 0n], [sym("progn"), [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_node_msg_host"]], [sym("ret"), [null]]]], [sym("let"), [[sym("fd"), sym("i64"), [sym("sys"), sym("socket"), 2n, 526337n, 0n]]], [sym("if"), [sym("<"), sym("fd"), 0n], [sym("progn"), [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_node_msg_net_err"]], [sym("ret"), [null]]]], [sym("let"), [[sym("hrc"), sym("i64"), [sym("call"), "rt_acr_node_dial", sym("fd"), sym("ip"), sym("pi")]]], [sym("call-void"), "rt_acr_reactor_del_fd", sym("fd"), 0n], [sym("if"), [sym("!="), sym("hrc"), 1n], [sym("progn"), [sym("sys-void"), sym("close"), sym("fd")], [sym("let"), [[sym("emsg"), sym("val"), [sym("data"), "acr_d_node_msg_auth"]]], [sym("if"), [sym("=="), sym("hrc"), 2n], [sym("set!"), sym("emsg"), [sym("data"), "acr_d_node_msg_nc_cap"]]], [sym("if"), [sym("=="), sym("hrc"), 3n], [sym("set!"), sym("emsg"), [sym("data"), "acr_d_node_msg_nc_to"]]], [sym("if"), [sym("=="), sym("hrc"), 4n], [sym("set!"), sym("emsg"), [sym("data"), "acr_d_node_msg_nc_sh"]]], [sym("if"), [sym("=="), sym("hrc"), 5n], [sym("set!"), sym("emsg"), [sym("data"), "acr_d_node_msg_nc_rst"]]], [sym("if"), [sym("=="), sym("hrc"), 6n], [sym("set!"), sym("emsg"), [sym("data"), "acr_d_node_msg_nc_conn"]]], [sym("call-void"), "rt_fatal_str", sym("emsg")]], [sym("ret"), [null]]]]], [sym("let"), [[sym("peer"), sym("i64"), [sym("call"), "rt_acr_node_peer_get", sym("ni")]]], [sym("if"), [sym("=="), sym("peer"), 0n], [sym("progn"), [sym("sys-void"), sym("close"), sym("fd")], [sym("call-void"), "rt_gc_oom"], [sym("ret"), [null]]]], [sym("call-void"), "rt_w2p_reap_dead_threads"], [sym("impl"), ...xaAcrReactorNodeConnectPthreadForms(), [sym("portable"), [sym("let"), [[sym("ctx"), sym("i64"), [sym("call"), "rt_acr_conn_alloc"]], [sym("stk"), sym("i64"), [sym("sys"), sym("mmap"), 0n, 524288n, 3n, 34n, -1n, 0n]]], [sym("if"), [sym("or"), [sym("=="), sym("ctx"), 0n], [sym("<="), sym("stk"), 0n], [sym("u>"), sym("stk"), -4096n]], [sym("progn"), [sym("if"), [sym("!="), sym("ctx"), 0n], [sym("call-void"), "rt_acr_conn_release", sym("ctx")]], [sym("if"), [sym("and"), [sym(">"), sym("stk"), 0n], [sym("u<="), sym("stk"), -4096n]], [sym("sys-void"), sym("munmap"), sym("stk"), 524288n]], [sym("sys-void"), sym("close"), sym("fd")], [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_node_msg_clone_err"]], [sym("ret"), [null]]]], [sym("sys-void"), sym("mprotect"), sym("stk"), 4096n, 0n], [sym("let"), [[sym("tc"), sym("i64"), [sym("call"), "rt_w2p_alloc_thread_tc", 0n, 3n, 0n, [sym("+"), sym("stk"), 65536n], 0n, 0n, 0n]]], [sym("if"), [sym("=="), sym("tc"), 0n], [sym("progn"), [sym("call-void"), "rt_acr_conn_release", sym("ctx")], [sym("sys-void"), sym("munmap"), sym("stk"), 524288n], [sym("sys-void"), sym("close"), sym("fd")], [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_node_msg_clone_err"]], [sym("ret"), [null]]]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 584n, sym("stk")], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 592n, 524288n], [sym("let"), [[sym("now"), sym("i64"), [sym("call"), "rt_acr_now_ns"]]], [sym("if"), [sym("or"), [sym("<"), sym("now"), 0n], [sym("!="), [sym("call"), "rt_acr_node_lock_peer", sym("peer"), [sym("+"), sym("now"), 10000000000n]], 0n]], [sym("progn"), [sym("call-void"), "rt_acr_conn_release", sym("ctx")], [sym("sys-void"), sym("munmap"), sym("tc"), 131072n], [sym("sys-void"), sym("munmap"), sym("stk"), 524288n], [sym("sys-void"), sym("close"), sym("fd")], [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_node_msg_net_err"]], [sym("ret"), [null]]]]], [sym("let*"), [[sym("old_fd"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("peer")], 8n]], [sym("old_gen"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("peer")], 32n]], [sym("new_gen"), sym("i64"), [sym("+"), sym("old_gen"), 1n]]], [sym("if"), [sym(">="), sym("old_fd"), 0n], [sym("progn"), [sym("call-void"), "rt_acr_reactor_del_fd", sym("old_fd"), 0n], [sym("sys-void"), sym("shutdown"), sym("old_fd"), 2n]]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ctx")], 0n, sym("fd")], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ctx")], 8n, sym("peer")], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ctx")], 24n, sym("ni")], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ctx")], 32n, sym("new_gen")], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("peer")], 32n, sym("new_gen")], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("peer")], 8n, sym("fd")], [sym("let"), [[sym("tid"), sym("i64"), [sym("call"), "rt_clone_thread", [sym("sym-addr"), "rt_acr_peer_watch_loop"], sym("ctx"), [sym("+"), sym("stk"), 524272n], sym("tc")]]], [sym("if"), [sym("<"), sym("tid"), 0n], [sym("progn"), [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("peer")], 8n, -1n], [sym("call-void"), "rt_spin_unlock", [sym("+"), sym("peer"), 16n]], [sym("if"), [sym(">="), sym("old_fd"), 0n], [sym("call-void"), "rt_acr_rmon_flush_node_gen", sym("ni"), sym("old_gen")]], [sym("call-void"), "rt_acr_conn_release", sym("ctx")], [sym("sys-void"), sym("munmap"), sym("tc"), 131072n], [sym("sys-void"), sym("munmap"), sym("stk"), 524288n], [sym("sys-void"), sym("close"), sym("fd")], [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_node_msg_clone_err"]], [sym("ret"), [null]]]], [sym("call-void"), "rt_spin_unlock", [sym("+"), sym("peer"), 16n]], [sym("if"), [sym(">="), sym("old_fd"), 0n], [sym("call-void"), "rt_acr_rmon_flush_node_gen", sym("ni"), sym("old_gen")]]]], [sym("ret"), [sym("true")]]]]]]]]]]]]];
}

/** Return Alien-S v2 routines for ACR distributed node-listen, node-connect and remote send primitives. */
export function xaAcrReactorNodeRoutines(): unknown {
  return xaAcrReactorConcat(
    [
      xaAcrReactorNodeHsRoutines(),
      xaAcrReactorNodeDialRoutines(),
      xaAcrReactorNodeSendRoutines(),
      xaAcrReactorNodeCtrlIoRoutines(),
      xaAcrReactorNodeCtrlWorkerRoutines(),
      xaAcrReactorNodeCtrlSubmitRoutines(),
      xaAcrReactorNodeWatchRoutines(),
      xaAcrReactorNodeConnRoutines(),
      xaAcrReactorNodeAcceptRoutines(),
      xaAcrReactorNodeListenRoutines(),
      xaAcrReactorNodeConnectRoutines()
    ]
  );
}

