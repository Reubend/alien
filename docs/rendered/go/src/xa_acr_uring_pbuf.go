// [Alien pure view (go) | 28 fns, 0 structs | 0 effectful]
package alien

// Alien semantics helpers used below
type AlSym string

func alSym(s string) AlSym { return AlSym(s) }
func alTruthy(x any) bool { return x != nil && x != false } // only nil is false (0, "", [] are true)
func alWrap(x int64) int64 { return (x << 3) >> 3 } // 61-bit fixnum wrap
func alList(xs ...any) []any { return xs }
func alQuasiquote(x any) any { return x }
func alUnquote(x any) any { return x }
func alUnquoteSplice(x any) any { return x }

// Return the environment key read once when the DEFER ring mode is chosen.
// local
func xaAcrUpbDataForms() any {
	return []any{
		[]any{alSym("data"), "acr_d_env_uring_pbuf", "raw", "ALIEN_ACR_URING_PBUF="},
		[]any{alSym("data"), "acr_d_env_uring_send_all", "raw", "ALIEN_ACR_URING_SEND_ALL="},
		[]any{alSym("data"), "acr_d_env_uring_accept", "raw", "ALIEN_ACR_URING_ACCEPT="},
		[]any{alSym("data"), "acr_d_env_uring_batch", "raw", "ALIEN_ACR_URING_BATCH="},
		[]any{alSym("data"), "acr_d_env_uring_send_pool_cap", "raw", "ALIEN_ACR_URING_SEND_POOL_CAP="},
		[]any{alSym("data"), "acr_d_env_uring_udp_mshot", "raw", "ALIEN_ACR_URING_UDP_MSHOT="},
		[]any{alSym("data"), "acr_d_env_uring_send_zc", "raw", "ALIEN_ACR_URING_SEND_ZC="},
	}
}

// Return the provided-buffer-ring lifecycle routines: mode choice, setup, teardown and
// buffer return. Setup runs on the enabled ring owner under the shard lock.
// local
func xaAcrUpbRingRoutines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_upb_choose",
			nil,
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("v"),
						alSym("i64"),
						[]any{
							alSym("call"),
							"rt_acr_parse_env_u64",
							[]any{alSym("val->i64"), []any{alSym("data"), "acr_d_env_uring_pbuf"}},
							21,
							1,
							0,
							256,
						},
					},
					[]any{
						alSym("sa"),
						alSym("i64"),
						[]any{
							alSym("call"),
							"rt_acr_parse_env_u64",
							[]any{alSym("val->i64"), []any{alSym("data"), "acr_d_env_uring_send_all"}},
							25,
							0,
							0,
							1,
						},
					},
					[]any{alSym("n"), alSym("i64"), 2},
				},
				[]any{alSym("if"), []any{alSym("=="), alSym("v"), 1}, []any{alSym("set!"), alSym("v"), 256}},
				[]any{
					alSym("while"),
					[]any{alSym("<="), []any{alSym("shl"), alSym("n"), 1}, alSym("v")},
					[]any{alSym("set!"), alSym("n"), []any{alSym("shl"), alSym("n"), 1}},
				},
				[]any{
					alSym("store-rel"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_uring_pbuf_on"}},
					0,
					[]any{
						alSym("if"),
						[]any{alSym("<"), alSym("v"), 2},
						0,
						[]any{alSym("or"), alSym("n"), []any{alSym("shl"), alSym("sa"), 16}},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("batch"),
							alSym("i64"),
							[]any{
								alSym("call"),
								"rt_acr_parse_env_u64",
								[]any{alSym("val->i64"), []any{alSym("data"), "acr_d_env_uring_batch"}},
								22,
								0,
								0,
								1,
							},
						},
						[]any{
							alSym("accept"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{
									alSym("!="),
									[]any{
										alSym("call"),
										"rt_acr_parse_env_u64",
										[]any{alSym("val->i64"), []any{alSym("data"), "acr_d_env_uring_accept"}},
										23,
										1,
										0,
										1,
									},
									0,
								},
								[]any{alSym("call"), "rt_acr_upb_accept_probe"},
								0,
							},
						},
					},
					[]any{
						alSym("store-rel"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_uring_batch_on"}},
						0,
						alSym("batch"),
					},
					[]any{
						alSym("store-rel"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_uring_accept_ok"}},
						0,
						alSym("accept"),
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("pc"),
							alSym("i64"),
							[]any{
								alSym("call"),
								"rt_acr_parse_env_u64",
								[]any{alSym("val->i64"), []any{alSym("data"), "acr_d_env_uring_send_pool_cap"}},
								30,
								4194304,
								0,
								8388608,
							},
						},
					},
					[]any{
						alSym("store-rel"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_upb_stg_cap"}},
						0,
						[]any{alSym("+"), []any{alSym("shr"), alSym("pc"), 16}, 1},
					},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("p3"), alSym("i64"), []any{alSym("call"), "rt_acr_p3_probe"}}},
					[]any{
						alSym("store-rel"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_uring_p3_ok"}},
						0,
						[]any{alSym("and"), alSym("p3"), []any{alSym("if"), []any{alSym("<"), alSym("v"), 2}, 2, 6}},
					},
				},
				[]any{alSym("ret"), 12801},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_upb_setup",
			[]any{[]any{alSym("r"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("n"),
						alSym("i64"),
						[]any{
							alSym("and"),
							[]any{
								alSym("load-acq"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_uring_pbuf_on"}},
								0,
							},
							65535,
						},
					},
					[]any{
						alSym("st"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{alSym("<"), alSym("n"), 2},
							0,
							[]any{alSym("sys"), alSym("mmap"), 0, 2105344, 3, 34, -1, 0},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("or"), []any{alSym("<="), alSym("st"), 0}, []any{alSym("u>"), alSym("st"), -4096}},
					[]any{alSym("ret"), 0},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("base"),
							alSym("i64"),
							[]any{alSym("sys"), alSym("mmap"), 0, []any{alSym("shl"), alSym("n"), 12}, 3, 34, -1, 0},
						},
						[]any{alSym("reg"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 40}}},
						[]any{alSym("i"), alSym("i64"), 0},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("<="), alSym("base"), 0},
							[]any{alSym("u>"), alSym("base"), -4096},
						},
						[]any{
							alSym("progn"),
							[]any{alSym("sys-void"), alSym("munmap"), alSym("st"), 2105344},
							[]any{alSym("ret"), 0},
						},
					},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("i"), alSym("n")},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("e"),
									alSym("i64"),
									[]any{alSym("+"), alSym("st"), []any{alSym("shl"), alSym("i"), 4}},
								},
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), alSym("e")},
								0,
								[]any{alSym("+"), alSym("base"), []any{alSym("shl"), alSym("i"), 12}},
							},
							[]any{
								alSym("store"),
								alSym("i32"),
								[]any{alSym("i64->ptr"), alSym("e")},
								8,
								[]any{alSym("trunc"), alSym("i32"), 4096},
							},
							[]any{
								alSym("store"),
								alSym("i16"),
								[]any{alSym("i64->ptr"), alSym("e")},
								12,
								[]any{alSym("trunc"), alSym("i16"), alSym("i")},
							},
						},
						[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
					},
					[]any{
						alSym("store-rel"),
						alSym("i16"),
						[]any{alSym("i64->ptr"), alSym("st")},
						14,
						[]any{alSym("trunc"), alSym("i16"), alSym("n")},
					},
					[]any{alSym("memset"), []any{alSym("i64->ptr"), alSym("reg")}, 0, 40},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("reg")}, 0, alSym("st")},
					[]any{
						alSym("store"),
						alSym("i32"),
						[]any{alSym("i64->ptr"), alSym("reg")},
						8,
						[]any{alSym("trunc"), alSym("i32"), alSym("n")},
					},
					[]any{
						alSym("store"),
						alSym("i16"),
						[]any{alSym("i64->ptr"), alSym("reg")},
						12,
						[]any{alSym("trunc"), alSym("i16"), 1},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("<"),
							[]any{
								alSym("call"),
								"rt_acr_sys_io_uring_register",
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 0},
								22,
								alSym("reg"),
								1,
							},
							0,
						},
						[]any{
							alSym("progn"),
							[]any{alSym("sys-void"), alSym("munmap"), alSym("base"), []any{alSym("shl"), alSym("n"), 12}},
							[]any{alSym("sys-void"), alSym("munmap"), alSym("st"), 2105344},
							[]any{alSym("ret"), 0},
						},
					},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4072, alSym("base")},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4080, alSym("n")},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4088, 0},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4208, 0},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4216, 0},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4064, alSym("st")},
					[]any{alSym("ret"), alSym("n")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_uring_dispose",
			[]any{[]any{alSym("r"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("sq"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 8},
					},
					[]any{
						alSym("cq"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 16},
					},
					[]any{
						alSym("es"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 24},
					},
					[]any{
						alSym("st"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4064},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("st"), 0},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("reg"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 40}}}},
						[]any{alSym("memset"), []any{alSym("i64->ptr"), alSym("reg")}, 0, 40},
						[]any{
							alSym("store"),
							alSym("i16"),
							[]any{alSym("i64->ptr"), alSym("reg")},
							12,
							[]any{alSym("trunc"), alSym("i16"), 1},
						},
						[]any{
							alSym("call"),
							"rt_acr_sys_io_uring_register",
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 0},
							23,
							alSym("reg"),
							1,
						},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4064, 0},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("es"), 0},
					[]any{
						alSym("sys-void"),
						alSym("munmap"),
						alSym("es"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 48},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("!="), alSym("cq"), 0},
						[]any{alSym("!="), alSym("cq"), alSym("sq")},
					},
					[]any{
						alSym("sys-void"),
						alSym("munmap"),
						alSym("cq"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 40},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("sq"), 0},
					[]any{
						alSym("sys-void"),
						alSym("munmap"),
						alSym("sq"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 32},
					},
				},
				[]any{
					alSym("sys-void"),
					alSym("close"),
					[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 0},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("st"), 0},
					[]any{
						alSym("progn"),
						[]any{
							alSym("sys-void"),
							alSym("munmap"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4072},
							[]any{
								alSym("shl"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 376},
								12,
							},
						},
						[]any{alSym("sys-void"), alSym("munmap"), alSym("st"), 2105344},
					},
				},
				[]any{alSym("call-void"), "rt_acr_uring_clear_queue", alSym("r")},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("m"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4096},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("m"), 0},
						[]any{alSym("sys-void"), alSym("munmap"), alSym("m"), 524288},
					},
				},
				[]any{alSym("call-void"), "rt_acr_udp_ring_dispose", alSym("r")},
				[]any{alSym("call-void"), "rt_acr_zc_abandon", alSym("r")},
				[]any{alSym("call-void"), "rt_acr_p3_stat_retire", alSym("r")},
				[]any{alSym("call-void"), "rt_acr_upb_stg_drain"},
				[]any{alSym("sys-void"), alSym("munmap"), alSym("r"), 8192},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_upb_recycle_locked",
			[]any{[]any{alSym("r"), alSym("i64")}, []any{alSym("bid"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("ring"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4064},
					},
					[]any{
						alSym("tail"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4080},
					},
					[]any{
						alSym("e"),
						alSym("i64"),
						[]any{
							alSym("+"),
							alSym("ring"),
							[]any{
								alSym("shl"),
								[]any{
									alSym("and"),
									alSym("tail"),
									[]any{
										alSym("-"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 376},
										1,
									},
								},
								4,
							},
						},
					},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), alSym("e")},
					0,
					[]any{
						alSym("+"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4072},
						[]any{alSym("shl"), alSym("bid"), 12},
					},
				},
				[]any{
					alSym("store"),
					alSym("i32"),
					[]any{alSym("i64->ptr"), alSym("e")},
					8,
					[]any{alSym("trunc"), alSym("i32"), 4096},
				},
				[]any{
					alSym("store"),
					alSym("i16"),
					[]any{alSym("i64->ptr"), alSym("e")},
					12,
					[]any{alSym("trunc"), alSym("i16"), alSym("bid")},
				},
				[]any{
					alSym("set!"),
					alSym("tail"),
					[]any{alSym("and"), []any{alSym("+"), alSym("tail"), 1}, 65535},
				},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4080, alSym("tail")},
				[]any{
					alSym("store-rel"),
					alSym("i16"),
					[]any{alSym("i64->ptr"), alSym("ring")},
					14,
					[]any{alSym("trunc"), alSym("i16"), alSym("tail")},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), alSym("r")},
					344,
					[]any{
						alSym("+"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 344},
						1,
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_upb_ent",
			[]any{[]any{alSym("r"), alSym("i64")}, []any{alSym("fd"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("ret"),
				[]any{
					alSym("+"),
					[]any{
						alSym("+"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4064},
						8192,
					},
					[]any{alSym("shl"), alSym("fd"), 5},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_upb_pinned",
			[]any{[]any{alSym("sb"), alSym("i64")}, []any{alSym("fd"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{
						alSym("=="),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 64},
						0,
					},
					[]any{alSym("u>="), alSym("fd"), 65536},
				},
				[]any{alSym("ret"), 0},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("r"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 48},
					},
				},
				[]any{alSym("if"), []any{alSym("=="), alSym("r"), 0}, []any{alSym("ret"), 0}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("call"), "rt_acr_upb_accept_state", alSym("r"), alSym("fd")}, 0},
					[]any{alSym("ret"), 1},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("!="),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4064},
						0,
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("e"), alSym("i64"), []any{alSym("call"), "rt_acr_upb_ent", alSym("r"), alSym("fd")}}},
						[]any{
							alSym("if"),
							[]any{
								alSym("!="),
								[]any{
									alSym("or"),
									[]any{
										alSym("or"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("e")}, 0},
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("e")}, 8},
									},
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("e")}, 24},
								},
								0,
							},
							[]any{alSym("ret"), 1},
						},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("idx"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4272},
						},
					},
					[]any{
						alSym("ret"),
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("!="), alSym("idx"), 0},
								[]any{
									alSym("!="),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("idx"), []any{alSym("shl"), alSym("fd"), 3}}},
										0,
									},
									0,
								},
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

// Emit the private live ACCEPT probe; no listener state is installed on its test ring.
// local
func xaAcrUpbAcceptProbeRoutines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_upb_accept_probe",
			nil,
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("impl"),
				[]any{alSym("apple"), []any{alSym("ret"), 0}},
				[]any{alSym("android"), []any{alSym("ret"), 0}},
				[]any{
					alSym("portable"),
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("r"), alSym("i64"), []any{alSym("call"), "rt_acr_uring_open", 1, 12800}},
							[]any{alSym("ok"), alSym("i64"), 0},
						},
						[]any{alSym("if"), []any{alSym("=="), alSym("r"), 0}, []any{alSym("ret"), 0}},
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("call"), "rt_acr_uring_enable_locked", alSym("r")}, 0},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("lfd"), alSym("i64"), []any{alSym("sys"), alSym("socket"), 2, 526337, 0}}},
								[]any{
									alSym("if"),
									[]any{alSym(">="), alSym("lfd"), 0},
									[]any{
										alSym("progn"),
										[]any{
											alSym("set!"),
											alSym("ok"),
											[]any{alSym("call"), "rt_acr_upb_accept_probe_connect", alSym("r"), alSym("lfd")},
										},
										[]any{alSym("call-void"), "rt_acr_uring_dispose", alSym("r")},
										[]any{alSym("sys-void"), alSym("close"), alSym("lfd")},
										[]any{alSym("ret"), alSym("ok")},
									},
								},
							},
						},
						[]any{alSym("call-void"), "rt_acr_uring_dispose", alSym("r")},
						[]any{alSym("ret"), 0},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_upb_accept_probe_connect",
			[]any{[]any{alSym("r"), alSym("i64")}, []any{alSym("lfd"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("sa"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 16}}},
					[]any{alSym("alen"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 8}}},
					[]any{alSym("ok"), alSym("i64"), 0},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), alSym("sa")},
					0,
					[]any{alSym("or"), 2, []any{alSym("shl"), 16777343, 32}},
				},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sa")}, 8, 0},
				[]any{
					alSym("store"),
					alSym("i32"),
					[]any{alSym("i64->ptr"), alSym("alen")},
					0,
					[]any{alSym("trunc"), alSym("i32"), 16},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("<"), []any{alSym("sys"), alSym("bind"), alSym("lfd"), alSym("sa"), 16}, 0},
						[]any{alSym("<"), []any{alSym("sys"), alSym("listen"), alSym("lfd"), 1}, 0},
						[]any{
							alSym("<"),
							[]any{alSym("call"), "rt_acr_sys_getsockname", alSym("lfd"), alSym("sa"), alSym("alen")},
							0,
						},
					},
					[]any{alSym("ret"), 0},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("fd"), alSym("i64"), []any{alSym("sys"), alSym("socket"), 2, 526337, 0}}},
					[]any{alSym("if"), []any{alSym("<"), alSym("fd"), 0}, []any{alSym("ret"), 0}},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("rc"),
								alSym("i64"),
								[]any{alSym("sys"), alSym("connect"), alSym("fd"), alSym("sa"), 16},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("or"), []any{alSym("=="), alSym("rc"), 0}, []any{alSym("=="), alSym("rc"), -115}},
								[]any{
									alSym("!="),
									[]any{alSym("call"), "rt_acr_uring_put_locked", alSym("r"), 13, alSym("lfd"), 1, 1},
									0,
								},
							},
							[]any{
								alSym("progn"),
								[]any{alSym("call-void"), "rt_acr_uring_submit_wait", alSym("r"), 1, 100000000},
								[]any{
									alSym("if"),
									[]any{
										alSym("!="),
										[]any{alSym("call"), "rt_acr_uring_put_locked", alSym("r"), 14, -1, 1, -2},
										0,
									},
									[]any{
										alSym("call-void"),
										"rt_acr_uring_submit_wait",
										alSym("r"),
										[]any{alSym("call"), "rt_acr_uring_pending", alSym("r")},
										0,
									},
								},
								[]any{
									alSym("set!"),
									alSym("ok"),
									[]any{alSym("call"), "rt_acr_upb_accept_probe_drain", alSym("r")},
								},
							},
						},
					},
					[]any{alSym("sys-void"), alSym("close"), alSym("fd")},
				},
				[]any{alSym("ret"), alSym("ok")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_upb_accept_probe_drain",
			[]any{[]any{alSym("r"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("head"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 96},
					},
					[]any{
						alSym("tail"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 104},
					},
					[]any{
						alSym("cq"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 112},
					},
					[]any{
						alSym("mask"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 120},
					},
					[]any{alSym("ok"), alSym("i64"), 0},
				},
				[]any{
					alSym("while"),
					[]any{alSym("=="), 1, 1},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("h"),
								alSym("i64"),
								[]any{
									alSym("zext"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("head")}, 0},
								},
							},
							[]any{
								alSym("end"),
								alSym("i64"),
								[]any{
									alSym("zext"),
									alSym("i64"),
									[]any{alSym("load-acq"), alSym("i32"), []any{alSym("i64->ptr"), alSym("tail")}, 0},
								},
							},
						},
						[]any{
							alSym("while"),
							[]any{alSym("!="), alSym("h"), alSym("end")},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("c"),
										alSym("ptr"),
										[]any{
											alSym("i64->ptr"),
											[]any{
												alSym("+"),
												alSym("cq"),
												[]any{alSym("shl"), []any{alSym("and"), alSym("h"), alSym("mask")}, 4},
											},
										},
									},
									[]any{
										alSym("fd"),
										alSym("i64"),
										[]any{alSym("sext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("c"), 8}},
									},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{alSym("=="), []any{alSym("load"), alSym("i64"), alSym("c"), 0}, 1},
										[]any{alSym(">="), alSym("fd"), 0},
									},
									[]any{
										alSym("progn"),
										[]any{
											alSym("if"),
											[]any{
												alSym("!="),
												[]any{
													alSym("and"),
													[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("c"), 12}},
													2,
												},
												0,
											},
											[]any{alSym("set!"), alSym("ok"), 1},
										},
										[]any{alSym("sys-void"), alSym("close"), alSym("fd")},
									},
								},
							},
							[]any{
								alSym("set!"),
								alSym("h"),
								[]any{alSym("and"), []any{alSym("+"), alSym("h"), 1}, 4294967295},
							},
						},
						[]any{
							alSym("store-rel"),
							alSym("i32"),
							[]any{alSym("i64->ptr"), alSym("head")},
							0,
							[]any{alSym("trunc"), alSym("i32"), alSym("h")},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), []any{alSym("call"), "rt_acr_uring_needs_enter", alSym("r")}, 0},
						[]any{alSym("ret"), alSym("ok")},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("rc"),
								alSym("i64"),
								[]any{alSym("call"), "rt_acr_uring_enter", alSym("r"), 0, 0, 1, 0, 0},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("<"), alSym("rc"), 0},
								[]any{alSym("!="), alSym("rc"), -4},
								[]any{alSym("!="), alSym("rc"), -16},
								[]any{alSym("!="), alSym("rc"), -11},
							},
							[]any{alSym("ret"), 0},
						},
					},
				},
				[]any{alSym("ret"), alSym("ok")},
			},
		},
	}
}

// Emit the listener table protected by each home shard's lock.
// local
func xaAcrUpbAcceptTableRoutines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_upb_accept_state",
			[]any{[]any{alSym("r"), alSym("i64")}, []any{alSym("fd"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("m"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4096},
					},
				},
				[]any{
					alSym("ret"),
					[]any{
						alSym("if"),
						[]any{alSym("or"), []any{alSym("=="), alSym("m"), 0}, []any{alSym("u>="), alSym("fd"), 65535}},
						0,
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("m"), []any{alSym("shl"), alSym("fd"), 3}}},
							0,
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_upb_accept_new_locked",
			[]any{
				[]any{alSym("r"), alSym("i64")},
				[]any{alSym("fd"), alSym("i64")},
				[]any{alSym("h"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("old"),
						alSym("i64"),
						[]any{alSym("call"), "rt_acr_upb_accept_state", alSym("r"), alSym("fd")},
					},
				},
				[]any{alSym("if"), []any{alSym("!="), alSym("old"), 0}, []any{alSym("ret"), alSym("old")}},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("m"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4096},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("m"), 0},
					[]any{
						alSym("progn"),
						[]any{alSym("set!"), alSym("m"), []any{alSym("sys"), alSym("mmap"), 0, 524288, 3, 34, -1, 0}},
						[]any{
							alSym("if"),
							[]any{alSym("or"), []any{alSym("<="), alSym("m"), 0}, []any{alSym("u>"), alSym("m"), -4096}},
							[]any{
								alSym("progn"),
								[]any{
									alSym("store"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), alSym("r")},
									4192,
									[]any{
										alSym("+"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4192},
										1,
									},
								},
								[]any{alSym("ret"), 0},
							},
						},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4096, alSym("m")},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("a"), alSym("i64"), []any{alSym("sys"), alSym("mmap"), 0, 266240, 3, 34, -1, 0}},
						[]any{
							alSym("head"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4104},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("or"), []any{alSym("<="), alSym("a"), 0}, []any{alSym("u>"), alSym("a"), -4096}},
						[]any{
							alSym("progn"),
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), alSym("r")},
								4192,
								[]any{
									alSym("+"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4192},
									1,
								},
							},
							[]any{alSym("ret"), 0},
						},
					},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("a")}, 0, alSym("head")},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("head"), 0},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("head")}, 8, alSym("a")},
					},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("a")}, 16, alSym("fd")},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("a")}, 56, alSym("h")},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4104, alSym("a")},
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("m"), []any{alSym("shl"), alSym("fd"), 3}}},
						0,
						alSym("a"),
					},
					[]any{alSym("ret"), alSym("a")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_upb_accept_pop_locked",
			[]any{[]any{alSym("r"), alSym("i64")}, []any{alSym("a"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("head"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("a")}, 40},
					},
					[]any{
						alSym("end"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("a")}, 48},
					},
				},
				[]any{alSym("if"), []any{alSym("=="), alSym("head"), alSym("end")}, []any{alSym("ret"), -1}},
				[]any{
					alSym("if"),
					[]any{alSym("=="), []any{alSym("+"), alSym("head"), 1}, alSym("end")},
					[]any{
						alSym("progn"),
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("a")}, 40, 0},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("a")}, 48, 0},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), alSym("a")},
						40,
						[]any{alSym("+"), alSym("head"), 1},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("r"), 0},
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), alSym("r")},
						4176,
						[]any{
							alSym("-"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4176},
							1,
						},
					},
				},
				[]any{
					alSym("ret"),
					[]any{
						alSym("zext"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i32"),
							[]any{
								alSym("i64->ptr"),
								[]any{alSym("+"), alSym("a"), []any{alSym("shl"), []any{alSym("and"), alSym("head"), 65535}, 2}},
							},
							64,
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_upb_accept_push_locked",
			[]any{
				[]any{alSym("r"), alSym("i64")},
				[]any{alSym("a"), alSym("i64")},
				[]any{alSym("fd"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("head"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("a")}, 40},
					},
					[]any{
						alSym("tail"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("a")}, 48},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym(">="), []any{alSym("-"), alSym("tail"), alSym("head")}, 65536},
					[]any{
						alSym("progn"),
						[]any{alSym("sys-void"), alSym("close"), alSym("fd")},
						[]any{alSym("ret")},
					},
				},
				[]any{
					alSym("store"),
					alSym("i32"),
					[]any{
						alSym("i64->ptr"),
						[]any{alSym("+"), alSym("a"), []any{alSym("shl"), []any{alSym("and"), alSym("tail"), 65535}, 2}},
					},
					64,
					[]any{alSym("trunc"), alSym("i32"), alSym("fd")},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), alSym("a")},
					48,
					[]any{alSym("+"), alSym("tail"), 1},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("r"), 0},
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), alSym("r")},
						4176,
						[]any{
							alSym("+"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4176},
							1,
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_upb_accept_detach_locked",
			[]any{[]any{alSym("r"), alSym("i64")}, []any{alSym("a"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("next"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("a")}, 0},
					},
					[]any{
						alSym("prev"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("a")}, 8},
					},
					[]any{
						alSym("fd"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("a")}, 16},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("prev"), 0},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4104, alSym("next")},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("prev")}, 0, alSym("next")},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("next"), 0},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("next")}, 8, alSym("prev")},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{
						alSym("i64->ptr"),
						[]any{
							alSym("+"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4096},
							[]any{alSym("shl"), alSym("fd"), 3},
						},
					},
					0,
					0,
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_upb_accept_clear_locked",
			[]any{[]any{alSym("r"), alSym("i64")}, []any{alSym("a"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("while"),
				[]any{alSym("=="), 1, 1},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("cfd"),
							alSym("i64"),
							[]any{alSym("call"), "rt_acr_upb_accept_pop_locked", alSym("r"), alSym("a")},
						},
					},
					[]any{alSym("if"), []any{alSym("<"), alSym("cfd"), 0}, []any{alSym("ret")}},
					[]any{alSym("sys-void"), alSym("close"), alSym("cfd")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_upb_accept_drop_locked",
			[]any{
				[]any{alSym("sb"), alSym("i64")},
				[]any{alSym("r"), alSym("i64")},
				[]any{alSym("a"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("call-void"), "rt_acr_upb_accept_detach_locked", alSym("r"), alSym("a")},
			[]any{alSym("call-void"), "rt_acr_upb_accept_clear_locked", alSym("r"), alSym("a")},
			[]any{
				alSym("if"),
				[]any{
					alSym("=="),
					[]any{
						alSym("and"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("a")}, 32},
						8,
					},
					0,
				},
				[]any{alSym("sys-void"), alSym("munmap"), alSym("a"), 266240},
				[]any{
					alSym("progn"),
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), alSym("a")},
						0,
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 56},
					},
					[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 56, alSym("a")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_upb_accept_release",
			[]any{[]any{alSym("sb"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{
						alSym("=="),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 64},
						0,
					},
					[]any{
						alSym("=="),
						[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 56},
						0,
					},
				},
				[]any{alSym("ret")},
			},
			[]any{alSym("call-void"), "rt_spin_lock", alSym("sb")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("a"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 56},
					},
				},
				[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 56, 0},
				[]any{alSym("call-void"), "rt_spin_unlock", alSym("sb")},
				[]any{
					alSym("while"),
					[]any{alSym("!="), alSym("a"), 0},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("next"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("a")}, 0},
							},
							[]any{
								alSym("h"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("a")}, 56},
							},
						},
						[]any{alSym("sys-void"), alSym("munmap"), alSym("a"), 266240},
						[]any{alSym("call-void"), "rt_acr_tcp_fd_put", alSym("h")},
						[]any{alSym("set!"), alSym("a"), alSym("next")},
					},
				},
			},
		},
	}
}

// Emit listener token publication and CQE delivery. A waiter owns a raw fd only after unlinking.
// local
func xaAcrUpbAcceptCqeRoutines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_upb_accept_arm_locked",
			[]any{
				[]any{alSym("sb"), alSym("i64")},
				[]any{alSym("r"), alSym("i64")},
				[]any{alSym("a"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{
					alSym("!="),
					[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("a")}, 24},
					0,
				},
				[]any{alSym("ret"), 1},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("!="),
					[]any{
						alSym("and"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("a")}, 32},
						2,
					},
					0,
				},
				[]any{alSym("ret"), 0},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("id"),
						alSym("i64"),
						[]any{
							alSym("or"),
							65536,
							[]any{
								alSym("call"),
								"rt_acr_upb_token_locked",
								alSym("r"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("a")}, 16},
								0,
							},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("=="), alSym("id"), 65536},
						[]any{
							alSym("=="),
							[]any{alSym("call"), "rt_acr_uring_enqueue_locked", alSym("r"), alSym("id"), 0},
							0,
						},
					},
					[]any{alSym("ret"), 0},
				},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("a")}, 24, alSym("id")},
				[]any{
					alSym("if"),
					[]any{alSym("=="), []any{alSym("call"), "rt_acr_uring_local_p", alSym("sb")}, 0},
					[]any{alSym("call-void"), "rt_acr_uring_kick", alSym("sb")},
				},
				[]any{alSym("ret"), 1},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_upb_accept_sqe_locked",
			[]any{[]any{alSym("r"), alSym("i64")}, []any{alSym("id"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("fd"),
						alSym("i64"),
						[]any{alSym("-"), []any{alSym("and"), alSym("id"), 131071}, 65537},
					},
					[]any{
						alSym("a"),
						alSym("i64"),
						[]any{alSym("call"), "rt_acr_upb_accept_state", alSym("r"), alSym("fd")},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("=="), alSym("a"), 0},
						[]any{
							alSym("!="),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("a")}, 24},
							alSym("id"),
						},
						[]any{
							alSym("!="),
							[]any{
								alSym("and"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("a")}, 32},
								2,
							},
							0,
						},
					},
					[]any{alSym("ret"), 1},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("mode"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4232},
						},
						[]any{
							alSym("f"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("a")}, 32},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("=="),
							[]any{
								alSym("call"),
								"rt_acr_uring_put_locked",
								alSym("r"),
								13,
								alSym("fd"),
								[]any{alSym("if"), []any{alSym("=="), alSym("mode"), 0}, 1, 0},
								alSym("id"),
							},
							0,
						},
						[]any{alSym("ret"), 0},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("mode"), 0},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4232, 0},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), []any{alSym("and"), alSym("f"), 4}, 0},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), alSym("r")},
							4144,
							[]any{
								alSym("+"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4144},
								1,
							},
						},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), alSym("a")},
						32,
						[]any{alSym("or"), alSym("f"), []any{alSym("if"), []any{alSym("=="), alSym("mode"), 2}, 69, 5}},
					},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), alSym("r")},
					4120,
					[]any{
						alSym("+"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4120},
						1,
					},
				},
				[]any{alSym("ret"), 1},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_upb_accept_disarm_locked",
			[]any{
				[]any{alSym("sb"), alSym("i64")},
				[]any{alSym("r"), alSym("i64")},
				[]any{alSym("a"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("id"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("a")}, 24},
					},
					[]any{
						alSym("f"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("a")}, 32},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("=="), alSym("id"), 0},
						[]any{alSym("!="), []any{alSym("and"), alSym("f"), 18}, 0},
					},
					[]any{alSym("ret")},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), []any{alSym("and"), alSym("f"), 1}, 0},
					[]any{
						alSym("progn"),
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("a")}, 24, 0},
						[]any{alSym("ret")},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("!="),
						[]any{alSym("call"), "rt_acr_uring_cancel_token_locked", alSym("r"), alSym("id")},
						0,
					},
					[]any{
						alSym("progn"),
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), alSym("a")},
							32,
							[]any{alSym("or"), alSym("f"), 16},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), alSym("r")},
							4152,
							[]any{
								alSym("+"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4152},
								1,
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), []any{alSym("call"), "rt_acr_uring_local_p", alSym("sb")}, 0},
							[]any{alSym("call-void"), "rt_acr_uring_kick", alSym("sb")},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_upb_accept_has_waiter",
			[]any{[]any{alSym("fd"), alSym("i64")}, []any{alSym("backend"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("w"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("call"), "rt_acr_reactor_fdwt_ptr", alSym("fd")}},
							0,
						},
					},
				},
				[]any{
					alSym("while"),
					[]any{alSym("!="), alSym("w"), 0},
					[]any{
						alSym("if"),
						[]any{
							alSym("=="),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 112},
							alSym("backend"),
						},
						[]any{alSym("ret"), 1},
					},
					[]any{
						alSym("set!"),
						alSym("w"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 120},
					},
				},
			},
			[]any{alSym("ret"), 0},
		},
		[]any{
			alSym("routine"),
			"rt_acr_upb_accept_idle_locked",
			[]any{[]any{alSym("sb"), alSym("i64")}, []any{alSym("r"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{
					alSym("=="),
					[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4200},
					0,
				},
				[]any{alSym("ret")},
			},
			[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4200, 0},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("a"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4104},
					},
				},
				[]any{
					alSym("while"),
					[]any{alSym("!="), alSym("a"), 0},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{
								alSym("!="),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("a")}, 24},
								0,
							},
							[]any{
								alSym("=="),
								[]any{
									alSym("call"),
									"rt_acr_upb_accept_has_waiter",
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("a")}, 16},
									6,
								},
								0,
							},
						},
						[]any{
							alSym("call-void"),
							"rt_acr_upb_accept_disarm_locked",
							alSym("sb"),
							alSym("r"),
							alSym("a"),
						},
					},
					[]any{
						alSym("set!"),
						alSym("a"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("a")}, 0},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_upb_accept_deliver_locked",
			[]any{
				[]any{alSym("sb"), alSym("i64")},
				[]any{alSym("fd"), alSym("i64")},
				[]any{alSym("res"), alSym("i64")},
				[]any{alSym("all"), alSym("i64")},
				[]any{alSym("wake0"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64"), alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("wake"), alSym("i64"), alSym("wake0")}},
				[]any{
					alSym("let-mv"),
					[]any{[]any{alSym("c0"), alSym("i64")}, []any{alSym("off"), alSym("i64")}},
					[]any{alSym("call"), "rt_acr_reactor_fd_iter", []any{alSym("+"), alSym("sb"), 24}, alSym("fd")},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("w"), alSym("i64"), alSym("c0")}},
						[]any{
							alSym("while"),
							[]any{alSym("!="), alSym("w"), 0},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("next"),
										alSym("i64"),
										[]any{
											alSym("load"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("w"), alSym("off")}},
											0,
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{
											alSym("=="),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 16},
											alSym("fd"),
										},
										[]any{
											alSym("=="),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 112},
											6,
										},
									},
									[]any{
										alSym("progn"),
										[]any{
											alSym("call-void"),
											"rt_acr_reactor_unlink_locked",
											[]any{alSym("+"), alSym("sb"), 24},
											alSym("w"),
										},
										[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 48, alSym("res")},
										[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 0, alSym("wake")},
										[]any{alSym("set!"), alSym("wake"), alSym("w")},
										[]any{alSym("if"), []any{alSym("=="), alSym("all"), 0}, []any{alSym("ret"), alSym("wake"), 1}},
									},
								},
								[]any{alSym("set!"), alSym("w"), alSym("next")},
							},
						},
					},
				},
				[]any{alSym("ret"), alSym("wake"), 0},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_upb_accept_offer_locked",
			[]any{
				[]any{alSym("sb"), alSym("i64")},
				[]any{alSym("r"), alSym("i64")},
				[]any{alSym("a"), alSym("i64")},
				[]any{alSym("cfd"), alSym("i64")},
				[]any{alSym("wake0"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let-mv"),
				[]any{[]any{alSym("wake"), alSym("i64")}, []any{alSym("taken"), alSym("i64")}},
				[]any{
					alSym("call"),
					"rt_acr_upb_accept_deliver_locked",
					alSym("sb"),
					[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("a")}, 16},
					[]any{alSym("+"), alSym("cfd"), 1},
					0,
					alSym("wake0"),
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("taken"), 0},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_acr_upb_accept_push_locked", alSym("r"), alSym("a"), alSym("cfd")},
						[]any{
							alSym("if"),
							[]any{
								alSym(">="),
								[]any{
									alSym("-"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("a")}, 48},
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("a")}, 40},
								},
								128,
							},
							[]any{
								alSym("call-void"),
								"rt_acr_upb_accept_disarm_locked",
								alSym("sb"),
								alSym("r"),
								alSym("a"),
							},
						},
					},
				},
				[]any{alSym("ret"), alSym("wake")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_upb_accept_cqe_locked",
			[]any{
				[]any{alSym("sb"), alSym("i64")},
				[]any{alSym("r"), alSym("i64")},
				[]any{alSym("id"), alSym("i64")},
				[]any{alSym("result"), alSym("i64")},
				[]any{alSym("flags"), alSym("i64")},
				[]any{alSym("wake0"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("fd"),
						alSym("i64"),
						[]any{alSym("-"), []any{alSym("and"), alSym("id"), 131071}, 65537},
					},
					[]any{
						alSym("a"),
						alSym("i64"),
						[]any{alSym("call"), "rt_acr_upb_accept_state", alSym("r"), alSym("fd")},
					},
					[]any{
						alSym("terminal"),
						alSym("i64"),
						[]any{alSym("if"), []any{alSym("=="), []any{alSym("and"), alSym("flags"), 2}, 0}, 1, 0},
					},
					[]any{alSym("wake"), alSym("i64"), alSym("wake0")},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("=="), alSym("a"), 0},
						[]any{
							alSym("!="),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("a")}, 24},
							alSym("id"),
						},
					},
					[]any{
						alSym("progn"),
						[]any{
							alSym("if"),
							[]any{alSym(">="), alSym("result"), 0},
							[]any{alSym("sys-void"), alSym("close"), alSym("result")},
						},
						[]any{alSym("ret"), alSym("wake")},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("f"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("a")}, 32},
						},
						[]any{alSym("res"), alSym("i64"), alSym("result")},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("terminal"), 0},
						[]any{
							alSym("progn"),
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("a")}, 24, 0},
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), alSym("a")},
								32,
								[]any{alSym("and"), alSym("f"), -114},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym("!="), []any{alSym("and"), alSym("f"), 64}, 0},
									[]any{alSym(">="), alSym("res"), 0},
								},
								[]any{
									alSym("progn"),
									[]any{alSym("sys-void"), alSym("close"), alSym("res")},
									[]any{alSym("set!"), alSym("res"), -24},
								},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("!="), []any{alSym("and"), alSym("f"), 2}, 0},
							[]any{alSym("=="), alSym("res"), -9},
							[]any{
								alSym("=="),
								[]any{
									alSym("call"),
									"rt_acr_tcp_fd_live_p",
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("a")}, 56},
								},
								0,
							},
						},
						[]any{
							alSym("progn"),
							[]any{
								alSym("if"),
								[]any{alSym(">="), alSym("res"), 0},
								[]any{alSym("sys-void"), alSym("close"), alSym("res")},
							},
							[]any{
								alSym("let-mv"),
								[]any{[]any{alSym("w"), alSym("i64")}, []any{alSym("_taken"), alSym("i64")}},
								[]any{
									alSym("call"),
									"rt_acr_upb_accept_deliver_locked",
									alSym("sb"),
									alSym("fd"),
									-9,
									1,
									alSym("wake"),
								},
								[]any{alSym("set!"), alSym("wake"), alSym("w")},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym("!="), alSym("terminal"), 0},
									[]any{alSym("!="), []any{alSym("and"), alSym("f"), 8}, 0},
									[]any{
										alSym("=="),
										[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 216},
										0,
									},
								},
								[]any{alSym("call-void"), "rt_acr_upb_accept_drop_locked", alSym("sb"), alSym("r"), alSym("a")},
							},
							[]any{alSym("ret"), alSym("wake")},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym(">="), alSym("res"), 0},
						[]any{
							alSym("progn"),
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), alSym("r")},
								4128,
								[]any{
									alSym("+"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4128},
									1,
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("terminal"), 0},
								[]any{
									alSym("store"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), alSym("r")},
									4224,
									[]any{
										alSym("+"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4224},
										1,
									},
								},
							},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 272, 1},
							[]any{
								alSym("if"),
								[]any{alSym("u>="), alSym("res"), 1048576},
								[]any{alSym("sys-void"), alSym("close"), alSym("res")},
								[]any{
									alSym("set!"),
									alSym("wake"),
									[]any{
										alSym("call"),
										"rt_acr_upb_accept_offer_locked",
										alSym("sb"),
										alSym("r"),
										alSym("a"),
										alSym("res"),
										alSym("wake"),
									},
								},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym("!="), alSym("terminal"), 0},
							[]any{
								alSym("=="),
								[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 216},
								0,
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym(">="), alSym("res"), 0},
								[]any{alSym("=="), alSym("res"), -11},
								[]any{alSym("=="), alSym("res"), -103},
								[]any{alSym("=="), alSym("res"), -4},
								[]any{alSym("=="), alSym("res"), -125},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("or"),
									[]any{alSym("!="), []any{alSym("call"), "rt_acr_upb_accept_has_waiter", alSym("fd"), 6}, 0},
									[]any{
										alSym("and"),
										[]any{alSym("!="), []any{alSym("and"), alSym("f"), 32}, 0},
										[]any{
											alSym("<"),
											[]any{
												alSym("-"),
												[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("a")}, 48},
												[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("a")}, 40},
											},
											64,
										},
									},
								},
								[]any{alSym("call"), "rt_acr_upb_accept_arm_locked", alSym("sb"), alSym("r"), alSym("a")},
							},
							[]any{
								alSym("let-mv"),
								[]any{[]any{alSym("w"), alSym("i64")}, []any{alSym("_taken"), alSym("i64")}},
								[]any{
									alSym("call"),
									"rt_acr_upb_accept_deliver_locked",
									alSym("sb"),
									alSym("fd"),
									alSym("res"),
									0,
									alSym("wake"),
								},
								[]any{
									alSym("let-mv"),
									[]any{[]any{alSym("retry"), alSym("i64")}, []any{alSym("_taken"), alSym("i64")}},
									[]any{
										alSym("call"),
										"rt_acr_upb_accept_deliver_locked",
										alSym("sb"),
										alSym("fd"),
										-1000,
										1,
										alSym("w"),
									},
									[]any{alSym("set!"), alSym("wake"), alSym("retry")},
								},
							},
						},
					},
				},
				[]any{alSym("ret"), alSym("wake")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_upb_accept_stat_locked",
			[]any{[]any{alSym("r"), alSym("i64")}, []any{alSym("which"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("off"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{alSym("<"), alSym("which"), 32},
							[]any{alSym("+"), 4120, []any{alSym("shl"), []any{alSym("-"), alSym("which"), 27}, 3}},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("which"), 32},
								4176,
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("which"), 33},
									4192,
									[]any{alSym("+"), 4160, []any{alSym("shl"), []any{alSym("-"), alSym("which"), 34}, 3}},
								},
							},
						},
					},
				},
				[]any{
					alSym("ret"),
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("which"), 38},
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4224},
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, alSym("off")},
					},
				},
			},
		},
	}
}

// Emit listener registration and the accept entry point, both using the handle's existing borrow.
// local
func xaAcrUpbAcceptActorRoutines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_upb_accept_kind",
			[]any{[]any{alSym("h"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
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
				},
				[]any{
					alSym("ret"),
					[]any{
						alSym("if"),
						[]any{
							alSym("=="),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{
									alSym("i64->ptr"),
									[]any{
										alSym("+"),
										alSym("tbl"),
										[]any{alSym("shl"), []any{alSym("and"), alSym("h"), 1048575}, 6},
									},
								},
								24,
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
			"rt_acr_upb_accept_ring_locked",
			[]any{[]any{alSym("sb"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{
					alSym("=="),
					[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 64},
					0,
				},
				[]any{alSym("ret"), 0},
			},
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
					alSym("ret"),
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym("!="), alSym("r"), 0},
							[]any{
								alSym("!="),
								[]any{
									alSym("and"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 240},
									8192,
								},
								0,
							},
						},
						alSym("r"),
						0,
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_upb_accept",
			[]any{
				[]any{alSym("h"), alSym("i64")},
				[]any{alSym("fd"), alSym("i64")},
				[]any{alSym("tmo"), alSym("i64")},
				[]any{alSym("dp"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("u>="), alSym("fd"), 65535},
					[]any{alSym("=="), []any{alSym("call"), "rt_acr_upb_accept_kind", alSym("h")}, 0},
				},
				[]any{alSym("ret"), -1000},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("and"),
					[]any{alSym("!="), alSym("tmo"), 0},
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
					[]any{
						alSym("!="),
						[]any{
							alSym("call"),
							"rt_acr_parse_env_u64",
							[]any{alSym("val->i64"), []any{alSym("data"), "acr_d_env_uring"}},
							19,
							0,
							0,
							1,
						},
						0,
					},
				},
				[]any{alSym("call-void"), "rt_acr_reactor_ensure"},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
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
					[]any{
						alSym("=="),
						[]any{
							alSym("load-acq"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_uring_accept_ok"}},
							0,
						},
						0,
					},
				},
				[]any{alSym("ret"), -1000},
			},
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
						alSym("slot"),
						alSym("i64"),
						[]any{
							alSym("+"),
							alSym("tbl"),
							[]any{alSym("shl"), []any{alSym("and"), alSym("h"), 1048575}, 6},
						},
					},
				},
				[]any{
					alSym("while"),
					[]any{alSym("=="), 1, 1},
					[]any{
						alSym("if"),
						[]any{
							alSym("!="),
							[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("slot")}, 32},
							0,
						},
						[]any{alSym("ret"), -1000},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("sb"),
								alSym("i64"),
								[]any{alSym("call"), "rt_acr_reactor_lock_route", alSym("fd"), 1},
							},
							[]any{
								alSym("r"),
								alSym("i64"),
								[]any{alSym("call"), "rt_acr_upb_accept_ring_locked", alSym("sb")},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), []any{alSym("call"), "rt_acr_tcp_fd_live_p", alSym("h")}, 0},
							[]any{
								alSym("progn"),
								[]any{alSym("call-void"), "rt_spin_unlock", alSym("sb")},
								[]any{alSym("ret"), -9},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("=="), alSym("r"), 0},
								[]any{
									alSym("!="),
									[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("slot")}, 32},
									0,
								},
							},
							[]any{
								alSym("progn"),
								[]any{alSym("call-void"), "rt_spin_unlock", alSym("sb")},
								[]any{alSym("ret"), -1000},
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
										"rt_acr_upb_accept_wait_locked",
										alSym("sb"),
										alSym("r"),
										alSym("h"),
										alSym("fd"),
										alSym("tmo"),
										alSym("dp"),
									},
								},
							},
							[]any{alSym("if"), []any{alSym("!="), alSym("rc"), -1001}, []any{alSym("ret"), alSym("rc")}},
						},
					},
				},
			},
			[]any{alSym("ret"), -1000},
		},
		[]any{
			alSym("routine"),
			"rt_acr_upb_accept_resume_locked",
			[]any{
				[]any{alSym("sb"), alSym("i64")},
				[]any{alSym("r"), alSym("i64")},
				[]any{alSym("a"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("f"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("a")}, 32},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("=="),
						[]any{
							alSym("-"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("a")}, 48},
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("a")}, 40},
						},
						63,
					},
					[]any{
						alSym("progn"),
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("and"), alSym("f"), 16}, 0},
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), alSym("a")},
								32,
								[]any{alSym("or"), alSym("f"), 32},
							},
							[]any{alSym("call"), "rt_acr_upb_accept_arm_locked", alSym("sb"), alSym("r"), alSym("a")},
						},
						[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4200, 1},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_upb_accept_wait_locked",
			[]any{
				[]any{alSym("sb"), alSym("i64")},
				[]any{alSym("r"), alSym("i64")},
				[]any{alSym("h"), alSym("i64")},
				[]any{alSym("fd"), alSym("i64")},
				[]any{alSym("tmo"), alSym("i64")},
				[]any{alSym("dp"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("a"),
						alSym("i64"),
						[]any{alSym("call"), "rt_acr_upb_accept_state", alSym("r"), alSym("fd")},
					},
					[]any{
						alSym("act"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("tc-load"), alSym("base")}, 122888}},
							0,
						},
					},
					[]any{alSym("cfd"), alSym("i64"), -1},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("!="), alSym("act"), 0},
						[]any{
							alSym("=="),
							[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("act")}, 192},
							2,
						},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_spin_unlock", alSym("sb")},
						[]any{alSym("ret"), -4},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("a"), 0},
					[]any{
						alSym("progn"),
						[]any{
							alSym("set!"),
							alSym("cfd"),
							[]any{alSym("call"), "rt_acr_upb_accept_pop_locked", alSym("r"), alSym("a")},
						},
						[]any{
							alSym("if"),
							[]any{alSym(">="), alSym("cfd"), 0},
							[]any{
								alSym("progn"),
								[]any{
									alSym("store"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), alSym("r")},
									4136,
									[]any{
										alSym("+"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4136},
										1,
									},
								},
								[]any{
									alSym("call-void"),
									"rt_acr_upb_accept_resume_locked",
									alSym("sb"),
									alSym("r"),
									alSym("a"),
								},
							},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("<"), alSym("cfd"), 0},
					[]any{
						alSym("progn"),
						[]any{
							alSym("set!"),
							alSym("cfd"),
							[]any{alSym("sys"), alSym("accept4"), alSym("fd"), 0, 0, 526336},
						},
						[]any{
							alSym("while"),
							[]any{alSym("=="), alSym("cfd"), -4},
							[]any{
								alSym("set!"),
								alSym("cfd"),
								[]any{alSym("sys"), alSym("accept4"), alSym("fd"), 0, 0, 526336},
							},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("or"), []any{alSym("!="), alSym("cfd"), -11}, []any{alSym("=="), alSym("tmo"), 0}},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_spin_unlock", alSym("sb")},
						[]any{alSym("if"), []any{alSym("<"), alSym("cfd"), 0}, []any{alSym("ret"), alSym("cfd")}},
						[]any{
							alSym("tailcall"),
							"rt_acr_upb_accept_result",
							alSym("act"),
							alSym("h"),
							alSym("fd"),
							[]any{alSym("+"), alSym("cfd"), 1},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("=="), alSym("a"), 0},
						[]any{
							alSym("or"),
							[]any{
								alSym("!="),
								[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 216},
								0,
							},
							[]any{alSym("!="), []any{alSym("call"), "rt_acr_upb_accept_has_waiter", alSym("fd"), 0}, 0},
							[]any{alSym("!="), []any{alSym("call"), "rt_acr_upb_accept_has_waiter", alSym("fd"), 2}, 0},
						},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_spin_unlock", alSym("sb")},
						[]any{alSym("ret"), -1000},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("a"), 0},
					[]any{
						alSym("set!"),
						alSym("a"),
						[]any{alSym("call"), "rt_acr_upb_accept_new_locked", alSym("r"), alSym("fd"), alSym("h")},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("=="), alSym("a"), 0},
						[]any{
							alSym("and"),
							[]any{
								alSym("=="),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("a")}, 24},
								0,
							},
							[]any{
								alSym("!="),
								[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 216},
								0,
							},
						},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_spin_unlock", alSym("sb")},
						[]any{alSym("ret"), -1000},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("w"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 208}}},
						[]any{alSym("dl"), alSym("i64"), 0},
					},
					[]any{
						alSym("if"),
						[]any{alSym(">"), alSym("tmo"), 0},
						[]any{
							alSym("let-mv"),
							[]any{[]any{alSym("deadline"), alSym("i64")}, []any{alSym("end"), alSym("i64")}},
							[]any{
								alSym("call"),
								"rt_acr_net_wait_dl",
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("dp")}, 0},
								alSym("tmo"),
							},
							[]any{
								alSym("if"),
								[]any{alSym("<"), alSym("end"), 0},
								[]any{
									alSym("progn"),
									[]any{alSym("call-void"), "rt_spin_unlock", alSym("sb")},
									[]any{alSym("ret"), -11},
								},
							},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("dp")}, 0, alSym("deadline")},
							[]any{alSym("set!"), alSym("dl"), alSym("end")},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("=="),
							[]any{alSym("call"), "rt_acr_upb_accept_arm_locked", alSym("sb"), alSym("r"), alSym("a")},
							0,
						},
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_spin_unlock", alSym("sb")},
							[]any{alSym("ret"), -1000},
						},
					},
					[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4200, 1},
					[]any{
						alSym("call-void"),
						"rt_acr_upb_fill",
						alSym("w"),
						alSym("fd"),
						alSym("h"),
						13,
						0,
						alSym("dl"),
					},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 112, 6},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("rc"),
								alSym("i64"),
								[]any{alSym("call"), "rt_acr_upb_park", alSym("sb"), alSym("w"), 0},
							},
						},
						[]any{alSym("if"), []any{alSym("=="), alSym("rc"), -1000}, []any{alSym("ret"), -1001}},
						[]any{
							alSym("tailcall"),
							"rt_acr_upb_accept_result",
							alSym("act"),
							alSym("h"),
							alSym("fd"),
							alSym("rc"),
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_upb_accept_result",
			[]any{
				[]any{alSym("act"), alSym("i64")},
				[]any{alSym("h"), alSym("i64")},
				[]any{alSym("lfd"), alSym("i64")},
				[]any{alSym("rc"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("<="), alSym("rc"), 0},
				[]any{alSym("ret"), []any{alSym("if"), []any{alSym("=="), alSym("rc"), 0}, -11, alSym("rc")}},
			},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("fd"), alSym("i64"), []any{alSym("-"), alSym("rc"), 1}}},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("=="), alSym("act"), 0},
						[]any{
							alSym("!="),
							[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("act")}, 192},
							2,
						},
					},
					[]any{alSym("ret"), alSym("fd")},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("sb"), alSym("i64"), []any{alSym("call"), "rt_acr_reactor_lock_home", alSym("lfd")}},
						[]any{
							alSym("r"),
							alSym("i64"),
							[]any{alSym("call"), "rt_acr_upb_accept_ring_locked", alSym("sb")},
						},
						[]any{
							alSym("a"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("r"), 0},
								0,
								[]any{alSym("call"), "rt_acr_upb_accept_state", alSym("r"), alSym("lfd")},
							},
						},
						[]any{alSym("wake"), alSym("i64"), 0},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym("u<"), alSym("fd"), 1048576},
							[]any{alSym("=="), []any{alSym("call"), "rt_acr_tcp_fd_live_p", alSym("h")}, 1},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("call"), "rt_acr_upb_accept_saved", alSym("h"), alSym("fd")}, -1},
							[]any{alSym("set!"), alSym("fd"), -1},
							[]any{
								alSym("progn"),
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{alSym("=="), alSym("a"), 0},
										[]any{alSym("!="), alSym("r"), 0},
										[]any{
											alSym("=="),
											[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 216},
											0,
										},
										[]any{alSym("=="), []any{alSym("call"), "rt_acr_upb_accept_has_waiter", alSym("lfd"), 0}, 0},
										[]any{alSym("=="), []any{alSym("call"), "rt_acr_upb_accept_has_waiter", alSym("lfd"), 2}, 0},
									},
									[]any{
										alSym("set!"),
										alSym("a"),
										[]any{alSym("call"), "rt_acr_upb_accept_new_locked", alSym("r"), alSym("lfd"), alSym("h")},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("a"), 0},
									[]any{
										alSym("progn"),
										[]any{
											alSym("set!"),
											alSym("wake"),
											[]any{
												alSym("call"),
												"rt_acr_upb_accept_offer_locked",
												alSym("sb"),
												alSym("r"),
												alSym("a"),
												alSym("fd"),
												0,
											},
										},
										[]any{alSym("set!"), alSym("fd"), -1},
									},
								},
							},
						},
					},
					[]any{alSym("call-void"), "rt_acr_upb_unlock_wake", alSym("sb"), alSym("wake")},
					[]any{
						alSym("if"),
						[]any{alSym(">="), alSym("fd"), 0},
						[]any{alSym("sys-void"), alSym("close"), alSym("fd")},
					},
				},
				[]any{alSym("ret"), -4},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_upb_accept_saved",
			[]any{[]any{alSym("h"), alSym("i64")}, []any{alSym("fd"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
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
							[]any{alSym("shl"), []any{alSym("and"), alSym("h"), 1048575}, 6},
						},
					},
					[]any{alSym("out"), alSym("i64"), -1},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("=="),
						[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ep")}, 32},
						0,
					},
					[]any{alSym("ret"), -1},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("lk"), alSym("i64"), []any{alSym("call"), "rt_acr_tcp_fd_lock_ptr", alSym("h")}}},
					[]any{alSym("call-void"), "rt_spin_lock", alSym("lk")},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("a"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ep")}, 32},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("!="), alSym("a"), 0},
								[]any{alSym("!="), []any{alSym("call"), "rt_acr_tcp_fd_slot_locked", alSym("h")}, 0},
								[]any{
									alSym("=="),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ep")}, 24},
									0,
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("<"), alSym("fd"), 0},
								[]any{
									alSym("progn"),
									[]any{
										alSym("set!"),
										alSym("out"),
										[]any{alSym("call"), "rt_acr_upb_accept_pop_locked", 0, alSym("a")},
									},
									[]any{
										alSym("if"),
										[]any{alSym("<"), alSym("out"), 0},
										[]any{
											alSym("progn"),
											[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ep")}, 32, 0},
											[]any{alSym("sys-void"), alSym("munmap"), alSym("a"), 266240},
										},
									},
								},
								[]any{
									alSym("progn"),
									[]any{alSym("call-void"), "rt_acr_upb_accept_push_locked", 0, alSym("a"), alSym("fd")},
									[]any{alSym("set!"), alSym("out"), alSym("fd")},
								},
							},
						},
					},
					[]any{alSym("call-void"), "rt_spin_unlock", alSym("lk")},
				},
				[]any{alSym("ret"), alSym("out")},
			},
		},
	}
}

// Emit strict listener cancellation and retirement. Only terminal CQEs release active tokens.
// local
func xaAcrUpbAcceptCloseRoutines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_upb_accept_close",
			[]any{[]any{alSym("h"), alSym("i64")}, []any{alSym("fd"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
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
					[]any{
						alSym("=="),
						[]any{
							alSym("load-acq"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_uring_accept_ok"}},
							0,
						},
						0,
					},
					[]any{alSym("=="), []any{alSym("call"), "rt_acr_upb_accept_kind", alSym("h")}, 0},
				},
				[]any{alSym("ret"), 0},
			},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("sb"), alSym("i64"), []any{alSym("call"), "rt_acr_reactor_lock_home", alSym("fd")}}},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("r"),
							alSym("i64"),
							[]any{alSym("call"), "rt_acr_upb_accept_ring_locked", alSym("sb")},
						},
						[]any{
							alSym("a"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("r"), 0},
								0,
								[]any{alSym("call"), "rt_acr_upb_accept_state", alSym("r"), alSym("fd")},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("a"), 0},
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_spin_unlock", alSym("sb")},
							[]any{alSym("ret"), 0},
						},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("bits"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("a")}, 32},
							},
							[]any{
								alSym("id"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("a")}, 24},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("=="), alSym("id"), 0},
								[]any{alSym("=="), []any{alSym("and"), alSym("bits"), 1}, 0},
							},
							[]any{
								alSym("progn"),
								[]any{alSym("call-void"), "rt_acr_upb_accept_drop_locked", alSym("sb"), alSym("r"), alSym("a")},
								[]any{alSym("call-void"), "rt_spin_unlock", alSym("sb")},
								[]any{alSym("ret"), 0},
							},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), alSym("a")},
							32,
							[]any{alSym("or"), alSym("bits"), 2},
						},
						[]any{alSym("call-void"), "rt_acr_upb_accept_clear_locked", alSym("r"), alSym("a")},
						[]any{
							alSym("if"),
							[]any{alSym("=="), []any{alSym("and"), alSym("bits"), 16}, 0},
							[]any{
								alSym("progn"),
								[]any{
									alSym("store"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), alSym("r")},
									4152,
									[]any{
										alSym("+"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4152},
										1,
									},
								},
								[]any{alSym("call"), "rt_acr_uring_cancel_token_locked", alSym("r"), alSym("id")},
							},
						},
					},
					[]any{alSym("call-void"), "rt_spin_unlock", alSym("sb")},
				},
				[]any{alSym("call-void"), "rt_acr_uring_close_sync", alSym("sb"), 0, 1},
				[]any{alSym("tailcall"), "rt_acr_upb_accept_await", alSym("sb"), alSym("fd")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_upb_accept_await",
			[]any{[]any{alSym("sb"), alSym("i64")}, []any{alSym("fd"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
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
					[]any{alSym("ts"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 16}}},
					[]any{alSym("tries"), alSym("i64"), 0},
				},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ts")}, 0, 0},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ts")}, 8, 20000},
				[]any{
					alSym("while"),
					[]any{alSym("=="), 1, 1},
					[]any{alSym("call-void"), "rt_spin_lock", alSym("sb")},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("r"),
								alSym("i64"),
								[]any{alSym("call"), "rt_acr_upb_accept_ring_locked", alSym("sb")},
							},
							[]any{
								alSym("a"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("r"), 0},
									0,
									[]any{alSym("call"), "rt_acr_upb_accept_state", alSym("r"), alSym("fd")},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("=="), alSym("a"), 0},
								[]any{
									alSym("=="),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("a")}, 24},
									0,
								},
							},
							[]any{
								alSym("progn"),
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("a"), 0},
									[]any{alSym("call-void"), "rt_acr_upb_accept_drop_locked", alSym("sb"), alSym("r"), alSym("a")},
								},
								[]any{alSym("call-void"), "rt_spin_unlock", alSym("sb")},
								[]any{alSym("ret"), 0},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym(">="), alSym("tries"), 64},
							[]any{
								alSym("progn"),
								[]any{alSym("sys-void"), alSym("shutdown"), alSym("fd"), 2},
								[]any{
									alSym("store"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), alSym("a")},
									32,
									[]any{
										alSym("or"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("a")}, 32},
										8,
									},
								},
								[]any{alSym("call-void"), "rt_acr_uring_kick", alSym("sb")},
								[]any{alSym("call-void"), "rt_spin_unlock", alSym("sb")},
								[]any{alSym("ret"), 1},
							},
						},
					},
					[]any{alSym("call-void"), "rt_spin_unlock", alSym("sb")},
					[]any{
						alSym("if"),
						[]any{alSym("=="), []any{alSym("and"), alSym("tries"), 15}, 0},
						[]any{alSym("call-void"), "rt_acr_uring_kick", alSym("sb")},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("cw"), 0},
						[]any{alSym("call-void"), "rt_acr_reactor_poll_shard", alSym("cw"), 0, 0, 0, 0},
					},
					[]any{
						alSym("if"),
						[]any{alSym(">"), alSym("tries"), 8},
						[]any{alSym("sys-void"), alSym("nanosleep"), alSym("ts"), 0},
					},
					[]any{alSym("set!"), alSym("tries"), []any{alSym("+"), alSym("tries"), 1}},
				},
				[]any{alSym("ret"), 0},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_upb_accept_retire_locked",
			[]any{
				[]any{alSym("sb"), alSym("i64")},
				[]any{alSym("r"), alSym("i64")},
				[]any{alSym("wake0"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("a"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4104},
					},
					[]any{alSym("wake"), alSym("i64"), alSym("wake0")},
				},
				[]any{alSym("if"), []any{alSym("=="), alSym("a"), 0}, []any{alSym("ret"), alSym("wake")}},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("tailp"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 64},
						},
						[]any{
							alSym("headp"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 56},
						},
					},
					[]any{
						alSym("store-rel"),
						alSym("i32"),
						[]any{alSym("i64->ptr"), alSym("tailp")},
						0,
						[]any{alSym("load-acq"), alSym("i32"), []any{alSym("i64->ptr"), alSym("headp")}, 0},
					},
					[]any{
						alSym("while"),
						[]any{alSym("!="), alSym("a"), 0},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("fd"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("a")}, 16},
								},
								[]any{
									alSym("id"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("a")}, 24},
								},
								[]any{
									alSym("tail"),
									alSym("i64"),
									[]any{
										alSym("zext"),
										alSym("i64"),
										[]any{alSym("load-acq"), alSym("i32"), []any{alSym("i64->ptr"), alSym("headp")}, 0},
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym("!="), alSym("id"), 0},
									[]any{
										alSym("!="),
										[]any{
											alSym("and"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("a")}, 32},
											1,
										},
										0,
									},
								},
								[]any{
									alSym("progn"),
									[]any{
										alSym("call-void"),
										"rt_acr_uring_sqe",
										alSym("r"),
										alSym("tail"),
										14,
										-1,
										alSym("id"),
										[]any{alSym("xor"), alSym("id"), -1},
									},
									[]any{
										alSym("store-rel"),
										alSym("i32"),
										[]any{alSym("i64->ptr"), alSym("tailp")},
										0,
										[]any{alSym("trunc"), alSym("i32"), []any{alSym("+"), alSym("tail"), 1}},
									},
									[]any{
										alSym("set!"),
										alSym("wake"),
										[]any{
											alSym("call"),
											"rt_acr_upb_accept_retire_cancel_locked",
											alSym("sb"),
											alSym("r"),
											alSym("wake"),
										},
									},
									[]any{
										alSym("store-rel"),
										alSym("i32"),
										[]any{alSym("i64->ptr"), alSym("tailp")},
										0,
										[]any{alSym("load-acq"), alSym("i32"), []any{alSym("i64->ptr"), alSym("headp")}, 0},
									},
								},
							},
							[]any{
								alSym("let-mv"),
								[]any{[]any{alSym("w"), alSym("i64")}, []any{alSym("_taken"), alSym("i64")}},
								[]any{
									alSym("call"),
									"rt_acr_upb_accept_deliver_locked",
									alSym("sb"),
									alSym("fd"),
									-1000,
									1,
									alSym("wake"),
								},
								[]any{alSym("set!"), alSym("wake"), alSym("w")},
							},
						},
						[]any{
							alSym("set!"),
							alSym("a"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("a")}, 0},
						},
					},
				},
				[]any{
					alSym("set!"),
					alSym("wake"),
					[]any{
						alSym("call"),
						"rt_acr_upb_accept_drain_locked",
						alSym("sb"),
						alSym("r"),
						alSym("wake"),
						6,
					},
				},
				[]any{
					alSym("while"),
					[]any{
						alSym("!="),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4104},
						0,
					},
					[]any{
						alSym("call-void"),
						"rt_acr_upb_accept_save_locked",
						alSym("sb"),
						alSym("r"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4104},
					},
				},
				[]any{alSym("ret"), alSym("wake")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_upb_accept_save_locked",
			[]any{
				[]any{alSym("sb"), alSym("i64")},
				[]any{alSym("r"), alSym("i64")},
				[]any{alSym("a"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("h"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("a")}, 56},
					},
					[]any{alSym("lk"), alSym("i64"), []any{alSym("call"), "rt_acr_tcp_fd_lock_ptr", alSym("h")}},
				},
				[]any{alSym("call-void"), "rt_spin_lock", alSym("lk")},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("ep"), alSym("i64"), []any{alSym("call"), "rt_acr_tcp_fd_slot_locked", alSym("h")}}},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym("!="), alSym("ep"), 0},
							[]any{
								alSym("=="),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ep")}, 24},
								0,
							},
						},
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_acr_upb_accept_detach_locked", alSym("r"), alSym("a")},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("old"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ep")}, 32},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("old"), 0},
									[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ep")}, 32, alSym("a")},
									[]any{
										alSym("progn"),
										[]any{
											alSym("let"),
											[]any{
												[]any{
													alSym("fd"),
													alSym("i64"),
													[]any{alSym("call"), "rt_acr_upb_accept_pop_locked", alSym("r"), alSym("a")},
												},
											},
											[]any{
												alSym("while"),
												[]any{alSym(">="), alSym("fd"), 0},
												[]any{alSym("call-void"), "rt_acr_upb_accept_push_locked", 0, alSym("old"), alSym("fd")},
												[]any{
													alSym("set!"),
													alSym("fd"),
													[]any{alSym("call"), "rt_acr_upb_accept_pop_locked", alSym("r"), alSym("a")},
												},
											},
										},
										[]any{alSym("sys-void"), alSym("munmap"), alSym("a"), 266240},
									},
								},
							},
							[]any{alSym("call-void"), "rt_spin_unlock", alSym("lk")},
							[]any{alSym("ret")},
						},
					},
				},
				[]any{alSym("call-void"), "rt_spin_unlock", alSym("lk")},
				[]any{alSym("call-void"), "rt_acr_upb_accept_drop_locked", alSym("sb"), alSym("r"), alSym("a")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_upb_accept_retire_cancel_locked",
			[]any{
				[]any{alSym("sb"), alSym("i64")},
				[]any{alSym("r"), alSym("i64")},
				[]any{alSym("wake0"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("wake"), alSym("i64"), alSym("wake0")}},
				[]any{
					alSym("while"),
					[]any{alSym("!="), []any{alSym("call"), "rt_acr_uring_pending", alSym("r")}, 0},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("rc"),
								alSym("i64"),
								[]any{alSym("call"), "rt_acr_uring_enter", alSym("r"), 1, 0, 1, 0, 0},
							},
						},
						[]any{
							alSym("set!"),
							alSym("wake"),
							[]any{
								alSym("call"),
								"rt_acr_upb_accept_drain_locked",
								alSym("sb"),
								alSym("r"),
								alSym("wake"),
								2,
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("<"), alSym("rc"), 0},
								[]any{alSym("!="), alSym("rc"), -4},
								[]any{alSym("!="), alSym("rc"), -16},
								[]any{alSym("!="), alSym("rc"), -11},
							},
							[]any{alSym("break")},
						},
					},
				},
				[]any{alSym("ret"), alSym("wake")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_upb_accept_drain_locked",
			[]any{
				[]any{alSym("sb"), alSym("i64")},
				[]any{alSym("r"), alSym("i64")},
				[]any{alSym("wake0"), alSym("i64")},
				[]any{alSym("mask"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("wake"), alSym("i64"), alSym("wake0")}},
				[]any{
					alSym("while"),
					[]any{alSym("=="), 1, 1},
					[]any{
						alSym("while"),
						[]any{alSym("!="), []any{alSym("call"), "rt_acr_uring_cq_ready", alSym("r")}, 0},
						[]any{
							alSym("set!"),
							alSym("wake"),
							[]any{alSym("call"), "rt_acr_uring_harvest_locked", alSym("sb"), alSym("r"), alSym("wake")},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("=="),
							[]any{alSym("and"), []any{alSym("call"), "rt_acr_uring_needs_enter", alSym("r")}, alSym("mask")},
							0,
						},
						[]any{alSym("ret"), alSym("wake")},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("rc"),
								alSym("i64"),
								[]any{alSym("call"), "rt_acr_uring_enter", alSym("r"), 0, 0, 1, 0, 0},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("<"), alSym("rc"), 0},
								[]any{alSym("!="), alSym("rc"), -4},
								[]any{alSym("!="), alSym("rc"), -16},
								[]any{alSym("!="), alSym("rc"), -11},
							},
							[]any{
								alSym("progn"),
								[]any{
									alSym("while"),
									[]any{alSym("!="), []any{alSym("call"), "rt_acr_uring_cq_ready", alSym("r")}, 0},
									[]any{
										alSym("set!"),
										alSym("wake"),
										[]any{alSym("call"), "rt_acr_uring_harvest_locked", alSym("sb"), alSym("r"), alSym("wake")},
									},
								},
								[]any{alSym("ret"), alSym("wake")},
							},
						},
					},
				},
				[]any{alSym("ret"), alSym("wake")},
			},
		},
	}
}

// Emit ordinary SEND/RECV SQE staging without touching SEND_ZC ownership or test state.
// The zero-copy variant shares the same SQ layout but publishes an independent slab.
// local
func xaAcrUpbPutSqeForm(zc any) any {
	return alQuasiquote(alList(alSym("routine"), alUnquote(func() any { if alTruthy(zc) { return "rt_acr_upb_put_zc_sqe" }; return "rt_acr_upb_put_sqe" }()), alList(alList(alSym("r"), alSym("i64")), alList(alSym("id"), alSym("i64")), alList(alSym("w"), alSym("i64")), alList(alSym("ms"), alSym("i64"))), alSym("->"), alList(alSym("i64")), alList(alSym("attrs"), alSym("noguard")), alList(alSym("if"), alList(alSym("and"), alList(alSym(">="), alList(alSym("call"), "rt_acr_uring_pending", alSym("r")), alList(alSym("call"), "rt_acr_uring_batch_limit", alSym("r"))), alList(alSym("=="), alList(alSym("call"), "rt_acr_uring_flush_locked", alSym("r")), 0)), alList(alSym("ret"), 0)), alList(alSym("let*"), alList(alList(alSym("st"), alSym("ptr"), alList(alSym("i64->ptr"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("r")), 64))), alList(alSym("tail"), alSym("i64"), alList(alSym("zext"), alSym("i64"), alList(alSym("load"), alSym("i32"), alSym("st"), 0))), alList(alSym("slot"), alSym("i64"), alList(alSym("and"), alSym("tail"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("r")), 80))), alList(alSym("p"), alSym("ptr"), alList(alSym("i64->ptr"), alList(alSym("+"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("r")), 24), alList(alSym("shl"), alSym("slot"), 6))))), alUnquoteSplice(func() any { if alTruthy(zc) { return []any{[]any{alSym("call-void"), "rt_acr_zc_publish", alSym("r"), alSym("id"), alSym("w")}} }; return nil }()), alList(alSym("store"), alSym("i64"), alSym("p"), 0, alList(alSym("or"), alUnquote(func() any { if alTruthy(zc) { return 524335 }; return []any{alSym("if"), []any{alSym("!="), alSym("ms"), 0}, 204827, 26} }()), alList(alSym("shl"), alList(alSym("-"), alList(alSym("and"), alSym("id"), 131071), 1), 32))), alList(alSym("store"), alSym("i64"), alSym("p"), 8, 0), alList(alSym("store"), alSym("i64"), alSym("p"), 16, alList(alSym("if"), alList(alSym("!="), alSym("ms"), 0), 0, alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("w")), 184))), alList(alSym("store"), alSym("i64"), alSym("p"), 24, alList(alSym("if"), alList(alSym("!="), alSym("ms"), 0), 0, alList(alSym("or"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("w")), 192), alList(alSym("shl"), 16384, 32)))), alList(alSym("store"), alSym("i64"), alSym("p"), 32, alSym("id")), alList(alSym("store"), alSym("i64"), alSym("p"), 40, alSym("ms")), alList(alSym("store"), alSym("i64"), alSym("p"), 48, 0), alList(alSym("store"), alSym("i64"), alSym("p"), 56, 0), alList(alSym("store"), alSym("i32"), alList(alSym("i64->ptr"), alList(alSym("+"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("r")), 72), alList(alSym("shl"), alSym("slot"), 2))), 0, alList(alSym("trunc"), alSym("i32"), alSym("slot"))), alList(alSym("store-rel"), alSym("i32"), alSym("st"), 0, alList(alSym("trunc"), alSym("i32"), alList(alSym("+"), alSym("tail"), 1))), alList(alSym("let"), alList(alList(alSym("off"), alSym("i64"), alList(alSym("if"), alList(alSym("!="), alSym("ms"), 0), 320, 328))), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("r")), alSym("off"), alList(alSym("+"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("r")), alSym("off")), 1))), alUnquoteSplice(func() any {
		if alTruthy(zc) {
			return []any{
				[]any{
					alSym("if"),
					[]any{
						alSym("!="),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4320},
						0,
					},
					[]any{
						alSym("progn"),
						[]any{
							alSym("if"),
							[]any{
								alSym("!="),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4320},
								3,
							},
							[]any{alSym("call"), "rt_acr_uring_flush_locked", alSym("r")},
						},
						[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 216, 1},
						[]any{alSym("ret"), 0},
					},
				},
			}
		} else {
			return nil
		}
	}()), alList(alSym("ret"), 1))))
}

// Return the SQE and stash routines, including the forget hook for a closing fd.
// local
func xaAcrUpbStashRoutines() any {
	return alQuasiquote(alList(alList(alSym("routine"), "rt_acr_upb_sqe_locked", alList(alList(alSym("r"), alSym("i64")), alList(alSym("id"), alSym("i64")), alList(alSym("w"), alSym("i64"))), alSym("->"), alList(alSym("i64")), alList(alSym("attrs"), alSym("noguard")), alList(alSym("if"), alList(alSym("!="), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alSym("r")), 216), 0), alList(alSym("ret"), 0)), alList(alSym("let"), alList(alList(alSym("kind"), alSym("i64"), alList(alSym("shr"), alSym("id"), 60))), alList(alSym("if"), alList(alSym("=="), alSym("kind"), 6), alList(alSym("progn"), alList(alSym("if"), alList(alSym("!="), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("call"), "rt_acr_upb_ent", alSym("r"), alList(alSym("-"), alList(alSym("and"), alSym("id"), 131071), 1))), 0), alSym("id")), alList(alSym("ret"), 1)), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("r")), 192, alList(alSym("+"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("r")), 192), 1)), alList(alSym("tailcall"), "rt_acr_upb_put_sqe", alSym("r"), alSym("id"), alSym("w"), 1))), alList(alSym("if"), alList(alSym("=="), alSym("kind"), 4), alList(alSym("if"), alList(alSym("u>"), alList(alSym("and"), alSym("id"), 131071), 65536), alList(alSym("tailcall"), "rt_acr_upb_accept_sqe_locked", alSym("r"), alSym("id")), alList(alSym("tailcall"), "rt_acr_upb_put_sqe", alSym("r"), alSym("id"), alSym("w"), 0))), alList(alSym("if"), alList(alSym("=="), alSym("kind"), 5), alList(alSym("tailcall"), "rt_acr_udp_stage", alSym("r"), alSym("id"))), alList(alSym("tailcall"), "rt_acr_upb_put_zc_sqe", alSym("r"), alSym("id"), alSym("w"), 0))), alUnquote(xaAcrUpbPutSqeForm(nil)), alUnquote(xaAcrUpbPutSqeForm(true)), alList(alSym("routine"), "rt_acr_upb_push_locked", alList(alList(alSym("r"), alSym("i64")), alList(alSym("e"), alSym("i64")), alList(alSym("bid"), alSym("i64")), alList(alSym("n"), alSym("i64"))), alSym("->"), nil, alList(alSym("attrs"), alSym("noguard")), alList(alSym("let*"), alList(alList(alSym("meta"), alSym("i64"), alList(alSym("+"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("r")), 4064), 4096)), alList(alSym("m"), alSym("i64"), alList(alSym("+"), alSym("meta"), alList(alSym("shl"), alSym("bid"), 3))), alList(alSym("tail"), alSym("i64"), alList(alSym("zext"), alSym("i64"), alList(alSym("load"), alSym("i32"), alList(alSym("i64->ptr"), alSym("e")), 12)))), alList(alSym("store"), alSym("i32"), alList(alSym("i64->ptr"), alSym("m")), 0, alList(alSym("trunc"), alSym("i32"), 0)), alList(alSym("store"), alSym("i32"), alList(alSym("i64->ptr"), alSym("m")), 4, alList(alSym("trunc"), alSym("i32"), alSym("n"))), alList(alSym("if"), alList(alSym("!="), alSym("tail"), 0), alList(alSym("store"), alSym("i32"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("meta"), alList(alSym("shl"), alList(alSym("-"), alSym("tail"), 1), 3))), 0, alList(alSym("trunc"), alSym("i32"), alList(alSym("+"), alSym("bid"), 1))), alList(alSym("store"), alSym("i32"), alList(alSym("i64->ptr"), alSym("e")), 8, alList(alSym("trunc"), alSym("i32"), alList(alSym("+"), alSym("bid"), 1)))), alList(alSym("store"), alSym("i32"), alList(alSym("i64->ptr"), alSym("e")), 12, alList(alSym("trunc"), alSym("i32"), alList(alSym("+"), alSym("bid"), 1))))), alList(alSym("routine"), "rt_acr_upb_take_locked", alList(alList(alSym("r"), alSym("i64")), alList(alSym("e"), alSym("i64")), alList(alSym("dst"), alSym("i64")), alList(alSym("max"), alSym("i64"))), alSym("->"), alList(alSym("i64")), alList(alSym("attrs"), alSym("noguard")), alList(alSym("let"), alList(alList(alSym("got"), alSym("i64"), 0), alList(alSym("meta"), alSym("i64"), alList(alSym("+"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("r")), 4064), 4096)), alList(alSym("base"), alSym("i64"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("r")), 4072))), alList(alSym("while"), alList(alSym("and"), alList(alSym("<"), alSym("got"), alSym("max")), alList(alSym("!="), alList(alSym("load"), alSym("i32"), alList(alSym("i64->ptr"), alSym("e")), 8), alList(alSym("trunc"), alSym("i32"), 0))), alList(alSym("let*"), alList(alList(alSym("bid"), alSym("i64"), alList(alSym("-"), alList(alSym("zext"), alSym("i64"), alList(alSym("load"), alSym("i32"), alList(alSym("i64->ptr"), alSym("e")), 8)), 1)), alList(alSym("m"), alSym("i64"), alList(alSym("+"), alSym("meta"), alList(alSym("shl"), alSym("bid"), 3))), alList(alSym("off"), alSym("i64"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("e")), 16)), alList(alSym("left"), alSym("i64"), alList(alSym("-"), alList(alSym("zext"), alSym("i64"), alList(alSym("load"), alSym("i32"), alList(alSym("i64->ptr"), alSym("m")), 4)), alSym("off"))), alList(alSym("k"), alSym("i64"), alList(alSym("if"), alList(alSym(">"), alSym("left"), alList(alSym("-"), alSym("max"), alSym("got"))), alList(alSym("-"), alSym("max"), alSym("got")), alSym("left")))), alList(alSym("if"), alList(alSym(">"), alSym("k"), 0), alList(alSym("memcpy"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("dst"), alSym("got"))), alList(alSym("i64->ptr"), alList(alSym("+"), alList(alSym("+"), alSym("base"), alList(alSym("shl"), alSym("bid"), 12)), alSym("off"))), alSym("k"))), alList(alSym("set!"), alSym("got"), alList(alSym("+"), alSym("got"), alSym("k"))), alList(alSym("if"), alList(alSym("=="), alSym("k"), alSym("left")), alList(alSym("progn"), alList(alSym("store"), alSym("i32"), alList(alSym("i64->ptr"), alSym("e")), 8, alList(alSym("load"), alSym("i32"), alList(alSym("i64->ptr"), alSym("m")), 0)), alList(alSym("if"), alList(alSym("=="), alList(alSym("load"), alSym("i32"), alList(alSym("i64->ptr"), alSym("e")), 8), alList(alSym("trunc"), alSym("i32"), 0)), alList(alSym("store"), alSym("i32"), alList(alSym("i64->ptr"), alSym("e")), 12, alList(alSym("trunc"), alSym("i32"), 0))), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("e")), 16, 0), alList(alSym("call-void"), "rt_acr_upb_recycle_locked", alSym("r"), alSym("bid"))), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("e")), 16, alList(alSym("+"), alSym("off"), alSym("k")))))), alList(alSym("ret"), alSym("got")))), alList(alSym("routine"), "rt_acr_upb_forget_locked", alList(alList(alSym("sb"), alSym("i64")), alList(alSym("r"), alSym("i64")), alList(alSym("fd"), alSym("i64"))), alSym("->"), alList(alSym("i64")), alList(alSym("attrs"), alSym("noguard")), alList(alSym("if"), alList(alSym("or"), alList(alSym("=="), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("r")), 4064), 0), alList(alSym("u>="), alSym("fd"), 65536)), alList(alSym("ret"), 0)), alList(alSym("let*"), alList(alList(alSym("e"), alSym("i64"), alList(alSym("call"), "rt_acr_upb_ent", alSym("r"), alSym("fd"))), alList(alSym("id"), alSym("i64"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("e")), 0)), alList(alSym("meta"), alSym("i64"), alList(alSym("+"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("r")), 4064), 4096))), alList(alSym("while"), alList(alSym("!="), alList(alSym("load"), alSym("i32"), alList(alSym("i64->ptr"), alSym("e")), 8), alList(alSym("trunc"), alSym("i32"), 0)), alList(alSym("let"), alList(alList(alSym("bid"), alSym("i64"), alList(alSym("-"), alList(alSym("zext"), alSym("i64"), alList(alSym("load"), alSym("i32"), alList(alSym("i64->ptr"), alSym("e")), 8)), 1))), alList(alSym("store"), alSym("i32"), alList(alSym("i64->ptr"), alSym("e")), 8, alList(alSym("load"), alSym("i32"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("meta"), alList(alSym("shl"), alSym("bid"), 3))), 0)), alList(alSym("call-void"), "rt_acr_upb_recycle_locked", alSym("r"), alSym("bid")))), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("e")), 0, 0), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("e")), 8, 0), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("e")), 16, 0), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("e")), 24, 0), alList(alSym("if"), alList(alSym("!="), alSym("id"), 0), alList(alSym("progn"), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("r")), 208, alList(alSym("+"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("r")), 208), 1)), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("r")), 360, alList(alSym("+"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("r")), 360), 1)), alList(alSym("if"), alList(alSym("=="), alList(alSym("call"), "rt_acr_uring_cancel_token_locked", alSym("r"), alSym("id")), 0), alList(alSym("ret"), 2)), alList(alSym("if"), alList(alSym("!="), alList(alSym("call"), "rt_acr_uring_local_p", alSym("sb")), 0), alList(alSym("ret"), 1)), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("r")), 248, alList(alSym("+"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("r")), 248), 1)), alList(alSym("call-void"), "rt_acr_uring_kick", alSym("sb")))), alList(alSym("ret"), 0)))))
}

// Return the direct single-reader CQE->waiter fast-delivery form for rt_acr_upb_ms_cqe_locked.
// local
func xaAcrUpbMsCqeFastForm() any {
	return []any{
		alSym("if"),
		[]any{
			alSym("and"),
			[]any{alSym("!="), alSym("buf"), 0},
			[]any{alSym(">"), alSym("res"), 0},
			[]any{
				alSym("=="),
				[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("e")}, 8},
				[]any{alSym("trunc"), alSym("i32"), 0},
			},
		},
		[]any{
			alSym("let*"),
			[]any{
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
				[]any{
					alSym("slot"),
					alSym("i64"),
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("fdst"), 0},
						[]any{alSym("+"), alSym("fdst"), []any{alSym("shl"), alSym("fd"), 6}},
						0,
					},
				},
				[]any{
					alSym("w"),
					alSym("i64"),
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("slot"), 0},
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("slot")}, 8},
						0,
					},
				},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("and"),
					[]any{alSym("!="), alSym("w"), 0},
					[]any{
						alSym("=="),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 112},
						4,
					},
					[]any{
						alSym("=="),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 120},
						0,
					},
					[]any{
						alSym("=="),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 88},
						0,
					},
					[]any{
						alSym("<="),
						alSym("res"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 192},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("base"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4072},
						},
						[]any{
							alSym("ring"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4064},
						},
						[]any{
							alSym("tail"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4080},
						},
						[]any{
							alSym("re"),
							alSym("i64"),
							[]any{
								alSym("+"),
								alSym("ring"),
								[]any{
									alSym("shl"),
									[]any{
										alSym("and"),
										alSym("tail"),
										[]any{
											alSym("-"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 376},
											1,
										},
									},
									4,
								},
							},
						},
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
							alSym("rem"),
							alSym("i64"),
							[]any{
								alSym("-"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 32},
								1,
							},
						},
					},
					[]any{
						alSym("memcpy"),
						[]any{
							alSym("i64->ptr"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 184},
						},
						[]any{
							alSym("i64->ptr"),
							[]any{alSym("+"), alSym("base"), []any{alSym("shl"), alSym("bid"), 12}},
						},
						alSym("res"),
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), alSym("re")},
						0,
						[]any{alSym("+"), alSym("base"), []any{alSym("shl"), alSym("bid"), 12}},
					},
					[]any{
						alSym("store"),
						alSym("i32"),
						[]any{alSym("i64->ptr"), alSym("re")},
						8,
						[]any{alSym("trunc"), alSym("i32"), 4096},
					},
					[]any{
						alSym("store"),
						alSym("i16"),
						[]any{alSym("i64->ptr"), alSym("re")},
						12,
						[]any{alSym("trunc"), alSym("i16"), alSym("bid")},
					},
					[]any{
						alSym("set!"),
						alSym("tail"),
						[]any{alSym("and"), []any{alSym("+"), alSym("tail"), 1}, 65535},
					},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4080, alSym("tail")},
					[]any{
						alSym("store-rel"),
						alSym("i16"),
						[]any{alSym("i64->ptr"), alSym("ring")},
						14,
						[]any{alSym("trunc"), alSym("i16"), alSym("tail")},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), alSym("r")},
						344,
						[]any{
							alSym("+"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 344},
							1,
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), []any{alSym("and"), alSym("flags"), 2}, 0},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("e")}, 0, 0},
					},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 272, 1},
					[]any{
						alSym("if"),
						[]any{alSym("!="), []any{alSym("and"), alSym("flags"), 2}, 0},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), alSym("r")},
							200,
							[]any{
								alSym("+"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 200},
								1,
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("prv"), 0},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("prv")}, 0, alSym("nxt")},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 24, alSym("nxt")},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("nxt"), 0},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("nxt")}, 8, alSym("prv")},
					},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("slot")}, 8, 0},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 8, 0},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 120, 0},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 128, 0},
					[]any{
						alSym("if"),
						[]any{
							alSym("=="),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 280},
							alSym("w"),
						},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 280, alSym("nxt")},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("rem"), 0},
						[]any{
							alSym("progn"),
							[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 80, 0},
							[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 40, 0},
						},
					},
					[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 32, alSym("rem")},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 48, alSym("res")},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 0, alSym("wake0")},
					[]any{alSym("ret"), alSym("w")},
				},
			},
		},
	}
}

// Return the completion-side routines: multishot RECV and SEND CQE delivery, SEND
// cancellation and ring teardown. Each keeps kernel-visible memory reserved until it is safe.
// local
func xaAcrUpbCqeRoutines() any {
	return alQuasiquote(alList(alList(alSym("routine"), "rt_acr_upb_dirty_mark_locked", alList(alList(alSym("r"), alSym("i64")), alList(alSym("fd"), alSym("i64"))), alSym("->"), nil, alList(alSym("attrs"), alSym("noguard")), alList(alSym("let"), alList(alList(alSym("e"), alSym("i64"), alList(alSym("call"), "rt_acr_upb_ent", alSym("r"), alSym("fd")))), alList(alSym("if"), alList(alSym("!="), alList(alSym("and"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("e")), 16), -4294967296), 0), alList(alSym("ret"))), alList(alSym("let"), alList(alList(alSym("tail"), alSym("i64"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("r")), 4216))), alList(alSym("if"), alList(alSym("=="), alSym("tail"), 0), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("r")), 4208, alList(alSym("+"), alSym("fd"), 1)), alList(alSym("let"), alList(alList(alSym("te"), alSym("i64"), alList(alSym("call"), "rt_acr_upb_ent", alSym("r"), alList(alSym("-"), alSym("tail"), 1)))), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("te")), 16, alList(alSym("or"), alList(alSym("and"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("te")), 16), 4294967295), alList(alSym("shl"), alList(alSym("+"), alSym("fd"), 2), 32))))), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("r")), 4216, alList(alSym("+"), alSym("fd"), 1)), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("e")), 16, alList(alSym("or"), alList(alSym("and"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("e")), 16), 4294967295), alList(alSym("shl"), 1, 32)))))), alList(alSym("routine"), "rt_acr_upb_ms_cqe_locked", alList(alList(alSym("sb"), alSym("i64")), alList(alSym("r"), alSym("i64")), alList(alSym("id"), alSym("i64")), alList(alSym("res"), alSym("i64")), alList(alSym("flags"), alSym("i64")), alList(alSym("wake0"), alSym("i64"))), alSym("->"), alList(alSym("i64")), alList(alSym("attrs"), alSym("noguard")), alList(alSym("let*"), alList(alList(alSym("fd"), alSym("i64"), alList(alSym("-"), alList(alSym("and"), alSym("id"), 131071), 1)), alList(alSym("e"), alSym("i64"), alList(alSym("call"), "rt_acr_upb_ent", alSym("r"), alSym("fd"))), alList(alSym("bid"), alSym("i64"), alList(alSym("and"), alList(alSym("shr"), alSym("flags"), 16), 65535)), alList(alSym("buf"), alSym("i64"), alList(alSym("if"), alList(alSym("and"), alList(alSym("!="), alList(alSym("and"), alSym("flags"), 1), 0), alList(alSym("!="), alSym("res"), -105), alList(alSym("u<"), alSym("bid"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("r")), 376))), 1, 0))), alList(alSym("if"), alList(alSym("!="), alSym("buf"), 0), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("r")), 336, alList(alSym("+"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("r")), 336), 1))), alList(alSym("if"), alList(alSym("!="), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("e")), 0), alSym("id")), alList(alSym("progn"), alList(alSym("if"), alList(alSym("!="), alSym("buf"), 0), alList(alSym("call-void"), "rt_acr_upb_recycle_locked", alSym("r"), alSym("bid"))), alList(alSym("ret"), alSym("wake0")))), alUnquote(xaAcrUpbMsCqeFastForm()), alList(alSym("if"), alList(alSym("!="), alSym("buf"), 0), alList(alSym("if"), alList(alSym(">"), alSym("res"), 0), alList(alSym("call-void"), "rt_acr_upb_push_locked", alSym("r"), alSym("e"), alSym("bid"), alSym("res")), alList(alSym("call-void"), "rt_acr_upb_recycle_locked", alSym("r"), alSym("bid")))), alList(alSym("if"), alList(alSym("=="), alList(alSym("and"), alSym("flags"), 2), 0), alList(alSym("progn"), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("e")), 0, 0), alList(alSym("if"), alList(alSym("=="), alSym("res"), -105), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("r")), 352, alList(alSym("+"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("r")), 352), 1))), alList(alSym("if"), alList(alSym("or"), alList(alSym("=="), alSym("res"), 0), alList(alSym("and"), alList(alSym("<"), alSym("res"), 0), alList(alSym("!="), alSym("res"), -105), alList(alSym("!="), alSym("res"), -125))), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("e")), 24, alList(alSym("if"), alList(alSym("=="), alSym("res"), 0), 1, alSym("res")))))), alList(alSym("if"), alList(alSym(">"), alSym("res"), 0), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("r")), 272, 1)), alList(alSym("if"), alList(alSym("!="), alList(alSym("and"), alSym("flags"), 2), 0), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("r")), 200, alList(alSym("+"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("r")), 200), 1))), alList(alSym("call-void"), "rt_acr_upb_dirty_mark_locked", alSym("r"), alSym("fd")), alList(alSym("ret"), alSym("wake0")))), alList(alSym("routine"), "rt_acr_upb_deliver_locked", alList(alList(alSym("sb"), alSym("i64")), alList(alSym("r"), alSym("i64")), alList(alSym("fd"), alSym("i64")), alList(alSym("wake0"), alSym("i64"))), alSym("->"), alList(alSym("i64")), alList(alSym("attrs"), alSym("noguard")), alList(alSym("let"), alList(alList(alSym("e"), alSym("i64"), alList(alSym("call"), "rt_acr_upb_ent", alSym("r"), alSym("fd"))), alList(alSym("wake"), alSym("i64"), alSym("wake0"))), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("e")), 16, alList(alSym("and"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("e")), 16), 4294967295)), alList(alSym("let-mv"), alList(alList(alSym("c0"), alSym("i64")), alList(alSym("noff"), alSym("i64"))), alList(alSym("call"), "rt_acr_reactor_fd_iter", alList(alSym("+"), alSym("sb"), 24), alSym("fd")), alList(alSym("let"), alList(alList(alSym("w"), alSym("i64"), alSym("c0"))), alList(alSym("while"), alList(alSym("!="), alSym("w"), 0), alList(alSym("let"), alList(alList(alSym("n"), alSym("i64"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("w"), alSym("noff"))), 0))), alList(alSym("if"), alList(alSym("=="), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("w")), 112), 4), alList(alSym("let"), alList(alList(alSym("rc"), alSym("i64"), alList(alSym("call"), "rt_acr_upb_take_locked", alSym("r"), alSym("e"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("w")), 184), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("w")), 192)))), alList(alSym("if"), alList(alSym("=="), alSym("rc"), 0), alList(alSym("let"), alList(alList(alSym("end"), alSym("i64"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("e")), 24))), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("e")), 24, 0), alList(alSym("set!"), alSym("rc"), alList(alSym("if"), alList(alSym("=="), alSym("end"), 1), -2000, alList(alSym("if"), alList(alSym("!="), alSym("end"), 0), alSym("end"), alList(alSym("if"), alList(alSym("=="), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("e")), 0), 0), -105, 0)))))), alList(alSym("if"), alList(alSym("=="), alSym("rc"), 0), alList(alSym("ret"), alSym("wake"))), alList(alSym("call-void"), "rt_acr_reactor_unlink_locked", alList(alSym("+"), alSym("sb"), 24), alSym("w")), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("w")), 48, alSym("rc")), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("w")), 0, alSym("wake")), alList(alSym("set!"), alSym("wake"), alSym("w")))), alList(alSym("set!"), alSym("w"), alSym("n")))))), alList(alSym("ret"), alSym("wake")))), alList(alSym("routine"), "rt_acr_upb_flush_dirty_locked", alList(alList(alSym("sb"), alSym("i64")), alList(alSym("r"), alSym("i64")), alList(alSym("wake0"), alSym("i64"))), alSym("->"), alList(alSym("i64")), alList(alSym("attrs"), alSym("noguard")), alList(alSym("if"), alList(alSym("=="), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("r")), 4064), 0), alList(alSym("ret"), alSym("wake0"))), alList(alSym("let"), alList(alList(alSym("wake"), alSym("i64"), alSym("wake0"))), alList(alSym("while"), alList(alSym("!="), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("r")), 4208), 0), alList(alSym("let*"), alList(alList(alSym("cur"), alSym("i64"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("r")), 4208)), alList(alSym("fd"), alSym("i64"), alList(alSym("-"), alSym("cur"), 1)), alList(alSym("e"), alSym("i64"), alList(alSym("call"), "rt_acr_upb_ent", alSym("r"), alSym("fd"))), alList(alSym("code"), alSym("i64"), alList(alSym("and"), alList(alSym("shr"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("e")), 16), 32), 4294967295)), alList(alSym("next"), alSym("i64"), alList(alSym("if"), alList(alSym("<="), alSym("code"), 1), 0, alList(alSym("-"), alSym("code"), 1)))), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("e")), 16, alList(alSym("and"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("e")), 16), 4294967295)), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("r")), 4208, alSym("next")), alList(alSym("if"), alList(alSym("=="), alSym("next"), 0), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("r")), 4216, 0)), alList(alSym("set!"), alSym("wake"), alList(alSym("call"), "rt_acr_upb_deliver_locked", alSym("sb"), alSym("r"), alSym("fd"), alSym("wake"))))), alList(alSym("ret"), alSym("wake")))), alList(alSym("routine"), "rt_acr_upb_find_locked", alList(alList(alSym("whd"), alSym("i64")), alList(alSym("r"), alSym("i64")), alList(alSym("fd"), alSym("i64")), alList(alSym("id"), alSym("i64"))), alSym("->"), alList(alSym("i64")), alList(alSym("attrs"), alSym("noguard")), alList(alSym("let-mv"), alList(alList(alSym("c0"), alSym("i64")), alList(alSym("noff"), alSym("i64"))), alList(alSym("call"), "rt_acr_reactor_fd_iter", alSym("whd"), alSym("fd")), alList(alSym("let"), alList(alList(alSym("w"), alSym("i64"), alSym("c0"))), alList(alSym("while"), alList(alSym("!="), alSym("w"), 0), alList(alSym("if"), alList(alSym("and"), alList(alSym("=="), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("w")), 104), alSym("id")), alList(alSym("=="), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("w")), 112), 3)), alList(alSym("ret"), alSym("w"))), alList(alSym("set!"), alSym("w"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("w"), alSym("noff"))), 0))))), alList(alSym("let"), alList(alList(alSym("slot"), alSym("i64"), alList(alSym("+"), alSym("r"), 4088))), alList(alSym("while"), alList(alSym("!="), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("slot")), 0), 0), alList(alSym("let"), alList(alList(alSym("w"), alSym("i64"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("slot")), 0))), alList(alSym("if"), alList(alSym("=="), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("w")), 104), alSym("id")), alList(alSym("progn"), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("slot")), 0, alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("w")), 0)), alList(alSym("ret"), alList(alSym("-"), 0, alSym("w"))))), alList(alSym("set!"), alSym("slot"), alSym("w"))))), alList(alSym("ret"), 0)), alList(alSym("routine"), "rt_acr_upb_cqe_locked", alList(alList(alSym("sb"), alSym("i64")), alList(alSym("r"), alSym("i64")), alList(alSym("id"), alSym("i64")), alList(alSym("res"), alSym("i64")), alList(alSym("flags"), alSym("i64")), alList(alSym("wake0"), alSym("i64"))), alSym("->"), alList(alSym("i64")), alList(alSym("attrs"), alSym("noguard")), alList(alSym("let"), alList(alList(alSym("kind"), alSym("i64"), alList(alSym("shr"), alSym("id"), 60)), alList(alSym("rc"), alSym("i64"), alSym("res"))), alList(alSym("if"), alList(alSym("=="), alSym("kind"), 6), alList(alSym("tailcall"), "rt_acr_upb_ms_cqe_locked", alSym("sb"), alSym("r"), alSym("id"), alSym("res"), alSym("flags"), alSym("wake0"))), alList(alSym("if"), alList(alSym("=="), alSym("kind"), 4), alList(alSym("if"), alList(alSym("u>"), alList(alSym("and"), alSym("id"), 131071), 65536), alList(alSym("tailcall"), "rt_acr_upb_accept_cqe_locked", alSym("sb"), alSym("r"), alSym("id"), alSym("res"), alSym("flags"), alSym("wake0"))), alList(alSym("if"), alList(alSym("=="), alSym("kind"), 5), alList(alSym("tailcall"), "rt_acr_udp_cqe", alSym("sb"), alSym("r"), alSym("id"), alSym("res"), alSym("flags"), alSym("wake0")), alList(alSym("progn"), alList(alSym("set!"), alSym("rc"), alList(alSym("call"), "rt_acr_zc_cqe", alSym("r"), alSym("id"), alSym("res"), alSym("flags"))), alList(alSym("if"), alList(alSym("!="), alList(alSym("and"), alSym("flags"), 8), 0), alList(alSym("ret"), alSym("wake0")))))), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("r")), 368, alList(alSym("-"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("r")), 368), 1)), alList(alSym("let*"), alList(alList(alSym("whd"), alSym("i64"), alList(alSym("+"), alSym("sb"), 24)), alList(alSym("w0"), alSym("i64"), alList(alSym("call"), "rt_acr_upb_find_locked", alSym("whd"), alSym("r"), alList(alSym("-"), alList(alSym("and"), alSym("id"), 131071), 1), alSym("id"))), alList(alSym("w"), alSym("i64"), alList(alSym("if"), alList(alSym("<"), alSym("w0"), 0), alList(alSym("-"), 0, alSym("w0")), alSym("w0")))), alList(alSym("if"), alList(alSym("=="), alSym("w"), 0), alList(alSym("ret"), alSym("wake0"))), alList(alSym("if"), alList(alSym(">"), alSym("w0"), 0), alList(alSym("call-void"), "rt_acr_reactor_unlink_locked", alSym("whd"), alSym("w"))), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("w")), 48, alList(alSym("if"), alList(alSym("and"), alList(alSym("<"), alSym("w0"), 0), alList(alSym("<="), alSym("rc"), 0)), -125, alSym("rc"))), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("w")), 176, alSym("flags")), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("w")), 0, alSym("wake0")), alList(alSym("ret"), alSym("w")))))))
}

// Return the cancellation and teardown routines: reserved-waiter cancellation (oneshot ADDs and SEND
// ops), ring retirement, and the test counters. None releases memory the kernel may still touch.
// local
func xaAcrUpbCancelRoutines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_uring_cancel_locked",
			[]any{
				[]any{alSym("sb"), alSym("i64")},
				[]any{alSym("w"), alSym("i64")},
				[]any{alSym("res"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{
					alSym("=="),
					[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 112},
					3,
				},
				[]any{
					alSym("progn"),
					[]any{alSym("call-void"), "rt_acr_upb_cancel_locked", alSym("sb"), alSym("w"), alSym("res")},
					[]any{alSym("ret")},
				},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("id"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 104},
					},
				},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 48, alSym("res")},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), alSym("w")},
					104,
					[]any{alSym("xor"), alSym("id"), -1},
				},
				[]any{
					alSym("if"),
					[]any{alSym(">"), alSym("id"), 0},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("r"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 40},
							},
						},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 72, 7},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), alSym("w")},
							0,
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 144},
						},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 144, alSym("w")},
						[]any{alSym("call-void"), "rt_acr_uring_queue_locked", alSym("sb"), alSym("w")},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_upb_cancel_locked",
			[]any{
				[]any{alSym("sb"), alSym("i64")},
				[]any{alSym("w"), alSym("i64")},
				[]any{alSym("res"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("r"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 48},
					},
				},
				[]any{alSym("if"), []any{alSym("=="), alSym("r"), 0}, []any{alSym("ret")}},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 160, 1},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 168, alSym("res")},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), alSym("w")},
					0,
					[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4088},
				},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4088, alSym("w")},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), alSym("r")},
					360,
					[]any{
						alSym("+"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 360},
						1,
					},
				},
				[]any{
					alSym("call"),
					"rt_acr_uring_cancel_token_locked",
					alSym("r"),
					[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 104},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), []any{alSym("call"), "rt_acr_uring_local_p", alSym("sb")}, 0},
					[]any{alSym("call-void"), "rt_acr_uring_kick", alSym("sb")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_upb_retire_locked",
			[]any{
				[]any{alSym("sb"), alSym("i64")},
				[]any{alSym("r"), alSym("i64")},
				[]any{alSym("wake0"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4304, 1},
			[]any{alSym("call-void"), "rt_acr_p3_discard_sq", alSym("r")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("wake1"),
						alSym("i64"),
						[]any{alSym("call"), "rt_acr_upb_accept_retire_locked", alSym("sb"), alSym("r"), alSym("wake0")},
					},
				},
				[]any{
					alSym("set!"),
					alSym("wake1"),
					[]any{alSym("call"), "rt_acr_p3_retire", alSym("sb"), alSym("r"), alSym("wake1")},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("whd"), alSym("i64"), []any{alSym("+"), alSym("sb"), 24}},
						[]any{
							alSym("wake"),
							alSym("i64"),
							[]any{alSym("call"), "rt_acr_uring_harvest_locked", alSym("sb"), alSym("r"), alSym("wake1")},
						},
						[]any{
							alSym("w"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("whd")}, 0},
						},
					},
					[]any{
						alSym("while"),
						[]any{alSym("!="), alSym("w"), 0},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("n"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 0},
								},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym(">="),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 112},
									3,
								},
								[]any{
									alSym("let*"),
									[]any{
										[]any{
											alSym("e"),
											alSym("i64"),
											[]any{
												alSym("call"),
												"rt_acr_upb_ent",
												alSym("r"),
												[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 16},
											},
										},
										[]any{
											alSym("kind"),
											alSym("i64"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 112},
										},
										[]any{
											alSym("got"),
											alSym("i64"),
											[]any{
												alSym("if"),
												[]any{alSym("!="), alSym("kind"), 4},
												0,
												[]any{
													alSym("call"),
													"rt_acr_upb_take_locked",
													alSym("r"),
													alSym("e"),
													[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 184},
													[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 192},
												},
											},
										},
										[]any{
											alSym("end"),
											alSym("i64"),
											[]any{
												alSym("if"),
												[]any{alSym("or"), []any{alSym(">"), alSym("got"), 0}, []any{alSym("!="), alSym("kind"), 4}},
												0,
												[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("e")}, 24},
											},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("!="), alSym("end"), 0},
										[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("e")}, 24, 0},
									},
									[]any{alSym("call-void"), "rt_acr_reactor_unlink_locked", alSym("whd"), alSym("w")},
									[]any{
										alSym("store"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), alSym("w")},
										48,
										[]any{
											alSym("if"),
											[]any{
												alSym("and"),
												[]any{alSym("=="), alSym("kind"), 3},
												[]any{
													alSym("=="),
													[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 152},
													47,
												},
												[]any{
													alSym("!="),
													[]any{
														alSym("call"),
														"rt_acr_zc_owned_p",
														alSym("r"),
														[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 104},
													},
													0,
												},
											},
											-5,
											[]any{
												alSym("if"),
												[]any{alSym(">"), alSym("got"), 0},
												alSym("got"),
												[]any{
													alSym("if"),
													[]any{alSym("=="), alSym("end"), 1},
													-2000,
													[]any{alSym("if"), []any{alSym("!="), alSym("end"), 0}, alSym("end"), -1000},
												},
											},
										},
									},
									[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 0, alSym("wake")},
									[]any{alSym("set!"), alSym("wake"), alSym("w")},
								},
							},
							[]any{alSym("set!"), alSym("w"), alSym("n")},
						},
					},
					[]any{
						alSym("set!"),
						alSym("w"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4088},
					},
					[]any{
						alSym("while"),
						[]any{alSym("!="), alSym("w"), 0},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("n"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 0},
								},
							},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 48, -125},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 0, alSym("wake")},
							[]any{alSym("set!"), alSym("wake"), alSym("w")},
							[]any{alSym("set!"), alSym("w"), alSym("n")},
						},
					},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4088, 0},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 368, 0},
					[]any{alSym("call-void"), "rt_acr_upb_spill_all_locked", alSym("r")},
					[]any{alSym("ret"), alSym("wake")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_upb_test_stat",
			[]any{[]any{alSym("which"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("<"), alSym("which"), 16},
				[]any{alSym("tailcall"), "rt_acr_uring_test_stat", alSym("which")},
			},
			[]any{
				alSym("if"),
				[]any{alSym("=="), alSym("which"), 25},
				[]any{
					alSym("ret"),
					[]any{
						alSym("and"),
						[]any{
							alSym("load-acq"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_uring_pbuf_on"}},
							0,
						},
						65535,
					},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym("=="), alSym("which"), 36},
				[]any{
					alSym("ret"),
					[]any{
						alSym("load-acq"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_uring_accept_ok"}},
						0,
					},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym("=="), alSym("which"), 40},
				[]any{alSym("tailcall"), "rt_acr_upb_stg_cached"},
			},
			[]any{
				alSym("if"),
				[]any{alSym("=="), alSym("which"), 41},
				[]any{
					alSym("ret"),
					[]any{
						alSym("load-acq"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_upb_stg_miss"}},
						0,
					},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym("=="), alSym("which"), 42},
				[]any{
					alSym("ret"),
					[]any{
						alSym("load-acq"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_msg_cnt"}},
						0,
					},
				},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{
						alSym("and"),
						[]any{alSym(">="), alSym("which"), 43},
						[]any{alSym("<="), alSym("which"), 52},
					},
					[]any{alSym("=="), alSym("which"), 55},
					[]any{alSym("=="), alSym("which"), 56},
				},
				[]any{alSym("tailcall"), "rt_acr_p3_stat_read", alSym("which")},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("u>"), alSym("which"), 58},
					[]any{
						alSym("and"),
						[]any{alSym("u>"), alSym("which"), 39},
						[]any{alSym("u<"), alSym("which"), 53},
					},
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
								[]any{
									alSym("and"),
									[]any{
										alSym("or"),
										[]any{alSym("=="), alSym("which"), 54},
										[]any{alSym("=="), alSym("which"), 57},
										[]any{alSym("=="), alSym("which"), 58},
									},
									[]any{alSym("!="), alSym("r"), 0},
									[]any{
										alSym(">"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 160},
										0,
									},
								},
								[]any{
									alSym("progn"),
									[]any{
										alSym("store"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), alSym("r")},
										4320,
										[]any{
											alSym("if"),
											[]any{alSym("=="), alSym("which"), 54},
											1,
											[]any{alSym("-"), alSym("which"), 55},
										},
									},
									[]any{alSym("set!"), alSym("n"), []any{alSym("+"), alSym("n"), 1}},
								},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{
										alSym("or"),
										[]any{alSym("=="), alSym("which"), 26},
										[]any{alSym("=="), alSym("which"), 53},
									},
									[]any{alSym("!="), alSym("r"), 0},
									[]any{
										alSym(">"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 160},
										0,
									},
								},
								[]any{
									alSym("progn"),
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("which"), 53},
										[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4312, 1},
									},
									[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 216, 1},
									[]any{alSym("call-void"), "rt_acr_uring_kick", alSym("sb")},
									[]any{alSym("set!"), alSym("n"), []any{alSym("+"), alSym("n"), 1}},
								},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym("<"), alSym("which"), 26},
									[]any{alSym("!="), alSym("r"), 0},
									[]any{
										alSym("!="),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4064},
										0,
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
											[]any{alSym("=="), alSym("which"), 16},
											1,
											[]any{
												alSym("load"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), alSym("r")},
												[]any{alSym("+"), 320, []any{alSym("shl"), []any{alSym("-"), alSym("which"), 17}, 3}},
											},
										},
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym(">="), alSym("which"), 27},
									[]any{alSym("<"), alSym("which"), 40},
									[]any{alSym("!="), alSym("r"), 0},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("or"),
										[]any{alSym("=="), alSym("which"), 37},
										[]any{alSym("=="), alSym("which"), 39},
									},
									[]any{
										alSym("progn"),
										[]any{
											alSym("store"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), alSym("r")},
											4232,
											[]any{alSym("if"), []any{alSym("=="), alSym("which"), 39}, 2, 1},
										},
										[]any{alSym("set!"), alSym("n"), []any{alSym("+"), alSym("n"), 1}},
									},
									[]any{
										alSym("set!"),
										alSym("n"),
										[]any{
											alSym("+"),
											alSym("n"),
											[]any{alSym("call"), "rt_acr_upb_accept_stat_locked", alSym("r"), alSym("which")},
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
	}
}

// Return the actor-side routing routines that acquire and enable the home ring.
// local
func xaAcrUpbBeginRoutines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_upb_begin",
			[]any{[]any{alSym("fd"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("tailcall"), "rt_acr_upb_begin_mode", alSym("fd"), 1},
		},
		[]any{
			alSym("routine"),
			"rt_acr_upb_begin_mode",
			[]any{[]any{alSym("fd"), alSym("i64")}, []any{alSym("persist"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("if"), []any{alSym("u>="), alSym("fd"), 65536}, []any{alSym("ret"), 0}},
			[]any{alSym("call-void"), "rt_acr_reactor_ensure"},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("sb"),
						alSym("i64"),
						[]any{alSym("call"), "rt_acr_reactor_lock_route", alSym("fd"), alSym("persist")},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), []any{alSym("call"), "rt_acr_uring_local_p", alSym("sb")}, 0},
					[]any{
						alSym("progn"),
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("call"), "rt_acr_upb_pinned", alSym("sb"), alSym("fd")}, 0},
							[]any{alSym("ret"), alSym("sb")},
						},
						[]any{alSym("call-void"), "rt_spin_unlock", alSym("sb")},
						[]any{alSym("ret"), 0},
					},
				},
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
						[]any{
							alSym("and"),
							[]any{alSym("!="), alSym("r"), 0},
							[]any{
								alSym("=="),
								[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 216},
								0,
							},
							[]any{
								alSym("=="),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 232},
								0,
							},
							[]any{
								alSym(">="),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 160},
								0,
							},
							[]any{
								alSym("!="),
								[]any{
									alSym("and"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 240},
									8192,
								},
								0,
							},
						},
						[]any{alSym("call"), "rt_acr_uring_enable_locked", alSym("r")},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("=="), alSym("r"), 0},
							[]any{
								alSym("!="),
								[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 216},
								0,
							},
							[]any{
								alSym("=="),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 232},
								0,
							},
							[]any{
								alSym("=="),
								[]any{
									alSym("and"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 240},
									8192,
								},
								0,
							},
						},
						[]any{
							alSym("progn"),
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym("!="), alSym("r"), 0},
									[]any{alSym("!="), []any{alSym("call"), "rt_acr_upb_pinned", alSym("sb"), alSym("fd")}, 0},
								},
								[]any{alSym("ret"), alSym("sb")},
							},
							[]any{alSym("call-void"), "rt_spin_unlock", alSym("sb")},
							[]any{alSym("ret"), 0},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("=="),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 376},
							0,
						},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("n"), alSym("i64"), []any{alSym("call"), "rt_acr_upb_setup", alSym("r")}}},
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), alSym("r")},
								376,
								[]any{alSym("if"), []any{alSym("=="), alSym("n"), 0}, -1, alSym("n")},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("<="),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 376},
							0,
						},
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_spin_unlock", alSym("sb")},
							[]any{alSym("ret"), 0},
						},
					},
					[]any{alSym("ret"), []any{alSym("or"), alSym("sb"), 1}},
				},
			},
		},
	}
}

// Return the actor-side parking, token allocation, stream check and waiter fill routines.
// local
func xaAcrUpbOpRoutines() any {
	return []any{[]any{
		alSym("routine"),
		"rt_acr_upb_park",
		[]any{
			[]any{alSym("sb"), alSym("i64")},
			[]any{alSym("w"), alSym("i64")},
			[]any{alSym("subtype"), alSym("i64")},
		},
		alSym("->"),
		[]any{alSym("i64")},
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{alSym("tailcall"), "rt_acr_upb_park_wk", alSym("sb"), alSym("w"), alSym("subtype"), 0},
	}, []any{alSym("routine"), "rt_acr_upb_park_wk", []any{
		[]any{alSym("sb"), alSym("i64")},
		[]any{alSym("w"), alSym("i64")},
		[]any{alSym("subtype"), alSym("i64")},
		[]any{alSym("wk"), alSym("i64")},
	}, alSym("->"), []any{alSym("i64")}, []any{alSym("attrs"), alSym("noguard")}, []any{
		alSym("let*"),
		[]any{
			[]any{
				alSym("r"),
				alSym("i64"),
				[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 48},
			},
			[]any{
				alSym("act"),
				alSym("i64"),
				[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 40},
			},
			[]any{
				alSym("dl"),
				alSym("i64"),
				[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 32},
			},
			[]any{
				alSym("kind"),
				alSym("i64"),
				[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 112},
			},
			[]any{alSym("op"), alSym("i64"), []any{alSym("if"), []any{alSym("=="), alSym("kind"), 3}, 1, 0}},
			[]any{
				alSym("owner"),
				alSym("i64"),
				[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 64},
			},
			[]any{
				alSym("cw"),
				alSym("i64"),
				[]any{
					alSym("if"),
					[]any{alSym("and"), []any{alSym("=="), alSym("op"), 0}, []any{alSym("!="), alSym("owner"), 0}},
					[]any{
						alSym("load"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("tc-load"), alSym("base")}, 122896}},
						0,
					},
					0,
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
			[]any{
				alSym("defer_rel"),
				alSym("i64"),
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("!="), alSym("local"), 0},
						[]any{alSym("or"), []any{alSym("=="), alSym("kind"), 4}, []any{alSym("=="), alSym("kind"), 6}},
						[]any{
							alSym(">="),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 144},
							50000000,
						},
					},
					1,
					0,
				},
			},
		},
		[]any{
			alSym("if"),
			[]any{
				alSym("=="),
				[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("act")}, 192},
				2,
			},
			[]any{
				alSym("progn"),
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("kind"), 8},
					[]any{
						alSym("call-void"),
						"rt_acr_udp_wait_cancelled",
						alSym("sb"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 16},
					},
				},
				[]any{alSym("call-void"), "rt_acr_upb_unlock_wake", alSym("sb"), alSym("wk")},
				[]any{alSym("ret"), -4},
			},
		},
		[]any{
			alSym("if"),
			[]any{
				alSym("=="),
				[]any{
					alSym("call"),
					"rt_acr_tcp_fd_live_p",
					[]any{
						alSym("-"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 64},
						1,
					},
				},
				0,
			},
			[]any{
				alSym("progn"),
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("kind"), 8},
					[]any{
						alSym("call-void"),
						"rt_acr_udp_wait_cancelled",
						alSym("sb"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 16},
					},
				},
				[]any{alSym("call-void"), "rt_acr_upb_unlock_wake", alSym("sb"), alSym("wk")},
				[]any{alSym("ret"), -9},
			},
		},
		[]any{
			alSym("if"),
			[]any{alSym("!="), alSym("defer_rel"), 0},
			[]any{
				alSym("progn"),
				[]any{alSym("set!"), alSym("dl"), 0},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 32, 0},
			},
		},
		[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 48, 0},
		[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 56, 0},
		[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 72, 0},
		[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 80, 0},
		[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 88, 0},
		[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 104, 0},
		[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 160, 0},
		[]any{
			alSym("if"),
			[]any{alSym("!="), alSym("op"), 0},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("tok"),
						alSym("i64"),
						[]any{
							alSym("call"),
							"rt_acr_upb_token_locked",
							alSym("r"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 16},
							alSym("subtype"),
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("tok"), 0},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_acr_upb_unlock_wake", alSym("sb"), alSym("wk")},
						[]any{alSym("ret"), -1000},
					},
				},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 104, alSym("tok")},
			},
		},
		[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("act")}, 216, 0},
		[]any{
			alSym("if"),
			[]any{
				alSym("and"),
				[]any{alSym("!="), alSym("dl"), 0},
				[]any{alSym("<"), []any{alSym("call"), "rt_acr_reactor_heap_push", alSym("sb"), alSym("w")}, 0},
			},
			[]any{
				alSym("progn"),
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("kind"), 8},
					[]any{
						alSym("call-void"),
						"rt_acr_udp_wait_cancelled",
						alSym("sb"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 16},
					},
				},
				[]any{alSym("call-void"), "rt_acr_upb_unlock_wake", alSym("sb"), alSym("wk")},
				[]any{alSym("ret"), -12},
			},
		},
		[]any{
			alSym("if"),
			[]any{
				alSym("and"),
				[]any{alSym("!="), alSym("op"), 0},
				[]any{
					alSym("=="),
					[]any{
						alSym("call"),
						"rt_acr_uring_enqueue_locked",
						alSym("r"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 104},
						alSym("w"),
					},
					0,
				},
			},
			[]any{
				alSym("progn"),
				[]any{alSym("call-void"), "rt_acr_reactor_heap_remove", alSym("sb"), alSym("w")},
				[]any{alSym("call-void"), "rt_acr_upb_unlock_wake", alSym("sb"), alSym("wk")},
				[]any{alSym("ret"), -1000},
			},
		},
		[]any{
			alSym("call-void"),
			"rt_acr_reactor_link_locked",
			[]any{alSym("+"), alSym("sb"), 24},
			alSym("w"),
		},
		[]any{
			alSym("if"),
			[]any{alSym("!="), alSym("op"), 0},
			[]any{
				alSym("store"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), alSym("r")},
				368,
				[]any{
					alSym("+"),
					[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 368},
					1,
				},
			},
		},
		[]any{
			alSym("if"),
			[]any{alSym("!="), alSym("defer_rel"), 0},
			[]any{
				alSym("progn"),
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("sbf"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 80},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), []any{alSym("and"), alSym("sbf"), 2}, 0},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("stc"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cw")}, 48},
								},
							},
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
							[]any{
								alSym("store-rel"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), alSym("sb")},
								80,
								[]any{alSym("or"), alSym("sbf"), 2},
							},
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
				2,
			},
		},
		[]any{
			alSym("if"),
			[]any{alSym("!="), alSym("wk"), 0},
			[]any{alSym("call-void"), "rt_acr_reactor_wake_list", alSym("wk")},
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
			alSym("ret"),
			[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 48},
		},
	}}, []any{
		alSym("routine"),
		"rt_acr_upb_token_locked",
		[]any{
			[]any{alSym("r"), alSym("i64")},
			[]any{alSym("fd"), alSym("i64")},
			[]any{alSym("kind"), alSym("i64")},
		},
		alSym("->"),
		[]any{alSym("i64")},
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("let"),
			[]any{
				[]any{
					alSym("gen"),
					alSym("i64"),
					[]any{
						alSym("+"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 128},
						1,
					},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym(">="), alSym("gen"), 8796093022208},
				[]any{
					alSym("progn"),
					[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 216, 1},
					[]any{alSym("ret"), 0},
				},
			},
			[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 128, alSym("gen")},
			[]any{
				alSym("ret"),
				[]any{
					alSym("or"),
					[]any{
						alSym("or"),
						[]any{alSym("shl"), []any{alSym("+"), 4, alSym("kind")}, 60},
						[]any{alSym("shl"), alSym("gen"), 17},
					},
					[]any{alSym("+"), alSym("fd"), 1},
				},
			},
		},
	}, []any{
		alSym("routine"),
		"rt_acr_upb_stream_p",
		[]any{[]any{alSym("th"), alSym("i64")}},
		alSym("->"),
		[]any{alSym("i64")},
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("let"),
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
			},
			[]any{
				alSym("ret"),
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("!="), alSym("tbl"), 0},
						[]any{
							alSym("=="),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{
									alSym("i64->ptr"),
									[]any{
										alSym("+"),
										alSym("tbl"),
										[]any{alSym("shl"), []any{alSym("and"), alSym("th"), 1048575}, 6},
									},
								},
								24,
							},
							1,
						},
					},
					1,
					0,
				},
			},
		},
	}, []any{
		alSym("routine"),
		"rt_acr_upb_fill",
		[]any{
			[]any{alSym("w"), alSym("i64")},
			[]any{alSym("fd"), alSym("i64")},
			[]any{alSym("th"), alSym("i64")},
			[]any{alSym("op"), alSym("i64")},
			[]any{alSym("rel"), alSym("i64")},
			[]any{alSym("dl"), alSym("i64")},
		},
		alSym("->"),
		nil,
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("let"),
			[]any{[]any{alSym("act"), alSym("i64"), []any{alSym("call"), "rt_acr_current_actor"}}},
			[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 16, alSym("fd")},
			[]any{
				alSym("store"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), alSym("w")},
				24,
				[]any{alSym("if"), []any{alSym("=="), alSym("op"), 27}, 1, 4},
			},
			[]any{
				alSym("store"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), alSym("w")},
				32,
				[]any{alSym("if"), []any{alSym("!="), alSym("rel"), 0}, 1, alSym("dl")},
			},
			[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 40, alSym("act")},
			[]any{
				alSym("store"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), alSym("w")},
				64,
				[]any{alSym("+"), alSym("th"), 1},
			},
			[]any{
				alSym("store"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), alSym("w")},
				112,
				[]any{alSym("if"), []any{alSym("=="), alSym("op"), 27}, 4, 3},
			},
			[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 144, alSym("rel")},
			[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 152, alSym("op")},
			[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 168, 0},
			[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 176, 0},
		},
	}}
}

// Return the read routines: stash drain or RECV arm and park under the home shard lock, and the
// rt_acr_tcp_read hook that turns the result into an Alien string or hands over to epoll.
// local
func xaAcrUpbReadRoutines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_upb_unlock_wake",
			[]any{[]any{alSym("sb"), alSym("i64")}, []any{alSym("wake"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("call-void"), "rt_spin_unlock", alSym("sb")},
			[]any{
				alSym("if"),
				[]any{alSym("!="), alSym("wake"), 0},
				[]any{alSym("call-void"), "rt_acr_reactor_wake_list", alSym("wake")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_upb_recv_locked",
			[]any{
				[]any{alSym("sb"), alSym("i64")},
				[]any{alSym("w"), alSym("i64")},
				[]any{alSym("fd"), alSym("i64")},
				[]any{alSym("local"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("r"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 48},
					},
					[]any{alSym("e"), alSym("i64"), []any{alSym("call"), "rt_acr_upb_ent", alSym("r"), alSym("fd")}},
					[]any{
						alSym("detach"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 168},
					},
					[]any{alSym("wk"), alSym("i64"), 0},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("!="), alSym("local"), 0},
						[]any{
							alSym("!="),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("e")}, 0},
							0,
						},
						[]any{
							alSym("=="),
							[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("e")}, 8},
							[]any{alSym("trunc"), alSym("i32"), 0},
						},
						[]any{
							alSym("=="),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("e")}, 24},
							0,
						},
						[]any{
							alSym("=="),
							[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 216},
							0,
						},
					},
					[]any{
						alSym("progn"),
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("=="), []any{alSym("call"), "rt_acr_uring_cq_ready", alSym("r")}, 0},
								[]any{alSym("!="), []any{alSym("call"), "rt_acr_uring_needs_enter", alSym("r")}, 0},
							},
							[]any{alSym("call-void"), "rt_acr_uring_wait", alSym("r"), 0},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("!="), []any{alSym("call"), "rt_acr_uring_cq_ready", alSym("r")}, 0},
								[]any{
									alSym("=="),
									[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 216},
									0,
								},
							},
							[]any{
								alSym("set!"),
								alSym("wk"),
								[]any{alSym("call"), "rt_acr_uring_harvest_locked", alSym("sb"), alSym("r"), 0},
							},
						},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("got"),
							alSym("i64"),
							[]any{
								alSym("call"),
								"rt_acr_upb_take_locked",
								alSym("r"),
								alSym("e"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 184},
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 192},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym(">"), alSym("got"), 0},
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_acr_upb_unlock_wake", alSym("sb"), alSym("wk")},
							[]any{alSym("ret"), alSym("got")},
						},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("end"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("e")}, 24},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("end"), 0},
							[]any{
								alSym("progn"),
								[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("e")}, 24, 0},
								[]any{alSym("call-void"), "rt_acr_upb_unlock_wake", alSym("sb"), alSym("wk")},
								[]any{
									alSym("ret"),
									[]any{alSym("if"), []any{alSym("=="), alSym("end"), 1}, -2000, alSym("end")},
								},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("=="),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 32},
							-1,
						},
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_acr_upb_unlock_wake", alSym("sb"), alSym("wk")},
							[]any{
								alSym("ret"),
								[]any{
									alSym("if"),
									[]any{
										alSym("=="),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("e")}, 0},
										0,
									},
									-1000,
									-11,
								},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym("!="), alSym("detach"), 0},
							[]any{
								alSym("=="),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("e")}, 0},
								0,
							},
						},
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_acr_upb_unlock_wake", alSym("sb"), alSym("wk")},
							[]any{alSym("ret"), -1000},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("=="),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("e")}, 0},
							0,
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("tok"),
									alSym("i64"),
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("local"), 0},
										0,
										[]any{alSym("call"), "rt_acr_upb_token_locked", alSym("r"), alSym("fd"), 2},
									},
								},
								[]any{alSym("sp"), alSym("i64"), []any{alSym("call"), "rt_acr_reactor_fdst_ptr", alSym("fd")}},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("or"),
									[]any{alSym("=="), alSym("tok"), 0},
									[]any{
										alSym("=="),
										[]any{alSym("call"), "rt_acr_uring_enqueue_locked", alSym("r"), alSym("tok"), 0},
										0,
									},
								},
								[]any{
									alSym("progn"),
									[]any{alSym("call-void"), "rt_acr_upb_unlock_wake", alSym("sb"), alSym("wk")},
									[]any{alSym("ret"), -1000},
								},
							},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("e")}, 0, alSym("tok")},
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
										alSym("=="),
										[]any{
											alSym("load"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("call"), "rt_acr_reactor_fdwt_ptr", alSym("fd")}},
											0,
										},
										0,
									},
								},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("wid"),
											alSym("i64"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sp")}, 24},
										},
										[]any{
											alSym("armed"),
											alSym("i64"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sp")}, 48},
										},
									},
									[]any{alSym("call-void"), "rt_acr_uring_unwatch_locked", alSym("r"), alSym("sp")},
									[]any{
										alSym("if"),
										[]any{alSym("!="), alSym("armed"), 0},
										[]any{alSym("call"), "rt_acr_uring_cancel_token_locked", alSym("r"), alSym("wid")},
									},
								},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("=="), alSym("local"), 0},
							[]any{alSym("!="), alSym("detach"), 0},
						},
						[]any{
							alSym("progn"),
							[]any{
								alSym("call"),
								"rt_acr_uring_cancel_token_locked",
								alSym("r"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("e")}, 0},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("local"), 0},
								[]any{alSym("call-void"), "rt_acr_uring_kick", alSym("sb")},
							},
						},
					},
					[]any{alSym("tailcall"), "rt_acr_upb_park_wk", alSym("sb"), alSym("w"), 0, alSym("wk")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_upb_ring_read",
			[]any{
				[]any{alSym("sbl"), alSym("i64")},
				[]any{alSym("w"), alSym("i64")},
				[]any{alSym("fd"), alSym("i64")},
				[]any{alSym("th"), alSym("i64")},
				[]any{alSym("stg"), alSym("i64")},
				[]any{alSym("max_b"), alSym("i64")},
				[]any{alSym("tmo_ms"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("rel"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{alSym(">"), alSym("tmo_ms"), 0},
							[]any{
								alSym("*"),
								[]any{alSym("if"), []any{alSym(">"), alSym("tmo_ms"), 86400000}, 86400000, alSym("tmo_ms")},
								1000000,
							},
							0,
						},
					},
				},
				[]any{
					alSym("call-void"),
					"rt_acr_upb_fill",
					alSym("w"),
					alSym("fd"),
					alSym("th"),
					27,
					alSym("rel"),
					0,
				},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 184, alSym("stg")},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), alSym("w")},
					192,
					[]any{alSym("if"), []any{alSym(">"), alSym("max_b"), 65536}, 65536, alSym("max_b")},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("tmo_ms"), 0},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 32, -1},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("=="), []any{alSym("and"), alSym("sbl"), 1}, 0},
						[]any{alSym("!="), alSym("rel"), 0},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("now"), alSym("i64"), []any{alSym("call"), "rt_acr_now_ns"}}},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 144, 0},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), alSym("w")},
							32,
							[]any{
								alSym("if"),
								[]any{alSym("<"), alSym("now"), 0},
								1,
								[]any{alSym("+"), alSym("now"), alSym("rel")},
							},
						},
					},
				},
				[]any{
					alSym("tailcall"),
					"rt_acr_upb_recv_locked",
					[]any{alSym("and"), alSym("sbl"), -2},
					alSym("w"),
					alSym("fd"),
					[]any{alSym("and"), alSym("sbl"), 1},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_upb_read_result",
			[]any{
				[]any{alSym("th"), alSym("i64")},
				[]any{alSym("rc0"), alSym("i64")},
				[]any{alSym("stg"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("rc"), alSym("i64"), alSym("rc0")},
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
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("=="), alSym("rc"), -2000},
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
					[]any{alSym("=="), alSym("rc"), -2000},
					[]any{alSym("ret"), []any{alSym("data"), "acr_d_reactor_empty"}},
				},
				[]any{alSym("if"), []any{alSym("<="), alSym("rc"), 0}, []any{alSym("ret"), []any{nil}}},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("out"),
							alSym("val"),
							[]any{alSym("call"), "rt_w1s_str_from_buf", alSym("stg"), alSym("rc")},
						},
					},
					[]any{alSym("ret"), alSym("out")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_upb_read_staged",
			[]any{
				[]any{alSym("th"), alSym("i64")},
				[]any{alSym("fd"), alSym("i64")},
				[]any{alSym("stg"), alSym("i64")},
				[]any{alSym("limit"), alSym("i64")},
				[]any{alSym("tmo_ms"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("rc"),
						alSym("i64"),
						[]any{alSym("call"), "rt_acr_upb_spill_take", alSym("th"), alSym("stg"), alSym("limit")},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("rc"), 0},
					[]any{alSym("tailcall"), "rt_acr_upb_read_result", alSym("th"), alSym("rc"), alSym("stg")},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("sbl"), alSym("i64"), []any{alSym("call"), "rt_acr_upb_begin", alSym("fd")}}},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("sbl"), 0},
						[]any{
							alSym("let"),
							[]any{
								[]any{alSym("w"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 208}}},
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
							},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tslot")}, 16, 0},
							[]any{
								alSym("set!"),
								alSym("rc"),
								[]any{
									alSym("call"),
									"rt_acr_upb_ring_read",
									alSym("sbl"),
									alSym("w"),
									alSym("fd"),
									alSym("th"),
									alSym("stg"),
									alSym("limit"),
									alSym("tmo_ms"),
								},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym("!="), alSym("rc"), -1000},
									[]any{alSym("!="), alSym("rc"), -105},
								},
								[]any{alSym("tailcall"), "rt_acr_upb_read_result", alSym("th"), alSym("rc"), alSym("stg")},
							},
						},
					},
				},
				[]any{
					alSym("set!"),
					alSym("rc"),
					[]any{alSym("call"), "rt_acr_upb_spill_take", alSym("th"), alSym("stg"), alSym("limit")},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("rc"), 0},
					[]any{alSym("tailcall"), "rt_acr_upb_read_result", alSym("th"), alSym("rc"), alSym("stg")},
				},
				[]any{alSym("ret"), []any{alSym("fix-word"), 0}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_upb_read_large",
			[]any{
				[]any{alSym("th"), alSym("i64")},
				[]any{alSym("fd"), alSym("i64")},
				[]any{alSym("limit"), alSym("i64")},
				[]any{alSym("tmo_ms"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("stg"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 65536}}}},
				[]any{
					alSym("ret"),
					[]any{
						alSym("call"),
						"rt_acr_upb_read_staged",
						alSym("th"),
						alSym("fd"),
						alSym("stg"),
						alSym("limit"),
						alSym("tmo_ms"),
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_upb_read",
			[]any{
				[]any{alSym("th"), alSym("i64")},
				[]any{alSym("fd"), alSym("i64")},
				[]any{alSym("max_b"), alSym("i64")},
				[]any{alSym("tmo_ms"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{
						alSym("=="),
						[]any{
							alSym("load-acq"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_uring_pbuf_on"}},
							0,
						},
						0,
					},
					[]any{alSym("=="), []any{alSym("call"), "rt_acr_upb_stream_p", alSym("th")}, 0},
				},
				[]any{alSym("ret"), []any{alSym("fix-word"), 0}},
			},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("sbuf"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 4096}}}},
				[]any{
					alSym("if"),
					[]any{alSym(">"), alSym("max_b"), 4096},
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("floor"), alSym("i64"), []any{alSym("tc-load"), alSym("stack-limit")}},
							[]any{
								alSym("limit"),
								alSym("i64"),
								[]any{alSym("if"), []any{alSym(">"), alSym("max_b"), 65536}, 65536, alSym("max_b")},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("!="), alSym("floor"), 0},
								[]any{alSym("u>"), alSym("sbuf"), []any{alSym("+"), alSym("floor"), 98304}},
							},
							[]any{
								alSym("tailcall"),
								"rt_acr_upb_read_large",
								alSym("th"),
								alSym("fd"),
								alSym("limit"),
								alSym("tmo_ms"),
							},
						},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("m"), alSym("i64"), []any{alSym("call"), "rt_acr_upb_stg_get"}}},
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("m"), 0},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("v"),
											alSym("val"),
											[]any{
												alSym("call"),
												"rt_acr_upb_read_staged",
												alSym("th"),
												alSym("fd"),
												alSym("m"),
												alSym("limit"),
												alSym("tmo_ms"),
											},
										},
									},
									[]any{alSym("call-void"), "rt_acr_upb_stg_put", alSym("m")},
									[]any{alSym("ret"), alSym("v")},
								},
							},
						},
					},
				},
				[]any{
					alSym("ret"),
					[]any{
						alSym("call"),
						"rt_acr_upb_read_staged",
						alSym("th"),
						alSym("fd"),
						alSym("sbuf"),
						[]any{alSym("if"), []any{alSym(">"), alSym("max_b"), 4096}, 4096, alSym("max_b")},
						alSym("tmo_ms"),
					},
				},
			},
		},
	}
}

// Return the spill routines: a retired ring hands every undelivered stash and end to its handle's
// slot +32 so the next read (or splice) of that handle consumes them before the socket.
// local
func xaAcrUpbSpillRoutines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_upb_spill_all_locked",
			[]any{[]any{alSym("r"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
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
						alSym("hi0"),
						alSym("i64"),
						[]any{
							alSym("load-acq"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_tcp_fd_hi"}},
							0,
						},
					},
					[]any{
						alSym("hi"),
						alSym("i64"),
						[]any{alSym("if"), []any{alSym("u>"), alSym("hi0"), 1048576}, 1048576, alSym("hi0")},
					},
					[]any{alSym("i"), alSym("i64"), 0},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("=="), alSym("tbl"), 0},
						[]any{
							alSym("=="),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4064},
							0,
						},
					},
					[]any{alSym("ret")},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("i"), alSym("hi")},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("ep"),
								alSym("i64"),
								[]any{alSym("+"), alSym("tbl"), []any{alSym("shl"), alSym("i"), 6}},
							},
							[]any{
								alSym("fd"),
								alSym("i64"),
								[]any{
									alSym("-"),
									[]any{
										alSym("and"),
										[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ep")}, 8},
										2097151,
									},
									1,
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("and"), []any{alSym(">="), alSym("fd"), 0}, []any{alSym("u<"), alSym("fd"), 65536}},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("e"), alSym("i64"), []any{alSym("call"), "rt_acr_upb_ent", alSym("r"), alSym("fd")}}},
								[]any{
									alSym("if"),
									[]any{
										alSym("or"),
										[]any{
											alSym("!="),
											[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("e")}, 8},
											[]any{alSym("trunc"), alSym("i32"), 0},
										},
										[]any{
											alSym("!="),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("e")}, 24},
											0,
										},
									},
									[]any{
										alSym("call-void"),
										"rt_acr_upb_spill_put_locked",
										alSym("r"),
										alSym("e"),
										alSym("i"),
										alSym("fd"),
									},
								},
							},
						},
					},
					[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_upb_spill_put_locked",
			[]any{
				[]any{alSym("r"), alSym("i64")},
				[]any{alSym("e"), alSym("i64")},
				[]any{alSym("i"), alSym("i64")},
				[]any{alSym("fd"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("meta"),
						alSym("i64"),
						[]any{
							alSym("+"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4064},
							4096,
						},
					},
					[]any{
						alSym("bid"),
						alSym("i64"),
						[]any{
							alSym("zext"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("e")}, 8},
						},
					},
					[]any{
						alSym("n"),
						alSym("i64"),
						[]any{
							alSym("-"),
							0,
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("e")}, 16},
						},
					},
					[]any{
						alSym("ep"),
						alSym("i64"),
						[]any{
							alSym("+"),
							[]any{
								alSym("load-acq"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_tcp_fd_tbl"}},
								0,
							},
							[]any{alSym("shl"), alSym("i"), 6},
						},
					},
					[]any{alSym("lk"), alSym("i64"), []any{alSym("call"), "rt_acr_tcp_fd_lock_ptr", alSym("i")}},
					[]any{
						alSym("end"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("e")}, 24},
					},
				},
				[]any{
					alSym("while"),
					[]any{alSym("!="), alSym("bid"), 0},
					[]any{
						alSym("set!"),
						alSym("n"),
						[]any{
							alSym("+"),
							alSym("n"),
							[]any{
								alSym("zext"),
								alSym("i64"),
								[]any{
									alSym("load"),
									alSym("i32"),
									[]any{
										alSym("i64->ptr"),
										[]any{alSym("+"), alSym("meta"), []any{alSym("shl"), []any{alSym("-"), alSym("bid"), 1}, 3}},
									},
									4,
								},
							},
						},
					},
					[]any{
						alSym("set!"),
						alSym("bid"),
						[]any{
							alSym("zext"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i32"),
								[]any{
									alSym("i64->ptr"),
									[]any{alSym("+"), alSym("meta"), []any{alSym("shl"), []any{alSym("-"), alSym("bid"), 1}, 3}},
								},
								0,
							},
						},
					},
				},
				[]any{alSym("call-void"), "rt_spin_lock", alSym("lk")},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{
							alSym("!="),
							[]any{
								alSym("and"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ep")}, 8},
								2097151,
							},
							[]any{alSym("+"), alSym("fd"), 1},
						},
						[]any{
							alSym("!="),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ep")}, 24},
							1,
						},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_spin_unlock", alSym("lk")},
						[]any{alSym("ret")},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("old"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ep")}, 32},
						},
						[]any{
							alSym("olen"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{alSym("u>"), alSym("old"), 1},
								[]any{
									alSym("-"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("old")}, 8},
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("old")}, 16},
								},
								0,
							},
						},
						[]any{
							alSym("sz"),
							alSym("i64"),
							[]any{
								alSym("and"),
								[]any{alSym("+"), []any{alSym("+"), alSym("n"), alSym("olen")}, 4127},
								-4096,
							},
						},
						[]any{
							alSym("p"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("old"), 1},
								0,
								[]any{alSym("sys"), alSym("mmap"), 0, alSym("sz"), 3, 34, -1, 0},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("or"), []any{alSym("<="), alSym("p"), 0}, []any{alSym("u>"), alSym("p"), -4096}},
						[]any{
							alSym("progn"),
							[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ep")}, 32, 1},
							[]any{alSym("set!"), alSym("p"), 0},
						},
						[]any{
							alSym("progn"),
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("p")}, 0, alSym("sz")},
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), alSym("p")},
								8,
								[]any{alSym("+"), alSym("n"), alSym("olen")},
							},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("p")}, 16, 0},
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), alSym("p")},
								24,
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("end"), 0},
									alSym("end"),
									[]any{
										alSym("if"),
										[]any{alSym("u>"), alSym("old"), 1},
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("old")}, 24},
										0,
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym(">"), alSym("olen"), 0},
								[]any{
									alSym("memcpy"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("p"), 32}},
									[]any{
										alSym("i64->ptr"),
										[]any{
											alSym("+"),
											[]any{alSym("+"), alSym("old"), 32},
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("old")}, 16},
										},
									},
									alSym("olen"),
								},
							},
							[]any{
								alSym("call"),
								"rt_acr_upb_take_locked",
								alSym("r"),
								alSym("e"),
								[]any{alSym("+"), []any{alSym("+"), alSym("p"), 32}, alSym("olen")},
								alSym("n"),
							},
							[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ep")}, 32, alSym("p")},
						},
					},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("e")}, 24, 0},
					[]any{alSym("call-void"), "rt_spin_unlock", alSym("lk")},
					[]any{
						alSym("if"),
						[]any{alSym("u>"), alSym("old"), 1},
						[]any{
							alSym("sys-void"),
							alSym("munmap"),
							alSym("old"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("old")}, 0},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_upb_spill_take",
			[]any{
				[]any{alSym("th"), alSym("i64")},
				[]any{alSym("dst"), alSym("i64")},
				[]any{alSym("max"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("ep"),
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
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("=="),
						[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ep")}, 32},
						0,
					},
					[]any{alSym("ret"), 0},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("lk"), alSym("i64"), []any{alSym("call"), "rt_acr_tcp_fd_lock_ptr", alSym("th")}},
						[]any{alSym("rc"), alSym("i64"), 0},
						[]any{alSym("dead"), alSym("i64"), 0},
					},
					[]any{alSym("call-void"), "rt_spin_lock", alSym("lk")},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("p"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ep")}, 32},
							},
						},
						[]any{alSym("if"), []any{alSym("=="), alSym("p"), 1}, []any{alSym("set!"), alSym("rc"), -5}},
						[]any{
							alSym("if"),
							[]any{alSym("u>"), alSym("p"), 1},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("off"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("p")}, 16},
									},
									[]any{
										alSym("left"),
										alSym("i64"),
										[]any{
											alSym("-"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("p")}, 8},
											alSym("off"),
										},
									},
									[]any{
										alSym("k"),
										alSym("i64"),
										[]any{alSym("if"), []any{alSym(">"), alSym("left"), alSym("max")}, alSym("max"), alSym("left")},
									},
									[]any{
										alSym("end"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("p")}, 24},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym(">"), alSym("k"), 0},
									[]any{
										alSym("memcpy"),
										[]any{alSym("i64->ptr"), alSym("dst")},
										[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("+"), alSym("p"), 32}, alSym("off")}},
										alSym("k"),
									},
								},
								[]any{
									alSym("store"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), alSym("p")},
									16,
									[]any{alSym("+"), alSym("off"), alSym("k")},
								},
								[]any{
									alSym("set!"),
									alSym("rc"),
									[]any{
										alSym("if"),
										[]any{alSym(">"), alSym("k"), 0},
										alSym("k"),
										[]any{alSym("if"), []any{alSym("=="), alSym("end"), 1}, -2000, alSym("end")},
									},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("or"),
										[]any{alSym("=="), alSym("k"), 0},
										[]any{
											alSym("and"),
											[]any{alSym("=="), alSym("k"), alSym("left")},
											[]any{alSym("=="), alSym("end"), 0},
										},
									},
									[]any{
										alSym("progn"),
										[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ep")}, 32, 0},
										[]any{alSym("set!"), alSym("dead"), alSym("p")},
									},
								},
							},
						},
					},
					[]any{alSym("call-void"), "rt_spin_unlock", alSym("lk")},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("dead"), 0},
						[]any{
							alSym("sys-void"),
							alSym("munmap"),
							alSym("dead"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("dead")}, 0},
						},
					},
					[]any{alSym("ret"), alSym("rc")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_upb_spill_drop",
			[]any{[]any{alSym("ep"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("kind"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ep")}, 24},
					},
					[]any{
						alSym("p"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ep")}, 32},
					},
				},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ep")}, 32, 0},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ep")}, 40, 0},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("kind"), 0},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("p"), 0},
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_acr_upb_accept_clear_locked", 0, alSym("p")},
							[]any{alSym("sys-void"), alSym("munmap"), alSym("p"), 266240},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("u>"), alSym("p"), 1},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("kind"), 2},
							[]any{alSym("call-void"), "rt_acr_udp_free_fifo", alSym("p")},
							[]any{
								alSym("sys-void"),
								alSym("munmap"),
								alSym("p"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("p")}, 0},
							},
						},
					},
				},
			},
		},
	}
}

// Return the splice routines: rt_acr_tcp_xfer op 2's relay, which first hands the source's
// completion-path bytes over and disarms its RECV so splice(2) never skips or races them.
// local
func xaAcrUpbSpliceRoutines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_upb_relay",
			[]any{
				[]any{alSym("th"), alSym("i64")},
				[]any{alSym("fd"), alSym("i64")},
				[]any{alSym("sh"), alSym("i64")},
				[]any{alSym("stg"), alSym("i64")},
				[]any{alSym("n"), alSym("i64")},
				[]any{alSym("stp"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("off"), alSym("i64"), 0},
					[]any{
						alSym("tmo_ms"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("stp")}, 0},
					},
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
									[]any{alSym("+"), alSym("stg"), alSym("off")},
									[]any{alSym("-"), alSym("n"), alSym("off")},
									16448,
									0,
									0,
								},
							},
						},
						[]any{alSym("if"), []any{alSym("=="), alSym("rc"), -4}, []any{alSym("continue")}},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("rc"), -11},
							[]any{
								alSym("progn"),
								[]any{alSym("if"), []any{alSym("=="), alSym("tmo_ms"), 0}, []any{alSym("ret"), 0}},
								[]any{
									alSym("let-mv"),
									[]any{[]any{alSym("wr"), alSym("i64")}, []any{alSym("d2"), alSym("i64")}},
									[]any{
										alSym("call"),
										"rt_acr_reactor_wait_op",
										alSym("fd"),
										4,
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("stp")}, 8},
										alSym("tmo_ms"),
										[]any{alSym("+"), alSym("th"), 1},
										[]any{alSym("+"), alSym("sh"), 1},
									},
									[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("stp")}, 8, alSym("d2")},
									[]any{alSym("if"), []any{alSym("<="), alSym("wr"), 0}, []any{alSym("ret"), 0}},
								},
								[]any{alSym("continue")},
							},
						},
						[]any{alSym("if"), []any{alSym("<="), alSym("rc"), 0}, []any{alSym("ret"), 0}},
						[]any{alSym("set!"), alSym("off"), []any{alSym("+"), alSym("off"), alSym("rc")}},
					},
				},
				[]any{alSym("ret"), 1},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_upb_detach_read",
			[]any{
				[]any{alSym("sh"), alSym("i64")},
				[]any{alSym("sfd"), alSym("i64")},
				[]any{alSym("w"), alSym("i64")},
				[]any{alSym("stg"), alSym("i64")},
				[]any{alSym("want"), alSym("i64")},
				[]any{alSym("stp"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("sbl"), alSym("i64"), []any{alSym("call"), "rt_acr_upb_begin", alSym("sfd")}},
					[]any{
						alSym("dl"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("stp")}, 8},
					},
				},
				[]any{alSym("if"), []any{alSym("=="), alSym("sbl"), 0}, []any{alSym("ret"), -1000}},
				[]any{
					alSym("call-void"),
					"rt_acr_upb_fill",
					alSym("w"),
					alSym("sfd"),
					alSym("sh"),
					27,
					0,
					[]any{alSym("if"), []any{alSym("<"), alSym("dl"), 0}, 0, alSym("dl")},
				},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 168, 1},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 184, alSym("stg")},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 192, alSym("want")},
				[]any{
					alSym("if"),
					[]any{
						alSym("=="),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("stp")}, 0},
						0,
					},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 32, -1},
				},
				[]any{
					alSym("tailcall"),
					"rt_acr_upb_recv_locked",
					[]any{alSym("and"), alSym("sbl"), -2},
					alSym("w"),
					alSym("sfd"),
					[]any{alSym("and"), alSym("sbl"), 1},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_upb_splice_pre",
			[]any{
				[]any{alSym("th"), alSym("i64")},
				[]any{alSym("fd"), alSym("i64")},
				[]any{alSym("sh"), alSym("i64")},
				[]any{alSym("sfd"), alSym("i64")},
				[]any{alSym("cnt"), alSym("i64")},
				[]any{alSym("stp"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64"), alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{
						alSym("=="),
						[]any{
							alSym("load-acq"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_uring_pbuf_on"}},
							0,
						},
						0,
					},
					[]any{alSym("=="), []any{alSym("call"), "rt_acr_upb_stream_p", alSym("sh")}, 0},
				},
				[]any{alSym("ret"), 0, 0},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("w"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 208}}},
					[]any{alSym("stg"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 4096}}},
					[]any{alSym("act"), alSym("i64"), []any{alSym("call"), "rt_acr_current_actor"}},
					[]any{
						alSym("ep"),
						alSym("i64"),
						[]any{
							alSym("+"),
							[]any{
								alSym("load-acq"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_tcp_fd_tbl"}},
								0,
							},
							[]any{alSym("shl"), []any{alSym("and"), alSym("sh"), 1048575}, 6},
						},
					},
					[]any{alSym("tot"), alSym("i64"), 0},
				},
				[]any{
					alSym("while"),
					[]any{
						alSym("or"),
						[]any{alSym("<"), alSym("cnt"), 0},
						[]any{alSym("<"), alSym("tot"), alSym("cnt")},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("=="),
							[]any{
								alSym("call"),
								"rt_acr_xfer_live",
								alSym("act"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("stp")}, 8},
							},
							0,
						},
						[]any{alSym("ret"), alSym("tot"), 2},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("want"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{
										alSym("or"),
										[]any{alSym("<"), alSym("cnt"), 0},
										[]any{alSym(">"), []any{alSym("-"), alSym("cnt"), alSym("tot")}, 4096},
									},
									4096,
									[]any{alSym("-"), alSym("cnt"), alSym("tot")},
								},
							},
							[]any{
								alSym("sp"),
								alSym("i64"),
								[]any{alSym("call"), "rt_acr_upb_spill_take", alSym("sh"), alSym("stg"), alSym("want")},
							},
							[]any{
								alSym("rc"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("sp"), 0},
									alSym("sp"),
									[]any{
										alSym("call"),
										"rt_acr_upb_detach_read",
										alSym("sh"),
										alSym("sfd"),
										alSym("w"),
										alSym("stg"),
										alSym("want"),
										alSym("stp"),
									},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("=="), alSym("rc"), -1000},
								[]any{alSym("=="), alSym("rc"), -105},
							},
							[]any{
								alSym("progn"),
								[]any{
									alSym("if"),
									[]any{
										alSym("=="),
										[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ep")}, 32},
										0,
									},
									[]any{alSym("ret"), alSym("tot"), 0},
								},
								[]any{alSym("continue")},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("rc"), -2000},
							[]any{
								alSym("ret"),
								alSym("tot"),
								[]any{
									alSym("if"),
									[]any{
										alSym("or"),
										[]any{alSym("=="), []any{alSym("call"), "rt_acr_tcp_fd_live_p", alSym("sh")}, 0},
										[]any{alSym("=="), []any{alSym("call"), "rt_acr_tcp_fd_live_p", alSym("th")}, 0},
									},
									2,
									1,
								},
							},
						},
						[]any{alSym("if"), []any{alSym("<="), alSym("rc"), 0}, []any{alSym("ret"), alSym("tot"), 2}},
						[]any{
							alSym("if"),
							[]any{
								alSym("=="),
								[]any{
									alSym("call"),
									"rt_acr_upb_relay",
									alSym("th"),
									alSym("fd"),
									alSym("sh"),
									alSym("stg"),
									alSym("rc"),
									alSym("stp"),
								},
								0,
							},
							[]any{alSym("ret"), alSym("tot"), 2},
						},
						[]any{alSym("set!"), alSym("tot"), []any{alSym("+"), alSym("tot"), alSym("rc")}},
					},
				},
				[]any{alSym("ret"), alSym("tot"), 1},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_tcp_splice_impl",
			[]any{
				[]any{alSym("th"), alSym("i64")},
				[]any{alSym("fd"), alSym("i64")},
				[]any{alSym("sh"), alSym("i64")},
				[]any{alSym("sfd"), alSym("i64")},
				[]any{alSym("cnt"), alSym("i64")},
				[]any{alSym("tmo_ms"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("stp"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 24}}},
					[]any{alSym("dl"), alSym("i64"), []any{alSym("call"), "rt_acr_xfer_deadline", alSym("tmo_ms")}},
				},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("stp")}, 0, alSym("tmo_ms")},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("stp")}, 8, alSym("dl")},
				[]any{
					alSym("let-mv"),
					[]any{[]any{alSym("pre"), alSym("i64")}, []any{alSym("pst"), alSym("i64")}},
					[]any{
						alSym("call"),
						"rt_acr_upb_splice_pre",
						alSym("th"),
						alSym("fd"),
						alSym("sh"),
						alSym("sfd"),
						alSym("cnt"),
						alSym("stp"),
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("pst"), 0},
						[]any{alSym("ret"), []any{alSym("if"), []any{alSym("=="), alSym("pst"), 1}, alSym("pre"), -1}},
					},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("stp")}, 16, alSym("pre")},
					[]any{
						alSym("ret"),
						[]any{
							alSym("call"),
							"rt_acr_upb_splice_pipe",
							alSym("th"),
							alSym("fd"),
							alSym("sh"),
							alSym("sfd"),
							alSym("cnt"),
							alSym("stp"),
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_upb_splice_pipe",
			[]any{
				[]any{alSym("th"), alSym("i64")},
				[]any{alSym("fd"), alSym("i64")},
				[]any{alSym("sh"), alSym("i64")},
				[]any{alSym("sfd"), alSym("i64")},
				[]any{alSym("cnt"), alSym("i64")},
				[]any{alSym("stp"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("pfds"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 8}}},
					[]any{
						alSym("tmo_ms"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("stp")}, 0},
					},
					[]any{
						alSym("deadline"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("stp")}, 8},
					},
					[]any{alSym("act"), alSym("i64"), []any{alSym("call"), "rt_acr_current_actor"}},
					[]any{alSym("prc"), alSym("i64"), []any{alSym("sys"), alSym("pipe2"), alSym("pfds"), 526336}},
				},
				[]any{alSym("if"), []any{alSym("<"), alSym("prc"), 0}, []any{alSym("ret"), -1}},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("pr"),
							alSym("i64"),
							[]any{
								alSym("zext"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("pfds")}, 0},
							},
						},
						[]any{
							alSym("pw"),
							alSym("i64"),
							[]any{
								alSym("zext"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("pfds")}, 4},
							},
						},
						[]any{
							alSym("tot"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("stp")}, 16},
						},
						[]any{alSym("inpipe"), alSym("i64"), 0},
						[]any{alSym("eof"), alSym("i64"), 0},
						[]any{alSym("ok"), alSym("i64"), 1},
					},
					[]any{
						alSym("while"),
						[]any{alSym("!="), alSym("ok"), 0},
						[]any{
							alSym("if"),
							[]any{alSym("=="), []any{alSym("call"), "rt_acr_xfer_live", alSym("act"), alSym("deadline")}, 0},
							[]any{alSym("progn"), []any{alSym("set!"), alSym("ok"), 0}, []any{alSym("break")}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("inpipe"), 0},
							[]any{
								alSym("progn"),
								[]any{
									alSym("if"),
									[]any{
										alSym("or"),
										[]any{alSym("!="), alSym("eof"), 0},
										[]any{
											alSym("and"),
											[]any{alSym(">="), alSym("cnt"), 0},
											[]any{alSym(">="), alSym("tot"), alSym("cnt")},
										},
									},
									[]any{alSym("break")},
								},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("want"),
											alSym("i64"),
											[]any{
												alSym("if"),
												[]any{
													alSym("or"),
													[]any{alSym("<"), alSym("cnt"), 0},
													[]any{alSym(">"), []any{alSym("-"), alSym("cnt"), alSym("tot")}, 65536},
												},
												65536,
												[]any{alSym("-"), alSym("cnt"), alSym("tot")},
											},
										},
									},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("rc"),
												alSym("i64"),
												[]any{alSym("call"), "rt_acr_sys_splice", alSym("sfd"), 0, alSym("pw"), 0, alSym("want"), 3},
											},
										},
										[]any{alSym("if"), []any{alSym("=="), alSym("rc"), -4}, []any{alSym("continue")}},
										[]any{
											alSym("if"),
											[]any{alSym("=="), alSym("rc"), -11},
											[]any{
												alSym("progn"),
												[]any{
													alSym("if"),
													[]any{alSym("=="), alSym("tmo_ms"), 0},
													[]any{alSym("progn"), []any{alSym("set!"), alSym("ok"), 0}, []any{alSym("break")}},
												},
												[]any{
													alSym("let-mv"),
													[]any{[]any{alSym("wr"), alSym("i64")}, []any{alSym("d2"), alSym("i64")}},
													[]any{
														alSym("call"),
														"rt_acr_reactor_wait_op",
														alSym("sfd"),
														1,
														alSym("deadline"),
														alSym("tmo_ms"),
														[]any{alSym("+"), alSym("sh"), 1},
														[]any{alSym("+"), alSym("th"), 1},
													},
													[]any{alSym("set!"), alSym("deadline"), alSym("d2")},
													[]any{alSym("if"), []any{alSym("<="), alSym("wr"), 0}, []any{alSym("set!"), alSym("ok"), 0}},
												},
												[]any{alSym("continue")},
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym("=="), alSym("rc"), 0},
											[]any{
												alSym("if"),
												[]any{
													alSym("or"),
													[]any{alSym("=="), []any{alSym("call"), "rt_acr_tcp_fd_live_p", alSym("sh")}, 0},
													[]any{alSym("=="), []any{alSym("call"), "rt_acr_tcp_fd_live_p", alSym("th")}, 0},
												},
												[]any{alSym("progn"), []any{alSym("set!"), alSym("ok"), 0}, []any{alSym("break")}},
												[]any{alSym("progn"), []any{alSym("set!"), alSym("eof"), 1}, []any{alSym("continue")}},
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym("<"), alSym("rc"), 0},
											[]any{alSym("progn"), []any{alSym("set!"), alSym("ok"), 0}, []any{alSym("break")}},
										},
										[]any{alSym("set!"), alSym("inpipe"), alSym("rc")},
									},
								},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("rc"),
										alSym("i64"),
										[]any{alSym("call"), "rt_acr_sys_splice", alSym("pr"), 0, alSym("fd"), 0, alSym("inpipe"), 3},
									},
								},
								[]any{alSym("if"), []any{alSym("=="), alSym("rc"), -4}, []any{alSym("continue")}},
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("rc"), -11},
									[]any{
										alSym("progn"),
										[]any{
											alSym("if"),
											[]any{alSym("=="), alSym("tmo_ms"), 0},
											[]any{alSym("progn"), []any{alSym("set!"), alSym("ok"), 0}, []any{alSym("break")}},
										},
										[]any{
											alSym("let-mv"),
											[]any{[]any{alSym("wr"), alSym("i64")}, []any{alSym("d2"), alSym("i64")}},
											[]any{
												alSym("call"),
												"rt_acr_reactor_wait_op",
												alSym("fd"),
												4,
												alSym("deadline"),
												alSym("tmo_ms"),
												[]any{alSym("+"), alSym("th"), 1},
												[]any{alSym("+"), alSym("sh"), 1},
											},
											[]any{alSym("set!"), alSym("deadline"), alSym("d2")},
											[]any{alSym("if"), []any{alSym("<="), alSym("wr"), 0}, []any{alSym("set!"), alSym("ok"), 0}},
										},
										[]any{alSym("continue")},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("<="), alSym("rc"), 0},
									[]any{alSym("progn"), []any{alSym("set!"), alSym("ok"), 0}, []any{alSym("break")}},
								},
								[]any{alSym("set!"), alSym("inpipe"), []any{alSym("-"), alSym("inpipe"), alSym("rc")}},
								[]any{alSym("set!"), alSym("tot"), []any{alSym("+"), alSym("tot"), alSym("rc")}},
							},
						},
					},
					[]any{alSym("sys-void"), alSym("close"), alSym("pr")},
					[]any{alSym("sys-void"), alSym("close"), alSym("pw")},
					[]any{alSym("ret"), []any{alSym("if"), []any{alSym("!="), alSym("ok"), 0}, alSym("tot"), -1}},
				},
			},
		},
	}
}

// Return the staging slab pool: a lock-free array of up to 128 cached 64 KiB mappings (default 4 MiB, set by
// ALIEN_ACR_URING_SEND_POOL_CAP in bytes, 0 disables) so > 4 KiB io_uring writes and large reads map nothing per call.
// local
func xaAcrUpbStgRoutines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_upb_stg_get",
			nil,
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("n"),
						alSym("i64"),
						[]any{
							alSym("-"),
							[]any{
								alSym("load-acq"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_upb_stg_cap"}},
								0,
							},
							1,
						},
					},
					[]any{alSym("base"), alSym("i64"), []any{alSym("sym-addr"), "acr_upb_stg_slots"}},
					[]any{alSym("i"), alSym("i64"), 0},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("i"), alSym("n")},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("sp"),
								alSym("i64"),
								[]any{alSym("+"), alSym("base"), []any{alSym("shl"), alSym("i"), 3}},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("!="),
								[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sp")}, 0},
								0,
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("p"),
										alSym("i64"),
										[]any{alSym("xchg"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sp")}, 0, 0},
									},
								},
								[]any{alSym("if"), []any{alSym("!="), alSym("p"), 0}, []any{alSym("ret"), alSym("p")}},
							},
						},
					},
					[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("m"), alSym("i64"), []any{alSym("sys"), alSym("mmap"), 0, 65536, 3, 34, -1, 0}}},
					[]any{
						alSym("if"),
						[]any{alSym("or"), []any{alSym("<="), alSym("m"), 0}, []any{alSym("u>"), alSym("m"), -4096}},
						[]any{alSym("ret"), 0},
					},
					[]any{
						alSym("xadd"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_upb_stg_miss"}},
						0,
						1,
					},
					[]any{alSym("ret"), alSym("m")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_upb_stg_put",
			[]any{[]any{alSym("p"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("if"), []any{alSym("=="), alSym("p"), 0}, []any{alSym("ret")}},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("n"),
						alSym("i64"),
						[]any{
							alSym("-"),
							[]any{
								alSym("load-acq"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_upb_stg_cap"}},
								0,
							},
							1,
						},
					},
					[]any{alSym("base"), alSym("i64"), []any{alSym("sym-addr"), "acr_upb_stg_slots"}},
					[]any{alSym("i"), alSym("i64"), 0},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("i"), alSym("n")},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("sp"),
								alSym("i64"),
								[]any{alSym("+"), alSym("base"), []any{alSym("shl"), alSym("i"), 3}},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("=="),
								[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sp")}, 0},
								0,
							},
							[]any{
								alSym("let-mv"),
								[]any{[]any{alSym("_old"), alSym("i64")}, []any{alSym("ok"), alSym("b1")}},
								[]any{alSym("cas"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sp")}, 0, 0, alSym("p")},
								[]any{alSym("if"), alSym("ok"), []any{alSym("ret")}},
							},
						},
					},
					[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
				},
				[]any{alSym("sys-void"), alSym("munmap"), alSym("p"), 65536},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_upb_stg_drain",
			nil,
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("base"), alSym("i64"), []any{alSym("sym-addr"), "acr_upb_stg_slots"}},
					[]any{alSym("i"), alSym("i64"), 0},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("i"), 128},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("p"),
								alSym("i64"),
								[]any{
									alSym("xchg"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("base"), []any{alSym("shl"), alSym("i"), 3}}},
									0,
									0,
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("p"), 0},
							[]any{alSym("sys-void"), alSym("munmap"), alSym("p"), 65536},
						},
					},
					[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
				},
				[]any{alSym("ret")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_upb_stg_cached",
			nil,
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("base"), alSym("i64"), []any{alSym("sym-addr"), "acr_upb_stg_slots"}},
					[]any{alSym("i"), alSym("i64"), 0},
					[]any{alSym("c"), alSym("i64"), 0},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("i"), 128},
					[]any{
						alSym("if"),
						[]any{
							alSym("!="),
							[]any{
								alSym("load-acq"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("base"), []any{alSym("shl"), alSym("i"), 3}}},
								0,
							},
							0,
						},
						[]any{alSym("set!"), alSym("c"), []any{alSym("+"), alSym("c"), 1}},
					},
					[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
				},
				[]any{alSym("ret"), alSym("c")},
			},
		},
	}
}

// Return the SEND routines: staged chunk loop, the write hook and the synchronous tail
// that finishes a write whose ring retired mid-transfer without resending any byte.
// local
func xaAcrUpbSendRoutines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_upb_send_loop",
			[]any{
				[]any{alSym("sb"), alSym("i64")},
				[]any{alSym("th"), alSym("i64")},
				[]any{alSym("fd"), alSym("i64")},
				[]any{alSym("data"), alSym("val")},
				[]any{alSym("tmo_ms"), alSym("i64")},
				[]any{alSym("stg"), alSym("i64")},
				[]any{alSym("off0"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64"), alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("slen"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("data")}, 2}},
							8,
						},
					},
					[]any{
						alSym("cap"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{alSym(">"), []any{alSym("-"), alSym("slen"), alSym("off0")}, 4096},
							65536,
							4096,
						},
					},
					[]any{alSym("w"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 208}}},
					[]any{alSym("lk"), alSym("i64"), alSym("sb")},
					[]any{alSym("off"), alSym("i64"), alSym("off0")},
					[]any{alSym("deadline"), alSym("i64"), -1},
					[]any{alSym("first"), alSym("i64"), 1},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("off"), alSym("slen")},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("chunk"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{alSym(">"), []any{alSym("-"), alSym("slen"), alSym("off")}, alSym("cap")},
									alSym("cap"),
									[]any{alSym("-"), alSym("slen"), alSym("off")},
								},
							},
							[]any{alSym("sent"), alSym("i64"), 0},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("off"), alSym("off0")},
							[]any{
								alSym("memcpy"),
								[]any{alSym("i64->ptr"), alSym("stg")},
								[]any{
									alSym("i64->ptr"),
									[]any{
										alSym("+"),
										[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("data")}, 2}, 16},
										alSym("off"),
									},
								},
								alSym("chunk"),
							},
						},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("sent"), alSym("chunk")},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("rel"), alSym("i64"), 0}, []any{alSym("dl"), alSym("i64"), 0}},
								[]any{
									alSym("if"),
									[]any{alSym(">"), alSym("tmo_ms"), 0},
									[]any{
										alSym("if"),
										[]any{alSym("!="), alSym("first"), 0},
										[]any{
											alSym("set!"),
											alSym("rel"),
											[]any{
												alSym("*"),
												[]any{alSym("if"), []any{alSym(">"), alSym("tmo_ms"), 86400000}, 86400000, alSym("tmo_ms")},
												1000000,
											},
										},
										[]any{
											alSym("let-mv"),
											[]any{[]any{alSym("d2"), alSym("i64")}, []any{alSym("w2"), alSym("i64")}},
											[]any{alSym("call"), "rt_acr_net_wait_dl", alSym("deadline"), alSym("tmo_ms")},
											[]any{alSym("set!"), alSym("deadline"), alSym("d2")},
											[]any{alSym("set!"), alSym("dl"), alSym("w2")},
										},
									},
								},
								[]any{alSym("set!"), alSym("first"), 0},
								[]any{
									alSym("if"),
									[]any{alSym("<"), alSym("dl"), 0},
									[]any{alSym("ret"), []any{alSym("+"), alSym("off"), alSym("sent")}, 1},
								},
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("lk"), 0},
									[]any{
										alSym("let"),
										[]any{[]any{alSym("b"), alSym("i64"), []any{alSym("call"), "rt_acr_upb_begin_mode", alSym("fd"), 2}}},
										[]any{
											alSym("if"),
											[]any{alSym("=="), []any{alSym("and"), alSym("b"), 1}, 0},
											[]any{
												alSym("progn"),
												[]any{
													alSym("if"),
													[]any{alSym("!="), alSym("b"), 0},
													[]any{alSym("call-void"), "rt_spin_unlock", alSym("b")},
												},
												[]any{alSym("ret"), []any{alSym("+"), alSym("off"), alSym("sent")}, 2},
											},
										},
										[]any{alSym("set!"), alSym("lk"), []any{alSym("and"), alSym("b"), -2}},
									},
								},
								[]any{
									alSym("call-void"),
									"rt_acr_upb_fill",
									alSym("w"),
									alSym("fd"),
									alSym("th"),
									26,
									alSym("rel"),
									alSym("dl"),
								},
								[]any{
									alSym("store"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), alSym("w")},
									184,
									[]any{alSym("+"), alSym("stg"), alSym("sent")},
								},
								[]any{
									alSym("store"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), alSym("w")},
									192,
									[]any{alSym("-"), alSym("chunk"), alSym("sent")},
								},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("rc"),
											alSym("i64"),
											[]any{alSym("call"), "rt_acr_upb_park", alSym("lk"), alSym("w"), 0},
										},
									},
									[]any{alSym("set!"), alSym("lk"), 0},
									[]any{
										alSym("if"),
										[]any{
											alSym("and"),
											[]any{alSym("!="), alSym("rel"), 0},
											[]any{
												alSym("=="),
												[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 144},
												0,
											},
										},
										[]any{
											alSym("set!"),
											alSym("deadline"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 32},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("rc"), -1000},
										[]any{alSym("ret"), []any{alSym("+"), alSym("off"), alSym("sent")}, 2},
									},
									[]any{
										alSym("if"),
										[]any{alSym("<="), alSym("rc"), 0},
										[]any{alSym("ret"), []any{alSym("+"), alSym("off"), alSym("sent")}, 1},
									},
									[]any{alSym("set!"), alSym("sent"), []any{alSym("+"), alSym("sent"), alSym("rc")}},
								},
							},
						},
						[]any{alSym("set!"), alSym("off"), []any{alSym("+"), alSym("off"), alSym("chunk")}},
					},
				},
				[]any{alSym("ret"), alSym("off"), 0},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_upb_send_sync",
			[]any{
				[]any{alSym("th"), alSym("i64")},
				[]any{alSym("fd"), alSym("i64")},
				[]any{alSym("data"), alSym("val")},
				[]any{alSym("off0"), alSym("i64")},
				[]any{alSym("tmo_ms"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("slen"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("data")}, 2}},
							8,
						},
					},
					[]any{alSym("off"), alSym("i64"), alSym("off0")},
					[]any{alSym("deadline"), alSym("i64"), -1},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("off"), alSym("slen")},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("p"),
								alSym("i64"),
								[]any{
									alSym("+"),
									[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("data")}, 2}, 16},
									alSym("off"),
								},
							},
							[]any{
								alSym("rc"),
								alSym("i64"),
								[]any{
									alSym("sys"),
									alSym("sendto"),
									alSym("fd"),
									alSym("p"),
									[]any{alSym("-"), alSym("slen"), alSym("off")},
									16448,
									0,
									0,
								},
							},
						},
						[]any{alSym("if"), []any{alSym("=="), alSym("rc"), -4}, []any{alSym("continue")}},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("rc"), -11},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("wdl"), alSym("i64"), -1}},
								[]any{alSym("if"), []any{alSym("=="), alSym("tmo_ms"), 0}, []any{alSym("ret"), -1}},
								[]any{
									alSym("if"),
									[]any{alSym(">"), alSym("tmo_ms"), 0},
									[]any{
										alSym("let-mv"),
										[]any{[]any{alSym("d2"), alSym("i64")}, []any{alSym("w2"), alSym("i64")}},
										[]any{alSym("call"), "rt_acr_net_wait_dl", alSym("deadline"), alSym("tmo_ms")},
										[]any{alSym("set!"), alSym("deadline"), alSym("d2")},
										[]any{alSym("set!"), alSym("wdl"), alSym("w2")},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("and"), []any{alSym(">"), alSym("tmo_ms"), 0}, []any{alSym("<"), alSym("wdl"), 0}},
									[]any{alSym("ret"), -1},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("<="),
										[]any{
											alSym("call"),
											"rt_acr_reactor_wait_fd_dl",
											alSym("fd"),
											4,
											alSym("wdl"),
											[]any{alSym("+"), alSym("th"), 1},
										},
										0,
									},
									[]any{alSym("ret"), -1},
								},
								[]any{alSym("continue")},
							},
						},
						[]any{alSym("if"), []any{alSym("<="), alSym("rc"), 0}, []any{alSym("ret"), -1}},
						[]any{alSym("set!"), alSym("off"), []any{alSym("+"), alSym("off"), alSym("rc")}},
					},
				},
				[]any{alSym("ret"), alSym("off")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_upb_write_sync",
			[]any{
				[]any{alSym("th"), alSym("i64")},
				[]any{alSym("fd"), alSym("i64")},
				[]any{alSym("data"), alSym("val")},
				[]any{alSym("off0"), alSym("i64")},
				[]any{alSym("tmo_ms"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), alSym("off0"), 0},
				[]any{alSym("ret"), []any{alSym("fix-word"), -8}},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("total"),
						alSym("i64"),
						[]any{
							alSym("call"),
							"rt_acr_upb_send_sync",
							alSym("th"),
							alSym("fd"),
							alSym("data"),
							alSym("off0"),
							alSym("tmo_ms"),
						},
					},
				},
				[]any{alSym("call-void"), "rt_acr_tcp_fd_put", alSym("th")},
				[]any{
					alSym("ret"),
					[]any{
						alSym("if"),
						[]any{alSym(">="), alSym("total"), 0},
						[]any{alSym("fix-word"), []any{alSym("shl"), alSym("total"), 3}},
						[]any{nil},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_upb_write_ops",
			[]any{
				[]any{alSym("th"), alSym("i64")},
				[]any{alSym("fd"), alSym("i64")},
				[]any{alSym("data"), alSym("val")},
				[]any{alSym("tmo_ms"), alSym("i64")},
				[]any{alSym("off0"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("slen"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("data")}, 2}},
							8,
						},
					},
					[]any{
						alSym("big"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{alSym(">"), []any{alSym("-"), alSym("slen"), alSym("off0")}, 4096},
							1,
							0,
						},
					},
					[]any{alSym("sbuf"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 4096}}},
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
					[]any{
						alSym("stg"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("big"), 0},
							[]any{alSym("call"), "rt_acr_upb_stg_get"},
							alSym("sbuf"),
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("stg"), 0},
					[]any{
						alSym("tailcall"),
						"rt_acr_upb_write_sync",
						alSym("th"),
						alSym("fd"),
						alSym("data"),
						alSym("off0"),
						alSym("tmo_ms"),
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("chunk"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{
									alSym(">"),
									[]any{alSym("-"), alSym("slen"), alSym("off0")},
									[]any{alSym("if"), []any{alSym("!="), alSym("big"), 0}, 65536, 4096},
								},
								[]any{alSym("if"), []any{alSym("!="), alSym("big"), 0}, 65536, 4096},
								[]any{alSym("-"), alSym("slen"), alSym("off0")},
							},
						},
					},
					[]any{
						alSym("memcpy"),
						[]any{alSym("i64->ptr"), alSym("stg")},
						[]any{
							alSym("i64->ptr"),
							[]any{
								alSym("+"),
								[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("data")}, 2}, 16},
								alSym("off0"),
							},
						},
						alSym("chunk"),
					},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("sbl"), alSym("i64"), []any{alSym("call"), "rt_acr_upb_begin_mode", alSym("fd"), 2}}},
					[]any{
						alSym("if"),
						[]any{alSym("=="), []any{alSym("and"), alSym("sbl"), 1}, 0},
						[]any{
							alSym("progn"),
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("sbl"), 0},
								[]any{alSym("call-void"), "rt_spin_unlock", alSym("sbl")},
							},
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("big"), 0},
								[]any{alSym("call-void"), "rt_acr_upb_stg_put", alSym("stg")},
							},
							[]any{
								alSym("tailcall"),
								"rt_acr_upb_write_sync",
								alSym("th"),
								alSym("fd"),
								alSym("data"),
								alSym("off0"),
								alSym("tmo_ms"),
							},
						},
					},
					[]any{alSym("xadd"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tslot")}, 40, 1},
					[]any{
						alSym("let-mv"),
						[]any{[]any{alSym("off"), alSym("i64")}, []any{alSym("status"), alSym("i64")}},
						[]any{
							alSym("call"),
							"rt_acr_upb_send_loop",
							[]any{alSym("and"), alSym("sbl"), -2},
							alSym("th"),
							alSym("fd"),
							alSym("data"),
							alSym("tmo_ms"),
							alSym("stg"),
							alSym("off0"),
						},
						[]any{alSym("xadd"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tslot")}, 40, -1},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("big"), 0},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("status"), 0},
								[]any{alSym("call-void"), "rt_acr_upb_stg_put", alSym("stg")},
								[]any{alSym("sys-void"), alSym("munmap"), alSym("stg"), 65536},
							},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("total"),
									alSym("i64"),
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("status"), 0},
										alSym("off"),
										[]any{
											alSym("if"),
											[]any{alSym("=="), alSym("status"), 2},
											[]any{
												alSym("call"),
												"rt_acr_upb_send_sync",
												alSym("th"),
												alSym("fd"),
												alSym("data"),
												alSym("off"),
												alSym("tmo_ms"),
											},
											-1,
										},
									},
								},
							},
							[]any{alSym("call-void"), "rt_acr_tcp_fd_put", alSym("th")},
							[]any{
								alSym("ret"),
								[]any{
									alSym("if"),
									[]any{alSym(">="), alSym("total"), 0},
									[]any{alSym("fix-word"), []any{alSym("shl"), alSym("total"), 3}},
									[]any{nil},
								},
							},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_upb_write",
			[]any{
				[]any{alSym("th"), alSym("i64")},
				[]any{alSym("fd"), alSym("i64")},
				[]any{alSym("data"), alSym("val")},
				[]any{alSym("tmo_ms"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("on"),
						alSym("i64"),
						[]any{
							alSym("load-acq"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_uring_pbuf_on"}},
							0,
						},
					},
					[]any{
						alSym("slen"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("data")}, 2}},
							8,
						},
					},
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
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("=="), alSym("on"), 0},
						[]any{alSym("=="), alSym("tmo_ms"), 0},
						[]any{alSym("=="), alSym("slen"), 0},
						[]any{alSym(">"), alSym("slen"), 1048576},
						[]any{alSym("u>="), alSym("fd"), 65536},
						[]any{
							alSym("!="),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tslot")}, 24},
							1,
						},
					},
					[]any{alSym("ret"), []any{alSym("fix-word"), -8}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym(">="), alSym("slen"), 16384},
						[]any{
							alSym("!="),
							[]any{
								alSym("and"),
								[]any{
									alSym("load-acq"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_uring_p3_ok"}},
									0,
								},
								4,
							},
							0,
						},
					},
					[]any{
						alSym("tailcall"),
						"rt_acr_zc_write",
						alSym("th"),
						alSym("fd"),
						alSym("data"),
						alSym("tmo_ms"),
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym(">"), alSym("slen"), 65536},
						[]any{alSym("!="), []any{alSym("and"), alSym("on"), 65536}, 0},
						[]any{
							alSym("!="),
							[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tslot")}, 40},
							0,
						},
					},
					[]any{
						alSym("tailcall"),
						"rt_acr_upb_write_ops",
						alSym("th"),
						alSym("fd"),
						alSym("data"),
						alSym("tmo_ms"),
						0,
					},
				},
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
								[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("data")}, 2}, 16},
								alSym("slen"),
								16448,
								0,
								0,
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("or"), []any{alSym("=="), alSym("rc"), -11}, []any{alSym("=="), alSym("rc"), -4}},
						[]any{
							alSym("tailcall"),
							"rt_acr_upb_write_ops",
							alSym("th"),
							alSym("fd"),
							alSym("data"),
							alSym("tmo_ms"),
							0,
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym(">"), alSym("rc"), 0},
							[]any{alSym("<"), alSym("rc"), alSym("slen")},
						},
						[]any{
							alSym("tailcall"),
							"rt_acr_upb_write_ops",
							alSym("th"),
							alSym("fd"),
							alSym("data"),
							alSym("tmo_ms"),
							alSym("rc"),
						},
					},
					[]any{alSym("call-void"), "rt_acr_tcp_fd_put", alSym("th")},
					[]any{
						alSym("ret"),
						[]any{
							alSym("if"),
							[]any{alSym(">"), alSym("rc"), 0},
							[]any{alSym("fix-word"), []any{alSym("shl"), alSym("rc"), 3}},
							[]any{nil},
						},
					},
				},
			},
		},
	}
}

// Emit ring-owned SEND_ZC slab accounting. The first 32 bytes are reactor-only metadata.
// local
func xaAcrUpbZcCqeRoutines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_zc_publish",
			[]any{
				[]any{alSym("r"), alSym("i64")},
				[]any{alSym("id"), alSym("i64")},
				[]any{alSym("w"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("p"),
						alSym("i64"),
						[]any{
							alSym("-"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 184},
							32,
						},
					},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), alSym("p")},
					0,
					[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4240},
				},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("p")}, 8, alSym("id")},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("p")}, 16, 1},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("p")}, 24, 0},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4240, alSym("p")},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), alSym("r")},
					4248,
					[]any{
						alSym("+"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4248},
						1,
					},
				},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 200, 1},
				[]any{alSym("call-void"), "rt_acr_p3_stat", alSym("r"), 48, 1},
				[]any{alSym("call-void"), "rt_acr_p3_stat", alSym("r"), 51, 1},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_zc_cqe",
			[]any{
				[]any{alSym("r"), alSym("i64")},
				[]any{alSym("id"), alSym("i64")},
				[]any{alSym("res"), alSym("i64")},
				[]any{alSym("flags"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("link"), alSym("i64"), []any{alSym("+"), alSym("r"), 4240}},
					[]any{alSym("rc"), alSym("i64"), alSym("res")},
				},
				[]any{
					alSym("while"),
					[]any{
						alSym("!="),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("link")}, 0},
						0,
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("p"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("link")}, 0},
							},
							[]any{
								alSym("refs"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("p")}, 16},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("!="),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("p")}, 8},
								alSym("id"),
							},
							[]any{alSym("progn"), []any{alSym("set!"), alSym("link"), alSym("p")}, []any{alSym("continue")}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("and"), alSym("flags"), 8}, 0},
							[]any{
								alSym("progn"),
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{
											alSym("!="),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4304},
											0,
										},
										[]any{
											alSym("=="),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4320},
											2,
										},
									},
									[]any{alSym("ret"), alSym("res")},
								},
								[]any{alSym("call-void"), "rt_acr_p3_stat", alSym("r"), 49, 1},
								[]any{
									alSym("if"),
									[]any{alSym("!="), []any{alSym("and"), alSym("res"), 2147483648}, 0},
									[]any{alSym("call-void"), "rt_acr_p3_stat", alSym("r"), 50, 1},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("!="),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4304},
										0,
									},
									[]any{alSym("call-void"), "rt_acr_p3_stat", alSym("r"), 55, 1},
								},
								[]any{
									alSym("set!"),
									alSym("refs"),
									[]any{alSym("or"), []any{alSym("and"), alSym("refs"), 1}, 4},
								},
							},
							[]any{
								alSym("progn"),
								[]any{
									alSym("if"),
									[]any{
										alSym("!="),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4304},
										0,
									},
									[]any{
										alSym("progn"),
										[]any{
											alSym("if"),
											[]any{alSym("!="), []any{alSym("and"), alSym("flags"), 2}, 0},
											[]any{alSym("call-void"), "rt_acr_p3_stat", alSym("r"), 56, 1},
										},
										[]any{
											alSym("if"),
											[]any{
												alSym("and"),
												[]any{alSym("=="), alSym("res"), -125},
												[]any{
													alSym("=="),
													[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("p")}, 24},
													1,
												},
											},
											[]any{alSym("set!"), alSym("rc"), -1000},
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{alSym("!="), []any{alSym("and"), alSym("flags"), 2}, 0},
										[]any{alSym("=="), []any{alSym("and"), alSym("refs"), 4}, 0},
									},
									[]any{alSym("set!"), alSym("refs"), 2},
									[]any{alSym("set!"), alSym("refs"), 0},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("and"), alSym("refs"), 3}, 0},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("p")}, 16, alSym("refs")},
							[]any{
								alSym("progn"),
								[]any{
									alSym("store"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), alSym("link")},
									0,
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("p")}, 0},
								},
								[]any{
									alSym("store"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), alSym("r")},
									4248,
									[]any{
										alSym("-"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4248},
										1,
									},
								},
								[]any{alSym("call-void"), "rt_acr_p3_stat", alSym("r"), 51, -1},
								[]any{alSym("call-void"), "rt_acr_upb_stg_put", alSym("p")},
							},
						},
						[]any{alSym("ret"), alSym("rc")},
					},
				},
				[]any{alSym("ret"), alSym("rc")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_zc_owned_p",
			[]any{[]any{alSym("r"), alSym("i64")}, []any{alSym("id"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("p"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4240},
					},
				},
				[]any{
					alSym("while"),
					[]any{alSym("!="), alSym("p"), 0},
					[]any{
						alSym("if"),
						[]any{
							alSym("=="),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("p")}, 8},
							alSym("id"),
						},
						[]any{
							alSym("ret"),
							[]any{
								alSym("and"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("p")}, 16},
								1,
							},
						},
					},
					[]any{
						alSym("set!"),
						alSym("p"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("p")}, 0},
					},
				},
				[]any{alSym("ret"), 0},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_zc_abandon",
			[]any{[]any{alSym("r"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("n"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4248},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("n"), 0},
					[]any{alSym("call-void"), "rt_acr_p3_stat", alSym("r"), 52, alSym("n")},
				},
			},
		},
	}
}

// Emit the TCP write path that stages a different slab for each SEND_ZC attempt.
// local
func xaAcrUpbZcWriteRoutines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_zc_write",
			[]any{
				[]any{alSym("th"), alSym("i64")},
				[]any{alSym("fd"), alSym("i64")},
				[]any{alSym("data"), alSym("val")},
				[]any{alSym("tmo"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("total"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("data")}, 2}},
							8,
						},
					},
					[]any{alSym("off"), alSym("i64"), 0},
					[]any{alSym("deadline"), alSym("i64"), -1},
					[]any{alSym("dl"), alSym("i64"), 0},
					[]any{alSym("result"), alSym("i64"), -1},
					[]any{alSym("w"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 208}}},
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
				},
				[]any{alSym("xadd"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tslot")}, 40, 1},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("off"), alSym("total")},
					[]any{
						alSym("if"),
						[]any{alSym(">"), alSym("tmo"), 0},
						[]any{
							alSym("let-mv"),
							[]any{[]any{alSym("next"), alSym("i64")}, []any{alSym("wdl"), alSym("i64")}},
							[]any{alSym("call"), "rt_acr_net_wait_dl", alSym("deadline"), alSym("tmo")},
							[]any{alSym("set!"), alSym("deadline"), alSym("next")},
							[]any{alSym("set!"), alSym("dl"), alSym("wdl")},
						},
					},
					[]any{alSym("if"), []any{alSym("<"), alSym("dl"), 0}, []any{alSym("break")}},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("n"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{alSym(">"), []any{alSym("-"), alSym("total"), alSym("off")}, 65504},
									65504,
									[]any{alSym("-"), alSym("total"), alSym("off")},
								},
							},
							[]any{
								alSym("p"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{alSym("<"), alSym("n"), 16384},
									0,
									[]any{alSym("call"), "rt_acr_upb_stg_get"},
								},
							},
							[]any{alSym("rc"), alSym("i64"), -1000},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("p"), 0},
							[]any{
								alSym("progn"),
								[]any{
									alSym("memcpy"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("p"), 32}},
									[]any{
										alSym("i64->ptr"),
										[]any{
											alSym("+"),
											[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("data")}, 2}, 16},
											alSym("off"),
										},
									},
									alSym("n"),
								},
								[]any{
									alSym("let"),
									[]any{[]any{alSym("sb"), alSym("i64"), []any{alSym("call"), "rt_acr_upb_begin_mode", alSym("fd"), 2}}},
									[]any{
										alSym("if"),
										[]any{alSym("!="), alSym("sb"), 0},
										[]any{
											alSym("if"),
											[]any{
												alSym("and"),
												[]any{alSym("!="), []any{alSym("and"), alSym("sb"), 1}, 0},
												[]any{
													alSym("<"),
													[]any{alSym("call"), "rt_acr_zc_pressure", []any{alSym("and"), alSym("sb"), -2}},
													128,
												},
											},
											[]any{
												alSym("progn"),
												[]any{
													alSym("call-void"),
													"rt_acr_upb_fill",
													alSym("w"),
													alSym("fd"),
													alSym("th"),
													47,
													0,
													alSym("dl"),
												},
												[]any{
													alSym("store"),
													alSym("i64"),
													[]any{alSym("i64->ptr"), alSym("w")},
													184,
													[]any{alSym("+"), alSym("p"), 32},
												},
												[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 192, alSym("n")},
												[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 200, 0},
												[]any{
													alSym("set!"),
													alSym("rc"),
													[]any{alSym("call"), "rt_acr_upb_park", []any{alSym("and"), alSym("sb"), -2}, alSym("w"), 3},
												},
												[]any{
													alSym("if"),
													[]any{
														alSym("!="),
														[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 200},
														0,
													},
													[]any{alSym("set!"), alSym("p"), 0},
												},
											},
											[]any{alSym("call-void"), "rt_spin_unlock", []any{alSym("and"), alSym("sb"), -2}},
										},
									},
								},
								[]any{alSym("call-void"), "rt_acr_upb_stg_put", alSym("p")},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("=="), alSym("rc"), -1000},
								[]any{alSym("=="), alSym("rc"), -11},
								[]any{alSym("=="), alSym("rc"), -12},
								[]any{alSym("=="), alSym("rc"), -22},
								[]any{alSym("=="), alSym("rc"), -95},
								[]any{alSym("=="), alSym("rc"), -105},
							},
							[]any{
								alSym("progn"),
								[]any{
									alSym("set!"),
									alSym("result"),
									[]any{
										alSym("call"),
										"rt_acr_zc_sync",
										alSym("th"),
										alSym("fd"),
										alSym("data"),
										alSym("off"),
										alSym("deadline"),
									},
								},
								[]any{alSym("break")},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("<="), alSym("rc"), 0},
								[]any{alSym(">"), alSym("rc"), alSym("n")},
							},
							[]any{alSym("break")},
						},
						[]any{alSym("set!"), alSym("off"), []any{alSym("+"), alSym("off"), alSym("rc")}},
					},
				},
				[]any{alSym("xadd"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tslot")}, 40, -1},
				[]any{alSym("call-void"), "rt_acr_tcp_fd_put", alSym("th")},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("off"), alSym("total")},
					[]any{alSym("set!"), alSym("result"), alSym("off")},
				},
				[]any{
					alSym("ret"),
					[]any{
						alSym("if"),
						[]any{alSym(">="), alSym("result"), 0},
						[]any{alSym("fix-word"), []any{alSym("shl"), alSym("result"), 3}},
						[]any{nil},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_zc_pressure",
			[]any{[]any{alSym("sb"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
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
					alSym("ret"),
					[]any{
						alSym("+"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4248},
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 368},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_zc_sync",
			[]any{
				[]any{alSym("th"), alSym("i64")},
				[]any{alSym("fd"), alSym("i64")},
				[]any{alSym("data"), alSym("val")},
				[]any{alSym("off"), alSym("i64")},
				[]any{alSym("deadline"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("<"), alSym("deadline"), 0},
				[]any{
					alSym("tailcall"),
					"rt_acr_upb_send_sync",
					alSym("th"),
					alSym("fd"),
					alSym("data"),
					alSym("off"),
					-1,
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
						[]any{alSym(">="), alSym("now"), alSym("deadline")},
					},
					[]any{alSym("ret"), -1},
				},
				[]any{
					alSym("tailcall"),
					"rt_acr_upb_send_sync",
					alSym("th"),
					alSym("fd"),
					alSym("data"),
					alSym("off"),
					[]any{
						alSym("sdiv"),
						[]any{alSym("+"), []any{alSym("-"), alSym("deadline"), alSym("now")}, 999999},
						1000000,
					},
				},
			},
		},
	}
}

// Emit UDP socket records and cancellation transitions under the shard lock.
// local
func xaAcrUpbUdpStateRoutines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_udp_state",
			[]any{[]any{alSym("r"), alSym("i64")}, []any{alSym("fd"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("idx"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4272},
					},
				},
				[]any{
					alSym("ret"),
					[]any{
						alSym("if"),
						[]any{alSym("or"), []any{alSym("=="), alSym("idx"), 0}, []any{alSym("u>="), alSym("fd"), 65536}},
						0,
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("idx"), []any{alSym("shl"), alSym("fd"), 3}}},
							0,
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_udp_new",
			[]any{
				[]any{alSym("r"), alSym("i64")},
				[]any{alSym("fd"), alSym("i64")},
				[]any{alSym("th"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("if"), []any{alSym("u>="), alSym("fd"), 65536}, []any{alSym("ret"), 0}},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("idx"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4272},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("idx"), 0},
					[]any{
						alSym("progn"),
						[]any{alSym("set!"), alSym("idx"), []any{alSym("sys"), alSym("mmap"), 0, 524288, 3, 34, -1, 0}},
						[]any{alSym("if"), []any{alSym("<="), alSym("idx"), 0}, []any{alSym("ret"), 0}},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4272, alSym("idx")},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("a"), alSym("i64"), []any{alSym("sys"), alSym("mmap"), 0, 4460544, 3, 34, -1, 0}},
						[]any{
							alSym("first"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4256},
						},
					},
					[]any{alSym("if"), []any{alSym("<="), alSym("a"), 0}, []any{alSym("ret"), 0}},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("m"), alSym("i64"), []any{alSym("sys"), alSym("mmap"), 0, 4096, 3, 34, -1, 0}}},
						[]any{
							alSym("if"),
							[]any{alSym("<="), alSym("m"), 0},
							[]any{
								alSym("progn"),
								[]any{alSym("call-void"), "rt_acr_udp_free_fifo", alSym("a")},
								[]any{alSym("ret"), 0},
							},
						},
						[]any{
							alSym("store"),
							alSym("i32"),
							[]any{alSym("i64->ptr"), alSym("m")},
							8,
							[]any{alSym("trunc"), alSym("i32"), 28},
						},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("a")}, 64, alSym("m")},
					},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("a")}, 0, alSym("first")},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("first"), 0},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("first")}, 8, alSym("a")},
					},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("a")}, 16, alSym("fd")},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("a")}, 56, alSym("th")},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4256, alSym("a")},
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("idx"), []any{alSym("shl"), alSym("fd"), 3}}},
						0,
						alSym("a"),
					},
					[]any{alSym("ret"), alSym("a")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_udp_unlink",
			[]any{[]any{alSym("r"), alSym("i64")}, []any{alSym("a"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("next"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("a")}, 0},
					},
					[]any{
						alSym("prev"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("a")}, 8},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("prev"), 0},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4256, alSym("next")},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("prev")}, 0, alSym("next")},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("next"), 0},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("next")}, 8, alSym("prev")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_udp_drop",
			[]any{[]any{alSym("r"), alSym("i64")}, []any{alSym("a"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("call-void"), "rt_acr_udp_unlink", alSym("r"), alSym("a")},
			[]any{alSym("call-void"), "rt_acr_udp_release_msg", alSym("a")},
			[]any{alSym("call-void"), "rt_acr_udp_free_fifo", alSym("a")},
		},
		[]any{
			alSym("routine"),
			"rt_acr_udp_free_fifo",
			[]any{[]any{alSym("a"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{alSym("sys-void"), alSym("munmap"), alSym("a"), 4460544},
		},
		[]any{
			alSym("routine"),
			"rt_acr_udp_release_msg",
			[]any{[]any{alSym("a"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{
					alSym("=="),
					[]any{
						alSym("and"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("a")}, 32},
						1,
					},
					0,
				},
				[]any{
					alSym("sys-void"),
					alSym("munmap"),
					[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("a")}, 64},
					4096,
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_udp_cancel",
			[]any{
				[]any{alSym("sb"), alSym("i64")},
				[]any{alSym("r"), alSym("i64")},
				[]any{alSym("a"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("id"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("a")}, 24},
					},
					[]any{
						alSym("f"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("a")}, 32},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("=="), alSym("id"), 0},
						[]any{alSym("!="), []any{alSym("and"), alSym("f"), 2}, 0},
					},
					[]any{alSym("ret"), 0},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), []any{alSym("and"), alSym("f"), 1}, 0},
					[]any{
						alSym("progn"),
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("a")}, 24, 0},
						[]any{alSym("ret"), 0},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("=="),
						[]any{alSym("call"), "rt_acr_uring_cancel_token_locked", alSym("r"), alSym("id")},
						0,
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_acr_uring_kick", alSym("sb")},
						[]any{alSym("ret"), 2},
					},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), alSym("a")},
					32,
					[]any{alSym("or"), alSym("f"), 2},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), alSym("r")},
					208,
					[]any{
						alSym("+"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 208},
						1,
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("call"), "rt_acr_uring_local_p", alSym("sb")}, 0},
					[]any{alSym("ret"), 1},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), alSym("r")},
					248,
					[]any{
						alSym("+"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 248},
						1,
					},
				},
				[]any{alSym("call-void"), "rt_acr_uring_kick", alSym("sb")},
				[]any{alSym("ret"), 0},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_udp_forget",
			[]any{
				[]any{alSym("sb"), alSym("i64")},
				[]any{alSym("r"), alSym("i64")},
				[]any{alSym("fd"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("a"),
						alSym("i64"),
						[]any{alSym("call"), "rt_acr_udp_state", alSym("r"), alSym("fd")},
					},
				},
				[]any{alSym("if"), []any{alSym("=="), alSym("a"), 0}, []any{alSym("ret"), 0}},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{
						alSym("i64->ptr"),
						[]any{
							alSym("+"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4272},
							[]any{alSym("shl"), alSym("fd"), 3},
						},
					},
					0,
					0,
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), alSym("a")},
					32,
					[]any{
						alSym("or"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("a")}, 32},
						4,
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("q"),
							alSym("i64"),
							[]any{alSym("call"), "rt_acr_udp_cancel", alSym("sb"), alSym("r"), alSym("a")},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("=="),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("a")}, 24},
							0,
						},
						[]any{alSym("call-void"), "rt_acr_udp_drop", alSym("r"), alSym("a")},
					},
					[]any{alSym("ret"), alSym("q")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_udp_wait_cancelled",
			[]any{[]any{alSym("sb"), alSym("i64")}, []any{alSym("fd"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("r"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 48},
					},
				},
				[]any{alSym("if"), []any{alSym("=="), alSym("r"), 0}, []any{alSym("ret")}},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("a"),
							alSym("i64"),
							[]any{alSym("call"), "rt_acr_udp_state", alSym("r"), alSym("fd")},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym("!="), alSym("a"), 0},
							[]any{alSym("=="), []any{alSym("call"), "rt_acr_upb_accept_has_waiter", alSym("fd"), 8}, 0},
						},
						[]any{alSym("call"), "rt_acr_udp_cancel", alSym("sb"), alSym("r"), alSym("a")},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_udp_stage",
			[]any{[]any{alSym("r"), alSym("i64")}, []any{alSym("id"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("fd"), alSym("i64"), []any{alSym("-"), []any{alSym("and"), alSym("id"), 131071}, 1}},
					[]any{
						alSym("a"),
						alSym("i64"),
						[]any{alSym("call"), "rt_acr_udp_state", alSym("r"), alSym("fd")},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("=="), alSym("a"), 0},
						[]any{
							alSym("!="),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("a")}, 24},
							alSym("id"),
						},
					},
					[]any{alSym("ret"), 1},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), []any{alSym("call"), "rt_acr_udp_ring_setup", alSym("r")}, 0},
					[]any{
						alSym("progn"),
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("a")}, 32, 8},
						[]any{
							alSym("ret"),
							[]any{
								alSym("if"),
								[]any{
									alSym("=="),
									[]any{alSym("call"), "rt_acr_uring_put_locked", alSym("r"), 0, -1, 0, alSym("id")},
									0,
								},
								0,
								1,
							},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("=="),
						[]any{
							alSym("call"),
							"rt_acr_udp_sqe",
							alSym("r"),
							alSym("fd"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("a")}, 64},
							alSym("id"),
						},
						0,
					},
					[]any{alSym("ret"), 0},
				},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("a")}, 32, 1},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), alSym("r")},
					4264,
					[]any{
						alSym("+"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4264},
						1,
					},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), alSym("r")},
					192,
					[]any{
						alSym("+"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 192},
						1,
					},
				},
				[]any{alSym("call-void"), "rt_acr_p3_stat", alSym("r"), 43, 1},
				[]any{alSym("call-void"), "rt_acr_p3_stat", alSym("r"), 46, 1},
				[]any{alSym("ret"), 1},
			},
		},
	}
}

// Emit UDP completion handlers that validate bounds and preserve whole datagrams in FIFO order.
// local
func xaAcrUpbUdpCqeRoutines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_udp_stash",
			[]any{
				[]any{alSym("sb"), alSym("i64")},
				[]any{alSym("r"), alSym("i64")},
				[]any{alSym("a"), alSym("i64")},
				[]any{alSym("src"), alSym("ptr")},
				[]any{alSym("res"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("or"), []any{alSym("<"), alSym("res"), 44}, []any{alSym(">"), alSym("res"), 69632}},
				[]any{alSym("ret"), 0},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("name"),
						alSym("i64"),
						[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("src"), 0}},
					},
					[]any{
						alSym("control"),
						alSym("i64"),
						[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("src"), 4}},
					},
					[]any{
						alSym("payload"),
						alSym("i64"),
						[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("src"), 8}},
					},
					[]any{
						alSym("flags"),
						alSym("i64"),
						[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("src"), 12}},
					},
					[]any{
						alSym("family"),
						alSym("i64"),
						[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i16"), alSym("src"), 16}},
					},
					[]any{
						alSym("tail"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("a")}, 48},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{
							alSym("and"),
							[]any{
								alSym("not"),
								[]any{
									alSym("and"),
									[]any{alSym("=="), alSym("name"), 16},
									[]any{alSym("=="), alSym("family"), 2},
								},
							},
							[]any{
								alSym("not"),
								[]any{
									alSym("and"),
									[]any{alSym("=="), alSym("name"), 28},
									[]any{alSym("=="), alSym("family"), 10},
								},
							},
						},
						[]any{alSym("!="), alSym("control"), 0},
						[]any{alSym("!="), []any{alSym("and"), alSym("flags"), 40}, 0},
						[]any{alSym(">"), alSym("payload"), []any{alSym("-"), alSym("res"), 44}},
					},
					[]any{alSym("ret"), 0},
				},
				[]any{alSym("call-void"), "rt_acr_udp_mark", alSym("sb"), alSym("r"), alSym("a")},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("w"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("a")}, 80},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("w"), 0},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("n"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 176},
								},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("<"),
									alSym("n"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 192},
								},
								[]any{
									alSym("progn"),
									[]any{
										alSym("call-void"),
										"rt_acr_udp_copy_msg",
										alSym("src"),
										[]any{
											alSym("i64->ptr"),
											[]any{
												alSym("+"),
												[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 184},
												[]any{alSym("shl"), alSym("n"), 6},
											},
										},
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 168},
									},
									[]any{
										alSym("store"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), alSym("w")},
										176,
										[]any{alSym("+"), alSym("n"), 1},
									},
									[]any{alSym("ret"), 1},
								},
							},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym(">="),
						[]any{
							alSym("-"),
							alSym("tail"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("a")}, 40},
						},
						64,
					},
					[]any{alSym("ret"), 0},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("off"),
							alSym("i64"),
							[]any{alSym("*"), []any{alSym("and"), alSym("tail"), 63}, 69632},
						},
						[]any{alSym("bytes"), alSym("i64"), []any{alSym("+"), 44, alSym("payload")}},
						[]any{alSym("hi"), alSym("i64"), []any{alSym("+"), alSym("off"), alSym("bytes")}},
					},
					[]any{
						alSym("memcpy"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("+"), alSym("a"), 4096}, alSym("off")}},
						alSym("src"),
						alSym("bytes"),
					},
					[]any{
						alSym("if"),
						[]any{
							alSym(">"),
							alSym("hi"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("a")}, 88},
						},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("a")}, 88, alSym("hi")},
					},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), alSym("a")},
					48,
					[]any{alSym("+"), alSym("tail"), 1},
				},
				[]any{alSym("ret"), 1},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_udp_cqe_record",
			[]any{
				[]any{alSym("r"), alSym("i64")},
				[]any{alSym("fd"), alSym("i64")},
				[]any{alSym("id"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("a"),
						alSym("i64"),
						[]any{alSym("call"), "rt_acr_udp_state", alSym("r"), alSym("fd")},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("!="), alSym("a"), 0},
						[]any{
							alSym("=="),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("a")}, 24},
							alSym("id"),
						},
					},
					[]any{alSym("ret"), alSym("a")},
				},
				[]any{
					alSym("set!"),
					alSym("a"),
					[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4256},
				},
				[]any{
					alSym("while"),
					[]any{alSym("!="), alSym("a"), 0},
					[]any{
						alSym("if"),
						[]any{
							alSym("=="),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("a")}, 24},
							alSym("id"),
						},
						[]any{alSym("ret"), alSym("a")},
					},
					[]any{
						alSym("set!"),
						alSym("a"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("a")}, 0},
					},
				},
				[]any{alSym("ret"), 0},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_udp_mark",
			[]any{
				[]any{alSym("sb"), alSym("i64")},
				[]any{alSym("r"), alSym("i64")},
				[]any{alSym("a"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{
					alSym("!="),
					[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("a")}, 72},
					0,
				},
				[]any{alSym("ret")},
			},
			[]any{
				alSym("store"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), alSym("a")},
				72,
				[]any{
					alSym("or"),
					[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4328},
					1,
				},
			},
			[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4328, alSym("a")},
			[]any{
				alSym("if"),
				[]any{
					alSym("!="),
					[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("a")}, 40},
					[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("a")}, 48},
				},
				[]any{alSym("ret")},
			},
			[]any{
				alSym("let-mv"),
				[]any{[]any{alSym("first"), alSym("i64")}, []any{alSym("noff"), alSym("i64")}},
				[]any{
					alSym("call"),
					"rt_acr_reactor_fd_iter",
					[]any{alSym("+"), alSym("sb"), 24},
					[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("a")}, 16},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("w"), alSym("i64"), alSym("first")}},
					[]any{
						alSym("while"),
						[]any{alSym("!="), alSym("w"), 0},
						[]any{
							alSym("if"),
							[]any{
								alSym("=="),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 112},
								8,
							},
							[]any{
								alSym("progn"),
								[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("a")}, 80, alSym("w")},
								[]any{alSym("ret")},
							},
						},
						[]any{
							alSym("set!"),
							alSym("w"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("w"), alSym("noff")}},
								0,
							},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_udp_flush",
			[]any{
				[]any{alSym("sb"), alSym("i64")},
				[]any{alSym("r"), alSym("i64")},
				[]any{alSym("wake0"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("a"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4328},
					},
					[]any{alSym("wake"), alSym("i64"), alSym("wake0")},
				},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4328, 0},
				[]any{
					alSym("while"),
					[]any{alSym("!="), alSym("a"), 0},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("next"),
								alSym("i64"),
								[]any{
									alSym("and"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("a")}, 72},
									-2,
								},
							},
							[]any{
								alSym("w"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("a")}, 80},
							},
						},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("a")}, 72, 0},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("a")}, 80, 0},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("!="), alSym("w"), 0},
								[]any{
									alSym(">"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 176},
									0,
								},
							},
							[]any{
								alSym("progn"),
								[]any{
									alSym("call-void"),
									"rt_acr_reactor_unlink_locked",
									[]any{alSym("+"), alSym("sb"), 24},
									alSym("w"),
								},
								[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 48, 1},
								[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 0, alSym("wake")},
								[]any{alSym("set!"), alSym("wake"), alSym("w")},
							},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("queued"),
									alSym("i64"),
									[]any{
										alSym("-"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("a")}, 48},
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("a")}, 40},
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym(">"), alSym("queued"), 0},
									[]any{
										alSym("=="),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4304},
										0,
									},
									[]any{
										alSym("=="),
										[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 216},
										0,
									},
								},
								[]any{
									alSym("progn"),
									[]any{
										alSym("store"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), alSym("a")},
										32,
										[]any{
											alSym("or"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("a")}, 32},
											16,
										},
									},
									[]any{alSym("call"), "rt_acr_udp_cancel", alSym("sb"), alSym("r"), alSym("a")},
								},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("or"),
									[]any{alSym(">"), alSym("queued"), 0},
									[]any{
										alSym("=="),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("a")}, 24},
										0,
									},
								},
								[]any{
									alSym("set!"),
									alSym("wake"),
									[]any{
										alSym("call"),
										"rt_acr_udp_wake",
										alSym("sb"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("a")}, 16},
										alSym("wake"),
									},
								},
							},
						},
						[]any{alSym("set!"), alSym("a"), alSym("next")},
					},
				},
				[]any{alSym("ret"), alSym("wake")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_udp_wake",
			[]any{
				[]any{alSym("sb"), alSym("i64")},
				[]any{alSym("fd"), alSym("i64")},
				[]any{alSym("wake0"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let-mv"),
				[]any{[]any{alSym("first"), alSym("i64")}, []any{alSym("noff"), alSym("i64")}},
				[]any{alSym("call"), "rt_acr_reactor_fd_iter", []any{alSym("+"), alSym("sb"), 24}, alSym("fd")},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("w"), alSym("i64"), alSym("first")},
						[]any{alSym("wake"), alSym("i64"), alSym("wake0")},
					},
					[]any{
						alSym("while"),
						[]any{alSym("!="), alSym("w"), 0},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("next"),
									alSym("i64"),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("w"), alSym("noff")}},
										0,
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("=="),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 112},
									8,
								},
								[]any{
									alSym("progn"),
									[]any{
										alSym("call-void"),
										"rt_acr_reactor_unlink_locked",
										[]any{alSym("+"), alSym("sb"), 24},
										alSym("w"),
									},
									[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 48, 1},
									[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 0, alSym("wake")},
									[]any{alSym("set!"), alSym("wake"), alSym("w")},
								},
							},
							[]any{alSym("set!"), alSym("w"), alSym("next")},
						},
					},
					[]any{alSym("ret"), alSym("wake")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_udp_cqe",
			[]any{
				[]any{alSym("sb"), alSym("i64")},
				[]any{alSym("r"), alSym("i64")},
				[]any{alSym("id"), alSym("i64")},
				[]any{alSym("res"), alSym("i64")},
				[]any{alSym("flags"), alSym("i64")},
				[]any{alSym("wake"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("fd"), alSym("i64"), []any{alSym("-"), []any{alSym("and"), alSym("id"), 131071}, 1}},
					[]any{
						alSym("a"),
						alSym("i64"),
						[]any{alSym("call"), "rt_acr_udp_cqe_record", alSym("r"), alSym("fd"), alSym("id")},
					},
					[]any{
						alSym("f"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("a"), 0},
							0,
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("a")}, 32},
						},
					},
					[]any{alSym("bid"), alSym("i64"), []any{alSym("shr"), alSym("flags"), 16}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("!="), []any{alSym("and"), alSym("flags"), 1}, 0},
						[]any{alSym("u<"), alSym("bid"), 256},
						[]any{alSym("!="), alSym("res"), -105},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_acr_p3_stat", alSym("r"), 47, 1},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("!="), alSym("a"), 0},
								[]any{alSym("=="), []any{alSym("and"), alSym("f"), 4}, 0},
							},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("src"),
										alSym("ptr"),
										[]any{
											alSym("i64->ptr"),
											[]any{
												alSym("+"),
												[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4288},
												[]any{alSym("*"), alSym("bid"), 69632},
											},
										},
									},
									[]any{
										alSym("taken"),
										alSym("i64"),
										[]any{
											alSym("call"),
											"rt_acr_udp_stash",
											alSym("sb"),
											alSym("r"),
											alSym("a"),
											alSym("src"),
											alSym("res"),
										},
									},
								},
								[]any{
									alSym("call-void"),
									"rt_acr_p3_stat",
									alSym("r"),
									[]any{alSym("if"), []any{alSym("=="), alSym("taken"), 0}, 45, 44},
									1,
								},
							},
						},
						[]any{alSym("call-void"), "rt_acr_udp_recycle", alSym("r"), alSym("bid")},
						[]any{alSym("call-void"), "rt_acr_p3_stat", alSym("r"), 47, -1},
					},
				},
				[]any{alSym("if"), []any{alSym("=="), alSym("a"), 0}, []any{alSym("ret"), alSym("wake")}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("flags"), 2}, 0},
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), alSym("r")},
						200,
						[]any{
							alSym("+"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 200},
							1,
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), []any{alSym("and"), alSym("flags"), 2}, 0},
					[]any{
						alSym("progn"),
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("a")}, 24, 0},
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("and"), alSym("f"), 1}, 0},
							[]any{
								alSym("progn"),
								[]any{
									alSym("store"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), alSym("r")},
									4264,
									[]any{
										alSym("-"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4264},
										1,
									},
								},
								[]any{alSym("call-void"), "rt_acr_p3_stat", alSym("r"), 46, -1},
							},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), alSym("a")},
							32,
							[]any{
								alSym("or"),
								[]any{alSym("and"), alSym("f"), 28},
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{alSym("<"), alSym("res"), 0},
										[]any{alSym("!="), alSym("res"), -105},
										[]any{alSym("!="), alSym("res"), -125},
									},
									8,
									0,
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("and"), alSym("f"), 4}, 0},
							[]any{
								alSym("progn"),
								[]any{
									alSym("if"),
									[]any{
										alSym("=="),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4304},
										0,
									},
									[]any{alSym("call-void"), "rt_acr_udp_drop", alSym("r"), alSym("a")},
								},
								[]any{alSym("ret"), alSym("wake")},
							},
						},
						[]any{alSym("call-void"), "rt_acr_udp_mark", alSym("sb"), alSym("r"), alSym("a")},
					},
				},
				[]any{alSym("ret"), alSym("wake")},
			},
		},
	}
}

// Emit the UDP FIFO transfer to a live handle and safe stalled-owner fallback.
// local
func xaAcrUpbUdpSpillRoutines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_udp_spill_all",
			[]any{[]any{alSym("r"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("a"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4256},
					},
				},
				[]any{
					alSym("while"),
					[]any{alSym("!="), alSym("a"), 0},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("next"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("a")}, 0},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{
									alSym("=="),
									[]any{
										alSym("and"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("a")}, 32},
										4,
									},
									0,
								},
								[]any{
									alSym("!="),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("a")}, 40},
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("a")}, 48},
								},
							},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("th"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("a")}, 56},
									},
									[]any{alSym("lk"), alSym("i64"), []any{alSym("call"), "rt_acr_tcp_fd_lock_ptr", alSym("th")}},
								},
								[]any{alSym("call-void"), "rt_spin_lock", alSym("lk")},
								[]any{
									alSym("let"),
									[]any{[]any{alSym("ep"), alSym("i64"), []any{alSym("call"), "rt_acr_tcp_fd_slot_locked", alSym("th")}}},
									[]any{
										alSym("if"),
										[]any{
											alSym("and"),
											[]any{alSym("!="), alSym("ep"), 0},
											[]any{
												alSym("=="),
												[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ep")}, 24},
												2,
											},
										},
										[]any{
											alSym("progn"),
											[]any{alSym("call-void"), "rt_acr_udp_unlink", alSym("r"), alSym("a")},
											[]any{alSym("call-void"), "rt_acr_udp_release_msg", alSym("a")},
											[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("a")}, 64, 0},
											[]any{
												alSym("store"),
												alSym("i64"),
												[]any{
													alSym("i64->ptr"),
													[]any{
														alSym("+"),
														[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4272},
														[]any{
															alSym("shl"),
															[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("a")}, 16},
															3,
														},
													},
												},
												0,
												0,
											},
											[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ep")}, 32, alSym("a")},
											[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ep")}, 16, 1},
										},
									},
								},
								[]any{alSym("call-void"), "rt_spin_unlock", alSym("lk")},
							},
						},
						[]any{alSym("set!"), alSym("a"), alSym("next")},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_udp_peer_p",
			[]any{[]any{alSym("r"), alSym("i64")}, []any{alSym("fd"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("a"),
						alSym("i64"),
						[]any{alSym("call"), "rt_acr_udp_state", alSym("r"), alSym("fd")},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("=="), alSym("a"), 0},
						[]any{
							alSym("!="),
							[]any{
								alSym("and"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("a")}, 32},
								1,
							},
							0,
						},
						[]any{
							alSym("!="),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("a")}, 40},
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("a")}, 48},
						},
					},
					[]any{alSym("ret"), 0},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("w"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("call"), "rt_acr_reactor_fdwt_ptr", alSym("fd")}},
								0,
							},
						},
						[]any{alSym("n"), alSym("i64"), 0},
					},
					[]any{
						alSym("while"),
						[]any{alSym("!="), alSym("w"), 0},
						[]any{
							alSym("if"),
							[]any{
								alSym("=="),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 112},
								8,
							},
							[]any{alSym("set!"), alSym("n"), []any{alSym("+"), alSym("n"), 1}},
						},
						[]any{alSym("if"), []any{alSym(">"), alSym("n"), 1}, []any{alSym("ret"), 0}},
						[]any{
							alSym("set!"),
							alSym("w"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 120},
						},
					},
					[]any{alSym("ret"), []any{alSym("if"), []any{alSym("=="), alSym("n"), 1}, 1, 0}},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_udp_peer_fallback",
			[]any{
				[]any{alSym("sb"), alSym("i64")},
				[]any{alSym("r"), alSym("i64")},
				[]any{alSym("fd"), alSym("i64")},
				[]any{alSym("th"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("ep"),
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
				},
				[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ep")}, 16, 1},
				[]any{alSym("call"), "rt_acr_udp_forget", alSym("sb"), alSym("r"), alSym("fd")},
			},
		},
	}
}

// Return every completion I/O Alien-S v2 form, appended to the reactor's form list.
func xaAcrUpbRoutines() any {
	return xaAcrReactorConcat(
		[]any{
			xaAcrUpbDataForms(),
			xaAcrUpbRingRoutines(),
			xaAcrUpbAcceptProbeRoutines(),
			xaAcrUpbAcceptTableRoutines(),
			xaAcrUpbAcceptCqeRoutines(),
			xaAcrUpbAcceptActorRoutines(),
			xaAcrUpbAcceptCloseRoutines(),
			xaAcrUpbStashRoutines(),
			xaAcrUpbCqeRoutines(),
			xaAcrUpbCancelRoutines(),
			xaAcrUpbBeginRoutines(),
			xaAcrUpbOpRoutines(),
			xaAcrUpbReadRoutines(),
			xaAcrUpbSpillRoutines(),
			xaAcrUpbSpliceRoutines(),
			xaAcrUpbStgRoutines(),
			xaAcrUpbSendRoutines(),
			xaAcrUpbZcCqeRoutines(),
			xaAcrUpbZcWriteRoutines(),
			xaAcrUpbUdpStateRoutines(),
			xaAcrUpbUdpCqeRoutines(),
			xaAcrUpbUdpSpillRoutines(),
		},
	)
}

// Return the exact signature allowlist for every routine in xa-acr-upb-routines.
func xaAcrUpbExpectedSigs() any {
	return []any{
		[]any{"rt_acr_upb_choose", nil, []any{"i64"}},
		[]any{"rt_acr_upb_setup", []any{"i64"}, []any{"i64"}},
		[]any{"rt_acr_uring_dispose", []any{"i64"}, nil},
		[]any{"rt_acr_upb_recycle_locked", []any{"i64", "i64"}, nil},
		[]any{"rt_acr_upb_ent", []any{"i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_upb_pinned", []any{"i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_upb_accept_probe", nil, []any{"i64"}},
		[]any{"rt_acr_upb_accept_probe_connect", []any{"i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_upb_accept_probe_drain", []any{"i64"}, []any{"i64"}},
		[]any{"rt_acr_upb_accept_state", []any{"i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_upb_accept_new_locked", []any{"i64", "i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_upb_accept_pop_locked", []any{"i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_upb_accept_push_locked", []any{"i64", "i64", "i64"}, nil},
		[]any{"rt_acr_upb_accept_detach_locked", []any{"i64", "i64"}, nil},
		[]any{"rt_acr_upb_accept_clear_locked", []any{"i64", "i64"}, nil},
		[]any{"rt_acr_upb_accept_drop_locked", []any{"i64", "i64", "i64"}, nil},
		[]any{"rt_acr_upb_accept_release", []any{"i64"}, nil},
		[]any{"rt_acr_upb_accept_arm_locked", []any{"i64", "i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_upb_accept_sqe_locked", []any{"i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_upb_accept_disarm_locked", []any{"i64", "i64", "i64"}, nil},
		[]any{"rt_acr_upb_accept_has_waiter", []any{"i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_upb_accept_idle_locked", []any{"i64", "i64"}, nil},
		[]any{
			"rt_acr_upb_accept_deliver_locked",
			[]any{"i64", "i64", "i64", "i64", "i64"},
			[]any{"i64", "i64"},
		},
		[]any{"rt_acr_upb_accept_offer_locked", []any{"i64", "i64", "i64", "i64", "i64"}, []any{"i64"}},
		[]any{
			"rt_acr_upb_accept_cqe_locked",
			[]any{"i64", "i64", "i64", "i64", "i64", "i64"},
			[]any{"i64"},
		},
		[]any{"rt_acr_upb_accept_stat_locked", []any{"i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_upb_accept_kind", []any{"i64"}, []any{"i64"}},
		[]any{"rt_acr_upb_accept_ring_locked", []any{"i64"}, []any{"i64"}},
		[]any{"rt_acr_upb_accept", []any{"i64", "i64", "i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_upb_accept_resume_locked", []any{"i64", "i64", "i64"}, nil},
		[]any{
			"rt_acr_upb_accept_wait_locked",
			[]any{"i64", "i64", "i64", "i64", "i64", "i64"},
			[]any{"i64"},
		},
		[]any{"rt_acr_upb_accept_result", []any{"i64", "i64", "i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_upb_accept_saved", []any{"i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_upb_accept_close", []any{"i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_upb_accept_await", []any{"i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_upb_accept_retire_locked", []any{"i64", "i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_upb_accept_save_locked", []any{"i64", "i64", "i64"}, nil},
		[]any{"rt_acr_upb_accept_retire_cancel_locked", []any{"i64", "i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_upb_accept_drain_locked", []any{"i64", "i64", "i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_upb_sqe_locked", []any{"i64", "i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_upb_put_sqe", []any{"i64", "i64", "i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_upb_put_zc_sqe", []any{"i64", "i64", "i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_upb_push_locked", []any{"i64", "i64", "i64", "i64"}, nil},
		[]any{"rt_acr_upb_take_locked", []any{"i64", "i64", "i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_upb_forget_locked", []any{"i64", "i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_upb_dirty_mark_locked", []any{"i64", "i64"}, nil},
		[]any{"rt_acr_upb_ms_cqe_locked", []any{"i64", "i64", "i64", "i64", "i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_upb_deliver_locked", []any{"i64", "i64", "i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_upb_flush_dirty_locked", []any{"i64", "i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_upb_find_locked", []any{"i64", "i64", "i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_upb_cqe_locked", []any{"i64", "i64", "i64", "i64", "i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_upb_cancel_locked", []any{"i64", "i64", "i64"}, nil},
		[]any{"rt_acr_upb_retire_locked", []any{"i64", "i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_upb_test_stat", []any{"i64"}, []any{"i64"}},
		[]any{"rt_acr_upb_begin", []any{"i64"}, []any{"i64"}},
		[]any{"rt_acr_upb_begin_mode", []any{"i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_upb_park", []any{"i64", "i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_upb_park_wk", []any{"i64", "i64", "i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_upb_token_locked", []any{"i64", "i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_upb_stream_p", []any{"i64"}, []any{"i64"}},
		[]any{"rt_acr_upb_fill", []any{"i64", "i64", "i64", "i64", "i64", "i64"}, nil},
		[]any{"rt_acr_upb_unlock_wake", []any{"i64", "i64"}, nil},
		[]any{"rt_acr_upb_recv_locked", []any{"i64", "i64", "i64", "i64"}, []any{"i64"}},
		[]any{
			"rt_acr_upb_ring_read",
			[]any{"i64", "i64", "i64", "i64", "i64", "i64", "i64"},
			[]any{"i64"},
		},
		[]any{"rt_acr_upb_read_result", []any{"i64", "i64", "i64"}, []any{"val"}},
		[]any{"rt_acr_upb_read_staged", []any{"i64", "i64", "i64", "i64", "i64"}, []any{"val"}},
		[]any{"rt_acr_upb_read_large", []any{"i64", "i64", "i64", "i64"}, []any{"val"}},
		[]any{"rt_acr_upb_read", []any{"i64", "i64", "i64", "i64"}, []any{"val"}},
		[]any{"rt_acr_upb_spill_all_locked", []any{"i64"}, nil},
		[]any{"rt_acr_upb_spill_put_locked", []any{"i64", "i64", "i64", "i64"}, nil},
		[]any{"rt_acr_upb_spill_take", []any{"i64", "i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_upb_spill_drop", []any{"i64"}, nil},
		[]any{"rt_acr_upb_relay", []any{"i64", "i64", "i64", "i64", "i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_upb_detach_read", []any{"i64", "i64", "i64", "i64", "i64", "i64"}, []any{"i64"}},
		[]any{
			"rt_acr_upb_splice_pre",
			[]any{"i64", "i64", "i64", "i64", "i64", "i64"},
			[]any{"i64", "i64"},
		},
		[]any{"rt_acr_tcp_splice_impl", []any{"i64", "i64", "i64", "i64", "i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_upb_splice_pipe", []any{"i64", "i64", "i64", "i64", "i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_upb_stg_get", nil, []any{"i64"}},
		[]any{"rt_acr_upb_stg_put", []any{"i64"}, nil},
		[]any{"rt_acr_upb_stg_drain", nil, nil},
		[]any{"rt_acr_upb_stg_cached", nil, []any{"i64"}},
		[]any{
			"rt_acr_upb_send_loop",
			[]any{"i64", "i64", "i64", "val", "i64", "i64", "i64"},
			[]any{"i64", "i64"},
		},
		[]any{"rt_acr_upb_send_sync", []any{"i64", "i64", "val", "i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_upb_write_sync", []any{"i64", "i64", "val", "i64", "i64"}, []any{"val"}},
		[]any{"rt_acr_upb_write_ops", []any{"i64", "i64", "val", "i64", "i64"}, []any{"val"}},
		[]any{"rt_acr_upb_write", []any{"i64", "i64", "val", "i64"}, []any{"val"}},
		[]any{"rt_acr_zc_publish", []any{"i64", "i64", "i64"}, nil},
		[]any{"rt_acr_zc_cqe", []any{"i64", "i64", "i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_zc_owned_p", []any{"i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_zc_abandon", []any{"i64"}, nil},
		[]any{"rt_acr_zc_write", []any{"i64", "i64", "val", "i64"}, []any{"val"}},
		[]any{"rt_acr_zc_pressure", []any{"i64"}, []any{"i64"}},
		[]any{"rt_acr_zc_sync", []any{"i64", "i64", "val", "i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_udp_state", []any{"i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_udp_new", []any{"i64", "i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_udp_unlink", []any{"i64", "i64"}, nil},
		[]any{"rt_acr_udp_drop", []any{"i64", "i64"}, nil},
		[]any{"rt_acr_udp_free_fifo", []any{"i64"}, nil},
		[]any{"rt_acr_udp_release_msg", []any{"i64"}, nil},
		[]any{"rt_acr_udp_cancel", []any{"i64", "i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_udp_forget", []any{"i64", "i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_udp_wait_cancelled", []any{"i64", "i64"}, nil},
		[]any{"rt_acr_udp_stage", []any{"i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_udp_stash", []any{"i64", "i64", "i64", "ptr", "i64"}, []any{"i64"}},
		[]any{"rt_acr_udp_mark", []any{"i64", "i64", "i64"}, nil},
		[]any{"rt_acr_udp_flush", []any{"i64", "i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_udp_cqe_record", []any{"i64", "i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_udp_wake", []any{"i64", "i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_udp_cqe", []any{"i64", "i64", "i64", "i64", "i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_udp_spill_all", []any{"i64"}, nil},
		[]any{"rt_acr_udp_peer_p", []any{"i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_udp_peer_fallback", []any{"i64", "i64", "i64", "i64"}, nil},
	}
}

// Prepend n zero quads to the reversed data IR acc (the staging slab pool slots).
// local
func xaAcrUpbZeroQuads(acc any, n any) any {
	if (n <= 0) {
		return acc
	} else {
		return xaAcrUpbZeroQuads(xaAsm(acc, quadData(0)), alWrap((n - 1)))
	}
}

// Return the trailing uring-only .data IR: the issuer-rejection counter, the requested buffer count, and the
// staging slab pool (slot count + 1, map count, 128 slots). Emitters place it after all other data so no epoll
// offset moves.
func xaAcrUpbUringDataIr() any {
	return reverse(
		xaAcrUpbZeroQuads(
			xaAsm(
				nil,
				label("acr_uring_eexist"),
				quadData(0),
				label("acr_uring_pbuf_on"),
				quadData(0),
				label("acr_uring_batch_on"),
				quadData(0),
				label("acr_uring_accept_ok"),
				quadData(0),
				label("acr_upb_stg_cap"),
				quadData(0),
				label("acr_upb_stg_miss"),
				quadData(0),
				label("acr_uring_p3_ok"),
				quadData(0),
				label("acr_uring_p3_stats"),
				quadData(0),
				quadData(0),
				quadData(0),
				quadData(0),
				quadData(0),
				quadData(0),
				quadData(0),
				quadData(0),
				quadData(0),
				quadData(0),
				quadData(0),
				quadData(0),
				quadData(0),
				quadData(0),
				label("acr_upb_stg_slots"),
			),
			128,
		),
	)
}

