// [Alien pure view (go) | 5 fns, 0 structs | 0 effectful]
package alien

// Alien semantics helpers used below
type AlSym string

func alSym(s string) AlSym { return AlSym(s) }
func alList(xs ...any) []any { return xs }
func alQuasiquote(x any) any { return x }
func alUnquote(x any) any { return x }

// Return Alien-S v2 routines for the worker-local hazard-pinned TCP read fast path.
// local
func xaAcrReactorTcpPinnedRoutines() any {
	return []any{[]any{alSym("routine"), "rt_acr_tcp_read_pinned", []any{
		[]any{alSym("th"), alSym("i64")},
		[]any{alSym("max_b"), alSym("i64")},
		[]any{alSym("tmo_ms"), alSym("i64")},
		[]any{alSym("pins"), alSym("i64")},
	}, alSym("->"), []any{alSym("val")}, []any{
		alSym("if"),
		[]any{
			alSym("=="),
			[]any{
				alSym("load-acq"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_reactor_inited"}},
				0,
			},
			0,
		},
		[]any{alSym("call-void"), "rt_acr_reactor_ensure"},
	}, []any{alSym("let"), []any{
		[]any{
			alSym("tbl"),
			alSym("i64"),
			[]any{
				alSym("load-acq"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_tcp_fd_tbl"}},
				0,
			},
		},
		[]any{
			alSym("fdst"),
			alSym("i64"),
			[]any{
				alSym("load-acq"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_reactor_fdst"}},
				0,
			},
		},
		[]any{alSym("deadline"), alSym("i64"), -1},
		[]any{alSym("dlp"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 8}}},
		[]any{alSym("rel_used"), alSym("i64"), 0},
		[]any{alSym("checked_dtok"), alSym("i64"), 0},
	}, []any{alSym("if"), []any{alSym("=="), alSym("tbl"), 0}, []any{alSym("ret"), []any{nil}}}, []any{alSym("let"), []any{
		[]any{
			alSym("tslot"),
			alSym("i64"),
			[]any{
				alSym("+"),
				alSym("tbl"),
				[]any{alSym("shl"), []any{alSym("and"), alSym("th"), 1048575}, 6},
			},
		},
		[]any{alSym("want_gen"), alSym("i64"), []any{alSym("shr"), alSym("th"), 20}},
	}, []any{alSym("while"), []any{alSym("=="), 1, 1}, []any{
		alSym("if"),
		[]any{
			alSym("and"),
			[]any{alSym("!="), alSym("checked_dtok"), 0},
			[]any{
				alSym("=="),
				[]any{
					alSym("load-acq"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_tcp_fd_pins"}},
					0,
				},
				0,
			},
		},
		[]any{
			alSym("tailcall"),
			"rt_acr_tcp_read_core",
			[]any{alSym("fix-word"), []any{alSym("shl"), alSym("th"), 3}},
			[]any{alSym("fix-word"), []any{alSym("shl"), alSym("max_b"), 3}},
			[]any{alSym("fix-word"), []any{alSym("shl"), alSym("tmo_ms"), 3}},
			0,
		},
	}, []any{alSym("let*"), []any{
		[]any{
			alSym("cw"),
			alSym("i64"),
			[]any{
				alSym("load"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("tc-load"), alSym("base")}, 122896}},
				0,
			},
		},
		[]any{
			alSym("wid_p"),
			alSym("i64"),
			[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cw")}, 72},
		},
		[]any{
			alSym("ps"),
			alSym("i64"),
			[]any{alSym("+"), alSym("pins"), []any{alSym("shl"), alSym("wid_p"), 6}},
		},
	}, []any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ps")}, 0, alSym("th")}, []any{
		alSym("let"),
		[]any{
			[]any{
				alSym("st"),
				alSym("i64"),
				[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tslot")}, 8},
			},
		},
		[]any{
			alSym("if"),
			[]any{
				alSym("or"),
				[]any{alSym("=="), []any{alSym("and"), alSym("st"), 2097151}, 0},
				[]any{alSym("!="), []any{alSym("and"), alSym("st"), 2097152}, 0},
				[]any{
					alSym("!="),
					[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tslot")}, 0},
					alSym("want_gen"),
				},
			},
			[]any{
				alSym("progn"),
				[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ps")}, 0, 0},
				[]any{alSym("ret"), []any{nil}},
			},
		},
		[]any{
			alSym("if"),
			[]any{
				alSym("or"),
				[]any{alSym("=="), []any{alSym("and"), alSym("st"), 4194304}, 0},
				[]any{
					alSym("!="),
					[]any{alSym("and"), []any{alSym("shr"), alSym("st"), 54}, 511},
					[]any{alSym("+"), alSym("wid_p"), 1},
				},
			},
			[]any{
				alSym("progn"),
				[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ps")}, 0, 0},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("rem_ms"), alSym("i64"), alSym("tmo_ms")}},
					[]any{
						alSym("if"),
						[]any{alSym(">"), alSym("deadline"), 0},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("left"),
									alSym("i64"),
									[]any{alSym("-"), alSym("deadline"), []any{alSym("call"), "rt_acr_now_ns"}},
								},
							},
							[]any{alSym("if"), []any{alSym("<="), alSym("left"), 0}, []any{alSym("ret"), []any{nil}}},
							[]any{
								alSym("set!"),
								alSym("rem_ms"),
								[]any{alSym("sdiv"), []any{alSym("+"), alSym("left"), 999999}, 1000000},
							},
						},
					},
					[]any{
						alSym("tailcall"),
						"rt_acr_tcp_read_core",
						[]any{alSym("fix-word"), []any{alSym("shl"), alSym("th"), 3}},
						[]any{alSym("fix-word"), []any{alSym("shl"), alSym("max_b"), 3}},
						[]any{alSym("fix-word"), []any{alSym("shl"), alSym("rem_ms"), 3}},
						0,
					},
				},
			},
		},
		[]any{
			alSym("let*"),
			[]any{
				[]any{
					alSym("fd"),
					alSym("i64"),
					[]any{alSym("-"), []any{alSym("and"), alSym("st"), 2097151}, 1},
				},
				[]any{
					alSym("epp"),
					alSym("i64"),
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym("!="), alSym("fdst"), 0},
							[]any{alSym("u<"), alSym("fd"), 1048576},
						},
						[]any{alSym("+"), []any{alSym("+"), alSym("fdst"), 4}, []any{alSym("shl"), alSym("fd"), 6}},
						0,
					},
				},
				[]any{
					alSym("e0"),
					alSym("i64"),
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("epp"), 0},
						0,
						[]any{
							alSym("zext"),
							alSym("i64"),
							[]any{alSym("load-acq"), alSym("i32"), []any{alSym("i64->ptr"), alSym("epp")}, 0},
						},
					},
				},
				[]any{alSym("wtok"), alSym("i64"), 0},
			},
			[]any{
				alSym("if"),
				[]any{alSym("=="), alSym("checked_dtok"), 0},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("dtok"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tslot")}, 16},
						},
					},
					[]any{alSym("set!"), alSym("checked_dtok"), 1},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("dtok"), 0},
						[]any{
							alSym("progn"),
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tslot")}, 16, 0},
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym("!="), alSym("epp"), 0},
									[]any{alSym("!="), alSym("tmo_ms"), 0},
									[]any{alSym("=="), alSym("e0"), []any{alSym("-"), alSym("dtok"), 1}},
								},
								[]any{alSym("set!"), alSym("wtok"), alSym("dtok")},
							},
						},
					},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym("=="), alSym("wtok"), 0},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("rb_pages"),
							alSym("i64"),
							[]any{
								alSym("load-acq"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_tcp_rbufs"}},
								0,
							},
						},
						[]any{
							alSym("buf"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("rb_pages"), 0},
								[]any{
									alSym("+"),
									alSym("rb_pages"),
									[]any{
										alSym("shl"),
										[]any{alSym("+"), alSym("wid_p"), []any{alSym("shl"), alSym("wid_p"), 1}},
										16,
									},
								},
								[]any{alSym("call"), "rt_acr_tcp_rbuf"},
							},
						},
						[]any{alSym("rc"), alSym("i64"), -4},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("buf"), 0},
						[]any{
							alSym("progn"),
							[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ps")}, 0, 0},
							[]any{alSym("ret"), []any{nil}},
						},
					},
					[]any{
						alSym("while"),
						[]any{alSym("=="), alSym("rc"), -4},
						[]any{
							alSym("set!"),
							alSym("rc"),
							[]any{alSym("sys"), alSym("recvfrom"), alSym("fd"), alSym("buf"), alSym("max_b"), 64, 0, 0},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("rc"), -11},
						[]any{
							alSym("progn"),
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym(">"), alSym("rc"), 0},
									[]any{alSym("<"), alSym("rc"), alSym("max_b")},
									[]any{alSym("!="), alSym("epp"), 0},
									[]any{alSym("<"), alSym("e0"), 2147483648},
								},
								[]any{
									alSym("store"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), alSym("tslot")},
									16,
									[]any{alSym("+"), alSym("e0"), 1},
								},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym("=="), alSym("rc"), 0},
									[]any{
										alSym("!="),
										[]any{
											alSym("and"),
											[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tslot")}, 8},
											2097152,
										},
										0,
									},
								},
								[]any{alSym("set!"), alSym("rc"), -1},
							},
							[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ps")}, 0, 0},
							[]any{
								alSym("if"),
								[]any{alSym("<="), alSym("rc"), 0},
								[]any{
									alSym("ret"),
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("rc"), 0},
										[]any{alSym("data"), "acr_d_reactor_empty"},
										[]any{nil},
									},
								},
							},
							[]any{alSym("ret"), []any{alSym("call"), "rt_w1s_str_from_buf", alSym("buf"), alSym("rc")}},
						},
					},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym("=="), alSym("tmo_ms"), 0},
				[]any{
					alSym("progn"),
					[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ps")}, 0, 0},
					[]any{alSym("ret"), []any{nil}},
				},
			},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("wdl"), alSym("i64"), -1}, []any{alSym("relp"), alSym("i64"), 0}},
				[]any{
					alSym("if"),
					[]any{alSym(">"), alSym("tmo_ms"), 0},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("rel_used"), 0},
						[]any{
							alSym("progn"),
							[]any{alSym("set!"), alSym("rel_used"), 1},
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), alSym("dlp")},
								0,
								[]any{
									alSym("*"),
									[]any{alSym("if"), []any{alSym(">"), alSym("tmo_ms"), 86400000}, 86400000, alSym("tmo_ms")},
									1000000,
								},
							},
							[]any{alSym("set!"), alSym("relp"), alSym("dlp")},
						},
						[]any{
							alSym("let-mv"),
							[]any{[]any{alSym("d2"), alSym("i64")}, []any{alSym("w2"), alSym("i64")}},
							[]any{alSym("call"), "rt_acr_net_wait_dl", alSym("deadline"), alSym("tmo_ms")},
							[]any{alSym("set!"), alSym("deadline"), alSym("d2")},
							[]any{alSym("set!"), alSym("wdl"), alSym("w2")},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym(">"), alSym("tmo_ms"), 0},
						[]any{alSym("=="), alSym("relp"), 0},
						[]any{alSym("<"), alSym("wdl"), 0},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ps")}, 0, 0},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("pdl"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("relp"), 0},
								[]any{alSym("-"), 0, alSym("relp")},
								[]any{alSym("if"), []any{alSym("<"), alSym("wdl"), 0}, 0, alSym("wdl")},
							},
						},
						[]any{
							alSym("wr"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym("!="), alSym("relp"), 0},
									[]any{alSym(">="), alSym("tmo_ms"), 50},
									[]any{alSym("u<"), alSym("fd"), 1048576},
								},
								[]any{
									alSym("call"),
									"rt_acr_reactor_wait_park_fast",
									alSym("fd"),
									alSym("th"),
									alSym("tslot"),
									alSym("relp"),
									alSym("cw"),
									alSym("wtok"),
								},
								[]any{
									alSym("call"),
									"rt_acr_reactor_wait_park",
									alSym("fd"),
									1,
									alSym("pdl"),
									[]any{alSym("+"), alSym("th"), 1},
									0,
									[]any{alSym("or"), 1, []any{alSym("shl"), alSym("wtok"), 1}},
								},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("relp"), 0},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("d"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("dlp")}, 0},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym(">"), alSym("d"), 0},
								[]any{alSym("set!"), alSym("deadline"), alSym("d")},
							},
						},
					},
					[]any{alSym("if"), []any{alSym("<="), alSym("wr"), 0}, []any{alSym("ret"), []any{nil}}},
				},
			},
		},
	}}}}}}}
}

// Return Alien-S v2 routines for the worker-local hazard-pinned io_uring pbuf read fast path.
// local
func xaAcrReactorTcpUpbPinnedRoutines() any {
	return alQuasiquote(alList(alList(alSym("routine"), "rt_acr_upb_read_pinned", alList(alList(alSym("th"), alSym("i64")), alList(alSym("max_b"), alSym("i64")), alList(alSym("tmo_ms"), alSym("i64")), alList(alSym("pins"), alSym("i64"))), alSym("->"), alList(alSym("val")), alList(alSym("let*"), alList(alList(alSym("tbl"), alSym("i64"), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("sym-addr"), "acr_tcp_fd_tbl")), 0)), alList(alSym("fdst"), alSym("i64"), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("sym-addr"), "acr_reactor_fdst")), 0)), alList(alSym("shs"), alSym("i64"), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("sym-addr"), "acr_reactor_wshards")), 0)), alList(alSym("cw"), alSym("i64"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alList(alSym("tc-load"), alSym("base")), 122896)), 0))), alList(alSym("if"), alList(alSym("or"), alList(alSym("=="), alSym("tbl"), 0), alList(alSym("=="), alSym("fdst"), 0), alList(alSym("=="), alSym("shs"), 0), alList(alSym("=="), alSym("cw"), 0)), alList(alSym("ret"), alList(alSym("fix-word"), 0))), alList(alSym("let*"), alList(alList(alSym("wid"), alSym("i64"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("cw")), 72)), alList(alSym("want"), alSym("i64"), alList(alSym("+"), alSym("wid"), 1)), alList(alSym("tslot"), alSym("i64"), alList(alSym("+"), alSym("tbl"), alList(alSym("shl"), alList(alSym("and"), alSym("th"), 1048575), 6))), alList(alSym("want_gen"), alSym("i64"), alList(alSym("shr"), alSym("th"), 20)), alList(alSym("ps"), alSym("i64"), alList(alSym("+"), alSym("pins"), alList(alSym("shl"), alSym("wid"), 6))), alList(alSym("lbuf"), alSym("i64"), alList(alSym("ptr->i64"), alList(alSym("alloca"), 4096))), alList(alSym("w"), alSym("i64"), alList(alSym("ptr->i64"), alList(alSym("alloca"), 208)))), alList(alSym("store-rel"), alSym("i64"), alList(alSym("i64->ptr"), alSym("ps")), 0, alSym("th")), alList(alSym("let*"), alList(alList(alSym("st"), alSym("i64"), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alSym("tslot")), 8)), alList(alSym("fd"), alSym("i64"), alList(alSym("-"), alList(alSym("and"), alSym("st"), 2097151), 1))), alList(alSym("if"), alList(alSym("or"), alList(alSym("<"), alSym("fd"), 0), alList(alSym("!="), alList(alSym("and"), alSym("st"), 2097152), 0), alList(alSym("!="), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alSym("tslot")), 0), alSym("want_gen"))), alList(alSym("progn"), alList(alSym("store-rel"), alSym("i64"), alList(alSym("i64->ptr"), alSym("ps")), 0, 0), alList(alSym("ret"), alList(nil)))), alList(alSym("if"), alList(alSym("or"), alList(alSym("=="), alList(alSym("and"), alSym("st"), 4194304), 0), alList(alSym("!="), alList(alSym("and"), alList(alSym("shr"), alSym("st"), 54), 511), alSym("want")), alList(alSym("u>="), alSym("fd"), 65536), alList(alSym("!="), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alSym("tslot")), 32), 0), alList(alSym("!="), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("fdst"), alList(alSym("shl"), alSym("fd"), 6))), 16), alSym("want"))), alList(alSym("progn"), alList(alSym("store-rel"), alSym("i64"), alList(alSym("i64->ptr"), alSym("ps")), 0, 0), alList(alSym("ret"), alList(alSym("fix-word"), 0)))), alList(alSym("let"), alList(alList(alSym("sb"), alSym("i64"), alList(alSym("+"), alSym("shs"), alList(alSym("shl"), alSym("wid"), 7))), alList(alSym("sp"), alSym("i64"), alList(alSym("+"), alSym("fdst"), alList(alSym("shl"), alSym("fd"), 6))), alList(alSym("act"), alSym("i64"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alList(alSym("tc-load"), alSym("base")), 122888)), 0)), alList(alSym("wk"), alSym("i64"), 0)), alList(alSym("if"), alList(alSym("=="), alSym("act"), 0), alList(alSym("progn"), alList(alSym("store-rel"), alSym("i64"), alList(alSym("i64->ptr"), alSym("ps")), 0, 0), alList(alSym("ret"), alList(alSym("fix-word"), 0)))), alList(alSym("if"), alList(alSym("!="), alList(alSym("xchg"), alSym("i64"), alList(alSym("i64->ptr"), alSym("sb")), 0, 1), 0), alList(alSym("call-void"), "rt_spin_lock", alSym("sb"))), alList(alSym("let"), alList(alList(alSym("r"), alSym("i64"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("sb")), 48))), alList(alSym("if"), alList(alSym("or"), alList(alSym("!="), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alSym("sp")), 16), alSym("want")), alList(alSym("=="), alSym("r"), 0), alList(alSym("!="), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alSym("r")), 216), 0), alList(alSym("<="), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("r")), 376), 0), alList(alSym("=="), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("r")), 4064), 0)), alList(alSym("progn"), alList(alSym("store-rel"), alSym("i64"), alList(alSym("i64->ptr"), alSym("sb")), 0, 0), alList(alSym("store-rel"), alSym("i64"), alList(alSym("i64->ptr"), alSym("ps")), 0, 0), alList(alSym("ret"), alList(alSym("fix-word"), 0)))), alList(alSym("let"), alList(alList(alSym("e"), alSym("i64"), alList(alSym("call"), "rt_acr_upb_ent", alSym("r"), alSym("fd")))), alList(alSym("if"), alList(alSym("=="), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("e")), 0), 0), alList(alSym("progn"), alList(alSym("store-rel"), alSym("i64"), alList(alSym("i64->ptr"), alSym("sb")), 0, 0), alList(alSym("store-rel"), alSym("i64"), alList(alSym("i64->ptr"), alSym("ps")), 0, 0), alList(alSym("ret"), alList(alSym("fix-word"), 0)))), alList(alSym("if"), alList(alSym("or"), alList(alSym("=="), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alSym("act")), 192), 2), alList(alSym("!="), alList(alSym("and"), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alSym("tslot")), 8), 2097152), 0), alList(alSym("!="), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alSym("tslot")), 0), alSym("want_gen"))), alList(alSym("progn"), alList(alSym("store-rel"), alSym("i64"), alList(alSym("i64->ptr"), alSym("sb")), 0, 0), alList(alSym("store-rel"), alSym("i64"), alList(alSym("i64->ptr"), alSym("ps")), 0, 0), alList(alSym("ret"), alList(nil)))), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("tslot")), 16, 0), alList(alSym("if"), alList(alSym("and"), alList(alSym("=="), alList(alSym("load"), alSym("i32"), alList(alSym("i64->ptr"), alSym("e")), 8), alList(alSym("trunc"), alSym("i32"), 0)), alList(alSym("=="), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("e")), 24), 0)), alList(alSym("let"), alList(alList(alSym("q_empty"), alSym("i64"), alList(alSym("if"), alList(alSym("and"), alList(alSym("=="), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alSym("cw")), 8), 0), alList(alSym("=="), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alSym("cw")), 80), 0)), 1, 0)), alList(alSym("pend"), alSym("i64"), alList(alSym("call"), "rt_acr_uring_pending", alSym("r")))), alList(alSym("if"), alList(alSym("!="), alSym("pend"), 0), alList(alSym("call-void"), "rt_acr_uring_submit_wait", alSym("r"), alSym("pend"), 0), alList(alSym("if"), alList(alSym("and"), alList(alSym("!="), alSym("q_empty"), 0), alList(alSym("=="), alList(alSym("call"), "rt_acr_uring_cq_ready", alSym("r")), 0), alList(alSym("!="), alList(alSym("call"), "rt_acr_uring_needs_enter", alSym("r")), 0)), alList(alSym("call-void"), "rt_acr_uring_wait", alSym("r"), 0))), alList(alSym("if"), alList(alSym("and"), alList(alSym("!="), alList(alSym("call"), "rt_acr_uring_cq_ready", alSym("r")), 0), alList(alSym("=="), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alSym("r")), 216), 0), alList(alSym("or"), alList(alSym("!="), alSym("q_empty"), 0), alList(alSym(">="), alList(alSym("and"), alList(alSym("-"), alList(alSym("zext"), alSym("i64"), alList(alSym("load-acq"), alSym("i32"), alList(alSym("i64->ptr"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("r")), 104)), 0)), alList(alSym("zext"), alSym("i64"), alList(alSym("load"), alSym("i32"), alList(alSym("i64->ptr"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("r")), 96)), 0))), 4294967295), 16))), alList(alSym("set!"), alSym("wk"), alList(alSym("call"), "rt_acr_uring_harvest_locked", alSym("sb"), alSym("r"), 0))))), alList(alSym("let"), alList(alList(alSym("got"), alSym("i64"), alList(alSym("call"), "rt_acr_upb_take_locked", alSym("r"), alSym("e"), alSym("lbuf"), alSym("max_b")))), alList(alSym("if"), alList(alSym(">"), alSym("got"), 0), alList(alSym("progn"), alList(alSym("store-rel"), alSym("i64"), alList(alSym("i64->ptr"), alSym("sb")), 0, 0), alList(alSym("store-rel"), alSym("i64"), alList(alSym("i64->ptr"), alSym("ps")), 0, 0), alList(alSym("if"), alList(alSym("!="), alSym("wk"), 0), alList(alSym("call"), "rt_acr_wake_batch_on_worker", alSym("cw"), alSym("wk"), 0)), alList(alSym("ret"), alList(alSym("call"), "rt_w1s_str_from_buf", alSym("lbuf"), alSym("got")))))), alList(alSym("let"), alList(alList(alSym("end"), alSym("i64"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("e")), 24))), alList(alSym("if"), alList(alSym("!="), alSym("end"), 0), alList(alSym("let"), alList(alList(alSym("cl"), alSym("i64"), alList(alSym("and"), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alSym("tslot")), 8), 2097152))), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("e")), 24, 0), alList(alSym("store-rel"), alSym("i64"), alList(alSym("i64->ptr"), alSym("sb")), 0, 0), alList(alSym("store-rel"), alSym("i64"), alList(alSym("i64->ptr"), alSym("ps")), 0, 0), alList(alSym("if"), alList(alSym("!="), alSym("wk"), 0), alList(alSym("call"), "rt_acr_wake_batch_on_worker", alSym("cw"), alSym("wk"), 0)), alList(alSym("ret"), alList(alSym("if"), alList(alSym("and"), alList(alSym("=="), alSym("end"), 1), alList(alSym("=="), alSym("cl"), 0)), alList(alSym("data"), "acr_d_reactor_empty"), alList(nil)))))), alList(alSym("if"), alList(alSym("or"), alList(alSym("=="), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("e")), 0), 0), alList(alSym("!="), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alSym("r")), 216), 0)), alList(alSym("progn"), alList(alSym("store-rel"), alSym("i64"), alList(alSym("i64->ptr"), alSym("sb")), 0, 0), alList(alSym("store-rel"), alSym("i64"), alList(alSym("i64->ptr"), alSym("ps")), 0, 0), alList(alSym("if"), alList(alSym("!="), alSym("wk"), 0), alList(alSym("call"), "rt_acr_wake_batch_on_worker", alSym("cw"), alSym("wk"), 0)), alList(alSym("ret"), alList(alSym("fix-word"), 0)))), alList(alSym("let"), alList(alList(alSym("wp"), alSym("ptr"), alList(alSym("i64->ptr"), alSym("w"))), alList(alSym("rel"), alSym("i64"), alList(alSym("if"), alList(alSym(">"), alSym("tmo_ms"), 0), alList(alSym("*"), alList(alSym("if"), alList(alSym(">"), alSym("tmo_ms"), 86400000), 86400000, alSym("tmo_ms")), 1000000), 0)), alList(alSym("old_hd"), alSym("i64"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("sb")), 24)), alList(alSym("fh"), alSym("i64"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("sp")), 8))), alList(alSym("store"), alSym("i64"), alSym("wp"), 0, alSym("old_hd")), alList(alSym("store"), alSym("i64"), alSym("wp"), 8, 0), alList(alSym("store"), alSym("i64"), alSym("wp"), 16, alSym("fd")), alList(alSym("store"), alSym("i64"), alSym("wp"), 24, 1), alList(alSym("store"), alSym("i64"), alSym("wp"), 32, 0), alList(alSym("store"), alSym("i64"), alSym("wp"), 40, alSym("act")), alList(alSym("store"), alSym("i64"), alSym("wp"), 48, 0), alList(alSym("store"), alSym("i64"), alSym("wp"), 56, 0), alList(alSym("store"), alSym("i64"), alSym("wp"), 64, alList(alSym("+"), alSym("th"), 1)), alList(alSym("store"), alSym("i64"), alSym("wp"), 72, 0), alList(alSym("store"), alSym("i64"), alSym("wp"), 80, 0), alList(alSym("store"), alSym("i64"), alSym("wp"), 88, 0), alList(alSym("store"), alSym("i64"), alSym("wp"), 104, 0), alList(alSym("store"), alSym("i64"), alSym("wp"), 112, 4), alList(alSym("store"), alSym("i64"), alSym("wp"), 120, alSym("fh")), alList(alSym("store"), alSym("i64"), alSym("wp"), 128, 0), alList(alSym("store"), alSym("i64"), alSym("wp"), 144, alSym("rel")), alList(alSym("store"), alSym("i64"), alSym("wp"), 152, 27), alList(alSym("store"), alSym("i64"), alSym("wp"), 160, 0), alList(alSym("store"), alSym("i64"), alSym("wp"), 168, 0), alList(alSym("store"), alSym("i64"), alSym("wp"), 176, 0), alList(alSym("store"), alSym("i64"), alSym("wp"), 184, alSym("lbuf")), alList(alSym("store"), alSym("i64"), alSym("wp"), 192, alSym("max_b")), alList(alSym("store-rel"), alSym("i64"), alList(alSym("i64->ptr"), alSym("act")), 216, 0), alList(alSym("if"), alList(alSym("!="), alSym("old_hd"), 0), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("old_hd")), 8, alSym("w"))), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("sb")), 24, alSym("w")), alList(alSym("if"), alList(alSym("!="), alSym("fh"), 0), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("fh")), 128, alSym("w"))), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("sp")), 8, alSym("w")), alList(alSym("store-rel"), alSym("i64"), alList(alSym("i64->ptr"), alSym("sb")), 32, alList(alSym("+"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("sb")), 32), 1)), alList(alSym("if"), alList(alSym("!="), alSym("rel"), 0), alList(alSym("let"), alList(alList(alSym("sbf"), alSym("i64"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("sb")), 80))), alList(alSym("if"), alList(alSym("=="), alList(alSym("and"), alSym("sbf"), 2), 0), alList(alSym("let"), alList(alList(alSym("stc"), alSym("i64"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("cw")), 48))), alList(alSym("if"), alList(alSym("=="), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("stc"), 127512)), 0), 0), alList(alSym("let"), alList(alList(alSym("ln"), alSym("i64"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("stc"), 126464)), 0))), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("stc"), 127512)), 0, alList(alSym("if"), alList(alSym(">"), alSym("ln"), 0), alSym("ln"), 1)))), alList(alSym("store-rel"), alSym("i64"), alList(alSym("i64->ptr"), alSym("sb")), 80, alList(alSym("or"), alSym("sbf"), 2)))))), alList(alSym("store-rel"), alSym("i64"), alList(alSym("i64->ptr"), alSym("sb")), 0, 0), alList(alSym("store-rel"), alSym("i64"), alList(alSym("i64->ptr"), alSym("ps")), 0, 0), alList(alSym("if"), alList(alSym("!="), alSym("wk"), 0), alList(alSym("call"), "rt_acr_wake_batch_on_worker", alSym("cw"), alSym("wk"), 0)), alUnquote(xaAcrLinksIoFastHandoffForm(63)), alList(alSym("while"), alList(alSym("=="), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alSym("w")), 56), 0), alList(alSym("call-void"), "rt_acr_park_wait_io", alSym("act"))), alList(alSym("let"), alList(alList(alSym("rc"), alSym("i64"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("w")), 48))), alList(alSym("if"), alList(alSym(">"), alSym("rc"), 0), alList(alSym("ret"), alList(alSym("call"), "rt_w1s_str_from_buf", alSym("lbuf"), alSym("rc")))), alList(alSym("if"), alList(alSym("or"), alList(alSym("=="), alSym("rc"), -1000), alList(alSym("=="), alSym("rc"), -105)), alList(alSym("ret"), alList(alSym("fix-word"), 0))), alList(alSym("if"), alList(alSym("=="), alSym("rc"), -2000), alList(alSym("let"), alList(alList(alSym("st2"), alSym("i64"), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alSym("tslot")), 8))), alList(alSym("if"), alList(alSym("and"), alList(alSym("!="), alList(alSym("and"), alSym("st2"), 2097151), 0), alList(alSym("=="), alList(alSym("and"), alSym("st2"), 2097152), 0), alList(alSym("=="), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alSym("tslot")), 0), alSym("want_gen"))), alList(alSym("ret"), alList(alSym("data"), "acr_d_reactor_empty"))))), alList(alSym("ret"), alList(nil)))))))))))))
}

// Return Alien-S v2 routines for owned-handle TCP reads: the worker scratch-region lookup, the stack-buffer entry for
// threads with no ACR worker, and the shared receive loop.
// local
func xaAcrReactorTcpReadCoreRoutines() any {
	return []any{[]any{
		alSym("routine"),
		"rt_acr_tcp_rbuf",
		nil,
		alSym("->"),
		[]any{alSym("i64")},
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("let*"),
			[]any{
				[]any{alSym("slot"), alSym("i64"), []any{alSym("sym-addr"), "acr_tcp_rbufs"}},
				[]any{
					alSym("pages"),
					alSym("i64"),
					[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("slot")}, 0},
				},
				[]any{
					alSym("cw"),
					alSym("i64"),
					[]any{
						alSym("load"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("tc-load"), alSym("base")}, 122896}},
						0,
					},
				},
				[]any{
					alSym("warr"),
					alSym("i64"),
					[]any{
						alSym("load-acq"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_workers_ptr"}},
						0,
					},
				},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("=="), alSym("cw"), 0},
					[]any{alSym("u<"), alSym("cw"), alSym("warr")},
					[]any{alSym("u>="), []any{alSym("-"), alSym("cw"), alSym("warr")}, 49152},
				},
				[]any{alSym("ret"), 0},
			},
			[]any{
				alSym("if"),
				[]any{alSym("=="), alSym("pages"), 0},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("m"),
							alSym("i64"),
							[]any{alSym("sys"), alSym("mmap"), 0, 50200576, 3, 16418, -1, 0},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("or"), []any{alSym("<="), alSym("m"), 0}, []any{alSym("u>"), alSym("m"), -4096}},
						[]any{alSym("ret"), 0},
					},
					[]any{
						alSym("impl"),
						[]any{alSym("linux-kernel"), []any{alSym("call"), "rt_acr_madvise", alSym("m"), 50200576, 15}},
						[]any{alSym("portable"), []any{alSym("progn")}},
					},
					[]any{
						alSym("let-mv"),
						[]any{[]any{alSym("seen"), alSym("i64")}, []any{alSym("ok"), alSym("b1")}},
						[]any{alSym("cas"), alSym("i64"), []any{alSym("i64->ptr"), alSym("slot")}, 0, 0, alSym("m")},
						[]any{
							alSym("if"),
							alSym("ok"),
							[]any{alSym("set!"), alSym("pages"), alSym("m")},
							[]any{
								alSym("progn"),
								[]any{alSym("sys-void"), alSym("munmap"), alSym("m"), 50200576},
								[]any{alSym("set!"), alSym("pages"), alSym("seen")},
							},
						},
					},
				},
			},
			[]any{
				alSym("ret"),
				[]any{
					alSym("+"),
					alSym("pages"),
					[]any{alSym("shl"), []any{alSym("shr"), []any{alSym("-"), alSym("cw"), alSym("warr")}, 6}, 16},
				},
			},
		},
	}, []any{
		alSym("routine"),
		"rt_acr_tcp_read_stk",
		[]any{
			[]any{alSym("fd_val"), alSym("val")},
			[]any{alSym("max_bytes_val"), alSym("val")},
			[]any{alSym("timeout_ms_val"), alSym("val")},
		},
		alSym("->"),
		[]any{alSym("val")},
		[]any{
			alSym("let"),
			[]any{[]any{alSym("sbuf"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 4096}}}},
			[]any{
				alSym("ret"),
				[]any{
					alSym("call"),
					"rt_acr_tcp_read_core",
					alSym("fd_val"),
					alSym("max_bytes_val"),
					alSym("timeout_ms_val"),
					alSym("sbuf"),
				},
			},
		},
	}, []any{alSym("routine"), "rt_acr_tcp_read_core", []any{
		[]any{alSym("fd_val"), alSym("val")},
		[]any{alSym("max_bytes_val"), alSym("val")},
		[]any{alSym("timeout_ms_val"), alSym("val")},
		[]any{alSym("sbuf"), alSym("i64")},
	}, alSym("->"), []any{alSym("val")}, []any{alSym("call-void"), "rt_w1s_chk_cap", 8}, []any{alSym("let"), []any{
		[]any{alSym("fw"), alSym("i64"), []any{alSym("val->i64"), alSym("fd_val")}},
		[]any{alSym("mw"), alSym("i64"), []any{alSym("val->i64"), alSym("max_bytes_val")}},
		[]any{alSym("tw"), alSym("i64"), []any{alSym("val->i64"), alSym("timeout_ms_val")}},
	}, []any{
		alSym("if"),
		[]any{
			alSym("or"),
			[]any{alSym("!="), []any{alSym("and"), alSym("fw"), 7}, 0},
			[]any{alSym("!="), []any{alSym("and"), alSym("mw"), 7}, 0},
			[]any{alSym("!="), []any{alSym("and"), alSym("tw"), 7}, 0},
		},
		[]any{
			alSym("progn"),
			[]any{alSym("call-void"), "rt_err_not_num"},
			[]any{alSym("ret"), []any{nil}},
		},
	}, []any{alSym("let"), []any{
		[]any{alSym("max_b"), alSym("i64"), []any{alSym("sar"), alSym("mw"), 3}},
		[]any{alSym("tmo_ms"), alSym("i64"), []any{alSym("sar"), alSym("tw"), 3}},
		[]any{alSym("th"), alSym("i64"), []any{alSym("sar"), alSym("fw"), 3}},
	}, []any{
		alSym("if"),
		[]any{
			alSym("or"),
			[]any{alSym("<"), alSym("max_b"), 0},
			[]any{alSym(">"), alSym("max_b"), 16777216},
		},
		[]any{alSym("ret"), []any{nil}},
	}, []any{
		alSym("if"),
		[]any{
			alSym("and"),
			[]any{alSym("=="), alSym("sbuf"), 0},
			[]any{alSym(">"), alSym("max_b"), 0},
			[]any{alSym("<="), alSym("max_b"), 65536},
			[]any{alSym(">="), alSym("th"), 1048576},
			[]any{alSym("u<"), alSym("th"), 1152921504606846976},
		},
		[]any{
			alSym("let"),
			[]any{
				[]any{
					alSym("pins"),
					alSym("i64"),
					[]any{
						alSym("load-acq"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_tcp_fd_pins"}},
						0,
					},
				},
				[]any{
					alSym("tbl_p"),
					alSym("i64"),
					[]any{
						alSym("load-acq"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_tcp_fd_tbl"}},
						0,
					},
				},
				[]any{
					alSym("cw_p"),
					alSym("i64"),
					[]any{
						alSym("load"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("tc-load"), alSym("base")}, 122896}},
						0,
					},
				},
				[]any{
					alSym("upb_on"),
					alSym("i64"),
					[]any{
						alSym("load-acq"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_uring_pbuf_on"}},
						0,
					},
				},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("and"),
					[]any{alSym("!="), alSym("pins"), 0},
					[]any{alSym("!="), alSym("tbl_p"), 0},
					[]any{alSym("!="), alSym("cw_p"), 0},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("st0"),
							alSym("i64"),
							[]any{
								alSym("load-acq"),
								alSym("i64"),
								[]any{
									alSym("i64->ptr"),
									[]any{
										alSym("+"),
										alSym("tbl_p"),
										[]any{alSym("shl"), []any{alSym("and"), alSym("th"), 1048575}, 6},
									},
								},
								8,
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym("!="), []any{alSym("and"), alSym("st0"), 4194304}, 0},
							[]any{
								alSym("=="),
								[]any{alSym("and"), []any{alSym("shr"), alSym("st0"), 54}, 511},
								[]any{
									alSym("+"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cw_p")}, 72},
									1,
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("upb_on"), 0},
							[]any{
								alSym("tailcall"),
								"rt_acr_tcp_read_pinned",
								alSym("th"),
								alSym("max_b"),
								alSym("tmo_ms"),
								alSym("pins"),
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym("<="), alSym("max_b"), 4096},
									[]any{
										alSym("or"),
										[]any{alSym("<"), alSym("tmo_ms"), 0},
										[]any{alSym(">="), alSym("tmo_ms"), 50},
									},
								},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("ur"),
											alSym("val"),
											[]any{
												alSym("call"),
												"rt_acr_upb_read_pinned",
												alSym("th"),
												alSym("max_b"),
												alSym("tmo_ms"),
												alSym("pins"),
											},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("!="), []any{alSym("val->i64"), alSym("ur")}, 0},
										[]any{alSym("ret"), alSym("ur")},
									},
								},
							},
						},
					},
				},
			},
		},
	}, []any{alSym("let"), []any{[]any{alSym("fd"), alSym("i64"), []any{alSym("call"), "rt_acr_tcp_fd_get", alSym("th")}}}, []any{alSym("if"), []any{alSym("<"), alSym("fd"), 0}, []any{alSym("ret"), []any{nil}}}, []any{
		alSym("if"),
		[]any{alSym("=="), alSym("max_b"), 0},
		[]any{
			alSym("progn"),
			[]any{alSym("call-void"), "rt_acr_tcp_fd_put", alSym("th")},
			[]any{alSym("ret"), []any{alSym("data"), "acr_d_reactor_empty"}},
		},
	}, []any{
		alSym("let"),
		[]any{
			[]any{
				alSym("u"),
				alSym("val"),
				[]any{
					alSym("call"),
					"rt_acr_upb_read",
					alSym("th"),
					alSym("fd"),
					alSym("max_b"),
					alSym("tmo_ms"),
				},
			},
		},
		[]any{
			alSym("if"),
			[]any{alSym("!="), []any{alSym("val->i64"), alSym("u")}, 0},
			[]any{alSym("ret"), alSym("u")},
		},
	}, []any{
		alSym("let*"),
		[]any{
			[]any{alSym("buf"), alSym("i64"), 0},
			[]any{alSym("mcap"), alSym("i64"), 0},
			[]any{alSym("deadline"), alSym("i64"), -1},
			[]any{alSym("rc"), alSym("i64"), -1},
			[]any{
				alSym("tslot"),
				alSym("i64"),
				[]any{
					alSym("+"),
					[]any{
						alSym("load-acq"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_tcp_fd_tbl"}},
						0,
					},
					[]any{alSym("shl"), []any{alSym("and"), alSym("th"), 1048575}, 6},
				},
			},
			[]any{alSym("epp"), alSym("i64"), []any{alSym("call"), "rt_acr_reactor_fdep_ptr", alSym("fd")}},
			[]any{
				alSym("dtok"),
				alSym("i64"),
				[]any{
					alSym("if"),
					[]any{
						alSym("=="),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tslot")}, 24},
						1,
					},
					[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tslot")}, 16},
					0,
				},
			},
			[]any{
				alSym("wtok"),
				alSym("i64"),
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("!="), alSym("dtok"), 0},
						[]any{alSym("!="), alSym("epp"), 0},
						[]any{alSym("!="), alSym("tmo_ms"), 0},
					},
					alSym("dtok"),
					0,
				},
			},
			[]any{alSym("dlp"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 8}}},
			[]any{alSym("rel_used"), alSym("i64"), 0},
		},
		[]any{
			alSym("if"),
			[]any{alSym("!="), alSym("dtok"), 0},
			[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tslot")}, 16, 0},
		},
		[]any{
			alSym("if"),
			[]any{
				alSym("<="),
				alSym("max_b"),
				[]any{alSym("if"), []any{alSym("=="), alSym("sbuf"), 0}, 65536, 4096},
			},
			[]any{alSym("set!"), alSym("buf"), alSym("sbuf")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("cap"),
						alSym("i64"),
						[]any{alSym("and"), []any{alSym("+"), alSym("max_b"), 4095}, -4096},
					},
					[]any{
						alSym("m"),
						alSym("i64"),
						[]any{alSym("sys"), alSym("mmap"), 0, alSym("cap"), 3, 34, -1, 0},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("or"), []any{alSym("<="), alSym("m"), 0}, []any{alSym("u>"), alSym("m"), -4096}},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_acr_tcp_fd_put", alSym("th")},
						[]any{alSym("ret"), []any{nil}},
					},
				},
				[]any{alSym("set!"), alSym("buf"), alSym("m")},
				[]any{alSym("set!"), alSym("mcap"), alSym("cap")},
			},
		},
		[]any{
			alSym("while"),
			[]any{alSym("=="), 1, 1},
			[]any{
				alSym("if"),
				[]any{
					alSym("and"),
					[]any{alSym("=="), alSym("sbuf"), 0},
					[]any{alSym("=="), alSym("mcap"), 0},
					[]any{alSym("=="), alSym("wtok"), 0},
				},
				[]any{
					alSym("progn"),
					[]any{alSym("set!"), alSym("buf"), []any{alSym("call"), "rt_acr_tcp_rbuf"}},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("buf"), 0},
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_acr_tcp_fd_put", alSym("th")},
							[]any{alSym("ret"), []any{nil}},
						},
					},
				},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("e0"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("epp"), 0},
							0,
							[]any{
								alSym("zext"),
								alSym("i64"),
								[]any{alSym("load-acq"), alSym("i32"), []any{alSym("i64->ptr"), alSym("epp")}, 0},
							},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("!="), alSym("wtok"), 0},
						[]any{alSym("!="), alSym("e0"), []any{alSym("-"), alSym("wtok"), 1}},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("set!"), alSym("wtok"), 0},
						[]any{
							alSym("if"),
							[]any{alSym("and"), []any{alSym("=="), alSym("sbuf"), 0}, []any{alSym("=="), alSym("mcap"), 0}},
							[]any{
								alSym("progn"),
								[]any{alSym("set!"), alSym("buf"), []any{alSym("call"), "rt_acr_tcp_rbuf"}},
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("buf"), 0},
									[]any{
										alSym("progn"),
										[]any{alSym("call-void"), "rt_acr_tcp_fd_put", alSym("th")},
										[]any{alSym("ret"), []any{nil}},
									},
								},
							},
						},
					},
				},
				[]any{
					alSym("set!"),
					alSym("rc"),
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("wtok"), 0},
						-11,
						[]any{alSym("sys"), alSym("recvfrom"), alSym("fd"), alSym("buf"), alSym("max_b"), 64, 0, 0},
					},
				},
				[]any{alSym("if"), []any{alSym("=="), alSym("rc"), -4}, []any{alSym("continue")}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("rc"), -11},
					[]any{
						alSym("progn"),
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym(">"), alSym("rc"), 0},
								[]any{alSym("<"), alSym("rc"), alSym("max_b")},
								[]any{alSym("!="), alSym("epp"), 0},
								[]any{alSym("<"), alSym("e0"), 2147483648},
								[]any{
									alSym("=="),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tslot")}, 24},
									1,
								},
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), alSym("tslot")},
								16,
								[]any{alSym("+"), alSym("e0"), 1},
							},
						},
						[]any{alSym("break")},
					},
				},
			},
			[]any{alSym("if"), []any{alSym("=="), alSym("tmo_ms"), 0}, []any{alSym("break")}},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("wdl"), alSym("i64"), -1},
					[]any{alSym("tk"), alSym("i64"), alSym("wtok")},
					[]any{alSym("relp"), alSym("i64"), 0},
				},
				[]any{alSym("set!"), alSym("wtok"), 0},
				[]any{
					alSym("if"),
					[]any{alSym(">"), alSym("tmo_ms"), 0},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("rel_used"), 0},
						[]any{
							alSym("progn"),
							[]any{alSym("set!"), alSym("rel_used"), 1},
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), alSym("dlp")},
								0,
								[]any{
									alSym("*"),
									[]any{alSym("if"), []any{alSym(">"), alSym("tmo_ms"), 86400000}, 86400000, alSym("tmo_ms")},
									1000000,
								},
							},
							[]any{alSym("set!"), alSym("relp"), alSym("dlp")},
						},
						[]any{
							alSym("let-mv"),
							[]any{[]any{alSym("d2"), alSym("i64")}, []any{alSym("w2"), alSym("i64")}},
							[]any{alSym("call"), "rt_acr_net_wait_dl", alSym("deadline"), alSym("tmo_ms")},
							[]any{alSym("set!"), alSym("deadline"), alSym("d2")},
							[]any{alSym("set!"), alSym("wdl"), alSym("w2")},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym(">"), alSym("tmo_ms"), 0},
						[]any{alSym("=="), alSym("relp"), 0},
						[]any{alSym("<"), alSym("wdl"), 0},
					},
					[]any{alSym("break")},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("wr"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("relp"), 0},
								[]any{
									alSym("call"),
									"rt_acr_reactor_wait_fd_rel",
									alSym("fd"),
									1,
									alSym("relp"),
									[]any{alSym("+"), alSym("th"), 1},
									alSym("tk"),
								},
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("tk"), 0},
									[]any{
										alSym("call"),
										"rt_acr_reactor_wait_fd_dl",
										alSym("fd"),
										1,
										alSym("wdl"),
										[]any{alSym("+"), alSym("th"), 1},
									},
									[]any{
										alSym("call"),
										"rt_acr_reactor_wait_fd_tok",
										alSym("fd"),
										1,
										alSym("wdl"),
										[]any{alSym("+"), alSym("th"), 1},
										alSym("tk"),
									},
								},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("relp"), 0},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("d"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("dlp")}, 0},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym(">"), alSym("d"), 0},
								[]any{alSym("set!"), alSym("deadline"), alSym("d")},
							},
						},
					},
					[]any{alSym("if"), []any{alSym("<="), alSym("wr"), 0}, []any{alSym("break")}},
				},
			},
		},
		[]any{
			alSym("if"),
			[]any{
				alSym("and"),
				[]any{alSym("=="), alSym("rc"), 0},
				[]any{
					alSym("!="),
					[]any{
						alSym("and"),
						[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tslot")}, 8},
						2097152,
					},
					0,
				},
			},
			[]any{alSym("set!"), alSym("rc"), -1},
		},
		[]any{alSym("call-void"), "rt_acr_tcp_fd_put", alSym("th")},
		[]any{
			alSym("if"),
			[]any{alSym("<="), alSym("rc"), 0},
			[]any{
				alSym("progn"),
				[]any{
					alSym("if"),
					[]any{alSym(">"), alSym("mcap"), 0},
					[]any{alSym("sys-void"), alSym("munmap"), alSym("buf"), alSym("mcap")},
				},
				[]any{
					alSym("ret"),
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("rc"), 0},
						[]any{alSym("data"), "acr_d_reactor_empty"},
						[]any{nil},
					},
				},
			},
		},
		[]any{
			alSym("let"),
			[]any{
				[]any{
					alSym("out"),
					alSym("val"),
					[]any{alSym("call"), "rt_w1s_str_from_buf", alSym("buf"), alSym("rc")},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym(">"), alSym("mcap"), 0},
				[]any{alSym("sys-void"), alSym("munmap"), alSym("buf"), alSym("mcap")},
			},
			[]any{alSym("ret"), alSym("out")},
		},
	}}}}}}
}

// Assemble the worker scratch-region, pinned fast-path, stack-buffer, and general TCP read routines.
func xaAcrReactorTcpReadRoutines() any {
	return xaAcrReactorConcat(
		[]any{
			xaAcrReactorTcpPinnedRoutines(),
			xaAcrReactorTcpUpbPinnedRoutines(),
			xaAcrReactorTcpReadCoreRoutines(),
		},
	)
}

// Return Alien-S v2 routines for the owned-handle TCP peer address query.
func xaAcrReactorTcpPeerRoutines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_tcp_peer_format",
			[]any{
				[]any{alSym("ip"), alSym("val")},
				[]any{alSym("family"), alSym("i64")},
				[]any{alSym("port"), alSym("i64")},
				[]any{alSym("mapped"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("buf"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 64}}},
					[]any{alSym("p"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("buf")}},
					[]any{alSym("raw"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("ip")}, 2}},
					[]any{
						alSym("n"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("raw")}, 8},
					},
					[]any{alSym("pos"), alSym("i64"), 64},
					[]any{alSym("rem"), alSym("i64"), alSym("port")},
				},
				[]any{
					alSym("while"),
					[]any{alSym("=="), 1, 1},
					[]any{alSym("set!"), alSym("pos"), []any{alSym("-"), alSym("pos"), 1}},
					[]any{
						alSym("store"),
						alSym("i8"),
						alSym("p"),
						alSym("pos"),
						[]any{
							alSym("trunc"),
							alSym("i8"),
							[]any{alSym("+"), 48, []any{alSym("urem"), alSym("rem"), 10}},
						},
					},
					[]any{alSym("set!"), alSym("rem"), []any{alSym("udiv"), alSym("rem"), 10}},
					[]any{alSym("if"), []any{alSym("=="), alSym("rem"), 0}, []any{alSym("break")}},
				},
				[]any{alSym("set!"), alSym("pos"), []any{alSym("-"), alSym("pos"), 1}},
				[]any{
					alSym("store"),
					alSym("i8"),
					alSym("p"),
					alSym("pos"),
					[]any{alSym("trunc"), alSym("i8"), 58},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("family"), 10},
					[]any{
						alSym("progn"),
						[]any{alSym("set!"), alSym("pos"), []any{alSym("-"), alSym("pos"), 1}},
						[]any{
							alSym("store"),
							alSym("i8"),
							alSym("p"),
							alSym("pos"),
							[]any{alSym("trunc"), alSym("i8"), 93},
						},
					},
				},
				[]any{alSym("set!"), alSym("pos"), []any{alSym("-"), alSym("pos"), alSym("n")}},
				[]any{
					alSym("memcpy"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("buf"), alSym("pos")}},
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("raw"), 16}},
					alSym("n"),
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("mapped"), 0},
					[]any{
						alSym("progn"),
						[]any{alSym("set!"), alSym("pos"), []any{alSym("-"), alSym("pos"), 7}},
						[]any{
							alSym("memcpy"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("buf"), alSym("pos")}},
							[]any{
								alSym("i64->ptr"),
								[]any{alSym("val->i64"), []any{alSym("data"), "acr_d_tcp_peer_mapped"}},
							},
							7,
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("family"), 10},
					[]any{
						alSym("progn"),
						[]any{alSym("set!"), alSym("pos"), []any{alSym("-"), alSym("pos"), 1}},
						[]any{
							alSym("store"),
							alSym("i8"),
							alSym("p"),
							alSym("pos"),
							[]any{alSym("trunc"), alSym("i8"), 91},
						},
					},
				},
				[]any{
					alSym("ret"),
					[]any{
						alSym("call"),
						"rt_w1s_str_from_buf",
						[]any{alSym("+"), alSym("buf"), alSym("pos")},
						[]any{alSym("-"), 64, alSym("pos")},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_tcp_peer_addr",
			[]any{[]any{alSym("fd_val"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("call-void"), "rt_w1s_chk_cap", 8},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("fw"), alSym("i64"), []any{alSym("val->i64"), alSym("fd_val")}}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("fw"), 7}, 0},
					[]any{alSym("ret"), []any{nil}},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("th"), alSym("i64"), []any{alSym("sar"), alSym("fw"), 3}},
						[]any{alSym("fd"), alSym("i64"), []any{alSym("call"), "rt_acr_tcp_fd_get", alSym("th")}},
					},
					[]any{alSym("if"), []any{alSym("<"), alSym("fd"), 0}, []any{alSym("ret"), []any{nil}}},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("tbl"),
								alSym("i64"),
								[]any{
									alSym("load-acq"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_tcp_fd_tbl"}},
									0,
								},
							},
							[]any{
								alSym("ep"),
								alSym("i64"),
								[]any{
									alSym("+"),
									alSym("tbl"),
									[]any{alSym("shl"), []any{alSym("and"), alSym("th"), 1048575}, 6},
								},
							},
							[]any{
								alSym("kind"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("tbl"), 0},
									-1,
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ep")}, 24},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("kind"), 1},
							[]any{
								alSym("progn"),
								[]any{alSym("call-void"), "rt_acr_tcp_fd_put", alSym("th")},
								[]any{alSym("ret"), []any{nil}},
							},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{alSym("sa_i"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 32}}},
								[]any{alSym("alen_i"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 8}}},
								[]any{alSym("rc"), alSym("i64"), -1},
							},
							[]any{alSym("memset"), []any{alSym("i64->ptr"), alSym("sa_i")}, 0, 32},
							[]any{
								alSym("store"),
								alSym("i32"),
								[]any{alSym("i64->ptr"), alSym("alen_i")},
								0,
								[]any{alSym("trunc"), alSym("i32"), 32},
							},
							[]any{
								alSym("impl"),
								[]any{
									alSym("windows"),
									[]any{
										alSym("set!"),
										alSym("rc"),
										[]any{alSym("call"), "rt_pal_getpeername", alSym("fd"), alSym("sa_i"), alSym("alen_i")},
									},
								},
								[]any{
									alSym("apple"),
									[]any{
										alSym("set!"),
										alSym("rc"),
										[]any{alSym("call"), "rt_acr_sys_getpeername", alSym("fd"), alSym("sa_i"), alSym("alen_i")},
									},
								},
								[]any{
									alSym("portable"),
									[]any{
										alSym("set!"),
										alSym("rc"),
										[]any{alSym("call"), "rt_acr_sys_getpeername", alSym("fd"), alSym("sa_i"), alSym("alen_i")},
									},
								},
							},
							[]any{alSym("call-void"), "rt_acr_tcp_fd_put", alSym("th")},
							[]any{alSym("if"), []any{alSym("<"), alSym("rc"), 0}, []any{alSym("ret"), []any{nil}}},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("alen"),
										alSym("i64"),
										[]any{
											alSym("zext"),
											alSym("i64"),
											[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("alen_i")}, 0},
										},
									},
									[]any{
										alSym("fam"),
										alSym("i64"),
										[]any{
											alSym("zext"),
											alSym("i64"),
											[]any{alSym("load"), alSym("i16"), []any{alSym("i64->ptr"), alSym("sa_i")}, 0},
										},
									},
									[]any{
										alSym("port"),
										alSym("i64"),
										[]any{
											alSym("or"),
											[]any{
												alSym("shl"),
												[]any{
													alSym("zext"),
													alSym("i64"),
													[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("sa_i")}, 2},
												},
												8,
											},
											[]any{
												alSym("zext"),
												alSym("i64"),
												[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("sa_i")}, 3},
											},
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("and"), []any{alSym("=="), alSym("fam"), 2}, []any{alSym(">="), alSym("alen"), 16}},
									[]any{
										alSym("tailcall"),
										"rt_acr_tcp_peer_format",
										[]any{alSym("call"), "rt_acr_fmt_ipv4", []any{alSym("+"), alSym("sa_i"), 4}},
										alSym("fam"),
										alSym("port"),
										0,
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("and"), []any{alSym("=="), alSym("fam"), 10}, []any{alSym(">="), alSym("alen"), 28}},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("addr"),
												alSym("ptr"),
												[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("sa_i"), 8}},
											},
										},
										[]any{
											alSym("if"),
											[]any{
												alSym("and"),
												[]any{alSym("=="), []any{alSym("load"), alSym("i64"), alSym("addr"), 0}, 0},
												[]any{
													alSym("=="),
													[]any{alSym("load"), alSym("i16"), alSym("addr"), 8},
													[]any{alSym("trunc"), alSym("i16"), 0},
												},
												[]any{
													alSym("=="),
													[]any{alSym("load"), alSym("i16"), alSym("addr"), 10},
													[]any{alSym("trunc"), alSym("i16"), 65535},
												},
											},
											[]any{
												alSym("tailcall"),
												"rt_acr_tcp_peer_format",
												[]any{alSym("call"), "rt_acr_fmt_ipv4", []any{alSym("+"), alSym("sa_i"), 20}},
												alSym("fam"),
												alSym("port"),
												1,
											},
											[]any{
												alSym("tailcall"),
												"rt_acr_tcp_peer_format",
												[]any{alSym("call"), "rt_acr_fmt_ipv6", []any{alSym("+"), alSym("sa_i"), 8}},
												alSym("fam"),
												alSym("port"),
												0,
											},
										},
									},
								},
								[]any{alSym("ret"), []any{nil}},
							},
						},
					},
				},
			},
		},
	}
}

