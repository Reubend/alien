// [Alien pure view (go) | 22 fns, 0 structs | 0 effectful]
package alien

// Alien semantics helpers used below
type AlSym string

func alSym(s string) AlSym { return AlSym(s) }
func alList(xs ...any) []any { return xs }
func alQuasiquote(x any) any { return x }
func alUnquote(x any) any { return x }
func alUnquoteSplice(x any) any { return x }

// Emit the monotonic clock, shard and per-fd record lookups, home locking and re-homing.
// local
func xaAcrReactorCoreShardRoutines() any {
	return []any{[]any{
		alSym("routine"),
		"rt_acr_monotonic_ns",
		[]any{[]any{alSym("unused"), alSym("val")}},
		alSym("->"),
		[]any{alSym("val")},
		[]any{alSym("call-void"), "rt_w1s_chk_cap", 1},
		[]any{
			alSym("let"),
			[]any{[]any{alSym("now"), alSym("i64"), []any{alSym("call"), "rt_acr_now_ns"}}},
			[]any{
				alSym("if"),
				[]any{
					alSym("and"),
					[]any{alSym(">="), alSym("now"), 0},
					[]any{alSym("=="), []any{alSym("sar"), []any{alSym("shl"), alSym("now"), 3}, 3}, alSym("now")},
				},
				[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("now"), 3}}},
			},
			[]any{
				alSym("ret"),
				[]any{
					alSym("call-rt"),
					"rt_u64_to_val",
					[]any{alSym("if"), []any{alSym("<"), alSym("now"), 0}, 0, alSym("now")},
				},
			},
		},
	}, []any{
		alSym("routine"),
		"rt_acr_reactor_shard_ptr",
		[]any{[]any{alSym("fd"), alSym("i64")}},
		alSym("->"),
		[]any{alSym("i64")},
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("let"),
			[]any{[]any{alSym("hp"), alSym("i64"), []any{alSym("call"), "rt_acr_reactor_fdsh_ptr", alSym("fd")}}},
			[]any{
				alSym("if"),
				[]any{alSym("!="), alSym("hp"), 0},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("h"),
							alSym("i64"),
							[]any{
								alSym("and"),
								[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("hp")}, 0},
								65535,
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym(">"), alSym("h"), 0},
						[]any{
							alSym("ret"),
							[]any{
								alSym("+"),
								[]any{
									alSym("load-acq"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_reactor_wshards"}},
									0,
								},
								[]any{alSym("shl"), []any{alSym("-"), alSym("h"), 1}, 7},
							},
						},
					},
				},
			},
		},
		[]any{alSym("tailcall"), "rt_acr_reactor_default_shard", alSym("fd")},
	}, []any{
		alSym("routine"),
		"rt_acr_reactor_default_shard",
		[]any{[]any{alSym("fd"), alSym("i64")}},
		alSym("->"),
		[]any{alSym("i64")},
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("let*"),
			[]any{
				[]any{
					alSym("ns"),
					alSym("i64"),
					[]any{
						alSym("load-acq"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_reactor_nshards"}},
						0,
					},
				},
				[]any{
					alSym("base"),
					alSym("i64"),
					[]any{
						alSym("load-acq"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_reactor_shard_base"}},
						0,
					},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym("or"), []any{alSym("<="), alSym("ns"), 0}, []any{alSym("=="), alSym("base"), 0}},
				[]any{alSym("ret"), 0},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("mask"), alSym("i64"), []any{alSym("-"), alSym("ns"), 1}},
					[]any{
						alSym("nfd"),
						alSym("i64"),
						[]any{alSym("if"), []any{alSym("<"), alSym("fd"), 0}, 0, alSym("fd")},
					},
					[]any{
						alSym("idx"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{alSym("=="), []any{alSym("and"), alSym("ns"), alSym("mask")}, 0},
							[]any{alSym("and"), alSym("nfd"), alSym("mask")},
							[]any{alSym("urem"), alSym("nfd"), alSym("ns")},
						},
					},
				},
				[]any{alSym("ret"), []any{alSym("+"), alSym("base"), []any{alSym("shl"), alSym("idx"), 7}}},
			},
		},
	}, []any{
		alSym("routine"),
		"rt_acr_reactor_fdsh_ptr",
		[]any{[]any{alSym("fd"), alSym("i64")}},
		alSym("->"),
		[]any{alSym("i64")},
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("if"),
			[]any{alSym("or"), []any{alSym("<"), alSym("fd"), 0}, []any{alSym(">="), alSym("fd"), 1048576}},
			[]any{alSym("ret"), 0},
		},
		[]any{
			alSym("let"),
			[]any{
				[]any{
					alSym("tbl"),
					alSym("i64"),
					[]any{
						alSym("load-acq"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_reactor_fdst"}},
						0,
					},
				},
			},
			[]any{alSym("if"), []any{alSym("=="), alSym("tbl"), 0}, []any{alSym("ret"), 0}},
			[]any{
				alSym("ret"),
				[]any{alSym("+"), []any{alSym("+"), alSym("tbl"), 16}, []any{alSym("shl"), alSym("fd"), 6}},
			},
		},
	}, []any{
		alSym("routine"),
		"rt_acr_reactor_lock_home",
		[]any{[]any{alSym("fd"), alSym("i64")}},
		alSym("->"),
		[]any{alSym("i64")},
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("let"),
			[]any{[]any{alSym("hp"), alSym("i64"), []any{alSym("call"), "rt_acr_reactor_fdsh_ptr", alSym("fd")}}},
			[]any{
				alSym("while"),
				[]any{alSym("=="), 1, 1},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("sp"), alSym("i64"), []any{alSym("call"), "rt_acr_reactor_shard_ptr", alSym("fd")}}},
					[]any{alSym("call-void"), "rt_spin_lock", alSym("sp")},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym("=="), []any{alSym("call"), "rt_acr_reactor_shard_ptr", alSym("fd")}, alSym("sp")},
							[]any{
								alSym("or"),
								[]any{
									alSym("!="),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sp")}, 64},
									0,
								},
								[]any{alSym("!="), []any{alSym("call"), "rt_acr_reactor_claim_fallback", alSym("hp")}, 0},
							},
						},
						[]any{alSym("ret"), alSym("sp")},
					},
					[]any{alSym("call-void"), "rt_spin_unlock", alSym("sp")},
				},
			},
		},
		[]any{alSym("ret"), 0},
	}, []any{
		alSym("routine"),
		"rt_acr_reactor_claim_fallback",
		[]any{[]any{alSym("hp"), alSym("i64")}},
		alSym("->"),
		[]any{alSym("i64")},
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{alSym("if"), []any{alSym("=="), alSym("hp"), 0}, []any{alSym("ret"), 1}},
		[]any{
			alSym("let"),
			[]any{
				[]any{
					alSym("cell"),
					alSym("i64"),
					[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("hp")}, 0},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym("!="), alSym("cell"), 0},
				[]any{
					alSym("ret"),
					[]any{alSym("if"), []any{alSym("=="), []any{alSym("and"), alSym("cell"), 65535}, 0}, 1, 0},
				},
			},
		},
		[]any{
			alSym("let-mv"),
			[]any{[]any{alSym("_seen"), alSym("i64")}, []any{alSym("ok"), alSym("b1")}},
			[]any{alSym("cas"), alSym("i64"), []any{alSym("i64->ptr"), alSym("hp")}, 0, 0, 16777216},
			[]any{alSym("ret"), []any{alSym("if"), alSym("ok"), 1, 0}},
		},
	}, []any{alSym("routine"), "rt_acr_reactor_rehome", []any{
		[]any{alSym("sp"), alSym("i64")},
		[]any{alSym("fd"), alSym("i64")},
		[]any{alSym("hp"), alSym("i64")},
		[]any{alSym("cell"), alSym("i64")},
		[]any{alSym("want"), alSym("i64")},
		[]any{alSym("local_p"), alSym("i64")},
	}, alSym("->"), []any{alSym("i64")}, []any{alSym("attrs"), alSym("noguard")}, []any{alSym("let"), []any{
		[]any{
			alSym("base"),
			alSym("i64"),
			[]any{
				alSym("load-acq"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_reactor_wshards"}},
				0,
			},
		},
	}, []any{
		alSym("if"),
		[]any{
			alSym("or"),
			[]any{alSym("=="), alSym("base"), 0},
			[]any{
				alSym(">"),
				alSym("want"),
				[]any{
					alSym("load-acq"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_reactor_nwshards"}},
					0,
				},
			},
		},
		[]any{alSym("ret"), 0},
	}, []any{
		alSym("if"),
		[]any{
			alSym("and"),
			[]any{
				alSym("=="),
				[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sp")}, 64},
				0,
			},
			[]any{
				alSym("!="),
				[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sp")}, 40},
				0,
			},
		},
		[]any{alSym("ret"), 0},
	}, []any{
		alSym("if"),
		[]any{
			alSym("!="),
			[]any{
				alSym("load"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), []any{alSym("call"), "rt_acr_reactor_fdwt_ptr", alSym("fd")}},
				0,
			},
			0,
		},
		[]any{alSym("ret"), 0},
	}, []any{
		alSym("if"),
		[]any{alSym("!="), []any{alSym("call"), "rt_acr_uring_handoff_locked", alSym("sp")}, 0},
		[]any{alSym("ret"), 0},
	}, []any{
		alSym("if"),
		[]any{alSym("!="), []any{alSym("call"), "rt_acr_upb_pinned", alSym("sp"), alSym("fd")}, 0},
		[]any{alSym("ret"), 0},
	}, []any{
		alSym("let*"),
		[]any{
			[]any{alSym("stp"), alSym("i64"), []any{alSym("call"), "rt_acr_reactor_fdst_ptr", alSym("fd")}},
			[]any{
				alSym("wt"),
				alSym("i64"),
				[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("stp")}, 24},
			},
			[]any{
				alSym("st"),
				alSym("i64"),
				[]any{
					alSym("zext"),
					alSym("i64"),
					[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("stp")}, 0},
				},
			},
			[]any{
				alSym("r"),
				alSym("i64"),
				[]any{
					alSym("if"),
					[]any{
						alSym("=="),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sp")}, 64},
						0,
					},
					0,
					[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sp")}, 48},
				},
			},
			[]any{
				alSym("nsb"),
				alSym("i64"),
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("want"), 0},
					[]any{alSym("call"), "rt_acr_reactor_default_shard", alSym("fd")},
					[]any{alSym("+"), alSym("base"), []any{alSym("shl"), []any{alSym("-"), alSym("want"), 1}, 7}},
				},
			},
		},
		[]any{
			alSym("if"),
			[]any{alSym("and"), []any{alSym("!="), alSym("wt"), 0}, []any{alSym("!="), alSym("want"), 0}},
			[]any{
				alSym("progn"),
				[]any{
					alSym("if"),
					[]any{alSym("=="), []any{alSym("and"), alSym("cell"), 16711680}, 0},
					[]any{
						alSym("progn"),
						[]any{
							alSym("store-rel"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), alSym("hp")},
							0,
							[]any{alSym("+"), alSym("cell"), 65536},
						},
						[]any{alSym("ret"), 0},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{
							alSym("!="),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sp")}, 64},
							0,
						},
						[]any{
							alSym(">"),
							[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("nsb")}, 32},
							[]any{
								alSym("+"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sp")}, 32},
								1,
							},
						},
					},
					[]any{alSym("ret"), 0},
				},
			},
		},
		[]any{
			alSym("if"),
			[]any{
				alSym("and"),
				[]any{alSym("!="), alSym("wt"), 0},
				[]any{
					alSym("!="),
					[]any{alSym("call"), "rt_acr_uring_forget_locked", alSym("sp"), alSym("fd")},
					0,
				},
			},
			[]any{alSym("ret"), 3},
		},
		[]any{
			alSym("if"),
			[]any{
				alSym("or"),
				[]any{alSym("!="), alSym("wt"), 0},
				[]any{
					alSym("and"),
					[]any{alSym("!="), alSym("r"), 0},
					[]any{alSym("=="), []any{alSym("and"), alSym("st"), 128}, 0},
				},
			},
			[]any{
				alSym("progn"),
				[]any{
					alSym("store"),
					alSym("i32"),
					[]any{alSym("i64->ptr"), alSym("stp")},
					0,
					[]any{
						alSym("trunc"),
						alSym("i32"),
						[]any{
							alSym("or"),
							[]any{alSym("and"), alSym("st"), -224},
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym("!="), alSym("r"), 0},
									[]any{
										alSym("!="),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 296},
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 288},
									},
								},
								32,
								0,
							},
						},
					},
				},
				[]any{
					alSym("store-rel"),
					alSym("i32"),
					[]any{alSym("i64->ptr"), alSym("stp")},
					4,
					[]any{
						alSym("trunc"),
						alSym("i32"),
						[]any{
							alSym("+"),
							[]any{
								alSym("zext"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("stp")}, 4},
							},
							1,
						},
					},
				},
			},
		},
		[]any{
			alSym("if"),
			[]any{alSym("!="), alSym("wt"), 0},
			[]any{
				alSym("progn"),
				[]any{
					alSym("store-rel"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), alSym("hp")},
					0,
					[]any{alSym("if"), []any{alSym("=="), alSym("want"), 0}, 16777216, alSym("want")},
				},
				[]any{alSym("ret"), 1},
			},
		},
		[]any{
			alSym("if"),
			[]any{alSym("=="), []any{alSym("and"), alSym("st"), 128}, 0},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("nws"),
						alSym("i64"),
						[]any{
							alSym("load-acq"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_reactor_nwshards"}},
							0,
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("=="), alSym("want"), 0},
						[]any{alSym("<="), alSym("nws"), 1},
						[]any{alSym("!="), alSym("local_p"), 0},
					},
					[]any{
						alSym("progn"),
						[]any{
							alSym("store-rel"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), alSym("hp")},
							0,
							[]any{alSym("if"), []any{alSym("=="), alSym("want"), 0}, 16777216, alSym("want")},
						},
						[]any{alSym("ret"), 1},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("!="),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sp")}, 64},
						0,
					},
					[]any{alSym("ret"), 0},
				},
				[]any{
					alSym("store-rel"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), alSym("hp")},
					0,
					[]any{
						alSym("+"),
						[]any{
							alSym("urem"),
							[]any{
								alSym("xadd"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_reactor_home_rr"}},
								0,
								1,
							},
							alSym("nws"),
						},
						1,
					},
				},
				[]any{alSym("ret"), 2},
			},
		},
		[]any{
			alSym("if"),
			[]any{alSym("!="), alSym("want"), 0},
			[]any{
				alSym("progn"),
				[]any{
					alSym("if"),
					[]any{alSym("<"), []any{alSym("and"), alSym("cell"), 16711680}, 196608},
					[]any{
						alSym("progn"),
						[]any{
							alSym("store-rel"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), alSym("hp")},
							0,
							[]any{alSym("+"), alSym("cell"), 65536},
						},
						[]any{alSym("ret"), 0},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{
							alSym("!="),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sp")}, 64},
							0,
						},
						[]any{
							alSym(">"),
							[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("nsb")}, 32},
							[]any{
								alSym("+"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sp")}, 32},
								1,
							},
						},
					},
					[]any{alSym("ret"), 0},
				},
			},
		},
		[]any{
			alSym("let"),
			[]any{[]any{alSym("held"), alSym("i64"), 0}},
			[]any{
				alSym("if"),
				[]any{alSym("=="), alSym("want"), 0},
				[]any{
					alSym("progn"),
					[]any{alSym("call-void"), "rt_spin_lock", alSym("nsb")},
					[]any{alSym("set!"), alSym("held"), 1},
				},
				[]any{
					alSym("let-mv"),
					[]any{[]any{alSym("_seen"), alSym("i64")}, []any{alSym("ok"), alSym("b1")}},
					[]any{alSym("cas"), alSym("i64"), []any{alSym("i64->ptr"), alSym("nsb")}, 0, 0, 1},
					[]any{alSym("if"), alSym("ok"), []any{alSym("set!"), alSym("held"), 1}},
				},
			},
			[]any{alSym("if"), []any{alSym("=="), alSym("held"), 0}, []any{alSym("ret"), 0}},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("ev"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 16}}},
					[]any{
						alSym("g1"),
						alSym("i64"),
						[]any{alSym("and"), []any{alSym("+"), []any{alSym("shr"), alSym("st"), 8}, 1}, 16777215},
					},
					[]any{
						alSym("gen"),
						alSym("i64"),
						[]any{alSym("if"), []any{alSym("=="), alSym("g1"), 0}, 1, alSym("g1")},
					},
					[]any{
						alSym("epfd"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("nsb")}, 8},
					},
				},
				[]any{
					alSym("call-void"),
					"rt_acr_reactor_pack_ev",
					alSym("ev"),
					2147491847,
					[]any{alSym("or"), []any{alSym("shl"), alSym("gen"), 32}, []any{alSym("+"), alSym("fd"), 1}},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("rc"),
							alSym("i64"),
							[]any{alSym("call"), "rt_acr_sys_epoll_ctl", alSym("epfd"), 1, alSym("fd"), alSym("ev")},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("rc"), -17},
						[]any{
							alSym("set!"),
							alSym("rc"),
							[]any{alSym("call"), "rt_acr_sys_epoll_ctl", alSym("epfd"), 3, alSym("fd"), alSym("ev")},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("<"), alSym("rc"), 0},
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_spin_unlock", alSym("nsb")},
							[]any{alSym("ret"), 0},
						},
					},
				},
				[]any{
					alSym("call"),
					"rt_acr_sys_epoll_ctl",
					[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sp")}, 8},
					2,
					alSym("fd"),
					0,
				},
				[]any{
					alSym("store"),
					alSym("i32"),
					[]any{alSym("i64->ptr"), alSym("stp")},
					0,
					[]any{
						alSym("trunc"),
						alSym("i32"),
						[]any{alSym("or"), []any{alSym("shl"), alSym("gen"), 8}, []any{alSym("and"), alSym("st"), 255}},
					},
				},
			},
			[]any{
				alSym("store-rel"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), alSym("hp")},
				0,
				[]any{alSym("if"), []any{alSym("=="), alSym("want"), 0}, 16777216, alSym("want")},
			},
			[]any{alSym("call-void"), "rt_spin_unlock", alSym("nsb")},
			[]any{alSym("ret"), 1},
		},
	}}}}
}

// Emit route locking for shard selection and re-homing.
// local
func xaAcrReactorCoreRouteRoutines() any {
	return []any{[]any{alSym("routine"), "rt_acr_reactor_lock_route", []any{[]any{alSym("fd"), alSym("i64")}, []any{alSym("persist"), alSym("i64")}}, alSym("->"), []any{alSym("i64")}, []any{alSym("attrs"), alSym("noguard")}, []any{
		alSym("let*"),
		[]any{
			[]any{
				alSym("fdst"),
				alSym("i64"),
				[]any{
					alSym("if"),
					[]any{alSym("u<"), alSym("fd"), 1048576},
					[]any{
						alSym("load-acq"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_reactor_fdst"}},
						0,
					},
					0,
				},
			},
			[]any{
				alSym("hp"),
				alSym("i64"),
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("fdst"), 0},
					[]any{alSym("+"), []any{alSym("+"), alSym("fdst"), 16}, []any{alSym("shl"), alSym("fd"), 6}},
					0,
				},
			},
			[]any{
				alSym("cw"),
				alSym("i64"),
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("persist"), 0},
					[]any{
						alSym("load"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("tc-load"), alSym("base")}, 122896}},
						0,
					},
					0,
				},
			},
			[]any{alSym("moves"), alSym("i64"), 0},
		},
		[]any{
			alSym("if"),
			[]any{alSym("and"), []any{alSym("!="), alSym("cw"), 0}, []any{alSym("!="), alSym("hp"), 0}},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("cell0"),
						alSym("i64"),
						[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("hp")}, 0},
					},
					[]any{
						alSym("want0"),
						alSym("i64"),
						[]any{
							alSym("+"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cw")}, 72},
							1,
						},
					},
					[]any{
						alSym("shs0"),
						alSym("i64"),
						[]any{
							alSym("load-acq"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_reactor_wshards"}},
							0,
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("=="), alSym("cell0"), alSym("want0")},
						[]any{alSym("!="), alSym("shs0"), 0},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("sp0"),
								alSym("i64"),
								[]any{alSym("+"), alSym("shs0"), []any{alSym("shl"), []any{alSym("-"), alSym("want0"), 1}, 7}},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("!="),
								[]any{alSym("xchg"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sp0")}, 0, 1},
								0,
							},
							[]any{alSym("call-void"), "rt_spin_lock", alSym("sp0")},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("=="),
								[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("hp")}, 0},
								alSym("want0"),
							},
							[]any{alSym("ret"), alSym("sp0")},
						},
						[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sp0")}, 0, 0},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("cell0"), 0},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("nws"),
								alSym("i64"),
								[]any{
									alSym("load-acq"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_reactor_nwshards"}},
									0,
								},
							},
							[]any{
								alSym("want"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{alSym("and"), []any{alSym(">"), alSym("nws"), 1}, []any{alSym("!="), alSym("persist"), 2}},
									[]any{
										alSym("+"),
										[]any{
											alSym("urem"),
											[]any{
												alSym("xadd"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_reactor_home_rr"}},
												0,
												1,
											},
											alSym("nws"),
										},
										1,
									},
									alSym("want0"),
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("!="), alSym("shs0"), 0},
								[]any{alSym("<="), alSym("want"), alSym("nws")},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("sp"),
										alSym("i64"),
										[]any{alSym("+"), alSym("shs0"), []any{alSym("shl"), []any{alSym("-"), alSym("want"), 1}, 7}},
									},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("!="),
										[]any{alSym("xchg"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sp")}, 0, 1},
										0,
									},
									[]any{alSym("call-void"), "rt_spin_lock", alSym("sp")},
								},
								[]any{
									alSym("let-mv"),
									[]any{[]any{alSym("_seen"), alSym("i64")}, []any{alSym("ok"), alSym("b1")}},
									[]any{alSym("cas"), alSym("i64"), []any{alSym("i64->ptr"), alSym("hp")}, 0, 0, alSym("want")},
									[]any{alSym("if"), alSym("ok"), []any{alSym("ret"), alSym("sp")}},
								},
								[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sp")}, 0, 0},
							},
						},
					},
				},
			},
		},
		[]any{
			alSym("while"),
			[]any{alSym("=="), 1, 1},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("tag"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("hp"), 0},
							0,
							[]any{
								alSym("and"),
								[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("hp")}, 0},
								65535,
							},
						},
					},
					[]any{
						alSym("shs"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("tag"), 0},
							0,
							[]any{
								alSym("load-acq"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_reactor_wshards"}},
								0,
							},
						},
					},
					[]any{
						alSym("sp"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("tag"), 0},
							[]any{alSym("call"), "rt_acr_reactor_default_shard", alSym("fd")},
							[]any{alSym("+"), alSym("shs"), []any{alSym("shl"), []any{alSym("-"), alSym("tag"), 1}, 7}},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("!="),
						[]any{alSym("xchg"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sp")}, 0, 1},
						0,
					},
					[]any{alSym("call-void"), "rt_spin_lock", alSym("sp")},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("=="), alSym("tag"), 0},
						[]any{alSym("=="), []any{alSym("call"), "rt_acr_reactor_claim_fallback", alSym("hp")}, 0},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_spin_unlock", alSym("sp")},
						[]any{alSym("continue")},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("cell"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("hp"), 0},
								0,
								[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("hp")}, 0},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym("=="), []any{alSym("and"), alSym("cell"), 65535}, alSym("tag")},
							[]any{
								alSym("=="),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sp")}, 64},
								alSym("tag"),
							},
						},
						[]any{
							alSym("progn"),
							[]any{
								alSym("if"),
								[]any{
									alSym("or"),
									[]any{alSym("=="), alSym("hp"), 0},
									[]any{alSym(">="), alSym("moves"), 2},
									[]any{alSym("=="), alSym("persist"), 0},
								},
								[]any{alSym("ret"), alSym("sp")},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("cw"), 0},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("workers"),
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
											alSym("and"),
											[]any{alSym("=="), alSym("tag"), 1},
											[]any{alSym("!="), alSym("workers"), 0},
											[]any{
												alSym("=="),
												[]any{
													alSym("load-acq"),
													alSym("i64"),
													[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_nworkers"}},
													0,
												},
												1,
											},
											[]any{
												alSym("=="),
												[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("workers")}, 176},
												0,
											},
										},
										[]any{
											alSym("let"),
											[]any{
												[]any{
													alSym("rh"),
													alSym("i64"),
													[]any{
														alSym("call"),
														"rt_acr_reactor_rehome",
														alSym("sp"),
														alSym("fd"),
														alSym("hp"),
														alSym("cell"),
														0,
														0,
													},
												},
											},
											[]any{
												alSym("if"),
												[]any{alSym("!="), alSym("rh"), 0},
												[]any{
													alSym("progn"),
													[]any{alSym("call-void"), "rt_spin_unlock", alSym("sp")},
													[]any{
														alSym("if"),
														[]any{alSym("=="), alSym("rh"), 3},
														[]any{alSym("call-void"), "rt_acr_uring_retire", alSym("sp")},
														[]any{alSym("set!"), alSym("moves"), []any{alSym("+"), alSym("moves"), 1}},
													},
													[]any{alSym("continue")},
												},
											},
										},
									},
									[]any{alSym("ret"), alSym("sp")},
								},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("want"),
										alSym("i64"),
										[]any{
											alSym("+"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cw")}, 72},
											1,
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("want"), alSym("tag")},
									[]any{
										alSym("progn"),
										[]any{
											alSym("if"),
											[]any{alSym("!="), alSym("cell"), alSym("tag")},
											[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("hp")}, 0, alSym("tag")},
										},
										[]any{alSym("ret"), alSym("sp")},
									},
								},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("rh"),
											alSym("i64"),
											[]any{
												alSym("call"),
												"rt_acr_reactor_rehome",
												alSym("sp"),
												alSym("fd"),
												alSym("hp"),
												alSym("cell"),
												alSym("want"),
												[]any{alSym("if"), []any{alSym("=="), alSym("persist"), 2}, 1, 0},
											},
										},
									},
									[]any{alSym("if"), []any{alSym("=="), alSym("rh"), 0}, []any{alSym("ret"), alSym("sp")}},
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("rh"), 3},
										[]any{
											alSym("progn"),
											[]any{alSym("call-void"), "rt_spin_unlock", alSym("sp")},
											[]any{alSym("call-void"), "rt_acr_uring_retire", alSym("sp")},
											[]any{alSym("continue")},
										},
									},
									[]any{
										alSym("set!"),
										alSym("moves"),
										[]any{alSym("if"), []any{alSym("=="), alSym("rh"), 2}, 2, []any{alSym("+"), alSym("moves"), 1}},
									},
								},
							},
						},
					},
				},
				[]any{alSym("call-void"), "rt_spin_unlock", alSym("sp")},
			},
		},
	}, []any{alSym("ret"), 0}}}
}

// Emit epoll event packing and the indexed deadline min-heap.
// local
func xaAcrReactorCoreHeapRoutines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_reactor_pack_ev",
			[]any{
				[]any{alSym("ev_ptr"), alSym("i64")},
				[]any{alSym("ev_mask"), alSym("i64")},
				[]any{alSym("data_val"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("store"),
				alSym("i32"),
				[]any{alSym("i64->ptr"), alSym("ev_ptr")},
				0,
				[]any{alSym("trunc"), alSym("i32"), alSym("ev_mask")},
			},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("arch-id")}, 0},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), alSym("ev_ptr")},
					4,
					alSym("data_val"),
				},
				[]any{
					alSym("progn"),
					[]any{
						alSym("store"),
						alSym("i32"),
						[]any{alSym("i64->ptr"), alSym("ev_ptr")},
						4,
						[]any{alSym("trunc"), alSym("i32"), 0},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), alSym("ev_ptr")},
						8,
						alSym("data_val"),
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_reactor_fdwt_ptr",
			[]any{[]any{alSym("fd"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("or"), []any{alSym("<"), alSym("fd"), 0}, []any{alSym(">="), alSym("fd"), 1048576}},
				[]any{alSym("ret"), 0},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("tbl"),
						alSym("i64"),
						[]any{
							alSym("load-acq"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_reactor_fdst"}},
							0,
						},
					},
				},
				[]any{alSym("if"), []any{alSym("=="), alSym("tbl"), 0}, []any{alSym("ret"), 0}},
				[]any{
					alSym("ret"),
					[]any{alSym("+"), []any{alSym("+"), alSym("tbl"), 8}, []any{alSym("shl"), alSym("fd"), 6}},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_reactor_heap_place",
			[]any{
				[]any{alSym("hp"), alSym("i64")},
				[]any{alSym("i"), alSym("i64")},
				[]any{alSym("dl"), alSym("i64")},
				[]any{alSym("w"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("e"),
						alSym("i64"),
						[]any{alSym("+"), alSym("hp"), []any{alSym("shl"), alSym("i"), 4}},
					},
				},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("e")}, 0, alSym("dl")},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("e")}, 8, alSym("w")},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), alSym("w")},
					88,
					[]any{alSym("+"), alSym("i"), 1},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_reactor_heap_up",
			[]any{
				[]any{alSym("hp"), alSym("i64")},
				[]any{alSym("i0"), alSym("i64")},
				[]any{alSym("dl"), alSym("i64")},
				[]any{alSym("w"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("i"), alSym("i64"), alSym("i0")}},
				[]any{
					alSym("while"),
					[]any{alSym(">"), alSym("i"), 0},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("p"), alSym("i64"), []any{alSym("shr"), []any{alSym("-"), alSym("i"), 1}, 1}},
							[]any{
								alSym("pe"),
								alSym("i64"),
								[]any{alSym("+"), alSym("hp"), []any{alSym("shl"), alSym("p"), 4}},
							},
							[]any{
								alSym("pdl"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pe")}, 0},
							},
						},
						[]any{alSym("if"), []any{alSym("<="), alSym("pdl"), alSym("dl")}, []any{alSym("break")}},
						[]any{
							alSym("call-void"),
							"rt_acr_reactor_heap_place",
							alSym("hp"),
							alSym("i"),
							alSym("pdl"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pe")}, 8},
						},
						[]any{alSym("set!"), alSym("i"), alSym("p")},
					},
				},
				[]any{
					alSym("call-void"),
					"rt_acr_reactor_heap_place",
					alSym("hp"),
					alSym("i"),
					alSym("dl"),
					alSym("w"),
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_reactor_heap_down",
			[]any{
				[]any{alSym("hp"), alSym("i64")},
				[]any{alSym("n"), alSym("i64")},
				[]any{alSym("i0"), alSym("i64")},
				[]any{alSym("dl"), alSym("i64")},
				[]any{alSym("w"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("i"), alSym("i64"), alSym("i0")}},
				[]any{
					alSym("while"),
					[]any{alSym("=="), 1, 1},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("c"), alSym("i64"), []any{alSym("+"), []any{alSym("shl"), alSym("i"), 1}, 1}}},
						[]any{alSym("if"), []any{alSym(">="), alSym("c"), alSym("n")}, []any{alSym("break")}},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("cdl"),
									alSym("i64"),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("hp"), []any{alSym("shl"), alSym("c"), 4}}},
										0,
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("<"), []any{alSym("+"), alSym("c"), 1}, alSym("n")},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("rdl"),
											alSym("i64"),
											[]any{
												alSym("load"),
												alSym("i64"),
												[]any{
													alSym("i64->ptr"),
													[]any{alSym("+"), alSym("hp"), []any{alSym("shl"), []any{alSym("+"), alSym("c"), 1}, 4}},
												},
												0,
											},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("<"), alSym("rdl"), alSym("cdl")},
										[]any{
											alSym("progn"),
											[]any{alSym("set!"), alSym("c"), []any{alSym("+"), alSym("c"), 1}},
											[]any{alSym("set!"), alSym("cdl"), alSym("rdl")},
										},
									},
								},
							},
							[]any{alSym("if"), []any{alSym("<="), alSym("dl"), alSym("cdl")}, []any{alSym("break")}},
							[]any{
								alSym("call-void"),
								"rt_acr_reactor_heap_place",
								alSym("hp"),
								alSym("i"),
								alSym("cdl"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("hp"), []any{alSym("shl"), alSym("c"), 4}}},
									8,
								},
							},
							[]any{alSym("set!"), alSym("i"), alSym("c")},
						},
					},
				},
				[]any{
					alSym("call-void"),
					"rt_acr_reactor_heap_place",
					alSym("hp"),
					alSym("i"),
					alSym("dl"),
					alSym("w"),
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_reactor_heap_push",
			[]any{[]any{alSym("sb"), alSym("i64")}, []any{alSym("w"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("n"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 104},
					},
					[]any{
						alSym("cap"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 112},
					},
					[]any{
						alSym("hp"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 96},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym(">="), alSym("n"), alSym("cap")},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("ncap"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("cap"), 0},
									256,
									[]any{alSym("shl"), alSym("cap"), 1},
								},
							},
						},
						[]any{alSym("if"), []any{alSym(">"), alSym("ncap"), 268435456}, []any{alSym("ret"), -12}},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("nb"),
									alSym("i64"),
									[]any{alSym("sys"), alSym("mmap"), 0, []any{alSym("shl"), alSym("ncap"), 4}, 3, 34, -1, 0},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("or"), []any{alSym("<="), alSym("nb"), 0}, []any{alSym("u>"), alSym("nb"), -4096}},
								[]any{alSym("ret"), -12},
							},
							[]any{
								alSym("if"),
								[]any{alSym(">"), alSym("n"), 0},
								[]any{
									alSym("memcpy"),
									[]any{alSym("i64->ptr"), alSym("nb")},
									[]any{alSym("i64->ptr"), alSym("hp")},
									[]any{alSym("shl"), alSym("n"), 4},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("hp"), 0},
								[]any{alSym("sys-void"), alSym("munmap"), alSym("hp"), []any{alSym("shl"), alSym("cap"), 4}},
							},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 96, alSym("nb")},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 112, alSym("ncap")},
							[]any{alSym("set!"), alSym("hp"), alSym("nb")},
						},
					},
				},
				[]any{
					alSym("store-rel"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), alSym("sb")},
					104,
					[]any{alSym("+"), alSym("n"), 1},
				},
				[]any{
					alSym("call-void"),
					"rt_acr_reactor_heap_up",
					alSym("hp"),
					alSym("n"),
					[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 32},
					alSym("w"),
				},
				[]any{alSym("ret"), 0},
			},
		},
	}
}

// Emit heap removal, waiter link/unlink and one-shot rearm or delete.
// local
func xaAcrReactorCoreLinkRoutines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_reactor_heap_remove",
			[]any{[]any{alSym("sb"), alSym("i64")}, []any{alSym("w"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("hi"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 88},
					},
					[]any{
						alSym("cnt"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 104},
					},
					[]any{
						alSym("hp"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 96},
					},
				},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 88, 0},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("<="), alSym("hi"), 0},
						[]any{alSym(">"), alSym("hi"), alSym("cnt")},
					},
					[]any{alSym("ret")},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("!="),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{
								alSym("i64->ptr"),
								[]any{alSym("+"), alSym("hp"), []any{alSym("shl"), []any{alSym("-"), alSym("hi"), 1}, 4}},
							},
							8,
						},
						alSym("w"),
					},
					[]any{alSym("ret")},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("i"), alSym("i64"), []any{alSym("-"), alSym("hi"), 1}},
						[]any{alSym("n"), alSym("i64"), []any{alSym("-"), alSym("cnt"), 1}},
					},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 104, alSym("n")},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("n"), 0},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("hint"),
									alSym("i64"),
									[]any{
										alSym("if"),
										[]any{
											alSym("=="),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 64},
											0,
										},
										32,
										40,
									},
								},
							},
							[]any{
								alSym("store-rel"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("sb"), alSym("hint")}},
								0,
								0,
							},
						},
					},
					[]any{alSym("if"), []any{alSym("=="), alSym("i"), alSym("n")}, []any{alSym("ret")}},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("le"),
								alSym("i64"),
								[]any{alSym("+"), alSym("hp"), []any{alSym("shl"), alSym("n"), 4}},
							},
							[]any{
								alSym("ldl"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("le")}, 0},
							},
							[]any{
								alSym("lw"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("le")}, 8},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym(">"), alSym("i"), 0},
								[]any{
									alSym("<"),
									alSym("ldl"),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{
											alSym("i64->ptr"),
											[]any{
												alSym("+"),
												alSym("hp"),
												[]any{alSym("shl"), []any{alSym("shr"), []any{alSym("-"), alSym("i"), 1}, 1}, 4},
											},
										},
										0,
									},
								},
							},
							[]any{
								alSym("call-void"),
								"rt_acr_reactor_heap_up",
								alSym("hp"),
								alSym("i"),
								alSym("ldl"),
								alSym("lw"),
							},
							[]any{
								alSym("call-void"),
								"rt_acr_reactor_heap_down",
								alSym("hp"),
								alSym("n"),
								alSym("i"),
								alSym("ldl"),
								alSym("lw"),
							},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_reactor_link_locked",
			[]any{[]any{alSym("whd"), alSym("i64")}, []any{alSym("w"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("old_hd"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("whd")}, 0},
					},
				},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 0, alSym("old_hd")},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 8, 0},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("old_hd"), 0},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("old_hd")}, 8, alSym("w")},
				},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("whd")}, 0, alSym("w")},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 120, 0},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 128, 0},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("wfd"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 16},
						},
						[]any{
							alSym("fdst"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{alSym("u<"), alSym("wfd"), 1048576},
								[]any{
									alSym("load-acq"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_reactor_fdst"}},
									0,
								},
								0,
							},
						},
						[]any{
							alSym("wp"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("fdst"), 0},
								[]any{alSym("+"), []any{alSym("+"), alSym("fdst"), 8}, []any{alSym("shl"), alSym("wfd"), 6}},
								0,
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("wp"), 0},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("fh"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wp")}, 0},
								},
							},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 120, alSym("fh")},
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("fh"), 0},
								[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("fh")}, 128, alSym("w")},
							},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wp")}, 0, alSym("w")},
						},
					},
				},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("sb"), alSym("i64"), []any{alSym("-"), alSym("whd"), 24}},
					[]any{
						alSym("owner"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 64},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("owner"), 0},
					[]any{
						alSym("let"),
						[]any{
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
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("!="), alSym("cw"), 0},
								[]any{
									alSym("=="),
									[]any{
										alSym("+"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cw")}, 72},
										1,
									},
									alSym("owner"),
								},
							},
							[]any{
								alSym("store-rel"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), alSym("sb")},
								32,
								[]any{
									alSym("+"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 32},
									1,
								},
							},
							[]any{alSym("xadd"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 32, 1},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_reactor_unlink_locked",
			[]any{[]any{alSym("whd"), alSym("i64")}, []any{alSym("w"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{
					alSym("!="),
					[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 88},
					0,
				},
				[]any{
					alSym("call-void"),
					"rt_acr_reactor_heap_remove",
					[]any{alSym("-"), alSym("whd"), 24},
					alSym("w"),
				},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("nxt"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 0},
					},
					[]any{
						alSym("prv"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 8},
					},
					[]any{
						alSym("wfd"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 16},
					},
					[]any{
						alSym("fdst"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{alSym("u<"), alSym("wfd"), 1048576},
							[]any{
								alSym("load-acq"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_reactor_fdst"}},
								0,
							},
							0,
						},
					},
					[]any{
						alSym("wp"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("fdst"), 0},
							[]any{alSym("+"), []any{alSym("+"), alSym("fdst"), 8}, []any{alSym("shl"), alSym("wfd"), 6}},
							0,
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("prv"), 0},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("prv")}, 0, alSym("nxt")},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("whd")}, 0, alSym("nxt")},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("nxt"), 0},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("nxt")}, 8, alSym("prv")},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("wp"), 0},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("fn"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 120},
							},
							[]any{
								alSym("fp"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 128},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("fp"), 0},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("fp")}, 120, alSym("fn")},
							[]any{
								alSym("if"),
								[]any{
									alSym("=="),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wp")}, 0},
									alSym("w"),
								},
								[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wp")}, 0, alSym("fn")},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("fn"), 0},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("fn")}, 128, alSym("fp")},
						},
					},
				},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 0, 0},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 8, 0},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 120, 0},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 128, 0},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("sb"), alSym("i64"), []any{alSym("-"), alSym("whd"), 24}}},
					[]any{
						alSym("if"),
						[]any{
							alSym("!="),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 64},
							0,
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("ring"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 48},
								},
								[]any{
									alSym("remaining"),
									alSym("i64"),
									[]any{
										alSym("-"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 32},
										1,
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("ring"), 0},
								[]any{
									alSym("progn"),
									[]any{
										alSym("if"),
										[]any{
											alSym("=="),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ring")}, 280},
											alSym("w"),
										},
										[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ring")}, 280, alSym("nxt")},
									},
									[]any{
										alSym("if"),
										[]any{
											alSym("=="),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 112},
											6,
										},
										[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ring")}, 4200, 1},
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("remaining"), 0},
								[]any{
									alSym("progn"),
									[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 80, 0},
									[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 40, 0},
								},
							},
							[]any{
								alSym("store-rel"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), alSym("sb")},
								32,
								alSym("remaining"),
							},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_reactor_fd_iter",
			[]any{[]any{alSym("whd"), alSym("i64")}, []any{alSym("fd"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64"), alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("wp"), alSym("i64"), []any{alSym("call"), "rt_acr_reactor_fdwt_ptr", alSym("fd")}}},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("wp"), 0},
					[]any{
						alSym("ret"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("whd")}, 0},
						0,
					},
				},
				[]any{
					alSym("ret"),
					[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wp")}, 0},
					120,
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_reactor_rearm_or_del_locked",
			[]any{
				[]any{alSym("whd"), alSym("i64")},
				[]any{alSym("epfd"), alSym("i64")},
				[]any{alSym("fd"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("if"), []any{alSym("<"), alSym("fd"), 0}, []any{alSym("ret")}},
			[]any{
				alSym("let-mv"),
				[]any{[]any{alSym("c0"), alSym("i64")}, []any{alSym("noff"), alSym("i64")}},
				[]any{alSym("call"), "rt_acr_reactor_fd_iter", alSym("whd"), alSym("fd")},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("cur"), alSym("i64"), alSym("c0")},
						[]any{alSym("mask"), alSym("i64"), 0},
						[]any{alSym("rep"), alSym("i64"), 0},
					},
					[]any{
						alSym("while"),
						[]any{alSym("!="), alSym("cur"), 0},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{
									alSym("=="),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 16},
									alSym("fd"),
								},
								[]any{
									alSym("=="),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 112},
									0,
								},
							},
							[]any{
								alSym("progn"),
								[]any{
									alSym("set!"),
									alSym("mask"),
									[]any{
										alSym("or"),
										alSym("mask"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 24},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("rep"), 0},
									[]any{alSym("set!"), alSym("rep"), alSym("cur")},
								},
							},
						},
						[]any{
							alSym("set!"),
							alSym("cur"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("cur"), alSym("noff")}},
								0,
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("rep"), 0},
						[]any{alSym("call"), "rt_acr_sys_epoll_ctl", alSym("epfd"), 2, alSym("fd"), 0},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("ev_i"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 16}}}},
							[]any{
								alSym("call-void"),
								"rt_acr_reactor_pack_ev",
								alSym("ev_i"),
								[]any{alSym("or"), alSym("mask"), 1073741824},
								[]any{
									alSym("or"),
									[]any{
										alSym("shl"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("rep")}, 136},
										32,
									},
									[]any{alSym("+"), alSym("fd"), 1},
								},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("rc"),
										alSym("i64"),
										[]any{alSym("call"), "rt_acr_sys_epoll_ctl", alSym("epfd"), 3, alSym("fd"), alSym("ev_i")},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("rc"), -2},
									[]any{alSym("call"), "rt_acr_sys_epoll_ctl", alSym("epfd"), 1, alSym("fd"), alSym("ev_i")},
								},
							},
						},
					},
				},
			},
		},
	}
}

// Emit fd state/epoch pointers, edge-trigger checks, wake lists and the timed epoll wait.
// local
func xaAcrReactorCoreFdstRoutines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_reactor_fdst_ptr",
			[]any{[]any{alSym("fd"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("or"), []any{alSym("<"), alSym("fd"), 0}, []any{alSym(">="), alSym("fd"), 1048576}},
				[]any{alSym("ret"), 0},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("tbl"),
						alSym("i64"),
						[]any{
							alSym("load-acq"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_reactor_fdst"}},
							0,
						},
					},
				},
				[]any{alSym("if"), []any{alSym("=="), alSym("tbl"), 0}, []any{alSym("ret"), 0}},
				[]any{alSym("ret"), []any{alSym("+"), alSym("tbl"), []any{alSym("shl"), alSym("fd"), 6}}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_reactor_fdep_ptr",
			[]any{[]any{alSym("fd"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("or"), []any{alSym("<"), alSym("fd"), 0}, []any{alSym(">="), alSym("fd"), 1048576}},
				[]any{alSym("ret"), 0},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("tbl"),
						alSym("i64"),
						[]any{
							alSym("load-acq"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_reactor_fdst"}},
							0,
						},
					},
				},
				[]any{alSym("if"), []any{alSym("=="), alSym("tbl"), 0}, []any{alSym("ret"), 0}},
				[]any{
					alSym("ret"),
					[]any{alSym("+"), []any{alSym("+"), alSym("tbl"), 4}, []any{alSym("shl"), alSym("fd"), 6}},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_reactor_fd_et_locked",
			[]any{[]any{alSym("fd"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("sp"), alSym("i64"), []any{alSym("call"), "rt_acr_reactor_fdst_ptr", alSym("fd")}}},
				[]any{alSym("if"), []any{alSym("=="), alSym("sp"), 0}, []any{alSym("ret"), 0}},
				[]any{
					alSym("ret"),
					[]any{
						alSym("if"),
						[]any{
							alSym("!="),
							[]any{
								alSym("and"),
								[]any{
									alSym("zext"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("sp")}, 0},
								},
								128,
							},
							0,
						},
						1,
						0,
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_reactor_wake_list",
			[]any{[]any{alSym("wake_head"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("cur"), alSym("i64"), alSym("wake_head")}},
				[]any{
					alSym("while"),
					[]any{alSym("!="), alSym("cur"), 0},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("nxt"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 0},
							},
							[]any{
								alSym("act"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 40},
							},
						},
						[]any{alSym("xadd"), alSym("i64"), []any{alSym("i64->ptr"), alSym("act")}, 208, 1},
						[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 56, 1},
						[]any{alSym("call-void"), "rt_acr_wake_from_io", alSym("act")},
						[]any{alSym("call-void"), "rt_acr_desc_release", alSym("act")},
						[]any{alSym("set!"), alSym("cur"), alSym("nxt")},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_reactor_timeout_ns",
			[]any{[]any{alSym("dl"), alSym("i64")}, []any{alSym("now"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("if"), []any{alSym("=="), alSym("dl"), 0}, []any{alSym("ret"), -1}},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("<"), alSym("now"), 0},
					[]any{alSym("<="), alSym("dl"), alSym("now")},
				},
				[]any{alSym("ret"), 0},
			},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("d"), alSym("i64"), []any{alSym("-"), alSym("dl"), alSym("now")}}},
				[]any{
					alSym("ret"),
					[]any{alSym("if"), []any{alSym(">="), alSym("d"), 1000000000}, 1000000000, alSym("d")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_reactor_epoll_wait",
			[]any{
				[]any{alSym("epfd"), alSym("i64")},
				[]any{alSym("buf"), alSym("i64")},
				[]any{alSym("ns"), alSym("i64")},
				[]any{alSym("ts"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("impl"),
				[]any{
					alSym("android"),
					[]any{
						alSym("if"),
						[]any{alSym("<="), alSym("ns"), 0},
						[]any{
							alSym("tailcall"),
							"rt_acr_sys_epoll_pwait",
							alSym("epfd"),
							alSym("buf"),
							64,
							alSym("ns"),
							0,
							8,
						},
					},
					[]any{
						alSym("tailcall"),
						"rt_acr_sys_epoll_pwait",
						alSym("epfd"),
						alSym("buf"),
						64,
						[]any{alSym("sdiv"), []any{alSym("+"), alSym("ns"), 999999}, 1000000},
						0,
						8,
					},
				},
				[]any{
					alSym("portable"),
					[]any{
						alSym("if"),
						[]any{alSym("<="), alSym("ns"), 0},
						[]any{
							alSym("tailcall"),
							"rt_acr_sys_epoll_pwait",
							alSym("epfd"),
							alSym("buf"),
							64,
							alSym("ns"),
							0,
							8,
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym(">="), alSym("ns"), 10000000},
						[]any{
							alSym("tailcall"),
							"rt_acr_sys_epoll_pwait",
							alSym("epfd"),
							alSym("buf"),
							64,
							[]any{alSym("sdiv"), []any{alSym("+"), alSym("ns"), 999999}, 1000000},
							0,
							8,
						},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("disabled"), alSym("i64"), []any{alSym("sym-addr"), "acr_reactor_no_pwait2"}}},
						[]any{
							alSym("if"),
							[]any{
								alSym("=="),
								[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("disabled")}, 0},
								0,
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("sec"),
										alSym("i64"),
										[]any{alSym("if"), []any{alSym(">="), alSym("ns"), 1000000000}, 1, 0},
									},
								},
								[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ts")}, 0, alSym("sec")},
								[]any{
									alSym("store"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), alSym("ts")},
									8,
									[]any{alSym("-"), alSym("ns"), []any{alSym("*"), alSym("sec"), 1000000000}},
								},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("rc"),
											alSym("i64"),
											[]any{
												alSym("call"),
												"rt_acr_sys_epoll_pwait2",
												alSym("epfd"),
												alSym("buf"),
												64,
												alSym("ts"),
												0,
												8,
											},
										},
									},
									[]any{
										alSym("if"),
										[]any{
											alSym("and"),
											[]any{alSym("!="), alSym("rc"), -38},
											[]any{alSym("!="), alSym("rc"), -1},
											[]any{alSym("!="), alSym("rc"), -13},
										},
										[]any{alSym("ret"), alSym("rc")},
									},
									[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("disabled")}, 0, 1},
								},
							},
						},
					},
					[]any{
						alSym("tailcall"),
						"rt_acr_sys_epoll_pwait",
						alSym("epfd"),
						alSym("buf"),
						64,
						[]any{alSym("sdiv"), []any{alSym("+"), alSym("ns"), 999999}, 1000000},
						0,
						8,
					},
				},
			},
		},
	}
}

// Emit bounded hit-adaptive active-worker epoll micro-recheck before OS sleep.
// local
func xaAcrReactorCoreRepollRoutines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_reactor_epoll_repoll",
			[]any{
				[]any{alSym("w"), alSym("i64")},
				[]any{alSym("epfd"), alSym("i64")},
				[]any{alSym("ev_buf"), alSym("i64")},
				[]any{alSym("self_act"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("stc"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 48},
					},
					[]any{
						alSym("bud"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("stc"), 128088}},
							0,
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("<="), alSym("bud"), 0},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("pc"),
								alSym("i64"),
								[]any{
									alSym("+"),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("stc"), 128096}},
										0,
									},
									1,
								},
							},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("stc"), 128096}},
							0,
							alSym("pc"),
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("and"), alSym("pc"), 15}, 0},
							[]any{alSym("ret"), 0},
						},
						[]any{alSym("set!"), alSym("bud"), 1},
					},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("r"), alSym("i64"), 0}},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("r"), alSym("bud")},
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
									[]any{alSym("ret"), 0},
								},
							},
						},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("s"), alSym("i64"), 0}},
							[]any{
								alSym("while"),
								[]any{alSym("<"), alSym("s"), 24},
								[]any{
									alSym("if"),
									[]any{
										alSym("or"),
										[]any{
											alSym("!="),
											[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 8},
											0,
										},
										[]any{
											alSym("!="),
											[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 80},
											0,
										},
										[]any{
											alSym("!="),
											[]any{
												alSym("load-acq"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("stc"), 130304}},
												0,
											},
											0,
										},
										[]any{
											alSym("!="),
											[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("self_act")}, 216},
											0,
										},
										[]any{
											alSym("=="),
											[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("self_act")}, 192},
											2,
										},
									},
									[]any{alSym("ret"), 0},
								},
								[]any{alSym("spin-hint")},
								[]any{alSym("spin-hint")},
								[]any{alSym("spin-hint")},
								[]any{alSym("spin-hint")},
								[]any{alSym("set!"), alSym("s"), []any{alSym("+"), alSym("s"), 4}},
							},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("n"),
									alSym("i64"),
									[]any{alSym("call"), "rt_acr_sys_epoll_pwait", alSym("epfd"), alSym("ev_buf"), 64, 0, 0, 8},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym(">"), alSym("n"), 0},
								[]any{
									alSym("progn"),
									[]any{
										alSym("store"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("stc"), 128088}},
										0,
										[]any{alSym("if"), []any{alSym("<"), alSym("bud"), 3}, []any{alSym("+"), alSym("bud"), 1}, 3},
									},
									[]any{alSym("ret"), alSym("n")},
								},
							},
							[]any{alSym("if"), []any{alSym("<"), alSym("n"), 0}, []any{alSym("ret"), alSym("n")}},
						},
						[]any{alSym("set!"), alSym("r"), []any{alSym("+"), alSym("r"), 1}},
					},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("stc"), 128088}},
					0,
					0,
				},
				[]any{alSym("ret"), 0},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_reactor_arm_rel_idle",
			[]any{
				[]any{alSym("w"), alSym("i64")},
				[]any{alSym("sh"), alSym("i64")},
				[]any{alSym("stc"), alSym("i64")},
				[]any{alSym("is_own"), alSym("i64")},
				[]any{alSym("take_first"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("now2"), alSym("i64"), []any{alSym("call"), "rt_acr_now_ns"}}},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("!="), alSym("is_own"), 0},
						[]any{alSym(">"), alSym("now2"), 0},
						[]any{
							alSym(">"),
							alSym("now2"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("stc"), 126464}},
								0,
							},
						},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("stc"), 126464}},
						0,
						alSym("now2"),
					},
				},
				[]any{alSym("call-void"), "rt_spin_lock", alSym("sh")},
				[]any{
					alSym("let-mv"),
					[]any{[]any{alSym("_nx"), alSym("i64")}, []any{alSym("wake"), alSym("i64")}},
					[]any{
						alSym("call"),
						"rt_acr_reactor_expire_locked",
						alSym("sh"),
						[]any{alSym("if"), []any{alSym("<"), alSym("now2"), 0}, 9223372036854775807, alSym("now2")},
						0,
					},
					[]any{alSym("call-void"), "rt_spin_unlock", alSym("sh")},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("is_own"), 0},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("stc"), 127512}},
							0,
							0,
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("wake"), 0},
						[]any{
							alSym("ret"),
							[]any{
								alSym("call"),
								"rt_acr_wake_batch_on_worker",
								alSym("w"),
								alSym("wake"),
								alSym("take_first"),
							},
						},
					},
					[]any{alSym("ret"), 0},
				},
			},
		},
	}
}

// Emit shard polling and the stalled-peer probe.
// local
func xaAcrReactorCorePollRoutines() any {
	return []any{[]any{alSym("routine"), "rt_acr_reactor_poll_shard_ex", []any{
		[]any{alSym("w"), alSym("i64")},
		[]any{alSym("sid"), alSym("i64")},
		[]any{alSym("blocking"), alSym("i64")},
		[]any{alSym("timer_dl"), alSym("i64")},
		[]any{alSym("take_first"), alSym("i64")},
		[]any{alSym("out_act"), alSym("i64")},
	}, alSym("->"), nil, []any{alSym("attrs"), alSym("noguard")}, []any{alSym("let"), []any{
		[]any{
			alSym("shs"),
			alSym("i64"),
			[]any{
				alSym("load-acq"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_reactor_wshards"}},
				0,
			},
		},
	}, []any{alSym("if"), []any{alSym("=="), alSym("shs"), 0}, []any{alSym("ret")}}, []any{alSym("let"), []any{
		[]any{
			alSym("nsh"),
			alSym("i64"),
			[]any{
				alSym("load-acq"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_reactor_nwshards"}},
				0,
			},
		},
	}, []any{
		alSym("if"),
		[]any{
			alSym("or"),
			[]any{alSym("<"), alSym("sid"), 0},
			[]any{alSym(">="), alSym("sid"), alSym("nsh")},
		},
		[]any{alSym("ret")},
	}, []any{alSym("let"), []any{
		[]any{
			alSym("sh"),
			alSym("i64"),
			[]any{alSym("+"), alSym("shs"), []any{alSym("shl"), alSym("sid"), 7}},
		},
	}, []any{
		alSym("if"),
		[]any{
			alSym("and"),
			[]any{
				alSym("<="),
				[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sh")}, 32},
				0,
			},
			[]any{
				alSym("=="),
				[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sh")}, 48},
				0,
			},
		},
		[]any{alSym("ret")},
	}, []any{
		alSym("let"),
		[]any{[]any{alSym("held"), alSym("i64"), 0}},
		[]any{
			alSym("while"),
			[]any{alSym("=="), alSym("held"), 0},
			[]any{
				alSym("let-mv"),
				[]any{[]any{alSym("_old"), alSym("i64")}, []any{alSym("ok"), alSym("b1")}},
				[]any{alSym("cas"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sh")}, 88, 0, 1},
				[]any{
					alSym("if"),
					alSym("ok"),
					[]any{alSym("set!"), alSym("held"), 1},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("blocking"), 0},
						[]any{alSym("ret")},
						[]any{alSym("spin-hint")},
					},
				},
			},
		},
	}, []any{
		alSym("let*"),
		[]any{
			[]any{alSym("first_act"), alSym("i64"), 0},
			[]any{
				alSym("ndl"),
				alSym("i64"),
				[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sh")}, 40},
			},
			[]any{
				alSym("is_own"),
				alSym("i64"),
				[]any{
					alSym("if"),
					[]any{
						alSym("=="),
						alSym("sid"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 72},
					},
					1,
					0,
				},
			},
			[]any{
				alSym("stc"),
				alSym("i64"),
				[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 48},
			},
			[]any{
				alSym("def_rel"),
				alSym("i64"),
				[]any{
					alSym("if"),
					[]any{
						alSym("!="),
						[]any{
							alSym("and"),
							[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sh")}, 80},
							2,
						},
						0,
					},
					1,
					0,
				},
			},
			[]any{
				alSym("need_clk"),
				alSym("i64"),
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), alSym("ndl"), 0},
						[]any{
							alSym("and"),
							[]any{alSym("!="), alSym("blocking"), 0},
							[]any{
								alSym("or"),
								[]any{alSym(">"), alSym("timer_dl"), 0},
								[]any{alSym("!="), alSym("def_rel"), 0},
							},
						},
						[]any{
							alSym("and"),
							[]any{alSym("!="), alSym("def_rel"), 0},
							[]any{alSym("=="), alSym("is_own"), 0},
						},
					},
					1,
					0,
				},
			},
			[]any{alSym("now"), alSym("i64"), 0},
			[]any{alSym("arm_now"), alSym("i64"), 0},
			[]any{alSym("ns"), alSym("i64"), 0},
			[]any{alSym("do_wait"), alSym("i64"), 1},
		},
		[]any{
			alSym("if"),
			[]any{
				alSym("and"),
				[]any{alSym("=="), alSym("need_clk"), 0},
				[]any{alSym("!="), alSym("def_rel"), 0},
				[]any{alSym("!="), alSym("is_own"), 0},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("pc_d"),
						alSym("i64"),
						[]any{
							alSym("+"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("stc"), 128104}},
								0,
							},
							1,
						},
					},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("stc"), 128104}},
					0,
					alSym("pc_d"),
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("=="), []any{alSym("and"), alSym("pc_d"), 3}, 0},
						[]any{
							alSym("<="),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("stc"), 127512}},
								0,
							},
							1,
						},
					},
					[]any{alSym("set!"), alSym("need_clk"), 1},
				},
			},
		},
		[]any{
			alSym("if"),
			[]any{alSym("!="), alSym("need_clk"), 0},
			[]any{alSym("set!"), alSym("now"), []any{alSym("call"), "rt_acr_now_ns"}},
		},
		[]any{
			alSym("if"),
			[]any{alSym("!="), alSym("is_own"), 0},
			[]any{
				alSym("progn"),
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym(">"), alSym("now"), 0},
						[]any{
							alSym(">"),
							alSym("now"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("stc"), 126464}},
								0,
							},
						},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("stc"), 126464}},
						0,
						alSym("now"),
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("def_rel"), 0},
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("stc"), 127512}},
						0,
						0,
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("need_clk"), 0},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("t0"),
									alSym("i64"),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("stc"), 127512}},
										0,
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("<="), alSym("t0"), 1},
								[]any{
									alSym("if"),
									[]any{alSym(">"), alSym("now"), 0},
									[]any{
										alSym("store"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("stc"), 127512}},
										0,
										alSym("now"),
									},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("or"),
										[]any{alSym("<"), alSym("now"), alSym("t0")},
										[]any{alSym(">="), []any{alSym("-"), alSym("now"), alSym("t0")}, 12000000},
									},
									[]any{alSym("set!"), alSym("arm_now"), 1},
								},
							},
						},
					},
				},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("and"),
					[]any{alSym("!="), alSym("def_rel"), 0},
					[]any{alSym("=="), alSym("blocking"), 0},
				},
				[]any{alSym("set!"), alSym("arm_now"), 1},
			},
		},
		[]any{
			alSym("while"),
			[]any{
				alSym("or"),
				[]any{alSym("!="), alSym("arm_now"), 0},
				[]any{
					alSym("and"),
					[]any{alSym("!="), alSym("ndl"), 0},
					[]any{
						alSym("or"),
						[]any{alSym("<"), alSym("now"), 0},
						[]any{alSym(">="), alSym("now"), alSym("ndl")},
					},
				},
			},
			[]any{alSym("set!"), alSym("arm_now"), 0},
			[]any{alSym("call-void"), "rt_spin_lock", alSym("sh")},
			[]any{
				alSym("let-mv"),
				[]any{[]any{alSym("next"), alSym("i64")}, []any{alSym("wake"), alSym("i64")}},
				[]any{
					alSym("call"),
					"rt_acr_reactor_expire_locked",
					alSym("sh"),
					[]any{alSym("if"), []any{alSym("<"), alSym("now"), 0}, 9223372036854775807, alSym("now")},
					0,
				},
				[]any{alSym("call-void"), "rt_spin_unlock", alSym("sh")},
				[]any{alSym("set!"), alSym("ndl"), alSym("next")},
				[]any{alSym("set!"), alSym("def_rel"), 0},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("is_own"), 0},
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("stc"), 127512}},
						0,
						0,
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("wake"), 0},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("first"),
								alSym("i64"),
								[]any{
									alSym("call"),
									"rt_acr_wake_batch_on_worker",
									alSym("w"),
									alSym("wake"),
									[]any{alSym("if"), []any{alSym("=="), alSym("first_act"), 0}, alSym("take_first"), 0},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("first"), 0},
							[]any{alSym("set!"), alSym("first_act"), alSym("first")},
						},
					},
				},
			},
		},
		[]any{
			alSym("if"),
			[]any{
				alSym("and"),
				[]any{alSym("=="), alSym("first_act"), 0},
				[]any{alSym("!="), alSym("do_wait"), 0},
				[]any{alSym("!="), alSym("blocking"), 0},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("cap_rel"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{alSym("and"), []any{alSym("!="), alSym("def_rel"), 0}, []any{alSym(">"), alSym("now"), 0}},
							[]any{alSym("+"), alSym("now"), 2000000},
							0,
						},
					},
					[]any{
						alSym("eff_ndl"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("!="), alSym("cap_rel"), 0},
								[]any{
									alSym("or"),
									[]any{alSym("=="), alSym("ndl"), 0},
									[]any{alSym("<"), alSym("cap_rel"), alSym("ndl")},
								},
							},
							alSym("cap_rel"),
							alSym("ndl"),
						},
					},
					[]any{
						alSym("early"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym(">"), alSym("timer_dl"), 0},
								[]any{
									alSym("or"),
									[]any{alSym("=="), alSym("eff_ndl"), 0},
									[]any{alSym("<"), alSym("timer_dl"), alSym("eff_ndl")},
								},
							},
							alSym("timer_dl"),
							alSym("eff_ndl"),
						},
					},
				},
				[]any{
					alSym("set!"),
					alSym("ns"),
					[]any{alSym("call"), "rt_acr_reactor_timeout_ns", alSym("early"), alSym("now")},
				},
				[]any{
					alSym("xchg"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), alSym("sh")},
					72,
					[]any{
						alSym("if"),
						[]any{alSym("<"), alSym("ns"), 0},
						0,
						[]any{
							alSym("+"),
							alSym("now"),
							[]any{
								alSym("*"),
								[]any{alSym("sdiv"), []any{alSym("+"), alSym("ns"), 999999}, 1000000},
								1000000,
							},
						},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("ndl2"),
							alSym("i64"),
							[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sh")}, 40},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym("!="), alSym("ndl2"), 0},
							[]any{
								alSym("or"),
								[]any{alSym("=="), alSym("early"), 0},
								[]any{alSym("<"), alSym("ndl2"), alSym("early")},
							},
						},
						[]any{
							alSym("progn"),
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("now"), 0},
								[]any{alSym("set!"), alSym("now"), []any{alSym("call"), "rt_acr_now_ns"}},
							},
							[]any{
								alSym("set!"),
								alSym("ns"),
								[]any{alSym("call"), "rt_acr_reactor_timeout_ns", alSym("ndl2"), alSym("now")},
							},
							[]any{
								alSym("xchg"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), alSym("sh")},
								72,
								[]any{
									alSym("+"),
									alSym("now"),
									[]any{
										alSym("*"),
										[]any{alSym("sdiv"), []any{alSym("+"), alSym("ns"), 999999}, 1000000},
										1000000,
									},
								},
							},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("!="),
						[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 176},
						2,
					},
					[]any{alSym("set!"), alSym("do_wait"), 0},
				},
			},
		},
		[]any{
			alSym("let"),
			[]any{
				[]any{
					alSym("ring"),
					alSym("i64"),
					[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sh")}, 48},
				},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("and"),
					[]any{alSym("!="), alSym("ring"), 0},
					[]any{alSym("=="), alSym("first_act"), 0},
					[]any{alSym("!="), alSym("do_wait"), 0},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("own"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{
									alSym("=="),
									alSym("sid"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 72},
								},
								1,
								0,
							},
						},
						[]any{
							alSym("wake"),
							alSym("i64"),
							[]any{
								alSym("call"),
								"rt_acr_uring_inline_poll",
								alSym("sh"),
								alSym("ring"),
								alSym("ns"),
								alSym("own"),
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym("=="), alSym("wake"), 0},
							[]any{alSym("=="), alSym("blocking"), 0},
							[]any{alSym("!="), alSym("take_first"), 0},
							[]any{alSym("!="), alSym("own"), 0},
							[]any{
								alSym("=="),
								[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sh")}, 48},
								alSym("ring"),
							},
							[]any{
								alSym("or"),
								[]any{alSym("=="), alSym("ndl"), 0},
								[]any{alSym(">"), []any{alSym("-"), alSym("ndl"), alSym("now")}, 1000000},
							},
							[]any{
								alSym("!="),
								[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ring")}, 232},
								0,
							},
							[]any{
								alSym("=="),
								[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ring")}, 216},
								0,
							},
							[]any{
								alSym("=="),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ring")}, 176},
								1,
							},
							[]any{
								alSym("=="),
								[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ring")}, 392},
								0,
							},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("sa"),
									alSym("i64"),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("tc-load"), alSym("base")}, 122888}},
										0,
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym("!="), alSym("sa"), 0},
									[]any{
										alSym("!="),
										[]any{alSym("call"), "rt_acr_uring_repoll", alSym("w"), alSym("ring"), alSym("sa")},
										0,
									},
								},
								[]any{
									alSym("set!"),
									alSym("wake"),
									[]any{alSym("call"), "rt_acr_uring_inline_poll", alSym("sh"), alSym("ring"), 0, alSym("own")},
								},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("wake"), 0},
						[]any{
							alSym("progn"),
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym("!="), alSym("blocking"), 0},
									[]any{alSym("!="), alSym("own"), 0},
									[]any{
										alSym("=="),
										[]any{
											alSym("load"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("stc"), 128088}},
											0,
										},
										0,
									},
								},
								[]any{
									alSym("store"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("stc"), 128088}},
									0,
									2,
								},
							},
							[]any{
								alSym("set!"),
								alSym("first_act"),
								[]any{
									alSym("call"),
									"rt_acr_wake_batch_on_worker",
									alSym("w"),
									alSym("wake"),
									alSym("take_first"),
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("!="), alSym("blocking"), 0},
								[]any{alSym("!="), alSym("def_rel"), 0},
							},
							[]any{
								alSym("set!"),
								alSym("first_act"),
								[]any{
									alSym("call"),
									"rt_acr_reactor_arm_rel_idle",
									alSym("w"),
									alSym("sh"),
									alSym("stc"),
									alSym("is_own"),
									alSym("take_first"),
								},
							},
						},
					},
					[]any{alSym("set!"), alSym("do_wait"), 0},
				},
			},
		},
		[]any{
			alSym("if"),
			[]any{
				alSym("and"),
				[]any{alSym("=="), alSym("first_act"), 0},
				[]any{alSym("!="), alSym("do_wait"), 0},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("epfd_w"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sh")}, 8},
					},
					[]any{alSym("ev_buf"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 1024}}},
					[]any{alSym("ts"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 16}}},
					[]any{
						alSym("n"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("blocking"), 0},
							[]any{alSym("call"), "rt_acr_sys_epoll_pwait", alSym("epfd_w"), alSym("ev_buf"), 64, 0, 0, 8},
							[]any{
								alSym("call"),
								"rt_acr_reactor_epoll_wait",
								alSym("epfd_w"),
								alSym("ev_buf"),
								alSym("ns"),
								alSym("ts"),
							},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("=="), alSym("n"), 0},
						[]any{alSym("=="), alSym("blocking"), 0},
						[]any{alSym("!="), alSym("take_first"), 0},
						[]any{alSym("!="), alSym("is_own"), 0},
						[]any{
							alSym("or"),
							[]any{alSym("=="), alSym("ndl"), 0},
							[]any{alSym(">"), []any{alSym("-"), alSym("ndl"), alSym("now")}, 1000000},
						},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("sa"),
								alSym("i64"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("tc-load"), alSym("base")}, 122888}},
									0,
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("sa"), 0},
							[]any{
								alSym("set!"),
								alSym("n"),
								[]any{
									alSym("call"),
									"rt_acr_reactor_epoll_repoll",
									alSym("w"),
									alSym("epfd_w"),
									alSym("ev_buf"),
									alSym("sa"),
								},
							},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym(">"), alSym("n"), 0},
					[]any{
						alSym("progn"),
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("!="), alSym("blocking"), 0},
								[]any{alSym("!="), alSym("is_own"), 0},
								[]any{alSym(">="), alSym("n"), 2},
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("stc"), 128088}},
								0,
								1,
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("!="),
								[]any{alSym("xchg"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sh")}, 0, 1},
								0,
							},
							[]any{alSym("call-void"), "rt_spin_lock", alSym("sh")},
						},
						[]any{
							alSym("let-mv"),
							[]any{[]any{alSym("wake"), alSym("i64")}, []any{alSym("info"), alSym("i64")}},
							[]any{
								alSym("call"),
								"rt_acr_reactor_dispatch_locked",
								alSym("sh"),
								alSym("ev_buf"),
								alSym("n"),
								0,
							},
							[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sh")}, 0, 0},
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym("!="), []any{alSym("and"), alSym("info"), 1}, 0},
									[]any{
										alSym("=="),
										alSym("sid"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 72},
									},
								},
								[]any{alSym("call-void"), "rt_acr_reactor_evfd_drain", alSym("sh")},
							},
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("wake"), 0},
								[]any{
									alSym("set!"),
									alSym("first_act"),
									[]any{
										alSym("call"),
										"rt_acr_wake_batch_on_worker",
										alSym("w"),
										alSym("wake"),
										alSym("take_first"),
									},
								},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym("=="), alSym("n"), 0},
							[]any{alSym("!="), alSym("blocking"), 0},
							[]any{alSym("!="), alSym("def_rel"), 0},
						},
						[]any{
							alSym("set!"),
							alSym("first_act"),
							[]any{
								alSym("call"),
								"rt_acr_reactor_arm_rel_idle",
								alSym("w"),
								alSym("sh"),
								alSym("stc"),
								alSym("is_own"),
								alSym("take_first"),
							},
						},
					},
				},
			},
		},
		[]any{
			alSym("if"),
			[]any{alSym("!="), alSym("blocking"), 0},
			[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sh")}, 72, 0},
		},
		[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sh")}, 88, 0},
		[]any{
			alSym("if"),
			[]any{
				alSym("!="),
				[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sh")}, 56},
				0,
			},
			[]any{alSym("call-void"), "rt_acr_upb_accept_release", alSym("sh")},
		},
		[]any{
			alSym("if"),
			[]any{alSym("!="), alSym("out_act"), 0},
			[]any{
				alSym("store"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), alSym("out_act")},
				0,
				alSym("first_act"),
			},
		},
	}}}}}, []any{
		alSym("routine"),
		"rt_acr_reactor_poll_shard",
		[]any{
			[]any{alSym("w"), alSym("i64")},
			[]any{alSym("blocking"), alSym("i64")},
			[]any{alSym("timer_dl"), alSym("i64")},
			[]any{alSym("take_first"), alSym("i64")},
			[]any{alSym("out_act"), alSym("i64")},
		},
		alSym("->"),
		nil,
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("tailcall"),
			"rt_acr_reactor_poll_shard_ex",
			alSym("w"),
			[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 72},
			alSym("blocking"),
			alSym("timer_dl"),
			alSym("take_first"),
			alSym("out_act"),
		},
	}}
}

// Emit the stalled-peer progress detector used by steal-polling.
// local
func xaAcrReactorCoreStalledRoutines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_reactor_peer_stalled",
			[]any{
				[]any{alSym("w"), alSym("i64")},
				[]any{alSym("sid"), alSym("i64")},
				[]any{alSym("own"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("snap"),
						alSym("i64"),
						[]any{
							alSym("+"),
							[]any{
								alSym("+"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 48},
								118784,
							},
							[]any{alSym("shl"), []any{alSym("and"), alSym("sid"), 255}, 4},
						},
					},
					[]any{
						alSym("tk"),
						alSym("i64"),
						[]any{
							alSym("+"),
							[]any{
								alSym("shl"),
								[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("own")}, 144},
								7,
							},
							[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("own")}, 120},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("!="),
						alSym("tk"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("snap")}, 0},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("snap")}, 0, alSym("tk")},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("snap")}, 8, 0},
						[]any{alSym("ret"), 0},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("now"), alSym("i64"), []any{alSym("call"), "rt_acr_now_ns"}},
						[]any{
							alSym("t0"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("snap")}, 8},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("t0"), 0},
						[]any{
							alSym("progn"),
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), alSym("snap")},
								8,
								[]any{alSym("if"), []any{alSym("<="), alSym("now"), 0}, 1, alSym("now")},
							},
							[]any{alSym("ret"), 0},
						},
					},
					[]any{
						alSym("ret"),
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("<"), alSym("now"), alSym("t0")},
								[]any{alSym(">="), []any{alSym("-"), alSym("now"), alSym("t0")}, 200000},
							},
							1,
							0,
						},
					},
				},
			},
		},
	}
}

// Emit peer-shard poll stealing and final-close fd deregistration.
// local
func xaAcrReactorCoreStealRoutines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_reactor_steal_poll_peers",
			[]any{
				[]any{alSym("w"), alSym("i64")},
				[]any{alSym("take_first"), alSym("i64")},
				[]any{alSym("out_act"), alSym("i64")},
				[]any{alSym("out_dl"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("shs"),
						alSym("i64"),
						[]any{
							alSym("load-acq"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_reactor_wshards"}},
							0,
						},
					},
					[]any{
						alSym("nsh"),
						alSym("i64"),
						[]any{
							alSym("load-acq"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_reactor_nwshards"}},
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
					[]any{
						alSym("nw"),
						alSym("i64"),
						[]any{
							alSym("load-acq"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_nworkers"}},
							0,
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("=="), alSym("shs"), 0},
						[]any{alSym("<="), alSym("nsh"), 1},
						[]any{alSym("=="), alSym("warr"), 0},
						[]any{alSym("<="), alSym("nw"), 1},
					},
					[]any{alSym("ret")},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("wid"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 72},
						},
						[]any{
							alSym("lim"),
							alSym("i64"),
							[]any{alSym("if"), []any{alSym("<"), alSym("nsh"), alSym("nw")}, alSym("nsh"), alSym("nw")},
						},
						[]any{alSym("now_p"), alSym("i64"), 0},
						[]any{alSym("sid"), alSym("i64"), 0},
					},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("sid"), alSym("lim")},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("sid"), alSym("wid")},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("sh"),
										alSym("i64"),
										[]any{alSym("+"), alSym("shs"), []any{alSym("shl"), alSym("sid"), 7}},
									},
									[]any{
										alSym("own"),
										alSym("i64"),
										[]any{alSym("+"), alSym("warr"), []any{alSym("*"), alSym("sid"), 192}},
									},
								},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("omode"),
											alSym("i64"),
											[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("own")}, 176},
										},
										[]any{
											alSym("fw"),
											alSym("i64"),
											[]any{
												alSym("and"),
												[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sh")}, 80},
												1,
											},
										},
										[]any{alSym("stalled"), alSym("i64"), 0},
									},
									[]any{
										alSym("if"),
										[]any{alSym("or"), []any{alSym("=="), alSym("omode"), 0}, []any{alSym("!="), alSym("fw"), 0}},
										[]any{
											alSym("progn"),
											[]any{
												alSym("if"),
												[]any{
													alSym("and"),
													[]any{alSym("!="), alSym("omode"), 2},
													[]any{
														alSym("!="),
														[]any{alSym("call"), "rt_acr_reactor_peer_stalled", alSym("w"), alSym("sid"), alSym("own")},
														0,
													},
												},
												[]any{
													alSym("progn"),
													[]any{alSym("set!"), alSym("stalled"), 1},
													[]any{
														alSym("if"),
														[]any{
															alSym(">"),
															[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sh")}, 32},
															0,
														},
														[]any{
															alSym("progn"),
															[]any{
																alSym("call-void"),
																"rt_acr_reactor_poll_shard_ex",
																alSym("w"),
																alSym("sid"),
																0,
																0,
																alSym("take_first"),
																alSym("out_act"),
															},
															[]any{
																alSym("if"),
																[]any{
																	alSym("and"),
																	[]any{alSym("!="), alSym("out_act"), 0},
																	[]any{alSym("!="), []any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("out_act")}, 0}, 0},
																},
																[]any{alSym("ret")},
															},
														},
													},
												},
											},
											[]any{
												alSym("if"),
												[]any{alSym("!="), alSym("out_dl"), 0},
												[]any{
													alSym("if"),
													[]any{alSym("or"), []any{alSym("!="), alSym("stalled"), 0}, []any{alSym("!="), alSym("fw"), 0}},
													[]any{
														alSym("if"),
														[]any{
															alSym(">"),
															[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sh")}, 32},
															0,
														},
														[]any{
															alSym("progn"),
															[]any{
																alSym("if"),
																[]any{alSym("=="), alSym("now_p"), 0},
																[]any{alSym("set!"), alSym("now_p"), []any{alSym("call"), "rt_acr_now_ns"}},
															},
															[]any{
																alSym("if"),
																[]any{alSym(">"), alSym("now_p"), 0},
																[]any{
																	alSym("let*"),
																	[]any{[]any{alSym("sdl"), alSym("i64"), []any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sh")}, 40}}, []any{alSym("cap_dl"), alSym("i64"), []any{alSym("+"), alSym("now_p"), 2000000}}, []any{alSym("want"), alSym("i64"), []any{alSym("if"), []any{alSym("and"), []any{alSym(">"), alSym("sdl"), alSym("now_p")}, []any{alSym("<"), alSym("sdl"), alSym("cap_dl")}}, alSym("sdl"), alSym("cap_dl")}}, []any{alSym("cur_d"), alSym("i64"), []any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("out_dl")}, 0}}},
																	[]any{alSym("if"), []any{alSym("or"), []any{alSym("=="), alSym("cur_d"), 0}, []any{alSym("<"), alSym("want"), alSym("cur_d")}}, []any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("out_dl")}, 0, alSym("want")}},
																},
															},
														},
													},
													[]any{
														alSym("progn"),
														[]any{
															alSym("if"),
															[]any{alSym("=="), alSym("now_p"), 0},
															[]any{alSym("set!"), alSym("now_p"), []any{alSym("call"), "rt_acr_now_ns"}},
														},
														[]any{
															alSym("if"),
															[]any{alSym(">"), alSym("now_p"), 0},
															[]any{
																alSym("let"),
																[]any{
																	[]any{alSym("want"), alSym("i64"), []any{alSym("+"), alSym("now_p"), 2000000}},
																	[]any{alSym("cur_d"), alSym("i64"), []any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("out_dl")}, 0}},
																},
																[]any{
																	alSym("if"),
																	[]any{alSym("or"), []any{alSym("=="), alSym("cur_d"), 0}, []any{alSym("<"), alSym("want"), alSym("cur_d")}},
																	[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("out_dl")}, 0, alSym("want")},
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
						[]any{alSym("set!"), alSym("sid"), []any{alSym("+"), alSym("sid"), 1}},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_reactor_lock_delete",
			[]any{[]any{alSym("fd"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("while"),
				[]any{alSym("=="), 1, 1},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("sb"), alSym("i64"), []any{alSym("call"), "rt_acr_reactor_lock_home", alSym("fd")}}},
					[]any{
						alSym("if"),
						[]any{alSym("=="), []any{alSym("call"), "rt_acr_uring_handoff_locked", alSym("sb")}, 0},
						[]any{alSym("ret"), alSym("sb")},
					},
					[]any{alSym("call-void"), "rt_acr_uring_kick", alSym("sb")},
					[]any{alSym("call-void"), "rt_spin_unlock", alSym("sb")},
					[]any{
						alSym("while"),
						[]any{
							alSym("!="),
							[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 88},
							0,
						},
						[]any{alSym("spin-hint")},
					},
				},
			},
			[]any{alSym("ret"), 0},
		},
		[]any{
			alSym("routine"),
			"rt_acr_reactor_del_fd",
			[]any{[]any{alSym("fd"), alSym("i64")}, []any{alSym("sync"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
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
				[]any{alSym("ret")},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("sp"),
						alSym("i64"),
						[]any{alSym("call"), "rt_acr_reactor_lock_delete", alSym("fd")},
					},
					[]any{
						alSym("epfd"),
						alSym("i64"),
						[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sp")}, 8},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("whd"), alSym("i64"), []any{alSym("+"), alSym("sp"), 24}},
						[]any{alSym("wake_head"), alSym("i64"), 0},
						[]any{alSym("moved"), alSym("i64"), 0},
						[]any{
							alSym("ring"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{
									alSym("=="),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sp")}, 64},
									0,
								},
								0,
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sp")}, 48},
							},
						},
						[]any{
							alSym("retire"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{
										alSym("!="),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sp")}, 64},
										0,
									},
									[]any{
										alSym("!="),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sp")}, 48},
										0,
									},
								},
								[]any{alSym("call"), "rt_acr_uring_forget_locked", alSym("sp"), alSym("fd")},
								0,
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym("=="), alSym("retire"), 0},
							[]any{alSym("!="), alSym("ring"), 0},
							[]any{
								alSym("!="),
								[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ring")}, 392},
								0,
							},
							[]any{
								alSym("!="),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ring")}, 232},
								0,
							},
							[]any{alSym("!="), []any{alSym("call"), "rt_acr_uring_local_p", alSym("sp")}, 0},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("=="),
								[]any{alSym("call"), "rt_acr_uring_submit_locked", alSym("sp"), alSym("ring")},
								0,
							},
							[]any{alSym("set!"), alSym("retire"), 1},
						},
					},
					[]any{alSym("call"), "rt_acr_sys_epoll_ctl", alSym("epfd"), 2, alSym("fd"), 0},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("stp"), alSym("i64"), []any{alSym("call"), "rt_acr_reactor_fdst_ptr", alSym("fd")}},
							[]any{
								alSym("st"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("stp"), 0},
									0,
									[]any{
										alSym("zext"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("stp")}, 0},
									},
								},
							},
						},
						[]any{alSym("set!"), alSym("moved"), []any{alSym("and"), alSym("st"), 32}},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("stp"), 0},
							[]any{
								alSym("store"),
								alSym("i32"),
								[]any{alSym("i64->ptr"), alSym("stp")},
								0,
								[]any{alSym("trunc"), alSym("i32"), []any{alSym("and"), alSym("st"), -256}},
							},
						},
					},
					[]any{
						alSym("let-mv"),
						[]any{[]any{alSym("c0"), alSym("i64")}, []any{alSym("noff"), alSym("i64")}},
						[]any{alSym("call"), "rt_acr_reactor_fd_iter", alSym("whd"), alSym("fd")},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("cur"), alSym("i64"), alSym("c0")}},
							[]any{
								alSym("while"),
								[]any{alSym("!="), alSym("cur"), 0},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("nxt"),
											alSym("i64"),
											[]any{
												alSym("load"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("cur"), alSym("noff")}},
												0,
											},
										},
									},
									[]any{
										alSym("if"),
										[]any{
											alSym("=="),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 16},
											alSym("fd"),
										},
										[]any{
											alSym("progn"),
											[]any{alSym("call-void"), "rt_acr_reactor_unlink_locked", alSym("whd"), alSym("cur")},
											[]any{
												alSym("if"),
												[]any{
													alSym("!="),
													[]any{
														alSym("and"),
														[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 112},
														1,
													},
													0,
												},
												[]any{alSym("call-void"), "rt_acr_uring_cancel_locked", alSym("sp"), alSym("cur"), -9},
												[]any{
													alSym("progn"),
													[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 48, -9},
													[]any{
														alSym("store"),
														alSym("i64"),
														[]any{alSym("i64->ptr"), alSym("cur")},
														0,
														alSym("wake_head"),
													},
													[]any{alSym("set!"), alSym("wake_head"), alSym("cur")},
												},
											},
										},
									},
									[]any{alSym("set!"), alSym("cur"), alSym("nxt")},
								},
							},
						},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("hp"), alSym("i64"), []any{alSym("call"), "rt_acr_reactor_fdsh_ptr", alSym("fd")}}},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("hp"), 0},
							[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("hp")}, 0, 0},
						},
					},
					[]any{alSym("call-void"), "rt_spin_unlock", alSym("sp")},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("retire"), 0},
						[]any{alSym("call-void"), "rt_acr_uring_retire", alSym("sp")},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("wake_head"), 0},
						[]any{alSym("call-void"), "rt_acr_reactor_wake_list", alSym("wake_head")},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym("!="), alSym("sync"), 0},
							[]any{alSym("or"), []any{alSym("!="), alSym("ring"), 0}, []any{alSym("!="), alSym("moved"), 0}},
						},
						[]any{alSym("call-void"), "rt_acr_uring_close_sync", alSym("sp"), alSym("moved"), 1},
					},
				},
			},
		},
	}
}

// Emit waiter cancellation by predicate, close key and close key plus fd.
// local
func xaAcrReactorCoreCancelRoutines() any {
	return []any{[]any{
		alSym("routine"),
		"rt_acr_reactor_cancel_where",
		[]any{
			[]any{alSym("off"), alSym("i64")},
			[]any{alSym("key"), alSym("i64")},
			[]any{alSym("res"), alSym("i64")},
		},
		alSym("->"),
		nil,
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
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
			[]any{alSym("ret")},
		},
		[]any{
			alSym("let"),
			[]any{
				[]any{
					alSym("ns"),
					alSym("i64"),
					[]any{
						alSym("load-acq"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_reactor_nshards"}},
						0,
					},
				},
				[]any{
					alSym("base"),
					alSym("i64"),
					[]any{
						alSym("load-acq"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_reactor_shard_base"}},
						0,
					},
				},
				[]any{alSym("si"), alSym("i64"), 0},
			},
			[]any{
				alSym("if"),
				[]any{alSym("and"), []any{alSym(">"), alSym("ns"), 0}, []any{alSym("!="), alSym("base"), 0}},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("si"), alSym("ns")},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("sb"),
								alSym("i64"),
								[]any{alSym("+"), alSym("base"), []any{alSym("shl"), alSym("si"), 7}},
							},
							[]any{alSym("rlk"), alSym("i64"), alSym("sb")},
							[]any{
								alSym("epfd"),
								alSym("i64"),
								[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 8},
							},
							[]any{alSym("whd"), alSym("i64"), []any{alSym("+"), alSym("sb"), 24}},
							[]any{alSym("wake_head"), alSym("i64"), 0},
						},
						[]any{alSym("call-void"), "rt_spin_lock", alSym("rlk")},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("cur"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("whd")}, 0},
								},
							},
							[]any{
								alSym("while"),
								[]any{alSym("!="), alSym("cur"), 0},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("nxt"),
											alSym("i64"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 0},
										},
									},
									[]any{
										alSym("if"),
										[]any{
											alSym("or"),
											[]any{
												alSym("=="),
												[]any{
													alSym("load"),
													alSym("i64"),
													[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("cur"), alSym("off")}},
													0,
												},
												alSym("key"),
											},
											[]any{
												alSym("and"),
												[]any{alSym("=="), alSym("off"), 64},
												[]any{
													alSym("=="),
													[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 80},
													alSym("key"),
												},
											},
										},
										[]any{
											alSym("let"),
											[]any{
												[]any{
													alSym("wfd"),
													alSym("i64"),
													[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 16},
												},
											},
											[]any{alSym("call-void"), "rt_acr_reactor_unlink_locked", alSym("whd"), alSym("cur")},
											[]any{
												alSym("if"),
												[]any{
													alSym("!="),
													[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 112},
													0,
												},
												[]any{alSym("call-void"), "rt_acr_uring_cancel_locked", alSym("sb"), alSym("cur"), alSym("res")},
												[]any{
													alSym("progn"),
													[]any{
														alSym("if"),
														[]any{alSym("=="), []any{alSym("call"), "rt_acr_reactor_fd_et_locked", alSym("wfd")}, 0},
														[]any{
															alSym("call-void"),
															"rt_acr_reactor_rearm_or_del_locked",
															alSym("whd"),
															alSym("epfd"),
															alSym("wfd"),
														},
													},
													[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 48, alSym("res")},
													[]any{
														alSym("store"),
														alSym("i64"),
														[]any{alSym("i64->ptr"), alSym("cur")},
														0,
														alSym("wake_head"),
													},
													[]any{alSym("set!"), alSym("wake_head"), alSym("cur")},
												},
											},
										},
									},
									[]any{alSym("set!"), alSym("cur"), alSym("nxt")},
								},
							},
						},
						[]any{alSym("call-void"), "rt_spin_unlock", alSym("rlk")},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("wake_head"), 0},
							[]any{alSym("call-void"), "rt_acr_reactor_wake_list", alSym("wake_head")},
						},
					},
					[]any{alSym("set!"), alSym("si"), []any{alSym("+"), alSym("si"), 1}},
				},
			},
		},
		[]any{
			alSym("let"),
			[]any{
				[]any{
					alSym("wshs"),
					alSym("i64"),
					[]any{
						alSym("load-acq"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_reactor_wshards"}},
						0,
					},
				},
				[]any{
					alSym("nwsh"),
					alSym("i64"),
					[]any{
						alSym("load-acq"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_reactor_nwshards"}},
						0,
					},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym("and"), []any{alSym("!="), alSym("wshs"), 0}, []any{alSym(">"), alSym("nwsh"), 0}},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("ws"), alSym("i64"), 0}},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("ws"), alSym("nwsh")},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("sh"),
									alSym("i64"),
									[]any{alSym("+"), alSym("wshs"), []any{alSym("shl"), alSym("ws"), 7}},
								},
								[]any{alSym("wh2"), alSym("i64"), 0},
								[]any{alSym("retire"), alSym("i64"), 0},
							},
							[]any{alSym("call-void"), "rt_spin_lock", alSym("sh")},
							[]any{
								alSym("let*"),
								[]any{
									[]any{alSym("swhd"), alSym("i64"), []any{alSym("+"), alSym("sh"), 24}},
									[]any{
										alSym("cur"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("swhd")}, 0},
									},
								},
								[]any{
									alSym("while"),
									[]any{alSym("!="), alSym("cur"), 0},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("nxt"),
												alSym("i64"),
												[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 0},
											},
										},
										[]any{
											alSym("if"),
											[]any{
												alSym("or"),
												[]any{
													alSym("=="),
													[]any{
														alSym("load"),
														alSym("i64"),
														[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("cur"), alSym("off")}},
														0,
													},
													alSym("key"),
												},
												[]any{
													alSym("and"),
													[]any{alSym("=="), alSym("off"), 64},
													[]any{
														alSym("=="),
														[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 80},
														alSym("key"),
													},
												},
											},
											[]any{
												alSym("progn"),
												[]any{alSym("call-void"), "rt_acr_reactor_unlink_locked", alSym("swhd"), alSym("cur")},
												[]any{
													alSym("if"),
													[]any{
														alSym("=="),
														[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 112},
														2,
													},
													[]any{
														alSym("let*"),
														[]any{
															[]any{
																alSym("fd"),
																alSym("i64"),
																[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 16},
															},
															[]any{alSym("sp"), alSym("i64"), []any{alSym("call"), "rt_acr_reactor_fdst_ptr", alSym("fd")}},
														},
														[]any{
															alSym("if"),
															[]any{
																alSym("and"),
																[]any{alSym("=="), alSym("off"), 40},
																[]any{alSym("=="), []any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sp")}, 8}, 0},
																[]any{alSym("=="), []any{alSym("call"), "rt_acr_upb_pinned", alSym("sh"), alSym("fd")}, 0},
															},
															[]any{
																alSym("set!"),
																alSym("retire"),
																[]any{alSym("or"), alSym("retire"), []any{alSym("call"), "rt_acr_uring_forget_locked", alSym("sh"), alSym("fd")}},
															},
															[]any{alSym("call-void"), "rt_acr_uring_writer_left_locked", alSym("sh"), alSym("cur")},
														},
													},
												},
												[]any{
													alSym("if"),
													[]any{
														alSym("=="),
														[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 112},
														8,
													},
													[]any{
														alSym("call-void"),
														"rt_acr_udp_wait_cancelled",
														alSym("sh"),
														[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 16},
													},
												},
												[]any{
													alSym("if"),
													[]any{
														alSym("=="),
														[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 112},
														3,
													},
													[]any{alSym("call-void"), "rt_acr_upb_cancel_locked", alSym("sh"), alSym("cur"), alSym("res")},
													[]any{
														alSym("progn"),
														[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 48, alSym("res")},
														[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 0, alSym("wh2")},
														[]any{alSym("set!"), alSym("wh2"), alSym("cur")},
													},
												},
											},
										},
										[]any{alSym("set!"), alSym("cur"), alSym("nxt")},
									},
								},
							},
							[]any{alSym("call-void"), "rt_spin_unlock", alSym("sh")},
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("retire"), 0},
								[]any{alSym("call-void"), "rt_acr_uring_retire", alSym("sh")},
							},
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("wh2"), 0},
								[]any{alSym("call-void"), "rt_acr_reactor_wake_list", alSym("wh2")},
							},
						},
						[]any{alSym("set!"), alSym("ws"), []any{alSym("+"), alSym("ws"), 1}},
					},
				},
			},
		},
	}, []any{
		alSym("routine"),
		"rt_acr_reactor_cancel_key",
		[]any{[]any{alSym("close_key"), alSym("i64")}},
		alSym("->"),
		nil,
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("if"),
			[]any{alSym("!="), alSym("close_key"), 0},
			[]any{alSym("call-void"), "rt_acr_reactor_cancel_where", 64, alSym("close_key"), -9},
		},
	}, []any{
		alSym("routine"),
		"rt_acr_reactor_cancel_key_fd",
		[]any{[]any{alSym("close_key"), alSym("i64")}, []any{alSym("fd"), alSym("i64")}},
		alSym("->"),
		nil,
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{alSym("if"), []any{alSym("=="), alSym("close_key"), 0}, []any{alSym("ret")}},
		[]any{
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
			[]any{alSym("ret")},
		},
		[]any{
			alSym("let"),
			[]any{[]any{alSym("wp"), alSym("i64"), []any{alSym("call"), "rt_acr_reactor_fdwt_ptr", alSym("fd")}}},
			[]any{
				alSym("if"),
				[]any{alSym("=="), alSym("wp"), 0},
				[]any{
					alSym("progn"),
					[]any{alSym("call-void"), "rt_acr_reactor_cancel_where", 64, alSym("close_key"), -9},
					[]any{alSym("ret")},
				},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("sp"), alSym("i64"), []any{alSym("call"), "rt_acr_reactor_lock_home", alSym("fd")}},
					[]any{alSym("rlk"), alSym("i64"), alSym("sp")},
					[]any{
						alSym("epfd"),
						alSym("i64"),
						[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sp")}, 8},
					},
					[]any{alSym("whd"), alSym("i64"), []any{alSym("+"), alSym("sp"), 24}},
					[]any{alSym("wake_head"), alSym("i64"), 0},
					[]any{alSym("hit"), alSym("i64"), 0},
					[]any{alSym("cur"), alSym("i64"), 0},
				},
				[]any{
					alSym("set!"),
					alSym("cur"),
					[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wp")}, 0},
				},
				[]any{
					alSym("while"),
					[]any{alSym("!="), alSym("cur"), 0},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("nxt"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 120},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{
									alSym("=="),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 64},
									alSym("close_key"),
								},
								[]any{
									alSym("=="),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 80},
									alSym("close_key"),
								},
							},
							[]any{
								alSym("progn"),
								[]any{alSym("call-void"), "rt_acr_reactor_unlink_locked", alSym("whd"), alSym("cur")},
								[]any{
									alSym("if"),
									[]any{
										alSym("=="),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 112},
										2,
									},
									[]any{alSym("call-void"), "rt_acr_uring_writer_left_locked", alSym("sp"), alSym("cur")},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("!="),
										[]any{
											alSym("and"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 112},
											1,
										},
										0,
									},
									[]any{alSym("call-void"), "rt_acr_uring_cancel_locked", alSym("sp"), alSym("cur"), -9},
									[]any{
										alSym("progn"),
										[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 48, -9},
										[]any{
											alSym("store"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), alSym("cur")},
											0,
											alSym("wake_head"),
										},
										[]any{alSym("set!"), alSym("wake_head"), alSym("cur")},
										[]any{
											alSym("if"),
											[]any{
												alSym("=="),
												[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 112},
												0,
											},
											[]any{alSym("set!"), alSym("hit"), 1},
										},
									},
								},
							},
						},
						[]any{alSym("set!"), alSym("cur"), alSym("nxt")},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("!="), alSym("hit"), 0},
						[]any{alSym("=="), []any{alSym("call"), "rt_acr_reactor_fd_et_locked", alSym("fd")}, 0},
					},
					[]any{
						alSym("call-void"),
						"rt_acr_reactor_rearm_or_del_locked",
						alSym("whd"),
						alSym("epfd"),
						alSym("fd"),
					},
				},
				[]any{alSym("call-void"), "rt_spin_unlock", alSym("rlk")},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("wake_head"), 0},
					[]any{alSym("call-void"), "rt_acr_reactor_wake_list", alSym("wake_head")},
				},
				[]any{alSym("fence")},
				[]any{
					alSym("if"),
					[]any{
						alSym("!="),
						[]any{
							alSym("load-acq"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_reactor_k2n"}},
							0,
						},
						0,
					},
					[]any{alSym("call-void"), "rt_acr_reactor_cancel_where", 64, alSym("close_key"), -9},
				},
			},
		},
	}}
}

// Emit actor cancellation, deadline expiry, edge caching and event dispatch.
// local
func xaAcrReactorCoreDispatchRoutines() any {
	return []any{[]any{
		alSym("routine"),
		"rt_acr_reactor_cancel_actor",
		[]any{[]any{alSym("act"), alSym("i64")}},
		alSym("->"),
		nil,
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("if"),
			[]any{alSym("!="), alSym("act"), 0},
			[]any{alSym("call-void"), "rt_acr_reactor_cancel_where", 40, alSym("act"), -4},
		},
	}, []any{
		alSym("routine"),
		"rt_acr_reactor_expire",
		[]any{[]any{alSym("sb"), alSym("i64")}, []any{alSym("now"), alSym("i64")}},
		alSym("->"),
		[]any{alSym("i64")},
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("while"),
			[]any{alSym("=="), 1, 1},
			[]any{alSym("call-void"), "rt_spin_lock", alSym("sb")},
			[]any{
				alSym("let-mv"),
				[]any{[]any{alSym("next"), alSym("i64")}, []any{alSym("wake"), alSym("i64")}},
				[]any{alSym("call"), "rt_acr_reactor_expire_locked", alSym("sb"), alSym("now"), 0},
				[]any{alSym("call-void"), "rt_spin_unlock", alSym("sb")},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("wake"), 0},
					[]any{alSym("call-void"), "rt_acr_reactor_wake_list", alSym("wake")},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("=="), alSym("next"), 0},
						[]any{alSym(">"), alSym("next"), alSym("now")},
					},
					[]any{alSym("ret"), alSym("next")},
				},
			},
		},
		[]any{alSym("ret"), 0},
	}, []any{
		alSym("routine"),
		"rt_acr_reactor_cache_edge_locked",
		[]any{
			[]any{alSym("sp"), alSym("i64")},
			[]any{alSym("rev"), alSym("i64")},
			[]any{alSym("taken"), alSym("i64")},
		},
		alSym("->"),
		nil,
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("if"),
			[]any{alSym("!="), []any{alSym("and"), alSym("rev"), 8219}, 0},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("e1"),
						alSym("i64"),
						[]any{
							alSym("zext"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("sp")}, 4},
						},
					},
				},
				[]any{
					alSym("store-rel"),
					alSym("i32"),
					[]any{alSym("i64->ptr"), alSym("sp")},
					4,
					[]any{
						alSym("trunc"),
						alSym("i32"),
						[]any{
							alSym("or"),
							[]any{
								alSym("or"),
								[]any{alSym("and"), []any{alSym("+"), alSym("e1"), 1}, 2147483647},
								[]any{alSym("and"), alSym("e1"), 2147483648},
							},
							[]any{
								alSym("if"),
								[]any{alSym("!="), []any{alSym("and"), alSym("rev"), 8218}, 0},
								2147483648,
								0,
							},
						},
					},
				},
			},
		},
		[]any{
			alSym("store"),
			alSym("i32"),
			[]any{alSym("i64->ptr"), alSym("sp")},
			0,
			[]any{
				alSym("trunc"),
				alSym("i32"),
				[]any{
					alSym("or"),
					[]any{
						alSym("or"),
						[]any{
							alSym("zext"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("sp")}, 0},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("taken"), 0},
							[]any{alSym("and"), alSym("rev"), 24},
							0,
						},
					},
					[]any{
						alSym("and"),
						[]any{alSym("and"), alSym("rev"), 5},
						[]any{alSym("xor"), alSym("taken"), -1},
					},
				},
			},
		},
	}, []any{alSym("routine"), "rt_acr_reactor_dispatch_locked", []any{
		[]any{alSym("sb"), alSym("i64")},
		[]any{alSym("ev_buf"), alSym("i64")},
		[]any{alSym("n"), alSym("i64")},
		[]any{alSym("wake0"), alSym("i64")},
	}, alSym("->"), []any{alSym("i64"), alSym("i64")}, []any{alSym("attrs"), alSym("noguard")}, []any{alSym("let*"), []any{
		[]any{
			alSym("epfd"),
			alSym("i64"),
			[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 8},
		},
		[]any{alSym("whd"), alSym("i64"), []any{alSym("+"), alSym("sb"), 24}},
		[]any{
			alSym("tbl"),
			alSym("i64"),
			[]any{
				alSym("load-acq"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_reactor_fdst"}},
				0,
			},
		},
		[]any{
			alSym("owner"),
			alSym("i64"),
			[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 64},
		},
		[]any{
			alSym("fast_sh"),
			alSym("i64"),
			[]any{
				alSym("if"),
				[]any{
					alSym("and"),
					[]any{alSym("!="), alSym("owner"), 0},
					[]any{
						alSym("=="),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 48},
						0,
					},
				},
				1,
				0,
			},
		},
	}, []any{alSym("let"), []any{
		[]any{alSym("w_ready"), alSym("i64"), alSym("wake0")},
		[]any{alSym("drain"), alSym("i64"), 0},
		[]any{alSym("ep"), alSym("i64"), alSym("ev_buf")},
		[]any{alSym("i"), alSym("i64"), 0},
	}, []any{alSym("while"), []any{alSym("<"), alSym("i"), alSym("n")}, []any{alSym("let*"), []any{
		[]any{
			alSym("rev"),
			alSym("i64"),
			[]any{
				alSym("and"),
				[]any{
					alSym("zext"),
					alSym("i64"),
					[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("ep")}, 0},
				},
				4294967295,
			},
		},
		[]any{
			alSym("dat"),
			alSym("i64"),
			[]any{
				alSym("load"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), alSym("ep")},
				[]any{alSym("if"), []any{alSym("=="), []any{alSym("arch-id")}, 0}, 4, 8},
			},
		},
	}, []any{alSym("if"), []any{alSym("=="), alSym("dat"), 0}, []any{alSym("set!"), alSym("drain"), 1}, []any{
		alSym("let*"),
		[]any{
			[]any{
				alSym("wfd"),
				alSym("i64"),
				[]any{alSym("-"), []any{alSym("and"), alSym("dat"), 4294967295}, 1},
			},
			[]any{
				alSym("slot"),
				alSym("i64"),
				[]any{
					alSym("if"),
					[]any{alSym("u<"), alSym("wfd"), 1048576},
					[]any{alSym("+"), alSym("tbl"), []any{alSym("shl"), alSym("wfd"), 6}},
					0,
				},
			},
			[]any{
				alSym("tag"),
				alSym("i64"),
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("slot"), 0},
					0,
					[]any{
						alSym("and"),
						[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("slot")}, 16},
						65535,
					},
				},
			},
		},
		[]any{
			alSym("if"),
			[]any{
				alSym("and"),
				[]any{alSym(">"), alSym("dat"), 0},
				[]any{alSym(">="), alSym("wfd"), 0},
				[]any{alSym("=="), alSym("tag"), alSym("owner")},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("egen"), alSym("i64"), []any{alSym("shr"), alSym("dat"), 32}},
					[]any{alSym("sp"), alSym("i64"), alSym("slot")},
					[]any{
						alSym("st"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("sp"), 0},
							0,
							[]any{
								alSym("zext"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("sp")}, 0},
							},
						},
					},
					[]any{alSym("et"), alSym("i64"), []any{alSym("and"), alSym("st"), 128}},
					[]any{alSym("taken"), alSym("i64"), 0},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("et"), 0},
						[]any{alSym("=="), alSym("egen"), []any{alSym("shr"), alSym("st"), 8}},
						[]any{alSym(">="), alSym("egen"), 1073741824},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("c2"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("slot"), 0},
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("whd")}, 0},
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("slot")}, 8},
								},
							},
							[]any{
								alSym("noff"),
								alSym("i64"),
								[]any{alSym("if"), []any{alSym("=="), alSym("slot"), 0}, 0, 120},
							},
						},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("matched"), alSym("i64"), 0}},
							[]any{
								alSym("while"),
								[]any{alSym("!="), alSym("c2"), 0},
								[]any{
									alSym("let"),
									[]any{[]any{alSym("n2"), alSym("i64"), []any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), []any{alSym("+"), alSym("c2"), alSym("noff")}}, 0}}},
									[]any{
										alSym("if"),
										[]any{alSym("and"), []any{alSym("=="), []any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("c2")}, 16}, alSym("wfd")}, []any{alSym("=="), []any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("c2")}, 112}, 0}, []any{alSym("or"), []any{alSym("!="), alSym("et"), 0}, []any{alSym("=="), []any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("c2")}, 136}, alSym("egen")}}},
										[]any{alSym("let"), []any{[]any{alSym("em"), alSym("i64"), []any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("c2")}, 24}}}, []any{alSym("set!"), alSym("matched"), 1}, []any{alSym("if"), []any{alSym("or"), []any{alSym("!="), []any{alSym("and"), alSym("em"), alSym("rev")}, 0}, []any{alSym("!="), []any{alSym("and"), alSym("rev"), 24}, 0}, []any{alSym("and"), []any{alSym("!="), []any{alSym("and"), alSym("em"), 1}, 0}, []any{alSym("!="), []any{alSym("and"), alSym("rev"), 8192}, 0}}}, []any{alSym("progn"), []any{alSym("set!"), alSym("taken"), []any{alSym("or"), alSym("taken"), alSym("em")}}, []any{alSym("if"), []any{alSym("and"), []any{alSym("!="), alSym("slot"), 0}, []any{alSym("!="), alSym("et"), 0}, []any{alSym("!="), alSym("fast_sh"), 0}, []any{alSym("=="), []any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("c2")}, 88}, 0}}, []any{alSym("let*"), []any{[]any{alSym("nxt"), alSym("i64"), []any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("c2")}, 0}}, []any{alSym("prv"), alSym("i64"), []any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("c2")}, 8}}, []any{alSym("fn"), alSym("i64"), []any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("c2")}, 120}}, []any{alSym("fp"), alSym("i64"), []any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("c2")}, 128}}, []any{alSym("rem"), alSym("i64"), []any{alSym("-"), []any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 32}, 1}}}, []any{alSym("if"), []any{alSym("!="), alSym("prv"), 0}, []any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("prv")}, 0, alSym("nxt")}, []any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("whd")}, 0, alSym("nxt")}}, []any{alSym("if"), []any{alSym("!="), alSym("nxt"), 0}, []any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("nxt")}, 8, alSym("prv")}}, []any{alSym("if"), []any{alSym("!="), alSym("fp"), 0}, []any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("fp")}, 120, alSym("fn")}, []any{alSym("if"), []any{alSym("=="), []any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("slot")}, 8}, alSym("c2")}, []any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("slot")}, 8, alSym("fn")}}}, []any{alSym("if"), []any{alSym("!="), alSym("fn"), 0}, []any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("fn")}, 128, alSym("fp")}}, []any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("c2")}, 8, 0}, []any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("c2")}, 120, 0}, []any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("c2")}, 128, 0}, []any{alSym("if"), []any{alSym("=="), alSym("rem"), 0}, []any{alSym("progn"), []any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 80, 0}, []any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 40, 0}}}, []any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 32, alSym("rem")}}, []any{alSym("call-void"), "rt_acr_reactor_unlink_locked", alSym("whd"), alSym("c2")}}, []any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("c2")}, 48, alSym("rev")}, []any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("c2")}, 0, alSym("w_ready")}, []any{alSym("set!"), alSym("w_ready"), alSym("c2")}}}},
									},
									[]any{alSym("set!"), alSym("c2"), alSym("n2")},
								},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym("!="), alSym("et"), 0},
									[]any{alSym("!="), []any{alSym("and"), alSym("rev"), 8219}, 0},
								},
								[]any{
									alSym("let*"),
									[]any{
										[]any{alSym("epp"), alSym("i64"), []any{alSym("+"), alSym("slot"), 4}},
										[]any{alSym("e1"), alSym("i64"), []any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("epp")}, 0}}},
									},
									[]any{
										alSym("store-rel"),
										alSym("i32"),
										[]any{alSym("i64->ptr"), alSym("epp")},
										0,
										[]any{alSym("trunc"), alSym("i32"), []any{alSym("or"), []any{alSym("or"), []any{alSym("and"), []any{alSym("+"), alSym("e1"), 1}, 2147483647}, []any{alSym("and"), alSym("e1"), 2147483648}}, []any{alSym("if"), []any{alSym("!="), []any{alSym("and"), alSym("rev"), 8218}, 0}, 2147483648, 0}}},
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("et"), 0},
								[]any{
									alSym("store"),
									alSym("i32"),
									[]any{alSym("i64->ptr"), alSym("sp")},
									0,
									[]any{
										alSym("trunc"),
										alSym("i32"),
										[]any{alSym("or"), []any{alSym("or"), alSym("st"), []any{alSym("if"), []any{alSym("=="), alSym("taken"), 0}, []any{alSym("and"), alSym("rev"), 24}, 0}}, []any{alSym("and"), []any{alSym("and"), alSym("rev"), 5}, []any{alSym("xor"), alSym("taken"), -1}}},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("matched"), 0},
									[]any{
										alSym("call-void"),
										"rt_acr_reactor_rearm_or_del_locked",
										alSym("whd"),
										alSym("epfd"),
										alSym("wfd"),
									},
								},
							},
						},
					},
				},
			},
		},
	}}}, []any{
		alSym("set!"),
		alSym("ep"),
		[]any{
			alSym("+"),
			alSym("ep"),
			[]any{alSym("if"), []any{alSym("=="), []any{alSym("arch-id")}, 0}, 12, 16},
		},
	}, []any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}}}, []any{alSym("ret"), alSym("w_ready"), alSym("drain")}}}}, []any{
		alSym("routine"),
		"rt_acr_reactor_dispatch",
		[]any{
			[]any{alSym("sb"), alSym("i64")},
			[]any{alSym("ev_buf"), alSym("i64")},
			[]any{alSym("n"), alSym("i64")},
		},
		alSym("->"),
		[]any{alSym("i64")},
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{alSym("call-void"), "rt_spin_lock", alSym("sb")},
		[]any{
			alSym("let-mv"),
			[]any{[]any{alSym("wake"), alSym("i64")}, []any{alSym("info"), alSym("i64")}},
			[]any{
				alSym("call"),
				"rt_acr_reactor_dispatch_locked",
				alSym("sb"),
				alSym("ev_buf"),
				alSym("n"),
				0,
			},
			[]any{alSym("call-void"), "rt_spin_unlock", alSym("sb")},
			[]any{
				alSym("if"),
				[]any{alSym("!="), alSym("wake"), 0},
				[]any{alSym("call-void"), "rt_acr_reactor_wake_list", alSym("wake")},
			},
			[]any{alSym("ret"), alSym("info")},
		},
	}}
}

// Emit the ensure step that allocates worker-integrated shards and their optional inline rings.
// local
func xaAcrReactorEnsureWorkerForms() any {
	return []any{
		[]any{
			alSym("impl"),
			[]any{alSym("apple"), []any{alSym("progn")}},
			[]any{
				alSym("portable"),
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("=="), alSym("sim_on"), 0},
						[]any{
							alSym("=="),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("shards")}, 40},
							0,
						},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("nw0"),
								alSym("i64"),
								[]any{
									alSym("load-acq"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_nworkers"}},
									0,
								},
							},
							[]any{
								alSym("ncpu_r"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{alSym(">"), alSym("nw0"), 0},
									alSym("nw0"),
									[]any{alSym("call"), "rt_w2p_count_online_cpus"},
								},
							},
							[]any{
								alSym("def_wr"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{alSym("<="), alSym("ncpu_r"), 0},
									1,
									[]any{alSym("if"), []any{alSym(">"), alSym("ncpu_r"), 4}, 4, alSym("ncpu_r")},
								},
							},
							[]any{
								alSym("nw_sh"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{alSym(">"), alSym("nw0"), 0},
									alSym("nw0"),
									[]any{
										alSym("call"),
										"rt_acr_parse_env_u64",
										[]any{alSym("val->i64"), []any{alSym("data"), "acr_d_r_env_workers"}},
										18,
										alSym("def_wr"),
										1,
										256,
									},
								},
							},
							[]any{
								alSym("wbytes"),
								alSym("i64"),
								[]any{alSym("and"), []any{alSym("+"), []any{alSym("shl"), alSym("nw_sh"), 7}, 4095}, -4096},
							},
							[]any{
								alSym("wshs"),
								alSym("i64"),
								[]any{alSym("sys"), alSym("mmap"), 0, alSym("wbytes"), 3, 34, -1, 0},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym(">"), alSym("wshs"), 0},
								[]any{alSym("u<="), alSym("wshs"), -4096},
							},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("wi"), alSym("i64"), 0}, []any{alSym("ok_w"), alSym("i64"), 1}},
								[]any{
									alSym("while"),
									[]any{alSym("<"), alSym("wi"), alSym("nw_sh")},
									[]any{
										alSym("let*"),
										[]any{
											[]any{
												alSym("wsh"),
												alSym("i64"),
												[]any{alSym("+"), alSym("wshs"), []any{alSym("shl"), alSym("wi"), 7}},
											},
											[]any{alSym("wep"), alSym("i64"), []any{alSym("call"), "rt_acr_sys_epoll_create1", 524288}},
											[]any{
												alSym("wev"),
												alSym("i64"),
												[]any{
													alSym("if"),
													[]any{alSym(">="), alSym("wep"), 0},
													[]any{alSym("call"), "rt_acr_sys_eventfd2", 0, 526336},
													-1,
												},
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym("or"), []any{alSym("<"), alSym("wep"), 0}, []any{alSym("<"), alSym("wev"), 0}},
											[]any{
												alSym("progn"),
												[]any{
													alSym("if"),
													[]any{alSym(">="), alSym("wep"), 0},
													[]any{alSym("sys-void"), alSym("close"), alSym("wep")},
												},
												[]any{alSym("set!"), alSym("ok_w"), 0},
												[]any{alSym("break")},
											},
										},
										[]any{alSym("call-void"), "rt_acr_reactor_pack_ev", alSym("ev_i"), 1, 0},
										[]any{
											alSym("if"),
											[]any{
												alSym("<"),
												[]any{alSym("call"), "rt_acr_sys_epoll_ctl", alSym("wep"), 1, alSym("wev"), alSym("ev_i")},
												0,
											},
											[]any{
												alSym("progn"),
												[]any{alSym("sys-void"), alSym("close"), alSym("wev")},
												[]any{alSym("sys-void"), alSym("close"), alSym("wep")},
												[]any{alSym("set!"), alSym("ok_w"), 0},
												[]any{alSym("break")},
											},
										},
										[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wsh")}, 8, alSym("wep")},
										[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wsh")}, 16, alSym("wev")},
										[]any{
											alSym("store"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), alSym("wsh")},
											64,
											[]any{alSym("+"), alSym("wi"), 1},
										},
									},
									[]any{alSym("set!"), alSym("wi"), []any{alSym("+"), alSym("wi"), 1}},
								},
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("ok_w"), 0},
									[]any{
										alSym("progn"),
										[]any{
											alSym("if"),
											[]any{alSym("!="), alSym("inline_ring"), 0},
											[]any{
												alSym("let"),
												[]any{[]any{alSym("ri"), alSym("i64"), 0}},
												[]any{
													alSym("while"),
													[]any{alSym("<"), alSym("ri"), alSym("nw_sh")},
													[]any{
														alSym("let"),
														[]any{
															[]any{
																alSym("ring"),
																alSym("i64"),
																[]any{alSym("call"), "rt_acr_uring_open", 1, []any{alSym("-"), alSym("inline_ring"), 1}},
															},
														},
														[]any{
															alSym("store"),
															alSym("i64"),
															[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("wshs"), []any{alSym("shl"), alSym("ri"), 7}}},
															48,
															alSym("ring"),
														},
													},
													[]any{alSym("set!"), alSym("ri"), []any{alSym("+"), alSym("ri"), 1}},
												},
											},
										},
										[]any{
											alSym("store-rel"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_reactor_nwshards"}},
											0,
											alSym("nw_sh"),
										},
										[]any{
											alSym("store-rel"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_reactor_wshards"}},
											0,
											alSym("wshs"),
										},
									},
									[]any{
										alSym("let"),
										[]any{[]any{alSym("ci"), alSym("i64"), 0}},
										[]any{
											alSym("while"),
											[]any{alSym("<"), alSym("ci"), alSym("wi")},
											[]any{
												alSym("let"),
												[]any{
													[]any{
														alSym("wsh"),
														alSym("i64"),
														[]any{alSym("+"), alSym("wshs"), []any{alSym("shl"), alSym("ci"), 7}},
													},
												},
												[]any{
													alSym("sys-void"),
													alSym("close"),
													[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wsh")}, 16},
												},
												[]any{
													alSym("sys-void"),
													alSym("close"),
													[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wsh")}, 8},
												},
											},
											[]any{alSym("set!"), alSym("ci"), []any{alSym("+"), alSym("ci"), 1}},
										},
										[]any{alSym("sys-void"), alSym("munmap"), alSym("wshs"), alSym("wbytes")},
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

// Emit the ensure steps that create each fallback shard's epoll and eventfd, then spawn its reactor thread.
// local
func xaAcrReactorEnsureThreadForms() any {
	return []any{
		[]any{
			alSym("while"),
			[]any{alSym("<"), alSym("si"), alSym("nshards")},
			[]any{
				alSym("impl"),
				[]any{
					alSym("apple"),
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("sb"),
								alSym("i64"),
								[]any{alSym("+"), alSym("shards"), []any{alSym("shl"), alSym("si"), 7}},
							},
							[]any{alSym("epfd"), alSym("i64"), []any{alSym("call"), "rt_acr_sys_epoll_create1", 524288}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("<"), alSym("epfd"), 0},
							[]any{
								alSym("progn"),
								[]any{alSym("call-void"), "rt_spin_unlock", alSym("lk")},
								[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "acr_d_msg_reactor_init_err"}},
								[]any{alSym("ret")},
							},
						},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 8, alSym("epfd")},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 16, -1},
					},
				},
				[]any{
					alSym("portable"),
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("sb"),
								alSym("i64"),
								[]any{alSym("+"), alSym("shards"), []any{alSym("shl"), alSym("si"), 7}},
							},
							[]any{alSym("epfd"), alSym("i64"), []any{alSym("call"), "rt_acr_sys_epoll_create1", 524288}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("<"), alSym("epfd"), 0},
							[]any{
								alSym("progn"),
								[]any{alSym("call-void"), "rt_spin_unlock", alSym("lk")},
								[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "acr_d_msg_reactor_init_err"}},
								[]any{alSym("ret")},
							},
						},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("evfd"), alSym("i64"), []any{alSym("call"), "rt_acr_sys_eventfd2", 0, 526336}}},
							[]any{
								alSym("if"),
								[]any{alSym("<"), alSym("evfd"), 0},
								[]any{
									alSym("progn"),
									[]any{alSym("sys-void"), alSym("close"), alSym("epfd")},
									[]any{alSym("call-void"), "rt_spin_unlock", alSym("lk")},
									[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "acr_d_msg_reactor_init_err"}},
									[]any{alSym("ret")},
								},
							},
							[]any{alSym("call-void"), "rt_acr_reactor_pack_ev", alSym("ev_i"), 1, 0},
							[]any{
								alSym("if"),
								[]any{
									alSym("<"),
									[]any{alSym("call"), "rt_acr_sys_epoll_ctl", alSym("epfd"), 1, alSym("evfd"), alSym("ev_i")},
									0,
								},
								[]any{
									alSym("progn"),
									[]any{alSym("sys-void"), alSym("close"), alSym("evfd")},
									[]any{alSym("sys-void"), alSym("close"), alSym("epfd")},
									[]any{alSym("call-void"), "rt_spin_unlock", alSym("lk")},
									[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "acr_d_msg_reactor_init_err"}},
									[]any{alSym("ret")},
								},
							},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 8, alSym("epfd")},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 16, alSym("evfd")},
						},
					},
				},
			},
			[]any{alSym("set!"), alSym("si"), []any{alSym("+"), alSym("si"), 1}},
		},
		[]any{
			alSym("impl"),
			[]any{alSym("apple"), []any{alSym("progn")}},
			[]any{alSym("android"), []any{alSym("progn")}},
			[]any{
				alSym("portable"),
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("!="), alSym("uring_req"), 0},
						[]any{alSym("=="), alSym("inline_ring"), 0},
					},
					[]any{alSym("call-void"), "rt_acr_uring_init_shards", alSym("shards"), alSym("nshards")},
				},
			},
		},
		[]any{alSym("set!"), alSym("si"), 0},
		[]any{
			alSym("while"),
			[]any{alSym("<"), alSym("si"), alSym("nshards")},
			[]any{
				alSym("impl"),
				[]any{
					alSym("apple"),
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("sb"),
								alSym("i64"),
								[]any{alSym("+"), alSym("shards"), []any{alSym("shl"), alSym("si"), 7}},
							},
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
								[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "acr_d_msg_reactor_init_err"}},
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
									[]any{alSym("sym-addr"), "rt_acr_reactor_entry"},
									alSym("sb"),
									alSym("tc"),
									alSym("tid_out"),
								},
								0,
							},
							[]any{
								alSym("progn"),
								[]any{alSym("sys-void"), alSym("munmap"), alSym("tc"), 131072},
								[]any{alSym("call-void"), "rt_spin_unlock", alSym("lk")},
								[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "acr_d_msg_reactor_init_err"}},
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
								alSym("sb"),
								alSym("i64"),
								[]any{alSym("+"), alSym("shards"), []any{alSym("shl"), alSym("si"), 7}},
							},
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
								[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "acr_d_msg_reactor_init_err"}},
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
									[]any{alSym("sym-addr"), "rt_acr_reactor_entry"},
									alSym("sb"),
									alSym("tc"),
									alSym("tid_out"),
								},
								0,
							},
							[]any{
								alSym("progn"),
								[]any{alSym("sys-void"), alSym("munmap"), alSym("tc"), 131072},
								[]any{alSym("call-void"), "rt_spin_unlock", alSym("lk")},
								[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "acr_d_msg_reactor_init_err"}},
								[]any{alSym("ret")},
							},
						},
					},
				},
				[]any{
					alSym("portable"),
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("sb"),
								alSym("i64"),
								[]any{alSym("+"), alSym("shards"), []any{alSym("shl"), alSym("si"), 7}},
							},
							[]any{alSym("stk"), alSym("i64"), []any{alSym("sys"), alSym("mmap"), 0, 524288, 3, 34, -1, 0}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("or"), []any{alSym("<="), alSym("stk"), 0}, []any{alSym("u>"), alSym("stk"), -4096}},
							[]any{
								alSym("progn"),
								[]any{alSym("call-void"), "rt_spin_unlock", alSym("lk")},
								[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "acr_d_msg_reactor_init_err"}},
								[]any{alSym("ret")},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("<"), []any{alSym("sys"), alSym("mprotect"), alSym("stk"), 4096, 0}, 0},
							[]any{
								alSym("progn"),
								[]any{alSym("sys-void"), alSym("munmap"), alSym("stk"), 524288},
								[]any{alSym("call-void"), "rt_spin_unlock", alSym("lk")},
								[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "acr_d_msg_reactor_init_err"}},
								[]any{alSym("ret")},
							},
						},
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
									[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "acr_d_msg_reactor_init_err"}},
									[]any{alSym("ret")},
								},
							},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("ring"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 40},
									},
									[]any{
										alSym("entry"),
										alSym("i64"),
										[]any{
											alSym("if"),
											[]any{alSym("=="), alSym("ring"), 0},
											[]any{alSym("sym-addr"), "rt_acr_reactor_entry"},
											[]any{alSym("sym-addr"), "rt_acr_uring_entry"},
										},
									},
									[]any{
										alSym("tid"),
										alSym("i64"),
										[]any{
											alSym("call"),
											"rt_clone_thread",
											alSym("entry"),
											alSym("sb"),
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
										[]any{
											alSym("if"),
											[]any{alSym("!="), alSym("ring"), 0},
											[]any{alSym("call-void"), "rt_acr_uring_dispose", alSym("ring")},
										},
										[]any{alSym("sys-void"), alSym("munmap"), alSym("tc"), 131072},
										[]any{alSym("sys-void"), alSym("munmap"), alSym("stk"), 524288},
										[]any{alSym("call-void"), "rt_spin_unlock", alSym("lk")},
										[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "acr_d_msg_reactor_init_err"}},
										[]any{alSym("ret")},
									},
								},
							},
						},
					},
				},
			},
			[]any{alSym("set!"), alSym("si"), []any{alSym("+"), alSym("si"), 1}},
		},
	}
}

// Emit the dedicated reactor thread loop and lazy reactor initialization.
// local
func xaAcrReactorCoreEnsureRoutines() any {
	return alQuasiquote(alList(alList(alSym("routine"), "rt_acr_reactor_entry", alList(alList(alSym("sb"), alSym("i64"))), alSym("->"), nil, alList(alSym("attrs"), alSym("noguard")), alList(alSym("let"), alList(alList(alSym("epfd"), alSym("i64"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("sb")), 8)), alList(alSym("ev_buf"), alSym("i64"), alList(alSym("ptr->i64"), alList(alSym("alloca"), 1024))), alList(alSym("ts"), alSym("i64"), alList(alSym("ptr->i64"), alList(alSym("alloca"), 16))), alList(alSym("need_drain"), alSym("i64"), 0), alList(alSym("spin"), alSym("i64"), 0), alList(alSym("rspin"), alSym("i64"), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("sym-addr"), "acr_reactor_rspin")), 0))), alList(alSym("while"), alList(alSym("=="), 1, 1), alList(alSym("impl"), alList(alSym("acr-lib"), alList(alSym("if"), alList(alSym("!="), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("sym-addr"), "acr_lib_stopping")), 0), 0), alList(alSym("break"))))), alList(alSym("if"), alList(alSym("!="), alSym("need_drain"), 0), alList(alSym("progn"), alList(alSym("call-void"), "rt_acr_reactor_evfd_drain", alSym("sb")), alList(alSym("set!"), alSym("need_drain"), 0))), alList(alSym("let*"), alList(alList(alSym("next"), alSym("i64"), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alSym("sb")), 32)), alList(alSym("now"), alSym("i64"), alList(alSym("if"), alList(alSym("=="), alSym("next"), 0), 0, alList(alSym("call"), "rt_acr_now_ns")))), alList(alSym("if"), alList(alSym("and"), alList(alSym("!="), alSym("next"), 0), alList(alSym("or"), alList(alSym("<"), alSym("now"), 0), alList(alSym("<="), alSym("next"), alSym("now")))), alList(alSym("set!"), alSym("next"), alList(alSym("call"), "rt_acr_reactor_expire", alSym("sb"), alList(alSym("if"), alList(alSym("<"), alSym("now"), 0), 9223372036854775807, alSym("now"))))), alList(alSym("let*"), alList(alList(alSym("ns"), alSym("i64"), alList(alSym("if"), alList(alSym(">"), alSym("spin"), 0), 0, alList(alSym("call"), "rt_acr_reactor_timeout_ns", alSym("next"), alSym("now")))), alList(alSym("n"), alSym("i64"), alList(alSym("call"), "rt_acr_reactor_epoll_wait", alSym("epfd"), alSym("ev_buf"), alSym("ns"), alSym("ts")))), alList(alSym("if"), alList(alSym("and"), alList(alSym("<"), alSym("n"), 0), alList(alSym("!="), alSym("n"), -4)), alList(alSym("progn"), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("ts")), 0, 0), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("ts")), 8, 1000000), alList(alSym("sys-void"), alSym("nanosleep"), alSym("ts"), 0))), alList(alSym("if"), alList(alSym(">"), alSym("n"), 0), alList(alSym("progn"), alList(alSym("set!"), alSym("need_drain"), alList(alSym("and"), alList(alSym("call"), "rt_acr_reactor_dispatch", alSym("sb"), alSym("ev_buf"), alSym("n")), 1)), alList(alSym("set!"), alSym("spin"), alSym("rspin"))), alList(alSym("if"), alList(alSym(">"), alSym("spin"), 0), alList(alSym("set!"), alSym("spin"), alList(alSym("-"), alSym("spin"), 1))))))))), alList(alSym("routine"), "rt_acr_reactor_ensure", nil, alSym("->"), nil, alList(alSym("attrs"), alSym("noguard")), alList(alSym("if"), alList(alSym("!="), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("sym-addr"), "acr_reactor_inited")), 0), 0), alList(alSym("ret"))), alList(alSym("call-void"), "rt_w2p_enter_multicore"), alList(alSym("let"), alList(alList(alSym("lk"), alSym("i64"), alList(alSym("sym-addr"), "acr_reactor_init_lock"))), alList(alSym("call-void"), "rt_spin_lock", alSym("lk")), alList(alSym("if"), alList(alSym("!="), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("sym-addr"), "acr_reactor_inited")), 0), 0), alList(alSym("progn"), alList(alSym("call-void"), "rt_spin_unlock", alSym("lk")), alList(alSym("ret")))), alList(alSym("let*"), alList(alList(alSym("uring_req"), alSym("i64"), alList(alSym("call"), "rt_acr_parse_env_u64", alList(alSym("val->i64"), alList(alSym("data"), "acr_d_env_uring")), 19, 0, 0, 1)), alList(alSym("explicit_n"), alSym("i64"), alList(alSym("call"), "rt_acr_parse_env_u64", alList(alSym("val->i64"), alList(alSym("data"), "acr_d_env_reactors")), 19, 0, 1, 16)), alList(alSym("sim_on"), alSym("i64"), alList(alSym("if"), alList(alSym("or"), alList(alSym("!="), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("sym-addr"), "acr_sim_seed")), 0), 0), alList(alSym("!="), alList(alSym("call"), "rt_acr_parse_sim_seed"), 0)), 1, 0)), alList(alSym("inline_ring"), alSym("i64"), alList(alSym("if"), alList(alSym("and"), alList(alSym("!="), alSym("uring_req"), 0), alList(alSym("=="), alSym("explicit_n"), 0), alList(alSym("=="), alSym("sim_on"), 0)), alList(alSym("call"), "rt_acr_uring_choose_mode"), 0)), alList(alSym("nshards"), alSym("i64"), alList(alSym("if"), alList(alSym("!="), alSym("explicit_n"), 0), alSym("explicit_n"), alList(alSym("if"), alList(alSym("and"), alList(alSym("!="), alSym("uring_req"), 0), alList(alSym("=="), alSym("inline_ring"), 0)), 4, 1)))), alList(alSym("if"), alList(alSym("=="), alSym("inline_ring"), 12801), alList(alSym("call"), "rt_acr_upb_choose")), alList(alSym("let"), alList(alList(alSym("shards"), alSym("i64"), alList(alSym("sys"), alSym("mmap"), 0, 4096, 3, 34, -1, 0))), alList(alSym("if"), alList(alSym("or"), alList(alSym("<="), alSym("shards"), 0), alList(alSym("u>"), alSym("shards"), -4096)), alList(alSym("progn"), alList(alSym("call-void"), "rt_spin_unlock", alSym("lk")), alList(alSym("call-void"), "rt_fatal_str", alList(alSym("data"), "acr_d_msg_reactor_init_err")), alList(alSym("ret")))), alList(alSym("let"), alList(alList(alSym("fst"), alSym("i64"), alList(alSym("sys"), alSym("mmap"), 0, 67108864, 3, 16418, -1, 0))), alList(alSym("if"), alList(alSym("or"), alList(alSym("<="), alSym("fst"), 0), alList(alSym("u>"), alSym("fst"), -4096)), alList(alSym("progn"), alList(alSym("sys-void"), alSym("munmap"), alSym("shards"), 4096), alList(alSym("call-void"), "rt_spin_unlock", alSym("lk")), alList(alSym("call-void"), "rt_fatal_str", alList(alSym("data"), "acr_d_msg_reactor_init_err")), alList(alSym("ret")))), alList(alSym("impl"), alList(alSym("linux-kernel"), alList(alSym("call"), "rt_acr_madvise", alSym("fst"), 67108864, 15)), alList(alSym("portable"), alList(alSym("progn")))), alList(alSym("store-rel"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("sym-addr"), "acr_reactor_fdst")), 0, alSym("fst")), alList(alSym("let"), alList(alList(alSym("rspin_n"), alSym("i64"), alList(alSym("call"), "rt_acr_parse_env_u64", alList(alSym("val->i64"), alList(alSym("data"), "acr_d_env_rspin")), 23, 0, 0, 4096))), alList(alSym("store-rel"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("sym-addr"), "acr_reactor_rspin")), 0, alSym("rspin_n"))), alList(alSym("let"), alList(alList(alSym("si"), alSym("i64"), 0), alList(alSym("ev_i"), alSym("i64"), alList(alSym("ptr->i64"), alList(alSym("alloca"), 16)))), alUnquoteSplice(xaAcrReactorEnsureThreadForms()), alUnquoteSplice(xaAcrReactorEnsureWorkerForms()), alList(alSym("store-rel"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("sym-addr"), "acr_reactor_nshards")), 0, alSym("nshards")), alList(alSym("store-rel"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("sym-addr"), "acr_reactor_shard_base")), 0, alSym("shards")), alList(alSym("store-rel"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("sym-addr"), "acr_reactor_inited")), 0, 1), alList(alSym("call-void"), "rt_spin_unlock", alSym("lk"))))))))))
}

// Emit ring test counters, shard selection and the wait-fd entry points.
// local
func xaAcrReactorCoreWaitFdRoutines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_uring_test_stat",
			[]any{[]any{alSym("which"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), alSym("which"), 5},
				[]any{alSym("tailcall"), "rt_acr_uring_probe_multi"},
			},
			[]any{
				alSym("if"),
				[]any{alSym("=="), alSym("which"), 8},
				[]any{
					alSym("ret"),
					[]any{
						alSym("load-acq"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_uring_eexist"}},
						0,
					},
				},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("u>"), alSym("which"), 13},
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
				},
				[]any{alSym("ret"), 0},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("ws"),
						alSym("i64"),
						[]any{
							alSym("load-acq"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_reactor_wshards"}},
							0,
						},
					},
					[]any{
						alSym("nw"),
						alSym("i64"),
						[]any{
							alSym("load-acq"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_reactor_nwshards"}},
							0,
						},
					},
					[]any{alSym("i"), alSym("i64"), 0},
					[]any{alSym("n"), alSym("i64"), 0},
				},
				[]any{
					alSym("while"),
					[]any{
						alSym("and"),
						[]any{alSym("!="), alSym("ws"), 0},
						[]any{alSym("<"), alSym("i"), alSym("nw")},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("sb"),
								alSym("i64"),
								[]any{alSym("+"), alSym("ws"), []any{alSym("shl"), alSym("i"), 7}},
							},
						},
						[]any{alSym("call-void"), "rt_spin_lock", alSym("sb")},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("r"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 48},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("r"), 0},
								[]any{
									alSym("if"),
									[]any{
										alSym("or"),
										[]any{alSym("=="), alSym("which"), 7},
										[]any{alSym("=="), alSym("which"), 11},
									},
									[]any{
										alSym("if"),
										[]any{
											alSym("and"),
											[]any{
												alSym("!="),
												[]any{
													alSym("and"),
													[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 240},
													8192,
												},
												0,
											},
											[]any{
												alSym("or"),
												[]any{alSym("=="), alSym("which"), 7},
												[]any{
													alSym("!="),
													[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 232},
													0,
												},
											},
										},
										[]any{alSym("set!"), alSym("n"), []any{alSym("+"), alSym("n"), 1}},
									},
									[]any{
										alSym("if"),
										[]any{alSym(">="), alSym("which"), 9},
										[]any{
											alSym("set!"),
											alSym("n"),
											[]any{
												alSym("+"),
												alSym("n"),
												[]any{
													alSym("load"),
													alSym("i64"),
													[]any{alSym("i64->ptr"), alSym("r")},
													[]any{
														alSym("if"),
														[]any{alSym("=="), alSym("which"), 12},
														264,
														[]any{
															alSym("if"),
															[]any{alSym("=="), alSym("which"), 13},
															312,
															[]any{alSym("+"), 248, []any{alSym("shl"), []any{alSym("-"), alSym("which"), 9}, 3}},
														},
													},
												},
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym(">="), alSym("which"), 4},
											[]any{
												alSym("let"),
												[]any{
													[]any{
														alSym("sp"),
														alSym("i64"),
														[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 184},
													},
												},
												[]any{
													alSym("while"),
													[]any{alSym("!="), alSym("sp"), 0},
													[]any{
														alSym("if"),
														[]any{
															alSym("or"),
															[]any{alSym("=="), alSym("which"), 4},
															[]any{
																alSym("!="),
																[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sp")}, 56},
																0,
															},
														},
														[]any{alSym("set!"), alSym("n"), []any{alSym("+"), alSym("n"), 1}},
													},
													[]any{
														alSym("set!"),
														alSym("sp"),
														[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sp")}, 40},
													},
												},
											},
											[]any{
												alSym("set!"),
												alSym("n"),
												[]any{
													alSym("+"),
													alSym("n"),
													[]any{
														alSym("if"),
														[]any{alSym("=="), alSym("which"), 0},
														1,
														[]any{
															alSym("load"),
															alSym("i64"),
															[]any{alSym("i64->ptr"), alSym("r")},
															[]any{alSym("+"), 184, []any{alSym("shl"), alSym("which"), 3}},
														},
													},
												},
											},
										},
									},
								},
							},
						},
						[]any{alSym("call-void"), "rt_spin_unlock", alSym("sb")},
					},
					[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
				},
				[]any{alSym("ret"), alSym("n")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_uring_shards",
			nil,
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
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
				[]any{alSym("ret"), 0},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("base"),
						alSym("i64"),
						[]any{
							alSym("load-acq"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_reactor_shard_base"}},
							0,
						},
					},
					[]any{
						alSym("ns"),
						alSym("i64"),
						[]any{
							alSym("load-acq"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_reactor_nshards"}},
							0,
						},
					},
					[]any{alSym("i"), alSym("i64"), 0},
					[]any{alSym("n"), alSym("i64"), 0},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("i"), alSym("ns")},
					[]any{
						alSym("if"),
						[]any{
							alSym("!="),
							[]any{
								alSym("load-acq"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("base"), []any{alSym("shl"), alSym("i"), 7}}},
								40,
							},
							0,
						},
						[]any{alSym("set!"), alSym("n"), []any{alSym("+"), alSym("n"), 1}},
					},
					[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("ws"),
							alSym("i64"),
							[]any{
								alSym("load-acq"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_reactor_wshards"}},
								0,
							},
						},
						[]any{
							alSym("nw"),
							alSym("i64"),
							[]any{
								alSym("load-acq"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_reactor_nwshards"}},
								0,
							},
						},
					},
					[]any{alSym("set!"), alSym("i"), 0},
					[]any{
						alSym("while"),
						[]any{
							alSym("and"),
							[]any{alSym("!="), alSym("ws"), 0},
							[]any{alSym("<"), alSym("i"), alSym("nw")},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("!="),
								[]any{
									alSym("load-acq"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("ws"), []any{alSym("shl"), alSym("i"), 7}}},
									48,
								},
								0,
							},
							[]any{alSym("set!"), alSym("n"), []any{alSym("+"), alSym("n"), 1}},
						},
						[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
					},
				},
				[]any{alSym("ret"), alSym("n")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_reactor_wait_fd_key",
			[]any{
				[]any{alSym("fd"), alSym("i64")},
				[]any{alSym("events_mask"), alSym("i64")},
				[]any{alSym("timeout_ms"), alSym("i64")},
				[]any{alSym("close_key"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("if"), []any{alSym("<"), alSym("fd"), 0}, []any{alSym("ret"), -9}},
			[]any{
				alSym("if"),
				[]any{alSym("=="), alSym("timeout_ms"), 0},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("pfd"), alSym("ptr"), []any{alSym("alloca"), 8}},
						[]any{alSym("ts"), alSym("ptr"), []any{alSym("alloca"), 16}},
					},
					[]any{
						alSym("store"),
						alSym("i32"),
						alSym("pfd"),
						0,
						[]any{alSym("trunc"), alSym("i32"), alSym("fd")},
					},
					[]any{
						alSym("store"),
						alSym("i16"),
						alSym("pfd"),
						4,
						[]any{alSym("trunc"), alSym("i16"), alSym("events_mask")},
					},
					[]any{alSym("store"), alSym("i16"), alSym("pfd"), 6, []any{alSym("trunc"), alSym("i16"), 0}},
					[]any{alSym("store"), alSym("i64"), alSym("ts"), 0, 0},
					[]any{alSym("store"), alSym("i64"), alSym("ts"), 8, 0},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("prc"),
								alSym("i64"),
								[]any{
									alSym("sys"),
									alSym("ppoll"),
									[]any{alSym("ptr->i64"), alSym("pfd")},
									1,
									[]any{alSym("ptr->i64"), alSym("ts")},
									0,
									8,
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym(">"), alSym("prc"), 0},
							[]any{
								alSym("ret"),
								[]any{
									alSym("and"),
									[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i16"), alSym("pfd"), 6}},
									65535,
								},
							},
							[]any{alSym("ret"), alSym("prc")},
						},
					},
				},
			},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("dl"), alSym("i64"), 0}},
				[]any{
					alSym("if"),
					[]any{alSym(">"), alSym("timeout_ms"), 0},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("now"), alSym("i64"), []any{alSym("call"), "rt_acr_now_ns"}}},
						[]any{alSym("if"), []any{alSym("<"), alSym("now"), 0}, []any{alSym("ret"), alSym("now")}},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("tc"),
									alSym("i64"),
									[]any{
										alSym("if"),
										[]any{alSym(">"), alSym("timeout_ms"), 86400000},
										86400000,
										alSym("timeout_ms"),
									},
								},
							},
							[]any{
								alSym("set!"),
								alSym("dl"),
								[]any{alSym("+"), alSym("now"), []any{alSym("*"), alSym("tc"), 1000000}},
							},
						},
					},
				},
				[]any{
					alSym("tailcall"),
					"rt_acr_reactor_wait_impl",
					alSym("fd"),
					alSym("events_mask"),
					alSym("dl"),
					alSym("close_key"),
					0,
					0,
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_reactor_wait_fd_dl",
			[]any{
				[]any{alSym("fd"), alSym("i64")},
				[]any{alSym("events_mask"), alSym("i64")},
				[]any{alSym("dl_ns"), alSym("i64")},
				[]any{alSym("close_key"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("if"), []any{alSym("<"), alSym("fd"), 0}, []any{alSym("ret"), -9}},
			[]any{
				alSym("tailcall"),
				"rt_acr_reactor_wait_impl",
				alSym("fd"),
				alSym("events_mask"),
				[]any{alSym("if"), []any{alSym("<"), alSym("dl_ns"), 0}, 0, alSym("dl_ns")},
				alSym("close_key"),
				0,
				1,
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_reactor_wait_fd_tok",
			[]any{
				[]any{alSym("fd"), alSym("i64")},
				[]any{alSym("events_mask"), alSym("i64")},
				[]any{alSym("dl_ns"), alSym("i64")},
				[]any{alSym("close_key"), alSym("i64")},
				[]any{alSym("dtok"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("if"), []any{alSym("<"), alSym("fd"), 0}, []any{alSym("ret"), -9}},
			[]any{
				alSym("tailcall"),
				"rt_acr_reactor_wait_impl",
				alSym("fd"),
				alSym("events_mask"),
				[]any{alSym("if"), []any{alSym("<"), alSym("dl_ns"), 0}, 0, alSym("dl_ns")},
				alSym("close_key"),
				0,
				[]any{alSym("or"), 1, []any{alSym("shl"), alSym("dtok"), 1}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_reactor_wait_fd_rel",
			[]any{
				[]any{alSym("fd"), alSym("i64")},
				[]any{alSym("events_mask"), alSym("i64")},
				[]any{alSym("rel_p"), alSym("i64")},
				[]any{alSym("close_key"), alSym("i64")},
				[]any{alSym("dtok"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("if"), []any{alSym("<"), alSym("fd"), 0}, []any{alSym("ret"), -9}},
			[]any{
				alSym("tailcall"),
				"rt_acr_reactor_wait_impl",
				alSym("fd"),
				alSym("events_mask"),
				[]any{alSym("-"), 0, alSym("rel_p")},
				alSym("close_key"),
				0,
				[]any{alSym("or"), 1, []any{alSym("shl"), alSym("dtok"), 1}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_reactor_wait_op",
			[]any{
				[]any{alSym("fd"), alSym("i64")},
				[]any{alSym("events_mask"), alSym("i64")},
				[]any{alSym("deadline"), alSym("i64")},
				[]any{alSym("tmo_ms"), alSym("i64")},
				[]any{alSym("close_key"), alSym("i64")},
				[]any{alSym("key2"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64"), alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("<"), alSym("fd"), 0},
				[]any{alSym("ret"), -9, alSym("deadline")},
			},
			[]any{
				alSym("if"),
				[]any{alSym("<"), alSym("tmo_ms"), 0},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("r0"),
							alSym("i64"),
							[]any{
								alSym("call"),
								"rt_acr_reactor_wait_impl",
								alSym("fd"),
								alSym("events_mask"),
								0,
								alSym("close_key"),
								alSym("key2"),
								1,
							},
						},
					},
					[]any{alSym("ret"), alSym("r0"), alSym("deadline")},
				},
			},
			[]any{
				alSym("let-mv"),
				[]any{[]any{alSym("d2"), alSym("i64")}, []any{alSym("w2"), alSym("i64")}},
				[]any{alSym("call"), "rt_acr_net_wait_dl", alSym("deadline"), alSym("tmo_ms")},
				[]any{alSym("if"), []any{alSym("<"), alSym("w2"), 0}, []any{alSym("ret"), 0, alSym("deadline")}},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("r2"),
							alSym("i64"),
							[]any{
								alSym("call"),
								"rt_acr_reactor_wait_impl",
								alSym("fd"),
								alSym("events_mask"),
								alSym("w2"),
								alSym("close_key"),
								alSym("key2"),
								1,
							},
						},
					},
					[]any{alSym("ret"), alSym("r2"), alSym("d2")},
				},
			},
		},
	}
}

// Emit epoll waiter linking, the wait core and waiter publication.
// local
func xaAcrReactorCorePublishRoutines() any {
	return []any{[]any{alSym("routine"), "rt_acr_reactor_epoll_link_locked", []any{
		[]any{alSym("sb"), alSym("i64")},
		[]any{alSym("w"), alSym("i64")},
		[]any{alSym("persist"), alSym("i64")},
	}, alSym("->"), []any{alSym("i64")}, []any{alSym("attrs"), alSym("noguard")}, []any{
		alSym("if"),
		[]any{
			alSym("<"),
			[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 16},
			0,
		},
		[]any{
			alSym("progn"),
			[]any{
				alSym("call-void"),
				"rt_acr_reactor_link_locked",
				[]any{alSym("+"), alSym("sb"), 24},
				alSym("w"),
			},
			[]any{alSym("ret"), 0},
		},
	}, []any{alSym("let*"), []any{
		[]any{
			alSym("epfd"),
			alSym("i64"),
			[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 8},
		},
		[]any{alSym("whd"), alSym("i64"), []any{alSym("+"), alSym("sb"), 24}},
		[]any{
			alSym("fd"),
			alSym("i64"),
			[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 16},
		},
		[]any{
			alSym("events"),
			alSym("i64"),
			[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 24},
		},
		[]any{alSym("ev"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 16}}},
	}, []any{
		alSym("if"),
		[]any{
			alSym("or"),
			[]any{alSym("!="), alSym("persist"), 0},
			[]any{alSym("!="), []any{alSym("call"), "rt_acr_reactor_fd_et_locked", alSym("fd")}, 0},
		},
		[]any{
			alSym("let*"),
			[]any{
				[]any{
					alSym("fdst"),
					alSym("i64"),
					[]any{
						alSym("if"),
						[]any{alSym("u<"), alSym("fd"), 1048576},
						[]any{
							alSym("load-acq"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_reactor_fdst"}},
							0,
						},
						0,
					},
				},
				[]any{
					alSym("sp"),
					alSym("i64"),
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("fdst"), 0},
						[]any{alSym("+"), alSym("fdst"), []any{alSym("shl"), alSym("fd"), 6}},
						0,
					},
				},
				[]any{
					alSym("st"),
					alSym("i64"),
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("sp"), 0},
						0,
						[]any{
							alSym("zext"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("sp")}, 0},
						},
					},
				},
			},
			[]any{alSym("if"), []any{alSym("=="), alSym("sp"), 0}, []any{alSym("ret"), -9}},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("and"), alSym("st"), 128}, 0},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("g1"),
							alSym("i64"),
							[]any{alSym("and"), []any{alSym("+"), []any{alSym("shr"), alSym("st"), 8}, 1}, 16777215},
						},
						[]any{
							alSym("gen"),
							alSym("i64"),
							[]any{alSym("if"), []any{alSym("=="), alSym("g1"), 0}, 1, alSym("g1")},
						},
					},
					[]any{
						alSym("call-void"),
						"rt_acr_reactor_pack_ev",
						alSym("ev"),
						2147491847,
						[]any{alSym("or"), []any{alSym("shl"), alSym("gen"), 32}, []any{alSym("+"), alSym("fd"), 1}},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("rc"),
								alSym("i64"),
								[]any{alSym("call"), "rt_acr_sys_epoll_ctl", alSym("epfd"), 1, alSym("fd"), alSym("ev")},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("rc"), -17},
							[]any{
								alSym("set!"),
								alSym("rc"),
								[]any{alSym("call"), "rt_acr_sys_epoll_ctl", alSym("epfd"), 3, alSym("fd"), alSym("ev")},
							},
						},
						[]any{alSym("if"), []any{alSym("<"), alSym("rc"), 0}, []any{alSym("ret"), alSym("rc")}},
					},
					[]any{
						alSym("store-rel"),
						alSym("i32"),
						[]any{alSym("i64->ptr"), alSym("sp")},
						4,
						[]any{
							alSym("trunc"),
							alSym("i32"),
							[]any{
								alSym("and"),
								[]any{
									alSym("+"),
									[]any{
										alSym("zext"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("sp")}, 4},
									},
									1,
								},
								2147483647,
							},
						},
					},
					[]any{
						alSym("set!"),
						alSym("st"),
						[]any{
							alSym("or"),
							[]any{alSym("shl"), alSym("gen"), 8},
							[]any{alSym("or"), 128, []any{alSym("and"), alSym("st"), 32}},
						},
					},
					[]any{
						alSym("store"),
						alSym("i32"),
						[]any{alSym("i64->ptr"), alSym("sp")},
						0,
						[]any{alSym("trunc"), alSym("i32"), alSym("st")},
					},
				},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("mask"),
						alSym("i64"),
						[]any{alSym("or"), []any{alSym("and"), alSym("events"), 5}, 24},
					},
					[]any{alSym("ready"), alSym("i64"), []any{alSym("and"), alSym("st"), alSym("mask")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("ready"), 0},
					[]any{
						alSym("progn"),
						[]any{
							alSym("store"),
							alSym("i32"),
							[]any{alSym("i64->ptr"), alSym("sp")},
							0,
							[]any{
								alSym("trunc"),
								alSym("i32"),
								[]any{alSym("and"), alSym("st"), []any{alSym("xor"), alSym("mask"), -1}},
							},
						},
						[]any{alSym("ret"), alSym("ready")},
					},
				},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("old_hd"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("whd")}, 0},
					},
					[]any{
						alSym("fh"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sp")}, 8},
					},
					[]any{
						alSym("owner"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 64},
					},
				},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 0, alSym("old_hd")},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 8, 0},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("old_hd"), 0},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("old_hd")}, 8, alSym("w")},
				},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("whd")}, 0, alSym("w")},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 120, alSym("fh")},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 128, 0},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("fh"), 0},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("fh")}, 128, alSym("w")},
				},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sp")}, 8, alSym("w")},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("owner"), 0},
					[]any{
						alSym("let"),
						[]any{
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
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("!="), alSym("cw"), 0},
								[]any{
									alSym("=="),
									[]any{
										alSym("+"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cw")}, 72},
										1,
									},
									alSym("owner"),
								},
							},
							[]any{
								alSym("store-rel"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), alSym("sb")},
								32,
								[]any{
									alSym("+"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 32},
									1,
								},
							},
							[]any{alSym("xadd"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 32, 1},
						},
					},
				},
			},
		},
		[]any{
			alSym("let"),
			[]any{[]any{alSym("comb"), alSym("i64"), alSym("events")}, []any{alSym("gen"), alSym("i64"), 0}},
			[]any{
				alSym("let-mv"),
				[]any{[]any{alSym("s0"), alSym("i64")}, []any{alSym("noff"), alSym("i64")}},
				[]any{alSym("call"), "rt_acr_reactor_fd_iter", alSym("whd"), alSym("fd")},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("scan"), alSym("i64"), alSym("s0")}},
					[]any{
						alSym("while"),
						[]any{alSym("!="), alSym("scan"), 0},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{
									alSym("=="),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("scan")}, 16},
									alSym("fd"),
								},
								[]any{
									alSym("=="),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("scan")}, 112},
									0,
								},
							},
							[]any{
								alSym("progn"),
								[]any{
									alSym("set!"),
									alSym("comb"),
									[]any{
										alSym("or"),
										alSym("comb"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("scan")}, 24},
									},
								},
								[]any{
									alSym("set!"),
									alSym("gen"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("scan")}, 136},
								},
							},
						},
						[]any{
							alSym("set!"),
							alSym("scan"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("scan"), alSym("noff")}},
								0,
							},
						},
					},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym("=="), alSym("gen"), 0},
				[]any{
					alSym("progn"),
					[]any{
						alSym("set!"),
						alSym("gen"),
						[]any{
							alSym("or"),
							[]any{
								alSym("and"),
								[]any{
									alSym("+"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 120},
									1,
								},
								1073741823,
							},
							1073741824,
						},
					},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 120, alSym("gen")},
				},
			},
			[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 136, alSym("gen")},
			[]any{
				alSym("call-void"),
				"rt_acr_reactor_pack_ev",
				alSym("ev"),
				[]any{alSym("or"), alSym("comb"), 1073741824},
				[]any{alSym("or"), []any{alSym("shl"), alSym("gen"), 32}, []any{alSym("+"), alSym("fd"), 1}},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("rc"),
						alSym("i64"),
						[]any{alSym("call"), "rt_acr_sys_epoll_ctl", alSym("epfd"), 1, alSym("fd"), alSym("ev")},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("rc"), -17},
					[]any{
						alSym("set!"),
						alSym("rc"),
						[]any{alSym("call"), "rt_acr_sys_epoll_ctl", alSym("epfd"), 3, alSym("fd"), alSym("ev")},
					},
				},
				[]any{alSym("if"), []any{alSym("<"), alSym("rc"), 0}, []any{alSym("ret"), alSym("rc")}},
			},
			[]any{alSym("call-void"), "rt_acr_reactor_link_locked", alSym("whd"), alSym("w")},
		},
	}, []any{alSym("ret"), 0}}}, []any{
		alSym("routine"),
		"rt_acr_reactor_wait_impl",
		[]any{
			[]any{alSym("fd"), alSym("i64")},
			[]any{alSym("events_mask"), alSym("i64")},
			[]any{alSym("dl0"), alSym("i64")},
			[]any{alSym("close_key"), alSym("i64")},
			[]any{alSym("key2"), alSym("i64")},
			[]any{alSym("persist"), alSym("i64")},
		},
		alSym("->"),
		[]any{alSym("i64")},
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("key2"), 0},
			[]any{
				alSym("tailcall"),
				"rt_acr_reactor_wait_park",
				alSym("fd"),
				alSym("events_mask"),
				alSym("dl0"),
				alSym("close_key"),
				0,
				alSym("persist"),
			},
		},
		[]any{
			alSym("xadd"),
			alSym("i64"),
			[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_reactor_k2n"}},
			0,
			1,
		},
		[]any{alSym("fence")},
		[]any{
			alSym("let"),
			[]any{
				[]any{
					alSym("r"),
					alSym("i64"),
					[]any{
						alSym("call"),
						"rt_acr_reactor_wait_park",
						alSym("fd"),
						alSym("events_mask"),
						alSym("dl0"),
						alSym("close_key"),
						alSym("key2"),
						alSym("persist"),
					},
				},
			},
			[]any{
				alSym("xadd"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_reactor_k2n"}},
				0,
				-1,
			},
			[]any{alSym("ret"), alSym("r")},
		},
	}, []any{
		alSym("routine"),
		"rt_acr_reactor_publish_wait",
		[]any{
			[]any{alSym("sb"), alSym("i64")},
			[]any{alSym("owner"), alSym("i64")},
			[]any{alSym("dl"), alSym("i64")},
			[]any{alSym("on_ring"), alSym("i64")},
		},
		alSym("->"),
		nil,
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("let"),
			[]any{
				[]any{alSym("earlier"), alSym("i64"), 0},
				[]any{alSym("kick"), alSym("i64"), 0},
				[]any{alSym("target"), alSym("i64"), 0},
				[]any{alSym("mode"), alSym("i64"), 0},
				[]any{alSym("wake_peer"), alSym("i64"), 0},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("cw"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("owner"), 0},
							0,
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("tc-load"), alSym("base")}, 122896}},
								0,
							},
						},
					},
					[]any{
						alSym("local"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("!="), alSym("cw"), 0},
								[]any{
									alSym("=="),
									[]any{
										alSym("+"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cw")}, 72},
										1,
									},
									alSym("owner"),
								},
							},
							1,
							0,
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("dl"), 0},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("hint"),
								alSym("ptr"),
								[]any{
									alSym("i64->ptr"),
									[]any{
										alSym("+"),
										alSym("sb"),
										[]any{alSym("if"), []any{alSym("=="), alSym("owner"), 0}, 32, 40},
									},
								},
							},
							[]any{alSym("old"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("hint"), 0}},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("=="), alSym("old"), 0},
								[]any{alSym("<"), alSym("dl"), alSym("old")},
							},
							[]any{
								alSym("progn"),
								[]any{alSym("set!"), alSym("earlier"), 1},
								[]any{
									alSym("if"),
									[]any{alSym("or"), []any{alSym("=="), alSym("owner"), 0}, []any{alSym("!="), alSym("local"), 0}},
									[]any{alSym("store-rel"), alSym("i64"), alSym("hint"), 0, alSym("dl")},
									[]any{alSym("xchg"), alSym("i64"), alSym("hint"), 0, alSym("dl")},
								},
							},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("owner"), 0},
					[]any{
						alSym("set!"),
						alSym("kick"),
						[]any{alSym("if"), []any{alSym("=="), alSym("on_ring"), 0}, alSym("earlier"), 0},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("local"), 0},
						[]any{
							alSym("let"),
							[]any{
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
								[]any{alSym("!="), alSym("warr"), 0},
								[]any{
									alSym("progn"),
									[]any{
										alSym("set!"),
										alSym("target"),
										[]any{alSym("+"), alSym("warr"), []any{alSym("*"), []any{alSym("-"), alSym("owner"), 1}, 192}},
									},
									[]any{
										alSym("store-rel"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), alSym("sb")},
										80,
										[]any{
											alSym("or"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 80},
											1,
										},
									},
									[]any{alSym("set!"), alSym("wake_peer"), 1},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("sleep_mode"),
												alSym("i64"),
												[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("target")}, 176},
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym("=="), alSym("sleep_mode"), 1},
											[]any{
												alSym("set!"),
												alSym("mode"),
												[]any{alSym("call"), "rt_acr_claim_worker_wake_ex", alSym("target")},
											},
											[]any{
												alSym("if"),
												[]any{alSym("=="), alSym("sleep_mode"), 2},
												[]any{
													alSym("set!"),
													alSym("kick"),
													[]any{
														alSym("or"),
														alSym("earlier"),
														[]any{alSym("if"), []any{alSym("=="), alSym("on_ring"), 3}, 1, 0},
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
			[]any{alSym("call-void"), "rt_spin_unlock", alSym("sb")},
			[]any{
				alSym("if"),
				[]any{alSym("!="), alSym("mode"), 0},
				[]any{alSym("call-void"), "rt_acr_signal_worker", alSym("target"), alSym("mode")},
			},
			[]any{
				alSym("if"),
				[]any{alSym("!="), alSym("wake_peer"), 0},
				[]any{
					alSym("progn"),
					[]any{alSym("fence")},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{
								alSym("=="),
								[]any{
									alSym("load-acq"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_steal_enabled"}},
									0,
								},
								0,
							},
							[]any{
								alSym("!="),
								[]any{
									alSym("load-acq"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_idle_sleepers"}},
									0,
								},
								0,
							},
						},
						[]any{alSym("call-void"), "rt_acr_signal_sleeping_peer", alSym("target")},
					},
				},
			},
			[]any{
				alSym("impl"),
				[]any{
					alSym("apple"),
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("kick"), 0},
						[]any{
							alSym("call-void"),
							"rt_acr_kqueue_wake",
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 8},
						},
					},
				},
				[]any{
					alSym("portable"),
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("kick"), 0},
						[]any{alSym("call-void"), "rt_acr_uring_kick", alSym("sb")},
					},
				},
			},
		},
	}}
}

// Return Alien-S v2 routines shared by the sharded reactor threads.
func xaAcrReactorCoreRoutines() any {
	return xaAcrReactorConcat(
		[]any{
			xaAcrReactorCoreShardRoutines(),
			xaAcrReactorCoreRouteRoutines(),
			xaAcrReactorCoreHeapRoutines(),
			xaAcrReactorCoreLinkRoutines(),
			xaAcrReactorCoreFdstRoutines(),
			xaAcrReactorCoreRepollRoutines(),
			xaAcrReactorCorePollRoutines(),
			xaAcrReactorCoreStalledRoutines(),
			xaAcrReactorCoreStealRoutines(),
			xaAcrReactorCoreCancelRoutines(),
			xaAcrReactorCoreDispatchRoutines(),
			xaAcrReactorCoreEnsureRoutines(),
			xaAcrReactorCoreWaitFdRoutines(),
			xaAcrReactorCorePublishRoutines(),
		},
	)
}

// Return the stack-pinned reactor wait_park routine (kept under the 150 LOC function cap).
// local
func xaAcrReactorWaitParkRoutines() any {
	return []any{[]any{alSym("routine"), "rt_acr_reactor_wait_park", []any{
		[]any{alSym("fd"), alSym("i64")},
		[]any{alSym("events_mask"), alSym("i64")},
		[]any{alSym("dl0"), alSym("i64")},
		[]any{alSym("close_key"), alSym("i64")},
		[]any{alSym("key2"), alSym("i64")},
		[]any{alSym("persist0"), alSym("i64")},
	}, alSym("->"), []any{alSym("i64")}, []any{alSym("attrs"), alSym("noguard")}, []any{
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
	}, []any{alSym("let*"), []any{
		[]any{alSym("persist"), alSym("i64"), []any{alSym("and"), alSym("persist0"), 1}},
		[]any{alSym("dtok"), alSym("i64"), []any{alSym("shr"), alSym("persist0"), 1}},
		[]any{
			alSym("rel_p"),
			alSym("i64"),
			[]any{alSym("if"), []any{alSym("<"), alSym("dl0"), 0}, []any{alSym("-"), 0, alSym("dl0")}, 0},
		},
		[]any{
			alSym("tns"),
			alSym("i64"),
			[]any{
				alSym("if"),
				[]any{alSym("!="), alSym("rel_p"), 0},
				[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("rel_p")}, 0},
				0,
			},
		},
		[]any{
			alSym("act0"),
			alSym("i64"),
			[]any{
				alSym("load"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("tc-load"), alSym("base")}, 122888}},
				0,
			},
		},
		[]any{
			alSym("act"),
			alSym("i64"),
			[]any{
				alSym("if"),
				[]any{alSym("!="), alSym("act0"), 0},
				alSym("act0"),
				[]any{alSym("call"), "rt_acr_current_actor"},
			},
		},
		[]any{
			alSym("dl"),
			alSym("i64"),
			[]any{alSym("if"), []any{alSym("<="), alSym("dl0"), 0}, 0, alSym("dl0")},
		},
		[]any{
			alSym("sb"),
			alSym("i64"),
			[]any{alSym("call"), "rt_acr_reactor_lock_route", alSym("fd"), alSym("persist")},
		},
		[]any{
			alSym("owner"),
			alSym("i64"),
			[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 64},
		},
		[]any{alSym("whd"), alSym("i64"), []any{alSym("+"), alSym("sb"), 24}},
		[]any{alSym("w"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 152}}},
	}, []any{
		alSym("if"),
		[]any{alSym("!="), alSym("rel_p"), 0},
		[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("rel_p")}, 0, 0},
	}, []any{
		alSym("if"),
		[]any{
			alSym("=="),
			[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("act")}, 192},
			2,
		},
		[]any{
			alSym("progn"),
			[]any{alSym("call-void"), "rt_spin_unlock", alSym("sb")},
			[]any{alSym("call-void"), "rt_acr_tcp_fd_unpin_cur"},
			[]any{alSym("ret"), -4},
		},
	}, []any{
		alSym("if"),
		[]any{alSym("!="), alSym("close_key"), 0},
		[]any{
			alSym("let"),
			[]any{[]any{alSym("ux_bit"), alSym("i64"), []any{alSym("shl"), 1, 62}}},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("and"), alSym("close_key"), alSym("ux_bit")}, 0},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("<"), alSym("close_key"), 1048577},
						[]any{alSym("u>"), alSym("close_key"), 1152921504606846976},
						[]any{
							alSym("=="),
							[]any{alSym("call"), "rt_acr_tcp_fd_live_p", []any{alSym("-"), alSym("close_key"), 1}},
							0,
						},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_spin_unlock", alSym("sb")},
						[]any{alSym("call-void"), "rt_acr_tcp_fd_unpin_cur"},
						[]any{alSym("ret"), -9},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("uh"),
							alSym("i64"),
							[]any{
								alSym("-"),
								[]any{alSym("and"), alSym("close_key"), []any{alSym("-"), alSym("ux_bit"), 1}},
								1,
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("<"), alSym("uh"), 4096},
							[]any{
								alSym("!="),
								[]any{
									alSym("load-acq"),
									alSym("i64"),
									[]any{
										alSym("i64->ptr"),
										[]any{
											alSym("+"),
											[]any{alSym("sym-addr"), "rt_unix_fd_tab"},
											[]any{alSym("shl"), []any{alSym("and"), alSym("uh"), 4095}, 3},
										},
									},
									0,
								},
								alSym("uh"),
							},
						},
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_spin_unlock", alSym("sb")},
							[]any{alSym("call-void"), "rt_acr_tcp_fd_unpin_cur"},
							[]any{alSym("ret"), -9},
						},
					},
				},
			},
		},
	}, []any{
		alSym("if"),
		[]any{
			alSym("and"),
			[]any{alSym("!="), alSym("key2"), 0},
			[]any{
				alSym("or"),
				[]any{alSym("<"), alSym("key2"), 1048577},
				[]any{alSym("u>"), alSym("key2"), 1152921504606846976},
				[]any{
					alSym("=="),
					[]any{alSym("call"), "rt_acr_tcp_fd_live_p", []any{alSym("-"), alSym("key2"), 1}},
					0,
				},
			},
		},
		[]any{
			alSym("progn"),
			[]any{alSym("call-void"), "rt_spin_unlock", alSym("sb")},
			[]any{alSym("call-void"), "rt_acr_tcp_fd_unpin_cur"},
			[]any{alSym("ret"), -9},
		},
	}, []any{
		alSym("if"),
		[]any{alSym("!="), alSym("dtok"), 0},
		[]any{
			alSym("let*"),
			[]any{
				[]any{
					alSym("fdst_d"),
					alSym("i64"),
					[]any{
						alSym("if"),
						[]any{alSym("u<"), alSym("fd"), 1048576},
						[]any{
							alSym("load-acq"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_reactor_fdst"}},
							0,
						},
						0,
					},
				},
				[]any{
					alSym("epp"),
					alSym("i64"),
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("fdst_d"), 0},
						[]any{alSym("+"), []any{alSym("+"), alSym("fdst_d"), 4}, []any{alSym("shl"), alSym("fd"), 6}},
						0,
					},
				},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("=="), alSym("epp"), 0},
					[]any{
						alSym("!="),
						[]any{
							alSym("zext"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("epp")}, 0},
						},
						[]any{alSym("-"), alSym("dtok"), 1},
					},
				},
				[]any{
					alSym("progn"),
					[]any{alSym("call-void"), "rt_spin_unlock", alSym("sb")},
					[]any{alSym("call-void"), "rt_acr_tcp_fd_unpin_cur"},
					[]any{alSym("ret"), 1},
				},
			},
		},
	}, []any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 144, 0}, []any{
		alSym("let"),
		[]any{[]any{alSym("defer_rel"), alSym("i64"), 0}},
		[]any{
			alSym("if"),
			[]any{alSym("!="), alSym("rel_p"), 0},
			[]any{
				alSym("let"),
				[]any{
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
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("!="), alSym("owner"), 0},
						[]any{alSym("!="), alSym("cw"), 0},
						[]any{
							alSym("=="),
							[]any{
								alSym("+"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cw")}, 72},
								1,
							},
							alSym("owner"),
						},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("set!"), alSym("dl"), 1},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 144, alSym("tns")},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{
									alSym("or"),
									[]any{
										alSym("=="),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 48},
										0,
									},
									[]any{alSym("=="), alSym("events_mask"), 1},
								},
								[]any{alSym(">="), alSym("tns"), 50000000},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("stc"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cw")}, 48},
									},
								},
								[]any{alSym("set!"), alSym("defer_rel"), 1},
								[]any{
									alSym("if"),
									[]any{
										alSym("=="),
										[]any{
											alSym("load"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("stc"), 127512}},
											0,
										},
										0,
									},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("ln"),
												alSym("i64"),
												[]any{
													alSym("load"),
													alSym("i64"),
													[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("stc"), 126464}},
													0,
												},
											},
										},
										[]any{
											alSym("store"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("stc"), 127512}},
											0,
											[]any{alSym("if"), []any{alSym(">"), alSym("ln"), 0}, alSym("ln"), 1},
										},
									},
								},
							},
						},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("now"), alSym("i64"), []any{alSym("call"), "rt_acr_now_ns"}}},
						[]any{
							alSym("if"),
							[]any{alSym("<"), alSym("now"), 0},
							[]any{
								alSym("progn"),
								[]any{alSym("call-void"), "rt_spin_unlock", alSym("sb")},
								[]any{alSym("call-void"), "rt_acr_tcp_fd_unpin_cur"},
								[]any{alSym("ret"), 0},
							},
						},
						[]any{alSym("set!"), alSym("dl"), []any{alSym("+"), alSym("now"), alSym("tns")}},
					},
				},
			},
		},
		[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 16, alSym("fd")},
		[]any{
			alSym("store"),
			alSym("i64"),
			[]any{alSym("i64->ptr"), alSym("w")},
			24,
			alSym("events_mask"),
		},
		[]any{
			alSym("store"),
			alSym("i64"),
			[]any{alSym("i64->ptr"), alSym("w")},
			32,
			[]any{alSym("if"), []any{alSym("!="), alSym("defer_rel"), 0}, 0, alSym("dl")},
		},
		[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 40, alSym("act")},
		[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 48, 0},
		[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 56, 0},
		[]any{
			alSym("store"),
			alSym("i64"),
			[]any{alSym("i64->ptr"), alSym("w")},
			64,
			alSym("close_key"),
		},
		[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 72, 0},
		[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 80, alSym("key2")},
		[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 88, 0},
		[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 104, 0},
		[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("act")}, 216, 0},
		[]any{
			alSym("if"),
			[]any{
				alSym("and"),
				[]any{alSym("!="), alSym("dl"), 0},
				[]any{alSym("=="), alSym("defer_rel"), 0},
				[]any{alSym("<"), []any{alSym("call"), "rt_acr_reactor_heap_push", alSym("sb"), alSym("w")}, 0},
			},
			[]any{
				alSym("progn"),
				[]any{alSym("call-void"), "rt_spin_unlock", alSym("sb")},
				[]any{alSym("call-void"), "rt_acr_tcp_fd_unpin_cur"},
				[]any{alSym("ret"), -12},
			},
		},
		[]any{
			alSym("let*"),
			[]any{
				[]any{
					alSym("ring"),
					alSym("i64"),
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym("!="), alSym("owner"), 0},
							[]any{alSym("!="), alSym("persist"), 0},
						},
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 48},
						0,
					},
				},
				[]any{
					alSym("sp"),
					alSym("i64"),
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym("!="), alSym("ring"), 0},
							[]any{alSym("u<"), alSym("fd"), 65536},
						},
						[]any{alSym("call"), "rt_acr_reactor_fdst_ptr", alSym("fd")},
						0,
					},
				},
				[]any{
					alSym("on_ring"),
					alSym("i64"),
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym("=="), alSym("owner"), 0},
							[]any{alSym("!="), alSym("persist"), 0},
							[]any{
								alSym("!="),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 40},
								0,
							},
						},
						1,
						0,
					},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym("!="), alSym("sp"), 0},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("st"),
							alSym("i64"),
							[]any{
								alSym("zext"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("sp")}, 0},
							},
						},
						[]any{
							alSym("mask"),
							alSym("i64"),
							[]any{alSym("or"), []any{alSym("and"), alSym("events_mask"), 5}, 24},
						},
						[]any{alSym("ready"), alSym("i64"), []any{alSym("and"), alSym("st"), alSym("mask")}},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), []any{alSym("and"), alSym("st"), 128}, 0},
						[]any{
							alSym("progn"),
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("ready"), 0},
								[]any{
									alSym("progn"),
									[]any{
										alSym("store"),
										alSym("i32"),
										[]any{alSym("i64->ptr"), alSym("sp")},
										0,
										[]any{
											alSym("trunc"),
											alSym("i32"),
											[]any{alSym("and"), alSym("st"), []any{alSym("xor"), alSym("mask"), -1}},
										},
									},
									[]any{alSym("call-void"), "rt_acr_reactor_heap_remove", alSym("sb"), alSym("w")},
									[]any{alSym("call-void"), "rt_spin_unlock", alSym("sb")},
									[]any{alSym("call-void"), "rt_acr_tcp_fd_unpin_cur"},
									[]any{alSym("ret"), alSym("ready")},
								},
							},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("out"), alSym("i64"), []any{alSym("and"), alSym("events_mask"), 4}}},
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{
											alSym("!="),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sp")}, 24},
											0,
										},
										[]any{
											alSym("or"),
											[]any{alSym("=="), alSym("out"), 0},
											[]any{
												alSym("!="),
												[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sp")}, 56},
												0,
											},
										},
									},
									[]any{alSym("set!"), alSym("on_ring"), 2},
									[]any{
										alSym("progn"),
										[]any{
											alSym("call"),
											"rt_acr_uring_watch_locked",
											alSym("ring"),
											alSym("sp"),
											alSym("fd"),
											alSym("out"),
										},
										[]any{alSym("set!"), alSym("on_ring"), 3},
									},
								},
							},
						},
					},
				},
			},
			[]any{
				alSym("store"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), alSym("w")},
				112,
				[]any{alSym("if"), []any{alSym("=="), alSym("on_ring"), 3}, 2, alSym("on_ring")},
			},
			[]any{
				alSym("if"),
				[]any{alSym("!="), alSym("on_ring"), 0},
				[]any{
					alSym("progn"),
					[]any{alSym("call-void"), "rt_acr_reactor_link_locked", alSym("whd"), alSym("w")},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("on_ring"), 1},
						[]any{alSym("call-void"), "rt_acr_uring_queue_locked", alSym("sb"), alSym("w")},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("rc"),
							alSym("i64"),
							[]any{
								alSym("call"),
								"rt_acr_reactor_epoll_link_locked",
								alSym("sb"),
								alSym("w"),
								alSym("persist"),
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("rc"), 0},
						[]any{
							alSym("progn"),
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("defer_rel"), 0},
								[]any{alSym("call-void"), "rt_acr_reactor_heap_remove", alSym("sb"), alSym("w")},
							},
							[]any{alSym("call-void"), "rt_spin_unlock", alSym("sb")},
							[]any{alSym("call-void"), "rt_acr_tcp_fd_unpin_cur"},
							[]any{alSym("ret"), alSym("rc")},
						},
					},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym("!="), alSym("defer_rel"), 0},
				[]any{
					alSym("progn"),
					[]any{
						alSym("if"),
						[]any{
							alSym("=="),
							[]any{
								alSym("and"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 80},
								2,
							},
							0,
						},
						[]any{
							alSym("store-rel"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), alSym("sb")},
							80,
							[]any{
								alSym("or"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 80},
								2,
							},
						},
					},
					[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 0, 0},
				},
				[]any{
					alSym("call-void"),
					"rt_acr_reactor_publish_wait",
					alSym("sb"),
					alSym("owner"),
					alSym("dl"),
					alSym("on_ring"),
				},
			},
		},
		[]any{
			alSym("let"),
			[]any{
				[]any{
					alSym("pins_u"),
					alSym("i64"),
					[]any{
						alSym("load-acq"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_tcp_fd_pins_raw"}},
						0,
					},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym("!="), alSym("pins_u"), 0},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("cw_u"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("tc-load"), alSym("base")}, 122896}},
								0,
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("cw_u"), 0},
						[]any{
							alSym("store-rel"),
							alSym("i64"),
							[]any{
								alSym("i64->ptr"),
								[]any{
									alSym("+"),
									alSym("pins_u"),
									[]any{
										alSym("shl"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cw_u")}, 72},
										6,
									},
								},
							},
							0,
							0,
						},
					},
				},
			},
		},
		[]any{alSym("call-void"), "rt_acr_park_wait_io", alSym("act")},
		[]any{
			alSym("while"),
			[]any{
				alSym("=="),
				[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 56},
				0,
			},
			[]any{alSym("call-void"), "rt_acr_park_wait_io", alSym("act")},
		},
		[]any{
			alSym("if"),
			[]any{alSym("!="), alSym("rel_p"), 0},
			[]any{
				alSym("store"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), alSym("rel_p")},
				0,
				[]any{
					alSym("if"),
					[]any{
						alSym("=="),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 144},
						0,
					},
					[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 32},
					0,
				},
			},
		},
		[]any{
			alSym("ret"),
			[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 48},
		},
	}}}}
}

// Return the dedicated worker-local ET deferred EPOLLIN fast path for rt_acr_tcp_read_pinned.
// local
func xaAcrReactorWaitParkFastRoutines() any {
	return alQuasiquote(alList(alList(alSym("routine"), "rt_acr_reactor_wait_park_fast", alList(alList(alSym("fd"), alSym("i64")), alList(alSym("th"), alSym("i64")), alList(alSym("tslot"), alSym("i64")), alList(alSym("relp"), alSym("i64")), alList(alSym("cw"), alSym("i64")), alList(alSym("dtok"), alSym("i64"))), alSym("->"), alList(alSym("i64")), alList(alSym("attrs"), alSym("noguard")), alList(alSym("let*"), alList(alList(alSym("fdst"), alSym("i64"), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("sym-addr"), "acr_reactor_fdst")), 0)), alList(alSym("shs"), alSym("i64"), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("sym-addr"), "acr_reactor_wshards")), 0)), alList(alSym("wid"), alSym("i64"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("cw")), 72)), alList(alSym("want"), alSym("i64"), alList(alSym("+"), alSym("wid"), 1)), alList(alSym("sp"), alSym("i64"), alList(alSym("if"), alList(alSym("!="), alSym("fdst"), 0), alList(alSym("+"), alSym("fdst"), alList(alSym("shl"), alSym("fd"), 6)), 0))), alList(alSym("if"), alList(alSym("or"), alList(alSym("=="), alSym("sp"), 0), alList(alSym("=="), alSym("shs"), 0), alList(alSym("!="), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alSym("sp")), 16), alSym("want"))), alList(alSym("tailcall"), "rt_acr_reactor_wait_park", alSym("fd"), 1, alList(alSym("-"), 0, alSym("relp")), alList(alSym("+"), alSym("th"), 1), 0, alList(alSym("or"), 1, alList(alSym("shl"), alSym("dtok"), 1)))), alList(alSym("let"), alList(alList(alSym("sb"), alSym("i64"), alList(alSym("+"), alSym("shs"), alList(alSym("shl"), alSym("wid"), 7))), alList(alSym("w"), alSym("i64"), alList(alSym("ptr->i64"), alList(alSym("alloca"), 152))), alList(alSym("tns"), alSym("i64"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("relp")), 0)), alList(alSym("act"), alSym("i64"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alList(alSym("tc-load"), alSym("base")), 122888)), 0)), alList(alSym("pins_u"), alSym("i64"), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("sym-addr"), "acr_tcp_fd_pins_raw")), 0))), alList(alSym("let"), alList(alList(alSym("wp0"), alSym("ptr"), alList(alSym("i64->ptr"), alSym("w")))), alList(alSym("store"), alSym("i64"), alSym("wp0"), 8, 0), alList(alSym("store"), alSym("i64"), alSym("wp0"), 16, alSym("fd")), alList(alSym("store"), alSym("i64"), alSym("wp0"), 24, 1), alList(alSym("store"), alSym("i64"), alSym("wp0"), 32, 0), alList(alSym("store"), alSym("i64"), alSym("wp0"), 40, alSym("act")), alList(alSym("store"), alSym("i64"), alSym("wp0"), 48, 0), alList(alSym("store"), alSym("i64"), alSym("wp0"), 56, 0), alList(alSym("store"), alSym("i64"), alSym("wp0"), 64, alList(alSym("+"), alSym("th"), 1)), alList(alSym("store"), alSym("i64"), alSym("wp0"), 72, 0), alList(alSym("store"), alSym("i64"), alSym("wp0"), 80, 0), alList(alSym("store"), alSym("i64"), alSym("wp0"), 88, 0), alList(alSym("store"), alSym("i64"), alSym("wp0"), 104, 0), alList(alSym("store"), alSym("i64"), alSym("wp0"), 112, 0), alList(alSym("store"), alSym("i64"), alSym("wp0"), 128, 0), alList(alSym("store"), alSym("i64"), alSym("wp0"), 144, alSym("tns"))), alList(alSym("if"), alList(alSym("!="), alList(alSym("xchg"), alSym("i64"), alList(alSym("i64->ptr"), alSym("sb")), 0, 1), 0), alList(alSym("call-void"), "rt_spin_lock", alSym("sb"))), alList(alSym("let"), alList(alList(alSym("st"), alSym("i64"), alList(alSym("zext"), alSym("i64"), alList(alSym("load"), alSym("i32"), alList(alSym("i64->ptr"), alSym("sp")), 0)))), alList(alSym("if"), alList(alSym("or"), alList(alSym("!="), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alSym("sp")), 16), alSym("want")), alList(alSym("!="), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("sb")), 48), 0), alList(alSym("=="), alList(alSym("and"), alSym("st"), 128), 0)), alList(alSym("progn"), alList(alSym("store-rel"), alSym("i64"), alList(alSym("i64->ptr"), alSym("sb")), 0, 0), alList(alSym("tailcall"), "rt_acr_reactor_wait_park", alSym("fd"), 1, alList(alSym("-"), 0, alSym("relp")), alList(alSym("+"), alSym("th"), 1), 0, alList(alSym("or"), 1, alList(alSym("shl"), alSym("dtok"), 1))))), alList(alSym("let"), alList(alList(alSym("ps_u"), alSym("i64"), alList(alSym("if"), alList(alSym("!="), alSym("pins_u"), 0), alList(alSym("+"), alSym("pins_u"), alList(alSym("shl"), alSym("wid"), 6)), 0))), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("relp")), 0, 0), alList(alSym("if"), alList(alSym("=="), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alSym("act")), 192), 2), alList(alSym("progn"), alList(alSym("store-rel"), alSym("i64"), alList(alSym("i64->ptr"), alSym("sb")), 0, 0), alList(alSym("if"), alList(alSym("!="), alSym("ps_u"), 0), alList(alSym("store-rel"), alSym("i64"), alList(alSym("i64->ptr"), alSym("ps_u")), 0, 0)), alList(alSym("ret"), -4))), alList(alSym("let"), alList(alList(alSym("sth"), alSym("i64"), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alSym("tslot")), 8)), alList(alSym("genh"), alSym("i64"), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alSym("tslot")), 0))), alList(alSym("if"), alList(alSym("or"), alList(alSym("=="), alList(alSym("and"), alSym("sth"), 2097151), 0), alList(alSym("!="), alList(alSym("and"), alSym("sth"), 2097152), 0), alList(alSym("!="), alSym("genh"), alList(alSym("shr"), alSym("th"), 20))), alList(alSym("progn"), alList(alSym("store-rel"), alSym("i64"), alList(alSym("i64->ptr"), alSym("sb")), 0, 0), alList(alSym("if"), alList(alSym("!="), alSym("ps_u"), 0), alList(alSym("store-rel"), alSym("i64"), alList(alSym("i64->ptr"), alSym("ps_u")), 0, 0)), alList(alSym("ret"), -9)))), alList(alSym("if"), alList(alSym("and"), alList(alSym("!="), alSym("dtok"), 0), alList(alSym("!="), alList(alSym("zext"), alSym("i64"), alList(alSym("load"), alSym("i32"), alList(alSym("i64->ptr"), alSym("sp")), 4)), alList(alSym("-"), alSym("dtok"), 1))), alList(alSym("progn"), alList(alSym("store-rel"), alSym("i64"), alList(alSym("i64->ptr"), alSym("sb")), 0, 0), alList(alSym("if"), alList(alSym("!="), alSym("ps_u"), 0), alList(alSym("store-rel"), alSym("i64"), alList(alSym("i64->ptr"), alSym("ps_u")), 0, 0)), alList(alSym("ret"), 1))), alList(alSym("let"), alList(alList(alSym("ready"), alSym("i64"), alList(alSym("and"), alSym("st"), 25))), alList(alSym("if"), alList(alSym("!="), alSym("ready"), 0), alList(alSym("progn"), alList(alSym("store"), alSym("i32"), alList(alSym("i64->ptr"), alSym("sp")), 0, alList(alSym("trunc"), alSym("i32"), alList(alSym("and"), alSym("st"), -26))), alList(alSym("store-rel"), alSym("i64"), alList(alSym("i64->ptr"), alSym("sb")), 0, 0), alList(alSym("if"), alList(alSym("!="), alSym("ps_u"), 0), alList(alSym("store-rel"), alSym("i64"), alList(alSym("i64->ptr"), alSym("ps_u")), 0, 0)), alList(alSym("ret"), alSym("ready"))))), alList(alSym("let"), alList(alList(alSym("wp"), alSym("ptr"), alList(alSym("i64->ptr"), alSym("w"))), alList(alSym("old_hd"), alSym("i64"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("sb")), 24)), alList(alSym("fh"), alSym("i64"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("sp")), 8))), alList(alSym("store"), alSym("i64"), alSym("wp"), 0, alSym("old_hd")), alList(alSym("store"), alSym("i64"), alSym("wp"), 120, alSym("fh")), alList(alSym("store-rel"), alSym("i64"), alList(alSym("i64->ptr"), alSym("act")), 216, 0), alList(alSym("if"), alList(alSym("!="), alSym("old_hd"), 0), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("old_hd")), 8, alSym("w"))), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("sb")), 24, alSym("w")), alList(alSym("if"), alList(alSym("!="), alSym("fh"), 0), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("fh")), 128, alSym("w"))), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("sp")), 8, alSym("w")), alList(alSym("store-rel"), alSym("i64"), alList(alSym("i64->ptr"), alSym("sb")), 32, alList(alSym("+"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("sb")), 32), 1))), alList(alSym("let"), alList(alList(alSym("sbf"), alSym("i64"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("sb")), 80))), alList(alSym("if"), alList(alSym("=="), alList(alSym("and"), alSym("sbf"), 2), 0), alList(alSym("let"), alList(alList(alSym("stc"), alSym("i64"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("cw")), 48))), alList(alSym("if"), alList(alSym("=="), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("stc"), 127512)), 0), 0), alList(alSym("let"), alList(alList(alSym("ln"), alSym("i64"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("stc"), 126464)), 0))), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("stc"), 127512)), 0, alList(alSym("if"), alList(alSym(">"), alSym("ln"), 0), alSym("ln"), 1)))), alList(alSym("store-rel"), alSym("i64"), alList(alSym("i64->ptr"), alSym("sb")), 80, alList(alSym("or"), alSym("sbf"), 2))))), alList(alSym("store-rel"), alSym("i64"), alList(alSym("i64->ptr"), alSym("sb")), 0, 0), alList(alSym("if"), alList(alSym("!="), alSym("ps_u"), 0), alList(alSym("store-rel"), alSym("i64"), alList(alSym("i64->ptr"), alSym("ps_u")), 0, 0)), alUnquote(xaAcrLinksIoFastHandoffForm(127)), alList(alSym("while"), alList(alSym("=="), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alSym("w")), 56), 0), alList(alSym("call-void"), "rt_acr_park_wait_io", alSym("act"))), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("relp")), 0, alList(alSym("if"), alList(alSym("=="), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("w")), 144), 0), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("w")), 32), 0)), alList(alSym("ret"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("w")), 48)))))))))
}

// Return the public wait-fd wrapper routines (placed right after rt_acr_reactor_wait_park in forms order).
// local
func xaAcrReactorWaitEntryRoutines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_reactor_wait_fd",
			[]any{
				[]any{alSym("fd"), alSym("i64")},
				[]any{alSym("events_mask"), alSym("i64")},
				[]any{alSym("timeout_ms"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("tailcall"),
				"rt_acr_reactor_wait_fd_key",
				alSym("fd"),
				alSym("events_mask"),
				alSym("timeout_ms"),
				0,
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_epoll_wait_fd",
			[]any{
				[]any{alSym("fd"), alSym("i64")},
				[]any{alSym("events"), alSym("i64")},
				[]any{alSym("timeout_ms"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("tailcall"),
				"rt_acr_reactor_wait_fd",
				alSym("fd"),
				alSym("events"),
				alSym("timeout_ms"),
			},
		},
	}
}

// Return the reactor park and wait-fd routines in exact signature order.
func xaAcrReactorWaitRoutines() any {
	return xaAcrReactorConcat(
		[]any{
			xaAcrReactorWaitParkRoutines(),
			xaAcrReactorWaitParkFastRoutines(),
			xaAcrReactorWaitEntryRoutines(),
		},
	)
}

// Install opt-in shutdown signal handlers and consume their bits from a cooperative timer wait.
func xaAcrReactorSignalRoutines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_signal_record",
			[]any{[]any{alSym("raw_sig"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("sig"),
						alSym("i64"),
						[]any{alSym("zext"), alSym("i64"), []any{alSym("trunc"), alSym("i32"), alSym("raw_sig")}},
					},
					[]any{
						alSym("p"),
						alSym("ptr"),
						[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_shutdown_pending"}},
					},
					[]any{alSym("bit"), alSym("i64"), []any{alSym("if"), []any{alSym("=="), alSym("sig"), 2}, 1, 2}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("and"), []any{alSym("!="), alSym("sig"), 2}, []any{alSym("!="), alSym("sig"), 15}},
					[]any{alSym("ret")},
				},
				[]any{
					alSym("while"),
					[]any{alSym("=="), 1, 1},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("old"), alSym("i64"), []any{alSym("load-acq"), alSym("i64"), alSym("p"), 0}}},
						[]any{
							alSym("let-mv"),
							[]any{[]any{alSym("_seen"), alSym("i64")}, []any{alSym("ok"), alSym("b1")}},
							[]any{
								alSym("cas"),
								alSym("i64"),
								alSym("p"),
								0,
								alSym("old"),
								[]any{alSym("or"), alSym("old"), alSym("bit")},
							},
							[]any{alSym("if"), alSym("ok"), []any{alSym("ret")}},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_signal_arm",
			nil,
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("call-void"), "rt_w1s_chk_cap", 1},
			[]any{
				alSym("impl"),
				[]any{alSym("acr-lib"), []any{alSym("ret"), []any{nil}}},
				[]any{alSym("portable"), []any{alSym("progn")}},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("lk"), alSym("i64"), []any{alSym("sym-addr"), "acr_shutdown_lock"}},
					[]any{alSym("armed"), alSym("i64"), []any{alSym("sym-addr"), "acr_shutdown_armed"}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("!="),
						[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("armed")}, 0},
						0,
					},
					[]any{alSym("ret"), []any{alSym("true")}},
				},
				[]any{alSym("call-void"), "rt_spin_lock", alSym("lk")},
				[]any{
					alSym("if"),
					[]any{
						alSym("=="),
						[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("armed")}, 0},
						0,
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("sa"), alSym("ptr"), []any{alSym("alloca"), 32}},
							[]any{alSym("old"), alSym("ptr"), []any{alSym("alloca"), 32}},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							alSym("sa"),
							0,
							[]any{alSym("sym-addr"), "rt_acr_signal_record"},
						},
						[]any{alSym("store"), alSym("i64"), alSym("sa"), 8, 268435456},
						[]any{alSym("store"), alSym("i64"), alSym("sa"), 16, 0},
						[]any{alSym("store"), alSym("i64"), alSym("sa"), 24, 16386},
						[]any{
							alSym("impl"),
							[]any{alSym("apple"), []any{alSym("progn")}},
							[]any{
								alSym("x86-64"),
								[]any{alSym("store"), alSym("i64"), alSym("sa"), 8, 335544320},
								[]any{
									alSym("store"),
									alSym("i64"),
									alSym("sa"),
									16,
									[]any{alSym("sym-addr"), "rt_acr_signal_return"},
								},
							},
							[]any{alSym("portable"), []any{alSym("progn")}},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym(">="),
								[]any{
									alSym("sys"),
									alSym("rt_sigaction"),
									15,
									[]any{alSym("ptr->i64"), alSym("sa")},
									[]any{alSym("ptr->i64"), alSym("old")},
									8,
								},
								0,
							},
							[]any{
								alSym("if"),
								[]any{
									alSym(">="),
									[]any{alSym("sys"), alSym("rt_sigaction"), 2, []any{alSym("ptr->i64"), alSym("sa")}, 0, 8},
									0,
								},
								[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("armed")}, 0, 1},
								[]any{
									alSym("sys-void"),
									alSym("rt_sigaction"),
									15,
									[]any{alSym("ptr->i64"), alSym("old")},
									0,
									8,
								},
							},
						},
					},
				},
				[]any{alSym("call-void"), "rt_spin_unlock", alSym("lk")},
				[]any{
					alSym("ret"),
					[]any{
						alSym("if"),
						[]any{
							alSym("!="),
							[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("armed")}, 0},
							0,
						},
						[]any{alSym("true")},
						[]any{nil},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_signal_take",
			nil,
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("p"),
						alSym("ptr"),
						[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_shutdown_pending"}},
					},
				},
				[]any{
					alSym("while"),
					[]any{alSym("=="), 1, 1},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("old"), alSym("i64"), []any{alSym("load-acq"), alSym("i64"), alSym("p"), 0}},
							[]any{
								alSym("bit"),
								alSym("i64"),
								[]any{alSym("if"), []any{alSym("!="), []any{alSym("and"), alSym("old"), 1}, 0}, 1, 2},
							},
						},
						[]any{alSym("if"), []any{alSym("=="), alSym("old"), 0}, []any{alSym("ret"), []any{nil}}},
						[]any{
							alSym("let-mv"),
							[]any{[]any{alSym("_seen"), alSym("i64")}, []any{alSym("ok"), alSym("b1")}},
							[]any{
								alSym("cas"),
								alSym("i64"),
								alSym("p"),
								0,
								alSym("old"),
								[]any{alSym("xor"), alSym("old"), alSym("bit")},
							},
							[]any{
								alSym("if"),
								alSym("ok"),
								[]any{
									alSym("ret"),
									[]any{alSym("fix-word"), []any{alSym("if"), []any{alSym("=="), alSym("bit"), 1}, 16, 120}},
								},
							},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_signal_wait",
			[]any{[]any{alSym("ms"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("timeout"), alSym("i64"), []any{alSym("call"), "rt_val_to_raw_i64", alSym("ms")}}},
				[]any{
					alSym("if"),
					[]any{
						alSym("=="),
						[]any{alSym("val->i64"), []any{alSym("call"), "rt_acr_signal_arm"}},
						[]any{alSym("val->i64"), []any{nil}},
					},
					[]any{alSym("ret"), []any{nil}},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("first"), alSym("val"), []any{alSym("call"), "rt_acr_signal_take"}}},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{
								alSym("!="),
								[]any{alSym("val->i64"), alSym("first")},
								[]any{alSym("val->i64"), []any{nil}},
							},
							[]any{alSym("=="), alSym("timeout"), 0},
						},
						[]any{alSym("ret"), alSym("first")},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("now"), alSym("i64"), []any{alSym("call"), "rt_acr_now_ns"}},
						[]any{alSym("cap"), alSym("i64"), 9223372036854775807},
					},
					[]any{alSym("if"), []any{alSym("<"), alSym("now"), 0}, []any{alSym("ret"), []any{nil}}},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("ns"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{
										alSym("or"),
										[]any{alSym("<"), alSym("timeout"), 0},
										[]any{alSym(">"), alSym("timeout"), 9223372036854},
									},
									alSym("cap"),
									[]any{alSym("*"), alSym("timeout"), 1000000},
								},
							},
							[]any{
								alSym("dl"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{alSym(">"), alSym("ns"), []any{alSym("-"), alSym("cap"), alSym("now")}},
									alSym("cap"),
									[]any{alSym("+"), alSym("now"), alSym("ns")},
								},
							},
						},
						[]any{
							alSym("while"),
							[]any{
								alSym("and"),
								[]any{alSym(">="), alSym("now"), 0},
								[]any{alSym("<"), alSym("now"), alSym("dl")},
							},
							[]any{
								alSym("let*"),
								[]any{
									[]any{alSym("left"), alSym("i64"), []any{alSym("-"), alSym("dl"), alSym("now")}},
									[]any{
										alSym("slice"),
										alSym("i64"),
										[]any{
											alSym("+"),
											alSym("now"),
											[]any{alSym("if"), []any{alSym("<"), alSym("left"), 10000000}, alSym("left"), 10000000},
										},
									},
									[]any{
										alSym("rc"),
										alSym("i64"),
										[]any{alSym("call"), "rt_acr_reactor_wait_park", -1, 0, alSym("slice"), 0, 0, 0},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("rc"), -4},
									[]any{alSym("call-void"), "rt_acr_poll_slow"},
								},
								[]any{alSym("if"), []any{alSym("<"), alSym("rc"), 0}, []any{alSym("ret"), []any{nil}}},
							},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("sig"), alSym("val"), []any{alSym("call"), "rt_acr_signal_take"}}},
								[]any{
									alSym("if"),
									[]any{alSym("!="), []any{alSym("val->i64"), alSym("sig")}, []any{alSym("val->i64"), []any{nil}}},
									[]any{alSym("ret"), alSym("sig")},
								},
							},
							[]any{alSym("set!"), alSym("now"), []any{alSym("call"), "rt_acr_now_ns"}},
						},
						[]any{alSym("ret"), []any{nil}},
					},
				},
			},
		},
	}
}

