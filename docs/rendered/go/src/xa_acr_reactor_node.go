// [Alien pure view (go) | 16 fns, 0 structs | 0 effectful]
package alien

// Alien semantics helpers used below
type AlSym string

func alSym(s string) AlSym { return AlSym(s) }
func alList(xs ...any) []any { return xs }
func alQuasiquote(x any) any { return x }
func alUnquoteSplice(x any) any { return x }

// Return additional static .data forms for distributed node diagnostics and ALNODE02 handshake labels.
func xaAcrReactorNodeDataForms() any {
	return []any{
		[]any{
			alSym("data"),
			"acr_d_node_msg_cookie",
			"string",
			"node-listen/node-connect require env ALIEN_NODE_COOKIE (shared secret, 16..256 bytes)\n",
		},
		[]any{alSym("data"), "acr_d_node_msg_net_err", "string", "ACR node network error\n"},
		[]any{
			alSym("data"),
			"acr_d_node_msg_no_peer",
			"string",
			"send: no node-connect connection to the destination node\n",
		},
		[]any{
			alSym("data"),
			"acr_d_node_msg_send_err",
			"string",
			"send: remote node connection failed or stayed full for 1 s (dropped; node-connect again)\n",
		},
		[]any{
			alSym("data"),
			"acr_d_node_msg_bind_err",
			"string",
			"node-listen: cannot bind or listen on the node port (address already in use?)\n",
		},
		[]any{
			alSym("data"),
			"acr_d_node_msg_host",
			"string",
			"node-connect: host must be a dotted-quad IPv4 address or localhost\n",
		},
		[]any{
			alSym("data"),
			"acr_d_node_msg_auth",
			"string",
			"node-connect: peer failed ALIEN_NODE_COOKIE authentication (wrong cookie, or not an Alien node)\n",
		},
		[]any{
			alSym("data"),
			"acr_d_node_msg_nc_cap",
			"string",
			"node-connect: listener closed or refused the connection (listener at capacity, or not an Alien node); retry later\n",
		},
		[]any{
			alSym("data"),
			"acr_d_node_msg_nc_to",
			"string",
			"node-connect: timed out waiting for the listener's handshake greeting (not an Alien node, or listener overloaded)\n",
		},
		[]any{
			alSym("data"),
			"acr_d_node_msg_nc_sh",
			"string",
			"node-connect: truncated handshake greeting (listener closed the connection or timed out mid-greeting; not an Alien node?)\n",
		},
		[]any{
			alSym("data"),
			"acr_d_node_msg_nc_rst",
			"string",
			"node-connect: network error during the handshake (connection reset)\n",
		},
		[]any{
			alSym("data"),
			"acr_d_node_msg_nc_conn",
			"string",
			"node-connect: cannot reach the listener (connection refused, unreachable, or 10 s connect timeout)\n",
		},
		[]any{alSym("data"), "acr_d_node_msg_clone_err", "string", "ACR node thread creation error\n"},
		[]any{
			alSym("data"),
			"acr_d_node_msg_relisten",
			"string",
			"node-listen: this node is already listening (a repeat call needs the same node-id and port 0 or the bound port)\n",
		},
		[]any{
			alSym("data"),
			"acr_d_node_msg_id0",
			"string",
			"node-listen/node-connect: node ids 0 (the local alias of pids minted before node-listen) and 4294967295 (unroutable remote pids) are reserved; use 1..4294967294\n",
		},
		[]any{alSym("data"), "acr_d_node_magic", "raw", []any{65, 76, 78, 79, 68, 69, 48, 50}},
		[]any{alSym("data"), "acr_d_node_lbl_c", "raw", []any{65, 76, 78, 79, 68, 69, 45, 67}},
		[]any{alSym("data"), "acr_d_node_lbl_s", "raw", []any{65, 76, 78, 79, 68, 69, 45, 83}},
	}
}

// Emit node backoff, peer locking, deadline transfers and the client handshake.
// local
func xaAcrReactorNodeHsRoutines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_node_backoff",
			[]any{[]any{alSym("wake_ns"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("tc"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}},
					[]any{
						alSym("act"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 122888}},
							0,
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("act"), 0},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("ts"), alSym("ptr"), []any{alSym("alloca"), 16}}},
						[]any{alSym("store"), alSym("i64"), alSym("ts"), 0, 0},
						[]any{alSym("store"), alSym("i64"), alSym("ts"), 8, 50000},
						[]any{alSym("sys-void"), alSym("nanosleep"), []any{alSym("ptr->i64"), alSym("ts")}, 0},
						[]any{alSym("ret")},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("w"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 122896}},
								0,
							},
						},
						[]any{
							alSym("sched_rsp"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 40},
						},
						[]any{
							alSym("sched_tc"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 48},
						},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 122928}},
						0,
						2,
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 122936}},
						0,
						alSym("wake_ns"),
					},
					[]any{
						alSym("call-void"),
						"rt_acr_ctx_switch",
						[]any{alSym("+"), alSym("act"), 24},
						alSym("sched_rsp"),
						alSym("sched_tc"),
					},
					[]any{alSym("call-void"), "rt_acr_finish_handoff"},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_node_lock_peer",
			[]any{[]any{alSym("peer"), alSym("i64")}, []any{alSym("dl_ns"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("lk"), alSym("i64"), []any{alSym("+"), alSym("peer"), 16}}},
				[]any{
					alSym("while"),
					[]any{alSym("=="), 1, 1},
					[]any{
						alSym("if"),
						[]any{
							alSym("=="),
							[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("lk")}, 0},
							0,
						},
						[]any{
							alSym("let-mv"),
							[]any{[]any{alSym("old"), alSym("i64")}, []any{alSym("ok"), alSym("b1")}},
							[]any{alSym("cas"), alSym("i64"), []any{alSym("i64->ptr"), alSym("lk")}, 0, 0, 1},
							[]any{alSym("if"), alSym("ok"), []any{alSym("ret"), 0}},
						},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("now"), alSym("i64"), []any{alSym("call"), "rt_acr_now_ns"}}},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("<"), alSym("now"), 0},
								[]any{alSym(">="), alSym("now"), alSym("dl_ns")},
							},
							[]any{alSym("ret"), -1},
						},
						[]any{alSym("call-void"), "rt_acr_node_backoff", []any{alSym("+"), alSym("now"), 50000}},
					},
				},
				[]any{alSym("ret"), -1},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_node_wait_dl",
			[]any{
				[]any{alSym("fd"), alSym("i64")},
				[]any{alSym("events"), alSym("i64")},
				[]any{alSym("dl_ns"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("now"), alSym("i64"), []any{alSym("call"), "rt_acr_now_ns"}}},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("<"), alSym("now"), 0},
						[]any{alSym(">="), alSym("now"), alSym("dl_ns")},
					},
					[]any{alSym("ret"), 0},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("wms"),
							alSym("i64"),
							[]any{
								alSym("sdiv"),
								[]any{alSym("+"), []any{alSym("-"), alSym("dl_ns"), alSym("now")}, 999999},
								1000000,
							},
						},
					},
					[]any{
						alSym("tailcall"),
						"rt_acr_reactor_wait_fd",
						alSym("fd"),
						alSym("events"),
						[]any{alSym("if"), []any{alSym("<"), alSym("wms"), 1}, 1, alSym("wms")},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_node_xfer",
			[]any{
				[]any{alSym("fd"), alSym("i64")},
				[]any{alSym("buf"), alSym("i64")},
				[]any{alSym("n"), alSym("i64")},
				[]any{alSym("is_write"), alSym("i64")},
				[]any{alSym("dl_ns"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64"), alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("off"), alSym("i64"), 0}, []any{alSym("rc"), alSym("i64"), 0}},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("off"), alSym("n")},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("is_write"), 0},
						[]any{
							alSym("set!"),
							alSym("rc"),
							[]any{
								alSym("sys"),
								alSym("sendto"),
								alSym("fd"),
								[]any{alSym("+"), alSym("buf"), alSym("off")},
								[]any{alSym("-"), alSym("n"), alSym("off")},
								16448,
								0,
								0,
							},
						},
						[]any{
							alSym("set!"),
							alSym("rc"),
							[]any{
								alSym("sys"),
								alSym("recvfrom"),
								alSym("fd"),
								[]any{alSym("+"), alSym("buf"), alSym("off")},
								[]any{alSym("-"), alSym("n"), alSym("off")},
								64,
								0,
								0,
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym(">"), alSym("rc"), 0},
						[]any{alSym("set!"), alSym("off"), []any{alSym("+"), alSym("off"), alSym("rc")}},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("rc"), -4},
							[]any{
								alSym("progn"),
								[]any{alSym("if"), []any{alSym("=="), alSym("rc"), 0}, []any{alSym("ret"), alSym("off"), 0}},
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("rc"), -11},
									[]any{alSym("ret"), alSym("off"), alSym("rc")},
								},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("wr"),
											alSym("i64"),
											[]any{
												alSym("call"),
												"rt_acr_node_wait_dl",
												alSym("fd"),
												[]any{alSym("if"), []any{alSym("!="), alSym("is_write"), 0}, 4, 1},
												alSym("dl_ns"),
											},
										},
									},
									[]any{alSym("if"), []any{alSym("=="), alSym("wr"), 0}, []any{alSym("ret"), alSym("off"), -11}},
									[]any{
										alSym("if"),
										[]any{alSym("<"), alSym("wr"), 0},
										[]any{alSym("ret"), alSym("off"), alSym("wr")},
									},
								},
							},
						},
					},
				},
				[]any{alSym("ret"), alSym("off"), 1},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_node_client_hs",
			[]any{[]any{alSym("fd"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let-mv"),
				[]any{[]any{alSym("ck_p"), alSym("i64")}, []any{alSym("ck_l"), alSym("i64")}},
				[]any{alSym("call"), "rt_w2p_cookie_get"},
				[]any{alSym("if"), []any{alSym("=="), alSym("ck_p"), 0}, []any{alSym("ret"), 0}},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("sbuf"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 40}}},
					[]any{alSym("ns_p"), alSym("i64"), []any{alSym("+"), alSym("sbuf"), 8}},
					[]any{alSym("cbuf"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 64}}},
					[]any{alSym("cmac_p"), alSym("i64"), []any{alSym("+"), alSym("cbuf"), 32}},
					[]any{alSym("smac_rx"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 32}}},
					[]any{alSym("smac_exp"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 32}}},
					[]any{alSym("now1"), alSym("i64"), []any{alSym("call"), "rt_acr_now_ns"}},
				},
				[]any{alSym("if"), []any{alSym("<"), alSym("now1"), 0}, []any{alSym("ret"), 5}},
				[]any{
					alSym("let-mv"),
					[]any{[]any{alSym("g1"), alSym("i64")}, []any{alSym("s1"), alSym("i64")}},
					[]any{
						alSym("call"),
						"rt_acr_node_xfer",
						alSym("fd"),
						alSym("sbuf"),
						40,
						0,
						[]any{alSym("+"), alSym("now1"), 5000000000},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("s1"), 1},
						[]any{
							alSym("progn"),
							[]any{alSym("if"), []any{alSym(">"), alSym("g1"), 0}, []any{alSym("ret"), 4}},
							[]any{alSym("if"), []any{alSym("=="), alSym("s1"), 0}, []any{alSym("ret"), 2}},
							[]any{alSym("if"), []any{alSym("=="), alSym("s1"), -11}, []any{alSym("ret"), 3}},
							[]any{alSym("ret"), 5},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("!="),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sbuf")}, 0},
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("val->i64"), []any{alSym("data"), "acr_d_node_magic"}}},
							0,
						},
					},
					[]any{alSym("ret"), 0},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("sys"), alSym("getrandom"), alSym("cbuf"), 32, 0}, 32},
					[]any{alSym("ret"), 0},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("=="),
						[]any{
							alSym("call"),
							"rt_w2p_mac",
							[]any{alSym("val->i64"), []any{alSym("data"), "acr_d_node_lbl_c"}},
							alSym("ns_p"),
							alSym("cbuf"),
							alSym("cmac_p"),
						},
						0,
					},
					[]any{alSym("ret"), 0},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("now2"), alSym("i64"), []any{alSym("call"), "rt_acr_now_ns"}}},
					[]any{alSym("if"), []any{alSym("<"), alSym("now2"), 0}, []any{alSym("ret"), 5}},
					[]any{
						alSym("let-mv"),
						[]any{[]any{alSym("g2"), alSym("i64")}, []any{alSym("s2"), alSym("i64")}},
						[]any{
							alSym("call"),
							"rt_acr_node_xfer",
							alSym("fd"),
							alSym("cbuf"),
							64,
							1,
							[]any{alSym("+"), alSym("now2"), 5000000000},
						},
						[]any{alSym("if"), []any{alSym("!="), alSym("s2"), 1}, []any{alSym("ret"), 5}},
					},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("now3"), alSym("i64"), []any{alSym("call"), "rt_acr_now_ns"}}},
					[]any{alSym("if"), []any{alSym("<"), alSym("now3"), 0}, []any{alSym("ret"), 5}},
					[]any{
						alSym("let-mv"),
						[]any{[]any{alSym("g3"), alSym("i64")}, []any{alSym("s3"), alSym("i64")}},
						[]any{
							alSym("call"),
							"rt_acr_node_xfer",
							alSym("fd"),
							alSym("smac_rx"),
							32,
							0,
							[]any{alSym("+"), alSym("now3"), 5000000000},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("s3"), 1},
							[]any{alSym("ret"), []any{alSym("if"), []any{alSym(">"), alSym("g3"), 0}, 2, 0}},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("=="),
						[]any{
							alSym("call"),
							"rt_w2p_mac",
							[]any{alSym("val->i64"), []any{alSym("data"), "acr_d_node_lbl_s"}},
							alSym("cbuf"),
							alSym("ns_p"),
							alSym("smac_exp"),
						},
						0,
					},
					[]any{alSym("ret"), 0},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("=="),
						[]any{alSym("call"), "rt_w2p_ct_eq", alSym("smac_exp"), alSym("smac_rx"), 32},
						0,
					},
					[]any{alSym("ret"), 0},
				},
				[]any{alSym("ret"), 1},
			},
		},
	}
}

// Emit node dialing, peer lookup and fd drop.
// local
func xaAcrReactorNodeDialRoutines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_node_dial",
			[]any{
				[]any{alSym("fd"), alSym("i64")},
				[]any{alSym("ip"), alSym("i64")},
				[]any{alSym("pi"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("one"), alSym("ptr"), []any{alSym("alloca"), 8}},
					[]any{alSym("sa"), alSym("ptr"), []any{alSym("alloca"), 16}},
				},
				[]any{alSym("store"), alSym("i32"), alSym("one"), 0, []any{alSym("trunc"), alSym("i32"), 1}},
				[]any{
					alSym("sys-void"),
					alSym("setsockopt"),
					alSym("fd"),
					6,
					1,
					[]any{alSym("ptr->i64"), alSym("one")},
					4,
				},
				[]any{alSym("memset"), alSym("sa"), []any{alSym("trunc"), alSym("i8"), 0}, 16},
				[]any{alSym("store"), alSym("i16"), alSym("sa"), 0, []any{alSym("trunc"), alSym("i16"), 2}},
				[]any{
					alSym("store"),
					alSym("i8"),
					alSym("sa"),
					2,
					[]any{alSym("trunc"), alSym("i8"), []any{alSym("shr"), alSym("pi"), 8}},
				},
				[]any{
					alSym("store"),
					alSym("i8"),
					alSym("sa"),
					3,
					[]any{alSym("trunc"), alSym("i8"), alSym("pi")},
				},
				[]any{
					alSym("store"),
					alSym("i32"),
					alSym("sa"),
					4,
					[]any{alSym("trunc"), alSym("i32"), alSym("ip")},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("rc"),
							alSym("i64"),
							[]any{alSym("sys"), alSym("connect"), alSym("fd"), []any{alSym("ptr->i64"), alSym("sa")}, 16},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("rc"), 0},
						[]any{
							alSym("progn"),
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym("!="), alSym("rc"), -115},
									[]any{alSym("!="), alSym("rc"), -114},
									[]any{alSym("!="), alSym("rc"), -4},
								},
								[]any{alSym("ret"), 6},
							},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("now"), alSym("i64"), []any{alSym("call"), "rt_acr_now_ns"}}},
								[]any{alSym("if"), []any{alSym("<"), alSym("now"), 0}, []any{alSym("ret"), 6}},
								[]any{
									alSym("if"),
									[]any{
										alSym("=="),
										[]any{
											alSym("call"),
											"rt_acr_connect_wait",
											alSym("fd"),
											10000,
											[]any{alSym("+"), alSym("now"), 10000000000},
										},
										0,
									},
									[]any{alSym("ret"), 6},
								},
							},
						},
					},
				},
				[]any{alSym("tailcall"), "rt_acr_node_client_hs", alSym("fd")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_node_peer_get",
			[]any{[]any{alSym("ni"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("plk"), alSym("i64"), []any{alSym("sym-addr"), "rt_peer_lock"}},
					[]any{alSym("bkt"), alSym("i64"), []any{alSym("and"), alSym("ni"), 255}},
					[]any{alSym("bkts_i"), alSym("i64"), []any{alSym("sym-addr"), "rt_peer_buckets"}},
					[]any{alSym("peer"), alSym("i64"), 0},
				},
				[]any{alSym("call-void"), "rt_spin_lock", alSym("plk")},
				[]any{alSym("call-void"), "rt_w2p_tc_lock_set", 64},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("cur"),
							alSym("i64"),
							[]any{
								alSym("loadx"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), alSym("bkts_i")},
								alSym("bkt"),
								8,
								0,
							},
						},
					},
					[]any{
						alSym("while"),
						[]any{alSym("!="), alSym("cur"), 0},
						[]any{
							alSym("if"),
							[]any{
								alSym("=="),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 0},
								alSym("ni"),
							},
							[]any{alSym("break")},
						},
						[]any{
							alSym("set!"),
							alSym("cur"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 24},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("cur"), 0},
						[]any{alSym("set!"), alSym("peer"), alSym("cur")},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("new_p"), alSym("i64"), []any{alSym("call"), "rt_perm_alloc_try", 48}}},
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("new_p"), 0},
								[]any{
									alSym("let"),
									[]any{[]any{alSym("np"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("new_p")}}},
									[]any{alSym("store"), alSym("i64"), alSym("np"), 0, alSym("ni")},
									[]any{alSym("store-rel"), alSym("i64"), alSym("np"), 8, -1},
									[]any{alSym("store"), alSym("i64"), alSym("np"), 16, 0},
									[]any{
										alSym("store"),
										alSym("i64"),
										alSym("np"),
										24,
										[]any{
											alSym("loadx"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), alSym("bkts_i")},
											alSym("bkt"),
											8,
											0,
										},
									},
									[]any{alSym("store-rel"), alSym("i64"), alSym("np"), 32, 0},
									[]any{alSym("store"), alSym("i64"), alSym("np"), 40, 0},
									[]any{
										alSym("storex"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), alSym("bkts_i")},
										alSym("bkt"),
										8,
										0,
										alSym("new_p"),
									},
									[]any{alSym("set!"), alSym("peer"), alSym("new_p")},
								},
							},
						},
					},
				},
				[]any{alSym("call-void"), "rt_w2p_tc_lock_clr", 64},
				[]any{alSym("call-void"), "rt_spin_unlock", alSym("plk")},
				[]any{alSym("ret"), alSym("peer")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_node_drop_fd_locked",
			[]any{[]any{alSym("peer"), alSym("i64")}, []any{alSym("fd"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("call-void"), "rt_acr_reactor_del_fd", alSym("fd"), 0},
			[]any{alSym("sys-void"), alSym("shutdown"), alSym("fd"), 2},
			[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("peer")}, 8, -1},
		},
	}
}

// Emit frame writes and remote sends.
// local
func xaAcrReactorNodeSendRoutines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_node_write_frame",
			[]any{
				[]any{alSym("peer"), alSym("i64")},
				[]any{alSym("hdr"), alSym("i64")},
				[]any{alSym("enc"), alSym("i64")},
				[]any{alSym("plen"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("mh"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 56}}},
					[]any{alSym("iov"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 32}}},
					[]any{alSym("lk"), alSym("i64"), []any{alSym("+"), alSym("peer"), 16}},
					[]any{alSym("total"), alSym("i64"), []any{alSym("+"), alSym("plen"), 12}},
					[]any{alSym("dl"), alSym("i64"), 0},
					[]any{alSym("off"), alSym("i64"), 0},
					[]any{alSym("got"), alSym("i64"), 0},
					[]any{alSym("fd"), alSym("i64"), -1},
				},
				[]any{
					alSym("memset"),
					[]any{alSym("i64->ptr"), alSym("mh")},
					[]any{alSym("trunc"), alSym("i8"), 0},
					56,
				},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("mh")}, 16, alSym("iov")},
				[]any{
					alSym("while"),
					[]any{alSym("=="), alSym("got"), 0},
					[]any{
						alSym("if"),
						[]any{
							alSym("=="),
							[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("lk")}, 0},
							0,
						},
						[]any{
							alSym("let-mv"),
							[]any{[]any{alSym("old"), alSym("i64")}, []any{alSym("ok"), alSym("b1")}},
							[]any{alSym("cas"), alSym("i64"), []any{alSym("i64->ptr"), alSym("lk")}, 0, 0, 1},
							[]any{alSym("if"), alSym("ok"), []any{alSym("set!"), alSym("got"), 1}},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("got"), 0},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("now"), alSym("i64"), []any{alSym("call"), "rt_acr_now_ns"}}},
							[]any{alSym("if"), []any{alSym("<"), alSym("now"), 0}, []any{alSym("ret"), 1}},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("dl"), 0},
								[]any{alSym("set!"), alSym("dl"), []any{alSym("+"), alSym("now"), 999999999}},
							},
							[]any{alSym("if"), []any{alSym(">="), alSym("now"), alSym("dl")}, []any{alSym("ret"), 1}},
							[]any{alSym("call-void"), "rt_acr_node_backoff", []any{alSym("+"), alSym("now"), 50000}},
						},
					},
				},
				[]any{
					alSym("set!"),
					alSym("fd"),
					[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("peer")}, 8},
				},
				[]any{
					alSym("if"),
					[]any{alSym("<"), alSym("fd"), 0},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_spin_unlock", alSym("lk")},
						[]any{alSym("ret"), 1},
					},
				},
				[]any{
					alSym("while"),
					[]any{alSym("=="), 1, 1},
					[]any{
						alSym("if"),
						[]any{alSym("<"), alSym("off"), 12},
						[]any{
							alSym("progn"),
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), alSym("iov")},
								0,
								[]any{alSym("+"), alSym("hdr"), alSym("off")},
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), alSym("iov")},
								8,
								[]any{alSym("-"), 12, alSym("off")},
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), alSym("iov")},
								16,
								[]any{alSym("+"), alSym("enc"), 24},
							},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("iov")}, 24, alSym("plen")},
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), alSym("mh")},
								24,
								[]any{alSym("if"), []any{alSym(">"), alSym("plen"), 0}, 2, 1},
							},
						},
						[]any{
							alSym("progn"),
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), alSym("iov")},
								0,
								[]any{alSym("+"), []any{alSym("+"), alSym("enc"), 12}, alSym("off")},
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), alSym("iov")},
								8,
								[]any{alSym("-"), alSym("total"), alSym("off")},
							},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("mh")}, 24, 1},
						},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("rc"),
								alSym("i64"),
								[]any{alSym("call"), "rt_acr_sys_sendmsg", alSym("fd"), alSym("mh"), 16448},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym(">"), alSym("rc"), 0},
							[]any{
								alSym("progn"),
								[]any{alSym("set!"), alSym("off"), []any{alSym("+"), alSym("off"), alSym("rc")}},
								[]any{
									alSym("if"),
									[]any{alSym(">="), alSym("off"), alSym("total")},
									[]any{
										alSym("progn"),
										[]any{alSym("call-void"), "rt_spin_unlock", alSym("lk")},
										[]any{alSym("ret"), 0},
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("rc"), -4},
								[]any{
									alSym("progn"),
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("rc"), -11},
										[]any{
											alSym("progn"),
											[]any{
												alSym("if"),
												[]any{alSym("=="), alSym("dl"), 0},
												[]any{
													alSym("let"),
													[]any{[]any{alSym("now0"), alSym("i64"), []any{alSym("call"), "rt_acr_now_ns"}}},
													[]any{
														alSym("set!"),
														alSym("dl"),
														[]any{
															alSym("if"),
															[]any{alSym("<"), alSym("now0"), 0},
															1,
															[]any{alSym("+"), alSym("now0"), 999999999},
														},
													},
												},
											},
											[]any{
												alSym("if"),
												[]any{alSym(">"), []any{alSym("call"), "rt_acr_node_wait_dl", alSym("fd"), 4, alSym("dl")}, 0},
												[]any{alSym("continue")},
											},
										},
									},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("pnid"),
												alSym("i64"),
												[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("peer")}, 0},
											},
											[]any{
												alSym("cgen"),
												alSym("i64"),
												[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("peer")}, 32},
											},
										},
										[]any{alSym("call-void"), "rt_acr_node_drop_fd_locked", alSym("peer"), alSym("fd")},
										[]any{alSym("call-void"), "rt_spin_unlock", alSym("lk")},
										[]any{alSym("call-void"), "rt_acr_rmon_flush_node_gen", alSym("pnid"), alSym("cgen")},
										[]any{alSym("ret"), 1},
									},
								},
							},
						},
					},
				},
				[]any{alSym("ret"), 1},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_node_send_remote",
			[]any{
				[]any{alSym("raw_pid"), alSym("i64")},
				[]any{alSym("dst_node"), alSym("i64")},
				[]any{alSym("msg"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("peer"),
						alSym("i64"),
						[]any{alSym("call"), "rt_w2p_peer_lookup", alSym("dst_node")},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("peer"), 0},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "acr_d_node_msg_no_peer"}},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{alSym("call-void"), "rt_acr_reactor_ensure"},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("enc"), alSym("i64"), []any{alSym("call"), "rt_wire_encode", alSym("msg"), 1}},
						[]any{
							alSym("plen"),
							alSym("i64"),
							[]any{
								alSym("and"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("enc")}, 16},
								4294967295,
							},
						},
						[]any{alSym("hdr"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 16}}},
					},
					[]any{
						alSym("store"),
						alSym("i32"),
						[]any{alSym("i64->ptr"), alSym("hdr")},
						0,
						[]any{alSym("trunc"), alSym("i32"), alSym("plen")},
					},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("hdr")}, 4, alSym("raw_pid")},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("st"),
								alSym("i64"),
								[]any{
									alSym("call"),
									"rt_acr_node_write_frame",
									alSym("peer"),
									alSym("hdr"),
									alSym("enc"),
									alSym("plen"),
								},
							},
						},
						[]any{alSym("call-void"), "rt_w2p_msg_free", alSym("enc")},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("st"), 0},
							[]any{
								alSym("progn"),
								[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "acr_d_node_msg_send_err"}},
								[]any{alSym("ret"), []any{nil}},
							},
						},
						[]any{alSym("ret"), alSym("msg")},
					},
				},
			},
		},
	}
}

// Emit monitor requests, deadline reads, control writes and control job allocation.
// local
func xaAcrReactorNodeCtrlIoRoutines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_node_send_mon_req",
			[]any{
				[]any{alSym("raw_pid"), alSym("i64")},
				[]any{alSym("dst_node"), alSym("i64")},
				[]any{alSym("peer"), alSym("i64")},
				[]any{alSym("my_node"), alSym("i64")},
				[]any{alSym("my_lid"), alSym("i64")},
				[]any{alSym("ref"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("now0"), alSym("i64"), []any{alSym("call"), "rt_acr_now_ns"}}},
				[]any{alSym("if"), []any{alSym("<"), alSym("now0"), 0}, []any{alSym("ret"), 0}},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("dl"), alSym("i64"), []any{alSym("+"), alSym("now0"), 999999999}},
						[]any{alSym("lk"), alSym("i64"), []any{alSym("+"), alSym("peer"), 16}},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), []any{alSym("call"), "rt_acr_node_lock_peer", alSym("peer"), alSym("dl")}, 0},
						[]any{alSym("ret"), 0},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("fd"),
								alSym("i64"),
								[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("peer")}, 8},
							},
							[]any{
								alSym("cgen"),
								alSym("i64"),
								[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("peer")}, 32},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("or"), []any{alSym("<"), alSym("fd"), 0}, []any{alSym("<="), alSym("cgen"), 0}},
							[]any{
								alSym("progn"),
								[]any{alSym("call-void"), "rt_spin_unlock", alSym("lk")},
								[]any{alSym("ret"), 0},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("=="),
								[]any{
									alSym("call"),
									"rt_acr_rmon_add",
									alSym("ref"),
									alSym("my_node"),
									alSym("my_lid"),
									alSym("raw_pid"),
									alSym("dst_node"),
									alSym("cgen"),
								},
								0,
							},
							[]any{
								alSym("progn"),
								[]any{alSym("call-void"), "rt_spin_unlock", alSym("lk")},
								[]any{alSym("ret"), -1},
							},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{alSym("cbuf"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 48}}},
								[]any{alSym("mh"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 56}}},
								[]any{alSym("iov"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 16}}},
								[]any{alSym("off"), alSym("i64"), 0},
							},
							[]any{
								alSym("store"),
								alSym("i32"),
								[]any{alSym("i64->ptr"), alSym("cbuf")},
								0,
								[]any{alSym("trunc"), alSym("i32"), 2147483649},
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), alSym("cbuf")},
								4,
								alSym("raw_pid"),
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), alSym("cbuf")},
								12,
								alSym("my_node"),
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), alSym("cbuf")},
								20,
								alSym("my_lid"),
							},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cbuf")}, 28, alSym("ref")},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cbuf")}, 36, 0},
							[]any{
								alSym("memset"),
								[]any{alSym("i64->ptr"), alSym("mh")},
								[]any{alSym("trunc"), alSym("i8"), 0},
								56,
							},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("mh")}, 16, alSym("iov")},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("mh")}, 24, 1},
							[]any{
								alSym("while"),
								[]any{alSym("<"), alSym("off"), 44},
								[]any{
									alSym("store"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), alSym("iov")},
									0,
									[]any{alSym("+"), alSym("cbuf"), alSym("off")},
								},
								[]any{
									alSym("store"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), alSym("iov")},
									8,
									[]any{alSym("-"), 44, alSym("off")},
								},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("rc"),
											alSym("i64"),
											[]any{alSym("call"), "rt_acr_sys_sendmsg", alSym("fd"), alSym("mh"), 16448},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym(">"), alSym("rc"), 0},
										[]any{alSym("set!"), alSym("off"), []any{alSym("+"), alSym("off"), alSym("rc")}},
										[]any{
											alSym("if"),
											[]any{alSym("!="), alSym("rc"), -4},
											[]any{
												alSym("progn"),
												[]any{
													alSym("if"),
													[]any{alSym("=="), alSym("rc"), -11},
													[]any{
														alSym("if"),
														[]any{alSym(">"), []any{alSym("call"), "rt_acr_node_wait_dl", alSym("fd"), 4, alSym("dl")}, 0},
														[]any{alSym("continue")},
													},
												},
												[]any{alSym("call-void"), "rt_acr_node_drop_fd_locked", alSym("peer"), alSym("fd")},
												[]any{alSym("call-void"), "rt_spin_unlock", alSym("lk")},
												[]any{alSym("call-void"), "rt_acr_rmon_flush_node_gen", alSym("dst_node"), alSym("cgen")},
												[]any{alSym("ret"), 2},
											},
										},
									},
								},
							},
							[]any{alSym("call-void"), "rt_spin_unlock", alSym("lk")},
							[]any{alSym("ret"), 1},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_node_read_exact_dl",
			[]any{
				[]any{alSym("fd"), alSym("i64")},
				[]any{alSym("buf"), alSym("i64")},
				[]any{alSym("n"), alSym("i64")},
				[]any{alSym("timeout_ns"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("now0"), alSym("i64"), []any{alSym("call"), "rt_acr_now_ns"}}},
				[]any{alSym("if"), []any{alSym("<"), alSym("now0"), 0}, []any{alSym("ret"), 0}},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("dl"), alSym("i64"), []any{alSym("+"), alSym("now0"), alSym("timeout_ns")}},
						[]any{alSym("off"), alSym("i64"), 0},
						[]any{alSym("pfd_i"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 8}}},
						[]any{alSym("ts_i"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 16}}},
					},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("off"), alSym("n")},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("rc"),
									alSym("i64"),
									[]any{
										alSym("sys"),
										alSym("recvfrom"),
										alSym("fd"),
										[]any{alSym("+"), alSym("buf"), alSym("off")},
										[]any{alSym("-"), alSym("n"), alSym("off")},
										64,
										0,
										0,
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym(">"), alSym("rc"), 0},
								[]any{alSym("set!"), alSym("off"), []any{alSym("+"), alSym("off"), alSym("rc")}},
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("rc"), -4},
									[]any{
										alSym("progn"),
										[]any{
											alSym("if"),
											[]any{alSym("or"), []any{alSym("=="), alSym("rc"), 0}, []any{alSym("!="), alSym("rc"), -11}},
											[]any{alSym("ret"), 0},
										},
										[]any{
											alSym("let"),
											[]any{[]any{alSym("now"), alSym("i64"), []any{alSym("call"), "rt_acr_now_ns"}}},
											[]any{
												alSym("if"),
												[]any{
													alSym("or"),
													[]any{alSym("<"), alSym("now"), 0},
													[]any{alSym(">="), alSym("now"), alSym("dl")},
												},
												[]any{alSym("ret"), 0},
											},
											[]any{
												alSym("let"),
												[]any{[]any{alSym("rem"), alSym("i64"), []any{alSym("-"), alSym("dl"), alSym("now")}}},
												[]any{
													alSym("store"),
													alSym("i64"),
													[]any{alSym("i64->ptr"), alSym("ts_i")},
													0,
													[]any{alSym("udiv"), alSym("rem"), 1000000000},
												},
												[]any{
													alSym("store"),
													alSym("i64"),
													[]any{alSym("i64->ptr"), alSym("ts_i")},
													8,
													[]any{alSym("urem"), alSym("rem"), 1000000000},
												},
												[]any{
													alSym("store"),
													alSym("i32"),
													[]any{alSym("i64->ptr"), alSym("pfd_i")},
													0,
													[]any{alSym("trunc"), alSym("i32"), alSym("fd")},
												},
												[]any{
													alSym("store"),
													alSym("i16"),
													[]any{alSym("i64->ptr"), alSym("pfd_i")},
													4,
													[]any{alSym("trunc"), alSym("i16"), 1},
												},
												[]any{
													alSym("store"),
													alSym("i16"),
													[]any{alSym("i64->ptr"), alSym("pfd_i")},
													6,
													[]any{alSym("trunc"), alSym("i16"), 0},
												},
												[]any{
													alSym("let"),
													[]any{
														[]any{
															alSym("prc"),
															alSym("i64"),
															[]any{alSym("sys"), alSym("ppoll"), alSym("pfd_i"), 1, alSym("ts_i"), 0, 8},
														},
													},
													[]any{alSym("if"), []any{alSym("=="), alSym("prc"), -4}, []any{alSym("continue")}},
													[]any{alSym("if"), []any{alSym("<="), alSym("prc"), 0}, []any{alSym("ret"), 0}},
												},
											},
										},
									},
								},
							},
						},
					},
					[]any{alSym("ret"), 1},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_ctrl_write_exact",
			[]any{
				[]any{alSym("fd"), alSym("i64")},
				[]any{alSym("buf"), alSym("i64")},
				[]any{alSym("n"), alSym("i64")},
				[]any{alSym("dl_ns"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("off"), alSym("i64"), 0},
					[]any{alSym("pfd_i"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 8}}},
					[]any{alSym("ts_i"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 16}}},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("off"), alSym("n")},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("rc"),
								alSym("i64"),
								[]any{
									alSym("sys"),
									alSym("sendto"),
									alSym("fd"),
									[]any{alSym("+"), alSym("buf"), alSym("off")},
									[]any{alSym("-"), alSym("n"), alSym("off")},
									16448,
									0,
									0,
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym(">"), alSym("rc"), 0},
							[]any{alSym("set!"), alSym("off"), []any{alSym("+"), alSym("off"), alSym("rc")}},
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("rc"), -4},
								[]any{
									alSym("progn"),
									[]any{alSym("if"), []any{alSym("!="), alSym("rc"), -11}, []any{alSym("ret"), -1}},
									[]any{
										alSym("let"),
										[]any{[]any{alSym("now"), alSym("i64"), []any{alSym("call"), "rt_acr_now_ns"}}},
										[]any{
											alSym("if"),
											[]any{
												alSym("or"),
												[]any{alSym("<"), alSym("now"), 0},
												[]any{alSym(">="), alSym("now"), alSym("dl_ns")},
											},
											[]any{alSym("ret"), []any{alSym("if"), []any{alSym(">"), alSym("off"), 0}, -1, 0}},
										},
										[]any{
											alSym("let"),
											[]any{[]any{alSym("rem"), alSym("i64"), []any{alSym("-"), alSym("dl_ns"), alSym("now")}}},
											[]any{
												alSym("store"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), alSym("ts_i")},
												0,
												[]any{alSym("udiv"), alSym("rem"), 1000000000},
											},
											[]any{
												alSym("store"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), alSym("ts_i")},
												8,
												[]any{alSym("urem"), alSym("rem"), 1000000000},
											},
											[]any{
												alSym("store"),
												alSym("i32"),
												[]any{alSym("i64->ptr"), alSym("pfd_i")},
												0,
												[]any{alSym("trunc"), alSym("i32"), alSym("fd")},
											},
											[]any{
												alSym("store"),
												alSym("i16"),
												[]any{alSym("i64->ptr"), alSym("pfd_i")},
												4,
												[]any{alSym("trunc"), alSym("i16"), 4},
											},
											[]any{
												alSym("store"),
												alSym("i16"),
												[]any{alSym("i64->ptr"), alSym("pfd_i")},
												6,
												[]any{alSym("trunc"), alSym("i16"), 0},
											},
											[]any{
												alSym("let"),
												[]any{
													[]any{
														alSym("prc"),
														alSym("i64"),
														[]any{alSym("sys"), alSym("ppoll"), alSym("pfd_i"), 1, alSym("ts_i"), 0, 8},
													},
												},
												[]any{alSym("if"), []any{alSym("=="), alSym("prc"), -4}, []any{alSym("continue")}},
												[]any{
													alSym("if"),
													[]any{alSym("=="), alSym("prc"), 0},
													[]any{alSym("ret"), []any{alSym("if"), []any{alSym(">"), alSym("off"), 0}, -1, 0}},
												},
												[]any{alSym("if"), []any{alSym("<"), alSym("prc"), 0}, []any{alSym("ret"), -1}},
												[]any{
													alSym("let"),
													[]any{
														[]any{
															alSym("rev"),
															alSym("i64"),
															[]any{
																alSym("and"),
																[]any{
																	alSym("zext"),
																	alSym("i64"),
																	[]any{alSym("load"), alSym("i16"), []any{alSym("i64->ptr"), alSym("pfd_i")}, 6},
																},
																65535,
															},
														},
													},
													[]any{
														alSym("if"),
														[]any{alSym("!="), []any{alSym("and"), alSym("rev"), 56}, 0},
														[]any{alSym("ret"), -1},
													},
												},
											},
										},
									},
								},
							},
						},
					},
				},
				[]any{alSym("ret"), 1},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_ctrl_alloc",
			nil,
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("lk"), alSym("i64"), []any{alSym("sym-addr"), "acr_ctrl_fl_lock"}},
					[]any{alSym("fl"), alSym("i64"), []any{alSym("sym-addr"), "acr_ctrl_fl_head"}},
					[]any{alSym("n"), alSym("i64"), 0},
				},
				[]any{alSym("call-void"), "rt_spin_lock", alSym("lk")},
				[]any{
					alSym("set!"),
					alSym("n"),
					[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("fl")}, 0},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("n"), 0},
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), alSym("fl")},
						0,
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("n")}, 0},
					},
				},
				[]any{alSym("call-void"), "rt_spin_unlock", alSym("lk")},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("n"), 0},
					[]any{alSym("set!"), alSym("n"), []any{alSym("call"), "rt_perm_alloc_try", 64}},
				},
				[]any{alSym("ret"), alSym("n")},
			},
		},
	}
}

// Emit control job release and the control worker thread.
// local
func xaAcrReactorNodeCtrlWorkerRoutines() any {
	return []any{[]any{
		alSym("routine"),
		"rt_acr_ctrl_free",
		[]any{[]any{alSym("job"), alSym("i64")}},
		alSym("->"),
		nil,
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{alSym("if"), []any{alSym("=="), alSym("job"), 0}, []any{alSym("ret")}},
		[]any{
			alSym("let"),
			[]any{
				[]any{alSym("lk"), alSym("i64"), []any{alSym("sym-addr"), "acr_ctrl_fl_lock"}},
				[]any{alSym("fl"), alSym("i64"), []any{alSym("sym-addr"), "acr_ctrl_fl_head"}},
			},
			[]any{alSym("call-void"), "rt_spin_lock", alSym("lk")},
			[]any{
				alSym("store"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), alSym("job")},
				0,
				[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("fl")}, 0},
			},
			[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("fl")}, 0, alSym("job")},
			[]any{alSym("call-void"), "rt_spin_unlock", alSym("lk")},
		},
	}, []any{alSym("routine"), "rt_acr_ctrl_worker_entry", []any{[]any{alSym("unused"), alSym("i64")}}, alSym("->"), nil, []any{alSym("attrs"), alSym("noguard")}, []any{
		alSym("let"),
		[]any{
			[]any{alSym("qlk"), alSym("i64"), []any{alSym("sym-addr"), "acr_ctrl_q_lock"}},
			[]any{alSym("qhd"), alSym("i64"), []any{alSym("sym-addr"), "acr_ctrl_q_head"}},
			[]any{alSym("qtl"), alSym("i64"), []any{alSym("sym-addr"), "acr_ctrl_q_tail"}},
			[]any{alSym("qft"), alSym("i64"), []any{alSym("sym-addr"), "acr_ctrl_q_futex"}},
			[]any{alSym("qln"), alSym("i64"), []any{alSym("sym-addr"), "acr_ctrl_q_len"}},
			[]any{alSym("fbuf"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 48}}},
		},
		[]any{
			alSym("while"),
			[]any{alSym("=="), 1, 1},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("job"), alSym("i64"), 0}, []any{alSym("seq"), alSym("i64"), 0}},
				[]any{alSym("call-void"), "rt_spin_lock", alSym("qlk")},
				[]any{
					alSym("set!"),
					alSym("job"),
					[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("qhd")}, 0},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("job"), 0},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("nxt"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 0},
							},
						},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 0, 0},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("qhd")}, 0, alSym("nxt")},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("nxt"), 0},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("qtl")}, 0, 0},
						},
						[]any{alSym("xadd"), alSym("i64"), []any{alSym("i64->ptr"), alSym("qln")}, 0, -1},
					},
					[]any{
						alSym("set!"),
						alSym("seq"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("qft")}, 0},
					},
				},
				[]any{alSym("call-void"), "rt_spin_unlock", alSym("qlk")},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("job"), 0},
					[]any{
						alSym("progn"),
						[]any{
							alSym("impl"),
							[]any{
								alSym("acr-lib"),
								[]any{
									alSym("if"),
									[]any{
										alSym("!="),
										[]any{
											alSym("load-acq"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_lib_stopping"}},
											0,
										},
										0,
									},
									[]any{alSym("break")},
								},
							},
						},
						[]any{alSym("sys-void"), alSym("futex"), alSym("qft"), 128, alSym("seq"), 0, 0, 0},
						[]any{alSym("continue")},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("jp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("job")}},
						[]any{alSym("kind"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("jp"), 8}},
						[]any{alSym("a0"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("jp"), 16}},
						[]any{alSym("a1"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("jp"), 24}},
						[]any{alSym("a2"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("jp"), 32}},
						[]any{alSym("a3"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("jp"), 40}},
						[]any{alSym("a4"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("jp"), 48}},
						[]any{alSym("a5"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("jp"), 56}},
					},
					[]any{alSym("call-void"), "rt_acr_ctrl_free", alSym("job")},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("kind"), 1},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("now"), alSym("i64"), []any{alSym("call"), "rt_acr_now_ns"}}},
							[]any{
								alSym("if"),
								[]any{alSym("and"), []any{alSym("!="), alSym("a0"), 0}, []any{alSym(">="), alSym("now"), 0}},
								[]any{
									alSym("let"),
									[]any{[]any{alSym("dl"), alSym("i64"), []any{alSym("+"), alSym("now"), 250000000}}},
									[]any{
										alSym("store"),
										alSym("i32"),
										[]any{alSym("i64->ptr"), alSym("fbuf")},
										0,
										[]any{alSym("trunc"), alSym("i32"), 2147483650},
									},
									[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("fbuf")}, 4, alSym("a1")},
									[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("fbuf")}, 12, alSym("a2")},
									[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("fbuf")}, 20, alSym("a3")},
									[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("fbuf")}, 28, alSym("a4")},
									[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("fbuf")}, 36, 0},
									[]any{alSym("call-void"), "rt_spin_lock", alSym("a0")},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("cfd"),
												alSym("i64"),
												[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("a0")}, 8},
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym(">="), alSym("cfd"), 0},
											[]any{
												alSym("if"),
												[]any{
													alSym("<="),
													[]any{alSym("call"), "rt_acr_ctrl_write_exact", alSym("cfd"), alSym("fbuf"), 44, alSym("dl")},
													0,
												},
												[]any{alSym("sys-void"), alSym("shutdown"), alSym("cfd"), 2},
											},
										},
									},
									[]any{alSym("call-void"), "rt_spin_unlock", alSym("a0")},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("a0"), 0},
								[]any{alSym("call-void"), "rt_acr_conn_release", alSym("a0")},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("kind"), 2},
						[]any{
							alSym("let"),
							[]any{
								[]any{alSym("peer"), alSym("i64"), []any{alSym("call"), "rt_w2p_peer_lookup", alSym("a0")}},
								[]any{alSym("now"), alSym("i64"), []any{alSym("call"), "rt_acr_now_ns"}},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym("!="), alSym("peer"), 0},
									[]any{alSym(">="), alSym("now"), 0},
									[]any{
										alSym("=="),
										[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("peer")}, 32},
										alSym("a5"),
									},
									[]any{
										alSym(">="),
										[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("peer")}, 8},
										0,
									},
								},
								[]any{
									alSym("let"),
									[]any{[]any{alSym("dl"), alSym("i64"), []any{alSym("+"), alSym("now"), 250000000}}},
									[]any{
										alSym("store"),
										alSym("i32"),
										[]any{alSym("i64->ptr"), alSym("fbuf")},
										0,
										[]any{alSym("trunc"), alSym("i32"), 2147483651},
									},
									[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("fbuf")}, 4, alSym("a1")},
									[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("fbuf")}, 12, alSym("a4")},
									[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("fbuf")}, 20, alSym("a2")},
									[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("fbuf")}, 28, alSym("a3")},
									[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("fbuf")}, 36, 0},
									[]any{
										alSym("if"),
										[]any{alSym("=="), []any{alSym("call"), "rt_acr_node_lock_peer", alSym("peer"), alSym("dl")}, 0},
										[]any{
											alSym("let"),
											[]any{
												[]any{
													alSym("pfd"),
													alSym("i64"),
													[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("peer")}, 8},
												},
												[]any{
													alSym("pgen"),
													alSym("i64"),
													[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("peer")}, 32},
												},
												[]any{alSym("dropped"), alSym("i64"), 0},
											},
											[]any{
												alSym("if"),
												[]any{
													alSym("and"),
													[]any{alSym(">="), alSym("pfd"), 0},
													[]any{alSym("=="), alSym("pgen"), alSym("a5")},
												},
												[]any{
													alSym("if"),
													[]any{
														alSym("<"),
														[]any{alSym("call"), "rt_acr_ctrl_write_exact", alSym("pfd"), alSym("fbuf"), 44, alSym("dl")},
														0,
													},
													[]any{
														alSym("progn"),
														[]any{alSym("call-void"), "rt_acr_node_drop_fd_locked", alSym("peer"), alSym("pfd")},
														[]any{alSym("set!"), alSym("dropped"), 1},
													},
												},
											},
											[]any{alSym("call-void"), "rt_spin_unlock", []any{alSym("+"), alSym("peer"), 16}},
											[]any{
												alSym("if"),
												[]any{alSym("!="), alSym("dropped"), 0},
												[]any{alSym("call-void"), "rt_acr_rmon_flush_node_gen", alSym("a0"), alSym("a5")},
											},
										},
									},
								},
							},
						},
					},
				},
			},
		},
	}}}
}

// Emit control worker startup, job submission and async down/demonitor sends.
// local
func xaAcrReactorNodeCtrlSubmitRoutines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_ctrl_ensure",
			nil,
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{
					alSym("!="),
					[]any{
						alSym("load-acq"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_ctrl_inited"}},
						0,
					},
					0,
				},
				[]any{alSym("ret")},
			},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("lk"), alSym("i64"), []any{alSym("sym-addr"), "acr_ctrl_init_lock"}}},
				[]any{alSym("call-void"), "rt_spin_lock", alSym("lk")},
				[]any{
					alSym("if"),
					[]any{
						alSym("!="),
						[]any{
							alSym("load-acq"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_ctrl_inited"}},
							0,
						},
						0,
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_spin_unlock", alSym("lk")},
						[]any{alSym("ret")},
					},
				},
				[]any{
					alSym("impl"),
					[]any{
						alSym("apple"),
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("tc"),
									alSym("i64"),
									[]any{alSym("call"), "rt_w2p_alloc_thread_tc", 0, 3, 0, 0, 0, 0, 0},
								},
								[]any{alSym("tid_out"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 8}}},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("tc"), 0},
								[]any{
									alSym("progn"),
									[]any{alSym("call-void"), "rt_spin_unlock", alSym("lk")},
									[]any{alSym("ret")},
								},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("<"),
									[]any{
										alSym("call"),
										"rt_pal_thread_spawn_tc",
										[]any{alSym("sym-addr"), "rt_acr_ctrl_worker_entry"},
										0,
										alSym("tc"),
										alSym("tid_out"),
									},
									0,
								},
								[]any{
									alSym("progn"),
									[]any{alSym("sys-void"), alSym("munmap"), alSym("tc"), 131072},
									[]any{alSym("call-void"), "rt_spin_unlock", alSym("lk")},
									[]any{alSym("ret")},
								},
							},
						},
					},
					[]any{
						alSym("android"),
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("tc"),
									alSym("i64"),
									[]any{alSym("call"), "rt_w2p_alloc_thread_tc", 0, 3, 0, 0, 0, 0, 0},
								},
								[]any{alSym("tid_out"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 8}}},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("tc"), 0},
								[]any{
									alSym("progn"),
									[]any{alSym("call-void"), "rt_spin_unlock", alSym("lk")},
									[]any{alSym("ret")},
								},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("<"),
									[]any{
										alSym("call"),
										"rt_pal_thread_spawn_tc",
										[]any{alSym("sym-addr"), "rt_acr_ctrl_worker_entry"},
										0,
										alSym("tc"),
										alSym("tid_out"),
									},
									0,
								},
								[]any{
									alSym("progn"),
									[]any{alSym("sys-void"), alSym("munmap"), alSym("tc"), 131072},
									[]any{alSym("call-void"), "rt_spin_unlock", alSym("lk")},
									[]any{alSym("ret")},
								},
							},
						},
					},
					[]any{
						alSym("portable"),
						[]any{
							alSym("let"),
							[]any{[]any{alSym("stk"), alSym("i64"), []any{alSym("sys"), alSym("mmap"), 0, 524288, 3, 34, -1, 0}}},
							[]any{
								alSym("if"),
								[]any{alSym("or"), []any{alSym("<="), alSym("stk"), 0}, []any{alSym("u>"), alSym("stk"), -4096}},
								[]any{
									alSym("progn"),
									[]any{alSym("call-void"), "rt_spin_unlock", alSym("lk")},
									[]any{alSym("ret")},
								},
							},
							[]any{alSym("sys-void"), alSym("mprotect"), alSym("stk"), 4096, 0},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("tc"),
										alSym("i64"),
										[]any{
											alSym("call"),
											"rt_w2p_alloc_thread_tc",
											0,
											3,
											0,
											[]any{alSym("+"), alSym("stk"), 65536},
											0,
											0,
											0,
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("tc"), 0},
									[]any{
										alSym("progn"),
										[]any{alSym("sys-void"), alSym("munmap"), alSym("stk"), 524288},
										[]any{alSym("call-void"), "rt_spin_unlock", alSym("lk")},
										[]any{alSym("ret")},
									},
								},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("tid"),
											alSym("i64"),
											[]any{
												alSym("call"),
												"rt_clone_thread",
												[]any{alSym("sym-addr"), "rt_acr_ctrl_worker_entry"},
												0,
												[]any{alSym("+"), alSym("stk"), 524272},
												alSym("tc"),
											},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("<"), alSym("tid"), 0},
										[]any{
											alSym("progn"),
											[]any{alSym("sys-void"), alSym("munmap"), alSym("tc"), 131072},
											[]any{alSym("sys-void"), alSym("munmap"), alSym("stk"), 524288},
											[]any{alSym("call-void"), "rt_spin_unlock", alSym("lk")},
											[]any{alSym("ret")},
										},
									},
								},
							},
						},
					},
				},
				[]any{
					alSym("store-rel"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_ctrl_inited"}},
					0,
					1,
				},
				[]any{alSym("call-void"), "rt_spin_unlock", alSym("lk")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_ctrl_submit",
			[]any{[]any{alSym("job"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("if"), []any{alSym("=="), alSym("job"), 0}, []any{alSym("ret"), 0}},
			[]any{alSym("call-void"), "rt_acr_ctrl_ensure"},
			[]any{
				alSym("if"),
				[]any{
					alSym("=="),
					[]any{
						alSym("load-acq"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_ctrl_inited"}},
						0,
					},
					0,
				},
				[]any{alSym("ret"), 0},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("qlk"), alSym("i64"), []any{alSym("sym-addr"), "acr_ctrl_q_lock"}},
					[]any{alSym("qhd"), alSym("i64"), []any{alSym("sym-addr"), "acr_ctrl_q_head"}},
					[]any{alSym("qtl"), alSym("i64"), []any{alSym("sym-addr"), "acr_ctrl_q_tail"}},
					[]any{alSym("qft"), alSym("i64"), []any{alSym("sym-addr"), "acr_ctrl_q_futex"}},
					[]any{alSym("qln"), alSym("i64"), []any{alSym("sym-addr"), "acr_ctrl_q_len"}},
				},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("job")}, 0, 0},
				[]any{alSym("call-void"), "rt_spin_lock", alSym("qlk")},
				[]any{
					alSym("if"),
					[]any{
						alSym(">="),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("qln")}, 0},
						16384,
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_spin_unlock", alSym("qlk")},
						[]any{alSym("ret"), 0},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("tl"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("qtl")}, 0},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("tl"), 0},
						[]any{
							alSym("progn"),
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("qhd")}, 0, alSym("job")},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("qtl")}, 0, alSym("job")},
						},
						[]any{
							alSym("progn"),
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tl")}, 0, alSym("job")},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("qtl")}, 0, alSym("job")},
						},
					},
				},
				[]any{alSym("xadd"), alSym("i64"), []any{alSym("i64->ptr"), alSym("qln")}, 0, 1},
				[]any{alSym("xadd"), alSym("i64"), []any{alSym("i64->ptr"), alSym("qft")}, 0, 1},
				[]any{alSym("call-void"), "rt_spin_unlock", alSym("qlk")},
				[]any{alSym("sys-void"), alSym("futex"), alSym("qft"), 129, 1, 0, 0, 0},
				[]any{alSym("ret"), 1},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_node_send_down_async",
			[]any{
				[]any{alSym("conn"), alSym("i64")},
				[]any{alSym("remote_pid"), alSym("i64")},
				[]any{alSym("watcher_lid"), alSym("i64")},
				[]any{alSym("ref"), alSym("i64")},
				[]any{alSym("reason_code"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("job"), alSym("i64"), []any{alSym("call"), "rt_acr_ctrl_alloc"}}},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("job"), 0},
					[]any{
						alSym("progn"),
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("conn"), 0},
							[]any{alSym("call-void"), "rt_acr_conn_release", alSym("conn")},
						},
						[]any{alSym("ret")},
					},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("jp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("job")}}},
					[]any{alSym("store"), alSym("i64"), alSym("jp"), 8, 1},
					[]any{alSym("store"), alSym("i64"), alSym("jp"), 16, alSym("conn")},
					[]any{alSym("store"), alSym("i64"), alSym("jp"), 24, alSym("remote_pid")},
					[]any{alSym("store"), alSym("i64"), alSym("jp"), 32, alSym("watcher_lid")},
					[]any{alSym("store"), alSym("i64"), alSym("jp"), 40, alSym("ref")},
					[]any{alSym("store"), alSym("i64"), alSym("jp"), 48, alSym("reason_code")},
					[]any{alSym("store"), alSym("i64"), alSym("jp"), 56, 0},
					[]any{
						alSym("if"),
						[]any{alSym("=="), []any{alSym("call"), "rt_acr_ctrl_submit", alSym("job")}, 0},
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_acr_ctrl_free", alSym("job")},
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("conn"), 0},
								[]any{alSym("call-void"), "rt_acr_conn_release", alSym("conn")},
							},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_node_send_demon_async",
			[]any{
				[]any{alSym("raw_pid"), alSym("i64")},
				[]any{alSym("dst_node"), alSym("i64")},
				[]any{alSym("watcher_node"), alSym("i64")},
				[]any{alSym("watcher_lid"), alSym("i64")},
				[]any{alSym("ref"), alSym("i64")},
				[]any{alSym("conn_gen"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("job"), alSym("i64"), []any{alSym("call"), "rt_acr_ctrl_alloc"}}},
				[]any{alSym("if"), []any{alSym("=="), alSym("job"), 0}, []any{alSym("ret")}},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("jp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("job")}}},
					[]any{alSym("store"), alSym("i64"), alSym("jp"), 8, 2},
					[]any{alSym("store"), alSym("i64"), alSym("jp"), 16, alSym("dst_node")},
					[]any{alSym("store"), alSym("i64"), alSym("jp"), 24, alSym("raw_pid")},
					[]any{alSym("store"), alSym("i64"), alSym("jp"), 32, alSym("watcher_lid")},
					[]any{alSym("store"), alSym("i64"), alSym("jp"), 40, alSym("ref")},
					[]any{alSym("store"), alSym("i64"), alSym("jp"), 48, alSym("watcher_node")},
					[]any{alSym("store"), alSym("i64"), alSym("jp"), 56, alSym("conn_gen")},
					[]any{
						alSym("if"),
						[]any{alSym("=="), []any{alSym("call"), "rt_acr_ctrl_submit", alSym("job")}, 0},
						[]any{alSym("call-void"), "rt_acr_ctrl_free", alSym("job")},
					},
				},
			},
		},
	}
}

// Emit the peer watch loop and frame header reads.
// local
func xaAcrReactorNodeWatchRoutines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_peer_watch_read_hdr",
			[]any{
				[]any{alSym("fd"), alSym("i64")},
				[]any{alSym("buf"), alSym("i64")},
				[]any{alSym("peer"), alSym("i64")},
				[]any{alSym("my_gen"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("off"), alSym("i64"), 0},
					[]any{alSym("dl"), alSym("i64"), 0},
					[]any{alSym("pfd_i"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 8}}},
					[]any{alSym("ts_i"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 16}}},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("off"), 12},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("rc"),
								alSym("i64"),
								[]any{
									alSym("sys"),
									alSym("recvfrom"),
									alSym("fd"),
									[]any{alSym("+"), alSym("buf"), alSym("off")},
									[]any{alSym("-"), 12, alSym("off")},
									64,
									0,
									0,
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym(">"), alSym("rc"), 0},
							[]any{
								alSym("progn"),
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("off"), 0},
									[]any{
										alSym("let"),
										[]any{[]any{alSym("now0"), alSym("i64"), []any{alSym("call"), "rt_acr_now_ns"}}},
										[]any{alSym("if"), []any{alSym("<"), alSym("now0"), 0}, []any{alSym("ret"), 0}},
										[]any{alSym("set!"), alSym("dl"), []any{alSym("+"), alSym("now0"), 5000000000}},
									},
								},
								[]any{alSym("set!"), alSym("off"), []any{alSym("+"), alSym("off"), alSym("rc")}},
							},
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("rc"), -4},
								[]any{
									alSym("progn"),
									[]any{
										alSym("if"),
										[]any{alSym("or"), []any{alSym("=="), alSym("rc"), 0}, []any{alSym("!="), alSym("rc"), -11}},
										[]any{alSym("ret"), 0},
									},
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("off"), 0},
										[]any{
											alSym("progn"),
											[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ts_i")}, 0, 5},
											[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ts_i")}, 8, 0},
										},
										[]any{
											alSym("let"),
											[]any{[]any{alSym("now"), alSym("i64"), []any{alSym("call"), "rt_acr_now_ns"}}},
											[]any{
												alSym("if"),
												[]any{
													alSym("or"),
													[]any{alSym("<"), alSym("now"), 0},
													[]any{alSym(">="), alSym("now"), alSym("dl")},
												},
												[]any{alSym("ret"), 0},
											},
											[]any{
												alSym("let"),
												[]any{[]any{alSym("rem"), alSym("i64"), []any{alSym("-"), alSym("dl"), alSym("now")}}},
												[]any{
													alSym("store"),
													alSym("i64"),
													[]any{alSym("i64->ptr"), alSym("ts_i")},
													0,
													[]any{alSym("udiv"), alSym("rem"), 1000000000},
												},
												[]any{
													alSym("store"),
													alSym("i64"),
													[]any{alSym("i64->ptr"), alSym("ts_i")},
													8,
													[]any{alSym("urem"), alSym("rem"), 1000000000},
												},
											},
										},
									},
									[]any{
										alSym("store"),
										alSym("i32"),
										[]any{alSym("i64->ptr"), alSym("pfd_i")},
										0,
										[]any{alSym("trunc"), alSym("i32"), alSym("fd")},
									},
									[]any{
										alSym("store"),
										alSym("i16"),
										[]any{alSym("i64->ptr"), alSym("pfd_i")},
										4,
										[]any{alSym("trunc"), alSym("i16"), 1},
									},
									[]any{
										alSym("store"),
										alSym("i16"),
										[]any{alSym("i64->ptr"), alSym("pfd_i")},
										6,
										[]any{alSym("trunc"), alSym("i16"), 0},
									},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("prc"),
												alSym("i64"),
												[]any{alSym("sys"), alSym("ppoll"), alSym("pfd_i"), 1, alSym("ts_i"), 0, 8},
											},
										},
										[]any{alSym("if"), []any{alSym("=="), alSym("prc"), -4}, []any{alSym("continue")}},
										[]any{alSym("if"), []any{alSym("<"), alSym("prc"), 0}, []any{alSym("ret"), 0}},
										[]any{
											alSym("if"),
											[]any{alSym("=="), alSym("prc"), 0},
											[]any{
												alSym("if"),
												[]any{alSym("!="), alSym("off"), 0},
												[]any{alSym("ret"), 0},
												[]any{
													alSym("if"),
													[]any{
														alSym("or"),
														[]any{
															alSym("!="),
															[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("peer")}, 8},
															alSym("fd"),
														},
														[]any{
															alSym("!="),
															[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("peer")}, 32},
															alSym("my_gen"),
														},
													},
													[]any{alSym("ret"), 0},
												},
											},
										},
									},
								},
							},
						},
					},
				},
				[]any{alSym("ret"), 1},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_peer_watch_loop",
			[]any{[]any{alSym("ctx"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("impl"),
				[]any{alSym("acr-lib"), []any{alSym("call-void"), "rt_acr_lib_thr_forget"}},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("my_fd"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ctx")}, 0},
					},
					[]any{
						alSym("peer"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ctx")}, 8},
					},
					[]any{
						alSym("peer_nid"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ctx")}, 24},
					},
					[]any{
						alSym("my_gen"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ctx")}, 32},
					},
					[]any{alSym("hdr_i"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 16}}},
					[]any{alSym("body_i"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 32}}},
				},
				[]any{alSym("call-void"), "rt_acr_conn_release", alSym("ctx")},
				[]any{
					alSym("while"),
					[]any{alSym("=="), 1, 1},
					[]any{
						alSym("if"),
						[]any{
							alSym("=="),
							[]any{
								alSym("call"),
								"rt_acr_peer_watch_read_hdr",
								alSym("my_fd"),
								alSym("hdr_i"),
								alSym("peer"),
								alSym("my_gen"),
							},
							0,
						},
						[]any{alSym("break")},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("hp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("hdr_i")}},
							[]any{
								alSym("tag"),
								alSym("i64"),
								[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("hp"), 0}},
							},
							[]any{alSym("rpid"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("hp"), 4}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("tag"), 2147483650},
							[]any{
								alSym("progn"),
								[]any{
									alSym("if"),
									[]any{
										alSym("=="),
										[]any{
											alSym("call"),
											"rt_acr_node_read_exact_dl",
											alSym("my_fd"),
											alSym("body_i"),
											32,
											5000000000,
										},
										0,
									},
									[]any{alSym("break")},
								},
								[]any{
									alSym("let*"),
									[]any{
										[]any{alSym("bp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("body_i")}},
										[]any{alSym("ref"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("bp"), 8}},
										[]any{alSym("reason"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("bp"), 16}},
									},
									[]any{
										alSym("call-void"),
										"rt_acr_rmon_handle_down",
										alSym("peer_nid"),
										alSym("my_gen"),
										alSym("ref"),
										alSym("rpid"),
										alSym("reason"),
									},
								},
							},
							[]any{alSym("break")},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{
							alSym("=="),
							[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("peer")}, 8},
							alSym("my_fd"),
						},
						[]any{
							alSym("=="),
							[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("peer")}, 32},
							alSym("my_gen"),
						},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("locked"), alSym("i64"), 0}},
						[]any{
							alSym("while"),
							[]any{alSym("=="), alSym("locked"), 0},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("now"), alSym("i64"), []any{alSym("call"), "rt_acr_now_ns"}}},
								[]any{
									alSym("if"),
									[]any{
										alSym("=="),
										[]any{
											alSym("call"),
											"rt_acr_node_lock_peer",
											alSym("peer"),
											[]any{
												alSym("if"),
												[]any{alSym("<"), alSym("now"), 0},
												1,
												[]any{alSym("+"), alSym("now"), 1000000000},
											},
										},
										0,
									},
									[]any{alSym("set!"), alSym("locked"), 1},
									[]any{
										alSym("if"),
										[]any{
											alSym("or"),
											[]any{
												alSym("!="),
												[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("peer")}, 8},
												alSym("my_fd"),
											},
											[]any{
												alSym("!="),
												[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("peer")}, 32},
												alSym("my_gen"),
											},
										},
										[]any{alSym("break")},
									},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("locked"), 0},
							[]any{
								alSym("progn"),
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{
											alSym("=="),
											[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("peer")}, 8},
											alSym("my_fd"),
										},
										[]any{
											alSym("=="),
											[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("peer")}, 32},
											alSym("my_gen"),
										},
									},
									[]any{
										alSym("progn"),
										[]any{alSym("call-void"), "rt_acr_reactor_del_fd", alSym("my_fd"), 0},
										[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("peer")}, 8, -1},
									},
								},
								[]any{alSym("call-void"), "rt_spin_unlock", []any{alSym("+"), alSym("peer"), 16}},
							},
						},
					},
				},
				[]any{alSym("sys-void"), alSym("close"), alSym("my_fd")},
				[]any{alSym("call-void"), "rt_acr_rmon_flush_node_gen", alSym("peer_nid"), alSym("my_gen")},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("tc"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}},
						[]any{
							alSym("sb"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tc")}, 584},
						},
						[]any{
							alSym("ssz"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tc")}, 592},
						},
						[]any{alSym("tid"), alSym("i64"), []any{alSym("sys"), alSym("gettid")}},
					},
					[]any{
						alSym("impl"),
						[]any{
							alSym("apple"),
							[]any{
								alSym("if"),
								[]any{alSym(">"), alSym("tid"), 0},
								[]any{
									alSym("call-void"),
									"rt_w2p_dead_push",
									alSym("sb"),
									alSym("ssz"),
									alSym("tc"),
									alSym("tid"),
								},
							},
						},
						[]any{
							alSym("android"),
							[]any{
								alSym("if"),
								[]any{alSym(">"), alSym("tid"), 0},
								[]any{
									alSym("call-void"),
									"rt_w2p_dead_push",
									alSym("sb"),
									alSym("ssz"),
									alSym("tc"),
									alSym("tid"),
								},
							},
						},
						[]any{
							alSym("portable"),
							[]any{
								alSym("if"),
								[]any{alSym("and"), []any{alSym("!="), alSym("sb"), 0}, []any{alSym(">"), alSym("tid"), 0}},
								[]any{
									alSym("call-void"),
									"rt_w2p_dead_push",
									alSym("sb"),
									alSym("ssz"),
									alSym("tc"),
									alSym("tid"),
								},
							},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_node_read_hdr",
			[]any{[]any{alSym("fd"), alSym("i64")}, []any{alSym("buf"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("off"), alSym("i64"), 0}, []any{alSym("rc"), alSym("i64"), 0}},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("off"), 12},
					[]any{
						alSym("set!"),
						alSym("rc"),
						[]any{
							alSym("sys"),
							alSym("read"),
							alSym("fd"),
							[]any{alSym("+"), alSym("buf"), alSym("off")},
							[]any{alSym("-"), 12, alSym("off")},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym(">"), alSym("rc"), 0},
						[]any{alSym("set!"), alSym("off"), []any{alSym("+"), alSym("off"), alSym("rc")}},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("!="), alSym("rc"), -4},
								[]any{alSym("or"), []any{alSym("!="), alSym("rc"), -11}, []any{alSym("!="), alSym("off"), 0}},
							},
							[]any{alSym("ret"), 0},
						},
					},
				},
				[]any{alSym("ret"), 1},
			},
		},
	}
}

// Emit the inbound monitor and demonitor control frame handlers, spliced into the frame loop's header scope.
// local
func xaAcrReactorNodeConnCtrlForms() any {
	return []any{
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("plen"), 2147483649},
			[]any{
				alSym("progn"),
				[]any{
					alSym("if"),
					[]any{
						alSym("=="),
						[]any{alSym("call"), "rt_acr_node_read_exact_dl", alSym("fd"), alSym("body_i"), 32, 5000000000},
						0,
					},
					[]any{alSym("break")},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("bp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("body_i")}},
						[]any{alSym("wn"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("bp"), 0}},
						[]any{alSym("wl"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("bp"), 8}},
						[]any{alSym("ref"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("bp"), 16}},
						[]any{alSym("dst_node"), alSym("i64"), []any{alSym("shr"), alSym("dst_pid"), 32}},
						[]any{alSym("dst_local"), alSym("i64"), []any{alSym("and"), alSym("dst_pid"), 4294967295}},
						[]any{
							alSym("my_node"),
							alSym("i64"),
							[]any{
								alSym("load-acq"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_node_id"}},
								0,
							},
						},
						[]any{
							alSym("cpn"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("conn")}, 24},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("<"), alSym("wn"), 0},
							[]any{alSym("u>"), alSym("wn"), 4294967295},
							[]any{alSym("<="), alSym("wl"), 0},
							[]any{alSym("<="), alSym("ref"), 0},
						},
						[]any{alSym("break")},
					},
					[]any{
						alSym("if"),
						[]any{alSym("<"), alSym("cpn"), 0},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("conn")}, 24, alSym("wn")},
						[]any{alSym("if"), []any{alSym("!="), alSym("cpn"), alSym("wn")}, []any{alSym("break")}},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("st"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("dst_node"), alSym("my_node")},
									[]any{
										alSym("call"),
										"rt_acr_rwatch_attach",
										alSym("dst_local"),
										alSym("dst_pid"),
										alSym("wn"),
										alSym("wl"),
										alSym("ref"),
										alSym("conn"),
									},
									0,
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("st"), 0},
							[]any{
								alSym("progn"),
								[]any{alSym("xadd"), alSym("i64"), []any{alSym("i64->ptr"), alSym("conn")}, 16, 1},
								[]any{
									alSym("call-void"),
									"rt_acr_node_send_down_async",
									alSym("conn"),
									alSym("dst_pid"),
									alSym("wl"),
									alSym("ref"),
									2,
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("<"), alSym("st"), 0},
								[]any{
									alSym("progn"),
									[]any{alSym("xadd"), alSym("i64"), []any{alSym("i64->ptr"), alSym("conn")}, 16, 1},
									[]any{
										alSym("call-void"),
										"rt_acr_node_send_down_async",
										alSym("conn"),
										alSym("dst_pid"),
										alSym("wl"),
										alSym("ref"),
										3,
									},
								},
							},
						},
					},
				},
				[]any{alSym("continue")},
			},
		},
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("plen"), 2147483651},
			[]any{
				alSym("progn"),
				[]any{
					alSym("if"),
					[]any{
						alSym("=="),
						[]any{alSym("call"), "rt_acr_node_read_exact_dl", alSym("fd"), alSym("body_i"), 32, 5000000000},
						0,
					},
					[]any{alSym("break")},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("bp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("body_i")}},
						[]any{alSym("wn"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("bp"), 0}},
						[]any{alSym("wl"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("bp"), 8}},
						[]any{alSym("ref"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("bp"), 16}},
						[]any{alSym("dst_local"), alSym("i64"), []any{alSym("and"), alSym("dst_pid"), 4294967295}},
						[]any{
							alSym("cpn"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("conn")}, 24},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("<"), alSym("wn"), 0},
							[]any{alSym("u>"), alSym("wn"), 4294967295},
							[]any{alSym("<="), alSym("wl"), 0},
							[]any{alSym("<="), alSym("ref"), 0},
						},
						[]any{alSym("break")},
					},
					[]any{
						alSym("if"),
						[]any{alSym(">="), alSym("cpn"), 0},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("cpn"), alSym("wn")},
							[]any{alSym("break")},
							[]any{
								alSym("call-void"),
								"rt_acr_rwatch_remove",
								alSym("conn"),
								alSym("dst_local"),
								alSym("wn"),
								alSym("wl"),
								alSym("ref"),
							},
						},
					},
				},
				[]any{alSym("continue")},
			},
		},
	}
}

// Emit the per-connection inbound frame loop.
// local
func xaAcrReactorNodeConnRoutines() any {
	return alQuasiquote(alList(alList(alSym("routine"), "rt_acr_node_conn_loop", alList(alList(alSym("fd"), alSym("i64"))), alSym("->"), nil, alList(alSym("attrs"), alSym("noguard")), alList(alSym("impl"), alList(alSym("acr-lib"), alList(alSym("call-void"), "rt_acr_lib_thr_forget"))), alList(alSym("let"), alList(alList(alSym("hs_ok"), alSym("i64"), 0), alList(alSym("tok"), alSym("i64"), 0), alList(alSym("claimed"), alSym("i64"), 0), alList(alSym("conn"), alSym("i64"), 0)), alList(alSym("if"), alList(alSym("u<"), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("sym-addr"), "rt_tcp_conn_cnt")), 0), 128), alList(alSym("set!"), alSym("hs_ok"), alList(alSym("call"), "rt_w2p_nsec_server_hs", alSym("fd")))), alList(alSym("if"), alList(alSym("!="), alSym("hs_ok"), 1), alList(alSym("call"), "rt_w2p_hs_rel", alSym("fd")), alList(alSym("progn"), alList(alSym("set!"), alSym("conn"), alList(alSym("call"), "rt_acr_conn_alloc")), alList(alSym("if"), alList(alSym("!="), alSym("conn"), 0), alList(alSym("progn"), alList(alSym("store-rel"), alSym("i64"), alList(alSym("i64->ptr"), alSym("conn")), 8, alSym("fd")), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("conn")), 24, -1), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("conn")), 32, 0), alList(alSym("set!"), alSym("tok"), alList(alSym("call"), "rt_w2p_cpend_claim")), alList(alSym("set!"), alSym("claimed"), 1), alList(alSym("let"), alList(alList(alSym("hdr_i"), alSym("i64"), alList(alSym("ptr->i64"), alList(alSym("alloca"), 16))), alList(alSym("body_i"), alSym("i64"), alList(alSym("ptr->i64"), alList(alSym("alloca"), 32))), alList(alSym("bgt_i"), alSym("i64"), alList(alSym("ptr->i64"), alList(alSym("alloca"), 24)))), alList(alSym("while"), alList(alSym("=="), 1, 1), alList(alSym("if"), alList(alSym("=="), alList(alSym("call"), "rt_acr_node_read_hdr", alSym("fd"), alSym("hdr_i")), 0), alList(alSym("break"))), alList(alSym("let*"), alList(alList(alSym("hp"), alSym("ptr"), alList(alSym("i64->ptr"), alSym("hdr_i"))), alList(alSym("plen"), alSym("i64"), alList(alSym("zext"), alSym("i64"), alList(alSym("load"), alSym("i32"), alSym("hp"), 0))), alList(alSym("dst_pid"), alSym("i64"), alList(alSym("load"), alSym("i64"), alSym("hp"), 4))), alUnquoteSplice(xaAcrReactorNodeConnCtrlForms()), alList(alSym("if"), alList(alSym("u>"), alSym("plen"), 16777216), alList(alSym("break"))), alList(alSym("if"), alList(alSym("=="), alList(alSym("call"), "rt_w2p_tcl_reserve", alSym("fd"), alSym("tok"), alSym("plen")), 0), alList(alSym("break"))), alList(alSym("let"), alList(alList(alSym("msg"), alSym("i64"), alList(alSym("call"), "rt_w2p_msg_alloc", alSym("plen")))), alList(alSym("if"), alList(alSym("=="), alSym("msg"), 0), alList(alSym("let*"), alList(alList(alSym("raw_ab"), alSym("i64"), alList(alSym("and"), alList(alSym("+"), alSym("plen"), 4119), -4096)), alList(alSym("nsz"), alSym("i64"), alList(alSym("if"), alList(alSym("=="), alList(alSym("arch-id")), 1), 16384, 4096)), alList(alSym("ab"), alSym("i64"), alList(alSym("if"), alList(alSym("<="), alSym("raw_ab"), alSym("nsz")), alSym("nsz"), alSym("raw_ab"))), alList(alSym("cidx"), alSym("i64"), alList(alSym("and"), alSym("tok"), 255)), alList(alSym("cgen0"), alSym("i64"), alList(alSym("shr"), alSym("tok"), 8))), alList(alSym("xadd"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("sym-addr"), "rt_remote_pend")), 0, alList(alSym("-"), 0, alSym("ab"))), alList(alSym("if"), alList(alSym("!="), alSym("cidx"), 0), alList(alSym("let"), alList(alList(alSym("csp"), alSym("ptr"), alList(alSym("i64->ptr"), alList(alSym("+"), alList(alSym("sym-addr"), "rt_conn_pend"), alList(alSym("shl"), alSym("cidx"), 3))))), alList(alSym("while"), alList(alSym("=="), 1, 1), alList(alSym("let*"), alList(alList(alSym("cur"), alSym("i64"), alList(alSym("load-acq"), alSym("i64"), alSym("csp"), 0)), alList(alSym("cg"), alSym("i64"), alList(alSym("and"), alList(alSym("shr"), alSym("cur"), 48), 8191)), alList(alSym("cnt"), alSym("i64"), alList(alSym("and"), alSym("cur"), 1099511627775))), alList(alSym("if"), alList(alSym("or"), alList(alSym("!="), alSym("cg"), alSym("cgen0")), alList(alSym("u<"), alSym("cnt"), alSym("ab"))), alList(alSym("break"))), alList(alSym("let-mv"), alList(alList(alSym("old"), alSym("i64")), alList(alSym("ok"), alSym("b1"))), alList(alSym("cas"), alSym("i64"), alSym("csp"), 0, alSym("cur"), alList(alSym("-"), alSym("cur"), alSym("ab"))), alList(alSym("if"), alSym("ok"), alList(alSym("break")))))))), alList(alSym("break")))), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("msg")), 16, alList(alSym("or"), alList(alSym("shl"), 1, 62), alList(alSym("shl"), 1, 61), alList(alSym("shl"), alSym("tok"), 32), alSym("plen"))), alList(alSym("if"), alList(alSym("and"), alList(alSym(">"), alSym("plen"), 0), alList(alSym("=="), alList(alSym("call"), "rt_w2p_read_exact", alSym("fd"), alList(alSym("+"), alSym("msg"), 24), alSym("plen")), 0)), alList(alSym("progn"), alList(alSym("call-void"), "rt_w2p_msg_free", alSym("msg")), alList(alSym("break")))), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("bgt_i")), 0, 1024), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("bgt_i")), 8, 262144), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("bgt_i")), 16, 65536), alList(alSym("let"), alList(alList(alSym("vend"), alSym("i64"), alList(alSym("call"), "rt_w2p_validate_wire", alList(alSym("+"), alSym("msg"), 24), alList(alSym("+"), alList(alSym("+"), alSym("msg"), 24), alSym("plen")), 0, alSym("bgt_i")))), alList(alSym("if"), alList(alSym("!="), alSym("vend"), alList(alSym("+"), alList(alSym("+"), alSym("msg"), 24), alSym("plen"))), alList(alSym("progn"), alList(alSym("call-void"), "rt_w2p_msg_free", alSym("msg")), alList(alSym("break"))))), alList(alSym("let"), alList(alList(alSym("dst_node"), alSym("i64"), alList(alSym("shr"), alSym("dst_pid"), 32)), alList(alSym("dst_local"), alSym("i64"), alList(alSym("and"), alSym("dst_pid"), 4294967295)), alList(alSym("my_node"), alSym("i64"), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("sym-addr"), "rt_node_id")), 0))), alList(alSym("if"), alList(alSym("=="), alSym("dst_node"), alSym("my_node")), alList(alSym("let"), alList(alList(alSym("act"), alSym("i64"), alList(alSym("call"), "rt_acr_tbl_lookup", alSym("dst_local")))), alList(alSym("if"), alList(alSym("!="), alSym("act"), 0), alList(alSym("let"), alList(alList(alSym("dres"), alSym("i64"), alList(alSym("call"), "rt_acr_deliver_msg", alSym("act"), alSym("msg"), 0)), alList(alSym("tries"), alSym("i64"), 0), alList(alSym("bts_i"), alSym("i64"), alList(alSym("ptr->i64"), alList(alSym("alloca"), 16)))), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("bts_i")), 0, 0), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("bts_i")), 8, 1000000), alList(alSym("while"), alList(alSym("and"), alList(alSym("=="), alSym("dres"), -1), alList(alSym("<"), alSym("tries"), 2000)), alList(alSym("sys-void"), alSym("nanosleep"), alSym("bts_i"), 0), alList(alSym("set!"), alSym("dres"), alList(alSym("call"), "rt_acr_deliver_msg", alSym("act"), alSym("msg"), 0)), alList(alSym("set!"), alSym("tries"), alList(alSym("+"), alSym("tries"), 1))), alList(alSym("call-void"), "rt_acr_desc_release", alSym("act")), alList(alSym("if"), alList(alSym("<="), alSym("dres"), 0), alList(alSym("progn"), alList(alSym("call-void"), "rt_w2p_msg_free", alSym("msg")), alList(alSym("if"), alList(alSym("=="), alSym("dres"), -1), alList(alSym("break")))))), alList(alSym("call-void"), "rt_w2p_msg_free", alSym("msg")))), alList(alSym("call-void"), "rt_w2p_msg_free", alSym("msg")))))))))))), alList(alSym("if"), alList(alSym("and"), alList(alSym("!="), alSym("claimed"), 0), alList(alSym("!="), alList(alSym("and"), alSym("tok"), 255), 0)), alList(alSym("let*"), alList(alList(alSym("idx"), alSym("i64"), alList(alSym("and"), alSym("tok"), 255)), alList(alSym("sp"), alSym("ptr"), alList(alSym("i64->ptr"), alList(alSym("+"), alList(alSym("sym-addr"), "rt_conn_pend"), alList(alSym("shl"), alSym("idx"), 3))))), alList(alSym("while"), alList(alSym("=="), 1, 1), alList(alSym("let"), alList(alList(alSym("cur"), alSym("i64"), alList(alSym("load-acq"), alSym("i64"), alSym("sp"), 0))), alList(alSym("let-mv"), alList(alList(alSym("old"), alSym("i64")), alList(alSym("ok"), alSym("b1"))), alList(alSym("cas"), alSym("i64"), alSym("sp"), 0, alSym("cur"), alList(alSym("and"), alSym("cur"), alList(alSym("xor"), -1, alList(alSym("shl"), 1, 62)))), alList(alSym("if"), alSym("ok"), alList(alSym("break")))))))), alList(alSym("if"), alList(alSym("=="), alSym("hs_ok"), 1), alList(alSym("xadd"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("sym-addr"), "rt_tcp_conn_cnt")), 0, -1)), alList(alSym("if"), alList(alSym("!="), alSym("conn"), 0), alList(alSym("progn"), alList(alSym("call-void"), "rt_acr_rwatch_purge_conn", alSym("conn")), alList(alSym("call-void"), "rt_acr_conn_close", alSym("conn")), alList(alSym("call-void"), "rt_acr_conn_release", alSym("conn"))), alList(alSym("sys-void"), alSym("close"), alSym("fd"))), alList(alSym("let*"), alList(alList(alSym("tc"), alSym("i64"), alList(alSym("tc-load"), alSym("base"))), alList(alSym("sb"), alSym("i64"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("tc")), 584)), alList(alSym("ssz"), alSym("i64"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("tc")), 592)), alList(alSym("tid"), alSym("i64"), alList(alSym("sys"), alSym("gettid")))), alList(alSym("impl"), alList(alSym("apple"), alList(alSym("if"), alList(alSym(">"), alSym("tid"), 0), alList(alSym("call-void"), "rt_w2p_dead_push", alSym("sb"), alSym("ssz"), alSym("tc"), alSym("tid")))), alList(alSym("android"), alList(alSym("if"), alList(alSym(">"), alSym("tid"), 0), alList(alSym("call-void"), "rt_w2p_dead_push", alSym("sb"), alSym("ssz"), alSym("tc"), alSym("tid")))), alList(alSym("portable"), alList(alSym("if"), alList(alSym("and"), alList(alSym("!="), alSym("sb"), 0), alList(alSym(">"), alSym("tid"), 0)), alList(alSym("call-void"), "rt_w2p_dead_push", alSym("sb"), alSym("ssz"), alSym("tc"), alSym("tid"))))))))))
}

// Emit the inbound accept loop.
// local
func xaAcrReactorNodeAcceptRoutines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_node_accept_loop",
			[]any{[]any{alSym("lfd"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("impl"),
				[]any{alSym("acr-lib"), []any{alSym("call-void"), "rt_acr_lib_thr_forget"}},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("one_i"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 4}}},
					[]any{alSym("ts_i"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 16}}},
				},
				[]any{
					alSym("store"),
					alSym("i32"),
					[]any{alSym("i64->ptr"), alSym("one_i")},
					0,
					[]any{alSym("trunc"), alSym("i32"), 1},
				},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ts_i")}, 0, 0},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ts_i")}, 8, 50000000},
				[]any{
					alSym("while"),
					[]any{alSym("=="), 1, 1},
					[]any{alSym("call-void"), "rt_w2p_reap_dead_threads"},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("cfd"),
								alSym("i64"),
								[]any{alSym("sys"), alSym("accept4"), alSym("lfd"), 0, 0, 524288},
							},
						},
						[]any{alSym("if"), []any{alSym("=="), alSym("cfd"), -4}, []any{alSym("continue")}},
						[]any{
							alSym("if"),
							[]any{alSym("<"), alSym("cfd"), 0},
							[]any{
								alSym("progn"),
								[]any{
									alSym("if"),
									[]any{
										alSym("or"),
										[]any{alSym("=="), alSym("cfd"), -9},
										[]any{alSym("=="), alSym("cfd"), -22},
										[]any{alSym("=="), alSym("cfd"), -88},
									},
									[]any{alSym("break")},
								},
								[]any{alSym("sys-void"), alSym("nanosleep"), alSym("ts_i"), 0},
								[]any{alSym("continue")},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), []any{alSym("call"), "rt_w2p_hs_reg", alSym("cfd")}, 0},
							[]any{
								alSym("progn"),
								[]any{alSym("sys-void"), alSym("close"), alSym("cfd")},
								[]any{alSym("continue")},
							},
						},
						[]any{alSym("sys-void"), alSym("setsockopt"), alSym("cfd"), 6, 1, alSym("one_i"), 4},
						[]any{
							alSym("impl"),
							[]any{
								alSym("apple"),
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("tc"),
											alSym("i64"),
											[]any{alSym("call"), "rt_w2p_alloc_thread_tc", 0, 3, 0, 0, 0, 0, 0},
										},
										[]any{alSym("tid_out"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 8}}},
									},
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("tc"), 0},
										[]any{
											alSym("progn"),
											[]any{alSym("call"), "rt_w2p_hs_rel", alSym("cfd")},
											[]any{alSym("sys-void"), alSym("close"), alSym("cfd")},
											[]any{alSym("continue")},
										},
									},
									[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tc")}, 584, 0},
									[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tc")}, 592, 0},
									[]any{
										alSym("if"),
										[]any{
											alSym("<"),
											[]any{
												alSym("call"),
												"rt_pal_thread_spawn_tc",
												[]any{alSym("sym-addr"), "rt_acr_node_conn_loop"},
												alSym("cfd"),
												alSym("tc"),
												alSym("tid_out"),
											},
											0,
										},
										[]any{
											alSym("progn"),
											[]any{alSym("sys-void"), alSym("munmap"), alSym("tc"), 131072},
											[]any{alSym("call"), "rt_w2p_hs_rel", alSym("cfd")},
											[]any{alSym("sys-void"), alSym("close"), alSym("cfd")},
										},
									},
								},
							},
							[]any{
								alSym("android"),
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("tc"),
											alSym("i64"),
											[]any{alSym("call"), "rt_w2p_alloc_thread_tc", 0, 3, 0, 0, 0, 0, 0},
										},
										[]any{alSym("tid_out"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 8}}},
									},
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("tc"), 0},
										[]any{
											alSym("progn"),
											[]any{alSym("call"), "rt_w2p_hs_rel", alSym("cfd")},
											[]any{alSym("sys-void"), alSym("close"), alSym("cfd")},
											[]any{alSym("continue")},
										},
									},
									[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tc")}, 584, 0},
									[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tc")}, 592, 0},
									[]any{
										alSym("if"),
										[]any{
											alSym("<"),
											[]any{
												alSym("call"),
												"rt_pal_thread_spawn_tc",
												[]any{alSym("sym-addr"), "rt_acr_node_conn_loop"},
												alSym("cfd"),
												alSym("tc"),
												alSym("tid_out"),
											},
											0,
										},
										[]any{
											alSym("progn"),
											[]any{alSym("sys-void"), alSym("munmap"), alSym("tc"), 131072},
											[]any{alSym("call"), "rt_w2p_hs_rel", alSym("cfd")},
											[]any{alSym("sys-void"), alSym("close"), alSym("cfd")},
										},
									},
								},
							},
							[]any{
								alSym("portable"),
								[]any{
									alSym("let"),
									[]any{[]any{alSym("stk"), alSym("i64"), []any{alSym("sys"), alSym("mmap"), 0, 2097152, 3, 34, -1, 0}}},
									[]any{
										alSym("if"),
										[]any{alSym("or"), []any{alSym("<="), alSym("stk"), 0}, []any{alSym("u>"), alSym("stk"), -4096}},
										[]any{
											alSym("progn"),
											[]any{alSym("call"), "rt_w2p_hs_rel", alSym("cfd")},
											[]any{alSym("sys-void"), alSym("close"), alSym("cfd")},
											[]any{alSym("continue")},
										},
									},
									[]any{alSym("sys-void"), alSym("mprotect"), alSym("stk"), 4096, 0},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("tc"),
												alSym("i64"),
												[]any{
													alSym("call"),
													"rt_w2p_alloc_thread_tc",
													0,
													3,
													0,
													[]any{alSym("+"), alSym("stk"), 131072},
													0,
													0,
													0,
												},
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym("=="), alSym("tc"), 0},
											[]any{
												alSym("progn"),
												[]any{alSym("sys-void"), alSym("munmap"), alSym("stk"), 2097152},
												[]any{alSym("call"), "rt_w2p_hs_rel", alSym("cfd")},
												[]any{alSym("sys-void"), alSym("close"), alSym("cfd")},
												[]any{alSym("continue")},
											},
										},
										[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tc")}, 584, alSym("stk")},
										[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tc")}, 592, 2097152},
										[]any{
											alSym("let"),
											[]any{
												[]any{
													alSym("tid"),
													alSym("i64"),
													[]any{
														alSym("call"),
														"rt_clone_thread",
														[]any{alSym("sym-addr"), "rt_acr_node_conn_loop"},
														alSym("cfd"),
														[]any{alSym("+"), alSym("stk"), 2097136},
														alSym("tc"),
													},
												},
											},
											[]any{
												alSym("if"),
												[]any{alSym("<"), alSym("tid"), 0},
												[]any{
													alSym("progn"),
													[]any{alSym("sys-void"), alSym("munmap"), alSym("tc"), 131072},
													[]any{alSym("sys-void"), alSym("munmap"), alSym("stk"), 2097152},
													[]any{alSym("call"), "rt_w2p_hs_rel", alSym("cfd")},
													[]any{alSym("sys-void"), alSym("close"), alSym("cfd")},
												},
											},
										},
									},
								},
							},
						},
					},
				},
			},
		},
	}
}

// Emit node-listen's Apple and Android impl arms, which start the accept loop on a libSystem or Bionic pthread.
// local
func xaAcrReactorNodeListenPthreadForms() any {
	return []any{
		[]any{
			alSym("apple"),
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("tc"),
						alSym("i64"),
						[]any{alSym("call"), "rt_w2p_alloc_thread_tc", 0, 3, 0, 0, 0, 0, 0},
					},
					[]any{alSym("tid_out"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 8}}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("tc"), 0},
					[]any{
						alSym("progn"),
						[]any{alSym("sys-void"), alSym("close"), alSym("fd")},
						[]any{
							alSym("store-rel"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_node_listen_claimed"}},
							0,
							0,
						},
						[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "acr_d_node_msg_clone_err"}},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("store-rel"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_node_id"}},
					0,
					alSym("ni"),
				},
				[]any{
					alSym("store-rel"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_listen_port"}},
					0,
					alSym("bport"),
				},
				[]any{
					alSym("store-rel"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_listen_fd"}},
					0,
					alSym("fd"),
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("<"),
						[]any{
							alSym("call"),
							"rt_pal_thread_spawn_tc",
							[]any{alSym("sym-addr"), "rt_acr_node_accept_loop"},
							alSym("fd"),
							alSym("tc"),
							alSym("tid_out"),
						},
						0,
					},
					[]any{
						alSym("progn"),
						[]any{
							alSym("store-rel"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_listen_fd"}},
							0,
							-1,
						},
						[]any{
							alSym("store-rel"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_listen_port"}},
							0,
							0,
						},
						[]any{
							alSym("store-rel"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_node_id"}},
							0,
							0,
						},
						[]any{alSym("sys-void"), alSym("munmap"), alSym("tc"), 131072},
						[]any{alSym("sys-void"), alSym("close"), alSym("fd")},
						[]any{
							alSym("store-rel"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_node_listen_claimed"}},
							0,
							0,
						},
						[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "acr_d_node_msg_clone_err"}},
						[]any{alSym("ret"), []any{nil}},
					},
				},
			},
			[]any{
				alSym("store-rel"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_node_listen_claimed"}},
				0,
				2,
			},
			[]any{alSym("ret"), []any{alSym("true")}},
		},
		[]any{
			alSym("android"),
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("tc"),
						alSym("i64"),
						[]any{alSym("call"), "rt_w2p_alloc_thread_tc", 0, 3, 0, 0, 0, 0, 0},
					},
					[]any{alSym("tid_out"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 8}}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("tc"), 0},
					[]any{
						alSym("progn"),
						[]any{alSym("sys-void"), alSym("close"), alSym("fd")},
						[]any{
							alSym("store-rel"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_node_listen_claimed"}},
							0,
							0,
						},
						[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "acr_d_node_msg_clone_err"}},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("store-rel"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_node_id"}},
					0,
					alSym("ni"),
				},
				[]any{
					alSym("store-rel"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_listen_port"}},
					0,
					alSym("bport"),
				},
				[]any{
					alSym("store-rel"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_listen_fd"}},
					0,
					alSym("fd"),
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("<"),
						[]any{
							alSym("call"),
							"rt_pal_thread_spawn_tc",
							[]any{alSym("sym-addr"), "rt_acr_node_accept_loop"},
							alSym("fd"),
							alSym("tc"),
							alSym("tid_out"),
						},
						0,
					},
					[]any{
						alSym("progn"),
						[]any{
							alSym("store-rel"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_listen_fd"}},
							0,
							-1,
						},
						[]any{
							alSym("store-rel"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_listen_port"}},
							0,
							0,
						},
						[]any{
							alSym("store-rel"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_node_id"}},
							0,
							0,
						},
						[]any{alSym("sys-void"), alSym("munmap"), alSym("tc"), 131072},
						[]any{alSym("sys-void"), alSym("close"), alSym("fd")},
						[]any{
							alSym("store-rel"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_node_listen_claimed"}},
							0,
							0,
						},
						[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "acr_d_node_msg_clone_err"}},
						[]any{alSym("ret"), []any{nil}},
					},
				},
			},
			[]any{
				alSym("store-rel"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_node_listen_claimed"}},
				0,
				2,
			},
			[]any{alSym("ret"), []any{alSym("true")}},
		},
	}
}

// Emit node-listen.
// local
func xaAcrReactorNodeListenRoutines() any {
	return alQuasiquote(alList(alList(alSym("routine"), "rt_acr_node_listen", alList(alList(alSym("node_id"), alSym("val")), alList(alSym("port"), alSym("val"))), alSym("->"), alList(alSym("val")), alList(alSym("call-void"), "rt_w1s_chk_cap", 8), alList(alSym("let"), alList(alList(alSym("wn"), alSym("i64"), alList(alSym("val->i64"), alSym("node_id"))), alList(alSym("wp"), alSym("i64"), alList(alSym("val->i64"), alSym("port")))), alList(alSym("if"), alList(alSym("or"), alList(alSym("!="), alList(alSym("and"), alSym("wn"), 7), 0), alList(alSym("!="), alList(alSym("and"), alSym("wp"), 7), 0)), alList(alSym("progn"), alList(alSym("call-void"), "rt_err_not_num"), alList(alSym("ret"), alList(nil)))), alList(alSym("let"), alList(alList(alSym("ni"), alSym("i64"), alList(alSym("sar"), alSym("wn"), 3)), alList(alSym("pi"), alSym("i64"), alList(alSym("sar"), alSym("wp"), 3))), alList(alSym("if"), alList(alSym("or"), alList(alSym("=="), alSym("ni"), 0), alList(alSym("=="), alSym("ni"), 4294967295)), alList(alSym("progn"), alList(alSym("call-void"), "rt_fatal_str", alList(alSym("data"), "acr_d_node_msg_id0")), alList(alSym("ret"), alList(nil)))), alList(alSym("if"), alList(alSym("or"), alList(alSym("<"), alSym("ni"), 0), alList(alSym("u>"), alSym("ni"), 4294967295), alList(alSym("<"), alSym("pi"), 0), alList(alSym(">"), alSym("pi"), 65535)), alList(alSym("progn"), alList(alSym("call-void"), "rt_prim_oob"), alList(alSym("ret"), alList(nil)))), alList(alSym("let-mv"), alList(alList(alSym("ck_p"), alSym("i64")), alList(alSym("ck_l"), alSym("i64"))), alList(alSym("call"), "rt_w2p_cookie_get"), alList(alSym("if"), alList(alSym("=="), alSym("ck_p"), 0), alList(alSym("progn"), alList(alSym("call-void"), "rt_fatal_str", alList(alSym("data"), "acr_d_node_msg_cookie")), alList(alSym("ret"), alList(nil))))), alList(alSym("let"), alList(alList(alSym("baddr"), alSym("i64"), alList(alSym("call"), "rt_w2p_bind_addr")), alList(alSym("claim_a"), alSym("i64"), alList(alSym("sym-addr"), "acr_node_listen_claimed")), alList(alSym("wts_i"), alSym("i64"), alList(alSym("ptr->i64"), alList(alSym("alloca"), 16))), alList(alSym("spins"), alSym("i64"), 0)), alList(alSym("call-void"), "rt_w2p_enter_multicore"), alList(alSym("call-void"), "rt_acr_ensure_sched"), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("wts_i")), 0, 0), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("wts_i")), 8, 100000), alList(alSym("while"), alList(alSym("=="), 1, 1), alList(alSym("let-mv"), alList(alList(alSym("old_c"), alSym("i64")), alList(alSym("claimed_ok"), alSym("b1"))), alList(alSym("cas"), alSym("i64"), alList(alSym("i64->ptr"), alSym("claim_a")), 0, 0, 1), alList(alSym("if"), alSym("claimed_ok"), alList(alSym("break"))), alList(alSym("if"), alList(alSym("=="), alSym("old_c"), 2), alList(alSym("let"), alList(alList(alSym("cur_nid"), alSym("i64"), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("sym-addr"), "rt_node_id")), 0)), alList(alSym("cur_port"), alSym("i64"), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("sym-addr"), "rt_listen_port")), 0))), alList(alSym("if"), alList(alSym("and"), alList(alSym("=="), alSym("ni"), alSym("cur_nid")), alList(alSym("or"), alList(alSym("=="), alSym("pi"), 0), alList(alSym("=="), alSym("pi"), alSym("cur_port")))), alList(alSym("ret"), alList(alSym("true"))), alList(alSym("progn"), alList(alSym("call-void"), "rt_fatal_str", alList(alSym("data"), "acr_d_node_msg_relisten")), alList(alSym("ret"), alList(nil)))))), alList(alSym("set!"), alSym("spins"), alList(alSym("+"), alSym("spins"), 1)), alList(alSym("if"), alList(alSym(">"), alSym("spins"), 100000), alList(alSym("progn"), alList(alSym("call-void"), "rt_fatal_str", alList(alSym("data"), "acr_d_node_msg_relisten")), alList(alSym("ret"), alList(nil)))), alList(alSym("sys-void"), alSym("nanosleep"), alSym("wts_i"), 0))), alList(alSym("let"), alList(alList(alSym("cur_nid"), alSym("i64"), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("sym-addr"), "rt_node_id")), 0)), alList(alSym("cur_lfd"), alSym("i64"), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("sym-addr"), "rt_listen_fd")), 0))), alList(alSym("if"), alList(alSym("or"), alList(alSym("and"), alList(alSym("!="), alSym("cur_nid"), 0), alList(alSym("!="), alSym("cur_nid"), alSym("ni"))), alList(alSym(">="), alSym("cur_lfd"), 0)), alList(alSym("progn"), alList(alSym("store-rel"), alSym("i64"), alList(alSym("i64->ptr"), alSym("claim_a")), 0, 0), alList(alSym("call-void"), "rt_fatal_str", alList(alSym("data"), "acr_d_node_msg_relisten")), alList(alSym("ret"), alList(nil))))), alList(alSym("let"), alList(alList(alSym("fd"), alSym("i64"), alList(alSym("sys"), alSym("socket"), 2, 524289, 0))), alList(alSym("if"), alList(alSym("<"), alSym("fd"), 0), alList(alSym("progn"), alList(alSym("store-rel"), alSym("i64"), alList(alSym("i64->ptr"), alSym("claim_a")), 0, 0), alList(alSym("call-void"), "rt_fatal_str", alList(alSym("data"), "acr_d_node_msg_net_err")), alList(alSym("ret"), alList(nil)))), alList(alSym("let"), alList(alList(alSym("one"), alSym("ptr"), alList(alSym("alloca"), 4)), alList(alSym("sa"), alSym("ptr"), alList(alSym("alloca"), 16)), alList(alSym("sa_out_i"), alSym("i64"), alList(alSym("ptr->i64"), alList(alSym("alloca"), 16))), alList(alSym("alen_i"), alSym("i64"), alList(alSym("ptr->i64"), alList(alSym("alloca"), 8))), alList(alSym("bport"), alSym("i64"), alSym("pi"))), alList(alSym("store"), alSym("i32"), alSym("one"), 0, alList(alSym("trunc"), alSym("i32"), 1)), alList(alSym("sys-void"), alSym("setsockopt"), alSym("fd"), 1, 2, alList(alSym("ptr->i64"), alSym("one")), 4), alList(alSym("memset"), alSym("sa"), alList(alSym("trunc"), alSym("i8"), 0), 16), alList(alSym("store"), alSym("i16"), alSym("sa"), 0, alList(alSym("trunc"), alSym("i16"), 2)), alList(alSym("store"), alSym("i8"), alSym("sa"), 2, alList(alSym("trunc"), alSym("i8"), alList(alSym("shr"), alSym("pi"), 8))), alList(alSym("store"), alSym("i8"), alSym("sa"), 3, alList(alSym("trunc"), alSym("i8"), alSym("pi"))), alList(alSym("store"), alSym("i32"), alSym("sa"), 4, alList(alSym("trunc"), alSym("i32"), alSym("baddr"))), alList(alSym("if"), alList(alSym("<"), alList(alSym("sys"), alSym("bind"), alSym("fd"), alList(alSym("ptr->i64"), alSym("sa")), 16), 0), alList(alSym("progn"), alList(alSym("sys-void"), alSym("close"), alSym("fd")), alList(alSym("store-rel"), alSym("i64"), alList(alSym("i64->ptr"), alSym("claim_a")), 0, 0), alList(alSym("call-void"), "rt_fatal_str", alList(alSym("data"), "acr_d_node_msg_bind_err")), alList(alSym("ret"), alList(nil)))), alList(alSym("if"), alList(alSym("<"), alList(alSym("sys"), alSym("listen"), alSym("fd"), 64), 0), alList(alSym("progn"), alList(alSym("sys-void"), alSym("close"), alSym("fd")), alList(alSym("store-rel"), alSym("i64"), alList(alSym("i64->ptr"), alSym("claim_a")), 0, 0), alList(alSym("call-void"), "rt_fatal_str", alList(alSym("data"), "acr_d_node_msg_bind_err")), alList(alSym("ret"), alList(nil)))), alList(alSym("memset"), alList(alSym("i64->ptr"), alSym("sa_out_i")), alList(alSym("trunc"), alSym("i8"), 0), 16), alList(alSym("store"), alSym("i32"), alList(alSym("i64->ptr"), alSym("alen_i")), 0, alList(alSym("trunc"), alSym("i32"), 16)), alList(alSym("if"), alList(alSym(">="), alList(alSym("call"), "rt_acr_sys_getsockname", alSym("fd"), alSym("sa_out_i"), alSym("alen_i")), 0), alList(alSym("set!"), alSym("bport"), alList(alSym("or"), alList(alSym("shl"), alList(alSym("zext"), alSym("i64"), alList(alSym("load"), alSym("i8"), alList(alSym("i64->ptr"), alSym("sa_out_i")), 2)), 8), alList(alSym("zext"), alSym("i64"), alList(alSym("load"), alSym("i8"), alList(alSym("i64->ptr"), alSym("sa_out_i")), 3))))), alList(alSym("impl"), alUnquoteSplice(xaAcrReactorNodeListenPthreadForms()), alList(alSym("portable"), alList(alSym("let"), alList(alList(alSym("stk"), alSym("i64"), alList(alSym("sys"), alSym("mmap"), 0, 2097152, 3, 34, -1, 0))), alList(alSym("if"), alList(alSym("or"), alList(alSym("<="), alSym("stk"), 0), alList(alSym("u>"), alSym("stk"), -4096)), alList(alSym("progn"), alList(alSym("sys-void"), alSym("close"), alSym("fd")), alList(alSym("store-rel"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("sym-addr"), "acr_node_listen_claimed")), 0, 0), alList(alSym("call-void"), "rt_fatal_str", alList(alSym("data"), "acr_d_node_msg_clone_err")), alList(alSym("ret"), alList(nil)))), alList(alSym("sys-void"), alSym("mprotect"), alSym("stk"), 4096, 0), alList(alSym("let"), alList(alList(alSym("tc"), alSym("i64"), alList(alSym("call"), "rt_w2p_alloc_thread_tc", 0, 3, 0, alList(alSym("+"), alSym("stk"), 131072), 0, 0, 0))), alList(alSym("if"), alList(alSym("=="), alSym("tc"), 0), alList(alSym("progn"), alList(alSym("sys-void"), alSym("munmap"), alSym("stk"), 2097152), alList(alSym("sys-void"), alSym("close"), alSym("fd")), alList(alSym("store-rel"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("sym-addr"), "acr_node_listen_claimed")), 0, 0), alList(alSym("call-void"), "rt_fatal_str", alList(alSym("data"), "acr_d_node_msg_clone_err")), alList(alSym("ret"), alList(nil)))), alList(alSym("store-rel"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("sym-addr"), "rt_node_id")), 0, alSym("ni")), alList(alSym("store-rel"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("sym-addr"), "rt_listen_port")), 0, alSym("bport")), alList(alSym("store-rel"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("sym-addr"), "rt_listen_fd")), 0, alSym("fd")), alList(alSym("let"), alList(alList(alSym("tid"), alSym("i64"), alList(alSym("call"), "rt_clone_thread", alList(alSym("sym-addr"), "rt_acr_node_accept_loop"), alSym("fd"), alList(alSym("+"), alSym("stk"), 2097136), alSym("tc")))), alList(alSym("if"), alList(alSym("<"), alSym("tid"), 0), alList(alSym("progn"), alList(alSym("store-rel"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("sym-addr"), "rt_listen_fd")), 0, -1), alList(alSym("store-rel"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("sym-addr"), "rt_listen_port")), 0, 0), alList(alSym("store-rel"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("sym-addr"), "rt_node_id")), 0, 0), alList(alSym("sys-void"), alSym("munmap"), alSym("tc"), 131072), alList(alSym("sys-void"), alSym("munmap"), alSym("stk"), 2097152), alList(alSym("sys-void"), alSym("close"), alSym("fd")), alList(alSym("store-rel"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("sym-addr"), "acr_node_listen_claimed")), 0, 0), alList(alSym("call-void"), "rt_fatal_str", alList(alSym("data"), "acr_d_node_msg_clone_err")), alList(alSym("ret"), alList(nil))))))), alList(alSym("store-rel"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("sym-addr"), "acr_node_listen_claimed")), 0, 2), alList(alSym("ret"), alList(alSym("true")))))))))))))
}

// Emit node-connect's Apple and Android impl arms, which publish the connection and start its watcher on a pthread.
// local
func xaAcrReactorNodeConnectPthreadForms() any {
	return []any{
		[]any{
			alSym("apple"),
			[]any{
				alSym("let"),
				[]any{[]any{alSym("ctx"), alSym("i64"), []any{alSym("call"), "rt_acr_conn_alloc"}}},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("ctx"), 0},
					[]any{
						alSym("progn"),
						[]any{alSym("sys-void"), alSym("close"), alSym("fd")},
						[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "acr_d_node_msg_clone_err"}},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("tc"),
							alSym("i64"),
							[]any{alSym("call"), "rt_w2p_alloc_thread_tc", 0, 3, 0, 0, 0, 0, 0},
						},
						[]any{alSym("tid_out"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 8}}},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("tc"), 0},
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_acr_conn_release", alSym("ctx")},
							[]any{alSym("sys-void"), alSym("close"), alSym("fd")},
							[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "acr_d_node_msg_clone_err"}},
							[]any{alSym("ret"), []any{nil}},
						},
					},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tc")}, 584, 0},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tc")}, 592, 0},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("now"), alSym("i64"), []any{alSym("call"), "rt_acr_now_ns"}}},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("<"), alSym("now"), 0},
								[]any{
									alSym("!="),
									[]any{
										alSym("call"),
										"rt_acr_node_lock_peer",
										alSym("peer"),
										[]any{alSym("+"), alSym("now"), 10000000000},
									},
									0,
								},
							},
							[]any{
								alSym("progn"),
								[]any{alSym("call-void"), "rt_acr_conn_release", alSym("ctx")},
								[]any{alSym("sys-void"), alSym("munmap"), alSym("tc"), 131072},
								[]any{alSym("sys-void"), alSym("close"), alSym("fd")},
								[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "acr_d_node_msg_net_err"}},
								[]any{alSym("ret"), []any{nil}},
							},
						},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("old_fd"),
								alSym("i64"),
								[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("peer")}, 8},
							},
							[]any{
								alSym("old_gen"),
								alSym("i64"),
								[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("peer")}, 32},
							},
							[]any{alSym("new_gen"), alSym("i64"), []any{alSym("+"), alSym("old_gen"), 1}},
						},
						[]any{
							alSym("if"),
							[]any{alSym(">="), alSym("old_fd"), 0},
							[]any{
								alSym("progn"),
								[]any{alSym("call-void"), "rt_acr_reactor_del_fd", alSym("old_fd"), 0},
								[]any{alSym("sys-void"), alSym("shutdown"), alSym("old_fd"), 2},
							},
						},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ctx")}, 0, alSym("fd")},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ctx")}, 8, alSym("peer")},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ctx")}, 24, alSym("ni")},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), alSym("ctx")},
							32,
							alSym("new_gen"),
						},
						[]any{
							alSym("store-rel"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), alSym("peer")},
							32,
							alSym("new_gen"),
						},
						[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("peer")}, 8, alSym("fd")},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("sres"),
									alSym("i64"),
									[]any{
										alSym("call"),
										"rt_pal_thread_spawn_tc",
										[]any{alSym("sym-addr"), "rt_acr_peer_watch_loop"},
										alSym("ctx"),
										alSym("tc"),
										alSym("tid_out"),
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("<"), alSym("sres"), 0},
								[]any{
									alSym("progn"),
									[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("peer")}, 8, -1},
									[]any{alSym("call-void"), "rt_spin_unlock", []any{alSym("+"), alSym("peer"), 16}},
									[]any{
										alSym("if"),
										[]any{alSym(">="), alSym("old_fd"), 0},
										[]any{alSym("call-void"), "rt_acr_rmon_flush_node_gen", alSym("ni"), alSym("old_gen")},
									},
									[]any{alSym("call-void"), "rt_acr_conn_release", alSym("ctx")},
									[]any{alSym("sys-void"), alSym("munmap"), alSym("tc"), 131072},
									[]any{alSym("sys-void"), alSym("close"), alSym("fd")},
									[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "acr_d_node_msg_clone_err"}},
									[]any{alSym("ret"), []any{nil}},
								},
							},
							[]any{alSym("call-void"), "rt_spin_unlock", []any{alSym("+"), alSym("peer"), 16}},
							[]any{
								alSym("if"),
								[]any{alSym(">="), alSym("old_fd"), 0},
								[]any{alSym("call-void"), "rt_acr_rmon_flush_node_gen", alSym("ni"), alSym("old_gen")},
							},
						},
					},
					[]any{alSym("ret"), []any{alSym("true")}},
				},
			},
		},
		[]any{
			alSym("android"),
			[]any{
				alSym("let"),
				[]any{[]any{alSym("ctx"), alSym("i64"), []any{alSym("call"), "rt_acr_conn_alloc"}}},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("ctx"), 0},
					[]any{
						alSym("progn"),
						[]any{alSym("sys-void"), alSym("close"), alSym("fd")},
						[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "acr_d_node_msg_clone_err"}},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("tc"),
							alSym("i64"),
							[]any{alSym("call"), "rt_w2p_alloc_thread_tc", 0, 3, 0, 0, 0, 0, 0},
						},
						[]any{alSym("tid_out"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 8}}},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("tc"), 0},
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_acr_conn_release", alSym("ctx")},
							[]any{alSym("sys-void"), alSym("close"), alSym("fd")},
							[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "acr_d_node_msg_clone_err"}},
							[]any{alSym("ret"), []any{nil}},
						},
					},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tc")}, 584, 0},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tc")}, 592, 0},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("now"), alSym("i64"), []any{alSym("call"), "rt_acr_now_ns"}}},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("<"), alSym("now"), 0},
								[]any{
									alSym("!="),
									[]any{
										alSym("call"),
										"rt_acr_node_lock_peer",
										alSym("peer"),
										[]any{alSym("+"), alSym("now"), 10000000000},
									},
									0,
								},
							},
							[]any{
								alSym("progn"),
								[]any{alSym("call-void"), "rt_acr_conn_release", alSym("ctx")},
								[]any{alSym("sys-void"), alSym("munmap"), alSym("tc"), 131072},
								[]any{alSym("sys-void"), alSym("close"), alSym("fd")},
								[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "acr_d_node_msg_net_err"}},
								[]any{alSym("ret"), []any{nil}},
							},
						},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("old_fd"),
								alSym("i64"),
								[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("peer")}, 8},
							},
							[]any{
								alSym("old_gen"),
								alSym("i64"),
								[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("peer")}, 32},
							},
							[]any{alSym("new_gen"), alSym("i64"), []any{alSym("+"), alSym("old_gen"), 1}},
						},
						[]any{
							alSym("if"),
							[]any{alSym(">="), alSym("old_fd"), 0},
							[]any{
								alSym("progn"),
								[]any{alSym("call-void"), "rt_acr_reactor_del_fd", alSym("old_fd"), 0},
								[]any{alSym("sys-void"), alSym("shutdown"), alSym("old_fd"), 2},
							},
						},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ctx")}, 0, alSym("fd")},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ctx")}, 8, alSym("peer")},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ctx")}, 24, alSym("ni")},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), alSym("ctx")},
							32,
							alSym("new_gen"),
						},
						[]any{
							alSym("store-rel"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), alSym("peer")},
							32,
							alSym("new_gen"),
						},
						[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("peer")}, 8, alSym("fd")},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("sres"),
									alSym("i64"),
									[]any{
										alSym("call"),
										"rt_pal_thread_spawn_tc",
										[]any{alSym("sym-addr"), "rt_acr_peer_watch_loop"},
										alSym("ctx"),
										alSym("tc"),
										alSym("tid_out"),
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("<"), alSym("sres"), 0},
								[]any{
									alSym("progn"),
									[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("peer")}, 8, -1},
									[]any{alSym("call-void"), "rt_spin_unlock", []any{alSym("+"), alSym("peer"), 16}},
									[]any{
										alSym("if"),
										[]any{alSym(">="), alSym("old_fd"), 0},
										[]any{alSym("call-void"), "rt_acr_rmon_flush_node_gen", alSym("ni"), alSym("old_gen")},
									},
									[]any{alSym("call-void"), "rt_acr_conn_release", alSym("ctx")},
									[]any{alSym("sys-void"), alSym("munmap"), alSym("tc"), 131072},
									[]any{alSym("sys-void"), alSym("close"), alSym("fd")},
									[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "acr_d_node_msg_clone_err"}},
									[]any{alSym("ret"), []any{nil}},
								},
							},
							[]any{alSym("call-void"), "rt_spin_unlock", []any{alSym("+"), alSym("peer"), 16}},
							[]any{
								alSym("if"),
								[]any{alSym(">="), alSym("old_fd"), 0},
								[]any{alSym("call-void"), "rt_acr_rmon_flush_node_gen", alSym("ni"), alSym("old_gen")},
							},
						},
					},
					[]any{alSym("ret"), []any{alSym("true")}},
				},
			},
		},
	}
}

// Emit node-connect.
// local
func xaAcrReactorNodeConnectRoutines() any {
	return alQuasiquote(alList(alList(alSym("routine"), "rt_acr_node_connect", alList(alList(alSym("node_id"), alSym("val")), alList(alSym("host"), alSym("val")), alList(alSym("port"), alSym("val"))), alSym("->"), alList(alSym("val")), alList(alSym("call-void"), "rt_w1s_chk_cap", 8), alList(alSym("let"), alList(alList(alSym("wn"), alSym("i64"), alList(alSym("val->i64"), alSym("node_id"))), alList(alSym("wh"), alSym("i64"), alList(alSym("val->i64"), alSym("host"))), alList(alSym("wp"), alSym("i64"), alList(alSym("val->i64"), alSym("port")))), alList(alSym("if"), alList(alSym("or"), alList(alSym("!="), alList(alSym("and"), alSym("wn"), 7), 0), alList(alSym("!="), alList(alSym("and"), alSym("wp"), 7), 0)), alList(alSym("progn"), alList(alSym("call-void"), "rt_err_not_num"), alList(alSym("ret"), alList(nil)))), alList(alSym("if"), alList(alSym("!="), alList(alSym("and"), alSym("wh"), 7), 2), alList(alSym("progn"), alList(alSym("call-void"), "rt_err_not_str"), alList(alSym("ret"), alList(nil)))), alList(alSym("let"), alList(alList(alSym("ni"), alSym("i64"), alList(alSym("sar"), alSym("wn"), 3)), alList(alSym("pi"), alSym("i64"), alList(alSym("sar"), alSym("wp"), 3))), alList(alSym("if"), alList(alSym("or"), alList(alSym("=="), alSym("ni"), 0), alList(alSym("=="), alSym("ni"), 4294967295)), alList(alSym("progn"), alList(alSym("call-void"), "rt_fatal_str", alList(alSym("data"), "acr_d_node_msg_id0")), alList(alSym("ret"), alList(nil)))), alList(alSym("if"), alList(alSym("or"), alList(alSym("<"), alSym("ni"), 0), alList(alSym("u>"), alSym("ni"), 4294967295), alList(alSym("<"), alSym("pi"), 1), alList(alSym(">"), alSym("pi"), 65535)), alList(alSym("progn"), alList(alSym("call-void"), "rt_prim_oob"), alList(alSym("ret"), alList(nil)))), alList(alSym("let-mv"), alList(alList(alSym("ck_p"), alSym("i64")), alList(alSym("ck_l"), alSym("i64"))), alList(alSym("call"), "rt_w2p_cookie_get"), alList(alSym("if"), alList(alSym("=="), alSym("ck_p"), 0), alList(alSym("progn"), alList(alSym("call-void"), "rt_fatal_str", alList(alSym("data"), "acr_d_node_msg_cookie")), alList(alSym("ret"), alList(nil))))), alList(alSym("call-void"), "rt_w2p_enter_multicore"), alList(alSym("call-void"), "rt_acr_ensure_sched"), alList(alSym("call-void"), "rt_acr_reactor_ensure"), alList(alSym("let*"), alList(alList(alSym("ho"), alSym("i64"), alList(alSym("-"), alList(alSym("val->i64"), alSym("host")), 2)), alList(alSym("hlen"), alSym("i64"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("ho")), 8)), alList(alSym("ip"), alSym("i64"), alList(alSym("call"), "rt_w2p_parse_ipv4", alList(alSym("+"), alSym("ho"), 16), alSym("hlen")))), alList(alSym("if"), alList(alSym("<"), alSym("ip"), 0), alList(alSym("progn"), alList(alSym("call-void"), "rt_fatal_str", alList(alSym("data"), "acr_d_node_msg_host")), alList(alSym("ret"), alList(nil)))), alList(alSym("let"), alList(alList(alSym("fd"), alSym("i64"), alList(alSym("sys"), alSym("socket"), 2, 526337, 0))), alList(alSym("if"), alList(alSym("<"), alSym("fd"), 0), alList(alSym("progn"), alList(alSym("call-void"), "rt_fatal_str", alList(alSym("data"), "acr_d_node_msg_net_err")), alList(alSym("ret"), alList(nil)))), alList(alSym("let"), alList(alList(alSym("hrc"), alSym("i64"), alList(alSym("call"), "rt_acr_node_dial", alSym("fd"), alSym("ip"), alSym("pi")))), alList(alSym("call-void"), "rt_acr_reactor_del_fd", alSym("fd"), 0), alList(alSym("if"), alList(alSym("!="), alSym("hrc"), 1), alList(alSym("progn"), alList(alSym("sys-void"), alSym("close"), alSym("fd")), alList(alSym("let"), alList(alList(alSym("emsg"), alSym("val"), alList(alSym("data"), "acr_d_node_msg_auth"))), alList(alSym("if"), alList(alSym("=="), alSym("hrc"), 2), alList(alSym("set!"), alSym("emsg"), alList(alSym("data"), "acr_d_node_msg_nc_cap"))), alList(alSym("if"), alList(alSym("=="), alSym("hrc"), 3), alList(alSym("set!"), alSym("emsg"), alList(alSym("data"), "acr_d_node_msg_nc_to"))), alList(alSym("if"), alList(alSym("=="), alSym("hrc"), 4), alList(alSym("set!"), alSym("emsg"), alList(alSym("data"), "acr_d_node_msg_nc_sh"))), alList(alSym("if"), alList(alSym("=="), alSym("hrc"), 5), alList(alSym("set!"), alSym("emsg"), alList(alSym("data"), "acr_d_node_msg_nc_rst"))), alList(alSym("if"), alList(alSym("=="), alSym("hrc"), 6), alList(alSym("set!"), alSym("emsg"), alList(alSym("data"), "acr_d_node_msg_nc_conn"))), alList(alSym("call-void"), "rt_fatal_str", alSym("emsg"))), alList(alSym("ret"), alList(nil))))), alList(alSym("let"), alList(alList(alSym("peer"), alSym("i64"), alList(alSym("call"), "rt_acr_node_peer_get", alSym("ni")))), alList(alSym("if"), alList(alSym("=="), alSym("peer"), 0), alList(alSym("progn"), alList(alSym("sys-void"), alSym("close"), alSym("fd")), alList(alSym("call-void"), "rt_gc_oom"), alList(alSym("ret"), alList(nil)))), alList(alSym("call-void"), "rt_w2p_reap_dead_threads"), alList(alSym("impl"), alUnquoteSplice(xaAcrReactorNodeConnectPthreadForms()), alList(alSym("portable"), alList(alSym("let"), alList(alList(alSym("ctx"), alSym("i64"), alList(alSym("call"), "rt_acr_conn_alloc")), alList(alSym("stk"), alSym("i64"), alList(alSym("sys"), alSym("mmap"), 0, 524288, 3, 34, -1, 0))), alList(alSym("if"), alList(alSym("or"), alList(alSym("=="), alSym("ctx"), 0), alList(alSym("<="), alSym("stk"), 0), alList(alSym("u>"), alSym("stk"), -4096)), alList(alSym("progn"), alList(alSym("if"), alList(alSym("!="), alSym("ctx"), 0), alList(alSym("call-void"), "rt_acr_conn_release", alSym("ctx"))), alList(alSym("if"), alList(alSym("and"), alList(alSym(">"), alSym("stk"), 0), alList(alSym("u<="), alSym("stk"), -4096)), alList(alSym("sys-void"), alSym("munmap"), alSym("stk"), 524288)), alList(alSym("sys-void"), alSym("close"), alSym("fd")), alList(alSym("call-void"), "rt_fatal_str", alList(alSym("data"), "acr_d_node_msg_clone_err")), alList(alSym("ret"), alList(nil)))), alList(alSym("sys-void"), alSym("mprotect"), alSym("stk"), 4096, 0), alList(alSym("let"), alList(alList(alSym("tc"), alSym("i64"), alList(alSym("call"), "rt_w2p_alloc_thread_tc", 0, 3, 0, alList(alSym("+"), alSym("stk"), 65536), 0, 0, 0))), alList(alSym("if"), alList(alSym("=="), alSym("tc"), 0), alList(alSym("progn"), alList(alSym("call-void"), "rt_acr_conn_release", alSym("ctx")), alList(alSym("sys-void"), alSym("munmap"), alSym("stk"), 524288), alList(alSym("sys-void"), alSym("close"), alSym("fd")), alList(alSym("call-void"), "rt_fatal_str", alList(alSym("data"), "acr_d_node_msg_clone_err")), alList(alSym("ret"), alList(nil)))), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("tc")), 584, alSym("stk")), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("tc")), 592, 524288), alList(alSym("let"), alList(alList(alSym("now"), alSym("i64"), alList(alSym("call"), "rt_acr_now_ns"))), alList(alSym("if"), alList(alSym("or"), alList(alSym("<"), alSym("now"), 0), alList(alSym("!="), alList(alSym("call"), "rt_acr_node_lock_peer", alSym("peer"), alList(alSym("+"), alSym("now"), 10000000000)), 0)), alList(alSym("progn"), alList(alSym("call-void"), "rt_acr_conn_release", alSym("ctx")), alList(alSym("sys-void"), alSym("munmap"), alSym("tc"), 131072), alList(alSym("sys-void"), alSym("munmap"), alSym("stk"), 524288), alList(alSym("sys-void"), alSym("close"), alSym("fd")), alList(alSym("call-void"), "rt_fatal_str", alList(alSym("data"), "acr_d_node_msg_net_err")), alList(alSym("ret"), alList(nil))))), alList(alSym("let*"), alList(alList(alSym("old_fd"), alSym("i64"), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alSym("peer")), 8)), alList(alSym("old_gen"), alSym("i64"), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alSym("peer")), 32)), alList(alSym("new_gen"), alSym("i64"), alList(alSym("+"), alSym("old_gen"), 1))), alList(alSym("if"), alList(alSym(">="), alSym("old_fd"), 0), alList(alSym("progn"), alList(alSym("call-void"), "rt_acr_reactor_del_fd", alSym("old_fd"), 0), alList(alSym("sys-void"), alSym("shutdown"), alSym("old_fd"), 2))), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("ctx")), 0, alSym("fd")), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("ctx")), 8, alSym("peer")), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("ctx")), 24, alSym("ni")), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("ctx")), 32, alSym("new_gen")), alList(alSym("store-rel"), alSym("i64"), alList(alSym("i64->ptr"), alSym("peer")), 32, alSym("new_gen")), alList(alSym("store-rel"), alSym("i64"), alList(alSym("i64->ptr"), alSym("peer")), 8, alSym("fd")), alList(alSym("let"), alList(alList(alSym("tid"), alSym("i64"), alList(alSym("call"), "rt_clone_thread", alList(alSym("sym-addr"), "rt_acr_peer_watch_loop"), alSym("ctx"), alList(alSym("+"), alSym("stk"), 524272), alSym("tc")))), alList(alSym("if"), alList(alSym("<"), alSym("tid"), 0), alList(alSym("progn"), alList(alSym("store-rel"), alSym("i64"), alList(alSym("i64->ptr"), alSym("peer")), 8, -1), alList(alSym("call-void"), "rt_spin_unlock", alList(alSym("+"), alSym("peer"), 16)), alList(alSym("if"), alList(alSym(">="), alSym("old_fd"), 0), alList(alSym("call-void"), "rt_acr_rmon_flush_node_gen", alSym("ni"), alSym("old_gen"))), alList(alSym("call-void"), "rt_acr_conn_release", alSym("ctx")), alList(alSym("sys-void"), alSym("munmap"), alSym("tc"), 131072), alList(alSym("sys-void"), alSym("munmap"), alSym("stk"), 524288), alList(alSym("sys-void"), alSym("close"), alSym("fd")), alList(alSym("call-void"), "rt_fatal_str", alList(alSym("data"), "acr_d_node_msg_clone_err")), alList(alSym("ret"), alList(nil)))), alList(alSym("call-void"), "rt_spin_unlock", alList(alSym("+"), alSym("peer"), 16)), alList(alSym("if"), alList(alSym(">="), alSym("old_fd"), 0), alList(alSym("call-void"), "rt_acr_rmon_flush_node_gen", alSym("ni"), alSym("old_gen"))))), alList(alSym("ret"), alList(alSym("true")))))))))))))))
}

// Return Alien-S v2 routines for ACR distributed node-listen, node-connect and remote send primitives.
func xaAcrReactorNodeRoutines() any {
	return xaAcrReactorConcat(
		[]any{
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
			xaAcrReactorNodeConnectRoutines(),
		},
	)
}

