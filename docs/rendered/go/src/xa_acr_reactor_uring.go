// [Alien pure view (go) | 18 fns, 0 structs | 0 effectful]
package alien

// Alien semantics helpers used below
type AlSym string

func alSym(s string) AlSym { return AlSym(s) }

// Emit the Phase 3 feature probe and counters. Masks 2 and 4 are active capabilities.
func xaAcrP3ProbeRoutines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_p3_stat",
			[]any{
				[]any{alSym("r"), alSym("i64")},
				[]any{alSym("which"), alSym("i64")},
				[]any{alSym("delta"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("p"),
						alSym("ptr"),
						[]any{
							alSym("i64->ptr"),
							[]any{
								alSym("+"),
								[]any{alSym("+"), alSym("r"), 4352},
								[]any{alSym("shl"), []any{alSym("-"), alSym("which"), 43}, 3},
							},
						},
					},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					alSym("p"),
					0,
					[]any{alSym("+"), []any{alSym("load"), alSym("i64"), alSym("p"), 0}, alSym("delta")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_p3_stat_retire",
			[]any{[]any{alSym("r"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("i"), alSym("i64"), 0},
					[]any{alSym("base"), alSym("i64"), []any{alSym("sym-addr"), "acr_uring_p3_stats"}},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("i"), 14},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("n"),
								alSym("i64"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("r"), 4352}},
									[]any{alSym("shl"), alSym("i"), 3},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("n"), 0},
							[]any{
								alSym("xadd"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), alSym("base")},
								[]any{alSym("shl"), alSym("i"), 3},
								alSym("n"),
							},
						},
					},
					[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_p3_stat_read",
			[]any{[]any{alSym("which"), alSym("i64")}},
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
						[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_uring_p3_ok"}},
						0,
					},
					0,
				},
				[]any{alSym("ret"), 0},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("off"), alSym("i64"), []any{alSym("shl"), []any{alSym("-"), alSym("which"), 43}, 3}},
					[]any{
						alSym("p"),
						alSym("i64"),
						[]any{alSym("+"), []any{alSym("sym-addr"), "acr_uring_p3_stats"}, alSym("off")},
					},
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
				[]any{
					alSym("while"),
					[]any{alSym("=="), 1, 1},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("retired"),
								alSym("i64"),
								[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("p")}, 0},
							},
							[]any{alSym("n"), alSym("i64"), alSym("retired")},
							[]any{alSym("i"), alSym("i64"), 0},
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
											alSym("set!"),
											alSym("n"),
											[]any{
												alSym("+"),
												alSym("n"),
												[]any{
													alSym("load"),
													alSym("i64"),
													[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("r"), 4352}},
													alSym("off"),
												},
											},
										},
									},
								},
								[]any{alSym("call-void"), "rt_spin_unlock", alSym("sb")},
							},
							[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("=="),
								alSym("retired"),
								[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("p")}, 0},
							},
							[]any{alSym("ret"), alSym("n")},
						},
					},
				},
				[]any{alSym("ret"), 0},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_p3_probe",
			nil,
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("impl"),
				[]any{alSym("apple"), []any{alSym("ret"), 0}},
				[]any{alSym("android"), []any{alSym("ret"), 0}},
				[]any{alSym("acr-lib"), []any{alSym("ret"), 0}},
				[]any{
					alSym("portable"),
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("zc"),
								alSym("i64"),
								[]any{
									alSym("call"),
									"rt_acr_parse_env_u64",
									[]any{alSym("val->i64"), []any{alSym("data"), "acr_d_env_uring_send_zc"}},
									24,
									0,
									0,
									1,
								},
							},
							[]any{
								alSym("udp"),
								alSym("i64"),
								[]any{
									alSym("call"),
									"rt_acr_parse_env_u64",
									[]any{alSym("val->i64"), []any{alSym("data"), "acr_d_env_uring_udp_mshot"}},
									26,
									0,
									0,
									1,
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), []any{alSym("or"), alSym("zc"), alSym("udp")}, 0},
							[]any{alSym("ret"), 0},
						},
						[]any{alSym("tailcall"), "rt_acr_p3_probe_requested", alSym("zc"), alSym("udp")},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_p3_probe_requested",
			[]any{[]any{alSym("zc"), alSym("i64")}, []any{alSym("udp"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("r"), alSym("i64"), []any{alSym("call"), "rt_acr_uring_open", 1, 12800}},
					[]any{alSym("probe"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 400}}},
					[]any{alSym("bits"), alSym("i64"), 0},
				},
				[]any{alSym("if"), []any{alSym("=="), alSym("r"), 0}, []any{alSym("ret"), 0}},
				[]any{alSym("memset"), []any{alSym("i64->ptr"), alSym("probe")}, 0, 400},
				[]any{
					alSym("if"),
					[]any{
						alSym(">="),
						[]any{
							alSym("call"),
							"rt_acr_sys_io_uring_register",
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 0},
							8,
							alSym("probe"),
							48,
						},
						0,
					},
					[]any{
						alSym("progn"),
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("!="), alSym("zc"), 0},
								[]any{
									alSym("!="),
									[]any{
										alSym("and"),
										[]any{
											alSym("zext"),
											alSym("i64"),
											[]any{alSym("load"), alSym("i16"), []any{alSym("i64->ptr"), alSym("probe")}, 394},
										},
										1,
									},
									0,
								},
							},
							[]any{alSym("set!"), alSym("bits"), 4},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("!="), alSym("udp"), 0},
								[]any{
									alSym("!="),
									[]any{
										alSym("and"),
										[]any{
											alSym("zext"),
											alSym("i64"),
											[]any{alSym("load"), alSym("i16"), []any{alSym("i64->ptr"), alSym("probe")}, 98},
										},
										1,
									},
									0,
								},
								[]any{alSym("!="), []any{alSym("call"), "rt_acr_uring_enable_locked", alSym("r")}, 0},
								[]any{alSym("!="), []any{alSym("call"), "rt_acr_udp_probe", alSym("r")}, 0},
							},
							[]any{alSym("set!"), alSym("bits"), []any{alSym("or"), alSym("bits"), 2}},
						},
					},
				},
				[]any{alSym("call-void"), "rt_acr_uring_dispose", alSym("r")},
				[]any{alSym("ret"), alSym("bits")},
			},
		},
	}
}

// Emit the UDP provided-buffer group, separate from the TCP group's 4 KiB buffers.
func xaAcrUdpRingRoutines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_udp_ring_setup",
			[]any{[]any{alSym("r"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("old"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4280},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("old"), 0},
					[]any{alSym("ret"), []any{alSym("if"), []any{alSym("<"), alSym("old"), 0}, 0, 1}},
				},
			},
			[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4280, -1},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("br"), alSym("i64"), []any{alSym("sys"), alSym("mmap"), 0, 4096, 3, 34, -1, 0}}},
				[]any{alSym("if"), []any{alSym("<="), alSym("br"), 0}, []any{alSym("ret"), 0}},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("base"),
							alSym("i64"),
							[]any{alSym("sys"), alSym("mmap"), 0, 17825792, 3, 34, -1, 0},
						},
						[]any{alSym("reg"), alSym("ptr"), []any{alSym("alloca"), 40}},
						[]any{alSym("i"), alSym("i64"), 0},
					},
					[]any{
						alSym("if"),
						[]any{alSym("<="), alSym("base"), 0},
						[]any{
							alSym("progn"),
							[]any{alSym("sys-void"), alSym("munmap"), alSym("br"), 4096},
							[]any{alSym("ret"), 0},
						},
					},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("i"), 256},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("p"),
									alSym("ptr"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("br"), []any{alSym("shl"), alSym("i"), 4}}},
								},
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								alSym("p"),
								0,
								[]any{alSym("+"), alSym("base"), []any{alSym("*"), alSym("i"), 69632}},
							},
							[]any{alSym("store"), alSym("i32"), alSym("p"), 8, []any{alSym("trunc"), alSym("i32"), 69632}},
							[]any{
								alSym("store"),
								alSym("i16"),
								alSym("p"),
								12,
								[]any{alSym("trunc"), alSym("i16"), alSym("i")},
							},
						},
						[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
					},
					[]any{
						alSym("store-rel"),
						alSym("i16"),
						[]any{alSym("i64->ptr"), alSym("br")},
						14,
						[]any{alSym("trunc"), alSym("i16"), 256},
					},
					[]any{alSym("memset"), alSym("reg"), 0, 40},
					[]any{alSym("store"), alSym("i64"), alSym("reg"), 0, alSym("br")},
					[]any{alSym("store"), alSym("i32"), alSym("reg"), 8, []any{alSym("trunc"), alSym("i32"), 256}},
					[]any{alSym("store"), alSym("i16"), alSym("reg"), 12, []any{alSym("trunc"), alSym("i16"), 2}},
					[]any{
						alSym("if"),
						[]any{
							alSym("<"),
							[]any{
								alSym("call"),
								"rt_acr_sys_io_uring_register",
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 0},
								22,
								[]any{alSym("ptr->i64"), alSym("reg")},
								1,
							},
							0,
						},
						[]any{
							alSym("progn"),
							[]any{alSym("sys-void"), alSym("munmap"), alSym("base"), 17825792},
							[]any{alSym("sys-void"), alSym("munmap"), alSym("br"), 4096},
							[]any{alSym("ret"), 0},
						},
					},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4288, alSym("base")},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4296, 256},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4280, alSym("br")},
					[]any{alSym("ret"), 1},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_udp_recycle",
			[]any{[]any{alSym("r"), alSym("i64")}, []any{alSym("bid"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("br"),
						alSym("ptr"),
						[]any{
							alSym("i64->ptr"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4280},
						},
					},
					[]any{
						alSym("tail"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4296},
					},
					[]any{
						alSym("p"),
						alSym("ptr"),
						[]any{
							alSym("i64->ptr"),
							[]any{
								alSym("+"),
								[]any{alSym("ptr->i64"), alSym("br")},
								[]any{alSym("shl"), []any{alSym("and"), alSym("tail"), 255}, 4},
							},
						},
					},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					alSym("p"),
					0,
					[]any{
						alSym("+"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4288},
						[]any{alSym("*"), alSym("bid"), 69632},
					},
				},
				[]any{alSym("store"), alSym("i32"), alSym("p"), 8, []any{alSym("trunc"), alSym("i32"), 69632}},
				[]any{
					alSym("store"),
					alSym("i16"),
					alSym("p"),
					12,
					[]any{alSym("trunc"), alSym("i16"), alSym("bid")},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), alSym("r")},
					4296,
					[]any{alSym("and"), []any{alSym("+"), alSym("tail"), 1}, 65535},
				},
				[]any{
					alSym("store-rel"),
					alSym("i16"),
					alSym("br"),
					14,
					[]any{alSym("trunc"), alSym("i16"), []any{alSym("+"), alSym("tail"), 1}},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_udp_sqe",
			[]any{
				[]any{alSym("r"), alSym("i64")},
				[]any{alSym("fd"), alSym("i64")},
				[]any{alSym("msg"), alSym("i64")},
				[]any{alSym("id"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{
					alSym("and"),
					[]any{
						alSym(">="),
						[]any{alSym("call"), "rt_acr_uring_pending", alSym("r")},
						[]any{alSym("call"), "rt_acr_uring_batch_limit", alSym("r")},
					},
					[]any{alSym("=="), []any{alSym("call"), "rt_acr_uring_flush_locked", alSym("r")}, 0},
				},
				[]any{alSym("ret"), 0},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("st"),
						alSym("ptr"),
						[]any{
							alSym("i64->ptr"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 64},
						},
					},
					[]any{
						alSym("seq"),
						alSym("i64"),
						[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("st"), 0}},
					},
					[]any{
						alSym("slot"),
						alSym("i64"),
						[]any{
							alSym("and"),
							alSym("seq"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 80},
						},
					},
					[]any{
						alSym("p"),
						alSym("ptr"),
						[]any{
							alSym("i64->ptr"),
							[]any{
								alSym("+"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 24},
								[]any{alSym("shl"), alSym("slot"), 6},
							},
						},
					},
				},
				[]any{alSym("memset"), alSym("p"), 0, 64},
				[]any{
					alSym("store"),
					alSym("i64"),
					alSym("p"),
					0,
					[]any{alSym("or"), 139274, []any{alSym("shl"), alSym("fd"), 32}},
				},
				[]any{alSym("store"), alSym("i64"), alSym("p"), 16, alSym("msg")},
				[]any{alSym("store"), alSym("i32"), alSym("p"), 24, []any{alSym("trunc"), alSym("i32"), 1}},
				[]any{alSym("store"), alSym("i64"), alSym("p"), 32, alSym("id")},
				[]any{alSym("store"), alSym("i16"), alSym("p"), 40, []any{alSym("trunc"), alSym("i16"), 2}},
				[]any{
					alSym("store"),
					alSym("i32"),
					[]any{
						alSym("i64->ptr"),
						[]any{
							alSym("+"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 72},
							[]any{alSym("shl"), alSym("slot"), 2},
						},
					},
					0,
					[]any{alSym("trunc"), alSym("i32"), alSym("slot")},
				},
				[]any{
					alSym("store-rel"),
					alSym("i32"),
					alSym("st"),
					0,
					[]any{alSym("trunc"), alSym("i32"), []any{alSym("+"), alSym("seq"), 1}},
				},
				[]any{alSym("ret"), 1},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_udp_ring_dispose",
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
					[]any{
						alSym("br"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4280},
					},
					[]any{
						alSym("idx"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4272},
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
						[]any{alSym("call-void"), "rt_acr_udp_release_msg", alSym("a")},
						[]any{alSym("call-void"), "rt_acr_udp_free_fifo", alSym("a")},
						[]any{alSym("set!"), alSym("a"), alSym("next")},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("idx"), 0},
					[]any{alSym("sys-void"), alSym("munmap"), alSym("idx"), 524288},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym(">"), alSym("br"), 0},
						[]any{
							alSym("=="),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4264},
							0,
						},
					},
					[]any{
						alSym("progn"),
						[]any{
							alSym("sys-void"),
							alSym("munmap"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4288},
							17825792,
						},
						[]any{alSym("sys-void"), alSym("munmap"), alSym("br"), 4096},
					},
				},
			},
		},
	}
}

// Emit a live loopback probe so kernels with only single-shot RECVMSG retain readiness I/O.
func xaAcrUdpProbeRoutines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_udp_probe",
			[]any{[]any{alSym("r"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("fd"), alSym("i64"), []any{alSym("sys"), alSym("socket"), 2, 526338, 0}}},
				[]any{alSym("if"), []any{alSym("<"), alSym("fd"), 0}, []any{alSym("ret"), 0}},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("ok"),
							alSym("i64"),
							[]any{alSym("call"), "rt_acr_udp_probe_fd", alSym("r"), alSym("fd")},
						},
					},
					[]any{alSym("sys-void"), alSym("close"), alSym("fd")},
					[]any{alSym("ret"), alSym("ok")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_udp_probe_fd",
			[]any{[]any{alSym("r"), alSym("i64")}, []any{alSym("fd"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("sa"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 16}}},
					[]any{alSym("alen"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 8}}},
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
						[]any{alSym("<"), []any{alSym("sys"), alSym("bind"), alSym("fd"), alSym("sa"), 16}, 0},
						[]any{
							alSym("<"),
							[]any{alSym("call"), "rt_acr_sys_getsockname", alSym("fd"), alSym("sa"), alSym("alen")},
							0,
						},
						[]any{
							alSym("!="),
							[]any{alSym("sys"), alSym("sendto"), alSym("fd"), alSym("sa"), 1, 16448, alSym("sa"), 16},
							1,
						},
						[]any{alSym("=="), []any{alSym("call"), "rt_acr_udp_ring_setup", alSym("r")}, 0},
					},
					[]any{alSym("ret"), 0},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("m"), alSym("i64"), []any{alSym("sys"), alSym("mmap"), 0, 4096, 3, 34, -1, 0}}},
					[]any{alSym("if"), []any{alSym("<="), alSym("m"), 0}, []any{alSym("ret"), 0}},
					[]any{
						alSym("store"),
						alSym("i32"),
						[]any{alSym("i64->ptr"), alSym("m")},
						8,
						[]any{alSym("trunc"), alSym("i32"), 28},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("bits"), alSym("i64"), 0}, []any{alSym("i"), alSym("i64"), 0}},
						[]any{
							alSym("if"),
							[]any{
								alSym("!="),
								[]any{alSym("call"), "rt_acr_udp_sqe", alSym("r"), alSym("fd"), alSym("m"), 1},
								0,
							},
							[]any{
								alSym("progn"),
								[]any{alSym("call-void"), "rt_acr_uring_submit_wait", alSym("r"), 1, 100000000},
								[]any{alSym("set!"), alSym("bits"), []any{alSym("call"), "rt_acr_udp_probe_cq", alSym("r"), 0}},
								[]any{
									alSym("if"),
									[]any{alSym("=="), []any{alSym("and"), alSym("bits"), 2}, 0},
									[]any{
										alSym("if"),
										[]any{alSym("!="), []any{alSym("call"), "rt_acr_uring_put_locked", alSym("r"), 14, -1, 1, 2}, 0},
										[]any{
											alSym("while"),
											[]any{
												alSym("and"),
												[]any{alSym("<"), alSym("i"), 3},
												[]any{alSym("=="), []any{alSym("and"), alSym("bits"), 2}, 0},
											},
											[]any{
												alSym("call-void"),
												"rt_acr_uring_submit_wait",
												alSym("r"),
												[]any{alSym("call"), "rt_acr_uring_pending", alSym("r")},
												10000000,
											},
											[]any{
												alSym("set!"),
												alSym("bits"),
												[]any{alSym("call"), "rt_acr_udp_probe_cq", alSym("r"), alSym("bits")},
											},
											[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
										},
									},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("and"), alSym("bits"), 2}, 0},
							[]any{alSym("sys-void"), alSym("munmap"), alSym("m"), 4096},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4264, 1},
						},
						[]any{alSym("ret"), []any{alSym("if"), []any{alSym("=="), alSym("bits"), 3}, 1, 0}},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_udp_probe_cq",
			[]any{[]any{alSym("r"), alSym("i64")}, []any{alSym("bits0"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("ch"),
						alSym("ptr"),
						[]any{
							alSym("i64->ptr"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 96},
						},
					},
					[]any{
						alSym("h"),
						alSym("i64"),
						[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("ch"), 0}},
					},
					[]any{
						alSym("end"),
						alSym("i64"),
						[]any{
							alSym("zext"),
							alSym("i64"),
							[]any{
								alSym("load-acq"),
								alSym("i32"),
								[]any{
									alSym("i64->ptr"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 104},
								},
								0,
							},
						},
					},
					[]any{
						alSym("cq"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 112},
					},
					[]any{alSym("bits"), alSym("i64"), alSym("bits0")},
				},
				[]any{
					alSym("while"),
					[]any{alSym("!="), alSym("h"), alSym("end")},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("p"),
								alSym("ptr"),
								[]any{
									alSym("i64->ptr"),
									[]any{
										alSym("+"),
										alSym("cq"),
										[]any{
											alSym("shl"),
											[]any{
												alSym("and"),
												alSym("h"),
												[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 120},
											},
											4,
										},
									},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), []any{alSym("load"), alSym("i64"), alSym("p"), 0}, 1},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("flags"),
										alSym("i64"),
										[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("p"), 12}},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("=="), []any{alSym("and"), alSym("flags"), 2}, 0},
									[]any{alSym("set!"), alSym("bits"), []any{alSym("or"), alSym("bits"), 2}},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{alSym("=="), []any{alSym("and"), alSym("flags"), 3}, 3},
										[]any{
											alSym(">="),
											[]any{alSym("sext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("p"), 8}},
											45,
										},
									},
									[]any{alSym("set!"), alSym("bits"), []any{alSym("or"), alSym("bits"), 1}},
								},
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
					alSym("ch"),
					0,
					[]any{alSym("trunc"), alSym("i32"), alSym("h")},
				},
				[]any{alSym("ret"), alSym("bits")},
			},
		},
	}
}

// Emit the issuer's bounded drain before it destroys a Phase 3 ring.
func xaAcrP3RetireRoutines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_p3_discard_sq",
			[]any{[]any{alSym("r"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{
					alSym("and"),
					[]any{
						alSym("=="),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4240},
						0,
					},
					[]any{
						alSym("=="),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4256},
						0,
					},
				},
				[]any{alSym("ret")},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("head"),
						alSym("ptr"),
						[]any{
							alSym("i64->ptr"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 56},
						},
					},
					[]any{
						alSym("tail"),
						alSym("ptr"),
						[]any{
							alSym("i64->ptr"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 64},
						},
					},
					[]any{
						alSym("i"),
						alSym("i64"),
						[]any{alSym("zext"), alSym("i64"), []any{alSym("load-acq"), alSym("i32"), alSym("head"), 0}},
					},
					[]any{
						alSym("end"),
						alSym("i64"),
						[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("tail"), 0}},
					},
				},
				[]any{
					alSym("while"),
					[]any{alSym("!="), alSym("i"), alSym("end")},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("slot"),
								alSym("i64"),
								[]any{
									alSym("and"),
									alSym("i"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 80},
								},
							},
							[]any{
								alSym("p"),
								alSym("ptr"),
								[]any{
									alSym("i64->ptr"),
									[]any{
										alSym("+"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 24},
										[]any{alSym("shl"), alSym("slot"), 6},
									},
								},
							},
							[]any{
								alSym("op"),
								alSym("i64"),
								[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("p"), 0}},
							},
							[]any{alSym("id"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("p"), 32}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("op"), 47},
							[]any{alSym("call"), "rt_acr_zc_cqe", alSym("r"), alSym("id"), -125, 0},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("op"), 10},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("a"),
										alSym("i64"),
										[]any{
											alSym("call"),
											"rt_acr_udp_cqe_record",
											alSym("r"),
											[]any{alSym("-"), []any{alSym("and"), alSym("id"), 131071}, 1},
											alSym("id"),
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("a"), 0},
									[]any{
										alSym("progn"),
										[]any{
											alSym("store"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), alSym("a")},
											32,
											[]any{
												alSym("and"),
												[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("a")}, 32},
												12,
											},
										},
										[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("a")}, 24, 0},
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
							},
						},
					},
					[]any{
						alSym("set!"),
						alSym("i"),
						[]any{alSym("and"), []any{alSym("+"), alSym("i"), 1}, 4294967295},
					},
				},
				[]any{
					alSym("store-rel"),
					alSym("i32"),
					alSym("tail"),
					0,
					[]any{alSym("load-acq"), alSym("i32"), alSym("head"), 0},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_p3_cancel",
			[]any{
				[]any{alSym("sb"), alSym("i64")},
				[]any{alSym("r"), alSym("i64")},
				[]any{alSym("id"), alSym("i64")},
				[]any{alSym("wake0"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("head"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 56},
					},
					[]any{
						alSym("tail"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 64},
					},
					[]any{
						alSym("seq"),
						alSym("i64"),
						[]any{
							alSym("zext"),
							alSym("i64"),
							[]any{alSym("load-acq"), alSym("i32"), []any{alSym("i64->ptr"), alSym("head")}, 0},
						},
					},
					[]any{alSym("wake"), alSym("i64"), alSym("wake0")},
					[]any{alSym("retry"), alSym("i64"), 0},
				},
				[]any{
					alSym("call-void"),
					"rt_acr_uring_sqe",
					alSym("r"),
					alSym("seq"),
					14,
					-1,
					alSym("id"),
					[]any{alSym("xor"), alSym("id"), -1},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), alSym("r")},
					256,
					[]any{
						alSym("+"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 256},
						1,
					},
				},
				[]any{
					alSym("store-rel"),
					alSym("i32"),
					[]any{alSym("i64->ptr"), alSym("tail")},
					0,
					[]any{alSym("trunc"), alSym("i32"), []any{alSym("+"), alSym("seq"), 1}},
				},
				[]any{
					alSym("while"),
					[]any{
						alSym("and"),
						[]any{alSym("<"), alSym("retry"), 4},
						[]any{alSym("!="), []any{alSym("call"), "rt_acr_uring_pending", alSym("r")}, 0},
					},
					[]any{alSym("call"), "rt_acr_uring_enter", alSym("r"), 1, 0, 1, 0, 0},
					[]any{
						alSym("set!"),
						alSym("wake"),
						[]any{alSym("call"), "rt_acr_uring_harvest_locked", alSym("sb"), alSym("r"), alSym("wake")},
					},
					[]any{alSym("set!"), alSym("retry"), []any{alSym("+"), alSym("retry"), 1}},
				},
				[]any{
					alSym("store-rel"),
					alSym("i32"),
					[]any{alSym("i64->ptr"), alSym("tail")},
					0,
					[]any{alSym("load-acq"), alSym("i32"), []any{alSym("i64->ptr"), alSym("head")}, 0},
				},
				[]any{alSym("ret"), alSym("wake")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_p3_cancel_writes",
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
						alSym("p"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4240},
					},
					[]any{alSym("wake"), alSym("i64"), alSym("wake0")},
				},
				[]any{
					alSym("while"),
					[]any{alSym("!="), alSym("p"), 0},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{
								alSym("!="),
								[]any{
									alSym("and"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("p")}, 16},
									1,
								},
								0,
							},
							[]any{
								alSym("=="),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("p")}, 24},
								0,
							},
						},
						[]any{
							alSym("progn"),
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("p")}, 24, 1},
							[]any{
								alSym("set!"),
								alSym("wake"),
								[]any{
									alSym("call"),
									"rt_acr_p3_cancel",
									alSym("sb"),
									alSym("r"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("p")}, 8},
									alSym("wake"),
								},
							},
							[]any{
								alSym("set!"),
								alSym("p"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4240},
							},
						},
						[]any{
							alSym("set!"),
							alSym("p"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("p")}, 0},
						},
					},
				},
				[]any{alSym("ret"), alSym("wake")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_p3_retire",
			[]any{
				[]any{alSym("sb"), alSym("i64")},
				[]any{alSym("r"), alSym("i64")},
				[]any{alSym("wake0"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{
					alSym("and"),
					[]any{
						alSym("=="),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4240},
						0,
					},
					[]any{
						alSym("=="),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4264},
						0,
					},
				},
				[]any{
					alSym("progn"),
					[]any{alSym("call-void"), "rt_acr_udp_spill_all", alSym("r")},
					[]any{alSym("ret"), alSym("wake0")},
				},
			},
			[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4304, 1},
			[]any{
				alSym("if"),
				[]any{
					alSym("!="),
					[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4312},
					0,
				},
				[]any{
					alSym("progn"),
					[]any{alSym("call-void"), "rt_acr_udp_spill_all", alSym("r")},
					[]any{alSym("ret"), alSym("wake0")},
				},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("a"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4256},
					},
					[]any{alSym("wake"), alSym("i64"), alSym("wake0")},
					[]any{alSym("i"), alSym("i64"), 0},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("call"), "rt_acr_uring_cq_ready", alSym("r")}, 0},
					[]any{
						alSym("set!"),
						alSym("wake"),
						[]any{alSym("call"), "rt_acr_uring_harvest_locked", alSym("sb"), alSym("r"), alSym("wake")},
					},
				},
				[]any{
					alSym("set!"),
					alSym("wake"),
					[]any{alSym("call"), "rt_acr_p3_cancel_writes", alSym("sb"), alSym("r"), alSym("wake")},
				},
				[]any{
					alSym("while"),
					[]any{alSym("!="), alSym("a"), 0},
					[]any{
						alSym("if"),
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
							alSym("set!"),
							alSym("wake"),
							[]any{
								alSym("call"),
								"rt_acr_p3_cancel",
								alSym("sb"),
								alSym("r"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("a")}, 24},
								alSym("wake"),
							},
						},
					},
					[]any{
						alSym("set!"),
						alSym("a"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("a")}, 0},
					},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("i"), 8},
					[]any{
						alSym("if"),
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
							alSym("and"),
							[]any{
								alSym("=="),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4240},
								0,
							},
							[]any{
								alSym("=="),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4264},
								0,
							},
						},
						[]any{alSym("break")},
					},
					[]any{alSym("call-void"), "rt_acr_uring_wait", alSym("r"), 10000000},
					[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("call"), "rt_acr_uring_cq_ready", alSym("r")}, 0},
					[]any{
						alSym("set!"),
						alSym("wake"),
						[]any{alSym("call"), "rt_acr_uring_harvest_locked", alSym("sb"), alSym("r"), alSym("wake")},
					},
				},
				[]any{alSym("call-void"), "rt_acr_udp_spill_all", alSym("r")},
				[]any{alSym("ret"), alSym("wake")},
			},
		},
	}
}

// Emit ring creation, per-shard ring setup, queue reset and deferred ring enable.
// local
func xaAcrReactorUringSetupRoutines() any {
	return []any{[]any{alSym("routine"), "rt_acr_uring_open", []any{[]any{alSym("multi"), alSym("i64")}, []any{alSym("mode"), alSym("i64")}}, alSym("->"), []any{alSym("i64")}, []any{alSym("attrs"), alSym("noguard")}, []any{alSym("let*"), []any{
		[]any{
			alSym("test_gen"),
			alSym("i64"),
			[]any{
				alSym("call"),
				"rt_acr_parse_env_u64",
				[]any{alSym("val->i64"), []any{alSym("data"), "acr_d_env_uring_test_gen"}},
				25,
				0,
				0,
				2147483646,
			},
		},
		[]any{
			alSym("test_fail"),
			alSym("i64"),
			[]any{
				alSym("call"),
				"rt_acr_parse_env_u64",
				[]any{alSym("val->i64"), []any{alSym("data"), "acr_d_env_uring_test_fail"}},
				32,
				0,
				0,
				2147483646,
			},
		},
		[]any{alSym("p"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 120}}},
		[]any{alSym("probe"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 136}}},
		[]any{
			alSym("ops"),
			alSym("i64"),
			[]any{alSym("if"), []any{alSym("!="), alSym("multi"), 0}, 15, 8},
		},
		[]any{alSym("i"), alSym("i64"), 0},
	}, []any{
		alSym("while"),
		[]any{alSym("<"), alSym("i"), 120},
		[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("p")}, alSym("i"), 0},
		[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 8}},
	}, []any{
		alSym("if"),
		[]any{alSym("!="), alSym("mode"), 0},
		[]any{
			alSym("store"),
			alSym("i32"),
			[]any{alSym("i64->ptr"), alSym("p")},
			8,
			[]any{alSym("trunc"), alSym("i32"), []any{alSym("or"), alSym("mode"), 64}},
		},
	}, []any{alSym("let*"), []any{
		[]any{
			alSym("fd"),
			alSym("i64"),
			[]any{alSym("call"), "rt_acr_sys_io_uring_setup", 256, alSym("p")},
		},
		[]any{
			alSym("feat"),
			alSym("i64"),
			[]any{
				alSym("zext"),
				alSym("i64"),
				[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("p")}, 20},
			},
		},
	}, []any{alSym("if"), []any{alSym("<"), alSym("fd"), 0}, []any{alSym("ret"), 0}}, []any{alSym("set!"), alSym("i"), 0}, []any{
		alSym("while"),
		[]any{alSym("<"), alSym("i"), []any{alSym("+"), 16, []any{alSym("shl"), alSym("ops"), 3}}},
		[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("probe")}, alSym("i"), 0},
		[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 8}},
	}, []any{
		alSym("let*"),
		[]any{
			[]any{alSym("cancel"), alSym("i64"), []any{alSym("-"), alSym("ops"), 1}},
			[]any{
				alSym("off"),
				alSym("i64"),
				[]any{alSym("+"), 16, []any{alSym("shl"), alSym("cancel"), 3}},
			},
		},
		[]any{
			alSym("if"),
			[]any{
				alSym("or"),
				[]any{alSym("!="), []any{alSym("and"), alSym("feat"), 258}, 258},
				[]any{
					alSym("<"),
					[]any{
						alSym("call"),
						"rt_acr_sys_io_uring_register",
						alSym("fd"),
						8,
						alSym("probe"),
						alSym("ops"),
					},
					0,
				},
				[]any{
					alSym("<"),
					[]any{
						alSym("zext"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("probe")}, 1},
					},
					alSym("ops"),
				},
				[]any{
					alSym("!="),
					[]any{
						alSym("zext"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("probe")}, 64},
					},
					6,
				},
				[]any{
					alSym("!="),
					[]any{
						alSym("zext"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("probe")}, alSym("off")},
					},
					alSym("cancel"),
				},
				[]any{
					alSym("=="),
					[]any{
						alSym("and"),
						[]any{
							alSym("zext"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i16"), []any{alSym("i64->ptr"), alSym("probe")}, 66},
						},
						1,
					},
					0,
				},
				[]any{
					alSym("=="),
					[]any{
						alSym("and"),
						[]any{
							alSym("zext"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i16"),
								[]any{alSym("i64->ptr"), alSym("probe")},
								[]any{alSym("+"), alSym("off"), 2},
							},
						},
						1,
					},
					0,
				},
				[]any{
					alSym("and"),
					[]any{alSym("=="), alSym("mode"), 0},
					[]any{
						alSym("<"),
						[]any{alSym("call"), "rt_acr_sys_io_uring_enter", alSym("fd"), 0, 0, 0, 0, 0},
						0,
					},
				},
			},
			[]any{
				alSym("progn"),
				[]any{alSym("sys-void"), alSym("close"), alSym("fd")},
				[]any{alSym("ret"), 0},
			},
		},
	}, []any{
		alSym("let*"),
		[]any{
			[]any{
				alSym("ne"),
				alSym("i64"),
				[]any{
					alSym("zext"),
					alSym("i64"),
					[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("p")}, 0},
				},
			},
			[]any{
				alSym("nc"),
				alSym("i64"),
				[]any{
					alSym("zext"),
					alSym("i64"),
					[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("p")}, 4},
				},
			},
			[]any{
				alSym("arr"),
				alSym("i64"),
				[]any{
					alSym("zext"),
					alSym("i64"),
					[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("p")}, 64},
				},
			},
			[]any{
				alSym("cqe"),
				alSym("i64"),
				[]any{
					alSym("zext"),
					alSym("i64"),
					[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("p")}, 100},
				},
			},
			[]any{
				alSym("sl"),
				alSym("i64"),
				[]any{alSym("+"), alSym("arr"), []any{alSym("*"), alSym("ne"), 4}},
			},
			[]any{
				alSym("cl"),
				alSym("i64"),
				[]any{alSym("+"), alSym("cqe"), []any{alSym("*"), alSym("nc"), 16}},
			},
			[]any{alSym("one"), alSym("i64"), []any{alSym("and"), alSym("feat"), 1}},
			[]any{
				alSym("slen"),
				alSym("i64"),
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("!="), alSym("one"), 0},
						[]any{alSym(">"), alSym("cl"), alSym("sl")},
					},
					alSym("cl"),
					alSym("sl"),
				},
			},
			[]any{alSym("elen"), alSym("i64"), []any{alSym("*"), alSym("ne"), 64}},
			[]any{alSym("r"), alSym("i64"), 0},
		},
		[]any{
			alSym("if"),
			[]any{
				alSym("or"),
				[]any{alSym("<="), alSym("ne"), 0},
				[]any{alSym(">"), alSym("ne"), 256},
				[]any{alSym("!="), []any{alSym("and"), alSym("ne"), []any{alSym("-"), alSym("ne"), 1}}, 0},
				[]any{alSym("<"), alSym("nc"), alSym("ne")},
				[]any{alSym("!="), []any{alSym("and"), alSym("nc"), []any{alSym("-"), alSym("nc"), 1}}, 0},
			},
			[]any{
				alSym("progn"),
				[]any{alSym("sys-void"), alSym("close"), alSym("fd")},
				[]any{alSym("ret"), 0},
			},
		},
		[]any{alSym("set!"), alSym("r"), []any{alSym("sys"), alSym("mmap"), 0, 8192, 3, 34, -1, 0}},
		[]any{
			alSym("if"),
			[]any{alSym("<="), alSym("r"), 0},
			[]any{
				alSym("progn"),
				[]any{alSym("sys-void"), alSym("close"), alSym("fd")},
				[]any{alSym("ret"), 0},
			},
		},
		[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 0, alSym("fd")},
		[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 32, alSym("slen")},
		[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 40, alSym("cl")},
		[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 48, alSym("elen")},
		[]any{
			alSym("store"),
			alSym("i64"),
			[]any{alSym("i64->ptr"), alSym("r")},
			224,
			[]any{alSym("+"), alSym("r"), 384},
		},
		[]any{
			alSym("store"),
			alSym("i64"),
			[]any{alSym("i64->ptr"), alSym("r")},
			232,
			[]any{alSym("if"), []any{alSym("=="), alSym("mode"), 0}, 1, 0},
		},
		[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 240, alSym("mode")},
		[]any{
			alSym("if"),
			[]any{alSym("!="), []any{alSym("and"), alSym("mode"), 8192}, 0},
			[]any{
				alSym("store"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), alSym("r")},
				4184,
				[]any{
					alSym("load-acq"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_uring_batch_on"}},
					0,
				},
			},
		},
		[]any{
			alSym("let"),
			[]any{
				[]any{
					alSym("sq"),
					alSym("i64"),
					[]any{alSym("sys"), alSym("mmap"), 0, alSym("slen"), 3, 1, alSym("fd"), 0},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym("<="), alSym("sq"), 0},
				[]any{
					alSym("progn"),
					[]any{alSym("call-void"), "rt_acr_uring_dispose", alSym("r")},
					[]any{alSym("ret"), 0},
				},
			},
			[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 8, alSym("sq")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("cq"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("one"), 0},
							alSym("sq"),
							[]any{alSym("sys"), alSym("mmap"), 0, alSym("cl"), 3, 1, alSym("fd"), 134217728},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("<="), alSym("cq"), 0},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_acr_uring_dispose", alSym("r")},
						[]any{alSym("ret"), 0},
					},
				},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 16, alSym("cq")},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("es"),
							alSym("i64"),
							[]any{alSym("sys"), alSym("mmap"), 0, alSym("elen"), 3, 1, alSym("fd"), 268435456},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("<="), alSym("es"), 0},
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_acr_uring_dispose", alSym("r")},
							[]any{alSym("ret"), 0},
						},
					},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 24, alSym("es")},
				},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("cq"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 16},
					},
					[]any{
						alSym("sm"),
						alSym("i64"),
						[]any{
							alSym("zext"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i32"),
								[]any{
									alSym("i64->ptr"),
									[]any{
										alSym("+"),
										alSym("sq"),
										[]any{
											alSym("zext"),
											alSym("i64"),
											[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("p")}, 48},
										},
									},
								},
								0,
							},
						},
					},
					[]any{
						alSym("cm"),
						alSym("i64"),
						[]any{
							alSym("zext"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i32"),
								[]any{
									alSym("i64->ptr"),
									[]any{
										alSym("+"),
										alSym("cq"),
										[]any{
											alSym("zext"),
											alSym("i64"),
											[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("p")}, 88},
										},
									},
								},
								0,
							},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), alSym("sm"), []any{alSym("-"), alSym("ne"), 1}},
						[]any{alSym("!="), alSym("cm"), []any{alSym("-"), alSym("nc"), 1}},
						[]any{
							alSym("!="),
							[]any{
								alSym("zext"),
								alSym("i64"),
								[]any{
									alSym("load"),
									alSym("i32"),
									[]any{
										alSym("i64->ptr"),
										[]any{
											alSym("+"),
											alSym("sq"),
											[]any{
												alSym("zext"),
												alSym("i64"),
												[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("p")}, 52},
											},
										},
									},
									0,
								},
							},
							alSym("ne"),
						},
						[]any{
							alSym("!="),
							[]any{
								alSym("zext"),
								alSym("i64"),
								[]any{
									alSym("load"),
									alSym("i32"),
									[]any{
										alSym("i64->ptr"),
										[]any{
											alSym("+"),
											alSym("cq"),
											[]any{
												alSym("zext"),
												alSym("i64"),
												[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("p")}, 92},
											},
										},
									},
									0,
								},
							},
							alSym("nc"),
						},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_acr_uring_dispose", alSym("r")},
						[]any{alSym("ret"), 0},
					},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), alSym("r")},
					56,
					[]any{
						alSym("+"),
						alSym("sq"),
						[]any{
							alSym("zext"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("p")}, 40},
						},
					},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), alSym("r")},
					64,
					[]any{
						alSym("+"),
						alSym("sq"),
						[]any{
							alSym("zext"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("p")}, 44},
						},
					},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), alSym("r")},
					168,
					[]any{
						alSym("+"),
						alSym("sq"),
						[]any{
							alSym("zext"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("p")}, 56},
						},
					},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), alSym("r")},
					72,
					[]any{alSym("+"), alSym("sq"), alSym("arr")},
				},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 80, alSym("sm")},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 88, alSym("ne")},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), alSym("r")},
					96,
					[]any{
						alSym("+"),
						alSym("cq"),
						[]any{
							alSym("zext"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("p")}, 80},
						},
					},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), alSym("r")},
					104,
					[]any{
						alSym("+"),
						alSym("cq"),
						[]any{
							alSym("zext"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("p")}, 84},
						},
					},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), alSym("r")},
					112,
					[]any{alSym("+"), alSym("cq"), alSym("cqe")},
				},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 120, alSym("cm")},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), alSym("r")},
					136,
					[]any{
						alSym("+"),
						alSym("cq"),
						[]any{
							alSym("zext"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("p")}, 96},
						},
					},
				},
			},
			[]any{
				alSym("store"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), alSym("r")},
				128,
				alSym("test_gen"),
			},
			[]any{
				alSym("store"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), alSym("r")},
				160,
				alSym("test_fail"),
			},
			[]any{alSym("ret"), alSym("r")},
		},
	}}}}, []any{
		alSym("routine"),
		"rt_acr_uring_init_shards",
		[]any{[]any{alSym("shards"), alSym("i64")}, []any{alSym("ns"), alSym("i64")}},
		alSym("->"),
		nil,
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("let"),
			[]any{[]any{alSym("i"), alSym("i64"), 0}},
			[]any{
				alSym("while"),
				[]any{alSym("<"), alSym("i"), alSym("ns")},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("ring"), alSym("i64"), []any{alSym("call"), "rt_acr_uring_open", 0, 0}}},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("ring"), 0},
						[]any{
							alSym("progn"),
							[]any{
								alSym("while"),
								[]any{alSym(">"), alSym("i"), 0},
								[]any{alSym("set!"), alSym("i"), []any{alSym("-"), alSym("i"), 1}},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("sb"),
											alSym("i64"),
											[]any{alSym("+"), alSym("shards"), []any{alSym("shl"), alSym("i"), 7}},
										},
									},
									[]any{
										alSym("call-void"),
										"rt_acr_uring_dispose",
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 40},
									},
									[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 40, 0},
								},
							},
							[]any{alSym("ret")},
						},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("shards"), []any{alSym("shl"), alSym("i"), 7}}},
						40,
						alSym("ring"),
					},
				},
				[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
			},
		},
	}, []any{
		alSym("routine"),
		"rt_acr_uring_queue_locked",
		[]any{[]any{alSym("sb"), alSym("i64")}, []any{alSym("w"), alSym("i64")}},
		alSym("->"),
		nil,
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("let"),
			[]any{
				[]any{
					alSym("last"),
					alSym("i64"),
					[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 56},
				},
			},
			[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 96, 0},
			[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 56, alSym("w")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), alSym("last"), 0},
				[]any{
					alSym("progn"),
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 48, alSym("w")},
					[]any{alSym("call-void"), "rt_acr_uring_kick", alSym("sb")},
				},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("last")}, 96, alSym("w")},
			},
		},
	}, []any{
		alSym("routine"),
		"rt_acr_uring_enable_locked",
		[]any{[]any{alSym("r"), alSym("i64")}},
		alSym("->"),
		[]any{alSym("i64")},
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("if"),
			[]any{
				alSym("!="),
				[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 232},
				0,
			},
			[]any{alSym("ret"), 1},
		},
		[]any{
			alSym("let"),
			[]any{
				[]any{
					alSym("rc"),
					alSym("i64"),
					[]any{
						alSym("call"),
						"rt_acr_sys_io_uring_register",
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 0},
						12,
						0,
						0,
					},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym("<"), alSym("rc"), 0},
				[]any{
					alSym("progn"),
					[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 216, 1},
					[]any{alSym("ret"), 0},
				},
			},
		},
		[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 232, 1},
		[]any{alSym("ret"), 1},
	}}
}

// Emit ring mode probing, SQE reservation, flushing and the overflow SQ queue.
// local
func xaAcrReactorUringQueueRoutines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_uring_probe_mode",
			[]any{[]any{alSym("mode"), alSym("i64")}},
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
							[]any{alSym("r"), alSym("i64"), []any{alSym("call"), "rt_acr_uring_open", 1, alSym("mode")}},
							[]any{alSym("ok"), alSym("i64"), 0},
						},
						[]any{alSym("if"), []any{alSym("=="), alSym("r"), 0}, []any{alSym("ret"), 0}},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("ev"),
									alSym("i64"),
									[]any{
										alSym("if"),
										[]any{alSym("!="), []any{alSym("call"), "rt_acr_uring_enable_locked", alSym("r")}, 0},
										[]any{alSym("call"), "rt_acr_sys_eventfd2", 1, 526336},
										-1,
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym(">="), alSym("ev"), 0},
								[]any{
									alSym("let"),
									[]any{
										[]any{alSym("ts"), alSym("ptr"), []any{alSym("alloca"), 16}},
										[]any{alSym("arg"), alSym("ptr"), []any{alSym("alloca"), 24}},
									},
									[]any{alSym("call-void"), "rt_acr_uring_sqe", alSym("r"), 0, 6, alSym("ev"), 4294967297, 1},
									[]any{
										alSym("store-rel"),
										alSym("i32"),
										[]any{
											alSym("i64->ptr"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 64},
										},
										0,
										[]any{alSym("trunc"), alSym("i32"), 1},
									},
									[]any{alSym("store"), alSym("i64"), alSym("ts"), 0, 0},
									[]any{alSym("store"), alSym("i64"), alSym("ts"), 8, 100000000},
									[]any{alSym("store"), alSym("i64"), alSym("arg"), 0, 0},
									[]any{alSym("store"), alSym("i64"), alSym("arg"), 8, 0},
									[]any{alSym("store"), alSym("i64"), alSym("arg"), 16, []any{alSym("ptr->i64"), alSym("ts")}},
									[]any{
										alSym("if"),
										[]any{
											alSym("and"),
											[]any{
												alSym(">="),
												[]any{
													alSym("call"),
													"rt_acr_sys_io_uring_enter",
													[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 0},
													1,
													1,
													9,
													[]any{alSym("ptr->i64"), alSym("arg")},
													24,
												},
												0,
											},
											[]any{
												alSym("!="),
												[]any{
													alSym("load-acq"),
													alSym("i32"),
													[]any{
														alSym("i64->ptr"),
														[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 104},
													},
													0,
												},
												[]any{alSym("trunc"), alSym("i32"), 0},
											},
										},
										[]any{
											alSym("let"),
											[]any{
												[]any{
													alSym("c"),
													alSym("ptr"),
													[]any{
														alSym("i64->ptr"),
														[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 112},
													},
												},
											},
											[]any{
												alSym("if"),
												[]any{
													alSym("and"),
													[]any{alSym("=="), []any{alSym("load"), alSym("i64"), alSym("c"), 0}, 1},
													[]any{
														alSym("!="),
														[]any{
															alSym("and"),
															[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("c"), 12}},
															2,
														},
														0,
													},
												},
												[]any{alSym("set!"), alSym("ok"), 1},
											},
										},
									},
								},
							},
							[]any{alSym("call-void"), "rt_acr_uring_dispose", alSym("r")},
							[]any{
								alSym("if"),
								[]any{alSym(">="), alSym("ev"), 0},
								[]any{alSym("sys-void"), alSym("close"), alSym("ev")},
							},
						},
						[]any{alSym("ret"), alSym("ok")},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_uring_choose_mode",
			nil,
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{
					alSym("and"),
					[]any{
						alSym("!="),
						[]any{
							alSym("call"),
							"rt_acr_parse_env_u64",
							[]any{alSym("val->i64"), []any{alSym("data"), "acr_d_env_uring_defer"}},
							25,
							1,
							0,
							1,
						},
						0,
					},
					[]any{alSym("!="), []any{alSym("call"), "rt_acr_uring_probe_mode", 12800}, 0},
				},
				[]any{alSym("ret"), 12801},
			},
			[]any{
				alSym("if"),
				[]any{alSym("!="), []any{alSym("call"), "rt_acr_uring_probe_mode", 768}, 0},
				[]any{alSym("ret"), 769},
			},
			[]any{alSym("ret"), []any{alSym("call"), "rt_acr_uring_probe_mode", 0}},
		},
		[]any{
			alSym("routine"),
			"rt_acr_uring_probe_multi",
			nil,
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("ret"),
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("call"), "rt_acr_uring_choose_mode"}, 0},
					1,
					0,
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_uring_put_locked",
			[]any{
				[]any{alSym("r"), alSym("i64")},
				[]any{alSym("op"), alSym("i64")},
				[]any{alSym("fd"), alSym("i64")},
				[]any{alSym("arg"), alSym("i64")},
				[]any{alSym("id"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{
					alSym("!="),
					[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 216},
					0,
				},
				[]any{alSym("ret"), 0},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("and"),
					[]any{
						alSym(">="),
						[]any{alSym("call"), "rt_acr_uring_pending", alSym("r")},
						[]any{alSym("call"), "rt_acr_uring_batch_limit", alSym("r")},
					},
					[]any{alSym("=="), []any{alSym("call"), "rt_acr_uring_flush_locked", alSym("r")}, 0},
				},
				[]any{alSym("ret"), 0},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("st"),
						alSym("ptr"),
						[]any{
							alSym("i64->ptr"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 64},
						},
					},
					[]any{
						alSym("tail"),
						alSym("i64"),
						[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("st"), 0}},
					},
				},
				[]any{
					alSym("call-void"),
					"rt_acr_uring_sqe",
					alSym("r"),
					alSym("tail"),
					alSym("op"),
					alSym("fd"),
					alSym("arg"),
					alSym("id"),
				},
				[]any{
					alSym("store-rel"),
					alSym("i32"),
					alSym("st"),
					0,
					[]any{alSym("trunc"), alSym("i32"), []any{alSym("+"), alSym("tail"), 1}},
				},
				[]any{alSym("ret"), []any{alSym("+"), alSym("tail"), 1}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_uring_pending",
			[]any{[]any{alSym("r"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("ret"),
				[]any{
					alSym("and"),
					[]any{
						alSym("-"),
						[]any{
							alSym("zext"),
							alSym("i64"),
							[]any{
								alSym("load-acq"),
								alSym("i32"),
								[]any{
									alSym("i64->ptr"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 64},
								},
								0,
							},
						},
						[]any{
							alSym("zext"),
							alSym("i64"),
							[]any{
								alSym("load-acq"),
								alSym("i32"),
								[]any{
									alSym("i64->ptr"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 56},
								},
								0,
							},
						},
					},
					4294967295,
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_uring_batch_limit",
			[]any{[]any{alSym("r"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("ret"),
				[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 88},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_uring_enter",
			[]any{
				[]any{alSym("r"), alSym("i64")},
				[]any{alSym("n"), alSym("i64")},
				[]any{alSym("minc"), alSym("i64")},
				[]any{alSym("flags"), alSym("i64")},
				[]any{alSym("arg"), alSym("i64")},
				[]any{alSym("len"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("rc"),
						alSym("i64"),
						[]any{
							alSym("call"),
							"rt_acr_sys_io_uring_enter",
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 0},
							alSym("n"),
							alSym("minc"),
							alSym("flags"),
							alSym("arg"),
							alSym("len"),
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("rc"), -17},
					[]any{
						alSym("xadd"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_uring_eexist"}},
						0,
						1,
					},
				},
				[]any{alSym("ret"), alSym("rc")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_uring_flush_locked",
			[]any{[]any{alSym("r"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{
					alSym("!="),
					[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 216},
					0,
				},
				[]any{alSym("ret"), 0},
			},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("n"), alSym("i64"), []any{alSym("call"), "rt_acr_uring_pending", alSym("r")}}},
				[]any{
					alSym("while"),
					[]any{alSym("!="), alSym("n"), 0},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("rc"),
								alSym("i64"),
								[]any{
									alSym("call"),
									"rt_acr_uring_enter",
									alSym("r"),
									alSym("n"),
									0,
									[]any{
										alSym("if"),
										[]any{
											alSym(">"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 256},
											0,
										},
										1,
										0,
									},
									0,
									0,
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("rc"), -16},
							[]any{
								alSym("set!"),
								alSym("rc"),
								[]any{alSym("call"), "rt_acr_uring_enter", alSym("r"), alSym("n"), 0, 1, 0, 0},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("and"), []any{alSym("<"), alSym("rc"), 0}, []any{alSym("!="), alSym("rc"), -4}},
							[]any{
								alSym("progn"),
								[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 216, 1},
								[]any{alSym("ret"), 0},
							},
						},
					},
					[]any{alSym("set!"), alSym("n"), []any{alSym("call"), "rt_acr_uring_pending", alSym("r")}},
				},
				[]any{alSym("ret"), 1},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_uring_clear_queue",
			[]any{[]any{alSym("r"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("first"),
						alSym("ptr"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("r"), 384}},
					},
					[]any{alSym("b"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("first"), 0}},
				},
				[]any{
					alSym("while"),
					[]any{alSym("!="), alSym("b"), 0},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("next"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("b")}, 0},
							},
						},
						[]any{alSym("sys-void"), alSym("munmap"), alSym("b"), 4096},
						[]any{alSym("set!"), alSym("b"), alSym("next")},
					},
				},
				[]any{alSym("store"), alSym("i64"), alSym("first"), 0, 0},
				[]any{alSym("store-rel"), alSym("i64"), alSym("first"), 8, 0},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), alSym("r")},
					224,
					[]any{alSym("+"), alSym("r"), 384},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_uring_enqueue_locked",
			[]any{
				[]any{alSym("r"), alSym("i64")},
				[]any{alSym("id"), alSym("i64")},
				[]any{alSym("out"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{
					alSym("!="),
					[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 216},
					0,
				},
				[]any{alSym("ret"), 0},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("b"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 224},
					},
					[]any{
						alSym("n"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("b")}, 8},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("=="),
						alSym("n"),
						[]any{alSym("if"), []any{alSym("=="), alSym("b"), []any{alSym("+"), alSym("r"), 384}}, 229, 255},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("next"), alSym("i64"), []any{alSym("sys"), alSym("mmap"), 0, 4096, 3, 34, -1, 0}}},
						[]any{
							alSym("if"),
							[]any{alSym("<="), alSym("next"), 0},
							[]any{
								alSym("progn"),
								[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 216, 1},
								[]any{alSym("ret"), 0},
							},
						},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("b")}, 0, alSym("next")},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 224, alSym("next")},
						[]any{alSym("set!"), alSym("b"), alSym("next")},
						[]any{alSym("set!"), alSym("n"), 0},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("entry"),
							alSym("ptr"),
							[]any{
								alSym("i64->ptr"),
								[]any{alSym("+"), []any{alSym("+"), alSym("b"), 16}, []any{alSym("shl"), alSym("n"), 4}},
							},
						},
					},
					[]any{alSym("store"), alSym("i64"), alSym("entry"), 0, alSym("id")},
					[]any{alSym("store"), alSym("i64"), alSym("entry"), 8, alSym("out")},
				},
				[]any{
					alSym("store-rel"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), alSym("b")},
					8,
					[]any{alSym("+"), alSym("n"), 1},
				},
				[]any{
					alSym("if"),
					[]any{alSym("<"), alSym("id"), 0},
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), alSym("r")},
						256,
						[]any{
							alSym("+"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 256},
							1,
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("<"), alSym("id"), 0},
					[]any{
						alSym("store-rel"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), alSym("r")},
						288,
						[]any{
							alSym("+"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 288},
							1,
						},
					},
				},
				[]any{alSym("ret"), 1},
			},
		},
	}
}

// Emit submission, cross-thread kicks, eventfd draining and fd unwatch/forget.
// local
func xaAcrReactorUringSubmitRoutines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_uring_stage_batch_locked",
			[]any{[]any{alSym("sb"), alSym("i64")}, []any{alSym("r"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{
					alSym("!="),
					[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 216},
					0,
				},
				[]any{alSym("ret"), 0},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("b"), alSym("i64"), []any{alSym("+"), alSym("r"), 384}},
					[]any{
						alSym("owner"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 64},
					},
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
				[]any{
					alSym("while"),
					[]any{alSym("!="), alSym("b"), 0},
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("i"), alSym("i64"), 0},
							[]any{
								alSym("n"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("b")}, 8},
							},
						},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("i"), alSym("n")},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("entry"),
										alSym("ptr"),
										[]any{
											alSym("i64->ptr"),
											[]any{alSym("+"), []any{alSym("+"), alSym("b"), 16}, []any{alSym("shl"), alSym("i"), 4}},
										},
									},
									[]any{alSym("id"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("entry"), 0}},
								},
								[]any{
									alSym("if"),
									[]any{alSym("<"), alSym("id"), 0},
									[]any{
										alSym("if"),
										[]any{
											alSym("=="),
											[]any{
												alSym("call"),
												"rt_acr_uring_put_locked",
												alSym("r"),
												14,
												-1,
												[]any{alSym("xor"), alSym("id"), -1},
												alSym("id"),
											},
											0,
										},
										[]any{alSym("ret"), 0},
									},
									[]any{
										alSym("if"),
										[]any{alSym("!="), []any{alSym("and"), alSym("id"), 4611686018427387904}, 0},
										[]any{
											alSym("if"),
											[]any{
												alSym("=="),
												[]any{
													alSym("call"),
													"rt_acr_upb_sqe_locked",
													alSym("r"),
													alSym("id"),
													[]any{alSym("load"), alSym("i64"), alSym("entry"), 8},
												},
												0,
											},
											[]any{alSym("ret"), 0},
										},
										[]any{
											alSym("let*"),
											[]any{
												[]any{alSym("fd"), alSym("i64"), []any{alSym("-"), []any{alSym("and"), alSym("id"), 131071}, 1}},
												[]any{
													alSym("sp"),
													alSym("i64"),
													[]any{alSym("+"), alSym("tbl"), []any{alSym("shl"), alSym("fd"), 6}},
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
															[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sp")}, 16},
															65535,
														},
														alSym("owner"),
													},
													[]any{
														alSym("=="),
														[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sp")}, 24},
														alSym("id"),
													},
												},
												[]any{
													alSym("let"),
													[]any{
														[]any{
															alSym("arg"),
															alSym("i64"),
															[]any{
																alSym("or"),
																[]any{
																	alSym("shl"),
																	[]any{alSym("or"), 8219, []any{alSym("load"), alSym("i64"), alSym("entry"), 8}},
																	32,
																},
																1,
															},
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
																6,
																alSym("fd"),
																alSym("arg"),
																alSym("id"),
															},
															0,
														},
														[]any{alSym("ret"), 0},
													},
													[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sp")}, 48, 1},
													[]any{
														alSym("store"),
														alSym("i64"),
														[]any{alSym("i64->ptr"), alSym("r")},
														264,
														[]any{
															alSym("+"),
															[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 264},
															1,
														},
													},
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
						alSym("set!"),
						alSym("b"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("b")}, 0},
					},
				},
				[]any{alSym("call-void"), "rt_acr_uring_clear_queue", alSym("r")},
				[]any{alSym("ret"), 1},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_uring_submit_locked",
			[]any{[]any{alSym("sb"), alSym("i64")}, []any{alSym("r"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("tk"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 288},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{
							alSym("=="),
							[]any{alSym("call"), "rt_acr_uring_stage_batch_locked", alSym("sb"), alSym("r")},
							0,
						},
						[]any{alSym("=="), []any{alSym("call"), "rt_acr_uring_flush_locked", alSym("r")}, 0},
					},
					[]any{alSym("ret"), 0},
				},
				[]any{alSym("tailcall"), "rt_acr_uring_drain_locked", alSym("r"), alSym("tk")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_uring_poll_submit_locked",
			[]any{[]any{alSym("sb"), alSym("i64")}, []any{alSym("r"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{
						alSym("=="),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4184},
						0,
					},
					[]any{
						alSym("!="),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 256},
						0,
					},
					[]any{
						alSym("!="),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 312},
						0,
					},
				},
				[]any{alSym("tailcall"), "rt_acr_uring_submit_locked", alSym("sb"), alSym("r")},
			},
			[]any{alSym("tailcall"), "rt_acr_uring_stage_batch_locked", alSym("sb"), alSym("r")},
		},
		[]any{
			alSym("routine"),
			"rt_acr_uring_local_p",
			[]any{[]any{alSym("sb"), alSym("i64")}},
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
				},
				[]any{
					alSym("ret"),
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
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 64},
							},
						},
						1,
						0,
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_uring_kick",
			[]any{[]any{alSym("sb"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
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
								alSym("let"),
								[]any{
									[]any{
										alSym("target"),
										alSym("i64"),
										[]any{alSym("+"), alSym("warr"), []any{alSym("*"), []any{alSym("-"), alSym("owner"), 1}, 192}},
									},
								},
								[]any{alSym("fence")},
								[]any{
									alSym("if"),
									[]any{
										alSym("=="),
										[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("target")}, 176},
										1,
									},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("mode"),
												alSym("i64"),
												[]any{alSym("call"), "rt_acr_claim_worker_wake_ex", alSym("target")},
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym("!="), alSym("mode"), 0},
											[]any{alSym("call-void"), "rt_acr_signal_worker", alSym("target"), alSym("mode")},
										},
									},
								},
							},
						},
					},
				},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("one"), alSym("ptr"), []any{alSym("alloca"), 8}},
					[]any{
						alSym("fd"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 16},
					},
				},
				[]any{alSym("store"), alSym("i64"), alSym("one"), 0, 1},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("rc"),
							alSym("i64"),
							[]any{alSym("sys"), alSym("write"), alSym("fd"), []any{alSym("ptr->i64"), alSym("one")}, 8},
						},
					},
					[]any{
						alSym("while"),
						[]any{alSym("=="), alSym("rc"), -4},
						[]any{
							alSym("set!"),
							alSym("rc"),
							[]any{alSym("sys"), alSym("write"), alSym("fd"), []any{alSym("ptr->i64"), alSym("one")}, 8},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_reactor_evfd_drain",
			[]any{[]any{alSym("sb"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("buf"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 8}}},
					[]any{
						alSym("fd"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 16},
					},
					[]any{
						alSym("rc"),
						alSym("i64"),
						[]any{alSym("sys"), alSym("read"), alSym("fd"), alSym("buf"), 8},
					},
				},
				[]any{
					alSym("while"),
					[]any{alSym("=="), alSym("rc"), -4},
					[]any{
						alSym("set!"),
						alSym("rc"),
						[]any{alSym("sys"), alSym("read"), alSym("fd"), alSym("buf"), 8},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_uring_unwatch_locked",
			[]any{[]any{alSym("r"), alSym("i64")}, []any{alSym("sp"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("p"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sp")}, 32},
					},
					[]any{
						alSym("n"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sp")}, 40},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("p"), 0},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("p")}, 40, alSym("n")},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 184, alSym("n")},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("n"), 0},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("n")}, 32, alSym("p")},
				},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sp")}, 24, 0},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sp")}, 48, 0},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sp")}, 56, 0},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_uring_cancel_token_locked",
			[]any{[]any{alSym("r"), alSym("i64")}, []any{alSym("id"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("tailcall"),
				"rt_acr_uring_enqueue_locked",
				alSym("r"),
				[]any{alSym("xor"), alSym("id"), -1},
				0,
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_uring_forget_locked",
			[]any{[]any{alSym("sb"), alSym("i64")}, []any{alSym("fd"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("owner"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 64},
					},
					[]any{
						alSym("r"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("owner"), 0},
							0,
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 48},
						},
					},
					[]any{alSym("sp"), alSym("i64"), []any{alSym("call"), "rt_acr_reactor_fdst_ptr", alSym("fd")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("=="), alSym("r"), 0},
						[]any{alSym("=="), alSym("sp"), 0},
						[]any{alSym("u>="), alSym("fd"), 65536},
					},
					[]any{alSym("ret"), 0},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("id"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sp")}, 24},
						},
						[]any{
							alSym("armed"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sp")}, 48},
						},
						[]any{
							alSym("q"),
							alSym("i64"),
							[]any{alSym("call"), "rt_acr_upb_forget_locked", alSym("sb"), alSym("r"), alSym("fd")},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("!="),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4272},
							0,
						},
						[]any{
							alSym("set!"),
							alSym("q"),
							[]any{
								alSym("or"),
								alSym("q"),
								[]any{alSym("call"), "rt_acr_udp_forget", alSym("sb"), alSym("r"), alSym("fd")},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), []any{alSym("and"), alSym("q"), 2}, 0},
						[]any{alSym("ret"), 1},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("id"), 0},
						[]any{
							alSym("progn"),
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym("=="), alSym("q"), 1},
									[]any{
										alSym("=="),
										[]any{alSym("call"), "rt_acr_uring_submit_locked", alSym("sb"), alSym("r")},
										0,
									},
								},
								[]any{alSym("ret"), 1},
							},
							[]any{
								alSym("ret"),
								[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 216},
							},
						},
					},
					[]any{alSym("call-void"), "rt_acr_uring_unwatch_locked", alSym("r"), alSym("sp")},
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
						[]any{alSym("!="), alSym("armed"), 0},
						[]any{
							alSym("progn"),
							[]any{
								alSym("if"),
								[]any{
									alSym("=="),
									[]any{alSym("call"), "rt_acr_uring_cancel_token_locked", alSym("r"), alSym("id")},
									0,
								},
								[]any{alSym("ret"), 1},
							},
							[]any{
								alSym("if"),
								[]any{alSym("!="), []any{alSym("call"), "rt_acr_uring_local_p", alSym("sb")}, 0},
								[]any{
									alSym("if"),
									[]any{
										alSym("=="),
										[]any{alSym("call"), "rt_acr_uring_submit_locked", alSym("sb"), alSym("r")},
										0,
									},
									[]any{alSym("ret"), 1},
								},
								[]any{
									alSym("progn"),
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
								},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym("=="), alSym("q"), 1},
							[]any{alSym("=="), alSym("armed"), 0},
							[]any{
								alSym("=="),
								[]any{alSym("call"), "rt_acr_uring_submit_locked", alSym("sb"), alSym("r")},
								0,
							},
						},
						[]any{alSym("ret"), 1},
					},
					[]any{
						alSym("ret"),
						[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 216},
					},
				},
			},
		},
	}
}

// Emit multishot watch arming, refresh, writer release and ring migration.
// local
func xaAcrReactorUringWatchRoutines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_uring_watch_locked",
			[]any{
				[]any{alSym("r"), alSym("i64")},
				[]any{alSym("sp"), alSym("i64")},
				[]any{alSym("fd"), alSym("i64")},
				[]any{alSym("out"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("if"), []any{alSym("u>="), alSym("fd"), 65536}, []any{alSym("ret"), 0}},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("old_id"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sp")}, 24},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("old_id"), 0},
					[]any{
						alSym("progn"),
						[]any{
							alSym("if"),
							[]any{
								alSym("=="),
								alSym("out"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sp")}, 56},
							},
							[]any{alSym("ret"), 1},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{
									alSym("!="),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sp")}, 48},
									0,
								},
								[]any{
									alSym("=="),
									[]any{alSym("call"), "rt_acr_uring_cancel_token_locked", alSym("r"), alSym("old_id")},
									0,
								},
							},
							[]any{alSym("ret"), 0},
						},
					},
				},
			},
			[]any{
				alSym("let*"),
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
					[]any{
						alSym("id"),
						alSym("i64"),
						[]any{alSym("or"), []any{alSym("shl"), alSym("gen"), 17}, []any{alSym("+"), alSym("fd"), 1}},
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
				[]any{
					alSym("if"),
					[]any{
						alSym("=="),
						[]any{alSym("call"), "rt_acr_uring_enqueue_locked", alSym("r"), alSym("id"), alSym("out")},
						0,
					},
					[]any{alSym("ret"), 0},
				},
				[]any{
					alSym("let"),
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
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("=="),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sp")}, 24},
							0,
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("old"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 184},
								},
							},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sp")}, 32, 0},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sp")}, 40, alSym("old")},
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("old"), 0},
								[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("old")}, 32, alSym("sp")},
							},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 184, alSym("sp")},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), []any{alSym("and"), alSym("st"), 64}, 0},
						[]any{
							alSym("progn"),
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
								alSym("store"),
								alSym("i32"),
								[]any{alSym("i64->ptr"), alSym("sp")},
								0,
								[]any{alSym("trunc"), alSym("i32"), []any{alSym("or"), alSym("st"), 64}},
							},
						},
					},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sp")}, 24, alSym("id")},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sp")}, 48, 0},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sp")}, 56, alSym("out")},
				},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 128, alSym("gen")},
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
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("inject"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 160},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym(">"), alSym("inject"), 0},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), alSym("r")},
							160,
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("inject"), 1},
								-1,
								[]any{alSym("-"), alSym("inject"), 1},
							},
						},
					},
				},
				[]any{alSym("ret"), 1},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_uring_refresh_locked",
			[]any{
				[]any{alSym("r"), alSym("i64")},
				[]any{alSym("sp"), alSym("i64")},
				[]any{alSym("fd"), alSym("i64")},
				[]any{alSym("more"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("w"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sp")}, 8},
					},
					[]any{alSym("active"), alSym("i64"), 0},
					[]any{alSym("out"), alSym("i64"), 0},
				},
				[]any{
					alSym("while"),
					[]any{alSym("!="), alSym("w"), 0},
					[]any{
						alSym("if"),
						[]any{
							alSym("=="),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 112},
							2,
						},
						[]any{
							alSym("progn"),
							[]any{alSym("set!"), alSym("active"), 1},
							[]any{
								alSym("set!"),
								alSym("out"),
								[]any{
									alSym("and"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 24},
									4,
								},
							},
							[]any{alSym("if"), []any{alSym("!="), alSym("out"), 0}, []any{alSym("break")}},
						},
					},
					[]any{
						alSym("set!"),
						alSym("w"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 120},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("more"), 0},
					[]any{alSym("call-void"), "rt_acr_uring_unwatch_locked", alSym("r"), alSym("sp")},
				},
				[]any{
					alSym("if"),
					[]any{alSym("or"), []any{alSym("!="), alSym("more"), 0}, []any{alSym("!="), alSym("active"), 0}},
					[]any{
						alSym("call"),
						"rt_acr_uring_watch_locked",
						alSym("r"),
						alSym("sp"),
						alSym("fd"),
						alSym("out"),
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_uring_writer_left_locked",
			[]any{[]any{alSym("sb"), alSym("i64")}, []any{alSym("w"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{
					alSym("and"),
					[]any{
						alSym("=="),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 112},
						2,
					},
					[]any{
						alSym("!="),
						[]any{
							alSym("and"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 24},
							4,
						},
						0,
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("r"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 48},
						},
						[]any{
							alSym("fd"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 16},
						},
						[]any{alSym("sp"), alSym("i64"), []any{alSym("call"), "rt_acr_reactor_fdst_ptr", alSym("fd")}},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym("!="), alSym("r"), 0},
							[]any{
								alSym("!="),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sp")}, 56},
								0,
							},
						},
						[]any{
							alSym("progn"),
							[]any{
								alSym("call-void"),
								"rt_acr_uring_refresh_locked",
								alSym("r"),
								alSym("sp"),
								alSym("fd"),
								2,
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
		},
		[]any{
			alSym("routine"),
			"rt_acr_uring_migrate_locked",
			[]any{
				[]any{alSym("sb"), alSym("i64")},
				[]any{alSym("r"), alSym("i64")},
				[]any{alSym("wake0"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{
					alSym("and"),
					[]any{
						alSym("or"),
						[]any{
							alSym("!="),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4104},
							0,
						},
						[]any{
							alSym("!="),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4240},
							0,
						},
						[]any{
							alSym("!="),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4256},
							0,
						},
					},
					[]any{alSym("=="), []any{alSym("call"), "rt_acr_uring_local_p", alSym("sb")}, 0},
				},
				[]any{
					alSym("progn"),
					[]any{alSym("call-void"), "rt_acr_uring_kick", alSym("sb")},
					[]any{alSym("ret"), alSym("wake0")},
				},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("wake"), alSym("i64"), alSym("wake0")},
					[]any{alSym("whd"), alSym("i64"), []any{alSym("+"), alSym("sb"), 24}},
					[]any{
						alSym("sp"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 184},
					},
				},
				[]any{
					alSym("while"),
					[]any{alSym("!="), alSym("sp"), 0},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sp")}, 24, 0},
					[]any{
						alSym("store"),
						alSym("i32"),
						[]any{alSym("i64->ptr"), alSym("sp")},
						0,
						[]any{
							alSym("trunc"),
							alSym("i32"),
							[]any{
								alSym("and"),
								[]any{
									alSym("zext"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("sp")}, 0},
								},
								-224,
							},
						},
					},
					[]any{
						alSym("set!"),
						alSym("sp"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sp")}, 40},
					},
				},
				[]any{
					alSym("set!"),
					alSym("wake"),
					[]any{alSym("call"), "rt_acr_upb_retire_locked", alSym("sb"), alSym("r"), alSym("wake")},
				},
				[]any{alSym("call-void"), "rt_acr_uring_dispose", alSym("r")},
				[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 48, 0},
				[]any{
					alSym("let"),
					[]any{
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
									alSym("=="),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 112},
									2,
								},
								[]any{
									alSym("progn"),
									[]any{alSym("call-void"), "rt_acr_reactor_unlink_locked", alSym("whd"), alSym("w")},
									[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 112, 0},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("rc"),
												alSym("i64"),
												[]any{alSym("call"), "rt_acr_reactor_epoll_link_locked", alSym("sb"), alSym("w"), 1},
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym("!="), alSym("rc"), 0},
											[]any{
												alSym("progn"),
												[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 48, alSym("rc")},
												[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 0, alSym("wake")},
												[]any{alSym("set!"), alSym("wake"), alSym("w")},
											},
											[]any{
												alSym("if"),
												[]any{
													alSym("!="),
													[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 32},
													0,
												},
												[]any{alSym("call"), "rt_acr_reactor_heap_push", alSym("sb"), alSym("w")},
											},
										},
									},
								},
							},
							[]any{alSym("set!"), alSym("w"), alSym("n")},
						},
					},
				},
				[]any{
					alSym("store-rel"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), alSym("sb")},
					40,
					[]any{
						alSym("if"),
						[]any{
							alSym("=="),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 104},
							0,
						},
						0,
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{
								alSym("i64->ptr"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 96},
							},
							0,
						},
					},
				},
				[]any{alSym("ret"), alSym("wake")},
			},
		},
	}
}

// Emit CQE harvesting, ring retirement, the bridge poll and completion readiness probes.
// local
func xaAcrReactorUringHarvestRoutines() any {
	return []any{[]any{alSym("routine"), "rt_acr_uring_harvest_locked", []any{
		[]any{alSym("sb"), alSym("i64")},
		[]any{alSym("r"), alSym("i64")},
		[]any{alSym("wake0"), alSym("i64")},
	}, alSym("->"), []any{alSym("i64")}, []any{alSym("attrs"), alSym("noguard")}, []any{
		alSym("let*"),
		[]any{
			[]any{
				alSym("ch"),
				alSym("i64"),
				[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 96},
			},
			[]any{
				alSym("h"),
				alSym("i64"),
				[]any{
					alSym("zext"),
					alSym("i64"),
					[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("ch")}, 0},
				},
			},
			[]any{
				alSym("end"),
				alSym("i64"),
				[]any{
					alSym("zext"),
					alSym("i64"),
					[]any{
						alSym("load-acq"),
						alSym("i32"),
						[]any{
							alSym("i64->ptr"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 104},
						},
						0,
					},
				},
			},
			[]any{
				alSym("cq"),
				alSym("i64"),
				[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 112},
			},
			[]any{
				alSym("cm"),
				alSym("i64"),
				[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 120},
			},
			[]any{alSym("whd"), alSym("i64"), []any{alSym("+"), alSym("sb"), 24}},
			[]any{
				alSym("owner"),
				alSym("i64"),
				[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 64},
			},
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
			[]any{alSym("more_count"), alSym("i64"), 0},
			[]any{alSym("wake"), alSym("i64"), alSym("wake0")},
		},
		[]any{
			alSym("while"),
			[]any{alSym("!="), alSym("h"), alSym("end")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("p"),
						alSym("ptr"),
						[]any{
							alSym("i64->ptr"),
							[]any{
								alSym("+"),
								alSym("cq"),
								[]any{alSym("shl"), []any{alSym("and"), alSym("h"), alSym("cm")}, 4},
							},
						},
					},
					[]any{alSym("id"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("p"), 0}},
					[]any{
						alSym("rev"),
						alSym("i64"),
						[]any{alSym("sext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("p"), 8}},
					},
					[]any{
						alSym("more"),
						alSym("i64"),
						[]any{
							alSym("and"),
							[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("p"), 12}},
							2,
						},
					},
				},
				[]any{
					alSym("set!"),
					alSym("h"),
					[]any{alSym("and"), []any{alSym("+"), alSym("h"), 1}, 4294967295},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("id"), 0},
					[]any{
						alSym("progn"),
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 176, 2},
						[]any{
							alSym("if"),
							[]any{alSym("<"), alSym("rev"), 0},
							[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 216, 1},
						},
						[]any{alSym("continue")},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("<"), alSym("id"), 0},
					[]any{
						alSym("progn"),
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), alSym("r")},
							256,
							[]any{
								alSym("-"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 256},
								1,
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("rev"), -114},
							[]any{
								alSym("call"),
								"rt_acr_uring_cancel_token_locked",
								alSym("r"),
								[]any{alSym("xor"), alSym("id"), -1},
							},
							[]any{
								alSym("if"),
								[]any{alSym("and"), []any{alSym("<"), alSym("rev"), 0}, []any{alSym("!="), alSym("rev"), -2}},
								[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 216, 1},
							},
						},
						[]any{alSym("continue")},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("id"), 4611686018427387904}, 0},
					[]any{
						alSym("progn"),
						[]any{
							alSym("set!"),
							alSym("wake"),
							[]any{
								alSym("call"),
								"rt_acr_upb_cqe_locked",
								alSym("sb"),
								alSym("r"),
								alSym("id"),
								alSym("rev"),
								[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("p"), 12}},
								alSym("wake"),
							},
						},
						[]any{alSym("continue")},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("more"), 0},
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), alSym("r")},
						264,
						[]any{
							alSym("-"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 264},
							1,
						},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("fd"), alSym("i64"), []any{alSym("-"), []any{alSym("and"), alSym("id"), 131071}, 1}},
						[]any{
							alSym("sp"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{alSym("u<"), alSym("fd"), 65536},
								[]any{alSym("+"), alSym("tbl"), []any{alSym("shl"), alSym("fd"), 6}},
								0,
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("=="), alSym("sp"), 0},
							[]any{
								alSym("!="),
								[]any{
									alSym("and"),
									[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sp")}, 16},
									65535,
								},
								alSym("owner"),
							},
							[]any{
								alSym("!="),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sp")}, 24},
								alSym("id"),
							},
						},
						[]any{alSym("continue")},
					},
					[]any{
						alSym("if"),
						[]any{alSym("<"), alSym("rev"), 0},
						[]any{
							alSym("progn"),
							[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 216, 1},
							[]any{alSym("break")},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("more"), 0},
						[]any{alSym("set!"), alSym("more_count"), []any{alSym("+"), alSym("more_count"), 1}},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("w"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sp")}, 8},
							},
							[]any{alSym("taken"), alSym("i64"), 0},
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
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 120},
									},
									[]any{
										alSym("em"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 24},
									},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("=="),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 112},
										2,
									},
									[]any{
										alSym("if"),
										[]any{
											alSym("or"),
											[]any{alSym("!="), []any{alSym("and"), alSym("em"), alSym("rev")}, 0},
											[]any{alSym("!="), []any{alSym("and"), alSym("rev"), 24}, 0},
											[]any{
												alSym("and"),
												[]any{alSym("!="), []any{alSym("and"), alSym("em"), 1}, 0},
												[]any{alSym("!="), []any{alSym("and"), alSym("rev"), 8192}, 0},
											},
										},
										[]any{
											alSym("progn"),
											[]any{alSym("set!"), alSym("taken"), []any{alSym("or"), alSym("taken"), alSym("em")}},
											[]any{alSym("call-void"), "rt_acr_reactor_unlink_locked", alSym("whd"), alSym("w")},
											[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 48, alSym("rev")},
											[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 0, alSym("wake")},
											[]any{alSym("set!"), alSym("wake"), alSym("w")},
										},
									},
								},
								[]any{alSym("set!"), alSym("w"), alSym("n")},
							},
						},
						[]any{
							alSym("call-void"),
							"rt_acr_reactor_cache_edge_locked",
							alSym("sp"),
							[]any{alSym("and"), alSym("rev"), -5},
							alSym("taken"),
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("=="), alSym("more"), 0},
								[]any{
									alSym("!="),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sp")}, 56},
									0,
								},
							},
							[]any{
								alSym("call-void"),
								"rt_acr_uring_refresh_locked",
								alSym("r"),
								alSym("sp"),
								alSym("fd"),
								alSym("more"),
							},
						},
					},
				},
			},
		},
		[]any{
			alSym("set!"),
			alSym("wake"),
			[]any{alSym("call"), "rt_acr_upb_flush_dirty_locked", alSym("sb"), alSym("r"), alSym("wake")},
		},
		[]any{
			alSym("if"),
			[]any{
				alSym("!="),
				[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4328},
				0,
			},
			[]any{
				alSym("set!"),
				alSym("wake"),
				[]any{alSym("call"), "rt_acr_udp_flush", alSym("sb"), alSym("r"), alSym("wake")},
			},
		},
		[]any{
			alSym("if"),
			[]any{alSym("!="), alSym("more_count"), 0},
			[]any{
				alSym("progn"),
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), alSym("r")},
					200,
					[]any{
						alSym("+"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 200},
						alSym("more_count"),
					},
				},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 272, 1},
			},
		},
		[]any{
			alSym("store-rel"),
			alSym("i32"),
			[]any{alSym("i64->ptr"), alSym("ch")},
			0,
			[]any{alSym("trunc"), alSym("i32"), alSym("h")},
		},
		[]any{alSym("ret"), alSym("wake")},
	}}, []any{
		alSym("routine"),
		"rt_acr_uring_retire",
		[]any{[]any{alSym("sb"), alSym("i64")}},
		alSym("->"),
		nil,
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("let"),
			[]any{[]any{alSym("held"), alSym("i64"), 0}, []any{alSym("wake"), alSym("i64"), 0}},
			[]any{alSym("call-void"), "rt_acr_uring_kick", alSym("sb")},
			[]any{
				alSym("while"),
				[]any{alSym("=="), alSym("held"), 0},
				[]any{
					alSym("if"),
					[]any{
						alSym("=="),
						[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 48},
						0,
					},
					[]any{alSym("ret")},
				},
				[]any{
					alSym("let-mv"),
					[]any{[]any{alSym("_old"), alSym("i64")}, []any{alSym("ok"), alSym("b1")}},
					[]any{alSym("cas"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 88, 0, 1},
					[]any{
						alSym("if"),
						alSym("ok"),
						[]any{alSym("set!"), alSym("held"), 1},
						[]any{alSym("spin-hint")},
					},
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
						[]any{alSym("!="), alSym("r"), 0},
						[]any{
							alSym("!="),
							[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 216},
							0,
						},
					},
					[]any{
						alSym("set!"),
						alSym("wake"),
						[]any{alSym("call"), "rt_acr_uring_migrate_locked", alSym("sb"), alSym("r"), 0},
					},
				},
			},
			[]any{alSym("call-void"), "rt_spin_unlock", alSym("sb")},
			[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 88, 0},
			[]any{alSym("call-void"), "rt_acr_upb_accept_release", alSym("sb")},
			[]any{alSym("call-void"), "rt_acr_reactor_wake_list", alSym("wake")},
		},
	}, []any{
		alSym("routine"),
		"rt_acr_uring_bridge_locked",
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
					alSym("bridge"),
					alSym("i64"),
					[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 176},
				},
			},
			[]any{alSym("if"), []any{alSym("=="), alSym("bridge"), 1}, []any{alSym("ret"), alSym("wake0")}},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("epfd"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 8},
					},
					[]any{alSym("buf"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 1024}}},
					[]any{alSym("wake"), alSym("i64"), alSym("wake0")},
					[]any{
						alSym("n"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("bridge"), 0},
							0,
							[]any{alSym("call"), "rt_acr_sys_epoll_pwait", alSym("epfd"), alSym("buf"), 64, 0, 0, 8},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym(">"), alSym("n"), 0},
					[]any{
						alSym("let-mv"),
						[]any{[]any{alSym("ready"), alSym("i64")}, []any{alSym("info"), alSym("i64")}},
						[]any{
							alSym("call"),
							"rt_acr_reactor_dispatch_locked",
							alSym("sb"),
							alSym("buf"),
							alSym("n"),
							alSym("wake"),
						},
						[]any{alSym("set!"), alSym("wake"), alSym("ready")},
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("and"), alSym("info"), 1}, 0},
							[]any{alSym("call-void"), "rt_acr_reactor_evfd_drain", alSym("sb")},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("!="),
						[]any{
							alSym("call"),
							"rt_acr_uring_put_locked",
							alSym("r"),
							6,
							alSym("epfd"),
							[]any{alSym("shl"), 1, 32},
							0,
						},
						0,
					},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 176, 1},
				},
				[]any{alSym("ret"), alSym("wake")},
			},
		},
	}, []any{
		alSym("routine"),
		"rt_acr_uring_cq_ready",
		[]any{[]any{alSym("r"), alSym("i64")}},
		alSym("->"),
		[]any{alSym("i64")},
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("ret"),
			[]any{
				alSym("if"),
				[]any{
					alSym("!="),
					[]any{
						alSym("load"),
						alSym("i32"),
						[]any{
							alSym("i64->ptr"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 96},
						},
						0,
					},
					[]any{
						alSym("load-acq"),
						alSym("i32"),
						[]any{
							alSym("i64->ptr"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 104},
						},
						0,
					},
				},
				1,
				0,
			},
		},
	}, []any{
		alSym("routine"),
		"rt_acr_uring_needs_enter",
		[]any{[]any{alSym("r"), alSym("i64")}},
		alSym("->"),
		[]any{alSym("i64")},
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("ret"),
			[]any{
				alSym("and"),
				[]any{
					alSym("zext"),
					alSym("i64"),
					[]any{
						alSym("load-acq"),
						alSym("i32"),
						[]any{
							alSym("i64->ptr"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 168},
						},
						0,
					},
				},
				6,
			},
		},
	}}
}

// Emit the GETEVENTS wait, the bounded spin and peer ring polling.
// local
func xaAcrReactorUringWaitRoutines() any {
	return []any{[]any{
		alSym("routine"),
		"rt_acr_uring_wait",
		[]any{[]any{alSym("r"), alSym("i64")}, []any{alSym("ns"), alSym("i64")}},
		alSym("->"),
		nil,
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{alSym("tailcall"), "rt_acr_uring_submit_wait", alSym("r"), 0, alSym("ns")},
	}, []any{
		alSym("routine"),
		"rt_acr_uring_submit_wait",
		[]any{
			[]any{alSym("r"), alSym("i64")},
			[]any{alSym("n"), alSym("i64")},
			[]any{alSym("ns"), alSym("i64")},
		},
		alSym("->"),
		nil,
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("let"),
			[]any{[]any{alSym("rc"), alSym("i64"), 0}},
			[]any{
				alSym("if"),
				[]any{alSym(">"), alSym("ns"), 0},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("ts"), alSym("ptr"), []any{alSym("alloca"), 16}},
						[]any{alSym("arg"), alSym("ptr"), []any{alSym("alloca"), 24}},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						alSym("ts"),
						0,
						[]any{alSym("sdiv"), alSym("ns"), 1000000000},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						alSym("ts"),
						8,
						[]any{alSym("urem"), alSym("ns"), 1000000000},
					},
					[]any{alSym("store"), alSym("i64"), alSym("arg"), 0, 0},
					[]any{alSym("store"), alSym("i64"), alSym("arg"), 8, 0},
					[]any{alSym("store"), alSym("i64"), alSym("arg"), 16, []any{alSym("ptr->i64"), alSym("ts")}},
					[]any{
						alSym("set!"),
						alSym("rc"),
						[]any{
							alSym("call"),
							"rt_acr_uring_enter",
							alSym("r"),
							alSym("n"),
							1,
							9,
							[]any{alSym("ptr->i64"), alSym("arg")},
							24,
						},
					},
				},
				[]any{
					alSym("set!"),
					alSym("rc"),
					[]any{
						alSym("call"),
						"rt_acr_uring_enter",
						alSym("r"),
						alSym("n"),
						[]any{alSym("if"), []any{alSym("=="), alSym("ns"), 0}, 0, 1},
						1,
						0,
						0,
					},
				},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("and"),
					[]any{alSym("<"), alSym("rc"), 0},
					[]any{alSym("!="), alSym("rc"), -4},
					[]any{alSym("!="), alSym("rc"), -62},
					[]any{alSym("!="), alSym("rc"), -11},
					[]any{alSym("!="), alSym("rc"), -16},
				},
				[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 216, 1},
			},
		},
	}, []any{
		alSym("routine"),
		"rt_acr_uring_handoff_locked",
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
					[]any{alSym("=="), alSym("r"), 0},
					0,
					[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4112},
				},
			},
		},
	}, []any{
		alSym("routine"),
		"rt_acr_uring_batch_wait_locked",
		[]any{
			[]any{alSym("sb"), alSym("i64")},
			[]any{alSym("r"), alSym("i64")},
			[]any{alSym("n"), alSym("i64")},
			[]any{alSym("ns"), alSym("i64")},
		},
		alSym("->"),
		nil,
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("store"),
			alSym("i64"),
			[]any{alSym("i64->ptr"), alSym("r")},
			4160,
			[]any{
				alSym("+"),
				[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4160},
				1,
			},
		},
		[]any{
			alSym("store"),
			alSym("i64"),
			[]any{alSym("i64->ptr"), alSym("r")},
			4168,
			[]any{
				alSym("+"),
				[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4168},
				alSym("n"),
			},
		},
		[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4112, 1},
		[]any{alSym("call-void"), "rt_spin_unlock", alSym("sb")},
		[]any{
			alSym("call-void"),
			"rt_acr_uring_submit_wait",
			alSym("r"),
			alSym("n"),
			[]any{
				alSym("if"),
				[]any{alSym("or"), []any{alSym("<"), alSym("ns"), 0}, []any{alSym(">"), alSym("ns"), 1000000}},
				1000000,
				alSym("ns"),
			},
		},
		[]any{
			alSym("let"),
			[]any{[]any{alSym("left"), alSym("i64"), []any{alSym("call"), "rt_acr_uring_pending", alSym("r")}}},
			[]any{
				alSym("if"),
				[]any{
					alSym("and"),
					[]any{alSym("!="), alSym("left"), 0},
					[]any{
						alSym("=="),
						[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 216},
						0,
					},
				},
				[]any{alSym("call-void"), "rt_acr_uring_submit_wait", alSym("r"), alSym("left"), 0},
			},
		},
		[]any{alSym("call-void"), "rt_spin_lock", alSym("sb")},
		[]any{
			alSym("if"),
			[]any{alSym("!="), []any{alSym("call"), "rt_acr_uring_pending", alSym("r")}, 0},
			[]any{
				alSym("progn"),
				[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 216, 1},
				[]any{alSym("call-void"), "rt_acr_p3_discard_sq", alSym("r")},
				[]any{
					alSym("store-rel"),
					alSym("i32"),
					[]any{
						alSym("i64->ptr"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 64},
					},
					0,
					[]any{
						alSym("load-acq"),
						alSym("i32"),
						[]any{
							alSym("i64->ptr"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 56},
						},
						0,
					},
				},
			},
		},
		[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4112, 0},
	}, []any{
		alSym("routine"),
		"rt_acr_uring_spin",
		[]any{[]any{alSym("r"), alSym("i64")}, []any{alSym("ns"), alSym("i64")}},
		alSym("->"),
		nil,
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("if"),
			[]any{
				alSym("or"),
				[]any{
					alSym("=="),
					[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 272},
					0,
				},
				[]any{alSym("and"), []any{alSym(">="), alSym("ns"), 0}, []any{alSym("<"), alSym("ns"), 50000}},
			},
			[]any{alSym("ret")},
		},
		[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 272, 0},
		[]any{
			alSym("let"),
			[]any{
				[]any{
					alSym("ch"),
					alSym("ptr"),
					[]any{
						alSym("i64->ptr"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 96},
					},
				},
				[]any{
					alSym("ct"),
					alSym("ptr"),
					[]any{
						alSym("i64->ptr"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 104},
					},
				},
				[]any{
					alSym("sqf"),
					alSym("ptr"),
					[]any{
						alSym("i64->ptr"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 168},
					},
				},
				[]any{alSym("i"), alSym("i64"), 0},
			},
			[]any{
				alSym("while"),
				[]any{
					alSym("and"),
					[]any{alSym("<"), alSym("i"), 8},
					[]any{
						alSym("=="),
						[]any{alSym("load"), alSym("i32"), alSym("ch"), 0},
						[]any{alSym("load-acq"), alSym("i32"), alSym("ct"), 0},
					},
					[]any{
						alSym("=="),
						[]any{
							alSym("and"),
							[]any{alSym("zext"), alSym("i64"), []any{alSym("load-acq"), alSym("i32"), alSym("sqf"), 0}},
							6,
						},
						0,
					},
				},
				[]any{alSym("spin-hint")},
				[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
			},
		},
	}, []any{
		alSym("routine"),
		"rt_acr_uring_peer_locked",
		[]any{[]any{alSym("sb"), alSym("i64")}, []any{alSym("r"), alSym("i64")}},
		alSym("->"),
		[]any{alSym("i64")},
		[]any{alSym("attrs"), alSym("noguard")},
		[]any{
			alSym("let"),
			[]any{
				[]any{alSym("wake"), alSym("i64"), 0},
				[]any{
					alSym("raw"),
					alSym("i64"),
					[]any{
						alSym("if"),
						[]any{
							alSym("=="),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 176},
							1,
						},
						0,
						1,
					},
				},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("whd"), alSym("i64"), []any{alSym("+"), alSym("sb"), 24}},
					[]any{
						alSym("cursor"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 280},
					},
					[]any{
						alSym("w"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("cursor"), 0},
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("whd")}, 0},
							alSym("cursor"),
						},
					},
					[]any{alSym("pfds"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 512}}},
					[]any{alSym("waiters"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 512}}},
					[]any{alSym("ts"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 16}}},
					[]any{alSym("n"), alSym("i64"), 0},
					[]any{alSym("visited"), alSym("i64"), 0},
				},
				[]any{
					alSym("while"),
					[]any{alSym("and"), []any{alSym("!="), alSym("w"), 0}, []any{alSym("<"), alSym("visited"), 64}},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("kind"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 112},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("=="), alSym("kind"), 2},
								[]any{alSym("=="), alSym("kind"), 6},
								[]any{
									alSym("and"),
									[]any{alSym("=="), alSym("kind"), 8},
									[]any{
										alSym("!="),
										[]any{
											alSym("call"),
											"rt_acr_udp_peer_p",
											alSym("r"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 16},
										},
										0,
									},
								},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{alSym("off"), alSym("i64"), []any{alSym("shl"), alSym("n"), 3}},
									[]any{
										alSym("em"),
										alSym("i64"),
										[]any{
											alSym("if"),
											[]any{alSym("=="), alSym("kind"), 2},
											[]any{
												alSym("and"),
												[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 24},
												65535,
											},
											1,
										},
									},
								},
								[]any{
									alSym("store"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), alSym("waiters")},
									alSym("off"),
									alSym("w"),
								},
								[]any{
									alSym("store"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), alSym("pfds")},
									alSym("off"),
									[]any{
										alSym("or"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 16},
										[]any{
											alSym("shl"),
											[]any{
												alSym("or"),
												alSym("em"),
												[]any{
													alSym("if"),
													[]any{
														alSym("and"),
														[]any{alSym("=="), alSym("kind"), 2},
														[]any{alSym("!="), []any{alSym("and"), alSym("em"), 1}, 0},
													},
													8192,
													0,
												},
											},
											32,
										},
									},
								},
								[]any{alSym("set!"), alSym("n"), []any{alSym("+"), alSym("n"), 1}},
							},
							[]any{alSym("set!"), alSym("raw"), 1},
						},
					},
					[]any{
						alSym("set!"),
						alSym("w"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 0},
					},
					[]any{alSym("set!"), alSym("visited"), []any{alSym("+"), alSym("visited"), 1}},
				},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 280, alSym("w")},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ts")}, 0, 0},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ts")}, 8, 0},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("!="), alSym("n"), 0},
						[]any{
							alSym(">"),
							[]any{alSym("sys"), alSym("ppoll"), alSym("pfds"), alSym("n"), alSym("ts"), 0, 8},
							0,
						},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("i"), alSym("i64"), 0}},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("i"), alSym("n")},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("rev"),
										alSym("i64"),
										[]any{
											alSym("zext"),
											alSym("i64"),
											[]any{
												alSym("load"),
												alSym("i16"),
												[]any{alSym("i64->ptr"), alSym("pfds")},
												[]any{alSym("+"), []any{alSym("shl"), alSym("i"), 3}, 6},
											},
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("rev"), 0},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("ready"),
												alSym("i64"),
												[]any{
													alSym("load"),
													alSym("i64"),
													[]any{alSym("i64->ptr"), alSym("waiters")},
													[]any{alSym("shl"), alSym("i"), 3},
												},
											},
										},
										[]any{alSym("call-void"), "rt_acr_reactor_unlink_locked", alSym("whd"), alSym("ready")},
										[]any{alSym("call-void"), "rt_acr_uring_writer_left_locked", alSym("sb"), alSym("ready")},
										[]any{
											alSym("if"),
											[]any{
												alSym("=="),
												[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ready")}, 112},
												8,
											},
											[]any{
												alSym("call-void"),
												"rt_acr_udp_peer_fallback",
												alSym("sb"),
												alSym("r"),
												[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ready")}, 16},
												[]any{
													alSym("-"),
													[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ready")}, 64},
													1,
												},
											},
										},
										[]any{
											alSym("store"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), alSym("ready")},
											48,
											[]any{
												alSym("if"),
												[]any{
													alSym("or"),
													[]any{
														alSym("=="),
														[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ready")}, 112},
														6,
													},
													[]any{
														alSym("=="),
														[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ready")}, 112},
														8,
													},
												},
												[]any{alSym("if"), []any{alSym("!="), []any{alSym("and"), alSym("rev"), 1}, 0}, -1000, -9},
												[]any{
													alSym("if"),
													[]any{alSym("!="), []any{alSym("and"), alSym("rev"), 32}, 0},
													-9,
													alSym("rev"),
												},
											},
										},
										[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ready")}, 0, alSym("wake")},
										[]any{alSym("set!"), alSym("wake"), alSym("ready")},
									},
								},
							},
							[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
						},
					},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym("!="), alSym("raw"), 0},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("buf"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 1024}}},
						[]any{
							alSym("n"),
							alSym("i64"),
							[]any{
								alSym("call"),
								"rt_acr_sys_epoll_pwait",
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 8},
								alSym("buf"),
								64,
								0,
								0,
								8,
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym(">"), alSym("n"), 0},
						[]any{
							alSym("let-mv"),
							[]any{[]any{alSym("ready"), alSym("i64")}, []any{alSym("_info"), alSym("i64")}},
							[]any{
								alSym("call"),
								"rt_acr_reactor_dispatch_locked",
								alSym("sb"),
								alSym("buf"),
								alSym("n"),
								alSym("wake"),
							},
							[]any{alSym("set!"), alSym("wake"), alSym("ready")},
						},
					},
				},
			},
			[]any{alSym("ret"), alSym("wake")},
		},
	}}
}

// Emit hit-adaptive zero-syscall micro-recheck for active green actors parking on an inline io_uring shard.
// local
func xaAcrReactorUringRepollRoutines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_uring_repoll",
			[]any{
				[]any{alSym("w"), alSym("i64")},
				[]any{alSym("r"), alSym("i64")},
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
						[]any{alSym("set!"), alSym("bud"), 2},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("ch"),
							alSym("ptr"),
							[]any{
								alSym("i64->ptr"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 96},
							},
						},
						[]any{
							alSym("ct"),
							alSym("ptr"),
							[]any{
								alSym("i64->ptr"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 104},
							},
						},
						[]any{
							alSym("sqf"),
							alSym("ptr"),
							[]any{
								alSym("i64->ptr"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 168},
							},
						},
						[]any{alSym("round"), alSym("i64"), 0},
					},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("round"), alSym("bud")},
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
											alSym(">"),
											[]any{
												alSym("load"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("stc"), 128064}},
												0,
											},
											[]any{
												alSym("load"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("stc"), 128072}},
												0,
											},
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
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("cqr"),
											alSym("i64"),
											[]any{
												alSym("if"),
												[]any{
													alSym("!="),
													[]any{alSym("load"), alSym("i32"), alSym("ch"), 0},
													[]any{alSym("load-acq"), alSym("i32"), alSym("ct"), 0},
												},
												1,
												0,
											},
										},
										[]any{
											alSym("ne"),
											alSym("i64"),
											[]any{
												alSym("and"),
												[]any{alSym("zext"), alSym("i64"), []any{alSym("load-acq"), alSym("i32"), alSym("sqf"), 0}},
												6,
											},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("or"), []any{alSym("!="), alSym("cqr"), 0}, []any{alSym("!="), alSym("ne"), 0}},
										[]any{
											alSym("progn"),
											[]any{
												alSym("store"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("stc"), 128088}},
												0,
												[]any{alSym("if"), []any{alSym("<"), alSym("bud"), 3}, []any{alSym("+"), alSym("bud"), 1}, 3},
											},
											[]any{
												alSym("if"),
												[]any{alSym("=="), alSym("cqr"), 0},
												[]any{alSym("call-void"), "rt_acr_uring_wait", alSym("r"), 0},
											},
											[]any{alSym("ret"), 1},
										},
									},
								},
								[]any{alSym("spin-hint")},
								[]any{alSym("spin-hint")},
								[]any{alSym("spin-hint")},
								[]any{alSym("spin-hint")},
								[]any{alSym("set!"), alSym("s"), []any{alSym("+"), alSym("s"), 1}},
							},
						},
						[]any{alSym("set!"), alSym("round"), []any{alSym("+"), alSym("round"), 1}},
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
	}
}

// Emit the worker inline poll, cancel slots, SQE fill and waiter token lookup.
// local
func xaAcrReactorUringInlineRoutines() any {
	return []any{[]any{alSym("routine"), "rt_acr_uring_inline_poll", []any{
		[]any{alSym("sb"), alSym("i64")},
		[]any{alSym("r"), alSym("i64")},
		[]any{alSym("ns"), alSym("i64")},
		[]any{alSym("own"), alSym("i64")},
	}, alSym("->"), []any{alSym("i64")}, []any{alSym("attrs"), alSym("noguard")}, []any{
		alSym("let"),
		[]any{
			[]any{alSym("wake"), alSym("i64"), 0},
			[]any{alSym("may_wait"), alSym("i64"), alSym("ns")},
			[]any{alSym("pass"), alSym("i64"), 0},
		},
		[]any{
			alSym("if"),
			[]any{
				alSym("and"),
				[]any{alSym("!="), alSym("own"), 0},
				[]any{
					alSym("=="),
					[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 176},
					1,
				},
				[]any{
					alSym("=="),
					[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 392},
					0,
				},
				[]any{
					alSym("=="),
					[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 312},
					0,
				},
				[]any{
					alSym("or"),
					[]any{alSym("=="), alSym("ns"), 0},
					[]any{
						alSym("=="),
						[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4200},
						0,
					},
				},
				[]any{
					alSym("=="),
					[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 216},
					0,
				},
				[]any{
					alSym("=="),
					[]any{
						alSym("load-acq"),
						alSym("i32"),
						[]any{
							alSym("i64->ptr"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 136},
						},
						0,
					},
					[]any{alSym("trunc"), alSym("i32"), 0},
				},
				[]any{alSym("=="), []any{alSym("call"), "rt_acr_uring_cq_ready", alSym("r")}, 0},
			},
			[]any{
				alSym("progn"),
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("ns"), 0},
					[]any{alSym("call-void"), "rt_acr_uring_spin", alSym("r"), alSym("ns")},
				},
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
					[]any{alSym("=="), []any{alSym("call"), "rt_acr_uring_cq_ready", alSym("r")}, 0},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("ns"), 0},
						[]any{alSym("call-void"), "rt_acr_uring_wait", alSym("r"), alSym("ns")},
						[]any{alSym("ret"), 0},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("=="), []any{alSym("call"), "rt_acr_uring_cq_ready", alSym("r")}, 0},
						[]any{
							alSym("=="),
							[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 216},
							0,
						},
						[]any{
							alSym("=="),
							[]any{
								alSym("load-acq"),
								alSym("i32"),
								[]any{
									alSym("i64->ptr"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 136},
								},
								0,
							},
							[]any{alSym("trunc"), alSym("i32"), 0},
						},
					},
					[]any{alSym("ret"), 0},
				},
				[]any{alSym("set!"), alSym("may_wait"), 0},
			},
		},
		[]any{
			alSym("while"),
			[]any{alSym("<"), alSym("pass"), 2},
			[]any{alSym("call-void"), "rt_spin_lock", alSym("sb")},
			[]any{
				alSym("if"),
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
					alSym("and"),
					[]any{alSym("!="), alSym("own"), 0},
					[]any{alSym("!="), alSym("may_wait"), 0},
					[]any{
						alSym("=="),
						[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 216},
						0,
					},
				},
				[]any{alSym("call-void"), "rt_acr_upb_accept_idle_locked", alSym("sb"), alSym("r")},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("and"),
					[]any{alSym("!="), alSym("own"), 0},
					[]any{alSym("!="), alSym("pass"), 0},
					[]any{
						alSym("!="),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 4184},
						0,
					},
					[]any{
						alSym("!="),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 392},
						0,
					},
				},
				[]any{alSym("call"), "rt_acr_uring_submit_locked", alSym("sb"), alSym("r")},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("and"),
					[]any{alSym("!="), alSym("own"), 0},
					[]any{alSym("=="), alSym("pass"), 0},
					[]any{
						alSym("=="),
						[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 216},
						0,
					},
					[]any{
						alSym(">="),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 160},
						0,
					},
					[]any{alSym("!="), []any{alSym("call"), "rt_acr_uring_enable_locked", alSym("r")}, 0},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("bridge"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 176},
						},
						[]any{
							alSym("queued"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 392},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("bridge"), 2},
						[]any{alSym("set!"), alSym("may_wait"), 0},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("bridge"), 1},
						[]any{
							alSym("set!"),
							alSym("wake"),
							[]any{alSym("call"), "rt_acr_uring_bridge_locked", alSym("sb"), alSym("r"), alSym("wake")},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("!="), alSym("queued"), 0},
							[]any{alSym("!="), alSym("bridge"), 1},
							[]any{
								alSym("!="),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 312},
								0,
							},
						},
						[]any{alSym("call"), "rt_acr_uring_poll_submit_locked", alSym("sb"), alSym("r")},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("n"), alSym("i64"), []any{alSym("call"), "rt_acr_uring_pending", alSym("r")}}},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("!="), alSym("n"), 0},
								[]any{
									alSym("=="),
									[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 216},
									0,
								},
							},
							[]any{
								alSym("progn"),
								[]any{
									alSym("call-void"),
									"rt_acr_uring_batch_wait_locked",
									alSym("sb"),
									alSym("r"),
									alSym("n"),
									[]any{alSym("if"), []any{alSym("=="), alSym("wake"), 0}, alSym("may_wait"), 0},
								},
								[]any{alSym("set!"), alSym("may_wait"), 0},
								[]any{alSym("set!"), alSym("pass"), 1},
							},
						},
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
							alSym("progn"),
							[]any{
								alSym("set!"),
								alSym("wake"),
								[]any{alSym("call"), "rt_acr_uring_harvest_locked", alSym("sb"), alSym("r"), alSym("wake")},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("=="),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 176},
									2,
								},
								[]any{alSym("set!"), alSym("may_wait"), 0},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("!="),
									[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 392},
									0,
								},
								[]any{alSym("call"), "rt_acr_uring_submit_locked", alSym("sb"), alSym("r")},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("!="),
									[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 392},
									0,
								},
								[]any{alSym("set!"), alSym("may_wait"), 0},
							},
						},
					},
				},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{
						alSym("!="),
						[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 216},
						0,
					},
					[]any{
						alSym("<"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 160},
						0,
					},
					[]any{
						alSym("!="),
						[]any{
							alSym("load-acq"),
							alSym("i32"),
							[]any{
								alSym("i64->ptr"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 136},
							},
							0,
						},
						[]any{alSym("trunc"), alSym("i32"), 0},
					},
				},
				[]any{
					alSym("progn"),
					[]any{
						alSym("set!"),
						alSym("wake"),
						[]any{alSym("call"), "rt_acr_uring_migrate_locked", alSym("sb"), alSym("r"), alSym("wake")},
					},
					[]any{alSym("call-void"), "rt_spin_unlock", alSym("sb")},
					[]any{alSym("ret"), alSym("wake")},
				},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("and"),
					[]any{alSym("=="), alSym("own"), 0},
					[]any{alSym("=="), alSym("wake"), 0},
					[]any{
						alSym(">"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 32},
						0,
					},
				},
				[]any{
					alSym("set!"),
					alSym("wake"),
					[]any{alSym("call"), "rt_acr_uring_peer_locked", alSym("sb"), alSym("r")},
				},
			},
			[]any{alSym("call-void"), "rt_spin_unlock", alSym("sb")},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("=="), alSym("own"), 0},
					[]any{alSym("!="), alSym("pass"), 0},
					[]any{
						alSym("and"),
						[]any{alSym("!="), alSym("wake"), 0},
						[]any{alSym("=="), []any{alSym("call"), "rt_acr_uring_needs_enter", alSym("r")}, 0},
					},
				},
				[]any{alSym("ret"), alSym("wake")},
			},
			[]any{
				alSym("if"),
				[]any{alSym("!="), alSym("wake"), 0},
				[]any{alSym("set!"), alSym("may_wait"), 0},
			},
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
				[]any{alSym("=="), []any{alSym("call"), "rt_acr_uring_cq_ready", alSym("r")}, 0},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("may_wait"), 0},
					[]any{alSym("call-void"), "rt_acr_uring_wait", alSym("r"), alSym("may_wait")},
					[]any{alSym("ret"), alSym("wake")},
				},
			},
			[]any{alSym("set!"), alSym("pass"), 1},
		},
		[]any{alSym("ret"), alSym("wake")},
	}}}
}

// Emit cancel slot lookup, SQE encoding and waiter token allocation.
// local
func xaAcrReactorUringTokenRoutines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_uring_cancel_slot",
			[]any{[]any{alSym("r"), alSym("i64")}, []any{alSym("id"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("slot"), alSym("i64"), []any{alSym("+"), alSym("r"), 144}}},
				[]any{
					alSym("while"),
					[]any{
						alSym("!="),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("slot")}, 0},
						0,
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("w"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("slot")}, 0},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("=="),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 104},
								alSym("id"),
							},
							[]any{alSym("ret"), alSym("slot")},
						},
						[]any{alSym("set!"), alSym("slot"), alSym("w")},
					},
				},
				[]any{alSym("ret"), 0},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_uring_cancel_done",
			[]any{
				[]any{alSym("slot"), alSym("i64")},
				[]any{alSym("clear"), alSym("i64")},
				[]any{alSym("wake"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("w"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("slot")}, 0},
					},
					[]any{
						alSym("state"),
						alSym("i64"),
						[]any{
							alSym("and"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 72},
							[]any{alSym("xor"), alSym("clear"), -1},
						},
					},
				},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 72, alSym("state")},
				[]any{alSym("if"), []any{alSym("!="), alSym("state"), 0}, []any{alSym("ret"), alSym("wake")}},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), alSym("slot")},
					0,
					[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 0},
				},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 0, alSym("wake")},
				[]any{alSym("ret"), alSym("w")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_uring_sqe",
			[]any{
				[]any{alSym("r"), alSym("i64")},
				[]any{alSym("tail"), alSym("i64")},
				[]any{alSym("op"), alSym("i64")},
				[]any{alSym("fd"), alSym("i64")},
				[]any{alSym("arg"), alSym("i64")},
				[]any{alSym("id"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("slot"),
						alSym("i64"),
						[]any{
							alSym("and"),
							alSym("tail"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 80},
						},
					},
					[]any{
						alSym("p"),
						alSym("ptr"),
						[]any{
							alSym("i64->ptr"),
							[]any{
								alSym("+"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 24},
								[]any{alSym("shl"), alSym("slot"), 6},
							},
						},
					},
					[]any{
						alSym("arr"),
						alSym("ptr"),
						[]any{
							alSym("i64->ptr"),
							[]any{
								alSym("+"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 72},
								[]any{alSym("shl"), alSym("slot"), 2},
							},
						},
					},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					alSym("p"),
					0,
					[]any{
						alSym("or"),
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("op"), 13},
							[]any{alSym("or"), alSym("op"), []any{alSym("shl"), alSym("arg"), 16}},
							alSym("op"),
						},
						[]any{alSym("shl"), alSym("fd"), 32},
					},
				},
				[]any{alSym("store"), alSym("i64"), alSym("p"), 8, 0},
				[]any{
					alSym("store"),
					alSym("i64"),
					alSym("p"),
					16,
					[]any{
						alSym("if"),
						[]any{alSym("or"), []any{alSym("=="), alSym("op"), 7}, []any{alSym("=="), alSym("op"), 14}},
						alSym("arg"),
						0,
					},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					alSym("p"),
					24,
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("op"), 13},
						[]any{alSym("shl"), 526336, 32},
						[]any{alSym("if"), []any{alSym("=="), alSym("op"), 6}, alSym("arg"), 0},
					},
				},
				[]any{alSym("store"), alSym("i64"), alSym("p"), 32, alSym("id")},
				[]any{alSym("store"), alSym("i64"), alSym("p"), 40, 0},
				[]any{alSym("store"), alSym("i64"), alSym("p"), 48, 0},
				[]any{alSym("store"), alSym("i64"), alSym("p"), 56, 0},
				[]any{
					alSym("store"),
					alSym("i32"),
					alSym("arr"),
					0,
					[]any{alSym("trunc"), alSym("i32"), alSym("slot")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_uring_find_locked",
			[]any{[]any{alSym("whd"), alSym("i64")}, []any{alSym("id"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("fd"),
						alSym("i64"),
						[]any{alSym("-"), []any{alSym("and"), alSym("id"), 4294967295}, 1},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("!="),
						[]any{alSym("call"), "rt_acr_reactor_shard_ptr", alSym("fd")},
						[]any{alSym("-"), alSym("whd"), 24},
					},
					[]any{alSym("ret"), 0},
				},
				[]any{
					alSym("let-mv"),
					[]any{[]any{alSym("c0"), alSym("i64")}, []any{alSym("noff"), alSym("i64")}},
					[]any{alSym("call"), "rt_acr_reactor_fd_iter", alSym("whd"), alSym("fd")},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("w"), alSym("i64"), alSym("c0")}},
						[]any{
							alSym("while"),
							[]any{alSym("!="), alSym("w"), 0},
							[]any{
								alSym("if"),
								[]any{
									alSym("=="),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 104},
									alSym("id"),
								},
								[]any{alSym("ret"), alSym("w")},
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
				[]any{alSym("ret"), 0},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_uring_token_locked",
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
						alSym("gen"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 128},
					},
				},
				[]any{
					alSym("while"),
					[]any{alSym("=="), 1, 1},
					[]any{alSym("set!"), alSym("gen"), []any{alSym("+"), alSym("gen"), 1}},
					[]any{
						alSym("if"),
						[]any{alSym(">"), alSym("gen"), 2147483646},
						[]any{
							alSym("progn"),
							[]any{alSym("set!"), alSym("gen"), 1},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 152, 1},
						},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("token"),
								alSym("i64"),
								[]any{alSym("or"), []any{alSym("shl"), alSym("gen"), 32}, []any{alSym("+"), alSym("fd"), 1}},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{
									alSym("=="),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 152},
									0,
								},
								[]any{
									alSym("and"),
									[]any{
										alSym("=="),
										[]any{
											alSym("call"),
											"rt_acr_uring_find_locked",
											[]any{alSym("+"), alSym("sb"), 24},
											alSym("token"),
										},
										0,
									},
									[]any{
										alSym("=="),
										[]any{
											alSym("call"),
											"rt_acr_uring_cancel_slot",
											alSym("r"),
											[]any{alSym("xor"), alSym("token"), -1},
										},
										0,
									},
								},
							},
							[]any{
								alSym("progn"),
								[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 128, alSym("gen")},
								[]any{alSym("ret"), alSym("token")},
							},
						},
					},
				},
				[]any{alSym("ret"), 0},
			},
		},
	}
}

// Emit deferred relative-timeout arming and shard deadline expiry under the shard lock.
// local
func xaAcrReactorExpireRoutines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_reactor_arm_rel_locked",
			[]any{
				[]any{alSym("sb"), alSym("i64")},
				[]any{alSym("now"), alSym("i64")},
				[]any{alSym("wake0"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("store-rel"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), alSym("sb")},
				80,
				[]any{
					alSym("and"),
					[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 80},
					-3,
				},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("whd"), alSym("i64"), []any{alSym("+"), alSym("sb"), 24}},
					[]any{
						alSym("cur"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("sb"), 24}},
							0,
						},
					},
					[]any{alSym("wake"), alSym("i64"), alSym("wake0")},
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
							[]any{
								alSym("tns"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 144},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("!="), alSym("tns"), 0},
								[]any{
									alSym("=="),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 88},
									0,
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("<"), alSym("now"), 4611686018427387904},
								[]any{
									alSym("progn"),
									[]any{
										alSym("store"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), alSym("cur")},
										32,
										[]any{alSym("+"), alSym("now"), alSym("tns")},
									},
									[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 144, 0},
									[]any{
										alSym("if"),
										[]any{
											alSym("<"),
											[]any{alSym("call"), "rt_acr_reactor_heap_push", alSym("sb"), alSym("cur")},
											0,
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
												[]any{alSym("call-void"), "rt_acr_uring_writer_left_locked", alSym("sb"), alSym("cur")},
											},
											[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 48, 0},
											[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 0, alSym("wake")},
											[]any{alSym("set!"), alSym("wake"), alSym("cur")},
										},
									},
								},
								[]any{
									alSym("progn"),
									[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 144, 0},
									[]any{alSym("call-void"), "rt_acr_reactor_unlink_locked", alSym("whd"), alSym("cur")},
									[]any{
										alSym("if"),
										[]any{
											alSym("=="),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 112},
											2,
										},
										[]any{alSym("call-void"), "rt_acr_uring_writer_left_locked", alSym("sb"), alSym("cur")},
									},
									[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 48, 0},
									[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 0, alSym("wake")},
									[]any{alSym("set!"), alSym("wake"), alSym("cur")},
								},
							},
						},
						[]any{alSym("set!"), alSym("cur"), alSym("nxt")},
					},
				},
				[]any{alSym("ret"), alSym("wake")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_reactor_expire_locked",
			[]any{
				[]any{alSym("sb"), alSym("i64")},
				[]any{alSym("now"), alSym("i64")},
				[]any{alSym("wake0"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64"), alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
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
					[]any{alSym("whd"), alSym("i64"), []any{alSym("+"), alSym("sb"), 24}},
					[]any{
						alSym("wake"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{
									alSym("!="),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 64},
									0,
								},
								[]any{
									alSym("!="),
									[]any{
										alSym("and"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 80},
										2,
									},
									0,
								},
							},
							[]any{alSym("call"), "rt_acr_reactor_arm_rel_locked", alSym("sb"), alSym("now"), alSym("wake0")},
							alSym("wake0"),
						},
					},
					[]any{
						alSym("hp"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 96},
					},
					[]any{alSym("cnt"), alSym("i64"), 0},
				},
				[]any{
					alSym("while"),
					[]any{
						alSym(">"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 104},
						0,
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym(">="), alSym("cnt"), 256},
							[]any{
								alSym(">"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("hp")}, 0},
								alSym("now"),
							},
						},
						[]any{alSym("break")},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("w"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("hp")}, 8},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{
									alSym("!="),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 144},
									0,
								},
								[]any{alSym("<"), alSym("now"), 4611686018427387904},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("adl"),
										alSym("i64"),
										[]any{
											alSym("+"),
											alSym("now"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 144},
										},
									},
								},
								[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 32, alSym("adl")},
								[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 144, 0},
								[]any{
									alSym("call-void"),
									"rt_acr_reactor_heap_down",
									alSym("hp"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 104},
									0,
									alSym("adl"),
									alSym("w"),
								},
								[]any{alSym("set!"), alSym("cnt"), []any{alSym("+"), alSym("cnt"), 1}},
								[]any{alSym("continue")},
							},
						},
						[]any{alSym("call-void"), "rt_acr_reactor_unlink_locked", alSym("whd"), alSym("w")},
						[]any{
							alSym("if"),
							[]any{
								alSym("=="),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 112},
								2,
							},
							[]any{alSym("call-void"), "rt_acr_uring_writer_left_locked", alSym("sb"), alSym("w")},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("=="),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 112},
								8,
							},
							[]any{
								alSym("call-void"),
								"rt_acr_udp_wait_cancelled",
								alSym("sb"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 16},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("!="),
								[]any{
									alSym("and"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 112},
									1,
								},
								0,
							},
							[]any{alSym("call-void"), "rt_acr_uring_cancel_locked", alSym("sb"), alSym("w"), 0},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("fd"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 16},
									},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{
											alSym("=="),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 112},
											0,
										},
										[]any{alSym("=="), []any{alSym("call"), "rt_acr_reactor_fd_et_locked", alSym("fd")}, 0},
									},
									[]any{
										alSym("call-void"),
										"rt_acr_reactor_rearm_or_del_locked",
										alSym("whd"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 8},
										alSym("fd"),
									},
								},
								[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 48, 0},
								[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 0, alSym("wake")},
								[]any{alSym("set!"), alSym("wake"), alSym("w")},
							},
						},
					},
					[]any{alSym("set!"), alSym("cnt"), []any{alSym("+"), alSym("cnt"), 1}},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("next"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{
									alSym(">"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 104},
									0,
								},
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("hp")}, 0},
								0,
							},
						},
					},
					[]any{
						alSym("store-rel"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("sb"), alSym("hint")}},
						0,
						alSym("next"),
					},
					[]any{alSym("ret"), alSym("next"), alSym("wake")},
				},
			},
		},
	}
}

// Emit SQ staging of parked waiters and ring failure fallback under the shard lock.
// local
func xaAcrReactorUringStageRoutines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_uring_stage_locked",
			[]any{
				[]any{alSym("sb"), alSym("i64")},
				[]any{alSym("r"), alSym("i64")},
				[]any{alSym("tail0"), alSym("i64")},
				[]any{alSym("arm"), alSym("i64")},
				[]any{alSym("wake0"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64"), alSym("i64"), alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("tail"), alSym("i64"), alSym("tail0")},
					[]any{alSym("wake"), alSym("i64"), alSym("wake0")},
					[]any{
						alSym("left"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 88},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("arm"), 0},
					[]any{
						alSym("progn"),
						[]any{
							alSym("call-void"),
							"rt_acr_uring_sqe",
							alSym("r"),
							alSym("tail"),
							6,
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 8},
							[]any{alSym("shl"), 1, 32},
							0,
						},
						[]any{alSym("set!"), alSym("tail"), []any{alSym("+"), alSym("tail"), 1}},
						[]any{alSym("set!"), alSym("left"), []any{alSym("-"), alSym("left"), 1}},
					},
				},
				[]any{
					alSym("while"),
					[]any{alSym(">"), alSym("left"), 0},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("w"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 48},
							},
						},
						[]any{alSym("if"), []any{alSym("=="), alSym("w"), 0}, []any{alSym("break")}},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("n"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 96},
								},
								[]any{
									alSym("id"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 104},
								},
							},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 48, alSym("n")},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("n"), 0},
								[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 56, 0},
							},
							[]any{
								alSym("if"),
								[]any{alSym("<"), alSym("id"), 0},
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("id"), -1},
									[]any{
										alSym("progn"),
										[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 0, alSym("wake")},
										[]any{alSym("set!"), alSym("wake"), alSym("w")},
									},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("slot"),
												alSym("i64"),
												[]any{alSym("call"), "rt_acr_uring_cancel_slot", alSym("r"), alSym("id")},
											},
										},
										[]any{
											alSym("if"),
											[]any{
												alSym("=="),
												[]any{
													alSym("and"),
													[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 72},
													1,
												},
												0,
											},
											[]any{
												alSym("set!"),
												alSym("wake"),
												[]any{alSym("call"), "rt_acr_uring_cancel_done", alSym("slot"), 6, alSym("wake")},
											},
											[]any{
												alSym("progn"),
												[]any{
													alSym("call-void"),
													"rt_acr_uring_sqe",
													alSym("r"),
													alSym("tail"),
													7,
													-1,
													[]any{alSym("xor"), alSym("id"), -1},
													alSym("id"),
												},
												[]any{alSym("set!"), alSym("tail"), []any{alSym("+"), alSym("tail"), 1}},
												[]any{alSym("set!"), alSym("left"), []any{alSym("-"), alSym("left"), 1}},
												[]any{
													alSym("set!"),
													alSym("wake"),
													[]any{alSym("call"), "rt_acr_uring_cancel_done", alSym("slot"), 4, alSym("wake")},
												},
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
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 16},
										},
										[]any{
											alSym("token"),
											alSym("i64"),
											[]any{alSym("call"), "rt_acr_uring_token_locked", alSym("sb"), alSym("r"), alSym("fd")},
										},
										[]any{
											alSym("inject"),
											alSym("i64"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 160},
										},
									},
									[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 104, alSym("token")},
									[]any{
										alSym("call-void"),
										"rt_acr_uring_sqe",
										alSym("r"),
										alSym("tail"),
										6,
										alSym("fd"),
										[]any{
											alSym("shl"),
											[]any{
												alSym("and"),
												[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 24},
												65535,
											},
											32,
										},
										alSym("token"),
									},
									[]any{
										alSym("if"),
										[]any{alSym(">"), alSym("inject"), 0},
										[]any{
											alSym("store"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), alSym("r")},
											160,
											[]any{
												alSym("if"),
												[]any{alSym("=="), alSym("inject"), 1},
												-1,
												[]any{alSym("-"), alSym("inject"), 1},
											},
										},
									},
									[]any{alSym("set!"), alSym("tail"), []any{alSym("+"), alSym("tail"), 1}},
									[]any{alSym("set!"), alSym("left"), []any{alSym("-"), alSym("left"), 1}},
								},
							},
						},
					},
				},
				[]any{
					alSym("store-rel"),
					alSym("i32"),
					[]any{
						alSym("i64->ptr"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 64},
					},
					0,
					[]any{alSym("trunc"), alSym("i32"), alSym("tail")},
				},
				[]any{
					alSym("ret"),
					[]any{alSym("-"), alSym("tail"), alSym("tail0")},
					alSym("wake"),
					[]any{
						alSym("if"),
						[]any{
							alSym("=="),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 48},
							0,
						},
						0,
						1,
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_uring_fail",
			[]any{[]any{alSym("sb"), alSym("i64")}, []any{alSym("r"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("whd"), alSym("i64"), []any{alSym("+"), alSym("sb"), 24}},
					[]any{alSym("wake"), alSym("i64"), 0},
				},
				[]any{alSym("call-void"), "rt_spin_lock", alSym("sb")},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("w"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 48},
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
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 96},
								},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("=="),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 104},
									-1,
								},
								[]any{
									alSym("progn"),
									[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 0, alSym("wake")},
									[]any{alSym("set!"), alSym("wake"), alSym("w")},
								},
							},
							[]any{alSym("set!"), alSym("w"), alSym("n")},
						},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("w"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 144},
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
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 0, alSym("wake")},
							[]any{alSym("set!"), alSym("wake"), alSym("w")},
							[]any{alSym("set!"), alSym("w"), alSym("n")},
						},
					},
				},
				[]any{alSym("call-void"), "rt_acr_uring_dispose", alSym("r")},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 48, 0},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 56, 0},
				[]any{
					alSym("let"),
					[]any{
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
									alSym("!="),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 112},
									0,
								},
								[]any{
									alSym("progn"),
									[]any{alSym("call-void"), "rt_acr_reactor_unlink_locked", alSym("whd"), alSym("w")},
									[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 112, 0},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("rc"),
												alSym("i64"),
												[]any{alSym("call"), "rt_acr_reactor_epoll_link_locked", alSym("sb"), alSym("w"), 1},
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym("!="), alSym("rc"), 0},
											[]any{
												alSym("progn"),
												[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 48, alSym("rc")},
												[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 0, alSym("wake")},
												[]any{alSym("set!"), alSym("wake"), alSym("w")},
											},
											[]any{
												alSym("if"),
												[]any{
													alSym("!="),
													[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 32},
													0,
												},
												[]any{alSym("call"), "rt_acr_reactor_heap_push", alSym("sb"), alSym("w")},
											},
										},
									},
								},
							},
							[]any{alSym("set!"), alSym("w"), alSym("n")},
						},
					},
				},
				[]any{
					alSym("store-rel"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), alSym("sb")},
					32,
					[]any{
						alSym("if"),
						[]any{
							alSym("=="),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 104},
							0,
						},
						0,
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{
								alSym("i64->ptr"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 96},
							},
							0,
						},
					},
				},
				[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 40, 0},
				[]any{alSym("call-void"), "rt_spin_unlock", alSym("sb")},
				[]any{alSym("call-void"), "rt_acr_reactor_wake_list", alSym("wake")},
			},
		},
	}
}

// Emit the dedicated oneshot ring reactor thread loop.
// local
func xaAcrReactorUringEntryRoutines() any {
	return []any{[]any{alSym("routine"), "rt_acr_uring_entry", []any{[]any{alSym("sb"), alSym("i64")}}, alSym("->"), nil, []any{alSym("attrs"), alSym("noguard")}, []any{alSym("let*"), []any{
		[]any{
			alSym("r"),
			alSym("i64"),
			[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 40},
		},
		[]any{
			alSym("fd"),
			alSym("i64"),
			[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 0},
		},
		[]any{
			alSym("epfd"),
			alSym("i64"),
			[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 8},
		},
		[]any{alSym("whd"), alSym("i64"), []any{alSym("+"), alSym("sb"), 24}},
		[]any{
			alSym("sh"),
			alSym("i64"),
			[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 56},
		},
		[]any{
			alSym("st"),
			alSym("i64"),
			[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 64},
		},
		[]any{
			alSym("ch"),
			alSym("i64"),
			[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 96},
		},
		[]any{
			alSym("ct"),
			alSym("i64"),
			[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 104},
		},
		[]any{
			alSym("cq"),
			alSym("i64"),
			[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 112},
		},
		[]any{
			alSym("cm"),
			alSym("i64"),
			[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 120},
		},
		[]any{
			alSym("overflow"),
			alSym("i64"),
			[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 136},
		},
		[]any{alSym("evbuf"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 1024}}},
		[]any{alSym("arg"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 24}}},
		[]any{alSym("ts"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 16}}},
		[]any{alSym("retry_ts"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 16}}},
		[]any{alSym("arm"), alSym("i64"), 1},
		[]any{alSym("retries"), alSym("i64"), 0},
		[]any{alSym("failed"), alSym("i64"), 0},
	}, []any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("retry_ts")}, 0, 0}, []any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("retry_ts")}, 8, 1000000}, []any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("arg")}, 0, 0}, []any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("arg")}, 8, 0}, []any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("arg")}, 16, alSym("ts")}, []any{alSym("while"), []any{alSym("=="), alSym("failed"), 0}, []any{
		alSym("let"),
		[]any{
			[]any{alSym("wake"), alSym("i64"), 0},
			[]any{alSym("submit"), alSym("i64"), 0},
			[]any{alSym("more"), alSym("i64"), 0},
			[]any{alSym("next"), alSym("i64"), 0},
		},
		[]any{alSym("call-void"), "rt_spin_lock", alSym("sb")},
		[]any{
			alSym("if"),
			[]any{
				alSym("!="),
				[]any{alSym("load-acq"), alSym("i32"), []any{alSym("i64->ptr"), alSym("overflow")}, 0},
				[]any{alSym("trunc"), alSym("i32"), 0},
			},
			[]any{alSym("set!"), alSym("failed"), 1},
		},
		[]any{
			alSym("let"),
			[]any{
				[]any{
					alSym("h"),
					alSym("i64"),
					[]any{
						alSym("zext"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("ch")}, 0},
					},
				},
				[]any{
					alSym("t0"),
					alSym("i64"),
					[]any{
						alSym("zext"),
						alSym("i64"),
						[]any{alSym("load-acq"), alSym("i32"), []any{alSym("i64->ptr"), alSym("ct")}, 0},
					},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym("!="), alSym("h"), alSym("t0")},
				[]any{alSym("set!"), alSym("retries"), 0},
			},
			[]any{
				alSym("while"),
				[]any{
					alSym("and"),
					[]any{alSym("=="), alSym("failed"), 0},
					[]any{alSym("!="), alSym("h"), alSym("t0")},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("p"),
							alSym("ptr"),
							[]any{
								alSym("i64->ptr"),
								[]any{
									alSym("+"),
									alSym("cq"),
									[]any{alSym("shl"), []any{alSym("and"), alSym("h"), alSym("cm")}, 4},
								},
							},
						},
						[]any{alSym("id"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("p"), 0}},
						[]any{
							alSym("res"),
							alSym("i64"),
							[]any{alSym("sext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("p"), 8}},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("id"), 0},
						[]any{
							alSym("if"),
							[]any{alSym("<"), alSym("res"), 0},
							[]any{alSym("set!"), alSym("failed"), 1},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("n"),
										alSym("i64"),
										[]any{alSym("call"), "rt_acr_sys_epoll_pwait", alSym("epfd"), alSym("evbuf"), 64, 0, 0, 8},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym(">"), alSym("n"), 0},
									[]any{
										alSym("let-mv"),
										[]any{[]any{alSym("ready"), alSym("i64")}, []any{alSym("info"), alSym("i64")}},
										[]any{
											alSym("call"),
											"rt_acr_reactor_dispatch_locked",
											alSym("sb"),
											alSym("evbuf"),
											alSym("n"),
											alSym("wake"),
										},
										[]any{alSym("set!"), alSym("wake"), alSym("ready")},
										[]any{
											alSym("if"),
											[]any{alSym("!="), []any{alSym("and"), alSym("info"), 1}, 0},
											[]any{alSym("call-void"), "rt_acr_reactor_evfd_drain", alSym("sb")},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("and"), []any{alSym("<"), alSym("n"), 0}, []any{alSym("!="), alSym("n"), -4}},
										[]any{alSym("set!"), alSym("failed"), 1},
									},
								},
								[]any{alSym("set!"), alSym("arm"), 1},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("<"), alSym("id"), 0},
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym("<"), alSym("res"), 0},
									[]any{alSym("!="), alSym("res"), -2},
									[]any{alSym("!="), alSym("res"), -114},
								},
								[]any{alSym("set!"), alSym("failed"), 1},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("slot"),
											alSym("i64"),
											[]any{alSym("call"), "rt_acr_uring_cancel_slot", alSym("r"), alSym("id")},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("!="), alSym("slot"), 0},
										[]any{
											alSym("set!"),
											alSym("wake"),
											[]any{alSym("call"), "rt_acr_uring_cancel_done", alSym("slot"), 2, alSym("wake")},
										},
									},
								},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("w"),
										alSym("i64"),
										[]any{alSym("call"), "rt_acr_uring_find_locked", alSym("whd"), alSym("id")},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("w"), 0},
									[]any{
										alSym("if"),
										[]any{alSym("<"), alSym("res"), 0},
										[]any{alSym("set!"), alSym("failed"), 1},
										[]any{
											alSym("progn"),
											[]any{alSym("call-void"), "rt_acr_reactor_unlink_locked", alSym("whd"), alSym("w")},
											[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 48, alSym("res")},
											[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 0, alSym("wake")},
											[]any{alSym("set!"), alSym("wake"), alSym("w")},
										},
									},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("slot"),
												alSym("i64"),
												[]any{
													alSym("call"),
													"rt_acr_uring_cancel_slot",
													alSym("r"),
													[]any{alSym("xor"), alSym("id"), -1},
												},
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym("!="), alSym("slot"), 0},
											[]any{
												alSym("set!"),
												alSym("wake"),
												[]any{alSym("call"), "rt_acr_uring_cancel_done", alSym("slot"), 1, alSym("wake")},
											},
										},
									},
								},
							},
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
				[]any{alSym("i64->ptr"), alSym("ch")},
				0,
				[]any{alSym("trunc"), alSym("i32"), alSym("h")},
			},
		},
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("failed"), 0},
			[]any{
				alSym("progn"),
				[]any{
					alSym("if"),
					[]any{
						alSym("!="),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 32},
						0,
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("now"), alSym("i64"), []any{alSym("call"), "rt_acr_now_ns"}},
							[]any{
								alSym("sample"),
								alSym("i64"),
								[]any{alSym("if"), []any{alSym("<"), alSym("now"), 0}, 9223372036854775807, alSym("now")},
							},
						},
						[]any{
							alSym("while"),
							[]any{alSym("=="), 1, 1},
							[]any{
								alSym("let-mv"),
								[]any{[]any{alSym("deadline"), alSym("i64")}, []any{alSym("ready"), alSym("i64")}},
								[]any{
									alSym("call"),
									"rt_acr_reactor_expire_locked",
									alSym("sb"),
									alSym("sample"),
									alSym("wake"),
								},
								[]any{alSym("set!"), alSym("next"), alSym("deadline")},
								[]any{alSym("set!"), alSym("wake"), alSym("ready")},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("or"),
									[]any{alSym("=="), alSym("next"), 0},
									[]any{alSym(">"), alSym("next"), alSym("sample")},
								},
								[]any{alSym("break")},
							},
							[]any{alSym("call-void"), "rt_spin_unlock", alSym("sb")},
							[]any{alSym("call-void"), "rt_acr_reactor_wake_list", alSym("wake")},
							[]any{alSym("set!"), alSym("wake"), 0},
							[]any{alSym("call-void"), "rt_spin_lock", alSym("sb")},
						},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("tail"),
							alSym("i64"),
							[]any{
								alSym("zext"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("st")}, 0},
							},
						},
						[]any{
							alSym("head"),
							alSym("i64"),
							[]any{
								alSym("zext"),
								alSym("i64"),
								[]any{alSym("load-acq"), alSym("i32"), []any{alSym("i64->ptr"), alSym("sh")}, 0},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("head"), alSym("tail")},
						[]any{
							alSym("if"),
							[]any{
								alSym("<"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 160},
								0,
							},
							[]any{alSym("set!"), alSym("failed"), 1},
							[]any{
								alSym("let-mv"),
								[]any{
									[]any{alSym("count"), alSym("i64")},
									[]any{alSym("ready"), alSym("i64")},
									[]any{alSym("backlog"), alSym("i64")},
								},
								[]any{
									alSym("call"),
									"rt_acr_uring_stage_locked",
									alSym("sb"),
									alSym("r"),
									alSym("tail"),
									alSym("arm"),
									alSym("wake"),
								},
								[]any{alSym("set!"), alSym("submit"), alSym("count")},
								[]any{alSym("set!"), alSym("wake"), alSym("ready")},
								[]any{
									alSym("set!"),
									alSym("more"),
									[]any{
										alSym("if"),
										[]any{
											alSym("<"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 160},
											0,
										},
										1,
										alSym("backlog"),
									},
								},
								[]any{alSym("set!"), alSym("arm"), 0},
							},
						},
						[]any{
							alSym("progn"),
							[]any{
								alSym("set!"),
								alSym("submit"),
								[]any{alSym("and"), []any{alSym("-"), alSym("tail"), alSym("head")}, 4294967295},
							},
							[]any{alSym("set!"), alSym("more"), 1},
						},
					},
				},
			},
		},
		[]any{alSym("call-void"), "rt_spin_unlock", alSym("sb")},
		[]any{alSym("call-void"), "rt_acr_reactor_wake_list", alSym("wake")},
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("failed"), 0},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("flags"), alSym("i64"), 1},
					[]any{alSym("ap"), alSym("i64"), 0},
					[]any{alSym("alen"), alSym("i64"), 0},
					[]any{
						alSym("minc"),
						alSym("i64"),
						[]any{alSym("if"), []any{alSym("=="), alSym("more"), 0}, 1, 0},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("and"), []any{alSym("!="), alSym("minc"), 0}, []any{alSym("!="), alSym("next"), 0}},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("ns"),
								alSym("i64"),
								[]any{alSym("-"), alSym("next"), []any{alSym("call"), "rt_acr_now_ns"}},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("<="), alSym("ns"), 0},
							[]any{alSym("set!"), alSym("minc"), 0},
							[]any{
								alSym("progn"),
								[]any{
									alSym("store"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), alSym("ts")},
									0,
									[]any{alSym("sdiv"), alSym("ns"), 1000000000},
								},
								[]any{
									alSym("store"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), alSym("ts")},
									8,
									[]any{alSym("urem"), alSym("ns"), 1000000000},
								},
								[]any{alSym("set!"), alSym("flags"), 9},
								[]any{alSym("set!"), alSym("ap"), alSym("arg")},
								[]any{alSym("set!"), alSym("alen"), 24},
							},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("=="), alSym("minc"), 0},
						[]any{alSym("=="), alSym("submit"), 0},
						[]any{
							alSym("=="),
							[]any{
								alSym("and"),
								[]any{
									alSym("zext"),
									alSym("i64"),
									[]any{
										alSym("load-acq"),
										alSym("i32"),
										[]any{
											alSym("i64->ptr"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 168},
										},
										0,
									},
								},
								6,
							},
							0,
						},
					},
					[]any{alSym("continue")},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("rc"),
							alSym("i64"),
							[]any{
								alSym("call"),
								"rt_acr_sys_io_uring_enter",
								alSym("fd"),
								alSym("submit"),
								alSym("minc"),
								alSym("flags"),
								alSym("ap"),
								alSym("alen"),
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("or"), []any{alSym("=="), alSym("rc"), -11}, []any{alSym("=="), alSym("rc"), -16}},
						[]any{
							alSym("progn"),
							[]any{alSym("set!"), alSym("retries"), []any{alSym("+"), alSym("retries"), 1}},
							[]any{
								alSym("if"),
								[]any{alSym(">="), alSym("retries"), 64},
								[]any{alSym("set!"), alSym("failed"), 1},
								[]any{alSym("sys-void"), alSym("nanosleep"), alSym("retry_ts"), 0},
							},
						},
						[]any{
							alSym("progn"),
							[]any{alSym("set!"), alSym("retries"), 0},
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym("<"), alSym("rc"), 0},
									[]any{alSym("!="), alSym("rc"), -4},
									[]any{alSym("!="), alSym("rc"), -62},
								},
								[]any{alSym("set!"), alSym("failed"), 1},
							},
						},
					},
				},
			},
		},
	}}, []any{alSym("call-void"), "rt_acr_uring_fail", alSym("sb"), alSym("r")}, []any{alSym("tailcall"), "rt_acr_reactor_entry", alSym("sb")}}}}
}

// Return the optional ring backends: dedicated oneshot or worker-integrated multishot.
// Inline ring metadata: +168 SQ flags pointer, +176 bridge (0 new, 1 armed, 2 ready), +184 watch list,
// +192/+200/+208 ADD/MORE/forget counters, +216 retirement requested, +224 queue tail block,
// +232 enabled, +240 setup flags, +248 foreign forgets, +256 undrained cancels, +264 live kernel polls,
// +272 spin credit, +288/+296 cancel tickets taken/drained, +304 stalled-owner mark (drained ticket + 1),
// +312 close drain requested, +320..+376 and +4064..+4088 completion I/O (src/xa_acr_uring_pbuf.aln),
// +384 first queue block (229 entries, ending at +4064).
func xaAcrReactorUringRoutines() any {
	return xaAcrReactorConcat(
		[]any{
			xaAcrReactorUringSetupRoutines(),
			xaAcrReactorUringQueueRoutines(),
			xaAcrReactorUringSubmitRoutines(),
			xaAcrReactorUringWatchRoutines(),
			xaAcrReactorUringHarvestRoutines(),
			xaAcrReactorUringWaitRoutines(),
			xaAcrReactorUringRepollRoutines(),
			xaAcrReactorUringInlineRoutines(),
			xaAcrReactorUringTokenRoutines(),
			xaAcrReactorExpireRoutines(),
			xaAcrReactorUringStageRoutines(),
			xaAcrReactorUringEntryRoutines(),
		},
	)
}

// Return the close-release routines: a ring owner's multishot poll pins its socket until that owner runs the cancel.
func xaAcrReactorCloseRoutines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_uring_drain_locked",
			[]any{[]any{alSym("r"), alSym("i64")}, []any{alSym("tk"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("live"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 264},
					},
					[]any{
						alSym("left"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{
								alSym("=="),
								[]any{
									alSym("and"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 240},
									8192,
								},
								0,
							},
							0,
							[]any{
								alSym("+"),
								[]any{
									alSym("shr"),
									[]any{alSym("if"), []any{alSym("<"), alSym("live"), 0}, 0, alSym("live")},
									3,
								},
								4,
							},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym(">"), alSym("left"), 0},
						[]any{
							alSym("=="),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 312},
							0,
						},
					},
					[]any{alSym("ret"), 1},
				},
				[]any{
					alSym("while"),
					[]any{
						alSym("and"),
						[]any{alSym(">"), alSym("left"), 0},
						[]any{
							alSym("!="),
							[]any{alSym("and"), []any{alSym("call"), "rt_acr_uring_needs_enter", alSym("r")}, 4},
							0,
						},
					},
					[]any{alSym("call-void"), "rt_acr_uring_wait", alSym("r"), 0},
					[]any{alSym("set!"), alSym("left"), []any{alSym("-"), alSym("left"), 1}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("!="),
						[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 216},
						0,
					},
					[]any{alSym("ret"), 0},
				},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 312, 0},
				[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 296, alSym("tk")},
				[]any{alSym("ret"), 1},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_uring_close_sync",
			[]any{
				[]any{alSym("sp"), alSym("i64")},
				[]any{alSym("moved"), alSym("i64")},
				[]any{alSym("req"), alSym("i64")},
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
						alSym("n"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("moved"), 0},
							1,
							[]any{
								alSym("load-acq"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_reactor_nwshards"}},
								0,
							},
						},
					},
					[]any{alSym("i"), alSym("i64"), 0},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("i"), alSym("n")},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("sb"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("moved"), 0},
									alSym("sp"),
									[]any{alSym("+"), alSym("shs"), []any{alSym("shl"), alSym("i"), 7}},
								},
							},
							[]any{alSym("r"), alSym("i64"), 0},
							[]any{alSym("tk"), alSym("i64"), 0},
							[]any{alSym("own"), alSym("i64"), 0},
							[]any{alSym("bad"), alSym("i64"), 0},
						},
						[]any{alSym("call-void"), "rt_spin_lock", alSym("sb")},
						[]any{
							alSym("set!"),
							alSym("r"),
							[]any{
								alSym("if"),
								[]any{
									alSym("=="),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 64},
									0,
								},
								0,
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 48},
							},
						},
						[]any{
							alSym("set!"),
							alSym("bad"),
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym("!="), alSym("r"), 0},
									[]any{
										alSym("!="),
										[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 216},
										0,
									},
								},
								1,
								0,
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("=="), alSym("bad"), 0},
								[]any{alSym("!="), alSym("r"), 0},
								[]any{
									alSym("!="),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 232},
									0,
								},
							},
							[]any{
								alSym("progn"),
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{alSym("!="), alSym("req"), 0},
										[]any{
											alSym("!="),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 296},
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 288},
										},
									},
									[]any{
										alSym("progn"),
										[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 312, 1},
										[]any{
											alSym("set!"),
											alSym("tk"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 288},
										},
									},
								},
								[]any{alSym("set!"), alSym("own"), []any{alSym("call"), "rt_acr_uring_local_p", alSym("sb")}},
								[]any{
									alSym("if"),
									[]any{alSym("and"), []any{alSym("=="), alSym("own"), 0}, []any{alSym("!="), alSym("tk"), 0}},
									[]any{alSym("call-void"), "rt_acr_uring_kick", alSym("sb")},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{alSym("!="), alSym("own"), 0},
										[]any{
											alSym("or"),
											[]any{
												alSym("!="),
												[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 392},
												0,
											},
											[]any{
												alSym("!="),
												[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 312},
												0,
											},
										},
									},
									[]any{
										alSym("set!"),
										alSym("bad"),
										[]any{
											alSym("if"),
											[]any{
												alSym("=="),
												[]any{alSym("call"), "rt_acr_uring_submit_locked", alSym("sb"), alSym("r")},
												0,
											},
											1,
											0,
										},
									},
								},
							},
						},
						[]any{alSym("call-void"), "rt_spin_unlock", alSym("sb")},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("bad"), 0},
							[]any{alSym("call-void"), "rt_acr_uring_retire", alSym("sb")},
						},
						[]any{
							alSym("if"),
							[]any{alSym("and"), []any{alSym("!="), alSym("tk"), 0}, []any{alSym("=="), alSym("own"), 0}},
							[]any{alSym("call-void"), "rt_acr_uring_await_ack", alSym("sb"), alSym("r"), alSym("tk")},
						},
					},
					[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_uring_await_ack",
			[]any{
				[]any{alSym("sb"), alSym("i64")},
				[]any{alSym("r"), alSym("i64")},
				[]any{alSym("tk"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("ts"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 16}}},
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
						alSym("w"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("warr"), 0},
							0,
							[]any{
								alSym("+"),
								alSym("warr"),
								[]any{
									alSym("*"),
									[]any{
										alSym("-"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 64},
										1,
									},
									192,
								},
							},
						},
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
						alSym("wid"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("cw"), 0},
							-1,
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cw")}, 72},
						},
					},
					[]any{
						alSym("me"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("<"), alSym("wid"), 0},
								[]any{
									alSym(">="),
									alSym("wid"),
									[]any{
										alSym("load-acq"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_reactor_nwshards"}},
										0,
									},
								},
							},
							0,
							[]any{
								alSym("+"),
								[]any{
									alSym("load-acq"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_reactor_wshards"}},
									0,
								},
								[]any{alSym("shl"), alSym("wid"), 7},
							},
						},
					},
					[]any{alSym("i"), alSym("i64"), 0},
					[]any{alSym("t0"), alSym("i64"), 0},
					[]any{alSym("tp"), alSym("i64"), 0},
					[]any{alSym("tick"), alSym("i64"), -1},
					[]any{alSym("now"), alSym("i64"), 0},
					[]any{alSym("bad"), alSym("i64"), 0},
					[]any{alSym("done"), alSym("i64"), 0},
				},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ts")}, 0, 0},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ts")}, 8, 20000},
				[]any{
					alSym("while"),
					[]any{alSym("=="), alSym("done"), 0},
					[]any{
						alSym("if"),
						[]any{alSym(">="), alSym("i"), 64},
						[]any{
							alSym("progn"),
							[]any{alSym("set!"), alSym("now"), []any{alSym("call"), "rt_acr_now_ns"}},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("t0"), 0},
								[]any{alSym("set!"), alSym("t0"), alSym("now")},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym(">="), alSym("i"), 64},
							[]any{
								alSym("or"),
								[]any{alSym("=="), alSym("w"), 0},
								[]any{
									alSym("=="),
									[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 176},
									2,
								},
								[]any{
									alSym("!="),
									[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 144},
									alSym("tick"),
								},
							},
						},
						[]any{
							alSym("progn"),
							[]any{alSym("set!"), alSym("tp"), alSym("now")},
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("w"), 0},
								[]any{
									alSym("set!"),
									alSym("tick"),
									[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 144},
								},
							},
						},
					},
					[]any{alSym("call-void"), "rt_spin_lock", alSym("sb")},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("on"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{
										alSym("=="),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 48},
										alSym("r"),
									},
									1,
									0,
								},
							},
							[]any{
								alSym("ack"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("on"), 0},
									[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 296},
									0,
								},
							},
						},
						[]any{
							alSym("set!"),
							alSym("bad"),
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym("!="), alSym("on"), 0},
									[]any{
										alSym("!="),
										[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 216},
										0,
									},
								},
								1,
								0,
							},
						},
						[]any{
							alSym("set!"),
							alSym("done"),
							[]any{
								alSym("if"),
								[]any{
									alSym("or"),
									[]any{alSym("=="), alSym("on"), 0},
									[]any{alSym("!="), alSym("bad"), 0},
									[]any{alSym(">="), []any{alSym("-"), alSym("ack"), alSym("tk")}, 0},
									[]any{
										alSym("=="),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("r")}, 304},
										[]any{alSym("+"), alSym("ack"), 1},
									},
								},
								1,
								0,
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("=="), alSym("done"), 0},
								[]any{alSym("!="), alSym("t0"), 0},
								[]any{
									alSym("or"),
									[]any{alSym("<"), alSym("now"), alSym("t0")},
									[]any{alSym(">"), []any{alSym("-"), alSym("now"), alSym("t0")}, 1000000000},
									[]any{alSym(">"), []any{alSym("-"), alSym("now"), alSym("tp")}, 50000000},
								},
							},
							[]any{
								alSym("progn"),
								[]any{
									alSym("store"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), alSym("r")},
									304,
									[]any{alSym("+"), alSym("ack"), 1},
								},
								[]any{alSym("set!"), alSym("done"), 1},
							},
						},
					},
					[]any{alSym("call-void"), "rt_spin_unlock", alSym("sb")},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("bad"), 0},
						[]any{alSym("call-void"), "rt_acr_uring_retire", alSym("sb")},
					},
					[]any{
						alSym("if"),
						[]any{alSym("and"), []any{alSym("=="), alSym("done"), 0}, []any{alSym("!="), alSym("me"), 0}},
						[]any{alSym("call-void"), "rt_acr_uring_close_sync", alSym("me"), 0, 0},
					},
					[]any{
						alSym("if"),
						[]any{alSym("and"), []any{alSym("=="), alSym("done"), 0}, []any{alSym("<"), alSym("i"), 64}},
						[]any{alSym("spin-hint")},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym("=="), alSym("done"), 0},
							[]any{alSym(">="), alSym("i"), 64},
							[]any{alSym("=="), []any{alSym("and"), alSym("i"), 255}, 0},
						},
						[]any{alSym("call-void"), "rt_acr_uring_kick", alSym("sb")},
					},
					[]any{
						alSym("if"),
						[]any{alSym("and"), []any{alSym("=="), alSym("done"), 0}, []any{alSym(">="), alSym("i"), 64}},
						[]any{alSym("sys-void"), alSym("nanosleep"), alSym("ts"), 0},
					},
					[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
				},
			},
		},
	}
}

