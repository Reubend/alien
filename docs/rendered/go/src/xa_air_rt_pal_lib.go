// [Alien pure view (go) | 29 fns, 0 structs | 0 effectful]
package alien

// Alien semantics helpers used below
type AlSym string

func alSym(s string) AlSym { return AlSym(s) }

// Provide the C ABI version, lifecycle lock, error buffer, and slab cleanup.
// local
func xaAirRtPalLibLifecycleState() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_lib_abi_version",
			nil,
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{alSym("ret"), 1},
		},
		[]any{
			alSym("routine"),
			"rt_lib_lock_acquire",
			nil,
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("impl"),
				[]any{alSym("static"), []any{alSym("ret")}},
				[]any{
					alSym("portable"),
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("lp"),
								alSym("ptr"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_lib_lifecycle_lock"}},
							},
						},
						[]any{
							alSym("while"),
							[]any{alSym("=="), 1, 1},
							[]any{
								alSym("let-mv"),
								[]any{[]any{alSym("old"), alSym("i64")}, []any{alSym("ok"), alSym("b1")}},
								[]any{alSym("cas"), alSym("i64"), alSym("lp"), 0, 0, 1},
								[]any{alSym("if"), alSym("ok"), []any{alSym("break")}},
							},
							[]any{alSym("spin-hint")},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_lib_lock_release",
			nil,
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("impl"),
				[]any{alSym("static"), []any{alSym("ret")}},
				[]any{
					alSym("portable"),
					[]any{
						alSym("store-rel"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_lib_lifecycle_lock"}},
						0,
						0,
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_lib_set_init_err",
			[]any{[]any{alSym("src_i"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("impl"),
				[]any{alSym("static"), []any{alSym("ret")}},
				[]any{
					alSym("portable"),
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("dst"), alSym("i64"), []any{alSym("sym-addr"), "rt_lib_init_errbuf"}},
							[]any{alSym("i"), alSym("i64"), 0},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("src_i"), 0},
							[]any{
								alSym("while"),
								[]any{alSym("<"), alSym("i"), 255},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("b"),
											alSym("i8"),
											[]any{
												alSym("load"),
												alSym("i8"),
												[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("src_i"), alSym("i")}},
												0,
											},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("=="), []any{alSym("zext"), alSym("i64"), alSym("b")}, 0},
										[]any{alSym("break")},
									},
									[]any{
										alSym("store"),
										alSym("i8"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("dst"), alSym("i")}},
										0,
										alSym("b"),
									},
									[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
								},
							},
						},
						[]any{
							alSym("store"),
							alSym("i8"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("dst"), alSym("i")}},
							0,
							[]any{alSym("trunc"), alSym("i8"), 0},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_lib_free_perm_slabs",
			nil,
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("impl"),
				[]any{alSym("static"), []any{alSym("ret")}},
				[]any{
					alSym("portable"),
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("cur"),
								alSym("i64"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_perm_chunk_head"}},
									0,
								},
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
									[]any{
										alSym("sz"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 8},
									},
								},
								[]any{alSym("call-void"), "rt_pal_munmap_raw", alSym("cur"), alSym("sz")},
								[]any{alSym("set!"), alSym("cur"), alSym("nxt")},
							},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_perm_chunk_head"}},
							0,
							0,
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_perm_ptr"}},
							0,
							0,
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_perm_end"}},
							0,
							0,
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_lib_free_scratch",
			[]any{[]any{alSym("sc"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{alSym("if"), []any{alSym("=="), alSym("sc"), 0}, []any{alSym("ret")}},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("ns"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sc")}, 0},
					},
					[]any{
						alSym("nsz"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sc")}, 16},
					},
					[]any{
						alSym("os"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sc")}, 24},
					},
					[]any{
						alSym("oe"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sc")}, 32},
					},
					[]any{
						alSym("rb"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sc")}, 48},
					},
					[]any{
						alSym("rcap"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sc")}, 56},
					},
					[]any{
						alSym("nc"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("sc"), 2152}},
							0,
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("and"), []any{alSym("!="), alSym("ns"), 0}, []any{alSym(">"), alSym("nsz"), 0}},
					[]any{alSym("call-void"), "rt_pal_munmap_raw", alSym("ns"), alSym("nsz")},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("!="), alSym("os"), 0},
						[]any{alSym("u>"), alSym("oe"), alSym("os")},
					},
					[]any{
						alSym("call-void"),
						"rt_pal_munmap_raw",
						alSym("os"),
						[]any{alSym("-"), alSym("oe"), alSym("os")},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("and"), []any{alSym("!="), alSym("rb"), 0}, []any{alSym(">"), alSym("rcap"), 0}},
					[]any{
						alSym("call-void"),
						"rt_pal_munmap_raw",
						alSym("rb"),
						[]any{alSym("shl"), alSym("rcap"), 3},
					},
				},
				[]any{alSym("call-void"), "rt_w2p_poa_drop", []any{alSym("+"), alSym("sc"), 2672}},
				[]any{alSym("if"), []any{alSym("u>"), alSym("nc"), 64}, []any{alSym("set!"), alSym("nc"), 64}},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("ci"), alSym("i64"), 0}},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("ci"), alSym("nc")},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("slot"),
									alSym("i64"),
									[]any{alSym("+"), []any{alSym("+"), alSym("sc"), 2160}, []any{alSym("shl"), alSym("ci"), 3}},
								},
								[]any{
									alSym("ch"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("slot")}, 0},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("ch"), 0},
								[]any{
									alSym("progn"),
									[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("slot")}, 0, 0},
									[]any{alSym("call-void"), "rt_pal_munmap_raw", alSym("ch"), 16384},
								},
							},
						},
						[]any{alSym("set!"), alSym("ci"), []any{alSym("+"), alSym("ci"), 1}},
					},
				},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sc")}, 0, 0},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sc")}, 8, 0},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sc")}, 24, 0},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sc")}, 32, 0},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sc")}, 48, 0},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sc")}, 56, 0},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("sc"), 2136}},
					0,
					0,
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("sc"), 2144}},
					0,
					0,
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("sc"), 2152}},
					0,
					0,
				},
			},
		},
	}
}

// Release orphan messages and detach actors during lifecycle transitions.
// local
func xaAirRtPalLibMessagesAndActors() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_lib_release_msgs",
			[]any{[]any{alSym("head"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("impl"),
				[]any{alSym("static"), []any{alSym("ret")}},
				[]any{
					alSym("portable"),
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("cur"), alSym("i64"), alSym("head")},
							[]any{
								alSym("oh"),
								alSym("ptr"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_lib_orphan_msgs"}},
							},
						},
						[]any{
							alSym("while"),
							[]any{alSym("and"), []any{alSym("!="), alSym("cur"), 0}, []any{alSym("!="), alSym("cur"), 1}},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("nxt"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 0},
									},
									[]any{
										alSym("fl"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 16},
									},
									[]any{
										alSym("ab"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 8},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("!="), []any{alSym("and"), alSym("fl"), 3746994889972252672}, 0},
									[]any{
										alSym("let"),
										[]any{[]any{alSym("done"), alSym("i64"), 0}},
										[]any{
											alSym("while"),
											[]any{alSym("=="), alSym("done"), 0},
											[]any{
												alSym("let"),
												[]any{[]any{alSym("old"), alSym("i64"), []any{alSym("load-acq"), alSym("i64"), alSym("oh"), 0}}},
												[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 0, alSym("old")},
												[]any{
													alSym("let-mv"),
													[]any{[]any{alSym("o2"), alSym("i64")}, []any{alSym("ok"), alSym("b1")}},
													[]any{alSym("cas"), alSym("i64"), alSym("oh"), 0, alSym("old"), alSym("cur")},
													[]any{alSym("if"), alSym("ok"), []any{alSym("set!"), alSym("done"), 1}},
												},
											},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym(">"), alSym("ab"), 0},
										[]any{alSym("call-void"), "rt_pal_munmap_raw", alSym("cur"), alSym("ab")},
									},
								},
								[]any{alSym("set!"), alSym("cur"), alSym("nxt")},
							},
						},
					},
					[]any{alSym("ret")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_lib_drain_orphans",
			nil,
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("impl"),
				[]any{alSym("static"), []any{alSym("ret")}},
				[]any{
					alSym("portable"),
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("oh"),
								alSym("ptr"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_lib_orphan_msgs"}},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), []any{alSym("load-acq"), alSym("i64"), alSym("oh"), 0}, 0},
							[]any{alSym("ret")},
						},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("cur"), alSym("i64"), []any{alSym("xchg"), alSym("i64"), alSym("oh"), 0, 0}}},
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
									[]any{alSym("call-void"), "rt_w2p_msg_free", alSym("cur")},
									[]any{alSym("set!"), alSym("cur"), alSym("nxt")},
								},
							},
						},
					},
					[]any{alSym("ret")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_lib_free_orphans_raw",
			nil,
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("impl"),
				[]any{alSym("static"), []any{alSym("ret")}},
				[]any{
					alSym("portable"),
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("cur"),
								alSym("i64"),
								[]any{
									alSym("xchg"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_lib_orphan_msgs"}},
									0,
									0,
								},
							},
							[]any{
								alSym("nsz"),
								alSym("i64"),
								[]any{alSym("if"), []any{alSym("=="), []any{alSym("arch-id")}, 1}, 16384, 4096},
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
									[]any{
										alSym("ab"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 8},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym(">="), alSym("ab"), alSym("nsz")},
									[]any{alSym("call-void"), "rt_pal_munmap_raw", alSym("cur"), alSym("ab")},
								},
								[]any{alSym("set!"), alSym("cur"), alSym("nxt")},
							},
						},
					},
					[]any{alSym("ret")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_lib_actor_detach",
			[]any{[]any{alSym("act"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("impl"),
				[]any{alSym("static"), []any{alSym("ret")}},
				[]any{
					alSym("portable"),
					[]any{alSym("if"), []any{alSym("=="), alSym("act"), 0}, []any{alSym("ret")}},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("ap"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("act")}},
							[]any{
								alSym("lid"),
								alSym("i64"),
								[]any{alSym("and"), []any{alSym("load"), alSym("i64"), alSym("ap"), 0}, 4294967295},
							},
							[]any{
								alSym("alp"),
								alSym("ptr"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_actor_lock"}},
							},
							[]any{
								alSym("slot"),
								alSym("ptr"),
								[]any{
									alSym("i64->ptr"),
									[]any{
										alSym("+"),
										[]any{alSym("sym-addr"), "rt_actor_buckets"},
										[]any{alSym("shl"), []any{alSym("and"), alSym("lid"), 1023}, 3},
									},
								},
							},
							[]any{alSym("mlp"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("+"), alSym("act"), 48}}},
						},
						[]any{
							alSym("while"),
							[]any{alSym("!="), []any{alSym("xchg"), alSym("i64"), alSym("alp"), 0, 1}, 0},
							[]any{alSym("spin-hint")},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{alSym("cur"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("slot"), 0}},
								[]any{alSym("prev"), alSym("i64"), 0},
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
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 8},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("cur"), alSym("act")},
										[]any{
											alSym("progn"),
											[]any{
												alSym("if"),
												[]any{alSym("=="), alSym("prev"), 0},
												[]any{alSym("store-rel"), alSym("i64"), alSym("slot"), 0, alSym("nxt")},
												[]any{
													alSym("store-rel"),
													alSym("i64"),
													[]any{alSym("i64->ptr"), alSym("prev")},
													8,
													alSym("nxt"),
												},
											},
											[]any{alSym("break")},
										},
									},
									[]any{alSym("set!"), alSym("prev"), alSym("cur")},
									[]any{alSym("set!"), alSym("cur"), alSym("nxt")},
								},
							},
						},
						[]any{alSym("store-rel"), alSym("i64"), alSym("alp"), 0, 0},
						[]any{
							alSym("while"),
							[]any{alSym("!="), []any{alSym("xchg"), alSym("i64"), alSym("mlp"), 0, 1}, 0},
							[]any{alSym("spin-hint")},
						},
						[]any{alSym("store-rel"), alSym("i64"), alSym("ap"), 40, 0},
						[]any{alSym("store-rel"), alSym("i64"), alSym("mlp"), 0, 0},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("stash"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("ap"), 24}}},
							[]any{alSym("store"), alSym("i64"), alSym("ap"), 24, 0},
							[]any{alSym("call-void"), "rt_lib_release_msgs", alSym("stash")},
						},
						[]any{
							alSym("call-void"),
							"rt_lib_release_msgs",
							[]any{alSym("xchg"), alSym("i64"), alSym("ap"), 16, 1},
						},
					},
					[]any{alSym("ret")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_lib_actor_detach_nopar",
			[]any{[]any{alSym("act"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{alSym("ret")},
		},
	}
}

// Allocate, initialize, and destroy library thread contexts.
// local
func xaAirRtPalLibThreadContexts() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_lib_tc_free",
			[]any{[]any{alSym("tc"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{alSym("if"), []any{alSym("=="), alSym("tc"), 0}, []any{alSym("ret")}},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("eb_tab"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 73736}},
							0,
						},
					},
					[]any{
						alSym("eb_cap"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 73744}},
							0,
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("!="), alSym("eb_tab"), 0},
						[]any{alSym(">"), alSym("eb_cap"), 0},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("ei"), alSym("i64"), 0}},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("ei"), alSym("eb_cap")},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("est"),
										alSym("i64"),
										[]any{
											alSym("and"),
											[]any{
												alSym("load"),
												alSym("i64"),
												[]any{
													alSym("i64->ptr"),
													[]any{alSym("+"), alSym("eb_tab"), []any{alSym("shl"), alSym("ei"), 6}},
												},
												0,
											},
											255,
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("or"), []any{alSym("=="), alSym("est"), 1}, []any{alSym("=="), alSym("est"), 3}},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("_rc"),
												alSym("i64"),
												[]any{alSym("call"), "rt_lib_eb_revoke_slot", alSym("tc"), alSym("ei"), 1, 1},
											},
										},
										[]any{alSym("progn")},
									},
								},
							},
							[]any{alSym("set!"), alSym("ei"), []any{alSym("+"), alSym("ei"), 1}},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("_mu"),
									alSym("i64"),
									[]any{
										alSym("call"),
										"rt_pal_munmap_raw",
										alSym("eb_tab"),
										[]any{alSym("shl"), alSym("eb_cap"), 6},
									},
								},
							},
							[]any{alSym("progn")},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), alSym("eb_tab"), 0},
						[]any{
							alSym("!="),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 73728}},
								0,
							},
							0,
						},
					},
					[]any{
						alSym("progn"),
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 73728}},
							0,
							0,
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 73736}},
							0,
							0,
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 73744}},
							0,
							0,
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 73752}},
							0,
							0,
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
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 73696}},
							0,
						},
						0,
					},
					[]any{
						alSym("!="),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 73704}},
							0,
						},
						0,
					},
				},
				[]any{
					alSym("progn"),
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 73696}},
						0,
						0,
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 73704}},
						0,
						0,
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("hi"), alSym("i64"), 0}},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("hi"), 62},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("sb"),
										alSym("i64"),
										[]any{alSym("+"), []any{alSym("+"), alSym("tc"), 72704}, []any{alSym("shl"), alSym("hi"), 4}},
									},
								},
								[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 0, 7},
								[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 8, 0},
							},
							[]any{alSym("set!"), alSym("hi"), []any{alSym("+"), alSym("hi"), 1}},
						},
					},
				},
			},
			[]any{
				alSym("if"),
				[]any{
					alSym("!="),
					[]any{
						alSym("load"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 70048}},
						0,
					},
					0,
				},
				[]any{
					alSym("progn"),
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 70048}},
						0,
						0,
					},
					[]any{alSym("call-void"), "rt_lib_err_active_add", -1},
				},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("act"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 264}},
							0,
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("!="), alSym("act"), 0},
						[]any{
							alSym("!="),
							[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("act")}, 40},
							0,
						},
					},
					[]any{alSym("call-void"), "rt_lib_actor_detach", alSym("act")},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 264}},
					0,
					0,
				},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("cur"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 70064}},
							0,
						},
					},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 70064}},
					0,
					0,
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 74224}},
					0,
					0,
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
								alSym("sz"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 8},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("sz"), 1},
							[]any{
								alSym("progn"),
								[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 16, 0},
								[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 24, 0},
								[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 32, 0},
							},
							[]any{
								alSym("if"),
								[]any{alSym("u>="), alSym("sz"), 4096},
								[]any{alSym("call-void"), "rt_pal_munmap_raw", alSym("cur"), alSym("sz")},
							},
						},
						[]any{alSym("set!"), alSym("cur"), alSym("nxt")},
					},
				},
			},
			[]any{alSym("call-void"), "rt_w2p_sbin_release_all_tc", alSym("tc"), 1},
			[]any{alSym("call-void"), "rt_w1s_fut_weak_release_all", alSym("tc"), 1},
			[]any{
				alSym("call-void"),
				"rt_lib_free_scratch",
				[]any{
					alSym("load"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69640}},
					0,
				},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("rb"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 120}},
							0,
						},
					},
					[]any{
						alSym("rcap"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 136}},
							0,
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("and"), []any{alSym("!="), alSym("rb"), 0}, []any{alSym(">"), alSym("rcap"), 0}},
					[]any{
						alSym("call-void"),
						"rt_pal_munmap_raw",
						alSym("rb"),
						[]any{alSym("shl"), alSym("rcap"), 3},
					},
				},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("os"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 40}},
							0,
						},
					},
					[]any{
						alSym("oe"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 48}},
							0,
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("!="), alSym("os"), 0},
						[]any{alSym("u>"), alSym("oe"), alSym("os")},
					},
					[]any{
						alSym("call-void"),
						"rt_pal_munmap_raw",
						alSym("os"),
						[]any{alSym("-"), alSym("oe"), alSym("os")},
					},
				},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("as"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 64}},
							0,
						},
					},
					[]any{
						alSym("ae"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 72}},
							0,
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("!="), alSym("as"), 0},
						[]any{alSym("u>"), alSym("ae"), alSym("as")},
					},
					[]any{
						alSym("call-void"),
						"rt_pal_munmap_raw",
						alSym("as"),
						[]any{alSym("-"), alSym("ae"), alSym("as")},
					},
				},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("ns"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 16}},
							0,
						},
					},
					[]any{
						alSym("ne"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 24}},
							0,
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("!="), alSym("ns"), 0},
						[]any{alSym("u>"), alSym("ne"), alSym("ns")},
					},
					[]any{
						alSym("call-void"),
						"rt_pal_munmap_raw",
						alSym("ns"),
						[]any{alSym("-"), alSym("ne"), alSym("ns")},
					},
				},
			},
			[]any{alSym("call-void"), "rt_pal_munmap_raw", alSym("tc"), 131072},
		},
		[]any{
			alSym("routine"),
			"rt_lib_tc_destroy",
			[]any{[]any{alSym("tc"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("impl"),
				[]any{alSym("static"), []any{alSym("ret")}},
				[]any{
					alSym("portable"),
					[]any{alSym("if"), []any{alSym("=="), alSym("tc"), 0}, []any{alSym("ret")}},
					[]any{alSym("call-void"), "rt_lib_tc_free", alSym("tc")},
					[]any{alSym("call-void"), "rt_lib_lock_acquire"},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("cp"),
								alSym("ptr"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_lib_tc_count"}},
							},
							[]any{alSym("c"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("cp"), 0}},
						},
						[]any{
							alSym("if"),
							[]any{alSym(">"), alSym("c"), 0},
							[]any{alSym("store"), alSym("i64"), alSym("cp"), 0, []any{alSym("-"), alSym("c"), 1}},
						},
					},
					[]any{alSym("call-void"), "rt_lib_lock_release"},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_lib_alloc_tc_raw",
			[]any{[]any{alSym("non_main"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("slim"), alSym("i64"), []any{alSym("call"), "rt_pal_stack_limit_raw"}}},
				[]any{alSym("if"), []any{alSym("=="), alSym("slim"), -1}, []any{alSym("ret"), 0}},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("tc"), alSym("i64"), []any{alSym("call"), "rt_pal_mmap_anon_raw", 131072}}},
					[]any{
						alSym("if"),
						[]any{alSym("or"), []any{alSym("<="), alSym("tc"), 0}, []any{alSym("u>"), alSym("tc"), -4096}},
						[]any{alSym("ret"), 0},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("nur"), alSym("i64"), []any{alSym("call"), "rt_pal_mmap_anon_raw", 4194304}}},
						[]any{
							alSym("if"),
							[]any{alSym("or"), []any{alSym("<="), alSym("nur"), 0}, []any{alSym("u>"), alSym("nur"), -4096}},
							[]any{
								alSym("progn"),
								[]any{alSym("call-void"), "rt_pal_munmap_raw", alSym("tc"), 131072},
								[]any{alSym("ret"), 0},
							},
						},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tc")}, 0, alSym("tc")},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 16}},
							0,
							alSym("nur"),
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 24}},
							0,
							[]any{alSym("+"), alSym("nur"), 4194304},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 32}},
							0,
							4194304,
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 80}},
							0,
							4194304,
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 272}},
							0,
							alSym("non_main"),
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 320}},
							0,
							3,
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 504}},
							0,
							alSym("slim"),
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 70016}},
							0,
							alSym("nur"),
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 70024}},
							0,
							[]any{alSym("+"), alSym("nur"), 4194304},
						},
						[]any{alSym("ret"), alSym("tc")},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_init_main_tc",
			[]any{
				[]any{alSym("argc"), alSym("i64")},
				[]any{alSym("argv"), alSym("i64")},
				[]any{alSym("nursery_bytes"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("nur"),
						alSym("i64"),
						[]any{alSym("call"), "rt_pal_mmap_anon_raw", alSym("nursery_bytes")},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("or"), []any{alSym("<="), alSym("nur"), 0}, []any{alSym("u>"), alSym("nur"), -4096}},
					[]any{alSym("call-void"), "rt_pal_exit", 1},
				},
				[]any{
					alSym("store-rel"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_semi_size"}},
					0,
					alSym("nursery_bytes"),
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("end"), alSym("i64"), []any{alSym("+"), alSym("nur"), alSym("nursery_bytes")}}},
					[]any{alSym("tc-store"), alSym("nursery-start"), alSym("nur")},
					[]any{alSym("tc-store"), alSym("nursery-end"), alSym("end")},
					[]any{alSym("tc-store"), alSym("nursery-size"), alSym("nursery_bytes")},
					[]any{alSym("tc-store"), alSym("semi-size"), alSym("nursery_bytes")},
					[]any{alSym("tc-store"), alSym("ffi-saved-hp"), alSym("nur")},
					[]any{alSym("tc-store"), alSym("ffi-saved-hl"), alSym("end")},
					[]any{alSym("hp-set"), alSym("nur")},
					[]any{alSym("hl-set"), alSym("end")},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_cli_argc"}},
					0,
					alSym("argc"),
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_cli_argv"}},
					0,
					alSym("argv"),
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_hash_seed"}},
					0,
					-7046029254386353131,
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("tab"), alSym("i64"), []any{alSym("call"), "rt_pal_mmap_anon_raw", 135168}}},
					[]any{
						alSym("if"),
						[]any{alSym("or"), []any{alSym("<="), alSym("tab"), 0}, []any{alSym("u>"), alSym("tab"), -4096}},
						[]any{alSym("call-void"), "rt_pal_exit", 1},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_sym_buckets"}},
						0,
						alSym("tab"),
					},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_val_empty_str"}},
					0,
					[]any{alSym("+"), []any{alSym("sym-addr"), "rt_str_empty"}, 2},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("tv"),
							alSym("val"),
							[]any{
								alSym("call"),
								"rt_intern_buf",
								[]any{
									alSym("+"),
									[]any{alSym("-"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_sym_t"}}, 2},
									16,
								},
								1,
							},
						},
					},
					[]any{
						alSym("store"),
						alSym("val"),
						[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_val_t"}},
						0,
						alSym("tv"),
					},
				},
				[]any{alSym("tc-store"), alSym("ffi-saved-hp"), []any{alSym("hp-get")}},
				[]any{alSym("tc-store"), alSym("ffi-saved-hl"), []any{alSym("hl-get")}},
				[]any{alSym("tc-store"), alSym("ffi-tramp-prev"), 1},
			},
		},
	}
}

// Initialize shared globals and roll back partial library initialization.
// local
func xaAirRtPalLibInitAndRollback() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_lib_init_globals_on_tc",
			nil,
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("store"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_hash_seed"}},
				0,
				-7046029254386353131,
			},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("tab"), alSym("i64"), []any{alSym("call"), "rt_pal_mmap_anon_raw", 135168}}},
				[]any{
					alSym("if"),
					[]any{alSym("or"), []any{alSym("<="), alSym("tab"), 0}, []any{alSym("u>"), alSym("tab"), -4096}},
					[]any{alSym("progn"), []any{alSym("call-void"), "rt_gc_oom"}, []any{alSym("ret")}},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_sym_buckets"}},
					0,
					alSym("tab"),
				},
			},
			[]any{
				alSym("store"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_val_empty_str"}},
				0,
				[]any{alSym("+"), []any{alSym("sym-addr"), "rt_str_empty"}, 2},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("tv"),
						alSym("val"),
						[]any{
							alSym("call"),
							"rt_intern_buf",
							[]any{
								alSym("+"),
								[]any{alSym("-"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_sym_t"}}, 2},
								16,
							},
							1,
						},
					},
				},
				[]any{
					alSym("store"),
					alSym("val"),
					[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_val_t"}},
					0,
					alSym("tv"),
				},
			},
			[]any{alSym("call-void"), "xa_init_program"},
			[]any{alSym("call-void"), "rt_freeze_const_globals"},
		},
		[]any{
			alSym("routine"),
			"rt_lib_release_globals",
			nil,
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("impl"),
				[]any{alSym("static"), []any{alSym("ret")}},
				[]any{
					alSym("portable"),
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("sb"),
								alSym("i64"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_sym_buckets"}},
									0,
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("sb"), 0},
							[]any{
								alSym("progn"),
								[]any{
									alSym("store"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_sym_buckets"}},
									0,
									0,
								},
								[]any{alSym("call-void"), "rt_pal_munmap_raw", alSym("sb"), 135168},
							},
						},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_ffi_state_root"}},
						0,
						7,
					},
					[]any{
						alSym("store-rel"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_const_frozen"}},
						0,
						0,
					},
					[]any{alSym("call-void"), "rt_lib_free_orphans_raw"},
					[]any{alSym("call-void"), "rt_lib_free_perm_slabs"},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("_dr"), alSym("i64"), []any{alSym("call"), "rt_w1s_slab_pool_op", 2, 0, 0}}},
						[]any{alSym("call-void"), "rt_pal_futex_table_destroy"},
					},
					[]any{alSym("ret")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_lib_init_rollback",
			[]any{[]any{alSym("itc"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("impl"),
				[]any{alSym("static"), []any{alSym("ret"), -1}},
				[]any{alSym("acr-lib"), []any{alSym("tailcall"), "rt_acr_lib_init_rollback", alSym("itc")}},
				[]any{
					alSym("portable"),
					[]any{
						alSym("let"),
						[]any{[]any{alSym("src"), alSym("i64"), []any{alSym("call"), "rt_lib_stop_threads"}}},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("itc"), 0},
							[]any{alSym("call-void"), "rt_lib_tc_free", alSym("itc")},
						},
						[]any{alSym("if"), []any{alSym("!="), alSym("src"), 0}, []any{alSym("ret"), -3}},
						[]any{alSym("call-void"), "rt_lib_release_globals"},
						[]any{alSym("ret"), -1},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_lib_do_init",
			nil,
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("impl"),
				[]any{alSym("static"), []any{alSym("ret"), -1}},
				[]any{
					alSym("portable"),
					[]any{alSym("call-void"), "rt_pal_init_fsgsbase"},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("frc"), alSym("i64"), []any{alSym("call"), "rt_pal_futex_table_init"}}},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("frc"), 0},
							[]any{
								alSym("progn"),
								[]any{
									alSym("call-void"),
									"rt_lib_set_init_err",
									[]any{
										alSym("+"),
										[]any{alSym("-"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_lib_init_fail"}}, 2},
										16,
									},
								},
								[]any{alSym("ret"), -1},
							},
						},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("itc"), alSym("i64"), []any{alSym("call"), "rt_lib_alloc_tc_raw", 1}}},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("itc"), 0},
							[]any{
								alSym("progn"),
								[]any{alSym("call-void"), "rt_pal_futex_table_destroy"},
								[]any{
									alSym("call-void"),
									"rt_lib_set_init_err",
									[]any{
										alSym("+"),
										[]any{alSym("-"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_lib_init_fail"}}, 2},
										16,
									},
								},
								[]any{alSym("ret"), -4},
							},
						},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("irc"), alSym("i64"), []any{alSym("call"), "rt_lib_run_init_on_tc", alSym("itc")}}},
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("irc"), 0},
								[]any{
									alSym("progn"),
									[]any{
										alSym("if"),
										[]any{
											alSym("!="),
											[]any{
												alSym("zext"),
												alSym("i64"),
												[]any{
													alSym("load"),
													alSym("i8"),
													[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("itc"), 65536}},
													0,
												},
											},
											0,
										},
										[]any{alSym("call-void"), "rt_lib_set_init_err", []any{alSym("+"), alSym("itc"), 65536}},
										[]any{
											alSym("call-void"),
											"rt_lib_set_init_err",
											[]any{
												alSym("+"),
												[]any{alSym("-"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_lib_init_fail"}}, 2},
												16,
											},
										},
									},
									[]any{
										alSym("let*"),
										[]any{
											[]any{alSym("rb"), alSym("i64"), []any{alSym("call"), "rt_lib_init_rollback", alSym("itc")}},
											[]any{alSym("eb"), alSym("i64"), []any{alSym("sym-addr"), "rt_lib_init_errbuf"}},
										},
										[]any{
											alSym("if"),
											[]any{
												alSym("and"),
												[]any{alSym("=="), alSym("rb"), -1},
												[]any{
													alSym("=="),
													[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("eb")}, 0},
													8534075464491299923,
												},
												[]any{
													alSym("=="),
													[]any{
														alSym("zext"),
														alSym("i64"),
														[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("eb")}, 8},
													},
													1818653285,
												},
											},
											[]any{alSym("ret"), -4},
										},
										[]any{alSym("ret"), alSym("rb")},
									},
								},
							},
						},
						[]any{alSym("call-void"), "rt_lib_tc_free", alSym("itc")},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("krc"),
								alSym("i64"),
								[]any{
									alSym("sext"),
									alSym("i64"),
									[]any{
										alSym("trunc"),
										alSym("i32"),
										[]any{
											alSym("call-ext-raw"),
											"pthread_key_create",
											0,
											[]any{alSym("sym-addr"), "rt_lib_tc_key"},
											[]any{alSym("sym-addr"), "rt_lib_tc_destroy"},
										},
									},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("krc"), 0},
							[]any{
								alSym("progn"),
								[]any{
									alSym("call-void"),
									"rt_lib_set_init_err",
									[]any{
										alSym("+"),
										[]any{alSym("-"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_lib_init_fail"}}, 2},
										16,
									},
								},
								[]any{alSym("ret"), []any{alSym("call"), "rt_lib_init_rollback", 0}},
							},
						},
					},
					[]any{alSym("ret"), 0},
				},
			},
		},
	}
}

// Serialize initialization and attach caller threads to the library runtime.
// local
func xaAirRtPalLibInitAndAttach() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_lib_ensure_init",
			nil,
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("impl"),
				[]any{alSym("static"), []any{alSym("ret"), -1}},
				[]any{
					alSym("portable"),
					[]any{
						alSym("let"),
						[]any{[]any{alSym("spins"), alSym("i64"), 0}},
						[]any{
							alSym("while"),
							[]any{alSym("=="), 1, 1},
							[]any{alSym("call-void"), "rt_lib_lock_acquire"},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("st"),
										alSym("i64"),
										[]any{
											alSym("load-acq"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_lib_init_state"}},
											0,
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("st"), 1},
									[]any{alSym("progn"), []any{alSym("call-void"), "rt_lib_lock_release"}, []any{alSym("ret"), 0}},
								},
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("st"), 0},
									[]any{
										alSym("progn"),
										[]any{
											alSym("store"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_lib_init_owner"}},
											0,
											[]any{alSym("call-ext-raw"), "pthread_self", 0},
										},
										[]any{
											alSym("store-rel"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_lib_init_state"}},
											0,
											2,
										},
										[]any{alSym("call-void"), "rt_lib_lock_release"},
										[]any{
											alSym("let"),
											[]any{[]any{alSym("rc"), alSym("i64"), []any{alSym("call"), "rt_lib_do_init"}}},
											[]any{alSym("call-void"), "rt_lib_lock_acquire"},
											[]any{
												alSym("store"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_lib_init_owner"}},
												0,
												0,
											},
											[]any{
												alSym("if"),
												[]any{alSym("=="), alSym("rc"), 0},
												[]any{
													alSym("progn"),
													[]any{
														alSym("store-rel"),
														alSym("i64"),
														[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_const_frozen"}},
														0,
														1,
													},
													[]any{
														alSym("store-rel"),
														alSym("i64"),
														[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_multicore_active"}},
														0,
														1,
													},
													[]any{
														alSym("store"),
														alSym("i8"),
														[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_lib_init_errbuf"}},
														0,
														[]any{alSym("trunc"), alSym("i8"), 0},
													},
													[]any{
														alSym("store-rel"),
														alSym("i64"),
														[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_lib_init_state"}},
														0,
														1,
													},
												},
												[]any{
													alSym("store-rel"),
													alSym("i64"),
													[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_lib_init_state"}},
													0,
													[]any{alSym("if"), []any{alSym("=="), alSym("rc"), -4}, 0, alSym("rc")},
												},
											},
											[]any{alSym("call-void"), "rt_lib_lock_release"},
											[]any{alSym("ret"), []any{alSym("if"), []any{alSym("=="), alSym("rc"), 0}, 0, -1}},
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("st"), 2},
									[]any{
										alSym("progn"),
										[]any{
											alSym("if"),
											[]any{
												alSym("=="),
												[]any{
													alSym("load"),
													alSym("i64"),
													[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_lib_init_owner"}},
													0,
												},
												[]any{alSym("call-ext-raw"), "pthread_self", 0},
											},
											[]any{
												alSym("progn"),
												[]any{
													alSym("call-void"),
													"rt_lib_set_init_err",
													[]any{
														alSym("+"),
														[]any{alSym("-"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_lib_init_reent"}}, 2},
														16,
													},
												},
												[]any{alSym("call-void"), "rt_lib_lock_release"},
												[]any{alSym("ret"), -1},
											},
										},
										[]any{alSym("call-void"), "rt_lib_lock_release"},
										[]any{
											alSym("if"),
											[]any{alSym("<"), alSym("spins"), 64},
											[]any{alSym("spin-hint")},
											[]any{alSym("call-void"), "rt_pal_sched_yield_raw"},
										},
										[]any{alSym("set!"), alSym("spins"), []any{alSym("+"), alSym("spins"), 1}},
										[]any{alSym("continue")},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("or"), []any{alSym("=="), alSym("st"), -2}, []any{alSym("=="), alSym("st"), 3}},
									[]any{
										alSym("call-void"),
										"rt_lib_set_init_err",
										[]any{
											alSym("+"),
											[]any{alSym("-"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_lib_shutdown_msg"}}, 2},
											16,
										},
									},
								},
								[]any{alSym("call-void"), "rt_lib_lock_release"},
								[]any{alSym("ret"), -1},
							},
						},
						[]any{alSym("ret"), -1},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_lib_init",
			nil,
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{alSym("tailcall"), "rt_lib_ensure_init"},
		},
		[]any{
			alSym("routine"),
			"rt_lib_attach_tc_slow",
			nil,
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("impl"),
				[]any{alSym("static"), []any{alSym("ret"), 0}},
				[]any{
					alSym("portable"),
					[]any{
						alSym("if"),
						[]any{alSym("!="), []any{alSym("call"), "rt_lib_ensure_init"}, 0},
						[]any{alSym("ret"), 0},
					},
					[]any{alSym("call-void"), "rt_lib_lock_acquire"},
					[]any{
						alSym("if"),
						[]any{
							alSym("!="),
							[]any{
								alSym("load-acq"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_lib_init_state"}},
								0,
							},
							1,
						},
						[]any{
							alSym("progn"),
							[]any{
								alSym("call-void"),
								"rt_lib_set_init_err",
								[]any{
									alSym("+"),
									[]any{alSym("-"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_lib_stopping_msg"}}, 2},
									16,
								},
							},
							[]any{alSym("call-void"), "rt_lib_lock_release"},
							[]any{alSym("ret"), 0},
						},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("key"),
								alSym("i64"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_lib_tc_key"}},
									0,
								},
							},
							[]any{
								alSym("tc0"),
								alSym("i64"),
								[]any{alSym("call-ext-raw"), "pthread_getspecific", 0, alSym("key")},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("tc0"), 0},
							[]any{
								alSym("progn"),
								[]any{alSym("call-void"), "rt_lib_lock_release"},
								[]any{alSym("ret"), alSym("tc0")},
							},
						},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("tc"), alSym("i64"), []any{alSym("call"), "rt_lib_alloc_tc_raw", 1}}},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("tc"), 0},
								[]any{
									alSym("progn"),
									[]any{
										alSym("call-void"),
										"rt_lib_set_init_err",
										[]any{
											alSym("+"),
											[]any{alSym("-"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_lib_attach_fail"}}, 2},
											16,
										},
									},
									[]any{alSym("call-void"), "rt_lib_lock_release"},
									[]any{alSym("ret"), 0},
								},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("src"),
										alSym("i64"),
										[]any{
											alSym("sext"),
											alSym("i64"),
											[]any{
												alSym("trunc"),
												alSym("i32"),
												[]any{alSym("call-ext-raw"), "pthread_setspecific", 0, alSym("key"), alSym("tc")},
											},
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("src"), 0},
									[]any{
										alSym("progn"),
										[]any{alSym("call-void"), "rt_lib_tc_free", alSym("tc")},
										[]any{
											alSym("call-void"),
											"rt_lib_set_init_err",
											[]any{
												alSym("+"),
												[]any{alSym("-"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_lib_attach_fail"}}, 2},
												16,
											},
										},
										[]any{alSym("call-void"), "rt_lib_lock_release"},
										[]any{alSym("ret"), 0},
									},
								},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("cp"),
										alSym("ptr"),
										[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_lib_tc_count"}},
									},
								},
								[]any{
									alSym("store"),
									alSym("i64"),
									alSym("cp"),
									0,
									[]any{alSym("+"), []any{alSym("load"), alSym("i64"), alSym("cp"), 0}, 1},
								},
							},
							[]any{alSym("call-void"), "rt_lib_lock_release"},
							[]any{alSym("ret"), alSym("tc")},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_lib_attach_tc",
			nil,
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("impl"),
				[]any{alSym("static"), []any{alSym("ret"), 0}},
				[]any{
					alSym("portable"),
					[]any{
						alSym("if"),
						[]any{
							alSym("=="),
							[]any{
								alSym("load-acq"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_lib_init_state"}},
								0,
							},
							1,
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("key"),
									alSym("i64"),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_lib_tc_key"}},
										0,
									},
								},
								[]any{
									alSym("tc"),
									alSym("i64"),
									[]any{alSym("call-ext-raw"), "pthread_getspecific", 0, alSym("key")},
								},
							},
							[]any{alSym("if"), []any{alSym("!="), alSym("tc"), 0}, []any{alSym("ret"), alSym("tc")}},
						},
					},
					[]any{alSym("tailcall"), "rt_lib_attach_tc_slow"},
				},
			},
		},
	}
}

// Detach thread contexts and maintain thread stop bookkeeping.
// local
func xaAirRtPalLibDetachAndStopCheck() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_lib_thread_detach",
			nil,
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("impl"),
				[]any{alSym("static"), []any{alSym("ret"), 0}},
				[]any{
					alSym("portable"),
					[]any{alSym("call-void"), "rt_lib_lock_acquire"},
					[]any{
						alSym("if"),
						[]any{
							alSym("!="),
							[]any{
								alSym("load-acq"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_lib_init_state"}},
								0,
							},
							1,
						},
						[]any{alSym("progn"), []any{alSym("call-void"), "rt_lib_lock_release"}, []any{alSym("ret"), 0}},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("key"),
								alSym("i64"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_lib_tc_key"}},
									0,
								},
							},
							[]any{
								alSym("tc"),
								alSym("i64"),
								[]any{alSym("call-ext-raw"), "pthread_getspecific", 0, alSym("key")},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("tc"), 0},
							[]any{alSym("progn"), []any{alSym("call-void"), "rt_lib_lock_release"}, []any{alSym("ret"), 0}},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{
									alSym("!="),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 70040}},
										0,
									},
									0,
								},
								[]any{
									alSym("!="),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 70072}},
										0,
									},
									0,
								},
								[]any{
									alSym("!="),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 73696}},
										0,
									},
									0,
								},
								[]any{
									alSym("!="),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 73704}},
										0,
									},
									0,
								},
								[]any{
									alSym("!="),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 73752}},
										0,
									},
									0,
								},
							},
							[]any{alSym("progn"), []any{alSym("call-void"), "rt_lib_lock_release"}, []any{alSym("ret"), -1}},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("rc"),
									alSym("i64"),
									[]any{
										alSym("sext"),
										alSym("i64"),
										[]any{
											alSym("trunc"),
											alSym("i32"),
											[]any{alSym("call-ext-raw"), "pthread_setspecific", 0, alSym("key"), 0},
										},
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("rc"), 0},
								[]any{alSym("progn"), []any{alSym("call-void"), "rt_lib_lock_release"}, []any{alSym("ret"), -1}},
							},
						},
						[]any{alSym("call-void"), "rt_lib_lock_release"},
						[]any{alSym("call-void"), "rt_lib_tc_free", alSym("tc")},
						[]any{alSym("call-void"), "rt_lib_lock_acquire"},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("cp"),
									alSym("ptr"),
									[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_lib_tc_count"}},
								},
								[]any{alSym("c"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("cp"), 0}},
							},
							[]any{
								alSym("if"),
								[]any{alSym(">"), alSym("c"), 0},
								[]any{alSym("store"), alSym("i64"), alSym("cp"), 0, []any{alSym("-"), alSym("c"), 1}},
							},
						},
						[]any{alSym("call-void"), "rt_lib_lock_release"},
						[]any{alSym("ret"), 0},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_pal_sched_yield_raw",
			nil,
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("impl"),
				[]any{alSym("apple"), []any{alSym("call-ext-raw-void"), "sched_yield", 0}},
				[]any{alSym("portable"), []any{alSym("sys-void"), alSym("sched_yield")}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_lib_thr_key_set",
			[]any{[]any{alSym("tc"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("impl"),
				[]any{alSym("static"), []any{alSym("ret")}},
				[]any{
					alSym("linux"),
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 70072}},
						0,
						1,
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("=="),
							[]any{
								alSym("load-acq"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_lib_init_state"}},
								0,
							},
							1,
						},
						[]any{
							alSym("call-ext-raw-void"),
							"pthread_setspecific",
							0,
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_lib_tc_key"}},
								0,
							},
							alSym("tc"),
						},
					},
					[]any{alSym("ret")},
				},
				[]any{alSym("portable"), []any{alSym("ret")}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_lib_thr_key_clear",
			[]any{[]any{alSym("tc"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("impl"),
				[]any{alSym("static"), []any{alSym("ret")}},
				[]any{
					alSym("linux"),
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("st"),
								alSym("i64"),
								[]any{
									alSym("load-acq"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_lib_init_state"}},
									0,
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("or"), []any{alSym("=="), alSym("st"), 1}, []any{alSym("=="), alSym("st"), 3}},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("key"),
										alSym("i64"),
										[]any{
											alSym("load"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_lib_tc_key"}},
											0,
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("=="),
										[]any{alSym("call-ext-raw"), "pthread_getspecific", 0, alSym("key")},
										alSym("tc"),
									},
									[]any{alSym("call-ext-raw-void"), "pthread_setspecific", 0, alSym("key"), 0},
								},
							},
						},
					},
					[]any{alSym("ret")},
				},
				[]any{alSym("portable"), []any{alSym("ret")}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_lib_stop_check",
			nil,
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("impl"),
				[]any{alSym("static"), []any{alSym("ret")}},
				[]any{
					alSym("linux"),
					[]any{
						alSym("if"),
						[]any{
							alSym("!="),
							[]any{
								alSym("load-acq"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_lib_stopping"}},
								0,
							},
							0,
						},
						[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_lib_stopping_msg"}},
					},
					[]any{alSym("ret")},
				},
				[]any{
					alSym("apple"),
					[]any{
						alSym("if"),
						[]any{
							alSym("!="),
							[]any{
								alSym("load-acq"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_lib_stopping"}},
								0,
							},
							0,
						},
						[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_lib_stopping_msg"}},
					},
					[]any{alSym("ret")},
				},
				[]any{
					alSym("android"),
					[]any{
						alSym("if"),
						[]any{
							alSym("!="),
							[]any{
								alSym("load-acq"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_lib_stopping"}},
								0,
							},
							0,
						},
						[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_lib_stopping_msg"}},
					},
					[]any{alSym("ret")},
				},
				[]any{alSym("portable"), []any{alSym("ret")}},
			},
		},
	}
}

// Wake actors and evict pending handshakes during shutdown.
// local
func xaAirRtPalLibWakeAndEvict() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_lib_wake_actors",
			nil,
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("impl"),
				[]any{alSym("static"), []any{alSym("ret")}},
				[]any{
					alSym("linux"),
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("alp"), alSym("i64"), []any{alSym("sym-addr"), "rt_actor_lock"}},
							[]any{alSym("bkts"), alSym("i64"), []any{alSym("sym-addr"), "rt_actor_buckets"}},
							[]any{alSym("b"), alSym("i64"), 0},
						},
						[]any{
							alSym("while"),
							[]any{
								alSym("!="),
								[]any{alSym("xchg"), alSym("i64"), []any{alSym("i64->ptr"), alSym("alp")}, 0, 1},
								0,
							},
							[]any{alSym("spin-hint")},
						},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("b"), 1024},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("cur"),
										alSym("i64"),
										[]any{
											alSym("load-acq"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("bkts"), []any{alSym("shl"), alSym("b"), 3}}},
											0,
										},
									},
								},
								[]any{
									alSym("while"),
									[]any{alSym("!="), alSym("cur"), 0},
									[]any{alSym("xadd"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 32, 2},
									[]any{
										alSym("sys-void"),
										alSym("futex"),
										[]any{alSym("+"), alSym("cur"), 32},
										129,
										2147483647,
										0,
										0,
										0,
									},
									[]any{
										alSym("set!"),
										alSym("cur"),
										[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 8},
									},
								},
							},
							[]any{alSym("set!"), alSym("b"), []any{alSym("+"), alSym("b"), 1}},
						},
						[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("alp")}, 0, 0},
					},
					[]any{alSym("ret")},
				},
				[]any{
					alSym("android"),
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("alp"), alSym("i64"), []any{alSym("sym-addr"), "rt_actor_lock"}},
							[]any{alSym("bkts"), alSym("i64"), []any{alSym("sym-addr"), "rt_actor_buckets"}},
							[]any{alSym("b"), alSym("i64"), 0},
						},
						[]any{
							alSym("while"),
							[]any{
								alSym("!="),
								[]any{alSym("xchg"), alSym("i64"), []any{alSym("i64->ptr"), alSym("alp")}, 0, 1},
								0,
							},
							[]any{alSym("spin-hint")},
						},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("b"), 1024},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("cur"),
										alSym("i64"),
										[]any{
											alSym("load-acq"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("bkts"), []any{alSym("shl"), alSym("b"), 3}}},
											0,
										},
									},
								},
								[]any{
									alSym("while"),
									[]any{alSym("!="), alSym("cur"), 0},
									[]any{alSym("xadd"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 32, 2},
									[]any{
										alSym("sys-void"),
										alSym("futex"),
										[]any{alSym("+"), alSym("cur"), 32},
										129,
										2147483647,
										0,
										0,
										0,
									},
									[]any{
										alSym("set!"),
										alSym("cur"),
										[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 8},
									},
								},
							},
							[]any{alSym("set!"), alSym("b"), []any{alSym("+"), alSym("b"), 1}},
						},
						[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("alp")}, 0, 0},
					},
					[]any{alSym("ret")},
				},
				[]any{
					alSym("apple"),
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("alp"), alSym("i64"), []any{alSym("sym-addr"), "rt_actor_lock"}},
							[]any{alSym("bkts"), alSym("i64"), []any{alSym("sym-addr"), "rt_actor_buckets"}},
							[]any{alSym("b"), alSym("i64"), 0},
						},
						[]any{
							alSym("while"),
							[]any{
								alSym("!="),
								[]any{alSym("xchg"), alSym("i64"), []any{alSym("i64->ptr"), alSym("alp")}, 0, 1},
								0,
							},
							[]any{alSym("spin-hint")},
						},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("b"), 1024},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("cur"),
										alSym("i64"),
										[]any{
											alSym("load-acq"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("bkts"), []any{alSym("shl"), alSym("b"), 3}}},
											0,
										},
									},
								},
								[]any{
									alSym("while"),
									[]any{alSym("!="), alSym("cur"), 0},
									[]any{alSym("xadd"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 32, 2},
									[]any{alSym("call-void"), "rt_pal_futex_wake", []any{alSym("+"), alSym("cur"), 32}, 2147483647},
									[]any{
										alSym("set!"),
										alSym("cur"),
										[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 8},
									},
								},
							},
							[]any{alSym("set!"), alSym("b"), []any{alSym("+"), alSym("b"), 1}},
						},
						[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("alp")}, 0, 0},
					},
					[]any{alSym("ret")},
				},
				[]any{alSym("portable"), []any{alSym("ret")}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_lib_evict_handshakes",
			nil,
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("impl"),
				[]any{alSym("static"), []any{alSym("ret")}},
				[]any{
					alSym("linux"),
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("slots"), alSym("i64"), []any{alSym("sym-addr"), "rt_hs_slots"}},
							[]any{alSym("e_bit"), alSym("i64"), []any{alSym("shl"), 1, 40}},
							[]any{alSym("i"), alSym("i64"), 0},
						},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("i"), 32},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("sp"),
										alSym("i64"),
										[]any{alSym("+"), alSym("slots"), []any{alSym("shl"), alSym("i"), 3}},
									},
									[]any{
										alSym("cur"),
										alSym("i64"),
										[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sp")}, 0},
									},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{alSym("!="), alSym("cur"), 0},
										[]any{alSym("u<"), alSym("cur"), alSym("e_bit")},
									},
									[]any{
										alSym("let-mv"),
										[]any{[]any{alSym("old"), alSym("i64")}, []any{alSym("ok"), alSym("b1")}},
										[]any{
											alSym("cas"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), alSym("sp")},
											0,
											alSym("cur"),
											[]any{alSym("or"), alSym("cur"), alSym("e_bit")},
										},
										[]any{
											alSym("if"),
											alSym("ok"),
											[]any{
												alSym("progn"),
												[]any{alSym("sys-void"), alSym("shutdown"), []any{alSym("-"), alSym("cur"), 1}, 2},
												[]any{
													alSym("store-rel"),
													alSym("i64"),
													[]any{alSym("i64->ptr"), alSym("sp")},
													0,
													[]any{alSym("or"), alSym("cur"), []any{alSym("shl"), 1, 41}},
												},
											},
										},
									},
								},
							},
							[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
						},
					},
					[]any{alSym("ret")},
				},
				[]any{
					alSym("android"),
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("slots"), alSym("i64"), []any{alSym("sym-addr"), "rt_hs_slots"}},
							[]any{alSym("e_bit"), alSym("i64"), []any{alSym("shl"), 1, 40}},
							[]any{alSym("i"), alSym("i64"), 0},
						},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("i"), 32},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("sp"),
										alSym("i64"),
										[]any{alSym("+"), alSym("slots"), []any{alSym("shl"), alSym("i"), 3}},
									},
									[]any{
										alSym("cur"),
										alSym("i64"),
										[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sp")}, 0},
									},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{alSym("!="), alSym("cur"), 0},
										[]any{alSym("u<"), alSym("cur"), alSym("e_bit")},
									},
									[]any{
										alSym("let-mv"),
										[]any{[]any{alSym("old"), alSym("i64")}, []any{alSym("ok"), alSym("b1")}},
										[]any{
											alSym("cas"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), alSym("sp")},
											0,
											alSym("cur"),
											[]any{alSym("or"), alSym("cur"), alSym("e_bit")},
										},
										[]any{
											alSym("if"),
											alSym("ok"),
											[]any{
												alSym("progn"),
												[]any{alSym("sys-void"), alSym("shutdown"), []any{alSym("-"), alSym("cur"), 1}, 2},
												[]any{
													alSym("store-rel"),
													alSym("i64"),
													[]any{alSym("i64->ptr"), alSym("sp")},
													0,
													[]any{alSym("or"), alSym("cur"), []any{alSym("shl"), 1, 41}},
												},
											},
										},
									},
								},
							},
							[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
						},
					},
					[]any{alSym("ret")},
				},
				[]any{
					alSym("apple"),
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("slots"), alSym("i64"), []any{alSym("sym-addr"), "rt_hs_slots"}},
							[]any{alSym("e_bit"), alSym("i64"), []any{alSym("shl"), 1, 40}},
							[]any{alSym("i"), alSym("i64"), 0},
						},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("i"), 32},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("sp"),
										alSym("i64"),
										[]any{alSym("+"), alSym("slots"), []any{alSym("shl"), alSym("i"), 3}},
									},
									[]any{
										alSym("cur"),
										alSym("i64"),
										[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sp")}, 0},
									},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{alSym("!="), alSym("cur"), 0},
										[]any{alSym("u<"), alSym("cur"), alSym("e_bit")},
									},
									[]any{
										alSym("let-mv"),
										[]any{[]any{alSym("old"), alSym("i64")}, []any{alSym("ok"), alSym("b1")}},
										[]any{
											alSym("cas"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), alSym("sp")},
											0,
											alSym("cur"),
											[]any{alSym("or"), alSym("cur"), alSym("e_bit")},
										},
										[]any{
											alSym("if"),
											alSym("ok"),
											[]any{
												alSym("progn"),
												[]any{alSym("sys-void"), alSym("shutdown"), []any{alSym("-"), alSym("cur"), 1}, 2},
												[]any{
													alSym("store-rel"),
													alSym("i64"),
													[]any{alSym("i64->ptr"), alSym("sp")},
													0,
													[]any{alSym("or"), alSym("cur"), []any{alSym("shl"), 1, 41}},
												},
											},
										},
									},
								},
							},
							[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
						},
					},
					[]any{alSym("ret")},
				},
				[]any{alSym("portable"), []any{alSym("ret")}},
			},
		},
	}
}

// Reap actors and release message slab and transfer block storage.
// local
func xaAirRtPalLibReapAndFree() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_lib_reap_all",
			nil,
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("impl"),
				[]any{alSym("static"), []any{alSym("ret")}},
				[]any{
					alSym("linux"),
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("lk"),
								alSym("ptr"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_dead_thr_lock"}},
							},
							[]any{
								alSym("hd"),
								alSym("ptr"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_dead_thr_head"}},
							},
						},
						[]any{
							alSym("while"),
							[]any{alSym("!="), []any{alSym("xchg"), alSym("i64"), alSym("lk"), 0, 1}, 0},
							[]any{alSym("spin-hint")},
						},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("cur"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("hd"), 0}}},
							[]any{alSym("store"), alSym("i64"), alSym("hd"), 0, 0},
							[]any{alSym("store-rel"), alSym("i64"), alSym("lk"), 0, 0},
							[]any{
								alSym("while"),
								[]any{alSym("!="), alSym("cur"), 0},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("nxt"),
											alSym("i64"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 32},
										},
										[]any{
											alSym("sb"),
											alSym("i64"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 0},
										},
										[]any{
											alSym("ssz"),
											alSym("i64"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 8},
										},
										[]any{
											alSym("tc"),
											alSym("i64"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 16},
										},
										[]any{
											alSym("h"),
											alSym("i64"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 24},
										},
									},
									[]any{alSym("call-void"), "rt_pal_thread_join", alSym("h")},
									[]any{
										alSym("if"),
										[]any{alSym("!="), alSym("tc"), 0},
										[]any{alSym("call-void"), "rt_lib_tc_free", alSym("tc")},
									},
									[]any{
										alSym("if"),
										[]any{alSym("and"), []any{alSym("!="), alSym("sb"), 0}, []any{alSym(">"), alSym("ssz"), 0}},
										[]any{alSym("call-void"), "rt_pal_munmap_raw", alSym("sb"), alSym("ssz")},
									},
									[]any{alSym("set!"), alSym("cur"), alSym("nxt")},
								},
							},
						},
					},
					[]any{alSym("ret")},
				},
				[]any{
					alSym("apple"),
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("lk"),
								alSym("ptr"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_dead_thr_lock"}},
							},
							[]any{
								alSym("hd"),
								alSym("ptr"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_dead_thr_head"}},
							},
						},
						[]any{
							alSym("while"),
							[]any{alSym("!="), []any{alSym("xchg"), alSym("i64"), alSym("lk"), 0, 1}, 0},
							[]any{alSym("spin-hint")},
						},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("cur"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("hd"), 0}}},
							[]any{alSym("store"), alSym("i64"), alSym("hd"), 0, 0},
							[]any{alSym("store-rel"), alSym("i64"), alSym("lk"), 0, 0},
							[]any{
								alSym("while"),
								[]any{alSym("!="), alSym("cur"), 0},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("nxt"),
											alSym("i64"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 32},
										},
										[]any{
											alSym("sb"),
											alSym("i64"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 0},
										},
										[]any{
											alSym("ssz"),
											alSym("i64"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 8},
										},
										[]any{
											alSym("tc"),
											alSym("i64"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 16},
										},
										[]any{
											alSym("h"),
											alSym("i64"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 24},
										},
									},
									[]any{alSym("call-void"), "rt_pal_thread_join", alSym("h")},
									[]any{
										alSym("if"),
										[]any{alSym("and"), []any{alSym(">="), alSym("h"), 0}, []any{alSym("!="), alSym("tc"), 0}},
										[]any{
											alSym("while"),
											[]any{
												alSym("=="),
												[]any{
													alSym("load-acq"),
													alSym("i64"),
													[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 192}},
													0,
												},
												0,
											},
											[]any{alSym("call-void"), "rt_pal_sched_yield_raw"},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("!="), alSym("tc"), 0},
										[]any{alSym("call-void"), "rt_lib_tc_free", alSym("tc")},
									},
									[]any{
										alSym("if"),
										[]any{alSym("and"), []any{alSym("!="), alSym("sb"), 0}, []any{alSym(">"), alSym("ssz"), 0}},
										[]any{alSym("call-void"), "rt_pal_munmap_raw", alSym("sb"), alSym("ssz")},
									},
									[]any{alSym("set!"), alSym("cur"), alSym("nxt")},
								},
							},
						},
					},
					[]any{alSym("ret")},
				},
				[]any{
					alSym("android"),
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("lk"),
								alSym("ptr"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_dead_thr_lock"}},
							},
							[]any{
								alSym("hd"),
								alSym("ptr"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_dead_thr_head"}},
							},
						},
						[]any{
							alSym("while"),
							[]any{alSym("!="), []any{alSym("xchg"), alSym("i64"), alSym("lk"), 0, 1}, 0},
							[]any{alSym("spin-hint")},
						},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("cur"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("hd"), 0}}},
							[]any{alSym("store"), alSym("i64"), alSym("hd"), 0, 0},
							[]any{alSym("store-rel"), alSym("i64"), alSym("lk"), 0, 0},
							[]any{
								alSym("while"),
								[]any{alSym("!="), alSym("cur"), 0},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("nxt"),
											alSym("i64"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 32},
										},
										[]any{
											alSym("sb"),
											alSym("i64"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 0},
										},
										[]any{
											alSym("ssz"),
											alSym("i64"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 8},
										},
										[]any{
											alSym("tc"),
											alSym("i64"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 16},
										},
										[]any{
											alSym("h"),
											alSym("i64"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 24},
										},
									},
									[]any{alSym("call-void"), "rt_pal_thread_join", alSym("h")},
									[]any{
										alSym("if"),
										[]any{alSym("and"), []any{alSym(">="), alSym("h"), 0}, []any{alSym("!="), alSym("tc"), 0}},
										[]any{
											alSym("while"),
											[]any{
												alSym("=="),
												[]any{
													alSym("load-acq"),
													alSym("i64"),
													[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 192}},
													0,
												},
												0,
											},
											[]any{alSym("call-void"), "rt_pal_sched_yield_raw"},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("!="), alSym("tc"), 0},
										[]any{alSym("call-void"), "rt_lib_tc_free", alSym("tc")},
									},
									[]any{
										alSym("if"),
										[]any{alSym("and"), []any{alSym("!="), alSym("sb"), 0}, []any{alSym(">"), alSym("ssz"), 0}},
										[]any{alSym("call-void"), "rt_pal_munmap_raw", alSym("sb"), alSym("ssz")},
									},
									[]any{alSym("set!"), alSym("cur"), alSym("nxt")},
								},
							},
						},
					},
					[]any{alSym("ret")},
				},
				[]any{alSym("portable"), []any{alSym("ret")}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_lib_free_msg_slabs",
			nil,
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("hd"), alSym("i64"), []any{alSym("sym-addr"), "rt_msg_slab_head"}},
					[]any{
						alSym("nsz"),
						alSym("i64"),
						[]any{alSym("if"), []any{alSym("=="), []any{alSym("arch-id")}, 1}, 16384, 4096},
					},
					[]any{alSym("cur"), alSym("i64"), 0},
				},
				[]any{
					alSym("set!"),
					alSym("cur"),
					[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("hd")}, 0},
				},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("hd")}, 0, 0},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_msg_slab_cnt"}},
					0,
					0,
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
						[]any{alSym("call-void"), "rt_pal_munmap_raw", alSym("cur"), alSym("nsz")},
						[]any{alSym("set!"), alSym("cur"), alSym("nxt")},
					},
				},
				[]any{alSym("ret")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_lib_free_xf_blks",
			nil,
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("cls"), alSym("i64"), 0}},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("cls"), 5},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("hd"),
								alSym("i64"),
								[]any{
									alSym("+"),
									[]any{alSym("sym-addr"), "rt_xf_blk_head"},
									[]any{alSym("shl"), alSym("cls"), 3},
								},
							},
							[]any{
								alSym("bytes"),
								alSym("i64"),
								[]any{alSym("shl"), 65536, []any{alSym("shl"), alSym("cls"), 1}},
							},
							[]any{
								alSym("cur"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("hd")}, 0},
							},
						},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("hd")}, 0, 0},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{
								alSym("i64->ptr"),
								[]any{
									alSym("+"),
									[]any{alSym("sym-addr"), "rt_xf_blk_cnt"},
									[]any{alSym("shl"), alSym("cls"), 3},
								},
							},
							0,
							0,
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
								[]any{alSym("call-void"), "rt_pal_munmap_raw", alSym("cur"), alSym("bytes")},
								[]any{alSym("set!"), alSym("cur"), alSym("nxt")},
							},
						},
					},
					[]any{alSym("set!"), alSym("cls"), []any{alSym("+"), alSym("cls"), 1}},
				},
				[]any{alSym("ret")},
			},
		},
	}
}

// Stop and drain library pool workers before teardown.
// local
func xaAirRtPalLibStopPool() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_lib_stop_pool",
			nil,
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("impl"),
				[]any{alSym("static"), []any{alSym("ret")}},
				[]any{
					alSym("linux"),
					[]any{
						alSym("if"),
						[]any{
							alSym("!="),
							[]any{
								alSym("load-acq"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_pool_inited"}},
								0,
							},
							0,
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("nw"),
									alSym("i64"),
									[]any{
										alSym("load-acq"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_pool_nworkers"}},
										0,
									},
								},
								[]any{alSym("tab"), alSym("i64"), []any{alSym("sym-addr"), "rt_lib_pool_thr"}},
								[]any{alSym("i"), alSym("i64"), 0},
							},
							[]any{
								alSym("store-rel"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_pool_stop"}},
								0,
								1,
							},
							[]any{
								alSym("xadd"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_pool_wake_seq"}},
								0,
								1,
							},
							[]any{
								alSym("sys-void"),
								alSym("futex"),
								[]any{alSym("sym-addr"), "rt_pool_wake_seq"},
								129,
								2147483647,
								0,
								0,
								0,
							},
							[]any{alSym("if"), []any{alSym(">"), alSym("nw"), 8}, []any{alSym("set!"), alSym("nw"), 8}},
							[]any{
								alSym("while"),
								[]any{alSym("<"), alSym("i"), alSym("nw")},
								[]any{
									alSym("let*"),
									[]any{
										[]any{
											alSym("ep"),
											alSym("i64"),
											[]any{alSym("+"), alSym("tab"), []any{alSym("shl"), alSym("i"), 4}},
										},
										[]any{
											alSym("h"),
											alSym("i64"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ep")}, 0},
										},
										[]any{
											alSym("tc"),
											alSym("i64"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ep")}, 8},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("!="), alSym("h"), 0},
										[]any{
											alSym("progn"),
											[]any{alSym("call-void"), "rt_pal_thread_join", alSym("h")},
											[]any{alSym("call-void"), "rt_lib_tc_free", alSym("tc")},
											[]any{alSym("call-void"), "rt_pal_munmap_raw", []any{alSym("-"), alSym("tc"), 2097152}, 2097152},
										},
									},
									[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ep")}, 0, 0},
									[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ep")}, 8, 0},
								},
								[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
							},
							[]any{
								alSym("store-rel"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_pool_nworkers"}},
								0,
								0,
							},
							[]any{
								alSym("store-rel"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_pool_inited"}},
								0,
								0,
							},
							[]any{
								alSym("store-rel"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_pool_stop"}},
								0,
								0,
							},
						},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("sc"),
								alSym("i64"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_pool_l0_scratch"}},
									0,
								},
							},
						},
						[]any{alSym("call-void"), "rt_lib_free_scratch", alSym("sc")},
						[]any{
							alSym("store-rel"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_pool_l0_scratch"}},
							0,
							0,
						},
					},
					[]any{alSym("call-void"), "rt_lib_free_msg_slabs"},
					[]any{alSym("call-void"), "rt_lib_free_xf_blks"},
					[]any{alSym("ret")},
				},
				[]any{
					alSym("apple"),
					[]any{
						alSym("if"),
						[]any{
							alSym("!="),
							[]any{
								alSym("load-acq"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_pool_inited"}},
								0,
							},
							0,
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("nw"),
									alSym("i64"),
									[]any{
										alSym("load-acq"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_pool_nworkers"}},
										0,
									},
								},
								[]any{alSym("tab"), alSym("i64"), []any{alSym("sym-addr"), "rt_lib_pool_thr"}},
								[]any{alSym("i"), alSym("i64"), 0},
							},
							[]any{
								alSym("store-rel"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_pool_stop"}},
								0,
								1,
							},
							[]any{
								alSym("xadd"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_pool_wake_seq"}},
								0,
								1,
							},
							[]any{
								alSym("call-void"),
								"rt_pal_futex_wake",
								[]any{alSym("sym-addr"), "rt_pool_wake_seq"},
								2147483647,
							},
							[]any{alSym("if"), []any{alSym(">"), alSym("nw"), 8}, []any{alSym("set!"), alSym("nw"), 8}},
							[]any{
								alSym("while"),
								[]any{alSym("<"), alSym("i"), alSym("nw")},
								[]any{
									alSym("let*"),
									[]any{
										[]any{
											alSym("ep"),
											alSym("i64"),
											[]any{alSym("+"), alSym("tab"), []any{alSym("shl"), alSym("i"), 4}},
										},
										[]any{
											alSym("h"),
											alSym("i64"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ep")}, 0},
										},
										[]any{
											alSym("tc"),
											alSym("i64"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ep")}, 8},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("!="), alSym("h"), 0},
										[]any{
											alSym("progn"),
											[]any{alSym("call-void"), "rt_pal_thread_join", alSym("h")},
											[]any{alSym("call-void"), "rt_lib_tc_free", alSym("tc")},
											[]any{alSym("call-void"), "rt_pal_munmap_raw", []any{alSym("-"), alSym("tc"), 2097152}, 2097152},
										},
									},
									[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ep")}, 0, 0},
									[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ep")}, 8, 0},
								},
								[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
							},
							[]any{
								alSym("store-rel"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_pool_nworkers"}},
								0,
								0,
							},
							[]any{
								alSym("store-rel"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_pool_inited"}},
								0,
								0,
							},
							[]any{
								alSym("store-rel"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_pool_stop"}},
								0,
								0,
							},
						},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("sc"),
								alSym("i64"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_pool_l0_scratch"}},
									0,
								},
							},
						},
						[]any{alSym("call-void"), "rt_lib_free_scratch", alSym("sc")},
						[]any{
							alSym("store-rel"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_pool_l0_scratch"}},
							0,
							0,
						},
					},
					[]any{alSym("call-void"), "rt_lib_free_msg_slabs"},
					[]any{alSym("call-void"), "rt_lib_free_xf_blks"},
					[]any{alSym("ret")},
				},
				[]any{
					alSym("android"),
					[]any{
						alSym("if"),
						[]any{
							alSym("!="),
							[]any{
								alSym("load-acq"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_pool_inited"}},
								0,
							},
							0,
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("nw"),
									alSym("i64"),
									[]any{
										alSym("load-acq"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_pool_nworkers"}},
										0,
									},
								},
								[]any{alSym("tab"), alSym("i64"), []any{alSym("sym-addr"), "rt_lib_pool_thr"}},
								[]any{alSym("i"), alSym("i64"), 0},
							},
							[]any{
								alSym("store-rel"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_pool_stop"}},
								0,
								1,
							},
							[]any{
								alSym("xadd"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_pool_wake_seq"}},
								0,
								1,
							},
							[]any{
								alSym("sys-void"),
								alSym("futex"),
								[]any{alSym("sym-addr"), "rt_pool_wake_seq"},
								129,
								2147483647,
								0,
								0,
								0,
							},
							[]any{alSym("if"), []any{alSym(">"), alSym("nw"), 8}, []any{alSym("set!"), alSym("nw"), 8}},
							[]any{
								alSym("while"),
								[]any{alSym("<"), alSym("i"), alSym("nw")},
								[]any{
									alSym("let*"),
									[]any{
										[]any{
											alSym("ep"),
											alSym("i64"),
											[]any{alSym("+"), alSym("tab"), []any{alSym("shl"), alSym("i"), 4}},
										},
										[]any{
											alSym("h"),
											alSym("i64"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ep")}, 0},
										},
										[]any{
											alSym("tc"),
											alSym("i64"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ep")}, 8},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("!="), alSym("h"), 0},
										[]any{
											alSym("progn"),
											[]any{alSym("call-void"), "rt_pal_thread_join", alSym("h")},
											[]any{alSym("call-void"), "rt_lib_tc_free", alSym("tc")},
											[]any{alSym("call-void"), "rt_pal_munmap_raw", []any{alSym("-"), alSym("tc"), 2097152}, 2097152},
										},
									},
									[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ep")}, 0, 0},
									[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ep")}, 8, 0},
								},
								[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
							},
							[]any{
								alSym("store-rel"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_pool_nworkers"}},
								0,
								0,
							},
							[]any{
								alSym("store-rel"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_pool_inited"}},
								0,
								0,
							},
							[]any{
								alSym("store-rel"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_pool_stop"}},
								0,
								0,
							},
						},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("sc"),
								alSym("i64"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_pool_l0_scratch"}},
									0,
								},
							},
						},
						[]any{alSym("call-void"), "rt_lib_free_scratch", alSym("sc")},
						[]any{
							alSym("store-rel"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_pool_l0_scratch"}},
							0,
							0,
						},
					},
					[]any{alSym("call-void"), "rt_lib_free_msg_slabs"},
					[]any{alSym("call-void"), "rt_lib_free_xf_blks"},
					[]any{alSym("ret")},
				},
				[]any{alSym("portable"), []any{alSym("ret")}},
			},
		},
	}
}

// Stop and join library actor threads before teardown.
// local
func xaAirRtPalLibStopThreads() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_lib_stop_threads",
			nil,
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("impl"),
				[]any{alSym("static"), []any{alSym("ret"), 0}},
				[]any{
					alSym("linux"),
					[]any{
						alSym("store-rel"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_lib_stopping"}},
						0,
						1,
					},
					[]any{alSym("call-void"), "rt_lib_wake_actors"},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("lfd"),
								alSym("i64"),
								[]any{
									alSym("load-acq"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_listen_fd"}},
									0,
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym(">="), alSym("lfd"), 0},
							[]any{alSym("sys-void"), alSym("shutdown"), alSym("lfd"), 2},
						},
					},
					[]any{alSym("call-void"), "rt_lib_evict_handshakes"},
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("waited"), alSym("i64"), 0},
							[]any{alSym("ts"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 16}}},
						},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ts")}, 0, 0},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ts")}, 8, 1000000},
						[]any{
							alSym("while"),
							[]any{
								alSym("!="),
								[]any{
									alSym("load-acq"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_lib_thr_live"}},
									0,
								},
								0,
							},
							[]any{
								alSym("if"),
								[]any{alSym(">="), alSym("waited"), 5000},
								[]any{
									alSym("progn"),
									[]any{
										alSym("store-rel"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_lib_stopping"}},
										0,
										0,
									},
									[]any{alSym("ret"), -1},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), []any{alSym("and"), alSym("waited"), 63}, 0},
								[]any{
									alSym("progn"),
									[]any{alSym("call-void"), "rt_lib_wake_actors"},
									[]any{alSym("call-void"), "rt_lib_evict_handshakes"},
								},
							},
							[]any{alSym("sys-void"), alSym("nanosleep"), alSym("ts"), 0},
							[]any{alSym("set!"), alSym("waited"), []any{alSym("+"), alSym("waited"), 1}},
						},
					},
					[]any{alSym("call-void"), "rt_lib_reap_all"},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("lfd2"),
								alSym("i64"),
								[]any{
									alSym("load-acq"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_listen_fd"}},
									0,
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym(">="), alSym("lfd2"), 0},
							[]any{
								alSym("progn"),
								[]any{
									alSym("store-rel"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_listen_fd"}},
									0,
									-1,
								},
								[]any{alSym("sys-void"), alSym("close"), alSym("lfd2")},
							},
						},
					},
					[]any{alSym("call-void"), "rt_lib_stop_pool"},
					[]any{
						alSym("store-rel"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_lib_stopping"}},
						0,
						0,
					},
					[]any{alSym("ret"), 0},
				},
				[]any{
					alSym("apple"),
					[]any{
						alSym("store-rel"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_lib_stopping"}},
						0,
						1,
					},
					[]any{alSym("call-void"), "rt_lib_wake_actors"},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("lfd"),
								alSym("i64"),
								[]any{
									alSym("load-acq"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_listen_fd"}},
									0,
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym(">="), alSym("lfd"), 0},
							[]any{alSym("sys-void"), alSym("shutdown"), alSym("lfd"), 2},
						},
					},
					[]any{alSym("call-void"), "rt_lib_evict_handshakes"},
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("waited"), alSym("i64"), 0},
							[]any{alSym("ts"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 16}}},
						},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ts")}, 0, 0},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ts")}, 8, 1000000},
						[]any{
							alSym("while"),
							[]any{
								alSym("!="),
								[]any{
									alSym("load-acq"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_lib_thr_live"}},
									0,
								},
								0,
							},
							[]any{
								alSym("if"),
								[]any{alSym(">="), alSym("waited"), 5000},
								[]any{
									alSym("progn"),
									[]any{
										alSym("store-rel"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_lib_stopping"}},
										0,
										0,
									},
									[]any{alSym("ret"), -1},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), []any{alSym("and"), alSym("waited"), 63}, 0},
								[]any{
									alSym("progn"),
									[]any{alSym("call-void"), "rt_lib_wake_actors"},
									[]any{alSym("call-void"), "rt_lib_evict_handshakes"},
								},
							},
							[]any{alSym("sys-void"), alSym("nanosleep"), alSym("ts"), 0},
							[]any{alSym("set!"), alSym("waited"), []any{alSym("+"), alSym("waited"), 1}},
						},
					},
					[]any{alSym("call-void"), "rt_lib_reap_all"},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("lfd2"),
								alSym("i64"),
								[]any{
									alSym("load-acq"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_listen_fd"}},
									0,
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym(">="), alSym("lfd2"), 0},
							[]any{
								alSym("progn"),
								[]any{
									alSym("store-rel"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_listen_fd"}},
									0,
									-1,
								},
								[]any{alSym("sys-void"), alSym("close"), alSym("lfd2")},
							},
						},
					},
					[]any{alSym("call-void"), "rt_lib_stop_pool"},
					[]any{
						alSym("store-rel"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_lib_stopping"}},
						0,
						0,
					},
					[]any{alSym("ret"), 0},
				},
				[]any{
					alSym("android"),
					[]any{
						alSym("store-rel"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_lib_stopping"}},
						0,
						1,
					},
					[]any{alSym("call-void"), "rt_lib_wake_actors"},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("lfd"),
								alSym("i64"),
								[]any{
									alSym("load-acq"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_listen_fd"}},
									0,
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym(">="), alSym("lfd"), 0},
							[]any{alSym("sys-void"), alSym("shutdown"), alSym("lfd"), 2},
						},
					},
					[]any{alSym("call-void"), "rt_lib_evict_handshakes"},
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("waited"), alSym("i64"), 0},
							[]any{alSym("ts"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 16}}},
						},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ts")}, 0, 0},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ts")}, 8, 1000000},
						[]any{
							alSym("while"),
							[]any{
								alSym("!="),
								[]any{
									alSym("load-acq"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_lib_thr_live"}},
									0,
								},
								0,
							},
							[]any{
								alSym("if"),
								[]any{alSym(">="), alSym("waited"), 5000},
								[]any{
									alSym("progn"),
									[]any{
										alSym("store-rel"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_lib_stopping"}},
										0,
										0,
									},
									[]any{alSym("ret"), -1},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), []any{alSym("and"), alSym("waited"), 63}, 0},
								[]any{
									alSym("progn"),
									[]any{alSym("call-void"), "rt_lib_wake_actors"},
									[]any{alSym("call-void"), "rt_lib_evict_handshakes"},
								},
							},
							[]any{alSym("sys-void"), alSym("nanosleep"), alSym("ts"), 0},
							[]any{alSym("set!"), alSym("waited"), []any{alSym("+"), alSym("waited"), 1}},
						},
					},
					[]any{alSym("call-void"), "rt_lib_reap_all"},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("lfd2"),
								alSym("i64"),
								[]any{
									alSym("load-acq"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_listen_fd"}},
									0,
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym(">="), alSym("lfd2"), 0},
							[]any{
								alSym("progn"),
								[]any{
									alSym("store-rel"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_listen_fd"}},
									0,
									-1,
								},
								[]any{alSym("sys-void"), alSym("close"), alSym("lfd2")},
							},
						},
					},
					[]any{alSym("call-void"), "rt_lib_stop_pool"},
					[]any{
						alSym("store-rel"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_lib_stopping"}},
						0,
						0,
					},
					[]any{alSym("ret"), 0},
				},
				[]any{alSym("portable"), []any{alSym("ret"), 0}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_lib_stop_threads_nopar",
			nil,
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{alSym("ret"), 0},
		},
	}
}

// Finish library shutdown and retrieve the current error string.
// local
func xaAirRtPalLibShutdownAndError() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_lib_shutdown",
			nil,
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("impl"),
				[]any{alSym("static"), []any{alSym("ret"), 0}},
				[]any{
					alSym("portable"),
					[]any{alSym("call-void"), "rt_lib_lock_acquire"},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("st"),
								alSym("i64"),
								[]any{
									alSym("load-acq"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_lib_init_state"}},
									0,
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("st"), -2},
							[]any{alSym("progn"), []any{alSym("call-void"), "rt_lib_lock_release"}, []any{alSym("ret"), 0}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("st"), 0},
							[]any{
								alSym("progn"),
								[]any{
									alSym("store-rel"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_lib_init_state"}},
									0,
									-2,
								},
								[]any{alSym("call-void"), "rt_lib_lock_release"},
								[]any{alSym("ret"), 0},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("st"), -1},
							[]any{
								alSym("progn"),
								[]any{
									alSym("if"),
									[]any{
										alSym("or"),
										[]any{
											alSym("!="),
											[]any{
												alSym("load-acq"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_lib_thr_live"}},
												0,
											},
											0,
										},
										[]any{
											alSym("!="),
											[]any{
												alSym("load-acq"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_pool_inited"}},
												0,
											},
											0,
										},
									},
									[]any{alSym("progn"), []any{alSym("call-void"), "rt_lib_lock_release"}, []any{alSym("ret"), -1}},
								},
								[]any{
									alSym("store-rel"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_lib_init_state"}},
									0,
									-2,
								},
								[]any{alSym("call-void"), "rt_lib_lock_release"},
								[]any{alSym("ret"), 0},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("st"), -3},
							[]any{
								alSym("progn"),
								[]any{
									alSym("store-rel"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_lib_init_state"}},
									0,
									4,
								},
								[]any{alSym("call-void"), "rt_lib_lock_release"},
								[]any{
									alSym("let"),
									[]any{[]any{alSym("frc"), alSym("i64"), []any{alSym("call"), "rt_lib_stop_threads"}}},
									[]any{alSym("call-void"), "rt_lib_lock_acquire"},
									[]any{
										alSym("if"),
										[]any{alSym("!="), alSym("frc"), 0},
										[]any{
											alSym("progn"),
											[]any{
												alSym("store-rel"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_lib_init_state"}},
												0,
												-3,
											},
											[]any{alSym("call-void"), "rt_lib_lock_release"},
											[]any{alSym("ret"), -1},
										},
									},
									[]any{
										alSym("store-rel"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_lib_init_state"}},
										0,
										-2,
									},
									[]any{alSym("call-void"), "rt_lib_release_globals"},
									[]any{alSym("call-void"), "rt_lib_lock_release"},
									[]any{alSym("ret"), 0},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("st"), 1},
							[]any{alSym("progn"), []any{alSym("call-void"), "rt_lib_lock_release"}, []any{alSym("ret"), -1}},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("!="),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_lib_tc_count"}},
									0,
								},
								0,
							},
							[]any{alSym("progn"), []any{alSym("call-void"), "rt_lib_lock_release"}, []any{alSym("ret"), -1}},
						},
						[]any{
							alSym("store-rel"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_lib_init_state"}},
							0,
							3,
						},
						[]any{alSym("call-void"), "rt_lib_lock_release"},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("src"), alSym("i64"), []any{alSym("call"), "rt_lib_stop_threads"}}},
						[]any{alSym("call-void"), "rt_lib_lock_acquire"},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("!="), alSym("src"), 0},
								[]any{
									alSym("!="),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_lib_tc_count"}},
										0,
									},
									0,
								},
							},
							[]any{
								alSym("progn"),
								[]any{
									alSym("store-rel"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_lib_init_state"}},
									0,
									1,
								},
								[]any{alSym("call-void"), "rt_lib_lock_release"},
								[]any{alSym("ret"), -1},
							},
						},
					},
					[]any{
						alSym("store-rel"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_lib_init_state"}},
						0,
						-2,
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("key"),
								alSym("i64"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_lib_tc_key"}},
									0,
								},
							},
						},
						[]any{alSym("call-ext-raw-void"), "pthread_key_delete", 0, alSym("key")},
					},
					[]any{alSym("call-void"), "rt_lib_eb_reclaim_private"},
					[]any{alSym("call-void"), "rt_lib_release_globals"},
					[]any{alSym("call-void"), "rt_lib_lock_release"},
					[]any{alSym("ret"), 0},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_lib_last_error",
			nil,
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("impl"),
				[]any{alSym("static"), []any{alSym("ret"), 0}},
				[]any{
					alSym("portable"),
					[]any{alSym("call-void"), "rt_lib_lock_acquire"},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("st"),
								alSym("i64"),
								[]any{
									alSym("load-acq"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_lib_init_state"}},
									0,
								},
							},
							[]any{alSym("res"), alSym("i64"), 0},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("st"), 0},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("eb0"), alSym("i64"), []any{alSym("sym-addr"), "rt_lib_init_errbuf"}}},
								[]any{
									alSym("if"),
									[]any{
										alSym("!="),
										[]any{
											alSym("zext"),
											alSym("i64"),
											[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("eb0")}, 0},
										},
										0,
									},
									[]any{alSym("set!"), alSym("res"), alSym("eb0")},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("st"), 1},
								[]any{
									alSym("let"),
									[]any{[]any{alSym("eb"), alSym("i64"), []any{alSym("sym-addr"), "rt_lib_init_errbuf"}}},
									[]any{
										alSym("if"),
										[]any{
											alSym("!="),
											[]any{
												alSym("zext"),
												alSym("i64"),
												[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("eb")}, 0},
											},
											0,
										},
										[]any{alSym("set!"), alSym("res"), alSym("eb")},
									},
								},
								[]any{
									alSym("let*"),
									[]any{
										[]any{
											alSym("key"),
											alSym("i64"),
											[]any{
												alSym("load"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_lib_tc_key"}},
												0,
											},
										},
										[]any{
											alSym("tc"),
											alSym("i64"),
											[]any{alSym("call-ext-raw"), "pthread_getspecific", 0, alSym("key")},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("tc"), 0},
										[]any{
											alSym("let"),
											[]any{[]any{alSym("eb"), alSym("i64"), []any{alSym("sym-addr"), "rt_lib_init_errbuf"}}},
											[]any{
												alSym("if"),
												[]any{
													alSym("!="),
													[]any{
														alSym("zext"),
														alSym("i64"),
														[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("eb")}, 0},
													},
													0,
												},
												[]any{alSym("set!"), alSym("res"), alSym("eb")},
											},
										},
										[]any{
											alSym("if"),
											[]any{
												alSym("!="),
												[]any{
													alSym("load"),
													alSym("i64"),
													[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 70048}},
													0,
												},
												0,
											},
											[]any{alSym("set!"), alSym("res"), []any{alSym("+"), alSym("tc"), 65536}},
										},
									},
								},
							},
						},
						[]any{alSym("call-void"), "rt_lib_lock_release"},
						[]any{alSym("ret"), alSym("res")},
					},
				},
			},
		},
	}
}

// Per-thread GC-rooted R1 library handle table: 62 slots at TC+72704..73695 (16B each: val @+0, meta @+8),
// 64-bit live-slot bitmask at TC+73696, and 64-bit busy-slot bitmask at TC+73704.
// Fail-closed on Tier-1 sandboxes (sandbox == 2), par-pool workers (non-main == 2), and ACR green actors (TC+122888 != 0).
// local
func xaAirRtPalFfiHandlesRw() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_ffi_handle_bad_thread",
			nil,
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("call-void"), "rt_ffi_trap_msg", []any{alSym("data"), "rt_d_ffi_handle_thread"}},
			[]any{alSym("ret"), []any{nil}},
		},
		[]any{
			alSym("routine"),
			"rt_ffi_handle_poison_busy",
			nil,
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("tc"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}},
					[]any{
						alSym("bm"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 73704}},
							0,
						},
					},
				},
				[]any{alSym("if"), []any{alSym("=="), alSym("bm"), 0}, []any{alSym("ret")}},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 73704}},
					0,
					0,
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("lm"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 73696}},
								0,
							},
						},
						[]any{alSym("i"), alSym("i64"), 0},
					},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("i"), 62},
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("and"), alSym("bm"), []any{alSym("shl"), 1, alSym("i")}}, 0},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("sb"),
										alSym("i64"),
										[]any{alSym("+"), []any{alSym("+"), alSym("tc"), 72704}, []any{alSym("shl"), alSym("i"), 4}},
									},
									[]any{
										alSym("meta"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 8},
									},
								},
								[]any{alSym("store"), alSym("val"), []any{alSym("i64->ptr"), alSym("sb")}, 0, []any{nil}},
								[]any{
									alSym("store"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), alSym("sb")},
									8,
									[]any{alSym("or"), []any{alSym("and"), alSym("meta"), -5}, 2},
								},
								[]any{
									alSym("set!"),
									alSym("lm"),
									[]any{alSym("and"), alSym("lm"), []any{alSym("xor"), []any{alSym("shl"), 1, alSym("i")}, -1}},
								},
							},
						},
						[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 73696}},
						0,
						alSym("lm"),
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_ffi_handle_new",
			[]any{[]any{alSym("v"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				[]any{alSym("tailcall"), "rt_ffi_sb_cap_val"},
			},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("tc"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}}},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("=="), []any{alSym("tc-load"), alSym("non-main")}, 2},
						[]any{
							alSym("!="),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 122888}},
								0,
							},
							0,
						},
					},
					[]any{alSym("tailcall"), "rt_ffi_handle_bad_thread"},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("base"), alSym("i64"), []any{alSym("+"), alSym("tc"), 72704}},
						[]any{alSym("i"), alSym("i64"), 0},
					},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("i"), 62},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("sb"),
									alSym("i64"),
									[]any{alSym("+"), alSym("base"), []any{alSym("shl"), alSym("i"), 4}},
								},
								[]any{
									alSym("meta"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 8},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), []any{alSym("and"), alSym("meta"), 1}, 0},
								[]any{
									alSym("let*"),
									[]any{
										[]any{
											alSym("raw_g"),
											alSym("i64"),
											[]any{
												alSym("+"),
												[]any{
													alSym("xadd"),
													alSym("i64"),
													[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_ffi_handle_next_gen"}},
													0,
													1,
												},
												1,
											},
										},
										[]any{alSym("ng0"), alSym("i64"), []any{alSym("and"), alSym("raw_g"), 281474976710655}},
										[]any{
											alSym("ng"),
											alSym("i64"),
											[]any{alSym("if"), []any{alSym("=="), alSym("ng0"), 0}, 1, alSym("ng0")},
										},
										[]any{alSym("depth"), alSym("i64"), []any{alSym("tc-load"), alSym("arena-depth")}},
									},
									[]any{
										alSym("if"),
										[]any{alSym(">"), alSym("depth"), 0},
										[]any{
											alSym("let"),
											[]any{
												[]any{alSym("arr"), alSym("i64"), []any{alSym("+"), alSym("tc"), 63424}},
												[]any{alSym("ai"), alSym("i64"), 0},
											},
											[]any{
												alSym("while"),
												[]any{alSym("<"), alSym("ai"), alSym("depth")},
												[]any{
													alSym("let"),
													[]any{
														[]any{
															alSym("ent"),
															alSym("i64"),
															[]any{alSym("+"), alSym("arr"), []any{alSym("shl"), alSym("ai"), 5}},
														},
													},
													[]any{
														alSym("store"),
														alSym("i64"),
														[]any{alSym("i64->ptr"), alSym("ent")},
														16,
														[]any{
															alSym("or"),
															[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ent")}, 16},
															1,
														},
													},
												},
												[]any{alSym("set!"), alSym("ai"), []any{alSym("+"), alSym("ai"), 1}},
											},
										},
									},
									[]any{alSym("store"), alSym("val"), []any{alSym("i64->ptr"), alSym("sb")}, 0, alSym("v")},
									[]any{
										alSym("store"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), alSym("sb")},
										8,
										[]any{alSym("or"), []any{alSym("shl"), alSym("ng"), 8}, 1},
									},
									[]any{
										alSym("store"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 73696}},
										0,
										[]any{
											alSym("or"),
											[]any{
												alSym("load"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 73696}},
												0,
											},
											[]any{alSym("shl"), 1, alSym("i")},
										},
									},
									[]any{
										alSym("ret"),
										[]any{
											alSym("fix-word"),
											[]any{
												alSym("shl"),
												[]any{alSym("or"), []any{alSym("shl"), alSym("ng"), 8}, []any{alSym("+"), alSym("i"), 1}},
												3,
											},
										},
									},
								},
							},
						},
						[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
					},
					[]any{alSym("ret"), []any{alSym("fix-word"), 0}},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_ffi_handle_get",
			[]any{[]any{alSym("h"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				[]any{alSym("tailcall"), "rt_ffi_sb_cap_val"},
			},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("tc"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}}},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("=="), []any{alSym("tc-load"), alSym("non-main")}, 2},
						[]any{
							alSym("!="),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 122888}},
								0,
							},
							0,
						},
					},
					[]any{alSym("tailcall"), "rt_ffi_handle_bad_thread"},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("hw"), alSym("i64"), []any{alSym("val->i64"), alSym("h")}}},
					[]any{
						alSym("if"),
						[]any{alSym("!="), []any{alSym("and"), alSym("hw"), 7}, 0},
						[]any{alSym("ret"), []any{nil}},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("tok"), alSym("i64"), []any{alSym("sar"), alSym("hw"), 3}},
							[]any{alSym("slot"), alSym("i64"), []any{alSym("-"), []any{alSym("and"), alSym("tok"), 255}, 1}},
							[]any{alSym("wgen"), alSym("i64"), []any{alSym("shr"), alSym("tok"), 8}},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("<="), alSym("tok"), 0},
								[]any{alSym("<"), alSym("slot"), 0},
								[]any{alSym(">="), alSym("slot"), 62},
								[]any{alSym("=="), alSym("wgen"), 0},
							},
							[]any{alSym("ret"), []any{nil}},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("sb"),
									alSym("i64"),
									[]any{alSym("+"), []any{alSym("+"), alSym("tc"), 72704}, []any{alSym("shl"), alSym("slot"), 4}},
								},
								[]any{
									alSym("meta"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 8},
								},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("or"),
									[]any{alSym("!="), []any{alSym("and"), alSym("meta"), 7}, 1},
									[]any{
										alSym("!="),
										[]any{alSym("and"), []any{alSym("shr"), alSym("meta"), 8}, 281474976710655},
										alSym("wgen"),
									},
								},
								[]any{alSym("ret"), []any{nil}},
							},
							[]any{
								alSym("ret"),
								[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("sb")}, 0},
							},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_ffi_handle_set",
			[]any{[]any{alSym("h"), alSym("val")}, []any{alSym("v"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				[]any{alSym("tailcall"), "rt_ffi_sb_cap_val"},
			},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("tc"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}}},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("=="), []any{alSym("tc-load"), alSym("non-main")}, 2},
						[]any{
							alSym("!="),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 122888}},
								0,
							},
							0,
						},
					},
					[]any{alSym("tailcall"), "rt_ffi_handle_bad_thread"},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("hw"), alSym("i64"), []any{alSym("val->i64"), alSym("h")}}},
					[]any{
						alSym("if"),
						[]any{alSym("!="), []any{alSym("and"), alSym("hw"), 7}, 0},
						[]any{alSym("ret"), []any{alSym("fix-word"), 0}},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("tok"), alSym("i64"), []any{alSym("sar"), alSym("hw"), 3}},
							[]any{alSym("slot"), alSym("i64"), []any{alSym("-"), []any{alSym("and"), alSym("tok"), 255}, 1}},
							[]any{alSym("wgen"), alSym("i64"), []any{alSym("shr"), alSym("tok"), 8}},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("<="), alSym("tok"), 0},
								[]any{alSym("<"), alSym("slot"), 0},
								[]any{alSym(">="), alSym("slot"), 62},
								[]any{alSym("=="), alSym("wgen"), 0},
							},
							[]any{alSym("ret"), []any{alSym("fix-word"), 0}},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("sb"),
									alSym("i64"),
									[]any{alSym("+"), []any{alSym("+"), alSym("tc"), 72704}, []any{alSym("shl"), alSym("slot"), 4}},
								},
								[]any{
									alSym("meta"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 8},
								},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("or"),
									[]any{alSym("!="), []any{alSym("and"), alSym("meta"), 7}, 1},
									[]any{
										alSym("!="),
										[]any{alSym("and"), []any{alSym("shr"), alSym("meta"), 8}, 281474976710655},
										alSym("wgen"),
									},
								},
								[]any{alSym("ret"), []any{alSym("fix-word"), 0}},
							},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("depth"), alSym("i64"), []any{alSym("tc-load"), alSym("arena-depth")}}},
								[]any{
									alSym("if"),
									[]any{alSym(">"), alSym("depth"), 0},
									[]any{
										alSym("let"),
										[]any{
											[]any{alSym("arr"), alSym("i64"), []any{alSym("+"), alSym("tc"), 63424}},
											[]any{alSym("ai"), alSym("i64"), 0},
										},
										[]any{
											alSym("while"),
											[]any{alSym("<"), alSym("ai"), alSym("depth")},
											[]any{
												alSym("let"),
												[]any{
													[]any{
														alSym("ent"),
														alSym("i64"),
														[]any{alSym("+"), alSym("arr"), []any{alSym("shl"), alSym("ai"), 5}},
													},
												},
												[]any{
													alSym("store"),
													alSym("i64"),
													[]any{alSym("i64->ptr"), alSym("ent")},
													16,
													[]any{
														alSym("or"),
														[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ent")}, 16},
														1,
													},
												},
											},
											[]any{alSym("set!"), alSym("ai"), []any{alSym("+"), alSym("ai"), 1}},
										},
									},
								},
							},
							[]any{alSym("store"), alSym("val"), []any{alSym("i64->ptr"), alSym("sb")}, 0, alSym("v")},
							[]any{alSym("ret"), []any{alSym("fix-word"), 8}},
						},
					},
				},
			},
		},
	}
}

// Per-thread R1 library handle busy-transition, poison, free, and status-query primitives.
// local
func xaAirRtPalFfiHandlesCtl() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_ffi_handle_take",
			[]any{[]any{alSym("h"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				[]any{alSym("tailcall"), "rt_ffi_sb_cap_val"},
			},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("tc"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}}},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("=="), []any{alSym("tc-load"), alSym("non-main")}, 2},
						[]any{
							alSym("!="),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 122888}},
								0,
							},
							0,
						},
					},
					[]any{alSym("tailcall"), "rt_ffi_handle_bad_thread"},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("hw"), alSym("i64"), []any{alSym("val->i64"), alSym("h")}}},
					[]any{
						alSym("if"),
						[]any{alSym("!="), []any{alSym("and"), alSym("hw"), 7}, 0},
						[]any{alSym("ret"), []any{nil}},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("tok"), alSym("i64"), []any{alSym("sar"), alSym("hw"), 3}},
							[]any{alSym("slot"), alSym("i64"), []any{alSym("-"), []any{alSym("and"), alSym("tok"), 255}, 1}},
							[]any{alSym("wgen"), alSym("i64"), []any{alSym("shr"), alSym("tok"), 8}},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("<="), alSym("tok"), 0},
								[]any{alSym("<"), alSym("slot"), 0},
								[]any{alSym(">="), alSym("slot"), 62},
								[]any{alSym("=="), alSym("wgen"), 0},
							},
							[]any{alSym("ret"), []any{nil}},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("sb"),
									alSym("i64"),
									[]any{alSym("+"), []any{alSym("+"), alSym("tc"), 72704}, []any{alSym("shl"), alSym("slot"), 4}},
								},
								[]any{
									alSym("meta"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 8},
								},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("or"),
									[]any{alSym("!="), []any{alSym("and"), alSym("meta"), 7}, 1},
									[]any{
										alSym("!="),
										[]any{alSym("and"), []any{alSym("shr"), alSym("meta"), 8}, 281474976710655},
										alSym("wgen"),
									},
								},
								[]any{alSym("ret"), []any{nil}},
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), alSym("sb")},
								8,
								[]any{alSym("or"), alSym("meta"), 4},
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 73704}},
								0,
								[]any{
									alSym("or"),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 73704}},
										0,
									},
									[]any{alSym("shl"), 1, alSym("slot")},
								},
							},
							[]any{
								alSym("ret"),
								[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("sb")}, 0},
							},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_ffi_handle_put",
			[]any{[]any{alSym("h"), alSym("val")}, []any{alSym("v"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				[]any{alSym("tailcall"), "rt_ffi_sb_cap_val"},
			},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("tc"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}}},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("=="), []any{alSym("tc-load"), alSym("non-main")}, 2},
						[]any{
							alSym("!="),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 122888}},
								0,
							},
							0,
						},
					},
					[]any{alSym("tailcall"), "rt_ffi_handle_bad_thread"},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("hw"), alSym("i64"), []any{alSym("val->i64"), alSym("h")}}},
					[]any{
						alSym("if"),
						[]any{alSym("!="), []any{alSym("and"), alSym("hw"), 7}, 0},
						[]any{alSym("ret"), []any{alSym("fix-word"), 0}},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("tok"), alSym("i64"), []any{alSym("sar"), alSym("hw"), 3}},
							[]any{alSym("slot"), alSym("i64"), []any{alSym("-"), []any{alSym("and"), alSym("tok"), 255}, 1}},
							[]any{alSym("wgen"), alSym("i64"), []any{alSym("shr"), alSym("tok"), 8}},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("<="), alSym("tok"), 0},
								[]any{alSym("<"), alSym("slot"), 0},
								[]any{alSym(">="), alSym("slot"), 62},
								[]any{alSym("=="), alSym("wgen"), 0},
							},
							[]any{alSym("ret"), []any{alSym("fix-word"), 0}},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("sb"),
									alSym("i64"),
									[]any{alSym("+"), []any{alSym("+"), alSym("tc"), 72704}, []any{alSym("shl"), alSym("slot"), 4}},
								},
								[]any{
									alSym("meta"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 8},
								},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("or"),
									[]any{alSym("!="), []any{alSym("and"), alSym("meta"), 7}, 5},
									[]any{
										alSym("!="),
										[]any{alSym("and"), []any{alSym("shr"), alSym("meta"), 8}, 281474976710655},
										alSym("wgen"),
									},
								},
								[]any{alSym("ret"), []any{alSym("fix-word"), 0}},
							},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("depth"), alSym("i64"), []any{alSym("tc-load"), alSym("arena-depth")}}},
								[]any{
									alSym("if"),
									[]any{alSym(">"), alSym("depth"), 0},
									[]any{
										alSym("let"),
										[]any{
											[]any{alSym("arr"), alSym("i64"), []any{alSym("+"), alSym("tc"), 63424}},
											[]any{alSym("ai"), alSym("i64"), 0},
										},
										[]any{
											alSym("while"),
											[]any{alSym("<"), alSym("ai"), alSym("depth")},
											[]any{
												alSym("let"),
												[]any{
													[]any{
														alSym("ent"),
														alSym("i64"),
														[]any{alSym("+"), alSym("arr"), []any{alSym("shl"), alSym("ai"), 5}},
													},
												},
												[]any{
													alSym("store"),
													alSym("i64"),
													[]any{alSym("i64->ptr"), alSym("ent")},
													16,
													[]any{
														alSym("or"),
														[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ent")}, 16},
														1,
													},
												},
											},
											[]any{alSym("set!"), alSym("ai"), []any{alSym("+"), alSym("ai"), 1}},
										},
									},
								},
							},
							[]any{alSym("store"), alSym("val"), []any{alSym("i64->ptr"), alSym("sb")}, 0, alSym("v")},
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), alSym("sb")},
								8,
								[]any{alSym("and"), alSym("meta"), -5},
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 73704}},
								0,
								[]any{
									alSym("and"),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 73704}},
										0,
									},
									[]any{alSym("xor"), []any{alSym("shl"), 1, alSym("slot")}, -1},
								},
							},
							[]any{alSym("ret"), []any{alSym("fix-word"), 8}},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_ffi_handle_poison",
			[]any{[]any{alSym("h"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				[]any{alSym("tailcall"), "rt_ffi_sb_cap_val"},
			},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("tc"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}}},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("=="), []any{alSym("tc-load"), alSym("non-main")}, 2},
						[]any{
							alSym("!="),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 122888}},
								0,
							},
							0,
						},
					},
					[]any{alSym("tailcall"), "rt_ffi_handle_bad_thread"},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("hw"), alSym("i64"), []any{alSym("val->i64"), alSym("h")}}},
					[]any{
						alSym("if"),
						[]any{alSym("!="), []any{alSym("and"), alSym("hw"), 7}, 0},
						[]any{alSym("ret"), []any{alSym("fix-word"), 0}},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("tok"), alSym("i64"), []any{alSym("sar"), alSym("hw"), 3}},
							[]any{alSym("slot"), alSym("i64"), []any{alSym("-"), []any{alSym("and"), alSym("tok"), 255}, 1}},
							[]any{alSym("wgen"), alSym("i64"), []any{alSym("shr"), alSym("tok"), 8}},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("<="), alSym("tok"), 0},
								[]any{alSym("<"), alSym("slot"), 0},
								[]any{alSym(">="), alSym("slot"), 62},
								[]any{alSym("=="), alSym("wgen"), 0},
							},
							[]any{alSym("ret"), []any{alSym("fix-word"), 0}},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("sb"),
									alSym("i64"),
									[]any{alSym("+"), []any{alSym("+"), alSym("tc"), 72704}, []any{alSym("shl"), alSym("slot"), 4}},
								},
								[]any{
									alSym("meta"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 8},
								},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("or"),
									[]any{alSym("=="), []any{alSym("and"), alSym("meta"), 1}, 0},
									[]any{
										alSym("!="),
										[]any{alSym("and"), []any{alSym("shr"), alSym("meta"), 8}, 281474976710655},
										alSym("wgen"),
									},
								},
								[]any{alSym("ret"), []any{alSym("fix-word"), 0}},
							},
							[]any{alSym("store"), alSym("val"), []any{alSym("i64->ptr"), alSym("sb")}, 0, []any{nil}},
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), alSym("sb")},
								8,
								[]any{alSym("or"), []any{alSym("and"), alSym("meta"), -5}, 2},
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 73696}},
								0,
								[]any{
									alSym("and"),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 73696}},
										0,
									},
									[]any{alSym("xor"), []any{alSym("shl"), 1, alSym("slot")}, -1},
								},
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 73704}},
								0,
								[]any{
									alSym("and"),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 73704}},
										0,
									},
									[]any{alSym("xor"), []any{alSym("shl"), 1, alSym("slot")}, -1},
								},
							},
							[]any{alSym("ret"), []any{alSym("fix-word"), 8}},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_ffi_handle_free",
			[]any{[]any{alSym("h"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				[]any{alSym("tailcall"), "rt_ffi_sb_cap_val"},
			},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("tc"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}}},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("=="), []any{alSym("tc-load"), alSym("non-main")}, 2},
						[]any{
							alSym("!="),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 122888}},
								0,
							},
							0,
						},
					},
					[]any{alSym("tailcall"), "rt_ffi_handle_bad_thread"},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("hw"), alSym("i64"), []any{alSym("val->i64"), alSym("h")}}},
					[]any{
						alSym("if"),
						[]any{alSym("!="), []any{alSym("and"), alSym("hw"), 7}, 0},
						[]any{alSym("ret"), []any{alSym("fix-word"), 0}},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("tok"), alSym("i64"), []any{alSym("sar"), alSym("hw"), 3}},
							[]any{alSym("slot"), alSym("i64"), []any{alSym("-"), []any{alSym("and"), alSym("tok"), 255}, 1}},
							[]any{alSym("wgen"), alSym("i64"), []any{alSym("shr"), alSym("tok"), 8}},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("<="), alSym("tok"), 0},
								[]any{alSym("<"), alSym("slot"), 0},
								[]any{alSym(">="), alSym("slot"), 62},
								[]any{alSym("=="), alSym("wgen"), 0},
							},
							[]any{alSym("ret"), []any{alSym("fix-word"), 0}},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("sb"),
									alSym("i64"),
									[]any{alSym("+"), []any{alSym("+"), alSym("tc"), 72704}, []any{alSym("shl"), alSym("slot"), 4}},
								},
								[]any{
									alSym("meta"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 8},
								},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("or"),
									[]any{alSym("=="), []any{alSym("and"), alSym("meta"), 1}, 0},
									[]any{alSym("!="), []any{alSym("and"), alSym("meta"), 4}, 0},
									[]any{
										alSym("!="),
										[]any{alSym("and"), []any{alSym("shr"), alSym("meta"), 8}, 281474976710655},
										alSym("wgen"),
									},
								},
								[]any{alSym("ret"), []any{alSym("fix-word"), 0}},
							},
							[]any{alSym("store"), alSym("val"), []any{alSym("i64->ptr"), alSym("sb")}, 0, []any{nil}},
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), alSym("sb")},
								8,
								[]any{alSym("and"), alSym("meta"), -8},
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 73696}},
								0,
								[]any{
									alSym("and"),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 73696}},
										0,
									},
									[]any{alSym("xor"), []any{alSym("shl"), 1, alSym("slot")}, -1},
								},
							},
							[]any{alSym("ret"), []any{alSym("fix-word"), 8}},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_ffi_handle_valid_p",
			[]any{[]any{alSym("h"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
				[]any{alSym("tailcall"), "rt_ffi_sb_cap_val"},
			},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("tc"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}}},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("=="), []any{alSym("tc-load"), alSym("non-main")}, 2},
						[]any{
							alSym("!="),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 122888}},
								0,
							},
							0,
						},
					},
					[]any{alSym("tailcall"), "rt_ffi_handle_bad_thread"},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("hw"), alSym("i64"), []any{alSym("val->i64"), alSym("h")}}},
					[]any{
						alSym("if"),
						[]any{alSym("!="), []any{alSym("and"), alSym("hw"), 7}, 0},
						[]any{alSym("ret"), []any{alSym("fix-word"), 0}},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("tok"), alSym("i64"), []any{alSym("sar"), alSym("hw"), 3}},
							[]any{alSym("slot"), alSym("i64"), []any{alSym("-"), []any{alSym("and"), alSym("tok"), 255}, 1}},
							[]any{alSym("wgen"), alSym("i64"), []any{alSym("shr"), alSym("tok"), 8}},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("<="), alSym("tok"), 0},
								[]any{alSym("<"), alSym("slot"), 0},
								[]any{alSym(">="), alSym("slot"), 62},
								[]any{alSym("=="), alSym("wgen"), 0},
							},
							[]any{alSym("ret"), []any{alSym("fix-word"), 0}},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("sb"),
									alSym("i64"),
									[]any{alSym("+"), []any{alSym("+"), alSym("tc"), 72704}, []any{alSym("shl"), alSym("slot"), 4}},
								},
								[]any{
									alSym("meta"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 8},
								},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("or"),
									[]any{alSym("=="), []any{alSym("and"), alSym("meta"), 1}, 0},
									[]any{
										alSym("!="),
										[]any{alSym("and"), []any{alSym("shr"), alSym("meta"), 8}, 281474976710655},
										alSym("wgen"),
									},
								},
								[]any{alSym("ret"), []any{alSym("fix-word"), 0}},
							},
							[]any{
								alSym("if"),
								[]any{alSym("!="), []any{alSym("and"), alSym("meta"), 2}, 0},
								[]any{alSym("ret"), []any{alSym("fix-word"), -8}},
							},
							[]any{
								alSym("if"),
								[]any{alSym("!="), []any{alSym("and"), alSym("meta"), 4}, 0},
								[]any{alSym("ret"), []any{alSym("fix-word"), 16}},
							},
							[]any{alSym("ret"), []any{alSym("fix-word"), 8}},
						},
					},
				},
			},
		},
	}
}

// R2 ext-bytes C-ABI registry helpers: active registry lookup, spinlock, page size, TC validation, table growth.
// local
func xaAirRtPalExtBytesCore() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_lib_eb_reg",
			nil,
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("p"),
						alSym("i64"),
						[]any{
							alSym("load-acq"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_ext_bytes_reg_ptr"}},
							0,
						},
					},
				},
				[]any{alSym("if"), []any{alSym("!="), alSym("p"), 0}, []any{alSym("ret"), alSym("p")}},
				[]any{alSym("ret"), []any{alSym("sym-addr"), "rt_ext_bytes_default_reg"}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_lib_eb_lock",
			[]any{[]any{alSym("reg"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("while"),
				[]any{alSym("=="), 1, 1},
				[]any{
					alSym("let-mv"),
					[]any{[]any{alSym("old"), alSym("i64")}, []any{alSym("ok"), alSym("b1")}},
					[]any{
						alSym("cas"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("reg"), 16}},
						0,
						0,
						1,
					},
					[]any{alSym("if"), alSym("ok"), []any{alSym("break")}},
				},
				[]any{alSym("call-void"), "rt_pal_sched_yield_raw"},
			},
			[]any{alSym("ret")},
		},
		[]any{
			alSym("routine"),
			"rt_lib_eb_unlock",
			[]any{[]any{alSym("reg"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("store-rel"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("reg"), 16}},
				0,
				0,
			},
			[]any{alSym("ret")},
		},
		[]any{
			alSym("routine"),
			"rt_lib_eb_pagesz",
			nil,
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("impl"),
				[]any{alSym("static"), []any{alSym("ret"), 4096}},
				[]any{
					alSym("apple"),
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("cp"),
								alSym("ptr"),
								[]any{alSym("i64->ptr"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_lib_pagesz"}}},
							},
							[]any{alSym("c"), alSym("i64"), []any{alSym("load-acq"), alSym("i64"), alSym("cp"), 0}},
						},
						[]any{alSym("if"), []any{alSym("!="), alSym("c"), 0}, []any{alSym("ret"), alSym("c")}},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("pg0"),
									alSym("i64"),
									[]any{
										alSym("sext"),
										alSym("i64"),
										[]any{alSym("trunc"), alSym("i32"), []any{alSym("call-ext-raw"), "getpagesize", 0}},
									},
								},
								[]any{
									alSym("pg"),
									alSym("i64"),
									[]any{
										alSym("if"),
										[]any{
											alSym("and"),
											[]any{alSym(">="), alSym("pg0"), 4096},
											[]any{alSym("=="), []any{alSym("and"), alSym("pg0"), []any{alSym("-"), alSym("pg0"), 1}}, 0},
										},
										alSym("pg0"),
										4096,
									},
								},
							},
							[]any{alSym("store-rel"), alSym("i64"), alSym("cp"), 0, alSym("pg")},
							[]any{alSym("ret"), alSym("pg")},
						},
					},
				},
				[]any{
					alSym("android"),
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("cp"),
								alSym("ptr"),
								[]any{alSym("i64->ptr"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_lib_pagesz"}}},
							},
							[]any{alSym("c"), alSym("i64"), []any{alSym("load-acq"), alSym("i64"), alSym("cp"), 0}},
						},
						[]any{alSym("if"), []any{alSym("!="), alSym("c"), 0}, []any{alSym("ret"), alSym("c")}},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("pg0"),
									alSym("i64"),
									[]any{
										alSym("sext"),
										alSym("i64"),
										[]any{alSym("trunc"), alSym("i32"), []any{alSym("call-ext-raw"), "getpagesize", 0}},
									},
								},
								[]any{
									alSym("pg"),
									alSym("i64"),
									[]any{
										alSym("if"),
										[]any{
											alSym("and"),
											[]any{alSym(">="), alSym("pg0"), 4096},
											[]any{alSym("=="), []any{alSym("and"), alSym("pg0"), []any{alSym("-"), alSym("pg0"), 1}}, 0},
										},
										alSym("pg0"),
										4096,
									},
								},
							},
							[]any{alSym("store-rel"), alSym("i64"), alSym("cp"), 0, alSym("pg")},
							[]any{alSym("ret"), alSym("pg")},
						},
					},
				},
				[]any{alSym("windows"), []any{alSym("ret"), 4096}},
				[]any{alSym("x86-64"), []any{alSym("ret"), 4096}},
				[]any{alSym("portable"), []any{alSym("tailcall"), "rt_pal_auxv_query", 0, 0}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_lib_eb_peek_tc",
			nil,
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("impl"),
				[]any{alSym("static"), []any{alSym("ret"), -1}},
				[]any{
					alSym("portable"),
					[]any{
						alSym("if"),
						[]any{
							alSym("!="),
							[]any{
								alSym("load-acq"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_lib_init_state"}},
								0,
							},
							1,
						},
						[]any{alSym("ret"), -1},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("key"),
								alSym("i64"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_lib_tc_key"}},
									0,
								},
							},
							[]any{
								alSym("tc"),
								alSym("i64"),
								[]any{alSym("call-ext-raw"), "pthread_getspecific", 0, alSym("key")},
							},
						},
						[]any{alSym("if"), []any{alSym("=="), alSym("tc"), 0}, []any{alSym("ret"), 0}},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{
									alSym("=="),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 272}},
										0,
									},
									2,
								},
								[]any{
									alSym("=="),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 320}},
										0,
									},
									2,
								},
								[]any{
									alSym("!="),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 122888}},
										0,
									},
									0,
								},
								[]any{
									alSym("!="),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 70072}},
										0,
									},
									0,
								},
							},
							[]any{alSym("ret"), -1},
						},
						[]any{alSym("ret"), alSym("tc")},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_lib_eb_get_tc",
			nil,
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("impl"),
				[]any{alSym("static"), []any{alSym("ret"), 0}},
				[]any{
					alSym("portable"),
					[]any{
						alSym("if"),
						[]any{
							alSym("!="),
							[]any{
								alSym("load-acq"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_lib_init_state"}},
								0,
							},
							1,
						},
						[]any{alSym("ret"), 0},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("key"),
								alSym("i64"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_lib_tc_key"}},
									0,
								},
							},
							[]any{
								alSym("tc0"),
								alSym("i64"),
								[]any{alSym("call-ext-raw"), "pthread_getspecific", 0, alSym("key")},
							},
							[]any{
								alSym("tc"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("tc0"), 0},
									alSym("tc0"),
									[]any{alSym("call"), "rt_lib_attach_tc"},
								},
							},
						},
						[]any{alSym("if"), []any{alSym("=="), alSym("tc"), 0}, []any{alSym("ret"), 0}},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{
									alSym("=="),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 272}},
										0,
									},
									2,
								},
								[]any{
									alSym("=="),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 320}},
										0,
									},
									2,
								},
								[]any{
									alSym("!="),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 122888}},
										0,
									},
									0,
								},
								[]any{
									alSym("!="),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 70072}},
										0,
									},
									0,
								},
							},
							[]any{alSym("ret"), 0},
						},
						[]any{alSym("ret"), alSym("tc")},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_lib_eb_ensure_f_cap",
			[]any{[]any{alSym("reg"), alSym("i64")}, []any{alSym("need"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("fcap"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("reg")}, 104},
					},
				},
				[]any{alSym("if"), []any{alSym("u>="), alSym("fcap"), alSym("need")}, []any{alSym("ret"), 0}},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("ncap"),
							alSym("i64"),
							[]any{alSym("if"), []any{alSym("=="), alSym("fcap"), 0}, 64, alSym("fcap")},
						},
					},
					[]any{
						alSym("while"),
						[]any{alSym("u<"), alSym("ncap"), alSym("need")},
						[]any{alSym("set!"), alSym("ncap"), []any{alSym("shl"), alSym("ncap"), 1}},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("nbytes"), alSym("i64"), []any{alSym("*"), alSym("ncap"), 48}},
							[]any{
								alSym("nbuf"),
								alSym("i64"),
								[]any{alSym("call"), "rt_pal_mmap_anon_raw", alSym("nbytes")},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("<="), alSym("nbuf"), 0},
								[]any{alSym("u>"), alSym("nbuf"), -4096},
							},
							[]any{alSym("ret"), -3},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("fptr"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("reg")}, 88},
								},
								[]any{
									alSym("flen"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("reg")}, 96},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("and"), []any{alSym("!="), alSym("fptr"), 0}, []any{alSym(">"), alSym("flen"), 0}},
								[]any{
									alSym("memcpy"),
									[]any{alSym("i64->ptr"), alSym("nbuf")},
									[]any{alSym("i64->ptr"), alSym("fptr")},
									[]any{alSym("*"), alSym("flen"), 48},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("fptr"), 0},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("_u"),
											alSym("i64"),
											[]any{alSym("call"), "rt_pal_munmap_raw", alSym("fptr"), []any{alSym("*"), alSym("fcap"), 48}},
										},
									},
									[]any{alSym("progn")},
								},
							},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("reg")}, 88, alSym("nbuf")},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("reg")}, 104, alSym("ncap")},
							[]any{alSym("ret"), 0},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_lib_eb_ensure_r_cap",
			[]any{[]any{alSym("reg"), alSym("i64")}, []any{alSym("need"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("rcap"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("reg")}, 72},
					},
				},
				[]any{alSym("if"), []any{alSym("u>="), alSym("rcap"), alSym("need")}, []any{alSym("ret"), 0}},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("ncap"),
							alSym("i64"),
							[]any{alSym("if"), []any{alSym("=="), alSym("rcap"), 0}, 64, alSym("rcap")},
						},
					},
					[]any{
						alSym("while"),
						[]any{alSym("u<"), alSym("ncap"), alSym("need")},
						[]any{alSym("set!"), alSym("ncap"), []any{alSym("shl"), alSym("ncap"), 1}},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("nbytes"), alSym("i64"), []any{alSym("shl"), alSym("ncap"), 4}},
							[]any{
								alSym("nbuf"),
								alSym("i64"),
								[]any{alSym("call"), "rt_pal_mmap_anon_raw", alSym("nbytes")},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("<="), alSym("nbuf"), 0},
								[]any{alSym("u>"), alSym("nbuf"), -4096},
							},
							[]any{alSym("ret"), -3},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("rptr"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("reg")}, 56},
								},
								[]any{
									alSym("rlen"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("reg")}, 64},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("and"), []any{alSym("!="), alSym("rptr"), 0}, []any{alSym(">"), alSym("rlen"), 0}},
								[]any{
									alSym("memcpy"),
									[]any{alSym("i64->ptr"), alSym("nbuf")},
									[]any{alSym("i64->ptr"), alSym("rptr")},
									[]any{alSym("shl"), alSym("rlen"), 4},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("rptr"), 0},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("_u"),
											alSym("i64"),
											[]any{alSym("call"), "rt_pal_munmap_raw", alSym("rptr"), []any{alSym("shl"), alSym("rcap"), 4}},
										},
									},
									[]any{alSym("progn")},
								},
							},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("reg")}, 56, alSym("nbuf")},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("reg")}, 72, alSym("ncap")},
							[]any{alSym("ret"), 0},
						},
					},
				},
			},
		},
	}
}

// R2 ext-bytes C-ABI registry init/bind/disable and VA cap/reserve/release/quarantine routines.
// local
func xaAirRtPalExtBytesVa() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_lib_ext_bytes_registry_init",
			[]any{
				[]any{alSym("reg"), alSym("i64")},
				[]any{alSym("reg_size"), alSym("i64")},
				[]any{alSym("abi_ver"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("av"), alSym("i64"), []any{alSym("and"), alSym("abi_ver"), 4294967295}}},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("=="), alSym("reg"), 0},
						[]any{alSym("!="), alSym("reg_size"), 128},
						[]any{alSym("!="), alSym("av"), 1},
					},
					[]any{alSym("ret"), -1},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("rp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("reg")}},
						[]any{
							alSym("magic"),
							alSym("i64"),
							[]any{alSym("or"), []any{alSym("shl"), 1379026264, 32}, 1413634388},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), []any{alSym("load-acq"), alSym("i64"), alSym("rp"), 0}, alSym("magic")},
						[]any{alSym("ret"), -2},
					},
					[]any{alSym("memset"), alSym("rp"), []any{alSym("trunc"), alSym("i8"), 0}, 128},
					[]any{alSym("store"), alSym("i64"), alSym("rp"), 8, 549755813889},
					[]any{alSym("store"), alSym("i64"), alSym("rp"), 24, 1},
					[]any{alSym("store"), alSym("i64"), alSym("rp"), 32, 1},
					[]any{alSym("store"), alSym("i64"), alSym("rp"), 40, 536870912},
					[]any{alSym("store"), alSym("i64"), alSym("rp"), 80, 1},
					[]any{alSym("store-rel"), alSym("i64"), alSym("rp"), 0, alSym("magic")},
					[]any{alSym("ret"), 0},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_lib_ext_bytes_bind_registry",
			[]any{[]any{alSym("reg"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{alSym("if"), []any{alSym("=="), alSym("reg"), 0}, []any{alSym("ret"), -1}},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("rp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("reg")}},
					[]any{
						alSym("magic"),
						alSym("i64"),
						[]any{alSym("or"), []any{alSym("shl"), 1379026264, 32}, 1413634388},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), []any{alSym("load-acq"), alSym("i64"), alSym("rp"), 0}, alSym("magic")},
						[]any{alSym("!="), []any{alSym("load"), alSym("i64"), alSym("rp"), 8}, 549755813889},
						[]any{alSym("=="), []any{alSym("load-acq"), alSym("i64"), alSym("rp"), 24}, 0},
						[]any{alSym("=="), []any{alSym("load-acq"), alSym("i64"), alSym("rp"), 32}, 0},
						[]any{alSym("!="), []any{alSym("load"), alSym("i64"), alSym("rp"), 120}, 0},
					},
					[]any{alSym("ret"), -1},
				},
			},
			[]any{
				alSym("while"),
				[]any{alSym("=="), 1, 1},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("st"),
							alSym("i64"),
							[]any{
								alSym("load-acq"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_ext_bytes_state"}},
								0,
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), []any{alSym("and"), alSym("st"), 8}, 0},
						[]any{alSym("call-void"), "rt_pal_sched_yield_raw"},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("st"), 0},
							[]any{alSym("ret"), -2},
							[]any{
								alSym("let-mv"),
								[]any{[]any{alSym("old"), alSym("i64")}, []any{alSym("ok"), alSym("b1")}},
								[]any{
									alSym("cas"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_ext_bytes_state"}},
									0,
									0,
									8,
								},
								[]any{
									alSym("if"),
									alSym("ok"),
									[]any{
										alSym("progn"),
										[]any{
											alSym("store-rel"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_ext_bytes_reg_ptr"}},
											0,
											alSym("reg"),
										},
										[]any{
											alSym("store-rel"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_ext_bytes_state"}},
											0,
											1,
										},
										[]any{alSym("ret"), 0},
									},
								},
							},
						},
					},
				},
			},
			[]any{alSym("ret"), -2},
		},
		[]any{
			alSym("routine"),
			"rt_lib_ext_bytes_disable_host_reg",
			nil,
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("while"),
				[]any{alSym("=="), 1, 1},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("st"),
							alSym("i64"),
							[]any{
								alSym("load-acq"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_ext_bytes_state"}},
								0,
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), []any{alSym("and"), alSym("st"), 8}, 0},
						[]any{alSym("call-void"), "rt_pal_sched_yield_raw"},
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("and"), alSym("st"), 6}, 0},
							[]any{alSym("ret"), -2},
							[]any{
								alSym("let-mv"),
								[]any{[]any{alSym("old"), alSym("i64")}, []any{alSym("ok"), alSym("b1")}},
								[]any{
									alSym("cas"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_ext_bytes_state"}},
									0,
									alSym("st"),
									[]any{alSym("or"), alSym("st"), 4},
								},
								[]any{alSym("if"), alSym("ok"), []any{alSym("ret"), 0}},
							},
						},
					},
				},
			},
			[]any{alSym("ret"), -2},
		},
		[]any{
			alSym("routine"),
			"rt_lib_ext_bytes_set_va_cap",
			[]any{[]any{alSym("cap_bytes"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("reg"), alSym("i64"), []any{alSym("call"), "rt_lib_eb_reg"}}},
				[]any{alSym("call-void"), "rt_lib_eb_lock", alSym("reg")},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), alSym("reg")},
					40,
					alSym("cap_bytes"),
				},
				[]any{alSym("call-void"), "rt_lib_eb_unlock", alSym("reg")},
				[]any{alSym("ret"), 0},
			},
		},
		[]any{
			alSym("routine"),
			"rt_lib_ext_bytes_va_reserve",
			[]any{[]any{alSym("byte_len"), alSym("i64")}, []any{alSym("out_res_id"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("=="), alSym("out_res_id"), 0},
					[]any{alSym("<="), alSym("byte_len"), 0},
					[]any{alSym("u>"), alSym("byte_len"), 1073741824},
				},
				[]any{alSym("ret"), -1},
			},
			[]any{
				alSym("if"),
				[]any{alSym("!="), []any{alSym("call"), "rt_lib_eb_mark_used"}, 0},
				[]any{alSym("ret"), -1},
			},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("pg"), alSym("i64"), []any{alSym("call"), "rt_lib_eb_pagesz"}},
					[]any{alSym("pm"), alSym("i64"), []any{alSym("-"), alSym("pg"), 1}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("u>"), alSym("byte_len"), []any{alSym("-"), -1, alSym("pm")}},
					[]any{alSym("ret"), -5},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("rounded"),
							alSym("i64"),
							[]any{
								alSym("and"),
								[]any{alSym("+"), alSym("byte_len"), alSym("pm")},
								[]any{alSym("xor"), alSym("pm"), -1},
							},
						},
						[]any{alSym("reg"), alSym("i64"), []any{alSym("call"), "rt_lib_eb_reg"}},
					},
					[]any{alSym("call-void"), "rt_lib_eb_lock", alSym("reg")},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("vcap"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("reg")}, 40},
							},
							[]any{
								alSym("vres"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("reg")}, 48},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("=="), alSym("vcap"), 0},
								[]any{alSym("u>"), alSym("rounded"), alSym("vcap")},
								[]any{alSym("u>"), alSym("vres"), []any{alSym("-"), alSym("vcap"), alSym("rounded")}},
							},
							[]any{
								alSym("progn"),
								[]any{alSym("call-void"), "rt_lib_eb_unlock", alSym("reg")},
								[]any{alSym("ret"), -4},
							},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("flen"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("reg")}, 96},
								},
								[]any{
									alSym("rlen"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("reg")}, 64},
								},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("!="),
									[]any{
										alSym("call"),
										"rt_lib_eb_ensure_f_cap",
										alSym("reg"),
										[]any{alSym("+"), []any{alSym("+"), alSym("flen"), alSym("rlen")}, 1},
									},
									0,
								},
								[]any{
									alSym("progn"),
									[]any{alSym("call-void"), "rt_lib_eb_unlock", alSym("reg")},
									[]any{alSym("ret"), -3},
								},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("!="),
									[]any{
										alSym("call"),
										"rt_lib_eb_ensure_r_cap",
										alSym("reg"),
										[]any{alSym("+"), alSym("rlen"), 1},
									},
									0,
								},
								[]any{
									alSym("progn"),
									[]any{alSym("call-void"), "rt_lib_eb_unlock", alSym("reg")},
									[]any{alSym("ret"), -3},
								},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("rid"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("reg")}, 80},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("or"), []any{alSym("=="), alSym("rid"), 0}, []any{alSym("=="), alSym("rid"), -1}},
									[]any{
										alSym("progn"),
										[]any{alSym("call-void"), "rt_lib_eb_unlock", alSym("reg")},
										[]any{alSym("ret"), -5},
									},
								},
								[]any{
									alSym("store"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), alSym("reg")},
									80,
									[]any{alSym("+"), alSym("rid"), 1},
								},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("re"),
											alSym("ptr"),
											[]any{
												alSym("i64->ptr"),
												[]any{
													alSym("+"),
													[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("reg")}, 56},
													[]any{alSym("shl"), alSym("rlen"), 4},
												},
											},
										},
									},
									[]any{alSym("store"), alSym("i64"), alSym("re"), 0, alSym("rid")},
									[]any{alSym("store"), alSym("i64"), alSym("re"), 8, alSym("rounded")},
								},
								[]any{
									alSym("store"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), alSym("reg")},
									64,
									[]any{alSym("+"), alSym("rlen"), 1},
								},
								[]any{
									alSym("store"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), alSym("reg")},
									48,
									[]any{alSym("+"), alSym("vres"), alSym("rounded")},
								},
								[]any{alSym("call-void"), "rt_lib_eb_unlock", alSym("reg")},
								[]any{
									alSym("store"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), alSym("out_res_id")},
									0,
									alSym("rid"),
								},
								[]any{alSym("ret"), 0},
							},
						},
					},
				},
			},
		},
	}
}

// R2 ext-bytes C-ABI VA release, quarantine_raw, state CAS, and private table reclaim routines.
// local
func xaAirRtPalExtBytesVaRel() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_lib_eb_reclaim_private",
			nil,
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("if"),
				[]any{
					alSym("!="),
					[]any{
						alSym("load-acq"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_ext_bytes_reg_ptr"}},
						0,
					},
					0,
				},
				[]any{alSym("ret")},
			},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("reg"), alSym("i64"), []any{alSym("sym-addr"), "rt_ext_bytes_default_reg"}}},
				[]any{alSym("call-void"), "rt_lib_eb_lock", alSym("reg")},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{
							alSym("=="),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("reg")}, 64},
							0,
						},
						[]any{
							alSym("=="),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("reg")}, 96},
							0,
						},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("rptr"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("reg")}, 56},
							},
							[]any{
								alSym("rcap"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("reg")}, 72},
							},
							[]any{
								alSym("fptr"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("reg")}, 88},
							},
							[]any{
								alSym("fcap"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("reg")}, 104},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("and"), []any{alSym("!="), alSym("rptr"), 0}, []any{alSym(">"), alSym("rcap"), 0}},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("_ur"),
										alSym("i64"),
										[]any{alSym("call"), "rt_pal_munmap_raw", alSym("rptr"), []any{alSym("shl"), alSym("rcap"), 4}},
									},
								},
								[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("reg")}, 56, 0},
								[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("reg")}, 72, 0},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("and"), []any{alSym("!="), alSym("fptr"), 0}, []any{alSym(">"), alSym("fcap"), 0}},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("_uf"),
										alSym("i64"),
										[]any{alSym("call"), "rt_pal_munmap_raw", alSym("fptr"), []any{alSym("*"), alSym("fcap"), 48}},
									},
								},
								[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("reg")}, 88, 0},
								[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("reg")}, 104, 0},
							},
						},
					},
				},
				[]any{alSym("call-void"), "rt_lib_eb_unlock", alSym("reg")},
				[]any{alSym("ret")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_lib_eb_mark_used",
			nil,
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("while"),
				[]any{alSym("=="), 1, 1},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("st"),
							alSym("i64"),
							[]any{
								alSym("load-acq"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_ext_bytes_state"}},
								0,
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), []any{alSym("and"), alSym("st"), 8}, 0},
						[]any{alSym("call-void"), "rt_pal_sched_yield_raw"},
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("and"), alSym("st"), 4}, 0},
							[]any{alSym("ret"), -1},
							[]any{
								alSym("if"),
								[]any{alSym("!="), []any{alSym("and"), alSym("st"), 2}, 0},
								[]any{alSym("ret"), 0},
								[]any{
									alSym("let-mv"),
									[]any{[]any{alSym("old"), alSym("i64")}, []any{alSym("ok"), alSym("b1")}},
									[]any{
										alSym("cas"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_ext_bytes_state"}},
										0,
										alSym("st"),
										[]any{alSym("or"), alSym("st"), 2},
									},
									[]any{alSym("if"), alSym("ok"), []any{alSym("ret"), 0}},
								},
							},
						},
					},
				},
			},
			[]any{alSym("ret"), -1},
		},
		[]any{
			alSym("routine"),
			"rt_lib_ext_bytes_va_release",
			[]any{[]any{alSym("res_id"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{alSym("if"), []any{alSym("=="), alSym("res_id"), 0}, []any{alSym("ret"), -1}},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("reg"), alSym("i64"), []any{alSym("call"), "rt_lib_eb_reg"}}},
				[]any{alSym("call-void"), "rt_lib_eb_lock", alSym("reg")},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("rp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("reg")}},
						[]any{alSym("rptr"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("rp"), 56}},
						[]any{alSym("rlen"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("rp"), 64}},
						[]any{alSym("i"), alSym("i64"), 0},
					},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("i"), alSym("rlen")},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("re"),
									alSym("ptr"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("rptr"), []any{alSym("shl"), alSym("i"), 4}}},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), []any{alSym("load"), alSym("i64"), alSym("re"), 0}, alSym("res_id")},
								[]any{
									alSym("let"),
									[]any{
										[]any{alSym("rounded"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("re"), 8}},
										[]any{alSym("last"), alSym("i64"), []any{alSym("-"), alSym("rlen"), 1}},
									},
									[]any{
										alSym("if"),
										[]any{alSym("<"), alSym("i"), alSym("last")},
										[]any{
											alSym("let"),
											[]any{
												[]any{
													alSym("le"),
													alSym("ptr"),
													[]any{
														alSym("i64->ptr"),
														[]any{alSym("+"), alSym("rptr"), []any{alSym("shl"), alSym("last"), 4}},
													},
												},
											},
											[]any{
												alSym("store"),
												alSym("i64"),
												alSym("re"),
												0,
												[]any{alSym("load"), alSym("i64"), alSym("le"), 0},
											},
											[]any{
												alSym("store"),
												alSym("i64"),
												alSym("re"),
												8,
												[]any{alSym("load"), alSym("i64"), alSym("le"), 8},
											},
										},
									},
									[]any{alSym("store"), alSym("i64"), alSym("rp"), 64, alSym("last")},
									[]any{
										alSym("store"),
										alSym("i64"),
										alSym("rp"),
										48,
										[]any{alSym("-"), []any{alSym("load"), alSym("i64"), alSym("rp"), 48}, alSym("rounded")},
									},
									[]any{alSym("call-void"), "rt_lib_eb_unlock", alSym("reg")},
									[]any{alSym("ret"), 0},
								},
							},
						},
						[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
					},
				},
				[]any{alSym("call-void"), "rt_lib_eb_unlock", alSym("reg")},
				[]any{alSym("ret"), -1},
			},
		},
		[]any{
			alSym("routine"),
			"rt_lib_ext_bytes_va_quarantine_raw",
			[]any{
				[]any{alSym("res_id"), alSym("i64")},
				[]any{alSym("foot_lo"), alSym("i64")},
				[]any{alSym("foot_hi"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym("=="), alSym("res_id"), 0},
					[]any{alSym("u>="), alSym("foot_lo"), alSym("foot_hi")},
				},
				[]any{alSym("ret"), -1},
			},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("reg"), alSym("i64"), []any{alSym("call"), "rt_lib_eb_reg"}}},
				[]any{alSym("call-void"), "rt_lib_eb_lock", alSym("reg")},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("rp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("reg")}},
						[]any{alSym("rptr"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("rp"), 56}},
						[]any{alSym("rlen"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("rp"), 64}},
						[]any{alSym("i"), alSym("i64"), 0},
					},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("i"), alSym("rlen")},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("re"),
									alSym("ptr"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("rptr"), []any{alSym("shl"), alSym("i"), 4}}},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), []any{alSym("load"), alSym("i64"), alSym("re"), 0}, alSym("res_id")},
								[]any{
									alSym("let"),
									[]any{
										[]any{alSym("rounded"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("re"), 8}},
										[]any{alSym("last"), alSym("i64"), []any{alSym("-"), alSym("rlen"), 1}},
									},
									[]any{
										alSym("if"),
										[]any{alSym("!="), []any{alSym("-"), alSym("foot_hi"), alSym("foot_lo")}, alSym("rounded")},
										[]any{
											alSym("progn"),
											[]any{alSym("call-void"), "rt_lib_eb_unlock", alSym("reg")},
											[]any{alSym("ret"), -1},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("<"), alSym("i"), alSym("last")},
										[]any{
											alSym("let"),
											[]any{
												[]any{
													alSym("le"),
													alSym("ptr"),
													[]any{
														alSym("i64->ptr"),
														[]any{alSym("+"), alSym("rptr"), []any{alSym("shl"), alSym("last"), 4}},
													},
												},
											},
											[]any{
												alSym("store"),
												alSym("i64"),
												alSym("re"),
												0,
												[]any{alSym("load"), alSym("i64"), alSym("le"), 0},
											},
											[]any{
												alSym("store"),
												alSym("i64"),
												alSym("re"),
												8,
												[]any{alSym("load"), alSym("i64"), alSym("le"), 8},
											},
										},
									},
									[]any{alSym("store"), alSym("i64"), alSym("rp"), 64, alSym("last")},
									[]any{
										alSym("let*"),
										[]any{
											[]any{alSym("flen"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("rp"), 96}},
											[]any{
												alSym("fe"),
												alSym("ptr"),
												[]any{
													alSym("i64->ptr"),
													[]any{
														alSym("+"),
														[]any{alSym("load"), alSym("i64"), alSym("rp"), 88},
														[]any{alSym("*"), alSym("flen"), 48},
													},
												},
											},
										},
										[]any{alSym("store"), alSym("i64"), alSym("fe"), 0, 0},
										[]any{alSym("store"), alSym("i64"), alSym("fe"), 8, 0},
										[]any{alSym("store"), alSym("i64"), alSym("fe"), 16, alSym("foot_lo")},
										[]any{alSym("store"), alSym("i64"), alSym("fe"), 24, alSym("foot_hi")},
										[]any{alSym("store"), alSym("i64"), alSym("fe"), 32, alSym("rounded")},
										[]any{alSym("store"), alSym("i64"), alSym("fe"), 40, 13},
										[]any{alSym("store"), alSym("i64"), alSym("rp"), 96, []any{alSym("+"), alSym("flen"), 1}},
									},
									[]any{alSym("call-void"), "rt_lib_eb_unlock", alSym("reg")},
									[]any{alSym("ret"), 0},
								},
							},
						},
						[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
					},
				},
				[]any{alSym("call-void"), "rt_lib_eb_unlock", alSym("reg")},
				[]any{alSym("ret"), -1},
			},
		},
	}
}

// R2 ext-bytes per-TC slot preparation and C-ABI register routine.
// local
func xaAirRtPalExtBytesReg() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_lib_eb_prep_slot",
			[]any{[]any{alSym("tc"), alSym("i64")}, []any{alSym("reg"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("oid"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 73728}},
							0,
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("oid"), 0},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("got"), alSym("i64"), 0}},
						[]any{
							alSym("while"),
							[]any{alSym("=="), alSym("got"), 0},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("cur"),
										alSym("i64"),
										[]any{
											alSym("load-acq"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("reg"), 24}},
											0,
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("or"), []any{alSym("=="), alSym("cur"), 0}, []any{alSym("=="), alSym("cur"), -1}},
									[]any{alSym("ret"), -8},
								},
								[]any{
									alSym("let-mv"),
									[]any{[]any{alSym("old"), alSym("i64")}, []any{alSym("ok"), alSym("b1")}},
									[]any{
										alSym("cas"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("reg"), 24}},
										0,
										alSym("cur"),
										[]any{alSym("+"), alSym("cur"), 1},
									},
									[]any{alSym("if"), alSym("ok"), []any{alSym("set!"), alSym("got"), alSym("cur")}},
								},
							},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 73728}},
							0,
							alSym("got"),
						},
					},
				},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("tptr"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 73736}},
							0,
						},
					},
					[]any{
						alSym("tcap"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 73744}},
							0,
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("tptr"), 0},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("nb"), alSym("i64"), []any{alSym("call"), "rt_pal_mmap_anon_raw", 4096}}},
						[]any{
							alSym("if"),
							[]any{alSym("or"), []any{alSym("<="), alSym("nb"), 0}, []any{alSym("u>"), alSym("nb"), -4096}},
							[]any{alSym("ret"), -3},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 73736}},
							0,
							alSym("nb"),
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 73744}},
							0,
							64,
						},
						[]any{alSym("ret"), 0},
					},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("i"), alSym("i64"), 0}},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("i"), alSym("tcap")},
						[]any{
							alSym("if"),
							[]any{
								alSym("=="),
								[]any{
									alSym("and"),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tptr"), []any{alSym("shl"), alSym("i"), 6}}},
										0,
									},
									255,
								},
								0,
							},
							[]any{alSym("ret"), alSym("i")},
						},
						[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
					},
				},
				[]any{alSym("if"), []any{alSym(">="), alSym("tcap"), 4096}, []any{alSym("ret"), -14}},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("ncap"), alSym("i64"), []any{alSym("shl"), alSym("tcap"), 1}},
						[]any{
							alSym("nb"),
							alSym("i64"),
							[]any{alSym("call"), "rt_pal_mmap_anon_raw", []any{alSym("shl"), alSym("ncap"), 6}},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("or"), []any{alSym("<="), alSym("nb"), 0}, []any{alSym("u>"), alSym("nb"), -4096}},
						[]any{alSym("ret"), -3},
					},
					[]any{
						alSym("memcpy"),
						[]any{alSym("i64->ptr"), alSym("nb")},
						[]any{alSym("i64->ptr"), alSym("tptr")},
						[]any{alSym("shl"), alSym("tcap"), 6},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("_u"),
								alSym("i64"),
								[]any{alSym("call"), "rt_pal_munmap_raw", alSym("tptr"), []any{alSym("shl"), alSym("tcap"), 6}},
							},
						},
						[]any{alSym("progn")},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 73736}},
						0,
						alSym("nb"),
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 73744}},
						0,
						alSym("ncap"),
					},
					[]any{alSym("ret"), alSym("tcap")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_lib_eb_check_overlap",
			[]any{
				[]any{alSym("reg"), alSym("i64")},
				[]any{alSym("tc_oid"), alSym("i64")},
				[]any{alSym("foot_lo"), alSym("i64")},
				[]any{alSym("foot_hi"), alSym("i64")},
				[]any{alSym("umode"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("rp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("reg")}},
					[]any{alSym("fptr"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("rp"), 88}},
					[]any{alSym("flen"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("rp"), 96}},
					[]any{alSym("i"), alSym("i64"), 0},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("i"), alSym("flen")},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("fe"),
								alSym("ptr"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("fptr"), []any{alSym("*"), alSym("i"), 48}}},
							},
							[]any{alSym("elo"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("fe"), 16}},
							[]any{alSym("ehi"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("fe"), 24}},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("u<"), alSym("foot_lo"), alSym("ehi")},
								[]any{alSym("u<"), alSym("elo"), alSym("foot_hi")},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("umode"), 1},
								[]any{alSym("ret"), -7},
								[]any{
									alSym("let*"),
									[]any{
										[]any{alSym("ms"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("fe"), 40}},
										[]any{alSym("em"), alSym("i64"), []any{alSym("and"), alSym("ms"), 3}},
										[]any{alSym("es"), alSym("i64"), []any{alSym("and"), []any{alSym("shr"), alSym("ms"), 2}, 3}},
									},
									[]any{
										alSym("if"),
										[]any{
											alSym("or"),
											[]any{alSym("=="), alSym("em"), 1},
											[]any{alSym("=="), alSym("es"), 3},
											[]any{alSym("=="), []any{alSym("load"), alSym("i64"), alSym("fe"), 0}, alSym("tc_oid")},
										},
										[]any{alSym("ret"), -7},
									},
								},
							},
						},
					},
					[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
				},
				[]any{alSym("ret"), 0},
			},
		},
		[]any{
			alSym("routine"),
			"rt_lib_ext_bytes_register",
			[]any{
				[]any{alSym("base"), alSym("i64")},
				[]any{alSym("blen"), alSym("i64")},
				[]any{alSym("owner_tag"), alSym("i64")},
				[]any{alSym("umode_raw"), alSym("i64")},
				[]any{alSym("res_id"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("umode"), alSym("i64"), []any{alSym("and"), alSym("umode_raw"), 4294967295}}},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("=="), alSym("base"), 0},
						[]any{alSym("<="), alSym("blen"), 0},
						[]any{alSym("u>"), alSym("blen"), 1073741824},
						[]any{
							alSym("and"),
							[]any{alSym("!="), alSym("umode"), 0},
							[]any{alSym("!="), alSym("umode"), 1},
						},
					},
					[]any{alSym("ret"), -1},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("call"), "rt_lib_eb_mark_used"}, 0},
					[]any{alSym("ret"), -1},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("tc"), alSym("i64"), []any{alSym("call"), "rt_lib_eb_get_tc"}}},
					[]any{alSym("if"), []any{alSym("=="), alSym("tc"), 0}, []any{alSym("ret"), -1}},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("pg"), alSym("i64"), []any{alSym("call"), "rt_lib_eb_pagesz"}},
							[]any{alSym("pm"), alSym("i64"), []any{alSym("-"), alSym("pg"), 1}},
							[]any{alSym("va_chg"), alSym("i64"), 0},
							[]any{alSym("foot_hi"), alSym("i64"), 0},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("umode"), 1},
							[]any{
								alSym("progn"),
								[]any{alSym("if"), []any{alSym("=="), alSym("res_id"), 0}, []any{alSym("ret"), -1}},
								[]any{
									alSym("if"),
									[]any{alSym("!="), []any{alSym("and"), alSym("base"), alSym("pm")}, 0},
									[]any{alSym("ret"), -6},
								},
								[]any{
									alSym("if"),
									[]any{alSym("u>"), alSym("blen"), []any{alSym("-"), -1, alSym("pm")}},
									[]any{alSym("ret"), -5},
								},
								[]any{
									alSym("set!"),
									alSym("va_chg"),
									[]any{
										alSym("and"),
										[]any{alSym("+"), alSym("blen"), alSym("pm")},
										[]any{alSym("xor"), alSym("pm"), -1},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("u>"), alSym("va_chg"), []any{alSym("-"), -1, alSym("base")}},
									[]any{alSym("ret"), -5},
								},
								[]any{alSym("set!"), alSym("foot_hi"), []any{alSym("+"), alSym("base"), alSym("va_chg")}},
							},
							[]any{
								alSym("progn"),
								[]any{alSym("if"), []any{alSym("!="), alSym("res_id"), 0}, []any{alSym("ret"), -1}},
								[]any{
									alSym("if"),
									[]any{alSym("u>"), alSym("blen"), []any{alSym("-"), -1, alSym("base")}},
									[]any{alSym("ret"), -5},
								},
								[]any{alSym("set!"), alSym("foot_hi"), []any{alSym("+"), alSym("base"), alSym("blen")}},
							},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{alSym("reg"), alSym("i64"), []any{alSym("call"), "rt_lib_eb_reg"}},
								[]any{
									alSym("sidx"),
									alSym("i64"),
									[]any{alSym("call"), "rt_lib_eb_prep_slot", alSym("tc"), alSym("reg")},
								},
							},
							[]any{alSym("if"), []any{alSym("<"), alSym("sidx"), 0}, []any{alSym("ret"), alSym("sidx")}},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("tc_oid"),
										alSym("i64"),
										[]any{
											alSym("load"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 73728}},
											0,
										},
									},
									[]any{alSym("ridx"), alSym("i64"), -1},
								},
								[]any{alSym("call-void"), "rt_lib_eb_lock", alSym("reg")},
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("umode"), 1},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("rptr"),
												alSym("i64"),
												[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("reg")}, 56},
											},
											[]any{
												alSym("rlen"),
												alSym("i64"),
												[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("reg")}, 64},
											},
											[]any{alSym("ri"), alSym("i64"), 0},
										},
										[]any{
											alSym("while"),
											[]any{alSym("<"), alSym("ri"), alSym("rlen")},
											[]any{
												alSym("let"),
												[]any{
													[]any{
														alSym("re"),
														alSym("ptr"),
														[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("rptr"), []any{alSym("shl"), alSym("ri"), 4}}},
													},
												},
												[]any{
													alSym("if"),
													[]any{alSym("=="), []any{alSym("load"), alSym("i64"), alSym("re"), 0}, alSym("res_id")},
													[]any{
														alSym("progn"),
														[]any{
															alSym("if"),
															[]any{alSym("=="), []any{alSym("load"), alSym("i64"), alSym("re"), 8}, alSym("va_chg")},
															[]any{alSym("set!"), alSym("ridx"), alSym("ri")},
														},
														[]any{alSym("break")},
													},
												},
											},
											[]any{alSym("set!"), alSym("ri"), []any{alSym("+"), alSym("ri"), 1}},
										},
										[]any{
											alSym("if"),
											[]any{alSym("<"), alSym("ridx"), 0},
											[]any{
												alSym("progn"),
												[]any{alSym("call-void"), "rt_lib_eb_unlock", alSym("reg")},
												[]any{alSym("ret"), -1},
											},
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("!="),
										[]any{
											alSym("call"),
											"rt_lib_eb_check_overlap",
											alSym("reg"),
											alSym("tc_oid"),
											alSym("base"),
											alSym("foot_hi"),
											alSym("umode"),
										},
										0,
									},
									[]any{
										alSym("progn"),
										[]any{alSym("call-void"), "rt_lib_eb_unlock", alSym("reg")},
										[]any{alSym("ret"), -7},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("umode"), 0},
									[]any{
										alSym("if"),
										[]any{
											alSym("!="),
											[]any{
												alSym("call"),
												"rt_lib_eb_ensure_f_cap",
												alSym("reg"),
												[]any{
													alSym("+"),
													[]any{
														alSym("+"),
														[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("reg")}, 96},
														[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("reg")}, 64},
													},
													1,
												},
											},
											0,
										},
										[]any{
											alSym("progn"),
											[]any{alSym("call-void"), "rt_lib_eb_unlock", alSym("reg")},
											[]any{alSym("ret"), -3},
										},
									},
								},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("gen"),
											alSym("i64"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("reg")}, 32},
										},
									},
									[]any{
										alSym("if"),
										[]any{
											alSym("or"),
											[]any{alSym("=="), alSym("gen"), 0},
											[]any{alSym("u>="), alSym("gen"), 281474976710655},
										},
										[]any{
											alSym("progn"),
											[]any{alSym("call-void"), "rt_lib_eb_unlock", alSym("reg")},
											[]any{alSym("ret"), -9},
										},
									},
									[]any{
										alSym("store"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), alSym("reg")},
										32,
										[]any{alSym("+"), alSym("gen"), 1},
									},
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("umode"), 1},
										[]any{
											alSym("let*"),
											[]any{
												[]any{
													alSym("rptr"),
													alSym("i64"),
													[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("reg")}, 56},
												},
												[]any{
													alSym("last"),
													alSym("i64"),
													[]any{
														alSym("-"),
														[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("reg")}, 64},
														1,
													},
												},
											},
											[]any{
												alSym("if"),
												[]any{alSym("<"), alSym("ridx"), alSym("last")},
												[]any{
													alSym("let"),
													[]any{
														[]any{
															alSym("re"),
															alSym("ptr"),
															[]any{
																alSym("i64->ptr"),
																[]any{alSym("+"), alSym("rptr"), []any{alSym("shl"), alSym("ridx"), 4}},
															},
														},
														[]any{
															alSym("le"),
															alSym("ptr"),
															[]any{
																alSym("i64->ptr"),
																[]any{alSym("+"), alSym("rptr"), []any{alSym("shl"), alSym("last"), 4}},
															},
														},
													},
													[]any{
														alSym("store"),
														alSym("i64"),
														alSym("re"),
														0,
														[]any{alSym("load"), alSym("i64"), alSym("le"), 0},
													},
													[]any{
														alSym("store"),
														alSym("i64"),
														alSym("re"),
														8,
														[]any{alSym("load"), alSym("i64"), alSym("le"), 8},
													},
												},
											},
											[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("reg")}, 64, alSym("last")},
										},
									},
									[]any{
										alSym("let*"),
										[]any{
											[]any{
												alSym("flen"),
												alSym("i64"),
												[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("reg")}, 96},
											},
											[]any{
												alSym("fe"),
												alSym("ptr"),
												[]any{
													alSym("i64->ptr"),
													[]any{
														alSym("+"),
														[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("reg")}, 88},
														[]any{alSym("*"), alSym("flen"), 48},
													},
												},
											},
										},
										[]any{alSym("store"), alSym("i64"), alSym("fe"), 0, alSym("tc_oid")},
										[]any{alSym("store"), alSym("i64"), alSym("fe"), 8, alSym("sidx")},
										[]any{alSym("store"), alSym("i64"), alSym("fe"), 16, alSym("base")},
										[]any{alSym("store"), alSym("i64"), alSym("fe"), 24, alSym("foot_hi")},
										[]any{alSym("store"), alSym("i64"), alSym("fe"), 32, alSym("va_chg")},
										[]any{alSym("store"), alSym("i64"), alSym("fe"), 40, alSym("umode")},
										[]any{
											alSym("store"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), alSym("reg")},
											96,
											[]any{alSym("+"), alSym("flen"), 1},
										},
									},
									[]any{alSym("call-void"), "rt_lib_eb_unlock", alSym("reg")},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("sl"),
												alSym("ptr"),
												[]any{
													alSym("i64->ptr"),
													[]any{
														alSym("+"),
														[]any{
															alSym("load"),
															alSym("i64"),
															[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 73736}},
															0,
														},
														[]any{alSym("shl"), alSym("sidx"), 6},
													},
												},
											},
										},
										[]any{alSym("store"), alSym("i64"), alSym("sl"), 8, alSym("base")},
										[]any{alSym("store"), alSym("i64"), alSym("sl"), 16, alSym("blen")},
										[]any{alSym("store"), alSym("i64"), alSym("sl"), 24, 1},
										[]any{alSym("store"), alSym("i64"), alSym("sl"), 32, alSym("owner_tag")},
										[]any{alSym("store"), alSym("i64"), alSym("sl"), 40, alSym("umode")},
										[]any{alSym("store"), alSym("i64"), alSym("sl"), 48, alSym("va_chg")},
										[]any{alSym("store"), alSym("i64"), alSym("sl"), 56, 0},
										[]any{
											alSym("store"),
											alSym("i64"),
											alSym("sl"),
											0,
											[]any{alSym("or"), []any{alSym("shl"), alSym("gen"), 8}, 1},
										},
									},
									[]any{
										alSym("store"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 73752}},
										0,
										[]any{
											alSym("+"),
											[]any{
												alSym("load"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 73752}},
												0,
											},
											1,
										},
									},
									[]any{alSym("ret"), []any{alSym("or"), []any{alSym("shl"), alSym("gen"), 12}, alSym("sidx")}},
								},
							},
						},
					},
				},
			},
		},
	}
}

// R2 ext-bytes C-ABI pin, unpin, revoke, force_revoke_tag, and force_revoke_thread routines.
// local
func xaAirRtPalExtBytesRevoke() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_lib_eb_f_update",
			[]any{
				[]any{alSym("reg"), alSym("i64")},
				[]any{alSym("tc_oid"), alSym("i64")},
				[]any{alSym("sidx"), alSym("i64")},
				[]any{alSym("op"), alSym("i64")},
				[]any{alSym("new_st"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{alSym("call-void"), "rt_lib_eb_lock", alSym("reg")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("rp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("reg")}},
					[]any{alSym("fptr"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("rp"), 88}},
					[]any{alSym("flen"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("rp"), 96}},
					[]any{alSym("i"), alSym("i64"), 0},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("i"), alSym("flen")},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("fe"),
								alSym("ptr"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("fptr"), []any{alSym("*"), alSym("i"), 48}}},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("=="), []any{alSym("load"), alSym("i64"), alSym("fe"), 0}, alSym("tc_oid")},
								[]any{alSym("=="), []any{alSym("load"), alSym("i64"), alSym("fe"), 8}, alSym("sidx")},
							},
							[]any{
								alSym("progn"),
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("op"), 0},
									[]any{
										alSym("store"),
										alSym("i64"),
										alSym("fe"),
										40,
										[]any{
											alSym("or"),
											[]any{alSym("and"), []any{alSym("load"), alSym("i64"), alSym("fe"), 40}, 3},
											[]any{alSym("shl"), alSym("new_st"), 2},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("op"), 1},
										[]any{
											alSym("let"),
											[]any{
												[]any{alSym("vc"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("fe"), 32}},
												[]any{alSym("last"), alSym("i64"), []any{alSym("-"), alSym("flen"), 1}},
											},
											[]any{
												alSym("store"),
												alSym("i64"),
												alSym("rp"),
												48,
												[]any{alSym("-"), []any{alSym("load"), alSym("i64"), alSym("rp"), 48}, alSym("vc")},
											},
											[]any{
												alSym("if"),
												[]any{alSym("<"), alSym("i"), alSym("last")},
												[]any{
													alSym("memcpy"),
													alSym("fe"),
													[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("fptr"), []any{alSym("*"), alSym("last"), 48}}},
													48,
												},
											},
											[]any{alSym("store"), alSym("i64"), alSym("rp"), 96, alSym("last")},
										},
										[]any{
											alSym("progn"),
											[]any{alSym("store"), alSym("i64"), alSym("fe"), 0, 0},
											[]any{alSym("store"), alSym("i64"), alSym("fe"), 8, 0},
											[]any{
												alSym("store"),
												alSym("i64"),
												alSym("fe"),
												40,
												[]any{
													alSym("or"),
													[]any{alSym("and"), []any{alSym("load"), alSym("i64"), alSym("fe"), 40}, 3},
													12,
												},
											},
										},
									},
								},
								[]any{alSym("break")},
							},
						},
					},
					[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
				},
			},
			[]any{alSym("call-void"), "rt_lib_eb_unlock", alSym("reg")},
			[]any{alSym("ret")},
		},
		[]any{
			alSym("routine"),
			"rt_lib_eb_revoke_slot",
			[]any{
				[]any{alSym("tc"), alSym("i64")},
				[]any{alSym("sidx"), alSym("i64")},
				[]any{alSym("force_p"), alSym("i64")},
				[]any{alSym("quar_p"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("tptr"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 73736}},
							0,
						},
					},
					[]any{
						alSym("sl_a"),
						alSym("i64"),
						[]any{alSym("+"), alSym("tptr"), []any{alSym("shl"), alSym("sidx"), 6}},
					},
					[]any{
						alSym("sg"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sl_a")}, 0},
					},
					[]any{alSym("st"), alSym("i64"), []any{alSym("and"), alSym("sg"), 255}},
					[]any{alSym("gen"), alSym("i64"), []any{alSym("shr"), alSym("sg"), 8}},
					[]any{
						alSym("tc_oid"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 73728}},
							0,
						},
					},
					[]any{alSym("reg"), alSym("i64"), []any{alSym("call"), "rt_lib_eb_reg"}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("st"), 1},
					[]any{
						alSym("progn"),
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("=="), alSym("force_p"), 0},
								[]any{
									alSym("!="),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sl_a")}, 24},
									0,
								},
							},
							[]any{alSym("ret"), -11},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), alSym("sl_a")},
							0,
							[]any{alSym("or"), []any{alSym("shl"), alSym("gen"), 8}, 2},
						},
						[]any{
							alSym("call-void"),
							"rt_lib_eb_f_update",
							alSym("reg"),
							alSym("tc_oid"),
							alSym("sidx"),
							0,
							1,
						},
					},
					[]any{alSym("if"), []any{alSym("!="), alSym("st"), 3}, []any{alSym("ret"), -12}},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("bptr"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sl_a")}, 8},
						},
						[]any{
							alSym("mlen"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sl_a")}, 16},
						},
						[]any{
							alSym("umode"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sl_a")}, 40},
						},
						[]any{
							alSym("rc"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("umode"), 1},
								[]any{alSym("call"), "rt_pal_munmap_raw", alSym("bptr"), alSym("mlen")},
								0,
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("rc"), 0},
						[]any{
							alSym("progn"),
							[]any{
								alSym("call-void"),
								"rt_lib_eb_f_update",
								alSym("reg"),
								alSym("tc_oid"),
								alSym("sidx"),
								1,
								0,
							},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("sl"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("sl_a")}}},
								[]any{alSym("store"), alSym("i64"), alSym("sl"), 0, []any{alSym("shl"), alSym("gen"), 8}},
								[]any{alSym("store"), alSym("i64"), alSym("sl"), 8, 0},
								[]any{alSym("store"), alSym("i64"), alSym("sl"), 16, 0},
								[]any{alSym("store"), alSym("i64"), alSym("sl"), 24, 0},
								[]any{alSym("store"), alSym("i64"), alSym("sl"), 32, 0},
								[]any{alSym("store"), alSym("i64"), alSym("sl"), 40, 0},
								[]any{alSym("store"), alSym("i64"), alSym("sl"), 48, 0},
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 73752}},
								0,
								[]any{
									alSym("-"),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 73752}},
										0,
									},
									1,
								},
							},
							[]any{alSym("ret"), 0},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("quar_p"), 0},
						[]any{
							alSym("progn"),
							[]any{
								alSym("call-void"),
								"rt_lib_eb_f_update",
								alSym("reg"),
								alSym("tc_oid"),
								alSym("sidx"),
								2,
								3,
							},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("sl"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("sl_a")}}},
								[]any{alSym("store"), alSym("i64"), alSym("sl"), 0, []any{alSym("shl"), alSym("gen"), 8}},
								[]any{alSym("store"), alSym("i64"), alSym("sl"), 8, 0},
								[]any{alSym("store"), alSym("i64"), alSym("sl"), 16, 0},
								[]any{alSym("store"), alSym("i64"), alSym("sl"), 24, 0},
								[]any{alSym("store"), alSym("i64"), alSym("sl"), 32, 0},
								[]any{alSym("store"), alSym("i64"), alSym("sl"), 40, 0},
								[]any{alSym("store"), alSym("i64"), alSym("sl"), 48, 0},
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 73752}},
								0,
								[]any{
									alSym("-"),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 73752}},
										0,
									},
									1,
								},
							},
							[]any{alSym("ret"), -13},
						},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), alSym("sl_a")},
						0,
						[]any{alSym("or"), []any{alSym("shl"), alSym("gen"), 8}, 3},
					},
					[]any{
						alSym("call-void"),
						"rt_lib_eb_f_update",
						alSym("reg"),
						alSym("tc_oid"),
						alSym("sidx"),
						0,
						2,
					},
					[]any{alSym("ret"), -13},
				},
			},
		},
	}
}

// R2 ext-bytes C-ABI pin, unpin, revoke, force_revoke_tag, and force_revoke_thread public entrypoints.
// local
func xaAirRtPalExtBytesRevokeApi() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_lib_ext_bytes_pin",
			[]any{[]any{alSym("tok"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("tc"), alSym("i64"), []any{alSym("call"), "rt_lib_eb_peek_tc"}}},
				[]any{
					alSym("if"),
					[]any{alSym("or"), []any{alSym("<="), alSym("tc"), 0}, []any{alSym("<="), alSym("tok"), 0}},
					[]any{alSym("ret"), -12},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("sidx"), alSym("i64"), []any{alSym("and"), alSym("tok"), 4095}},
						[]any{alSym("gen"), alSym("i64"), []any{alSym("shr"), alSym("tok"), 12}},
						[]any{
							alSym("tptr"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 73736}},
								0,
							},
						},
						[]any{
							alSym("tcap"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 73744}},
								0,
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("=="), alSym("tptr"), 0},
							[]any{alSym("u>="), alSym("sidx"), alSym("tcap")},
						},
						[]any{alSym("ret"), -12},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("sl"),
								alSym("ptr"),
								[]any{
									alSym("i64->ptr"),
									[]any{alSym("+"), alSym("tptr"), []any{alSym("shl"), alSym("sidx"), 6}},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("!="),
								[]any{alSym("load"), alSym("i64"), alSym("sl"), 0},
								[]any{alSym("or"), []any{alSym("shl"), alSym("gen"), 8}, 1},
							},
							[]any{alSym("ret"), -12},
						},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("pc"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("sl"), 24}}},
							[]any{alSym("if"), []any{alSym("=="), alSym("pc"), -1}, []any{alSym("ret"), -5}},
							[]any{alSym("store"), alSym("i64"), alSym("sl"), 24, []any{alSym("+"), alSym("pc"), 1}},
							[]any{alSym("ret"), 0},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_lib_ext_bytes_unpin",
			[]any{[]any{alSym("tok"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("tc"), alSym("i64"), []any{alSym("call"), "rt_lib_eb_peek_tc"}}},
				[]any{
					alSym("if"),
					[]any{alSym("or"), []any{alSym("<="), alSym("tc"), 0}, []any{alSym("<="), alSym("tok"), 0}},
					[]any{alSym("ret"), -12},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("sidx"), alSym("i64"), []any{alSym("and"), alSym("tok"), 4095}},
						[]any{alSym("gen"), alSym("i64"), []any{alSym("shr"), alSym("tok"), 12}},
						[]any{
							alSym("tptr"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 73736}},
								0,
							},
						},
						[]any{
							alSym("tcap"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 73744}},
								0,
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("=="), alSym("tptr"), 0},
							[]any{alSym("u>="), alSym("sidx"), alSym("tcap")},
						},
						[]any{alSym("ret"), -12},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("sl"),
								alSym("ptr"),
								[]any{
									alSym("i64->ptr"),
									[]any{alSym("+"), alSym("tptr"), []any{alSym("shl"), alSym("sidx"), 6}},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("!="),
								[]any{alSym("load"), alSym("i64"), alSym("sl"), 0},
								[]any{alSym("or"), []any{alSym("shl"), alSym("gen"), 8}, 1},
							},
							[]any{alSym("ret"), -12},
						},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("pc"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("sl"), 24}}},
							[]any{alSym("if"), []any{alSym("=="), alSym("pc"), 0}, []any{alSym("ret"), -5}},
							[]any{alSym("store"), alSym("i64"), alSym("sl"), 24, []any{alSym("-"), alSym("pc"), 1}},
							[]any{alSym("ret"), 0},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_lib_ext_bytes_revoke",
			[]any{[]any{alSym("tok"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("tc"), alSym("i64"), []any{alSym("call"), "rt_lib_eb_peek_tc"}}},
				[]any{alSym("if"), []any{alSym("<"), alSym("tc"), 0}, []any{alSym("ret"), -1}},
				[]any{alSym("if"), []any{alSym("=="), alSym("tc"), 0}, []any{alSym("ret"), -12}},
				[]any{
					alSym("if"),
					[]any{
						alSym("!="),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 70040}},
							0,
						},
						0,
					},
					[]any{alSym("ret"), -10},
				},
				[]any{alSym("if"), []any{alSym("<="), alSym("tok"), 0}, []any{alSym("ret"), -12}},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("sidx"), alSym("i64"), []any{alSym("and"), alSym("tok"), 4095}},
						[]any{alSym("gen"), alSym("i64"), []any{alSym("shr"), alSym("tok"), 12}},
						[]any{
							alSym("tptr"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 73736}},
								0,
							},
						},
						[]any{
							alSym("tcap"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 73744}},
								0,
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("=="), alSym("tptr"), 0},
							[]any{alSym("u>="), alSym("sidx"), alSym("tcap")},
						},
						[]any{alSym("ret"), -12},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("sg"),
								alSym("i64"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{
										alSym("i64->ptr"),
										[]any{alSym("+"), alSym("tptr"), []any{alSym("shl"), alSym("sidx"), 6}},
									},
									0,
								},
							},
							[]any{alSym("st"), alSym("i64"), []any{alSym("and"), alSym("sg"), 255}},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("!="), []any{alSym("shr"), alSym("sg"), 8}, alSym("gen")},
								[]any{alSym("and"), []any{alSym("!="), alSym("st"), 1}, []any{alSym("!="), alSym("st"), 3}},
							},
							[]any{alSym("ret"), -12},
						},
						[]any{alSym("tailcall"), "rt_lib_eb_revoke_slot", alSym("tc"), alSym("sidx"), 0, 0},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_lib_ext_bytes_force_revoke_tag",
			[]any{[]any{alSym("owner_tag"), alSym("i64")}, []any{alSym("flags_raw"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("flags"), alSym("i64"), []any{alSym("and"), alSym("flags_raw"), 4294967295}}},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("!="), alSym("flags"), 0},
						[]any{alSym("!="), alSym("flags"), 1},
					},
					[]any{alSym("ret"), -1},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("tc"), alSym("i64"), []any{alSym("call"), "rt_lib_eb_peek_tc"}}},
					[]any{alSym("if"), []any{alSym("<"), alSym("tc"), 0}, []any{alSym("ret"), -1}},
					[]any{alSym("if"), []any{alSym("=="), alSym("tc"), 0}, []any{alSym("ret"), 0}},
					[]any{
						alSym("if"),
						[]any{
							alSym("!="),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 70040}},
								0,
							},
							0,
						},
						[]any{alSym("ret"), -10},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("tptr"),
								alSym("i64"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 73736}},
									0,
								},
							},
							[]any{
								alSym("tcap"),
								alSym("i64"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 73744}},
									0,
								},
							},
							[]any{alSym("i"), alSym("i64"), 0},
							[]any{alSym("res"), alSym("i64"), 0},
						},
						[]any{alSym("if"), []any{alSym("=="), alSym("tptr"), 0}, []any{alSym("ret"), 0}},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("i"), alSym("tcap")},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("sl"),
										alSym("ptr"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tptr"), []any{alSym("shl"), alSym("i"), 6}}},
									},
									[]any{
										alSym("st"),
										alSym("i64"),
										[]any{alSym("and"), []any{alSym("load"), alSym("i64"), alSym("sl"), 0}, 255},
									},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{alSym("or"), []any{alSym("=="), alSym("st"), 1}, []any{alSym("=="), alSym("st"), 3}},
										[]any{alSym("=="), []any{alSym("load"), alSym("i64"), alSym("sl"), 32}, alSym("owner_tag")},
									},
									[]any{
										alSym("if"),
										[]any{
											alSym("!="),
											[]any{alSym("call"), "rt_lib_eb_revoke_slot", alSym("tc"), alSym("i"), 1, alSym("flags")},
											0,
										},
										[]any{alSym("set!"), alSym("res"), -13},
									},
								},
							},
							[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
						},
						[]any{alSym("ret"), alSym("res")},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_lib_ext_bytes_force_revoke_thread",
			[]any{[]any{alSym("flags_raw"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("flags"), alSym("i64"), []any{alSym("and"), alSym("flags_raw"), 4294967295}}},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("!="), alSym("flags"), 0},
						[]any{alSym("!="), alSym("flags"), 1},
					},
					[]any{alSym("ret"), -1},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("tc"), alSym("i64"), []any{alSym("call"), "rt_lib_eb_peek_tc"}}},
					[]any{alSym("if"), []any{alSym("<"), alSym("tc"), 0}, []any{alSym("ret"), -1}},
					[]any{alSym("if"), []any{alSym("=="), alSym("tc"), 0}, []any{alSym("ret"), 0}},
					[]any{
						alSym("if"),
						[]any{
							alSym("!="),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 70040}},
								0,
							},
							0,
						},
						[]any{alSym("ret"), -10},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("tptr"),
								alSym("i64"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 73736}},
									0,
								},
							},
							[]any{
								alSym("tcap"),
								alSym("i64"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 73744}},
									0,
								},
							},
							[]any{alSym("i"), alSym("i64"), 0},
							[]any{alSym("res"), alSym("i64"), 0},
						},
						[]any{alSym("if"), []any{alSym("=="), alSym("tptr"), 0}, []any{alSym("ret"), 0}},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("i"), alSym("tcap")},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("sl"),
										alSym("ptr"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tptr"), []any{alSym("shl"), alSym("i"), 6}}},
									},
									[]any{
										alSym("st"),
										alSym("i64"),
										[]any{alSym("and"), []any{alSym("load"), alSym("i64"), alSym("sl"), 0}, 255},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("or"), []any{alSym("=="), alSym("st"), 1}, []any{alSym("=="), alSym("st"), 3}},
									[]any{
										alSym("if"),
										[]any{
											alSym("!="),
											[]any{alSym("call"), "rt_lib_eb_revoke_slot", alSym("tc"), alSym("i"), 1, alSym("flags")},
											0,
										},
										[]any{alSym("set!"), alSym("res"), -13},
									},
								},
							},
							[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
						},
						[]any{alSym("ret"), alSym("res")},
					},
				},
			},
		},
	}
}

// No-TC page-safe SIMD c-str length and single-byte scan helpers for zero-copy export-c leaves.
// local
func xaAirRtPalLibCstrLenByte() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_lib_cstr_len",
			[]any{[]any{alSym("p"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{alSym("if"), []any{alSym("=="), alSym("p"), 0}, []any{alSym("ret"), -1}},
			[]any{
				alSym("impl"),
				[]any{
					alSym("x86-64"),
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("aligned"), alSym("i64"), []any{alSym("and"), alSym("p"), -16}},
							[]any{alSym("off"), alSym("i64"), []any{alSym("and"), alSym("p"), 15}},
							[]any{
								alSym("vz"),
								[]any{alSym("vec"), alSym("i8"), 16},
								[]any{alSym("vbcast"), []any{alSym("vec"), alSym("i8"), 16}, 0},
							},
							[]any{
								alSym("m0"),
								alSym("i64"),
								[]any{
									alSym("shr"),
									[]any{
										alSym("vmask"),
										[]any{
											alSym("veq"),
											[]any{
												alSym("vload"),
												[]any{alSym("vec"), alSym("i8"), 16},
												[]any{alSym("i64->ptr"), alSym("aligned")},
												0,
											},
											alSym("vz"),
										},
									},
									alSym("off"),
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("m0"), 0},
							[]any{alSym("ret"), []any{alSym("ctz"), alSym("m0")}},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{alSym("n"), alSym("i64"), []any{alSym("-"), 16, alSym("off")}},
								[]any{
									alSym("m1"),
									alSym("i64"),
									[]any{
										alSym("vmask"),
										[]any{
											alSym("veq"),
											[]any{
												alSym("vload"),
												[]any{alSym("vec"), alSym("i8"), 16},
												[]any{alSym("i64->ptr"), alSym("aligned")},
												16,
											},
											alSym("vz"),
										},
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("m1"), 0},
								[]any{alSym("ret"), []any{alSym("+"), alSym("n"), []any{alSym("ctz"), alSym("m1")}}},
							},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("q"), alSym("i64"), []any{alSym("+"), alSym("aligned"), 32}}},
								[]any{alSym("set!"), alSym("n"), []any{alSym("+"), alSym("n"), 16}},
								[]any{
									alSym("if"),
									[]any{alSym("!="), []any{alSym("and"), alSym("q"), 16}, 0},
									[]any{
										alSym("progn"),
										[]any{
											alSym("let"),
											[]any{
												[]any{
													alSym("m2"),
													alSym("i64"),
													[]any{
														alSym("vmask"),
														[]any{
															alSym("veq"),
															[]any{
																alSym("vload"),
																[]any{alSym("vec"), alSym("i8"), 16},
																[]any{alSym("i64->ptr"), alSym("q")},
																0,
															},
															alSym("vz"),
														},
													},
												},
											},
											[]any{
												alSym("if"),
												[]any{alSym("!="), alSym("m2"), 0},
												[]any{alSym("ret"), []any{alSym("+"), alSym("n"), []any{alSym("ctz"), alSym("m2")}}},
											},
										},
										[]any{alSym("set!"), alSym("q"), []any{alSym("+"), alSym("q"), 16}},
										[]any{alSym("set!"), alSym("n"), []any{alSym("+"), alSym("n"), 16}},
									},
								},
								[]any{
									alSym("while"),
									[]any{alSym("<"), alSym("n"), 16777216},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("v0"),
												[]any{alSym("vec"), alSym("i8"), 16},
												[]any{
													alSym("veq"),
													[]any{
														alSym("vload"),
														[]any{alSym("vec"), alSym("i8"), 16},
														[]any{alSym("i64->ptr"), alSym("q")},
														0,
													},
													alSym("vz"),
												},
											},
											[]any{
												alSym("v1"),
												[]any{alSym("vec"), alSym("i8"), 16},
												[]any{
													alSym("veq"),
													[]any{
														alSym("vload"),
														[]any{alSym("vec"), alSym("i8"), 16},
														[]any{alSym("i64->ptr"), alSym("q")},
														16,
													},
													alSym("vz"),
												},
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym("!="), []any{alSym("vmask"), []any{alSym("vor"), alSym("v0"), alSym("v1")}}, 0},
											[]any{
												alSym("let*"),
												[]any{
													[]any{alSym("ma"), alSym("i64"), []any{alSym("vmask"), alSym("v0")}},
													[]any{
														alSym("res"),
														alSym("i64"),
														[]any{
															alSym("if"),
															[]any{alSym("!="), alSym("ma"), 0},
															[]any{alSym("+"), alSym("n"), []any{alSym("ctz"), alSym("ma")}},
															[]any{
																alSym("+"),
																[]any{alSym("+"), alSym("n"), 16},
																[]any{alSym("ctz"), []any{alSym("vmask"), alSym("v1")}},
															},
														},
													},
												},
												[]any{
													alSym("ret"),
													[]any{alSym("if"), []any{alSym("<"), alSym("res"), 16777216}, alSym("res"), -1},
												},
											},
										},
									},
									[]any{alSym("set!"), alSym("q"), []any{alSym("+"), alSym("q"), 32}},
									[]any{alSym("set!"), alSym("n"), []any{alSym("+"), alSym("n"), 32}},
								},
								[]any{alSym("ret"), -1},
							},
						},
					},
				},
				[]any{
					alSym("portable"),
					[]any{
						alSym("let"),
						[]any{[]any{alSym("n"), alSym("i64"), 0}},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("n"), 16777216},
							[]any{
								alSym("if"),
								[]any{
									alSym("=="),
									[]any{
										alSym("zext"),
										alSym("i64"),
										[]any{
											alSym("load"),
											alSym("i8"),
											[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("p"), alSym("n")}},
											0,
										},
									},
									0,
								},
								[]any{alSym("ret"), alSym("n")},
							},
							[]any{alSym("set!"), alSym("n"), []any{alSym("+"), alSym("n"), 1}},
						},
						[]any{alSym("ret"), -1},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_lib_cstr_find_byte_raw",
			[]any{
				[]any{alSym("sp"), alSym("ptr")},
				[]any{alSym("pos"), alSym("i64")},
				[]any{alSym("slen"), alSym("i64")},
				[]any{alSym("target"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("impl"),
				[]any{
					alSym("x86-64"),
					[]any{
						alSym("if"),
						[]any{alSym("<="), []any{alSym("+"), alSym("pos"), 16}, alSym("slen")},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("vt"),
									[]any{alSym("vec"), alSym("i8"), 16},
									[]any{alSym("vbcast"), []any{alSym("vec"), alSym("i8"), 16}, alSym("target")},
								},
								[]any{
									alSym("m0"),
									alSym("i64"),
									[]any{
										alSym("vmask"),
										[]any{
											alSym("veq"),
											[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("sp"), alSym("pos")},
											alSym("vt"),
										},
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("m0"), 0},
								[]any{
									alSym("ret"),
									[]any{
										alSym("fix-word"),
										[]any{alSym("shl"), []any{alSym("+"), alSym("pos"), []any{alSym("ctz"), alSym("m0")}}, 3},
									},
								},
							},
							[]any{alSym("set!"), alSym("pos"), []any{alSym("+"), alSym("pos"), 16}},
							[]any{
								alSym("while"),
								[]any{alSym("<="), []any{alSym("+"), alSym("pos"), 32}, alSym("slen")},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("v0"),
											[]any{alSym("vec"), alSym("i8"), 16},
											[]any{
												alSym("veq"),
												[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("sp"), alSym("pos")},
												alSym("vt"),
											},
										},
										[]any{
											alSym("v1"),
											[]any{alSym("vec"), alSym("i8"), 16},
											[]any{
												alSym("veq"),
												[]any{
													alSym("vload"),
													[]any{alSym("vec"), alSym("i8"), 16},
													alSym("sp"),
													[]any{alSym("+"), alSym("pos"), 16},
												},
												alSym("vt"),
											},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("!="), []any{alSym("vmask"), []any{alSym("vor"), alSym("v0"), alSym("v1")}}, 0},
										[]any{
											alSym("let"),
											[]any{[]any{alSym("ma"), alSym("i64"), []any{alSym("vmask"), alSym("v0")}}},
											[]any{
												alSym("if"),
												[]any{alSym("!="), alSym("ma"), 0},
												[]any{
													alSym("ret"),
													[]any{
														alSym("fix-word"),
														[]any{alSym("shl"), []any{alSym("+"), alSym("pos"), []any{alSym("ctz"), alSym("ma")}}, 3},
													},
												},
												[]any{
													alSym("ret"),
													[]any{
														alSym("fix-word"),
														[]any{
															alSym("shl"),
															[]any{
																alSym("+"),
																[]any{alSym("+"), alSym("pos"), 16},
																[]any{alSym("ctz"), []any{alSym("vmask"), alSym("v1")}},
															},
															3,
														},
													},
												},
											},
										},
									},
								},
								[]any{alSym("set!"), alSym("pos"), []any{alSym("+"), alSym("pos"), 32}},
							},
							[]any{
								alSym("if"),
								[]any{alSym("<="), []any{alSym("+"), alSym("pos"), 16}, alSym("slen")},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("m1"),
											alSym("i64"),
											[]any{
												alSym("vmask"),
												[]any{
													alSym("veq"),
													[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("sp"), alSym("pos")},
													alSym("vt"),
												},
											},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("!="), alSym("m1"), 0},
										[]any{
											alSym("ret"),
											[]any{
												alSym("fix-word"),
												[]any{alSym("shl"), []any{alSym("+"), alSym("pos"), []any{alSym("ctz"), alSym("m1")}}, 3},
											},
										},
									},
									[]any{alSym("set!"), alSym("pos"), []any{alSym("+"), alSym("pos"), 16}},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("<"), alSym("pos"), alSym("slen")},
								[]any{
									alSym("let*"),
									[]any{
										[]any{alSym("tpos"), alSym("i64"), []any{alSym("-"), alSym("slen"), 16}},
										[]any{
											alSym("mt"),
											alSym("i64"),
											[]any{
												alSym("shr"),
												[]any{
													alSym("vmask"),
													[]any{
														alSym("veq"),
														[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("sp"), alSym("tpos")},
														alSym("vt"),
													},
												},
												[]any{alSym("-"), alSym("pos"), alSym("tpos")},
											},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("!="), alSym("mt"), 0},
										[]any{
											alSym("ret"),
											[]any{
												alSym("fix-word"),
												[]any{alSym("shl"), []any{alSym("+"), alSym("pos"), []any{alSym("ctz"), alSym("mt")}}, 3},
											},
										},
									},
								},
							},
							[]any{alSym("ret"), []any{alSym("i64->val"), -8}},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym(">="), alSym("slen"), 16},
						[]any{
							alSym("let*"),
							[]any{
								[]any{alSym("tpos"), alSym("i64"), []any{alSym("-"), alSym("slen"), 16}},
								[]any{
									alSym("vt"),
									[]any{alSym("vec"), alSym("i8"), 16},
									[]any{alSym("vbcast"), []any{alSym("vec"), alSym("i8"), 16}, alSym("target")},
								},
								[]any{
									alSym("mt"),
									alSym("i64"),
									[]any{
										alSym("shr"),
										[]any{
											alSym("vmask"),
											[]any{
												alSym("veq"),
												[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("sp"), alSym("tpos")},
												alSym("vt"),
											},
										},
										[]any{alSym("-"), alSym("pos"), alSym("tpos")},
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("mt"), 0},
								[]any{
									alSym("ret"),
									[]any{
										alSym("fix-word"),
										[]any{alSym("shl"), []any{alSym("+"), alSym("pos"), []any{alSym("ctz"), alSym("mt")}}, 3},
									},
								},
							},
							[]any{alSym("ret"), []any{alSym("i64->val"), -8}},
						},
					},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("pos"), alSym("slen")},
						[]any{
							alSym("if"),
							[]any{
								alSym("=="),
								[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("sp"), alSym("pos")}},
								alSym("target"),
							},
							[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("pos"), 3}}},
						},
						[]any{alSym("set!"), alSym("pos"), []any{alSym("+"), alSym("pos"), 1}},
					},
					[]any{alSym("ret"), []any{alSym("i64->val"), -8}},
				},
				[]any{
					alSym("portable"),
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("pos"), alSym("slen")},
						[]any{
							alSym("if"),
							[]any{
								alSym("=="),
								[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("sp"), alSym("pos")}},
								alSym("target"),
							},
							[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("pos"), 3}}},
						},
						[]any{alSym("set!"), alSym("pos"), []any{alSym("+"), alSym("pos"), 1}},
					},
					[]any{alSym("ret"), []any{alSym("i64->val"), -8}},
				},
			},
		},
	}
}

// No-TC zero-copy string-find and string-eq-at helpers accepting borrowed c-str descriptors or static strings.
// local
func xaAirRtPalLibCstrFind() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_lib_cstr_find_multi",
			[]any{
				[]any{alSym("hp"), alSym("ptr")},
				[]any{alSym("hlen"), alSym("i64")},
				[]any{alSym("np"), alSym("ptr")},
				[]any{alSym("nlen"), alSym("i64")},
				[]any{alSym("si"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("lim"), alSym("i64"), []any{alSym("-"), alSym("hlen"), alSym("nlen")}}},
				[]any{
					alSym("if"),
					[]any{alSym(">"), alSym("si"), alSym("lim")},
					[]any{alSym("ret"), []any{alSym("i64->val"), -8}},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("last"), alSym("i64"), []any{alSym("-"), alSym("nlen"), 1}},
						[]any{
							alSym("c0"),
							alSym("i64"),
							[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("np"), 0}},
						},
						[]any{
							alSym("cl"),
							alSym("i64"),
							[]any{
								alSym("zext"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i8"), alSym("np"), []any{alSym("-"), alSym("nlen"), 1}},
							},
						},
					},
					[]any{
						alSym("impl"),
						[]any{
							alSym("x86-64"),
							[]any{
								alSym("if"),
								[]any{alSym("<="), []any{alSym("+"), alSym("si"), 15}, alSym("lim")},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("vc0"),
											[]any{alSym("vec"), alSym("i8"), 16},
											[]any{alSym("vbcast"), []any{alSym("vec"), alSym("i8"), 16}, alSym("c0")},
										},
										[]any{
											alSym("vcl"),
											[]any{alSym("vec"), alSym("i8"), 16},
											[]any{alSym("vbcast"), []any{alSym("vec"), alSym("i8"), 16}, alSym("cl")},
										},
									},
									[]any{
										alSym("while"),
										[]any{alSym("<="), []any{alSym("+"), alSym("si"), 15}, alSym("lim")},
										[]any{
											alSym("let"),
											[]any{
												[]any{
													alSym("m"),
													alSym("i64"),
													[]any{
														alSym("and"),
														[]any{
															alSym("vmask"),
															[]any{
																alSym("veq"),
																[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("hp"), alSym("si")},
																alSym("vc0"),
															},
														},
														[]any{
															alSym("vmask"),
															[]any{
																alSym("veq"),
																[]any{
																	alSym("vload"),
																	[]any{alSym("vec"), alSym("i8"), 16},
																	alSym("hp"),
																	[]any{alSym("+"), alSym("si"), alSym("last")},
																},
																alSym("vcl"),
															},
														},
													},
												},
											},
											[]any{
												alSym("while"),
												[]any{alSym("!="), alSym("m"), 0},
												[]any{
													alSym("let"),
													[]any{
														[]any{
															alSym("cand"),
															alSym("i64"),
															[]any{alSym("+"), alSym("si"), []any{alSym("ctz"), alSym("m")}},
														},
													},
													[]any{
														alSym("if"),
														[]any{alSym("=="), alSym("nlen"), 2},
														[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("cand"), 3}}},
													},
													[]any{
														alSym("let"),
														[]any{[]any{alSym("ok"), alSym("i64"), 1}, []any{alSym("k"), alSym("i64"), 1}},
														[]any{
															alSym("while"),
															[]any{alSym("<="), []any{alSym("+"), alSym("k"), 8}, alSym("last")},
															[]any{
																alSym("if"),
																[]any{
																	alSym("!="),
																	[]any{alSym("load"), alSym("i64"), alSym("hp"), []any{alSym("+"), alSym("cand"), alSym("k")}},
																	[]any{alSym("load"), alSym("i64"), alSym("np"), alSym("k")},
																},
																[]any{alSym("progn"), []any{alSym("set!"), alSym("ok"), 0}, []any{alSym("break")}},
															},
															[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 8}},
														},
														[]any{
															alSym("if"),
															[]any{alSym("!="), alSym("ok"), 0},
															[]any{
																alSym("while"),
																[]any{alSym("<"), alSym("k"), alSym("last")},
																[]any{
																	alSym("if"),
																	[]any{
																		alSym("!="),
																		[]any{
																			alSym("zext"),
																			alSym("i64"),
																			[]any{alSym("load"), alSym("i8"), alSym("hp"), []any{alSym("+"), alSym("cand"), alSym("k")}},
																		},
																		[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("np"), alSym("k")}},
																	},
																	[]any{alSym("progn"), []any{alSym("set!"), alSym("ok"), 0}, []any{alSym("break")}},
																},
																[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
															},
														},
														[]any{
															alSym("if"),
															[]any{alSym("!="), alSym("ok"), 0},
															[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("cand"), 3}}},
														},
													},
												},
												[]any{
													alSym("set!"),
													alSym("m"),
													[]any{alSym("and"), alSym("m"), []any{alSym("-"), alSym("m"), 1}},
												},
											},
										},
										[]any{alSym("set!"), alSym("si"), []any{alSym("+"), alSym("si"), 16}},
									},
								},
							},
						},
						[]any{alSym("portable"), []any{alSym("progn")}},
					},
					[]any{
						alSym("while"),
						[]any{alSym("<="), alSym("si"), alSym("lim")},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{
									alSym("=="),
									[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("hp"), alSym("si")}},
									alSym("c0"),
								},
								[]any{
									alSym("=="),
									[]any{
										alSym("zext"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i8"), alSym("hp"), []any{alSym("+"), alSym("si"), alSym("last")}},
									},
									alSym("cl"),
								},
							},
							[]any{
								alSym("progn"),
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("nlen"), 2},
									[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("si"), 3}}},
								},
								[]any{
									alSym("let"),
									[]any{[]any{alSym("ok"), alSym("i64"), 1}, []any{alSym("k"), alSym("i64"), 1}},
									[]any{
										alSym("while"),
										[]any{alSym("<="), []any{alSym("+"), alSym("k"), 8}, alSym("last")},
										[]any{
											alSym("if"),
											[]any{
												alSym("!="),
												[]any{alSym("load"), alSym("i64"), alSym("hp"), []any{alSym("+"), alSym("si"), alSym("k")}},
												[]any{alSym("load"), alSym("i64"), alSym("np"), alSym("k")},
											},
											[]any{alSym("progn"), []any{alSym("set!"), alSym("ok"), 0}, []any{alSym("break")}},
										},
										[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 8}},
									},
									[]any{
										alSym("if"),
										[]any{alSym("!="), alSym("ok"), 0},
										[]any{
											alSym("while"),
											[]any{alSym("<"), alSym("k"), alSym("last")},
											[]any{
												alSym("if"),
												[]any{
													alSym("!="),
													[]any{
														alSym("zext"),
														alSym("i64"),
														[]any{alSym("load"), alSym("i8"), alSym("hp"), []any{alSym("+"), alSym("si"), alSym("k")}},
													},
													[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("np"), alSym("k")}},
												},
												[]any{alSym("progn"), []any{alSym("set!"), alSym("ok"), 0}, []any{alSym("break")}},
											},
											[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("!="), alSym("ok"), 0},
										[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("si"), 3}}},
									},
								},
							},
						},
						[]any{alSym("set!"), alSym("si"), []any{alSym("+"), alSym("si"), 1}},
					},
					[]any{alSym("ret"), []any{alSym("i64->val"), -8}},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_lib_cstr_find",
			[]any{
				[]any{alSym("hay"), alSym("val")},
				[]any{alSym("needle"), alSym("val")},
				[]any{alSym("start"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("wh"), alSym("i64"), []any{alSym("val->i64"), alSym("hay")}},
					[]any{alSym("wn"), alSym("i64"), []any{alSym("val->i64"), alSym("needle")}},
					[]any{alSym("ws"), alSym("i64"), []any{alSym("val->i64"), alSym("start")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("!="),
						[]any{
							alSym("and"),
							[]any{
								alSym("or"),
								[]any{alSym("or"), []any{alSym("xor"), alSym("wh"), 2}, []any{alSym("xor"), alSym("wn"), 2}},
								alSym("ws"),
							},
							7,
						},
						0,
					},
					[]any{alSym("ret"), []any{alSym("i64->val"), 15}},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("hlen"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wh")}, 6},
						},
						[]any{
							alSym("nlen"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wn")}, 6},
						},
						[]any{alSym("si"), alSym("i64"), []any{alSym("sar"), alSym("ws"), 3}},
					},
					[]any{alSym("if"), []any{alSym("<"), alSym("si"), 0}, []any{alSym("set!"), alSym("si"), 0}},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("nlen"), 0},
						[]any{
							alSym("ret"),
							[]any{
								alSym("if"),
								[]any{alSym(">"), alSym("si"), alSym("hlen")},
								[]any{alSym("i64->val"), -8},
								[]any{alSym("fix-word"), []any{alSym("shl"), alSym("si"), 3}},
							},
						},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("hh"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wh")}, -2},
							},
							[]any{
								alSym("nh"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wn")}, -2},
							},
							[]any{
								alSym("hp"),
								alSym("ptr"),
								[]any{
									alSym("i64->ptr"),
									[]any{
										alSym("if"),
										[]any{alSym("<"), alSym("hh"), 0},
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wh")}, 14},
										[]any{alSym("+"), alSym("wh"), 14},
									},
								},
							},
							[]any{
								alSym("np"),
								alSym("ptr"),
								[]any{
									alSym("i64->ptr"),
									[]any{
										alSym("if"),
										[]any{alSym("<"), alSym("nh"), 0},
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wn")}, 14},
										[]any{alSym("+"), alSym("wn"), 14},
									},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("nlen"), 1},
							[]any{
								alSym("progn"),
								[]any{
									alSym("if"),
									[]any{alSym(">="), alSym("si"), alSym("hlen")},
									[]any{alSym("ret"), []any{alSym("i64->val"), -8}},
								},
								[]any{
									alSym("tailcall"),
									"rt_lib_cstr_find_byte_raw",
									alSym("hp"),
									alSym("si"),
									alSym("hlen"),
									[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("np"), 0}},
								},
							},
						},
						[]any{
							alSym("tailcall"),
							"rt_lib_cstr_find_multi",
							alSym("hp"),
							alSym("hlen"),
							alSym("np"),
							alSym("nlen"),
							alSym("si"),
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_lib_cstr_eq_at",
			[]any{
				[]any{alSym("s"), alSym("val")},
				[]any{alSym("idx"), alSym("val")},
				[]any{alSym("sub"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("ws"), alSym("i64"), []any{alSym("val->i64"), alSym("s")}},
					[]any{alSym("wsub"), alSym("i64"), []any{alSym("val->i64"), alSym("sub")}},
					[]any{alSym("wi"), alSym("i64"), []any{alSym("val->i64"), alSym("idx")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("!="),
						[]any{
							alSym("and"),
							[]any{
								alSym("or"),
								[]any{alSym("or"), []any{alSym("xor"), alSym("ws"), 2}, []any{alSym("xor"), alSym("wsub"), 2}},
								alSym("wi"),
							},
							7,
						},
						0,
					},
					[]any{alSym("ret"), []any{alSym("i64->val"), 15}},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("i"), alSym("i64"), []any{alSym("sar"), alSym("wi"), 3}},
						[]any{
							alSym("slen"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ws")}, 6},
						},
						[]any{
							alSym("n"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wsub")}, 6},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("<"), alSym("slen"), alSym("n")},
							[]any{alSym("u>"), alSym("i"), []any{alSym("-"), alSym("slen"), alSym("n")}},
						},
						[]any{alSym("ret"), []any{nil}},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("tv"),
								alSym("val"),
								[]any{
									alSym("load"),
									alSym("val"),
									[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_val_t"}},
									0,
								},
							},
							[]any{
								alSym("sh"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ws")}, -2},
							},
							[]any{
								alSym("bh"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wsub")}, -2},
							},
							[]any{
								alSym("a"),
								alSym("ptr"),
								[]any{
									alSym("i64->ptr"),
									[]any{
										alSym("+"),
										[]any{
											alSym("if"),
											[]any{alSym("<"), alSym("sh"), 0},
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ws")}, 14},
											[]any{alSym("+"), alSym("ws"), 14},
										},
										alSym("i"),
									},
								},
							},
							[]any{
								alSym("b"),
								alSym("ptr"),
								[]any{
									alSym("i64->ptr"),
									[]any{
										alSym("if"),
										[]any{alSym("<"), alSym("bh"), 0},
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wsub")}, 14},
										[]any{alSym("+"), alSym("wsub"), 14},
									},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("<"), alSym("n"), 16},
							[]any{
								alSym("progn"),
								[]any{
									alSym("if"),
									[]any{alSym(">="), alSym("n"), 8},
									[]any{
										alSym("ret"),
										[]any{
											alSym("select"),
											[]any{
												alSym("=="),
												[]any{
													alSym("or"),
													[]any{
														alSym("xor"),
														[]any{alSym("load"), alSym("i64"), alSym("a"), 0},
														[]any{alSym("load"), alSym("i64"), alSym("b"), 0},
													},
													[]any{
														alSym("xor"),
														[]any{alSym("load"), alSym("i64"), alSym("a"), []any{alSym("-"), alSym("n"), 8}},
														[]any{alSym("load"), alSym("i64"), alSym("b"), []any{alSym("-"), alSym("n"), 8}},
													},
												},
												0,
											},
											alSym("tv"),
											[]any{nil},
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym(">="), alSym("n"), 4},
									[]any{
										alSym("ret"),
										[]any{
											alSym("select"),
											[]any{
												alSym("=="),
												[]any{
													alSym("or"),
													[]any{
														alSym("xor"),
														[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("a"), 0}},
														[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("b"), 0}},
													},
													[]any{
														alSym("xor"),
														[]any{
															alSym("zext"),
															alSym("i64"),
															[]any{alSym("load"), alSym("i32"), alSym("a"), []any{alSym("-"), alSym("n"), 4}},
														},
														[]any{
															alSym("zext"),
															alSym("i64"),
															[]any{alSym("load"), alSym("i32"), alSym("b"), []any{alSym("-"), alSym("n"), 4}},
														},
													},
												},
												0,
											},
											alSym("tv"),
											[]any{nil},
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym(">="), alSym("n"), 2},
									[]any{
										alSym("ret"),
										[]any{
											alSym("select"),
											[]any{
												alSym("=="),
												[]any{
													alSym("or"),
													[]any{
														alSym("xor"),
														[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i16"), alSym("a"), 0}},
														[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i16"), alSym("b"), 0}},
													},
													[]any{
														alSym("xor"),
														[]any{
															alSym("zext"),
															alSym("i64"),
															[]any{alSym("load"), alSym("i16"), alSym("a"), []any{alSym("-"), alSym("n"), 2}},
														},
														[]any{
															alSym("zext"),
															alSym("i64"),
															[]any{alSym("load"), alSym("i16"), alSym("b"), []any{alSym("-"), alSym("n"), 2}},
														},
													},
												},
												0,
											},
											alSym("tv"),
											[]any{nil},
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("n"), 1},
									[]any{
										alSym("ret"),
										[]any{
											alSym("select"),
											[]any{
												alSym("=="),
												[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("a"), 0}},
												[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("b"), 0}},
											},
											alSym("tv"),
											[]any{nil},
										},
									},
								},
								[]any{alSym("ret"), alSym("tv")},
							},
						},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("k"), alSym("i64"), 0}},
							[]any{
								alSym("impl"),
								[]any{
									alSym("x86-64"),
									[]any{
										alSym("while"),
										[]any{alSym("<="), []any{alSym("+"), alSym("k"), 16}, alSym("n")},
										[]any{
											alSym("if"),
											[]any{
												alSym("!="),
												[]any{
													alSym("vmask"),
													[]any{
														alSym("veq"),
														[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("a"), alSym("k")},
														[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("b"), alSym("k")},
													},
												},
												65535,
											},
											[]any{alSym("ret"), []any{nil}},
										},
										[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 16}},
									},
									[]any{
										alSym("if"),
										[]any{
											alSym("!="),
											[]any{
												alSym("vmask"),
												[]any{
													alSym("veq"),
													[]any{
														alSym("vload"),
														[]any{alSym("vec"), alSym("i8"), 16},
														alSym("a"),
														[]any{alSym("-"), alSym("n"), 16},
													},
													[]any{
														alSym("vload"),
														[]any{alSym("vec"), alSym("i8"), 16},
														alSym("b"),
														[]any{alSym("-"), alSym("n"), 16},
													},
												},
											},
											65535,
										},
										[]any{alSym("ret"), []any{nil}},
									},
									[]any{alSym("ret"), alSym("tv")},
								},
								[]any{
									alSym("portable"),
									[]any{
										alSym("while"),
										[]any{alSym("<="), []any{alSym("+"), alSym("k"), 8}, alSym("n")},
										[]any{
											alSym("if"),
											[]any{
												alSym("!="),
												[]any{alSym("load"), alSym("i64"), alSym("a"), alSym("k")},
												[]any{alSym("load"), alSym("i64"), alSym("b"), alSym("k")},
											},
											[]any{alSym("ret"), []any{nil}},
										},
										[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 8}},
									},
									[]any{
										alSym("while"),
										[]any{alSym("<"), alSym("k"), alSym("n")},
										[]any{
											alSym("if"),
											[]any{
												alSym("!="),
												[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("a"), alSym("k")}},
												[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("b"), alSym("k")}},
											},
											[]any{alSym("ret"), []any{nil}},
										},
										[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
									},
									[]any{alSym("ret"), alSym("tv")},
								},
							},
						},
					},
				},
			},
		},
	}
}

// No-TC zero-copy byte/whitespace/JSON/HTML scanner helpers for c-str export-c leaves.
// local
func xaAirRtPalLibCstrScan() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_lib_cstr_find_byte",
			[]any{
				[]any{alSym("s"), alSym("val")},
				[]any{alSym("start"), alSym("val")},
				[]any{alSym("byte_v"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("ws"), alSym("i64"), []any{alSym("val->i64"), alSym("s")}},
					[]any{alSym("wstart"), alSym("i64"), []any{alSym("val->i64"), alSym("start")}},
					[]any{alSym("wb"), alSym("i64"), []any{alSym("val->i64"), alSym("byte_v")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("!="),
						[]any{
							alSym("and"),
							[]any{
								alSym("or"),
								[]any{alSym("xor"), alSym("ws"), 2},
								[]any{alSym("or"), alSym("wstart"), alSym("wb")},
							},
							7,
						},
						0,
					},
					[]any{alSym("ret"), []any{alSym("i64->val"), 15}},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("pos"), alSym("i64"), []any{alSym("sar"), alSym("wstart"), 3}},
						[]any{
							alSym("slen"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ws")}, 6},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("<"), alSym("pos"), 0},
						[]any{alSym("ret"), []any{alSym("i64->val"), 15}},
					},
					[]any{
						alSym("if"),
						[]any{alSym(">="), alSym("pos"), alSym("slen")},
						[]any{alSym("ret"), []any{alSym("i64->val"), -8}},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("sh"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ws")}, -2},
							},
							[]any{
								alSym("sp"),
								alSym("ptr"),
								[]any{
									alSym("i64->ptr"),
									[]any{
										alSym("if"),
										[]any{alSym("<"), alSym("sh"), 0},
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ws")}, 14},
										[]any{alSym("+"), alSym("ws"), 14},
									},
								},
							},
						},
						[]any{
							alSym("tailcall"),
							"rt_lib_cstr_find_byte_raw",
							alSym("sp"),
							alSym("pos"),
							alSym("slen"),
							[]any{alSym("and"), []any{alSym("sar"), alSym("wb"), 3}, 255},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_lib_cstr_find_byte_in",
			[]any{
				[]any{alSym("s"), alSym("val")},
				[]any{alSym("start"), alSym("val")},
				[]any{alSym("end"), alSym("val")},
				[]any{alSym("ch"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("ws"), alSym("i64"), []any{alSym("val->i64"), alSym("s")}},
					[]any{alSym("a"), alSym("i64"), []any{alSym("val->i64"), alSym("start")}},
					[]any{alSym("b"), alSym("i64"), []any{alSym("val->i64"), alSym("end")}},
					[]any{alSym("wch"), alSym("i64"), []any{alSym("val->i64"), alSym("ch")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("!="),
						[]any{
							alSym("and"),
							[]any{
								alSym("or"),
								[]any{alSym("or"), []any{alSym("xor"), alSym("ws"), 2}, alSym("a")},
								[]any{alSym("or"), alSym("b"), alSym("wch")},
							},
							7,
						},
						0,
					},
					[]any{alSym("ret"), []any{alSym("i64->val"), 15}},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("n"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ws")}, 6},
						},
						[]any{alSym("lo"), alSym("i64"), []any{alSym("sar"), alSym("a"), 3}},
						[]any{alSym("hi"), alSym("i64"), []any{alSym("sar"), alSym("b"), 3}},
					},
					[]any{alSym("if"), []any{alSym("<"), alSym("hi"), 0}, []any{alSym("set!"), alSym("hi"), 0}},
					[]any{
						alSym("if"),
						[]any{alSym(">"), alSym("hi"), alSym("n")},
						[]any{alSym("set!"), alSym("hi"), alSym("n")},
					},
					[]any{alSym("if"), []any{alSym("<"), alSym("lo"), 0}, []any{alSym("set!"), alSym("lo"), 0}},
					[]any{
						alSym("if"),
						[]any{alSym(">"), alSym("lo"), alSym("hi")},
						[]any{alSym("set!"), alSym("lo"), alSym("hi")},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("lo"), alSym("hi")},
						[]any{alSym("ret"), []any{alSym("i64->val"), -8}},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("sh"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ws")}, -2},
							},
							[]any{
								alSym("sp"),
								alSym("ptr"),
								[]any{
									alSym("i64->ptr"),
									[]any{
										alSym("if"),
										[]any{alSym("<"), alSym("sh"), 0},
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ws")}, 14},
										[]any{alSym("+"), alSym("ws"), 14},
									},
								},
							},
						},
						[]any{
							alSym("tailcall"),
							"rt_lib_cstr_find_byte_raw",
							alSym("sp"),
							alSym("lo"),
							alSym("hi"),
							[]any{alSym("and"), []any{alSym("sar"), alSym("wch"), 3}, 255},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_lib_cstr_skip_ws",
			[]any{[]any{alSym("s"), alSym("val")}, []any{alSym("start"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("ws"), alSym("i64"), []any{alSym("val->i64"), alSym("s")}},
					[]any{alSym("wstart"), alSym("i64"), []any{alSym("val->i64"), alSym("start")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("!="),
						[]any{alSym("and"), []any{alSym("or"), []any{alSym("xor"), alSym("ws"), 2}, alSym("wstart")}, 7},
						0,
					},
					[]any{alSym("ret"), []any{alSym("i64->val"), 15}},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("pos"), alSym("i64"), []any{alSym("sar"), alSym("wstart"), 3}},
						[]any{
							alSym("slen"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ws")}, 6},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("<"), alSym("pos"), 0},
						[]any{alSym("ret"), []any{alSym("i64->val"), 15}},
					},
					[]any{
						alSym("if"),
						[]any{alSym(">="), alSym("pos"), alSym("slen")},
						[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("slen"), 3}}},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("sh"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ws")}, -2},
							},
							[]any{
								alSym("sp"),
								alSym("ptr"),
								[]any{
									alSym("i64->ptr"),
									[]any{
										alSym("if"),
										[]any{alSym("<"), alSym("sh"), 0},
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ws")}, 14},
										[]any{alSym("+"), alSym("ws"), 14},
									},
								},
							},
						},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("pos"), alSym("slen")},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("c"),
										alSym("i64"),
										[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("sp"), alSym("pos")}},
									},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{alSym("!="), alSym("c"), 32},
										[]any{
											alSym("and"),
											[]any{alSym("!="), alSym("c"), 9},
											[]any{alSym("and"), []any{alSym("!="), alSym("c"), 10}, []any{alSym("!="), alSym("c"), 13}},
										},
									},
									[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("pos"), 3}}},
								},
							},
							[]any{alSym("set!"), alSym("pos"), []any{alSym("+"), alSym("pos"), 1}},
						},
						[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("slen"), 3}}},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_lib_cstr_find_json_special",
			[]any{
				[]any{alSym("s"), alSym("val")},
				[]any{alSym("start"), alSym("val")},
				[]any{alSym("end"), alSym("val")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("ws"), alSym("i64"), []any{alSym("val->i64"), alSym("s")}},
					[]any{alSym("a"), alSym("i64"), []any{alSym("val->i64"), alSym("start")}},
					[]any{alSym("b"), alSym("i64"), []any{alSym("val->i64"), alSym("end")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("!="),
						[]any{
							alSym("and"),
							[]any{
								alSym("or"),
								[]any{alSym("xor"), alSym("ws"), 2},
								[]any{alSym("or"), alSym("a"), alSym("b")},
							},
							7,
						},
						0,
					},
					[]any{alSym("ret"), []any{alSym("i64->val"), 15}},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("n"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ws")}, 6},
						},
						[]any{alSym("lo"), alSym("i64"), []any{alSym("sar"), alSym("a"), 3}},
						[]any{alSym("hi"), alSym("i64"), []any{alSym("sar"), alSym("b"), 3}},
					},
					[]any{alSym("if"), []any{alSym("<"), alSym("hi"), 0}, []any{alSym("set!"), alSym("hi"), 0}},
					[]any{
						alSym("if"),
						[]any{alSym(">"), alSym("hi"), alSym("n")},
						[]any{alSym("set!"), alSym("hi"), alSym("n")},
					},
					[]any{alSym("if"), []any{alSym("<"), alSym("lo"), 0}, []any{alSym("set!"), alSym("lo"), 0}},
					[]any{
						alSym("if"),
						[]any{alSym(">"), alSym("lo"), alSym("hi")},
						[]any{alSym("set!"), alSym("lo"), alSym("hi")},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("lo"), alSym("hi")},
						[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("hi"), 3}}},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("sh"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ws")}, -2},
							},
							[]any{
								alSym("sp"),
								alSym("ptr"),
								[]any{
									alSym("i64->ptr"),
									[]any{
										alSym("if"),
										[]any{alSym("<"), alSym("sh"), 0},
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ws")}, 14},
										[]any{alSym("+"), alSym("ws"), 14},
									},
								},
							},
						},
						[]any{
							alSym("impl"),
							[]any{
								alSym("x86-64"),
								[]any{
									alSym("if"),
									[]any{alSym("<="), []any{alSym("+"), alSym("lo"), 16}, alSym("hi")},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("v32"),
												[]any{alSym("vec"), alSym("i8"), 16},
												[]any{alSym("vbcast"), []any{alSym("vec"), alSym("i8"), 16}, 32},
											},
											[]any{
												alSym("vq"),
												[]any{alSym("vec"), alSym("i8"), 16},
												[]any{alSym("vbcast"), []any{alSym("vec"), alSym("i8"), 16}, 34},
											},
											[]any{
												alSym("vs"),
												[]any{alSym("vec"), alSym("i8"), 16},
												[]any{alSym("vbcast"), []any{alSym("vec"), alSym("i8"), 16}, 92},
											},
										},
										[]any{
											alSym("while"),
											[]any{alSym("<="), []any{alSym("+"), alSym("lo"), 16}, alSym("hi")},
											[]any{
												alSym("let*"),
												[]any{
													[]any{
														alSym("w"),
														[]any{alSym("vec"), alSym("i8"), 16},
														[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("sp"), alSym("lo")},
													},
													[]any{
														alSym("m"),
														alSym("i64"),
														[]any{
															alSym("vmask"),
															[]any{
																alSym("vor"),
																[]any{alSym("vgt"), alSym("v32"), alSym("w")},
																[]any{
																	alSym("vor"),
																	[]any{alSym("veq"), alSym("w"), alSym("vq")},
																	[]any{alSym("veq"), alSym("w"), alSym("vs")},
																},
															},
														},
													},
												},
												[]any{
													alSym("if"),
													[]any{alSym("!="), alSym("m"), 0},
													[]any{
														alSym("ret"),
														[]any{
															alSym("fix-word"),
															[]any{alSym("shl"), []any{alSym("+"), alSym("lo"), []any{alSym("ctz"), alSym("m")}}, 3},
														},
													},
												},
											},
											[]any{alSym("set!"), alSym("lo"), []any{alSym("+"), alSym("lo"), 16}},
										},
									},
								},
							},
							[]any{alSym("portable"), []any{alSym("progn")}},
						},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("lo"), alSym("hi")},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("c"),
										alSym("i64"),
										[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("sp"), alSym("lo")}},
									},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("or"),
										[]any{alSym("<"), alSym("c"), 32},
										[]any{alSym(">="), alSym("c"), 128},
										[]any{alSym("=="), alSym("c"), 34},
										[]any{alSym("=="), alSym("c"), 92},
									},
									[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("lo"), 3}}},
								},
							},
							[]any{alSym("set!"), alSym("lo"), []any{alSym("+"), alSym("lo"), 1}},
						},
						[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("hi"), 3}}},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_lib_cstr_find_html_special",
			[]any{[]any{alSym("s"), alSym("val")}, []any{alSym("start"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("ws"), alSym("i64"), []any{alSym("val->i64"), alSym("s")}},
					[]any{alSym("wstart"), alSym("i64"), []any{alSym("val->i64"), alSym("start")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("!="),
						[]any{alSym("and"), []any{alSym("or"), []any{alSym("xor"), alSym("ws"), 2}, alSym("wstart")}, 7},
						0,
					},
					[]any{alSym("ret"), []any{alSym("i64->val"), 15}},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("pos"), alSym("i64"), []any{alSym("sar"), alSym("wstart"), 3}},
						[]any{
							alSym("slen"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ws")}, 6},
						},
					},
					[]any{alSym("if"), []any{alSym("<"), alSym("pos"), 0}, []any{alSym("set!"), alSym("pos"), 0}},
					[]any{
						alSym("if"),
						[]any{alSym(">="), alSym("pos"), alSym("slen")},
						[]any{alSym("ret"), []any{alSym("i64->val"), -8}},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("sh"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ws")}, -2},
							},
							[]any{
								alSym("sp"),
								alSym("ptr"),
								[]any{
									alSym("i64->ptr"),
									[]any{
										alSym("if"),
										[]any{alSym("<"), alSym("sh"), 0},
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ws")}, 14},
										[]any{alSym("+"), alSym("ws"), 14},
									},
								},
							},
						},
						[]any{
							alSym("impl"),
							[]any{
								alSym("x86-64"),
								[]any{
									alSym("if"),
									[]any{alSym("<="), []any{alSym("+"), alSym("pos"), 16}, alSym("slen")},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("k34"),
												[]any{alSym("vec"), alSym("i8"), 16},
												[]any{alSym("vbcast"), []any{alSym("vec"), alSym("i8"), 16}, 34},
											},
											[]any{
												alSym("k1"),
												[]any{alSym("vec"), alSym("i8"), 16},
												[]any{alSym("vbcast"), []any{alSym("vec"), alSym("i8"), 16}, 1},
											},
											[]any{
												alSym("k39"),
												[]any{alSym("vec"), alSym("i8"), 16},
												[]any{alSym("vbcast"), []any{alSym("vec"), alSym("i8"), 16}, 39},
											},
											[]any{
												alSym("k2"),
												[]any{alSym("vec"), alSym("i8"), 16},
												[]any{alSym("vbcast"), []any{alSym("vec"), alSym("i8"), 16}, 2},
											},
											[]any{
												alSym("k62"),
												[]any{alSym("vec"), alSym("i8"), 16},
												[]any{alSym("vbcast"), []any{alSym("vec"), alSym("i8"), 16}, 62},
											},
										},
										[]any{
											alSym("while"),
											[]any{alSym("<="), []any{alSym("+"), alSym("pos"), 16}, alSym("slen")},
											[]any{
												alSym("let*"),
												[]any{
													[]any{
														alSym("v"),
														[]any{alSym("vec"), alSym("i8"), 16},
														[]any{alSym("vload"), []any{alSym("vec"), alSym("i8"), 16}, alSym("sp"), alSym("pos")},
													},
													[]any{
														alSym("m"),
														alSym("i64"),
														[]any{
															alSym("vmask"),
															[]any{
																alSym("vor"),
																[]any{alSym("veq"), alSym("v"), alSym("k34")},
																[]any{
																	alSym("vor"),
																	[]any{alSym("veq"), []any{alSym("vor"), alSym("v"), alSym("k1")}, alSym("k39")},
																	[]any{alSym("veq"), []any{alSym("vor"), alSym("v"), alSym("k2")}, alSym("k62")},
																},
															},
														},
													},
												},
												[]any{
													alSym("if"),
													[]any{alSym("!="), alSym("m"), 0},
													[]any{
														alSym("ret"),
														[]any{
															alSym("fix-word"),
															[]any{alSym("shl"), []any{alSym("+"), alSym("pos"), []any{alSym("ctz"), alSym("m")}}, 3},
														},
													},
												},
											},
											[]any{alSym("set!"), alSym("pos"), []any{alSym("+"), alSym("pos"), 16}},
										},
									},
								},
							},
							[]any{alSym("portable"), []any{alSym("progn")}},
						},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("pos"), alSym("slen")},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("c"),
										alSym("i64"),
										[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i8"), alSym("sp"), alSym("pos")}},
									},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("or"),
										[]any{alSym("=="), alSym("c"), 34},
										[]any{alSym("=="), []any{alSym("or"), alSym("c"), 1}, 39},
										[]any{alSym("=="), []any{alSym("or"), alSym("c"), 2}, 62},
									},
									[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("pos"), 3}}},
								},
							},
							[]any{alSym("set!"), alSym("pos"), []any{alSym("+"), alSym("pos"), 1}},
						},
						[]any{alSym("ret"), []any{alSym("i64->val"), -8}},
					},
				},
			},
		},
	}
}

// Return linearizable --lib lifecycle routines (rt_lib_lifecycle_lock, init, attach, detach, shutdown, last_error).
func xaAirRtPalLibRoutines() any {
	__th_1 := xaAirRtPalLibShutdownAndError()
	__th_2 := xaAppendFast(xaAirRtPalLibCstrScan(), __th_1)
	__th_3 := xaAppendFast(xaAirRtPalLibCstrFind(), __th_2)
	__th_4 := xaAppendFast(xaAirRtPalLibCstrLenByte(), __th_3)
	__th_5 := xaAppendFast(xaAirRtPalExtBytesRevokeApi(), __th_4)
	__th_6 := xaAppendFast(xaAirRtPalExtBytesRevoke(), __th_5)
	__th_7 := xaAppendFast(xaAirRtPalExtBytesReg(), __th_6)
	__th_8 := xaAppendFast(xaAirRtPalExtBytesVaRel(), __th_7)
	__th_9 := xaAppendFast(xaAirRtPalExtBytesVa(), __th_8)
	__th_10 := xaAppendFast(xaAirRtPalExtBytesCore(), __th_9)
	__th_11 := xaAppendFast(xaAirRtPalFfiHandlesCtl(), __th_10)
	__th_12 := xaAppendFast(xaAirRtPalFfiHandlesRw(), __th_11)
	__th_13 := xaAppendFast(xaAirRtPalLibStopThreads(), __th_12)
	__th_14 := xaAppendFast(xaAirRtPalLibStopPool(), __th_13)
	__th_15 := xaAppendFast(xaAirRtPalLibReapAndFree(), __th_14)
	__th_16 := xaAppendFast(xaAirRtPalLibWakeAndEvict(), __th_15)
	__th_17 := xaAppendFast(xaAirRtPalLibDetachAndStopCheck(), __th_16)
	__th_18 := xaAppendFast(xaAirRtPalLibInitAndAttach(), __th_17)
	__th_19 := xaAppendFast(xaAirRtPalLibInitAndRollback(), __th_18)
	__th_20 := xaAppendFast(xaAirRtPalLibThreadContexts(), __th_19)
	__th_21 := xaAppendFast(xaAirRtPalLibMessagesAndActors(), __th_20)
	return xaAppendFast(xaAirRtPalLibLifecycleState(), __th_21)
}

// Provide fd I/O and normalize path and fd stat results.
// local
func xaAirRtPalFsFileIo() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_pal_open",
			[]any{
				[]any{alSym("path"), alSym("i64")},
				[]any{alSym("pal_flags"), alSym("i64")},
				[]any{alSym("mode"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("os_fl"),
						alSym("i64"),
						[]any{alSym("call"), "rt_pal_map_open_flags", alSym("pal_flags")},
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
									alSym("fd"),
									alSym("i64"),
									[]any{
										alSym("sext"),
										alSym("i64"),
										[]any{
											alSym("trunc"),
											alSym("i32"),
											[]any{alSym("call-ext-raw"), "open", 2, alSym("path"), alSym("os_fl"), alSym("mode")},
										},
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("<"), alSym("fd"), 0},
								[]any{alSym("tailcall"), "rt_pal_neg_errno"},
							},
							[]any{alSym("ret"), alSym("fd")},
						},
					},
					[]any{
						alSym("portable"),
						[]any{
							alSym("ret"),
							[]any{alSym("sys"), alSym("openat"), -100, alSym("path"), alSym("os_fl"), alSym("mode")},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_pal_close",
			[]any{[]any{alSym("fd"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("impl"),
				[]any{
					alSym("apple"),
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("rc"),
								alSym("i64"),
								[]any{
									alSym("sext"),
									alSym("i64"),
									[]any{alSym("trunc"), alSym("i32"), []any{alSym("call-ext-raw"), "close", 0, alSym("fd")}},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("<"), alSym("rc"), 0},
							[]any{alSym("tailcall"), "rt_pal_neg_errno"},
						},
						[]any{alSym("ret"), 0},
					},
				},
				[]any{alSym("portable"), []any{alSym("ret"), []any{alSym("sys"), alSym("close"), alSym("fd")}}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_pal_read",
			[]any{
				[]any{alSym("fd"), alSym("i64")},
				[]any{alSym("buf"), alSym("i64")},
				[]any{alSym("n"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("impl"),
				[]any{
					alSym("apple"),
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("rc"),
								alSym("i64"),
								[]any{alSym("call-ext-raw"), "read", 0, alSym("fd"), alSym("buf"), alSym("n")},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("<"), alSym("rc"), 0},
							[]any{alSym("tailcall"), "rt_pal_neg_errno"},
						},
						[]any{alSym("ret"), alSym("rc")},
					},
				},
				[]any{
					alSym("portable"),
					[]any{alSym("ret"), []any{alSym("sys"), alSym("read"), alSym("fd"), alSym("buf"), alSym("n")}},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_pal_write",
			[]any{
				[]any{alSym("fd"), alSym("i64")},
				[]any{alSym("buf"), alSym("i64")},
				[]any{alSym("n"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("impl"),
				[]any{
					alSym("apple"),
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("rc"),
								alSym("i64"),
								[]any{alSym("call-ext-raw"), "write", 0, alSym("fd"), alSym("buf"), alSym("n")},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("<"), alSym("rc"), 0},
							[]any{alSym("tailcall"), "rt_pal_neg_errno"},
						},
						[]any{alSym("ret"), alSym("rc")},
					},
				},
				[]any{
					alSym("portable"),
					[]any{alSym("ret"), []any{alSym("sys"), alSym("write"), alSym("fd"), alSym("buf"), alSym("n")}},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_pal_stat",
			[]any{
				[]any{alSym("path"), alSym("i64")},
				[]any{alSym("nofollow"), alSym("i64")},
				[]any{alSym("out_i"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("impl"),
				[]any{
					alSym("apple"),
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("sb_i"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 160}}},
							[]any{
								alSym("rc"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("nofollow"), 0},
									[]any{
										alSym("sext"),
										alSym("i64"),
										[]any{
											alSym("trunc"),
											alSym("i32"),
											[]any{alSym("call-ext-raw"), "lstat", 0, alSym("path"), alSym("sb_i")},
										},
									},
									[]any{
										alSym("sext"),
										alSym("i64"),
										[]any{
											alSym("trunc"),
											alSym("i32"),
											[]any{alSym("call-ext-raw"), "stat", 0, alSym("path"), alSym("sb_i")},
										},
									},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("<"), alSym("rc"), 0},
							[]any{alSym("tailcall"), "rt_pal_neg_errno"},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{alSym("sbp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("sb_i")}},
								[]any{alSym("out"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("out_i")}},
								[]any{
									alSym("sdev"),
									alSym("i64"),
									[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("sbp"), 0}},
								},
							},
							[]any{
								alSym("store"),
								alSym("i32"),
								alSym("out"),
								0,
								[]any{alSym("zext"), alSym("i32"), []any{alSym("load"), alSym("i16"), alSym("sbp"), 4}},
							},
							[]any{alSym("store"), alSym("i32"), alSym("out"), 4, []any{alSym("trunc"), alSym("i32"), 0}},
							[]any{
								alSym("store"),
								alSym("i64"),
								alSym("out"),
								8,
								[]any{alSym("load"), alSym("i64"), alSym("sbp"), 96},
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								alSym("out"),
								16,
								[]any{alSym("load"), alSym("i64"), alSym("sbp"), 48},
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								alSym("out"),
								24,
								[]any{alSym("load"), alSym("i64"), alSym("sbp"), 56},
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								alSym("out"),
								32,
								[]any{alSym("load"), alSym("i64"), alSym("sbp"), 8},
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								alSym("out"),
								40,
								[]any{
									alSym("or"),
									[]any{alSym("shl"), []any{alSym("and"), []any{alSym("shr"), alSym("sdev"), 24}, 255}, 32},
									[]any{alSym("and"), alSym("sdev"), 16777215},
								},
							},
							[]any{alSym("ret"), 0},
						},
					},
				},
				[]any{
					alSym("portable"),
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("tmp"), alSym("ptr"), []any{alSym("alloca"), 48}},
							[]any{
								alSym("rc"),
								alSym("i64"),
								[]any{alSym("call"), "rt_w1s_stat_path", alSym("path"), alSym("nofollow"), alSym("tmp")},
							},
						},
						[]any{alSym("if"), []any{alSym("!="), alSym("rc"), 0}, []any{alSym("ret"), alSym("rc")}},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("out"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("out_i")}}},
							[]any{
								alSym("store"),
								alSym("i32"),
								alSym("out"),
								0,
								[]any{alSym("trunc"), alSym("i32"), []any{alSym("load"), alSym("i64"), alSym("tmp"), 0}},
							},
							[]any{alSym("store"), alSym("i32"), alSym("out"), 4, []any{alSym("trunc"), alSym("i32"), 0}},
							[]any{
								alSym("store"),
								alSym("i64"),
								alSym("out"),
								8,
								[]any{alSym("load"), alSym("i64"), alSym("tmp"), 8},
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								alSym("out"),
								16,
								[]any{alSym("load"), alSym("i64"), alSym("tmp"), 16},
							},
							[]any{alSym("store"), alSym("i64"), alSym("out"), 24, 0},
							[]any{
								alSym("store"),
								alSym("i64"),
								alSym("out"),
								32,
								[]any{alSym("load"), alSym("i64"), alSym("tmp"), 24},
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								alSym("out"),
								40,
								[]any{alSym("load"), alSym("i64"), alSym("tmp"), 32},
							},
							[]any{alSym("ret"), 0},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_pal_fstat",
			[]any{[]any{alSym("fd"), alSym("i64")}, []any{alSym("out_i"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("impl"),
				[]any{
					alSym("apple"),
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("sb_i"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 160}}},
							[]any{
								alSym("rc"),
								alSym("i64"),
								[]any{
									alSym("sext"),
									alSym("i64"),
									[]any{
										alSym("trunc"),
										alSym("i32"),
										[]any{alSym("call-ext-raw"), "fstat", 0, alSym("fd"), alSym("sb_i")},
									},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("<"), alSym("rc"), 0},
							[]any{alSym("tailcall"), "rt_pal_neg_errno"},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{alSym("sbp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("sb_i")}},
								[]any{alSym("out"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("out_i")}},
								[]any{
									alSym("sdev"),
									alSym("i64"),
									[]any{alSym("zext"), alSym("i64"), []any{alSym("load"), alSym("i32"), alSym("sbp"), 0}},
								},
							},
							[]any{
								alSym("store"),
								alSym("i32"),
								alSym("out"),
								0,
								[]any{alSym("zext"), alSym("i32"), []any{alSym("load"), alSym("i16"), alSym("sbp"), 4}},
							},
							[]any{alSym("store"), alSym("i32"), alSym("out"), 4, []any{alSym("trunc"), alSym("i32"), 0}},
							[]any{
								alSym("store"),
								alSym("i64"),
								alSym("out"),
								8,
								[]any{alSym("load"), alSym("i64"), alSym("sbp"), 96},
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								alSym("out"),
								16,
								[]any{alSym("load"), alSym("i64"), alSym("sbp"), 48},
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								alSym("out"),
								24,
								[]any{alSym("load"), alSym("i64"), alSym("sbp"), 56},
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								alSym("out"),
								32,
								[]any{alSym("load"), alSym("i64"), alSym("sbp"), 8},
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								alSym("out"),
								40,
								[]any{
									alSym("or"),
									[]any{alSym("shl"), []any{alSym("and"), []any{alSym("shr"), alSym("sdev"), 24}, 255}, 32},
									[]any{alSym("and"), alSym("sdev"), 16777215},
								},
							},
							[]any{alSym("ret"), 0},
						},
					},
				},
				[]any{
					alSym("portable"),
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("tmp"), alSym("ptr"), []any{alSym("alloca"), 48}},
							[]any{
								alSym("rc"),
								alSym("i64"),
								[]any{alSym("call"), "rt_w1s_stat_fd", alSym("fd"), alSym("tmp")},
							},
						},
						[]any{alSym("if"), []any{alSym("!="), alSym("rc"), 0}, []any{alSym("ret"), alSym("rc")}},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("out"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("out_i")}}},
							[]any{
								alSym("store"),
								alSym("i32"),
								alSym("out"),
								0,
								[]any{alSym("trunc"), alSym("i32"), []any{alSym("load"), alSym("i64"), alSym("tmp"), 0}},
							},
							[]any{alSym("store"), alSym("i32"), alSym("out"), 4, []any{alSym("trunc"), alSym("i32"), 0}},
							[]any{
								alSym("store"),
								alSym("i64"),
								alSym("out"),
								8,
								[]any{alSym("load"), alSym("i64"), alSym("tmp"), 8},
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								alSym("out"),
								16,
								[]any{alSym("load"), alSym("i64"), alSym("tmp"), 16},
							},
							[]any{alSym("store"), alSym("i64"), alSym("out"), 24, 0},
							[]any{
								alSym("store"),
								alSym("i64"),
								alSym("out"),
								32,
								[]any{alSym("load"), alSym("i64"), alSym("tmp"), 24},
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								alSym("out"),
								40,
								[]any{alSym("load"), alSym("i64"), alSym("tmp"), 32},
							},
							[]any{alSym("ret"), 0},
						},
					},
				},
			},
		},
	}
}

// Wrap path operations and descriptor flag changes in the PAL ABI.
// local
func xaAirRtPalFsPathsAndFlags() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_pal_mkdir",
			[]any{[]any{alSym("path"), alSym("i64")}, []any{alSym("mode"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("impl"),
				[]any{
					alSym("apple"),
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("rc"),
								alSym("i64"),
								[]any{
									alSym("sext"),
									alSym("i64"),
									[]any{
										alSym("trunc"),
										alSym("i32"),
										[]any{alSym("call-ext-raw"), "mkdir", 0, alSym("path"), alSym("mode")},
									},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("<"), alSym("rc"), 0},
							[]any{alSym("tailcall"), "rt_pal_neg_errno"},
						},
						[]any{alSym("ret"), 0},
					},
				},
				[]any{
					alSym("portable"),
					[]any{alSym("ret"), []any{alSym("sys"), alSym("mkdirat"), -100, alSym("path"), alSym("mode")}},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_pal_unlink",
			[]any{[]any{alSym("path"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("impl"),
				[]any{
					alSym("apple"),
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("rc"),
								alSym("i64"),
								[]any{
									alSym("sext"),
									alSym("i64"),
									[]any{alSym("trunc"), alSym("i32"), []any{alSym("call-ext-raw"), "unlink", 0, alSym("path")}},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("<"), alSym("rc"), 0},
							[]any{alSym("tailcall"), "rt_pal_neg_errno"},
						},
						[]any{alSym("ret"), 0},
					},
				},
				[]any{
					alSym("portable"),
					[]any{alSym("ret"), []any{alSym("sys"), alSym("unlinkat"), -100, alSym("path"), 0}},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_pal_rename",
			[]any{[]any{alSym("src"), alSym("i64")}, []any{alSym("dst"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("impl"),
				[]any{
					alSym("apple"),
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("rc"),
								alSym("i64"),
								[]any{
									alSym("sext"),
									alSym("i64"),
									[]any{
										alSym("trunc"),
										alSym("i32"),
										[]any{alSym("call-ext-raw"), "rename", 0, alSym("src"), alSym("dst")},
									},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("<"), alSym("rc"), 0},
							[]any{alSym("tailcall"), "rt_pal_neg_errno"},
						},
						[]any{alSym("ret"), 0},
					},
				},
				[]any{
					alSym("portable"),
					[]any{
						alSym("ret"),
						[]any{alSym("sys"), alSym("renameat"), -100, alSym("src"), -100, alSym("dst")},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_pal_readlink",
			[]any{
				[]any{alSym("path"), alSym("i64")},
				[]any{alSym("buf"), alSym("i64")},
				[]any{alSym("buflen"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("impl"),
				[]any{
					alSym("apple"),
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("rc"),
								alSym("i64"),
								[]any{alSym("call-ext-raw"), "readlink", 0, alSym("path"), alSym("buf"), alSym("buflen")},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("<"), alSym("rc"), 0},
							[]any{alSym("tailcall"), "rt_pal_neg_errno"},
						},
						[]any{alSym("ret"), alSym("rc")},
					},
				},
				[]any{
					alSym("portable"),
					[]any{
						alSym("ret"),
						[]any{alSym("sys"), alSym("readlinkat"), -100, alSym("path"), alSym("buf"), alSym("buflen")},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_pal_getcwd",
			[]any{[]any{alSym("buf"), alSym("i64")}, []any{alSym("buflen"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("impl"),
				[]any{
					alSym("apple"),
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("p"),
								alSym("i64"),
								[]any{alSym("call-ext-raw"), "getcwd", 0, alSym("buf"), alSym("buflen")},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("p"), 0},
							[]any{alSym("tailcall"), "rt_pal_neg_errno"},
						},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("n"), alSym("i64"), 0}},
							[]any{
								alSym("while"),
								[]any{
									alSym("and"),
									[]any{alSym("<"), alSym("n"), alSym("buflen")},
									[]any{
										alSym("!="),
										[]any{
											alSym("zext"),
											alSym("i64"),
											[]any{
												alSym("load"),
												alSym("i8"),
												[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("buf"), alSym("n")}},
												0,
											},
										},
										0,
									},
								},
								[]any{alSym("set!"), alSym("n"), []any{alSym("+"), alSym("n"), 1}},
							},
							[]any{alSym("ret"), []any{alSym("+"), alSym("n"), 1}},
						},
					},
				},
				[]any{
					alSym("portable"),
					[]any{alSym("ret"), []any{alSym("sys"), alSym("getcwd"), alSym("buf"), alSym("buflen")}},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_pal_chmod",
			[]any{[]any{alSym("path"), alSym("i64")}, []any{alSym("mode"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("impl"),
				[]any{
					alSym("apple"),
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("rc"),
								alSym("i64"),
								[]any{
									alSym("sext"),
									alSym("i64"),
									[]any{
										alSym("trunc"),
										alSym("i32"),
										[]any{alSym("call-ext-raw"), "chmod", 0, alSym("path"), alSym("mode")},
									},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("<"), alSym("rc"), 0},
							[]any{alSym("tailcall"), "rt_pal_neg_errno"},
						},
						[]any{alSym("ret"), 0},
					},
				},
				[]any{
					alSym("portable"),
					[]any{
						alSym("ret"),
						[]any{alSym("sys"), alSym("fchmodat"), -100, alSym("path"), alSym("mode"), 0},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_pal_fcntl_nonblock",
			[]any{[]any{alSym("fd"), alSym("i64")}, []any{alSym("on"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("impl"),
				[]any{
					alSym("apple"),
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("fl"),
								alSym("i64"),
								[]any{
									alSym("sext"),
									alSym("i64"),
									[]any{alSym("trunc"), alSym("i32"), []any{alSym("call-ext-raw"), "fcntl", 2, alSym("fd"), 3}},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("<"), alSym("fl"), 0},
							[]any{alSym("tailcall"), "rt_pal_neg_errno"},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("nfl"),
									alSym("i64"),
									[]any{
										alSym("if"),
										[]any{alSym("!="), alSym("on"), 0},
										[]any{alSym("or"), alSym("fl"), 4},
										[]any{alSym("and"), alSym("fl"), -5},
									},
								},
								[]any{
									alSym("rc"),
									alSym("i64"),
									[]any{
										alSym("sext"),
										alSym("i64"),
										[]any{
											alSym("trunc"),
											alSym("i32"),
											[]any{alSym("call-ext-raw"), "fcntl", 2, alSym("fd"), 4, alSym("nfl")},
										},
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("<"), alSym("rc"), 0},
								[]any{alSym("tailcall"), "rt_pal_neg_errno"},
							},
							[]any{alSym("ret"), 0},
						},
					},
				},
				[]any{
					alSym("portable"),
					[]any{
						alSym("let"),
						[]any{[]any{alSym("fl"), alSym("i64"), []any{alSym("sys"), alSym("fcntl"), alSym("fd"), 3, 0}}},
						[]any{alSym("if"), []any{alSym("<"), alSym("fl"), 0}, []any{alSym("ret"), alSym("fl")}},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("nfl"),
									alSym("i64"),
									[]any{
										alSym("if"),
										[]any{alSym("!="), alSym("on"), 0},
										[]any{alSym("or"), alSym("fl"), 2048},
										[]any{alSym("and"), alSym("fl"), -2049},
									},
								},
							},
							[]any{alSym("ret"), []any{alSym("sys"), alSym("fcntl"), alSym("fd"), 4, alSym("nfl")}},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_pal_fcntl_cloexec",
			[]any{[]any{alSym("fd"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("impl"),
				[]any{
					alSym("apple"),
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("rc"),
								alSym("i64"),
								[]any{
									alSym("sext"),
									alSym("i64"),
									[]any{alSym("trunc"), alSym("i32"), []any{alSym("call-ext-raw"), "fcntl", 2, alSym("fd"), 2, 1}},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("<"), alSym("rc"), 0},
							[]any{alSym("tailcall"), "rt_pal_neg_errno"},
						},
						[]any{alSym("ret"), 0},
					},
				},
				[]any{
					alSym("portable"),
					[]any{alSym("ret"), []any{alSym("sys"), alSym("fcntl"), alSym("fd"), 2, 1}},
				},
			},
		},
	}
}

// Provide clocks, RNG, exit, pipes, and executable path lookup.
// local
func xaAirRtPalFsProcessBasics() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_pal_clock_ns",
			nil,
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("impl"),
				[]any{
					alSym("apple"),
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("ts_i"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 16}}},
							[]any{
								alSym("rc"),
								alSym("i64"),
								[]any{
									alSym("sext"),
									alSym("i64"),
									[]any{
										alSym("trunc"),
										alSym("i32"),
										[]any{alSym("call-ext-raw"), "clock_gettime", 0, 6, alSym("ts_i")},
									},
								},
							},
						},
						[]any{alSym("if"), []any{alSym("<"), alSym("rc"), 0}, []any{alSym("ret"), 0}},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("ts"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("ts_i")}}},
							[]any{
								alSym("ret"),
								[]any{
									alSym("+"),
									[]any{alSym("*"), []any{alSym("load"), alSym("i64"), alSym("ts"), 0}, 1000000000},
									[]any{alSym("load"), alSym("i64"), alSym("ts"), 8},
								},
							},
						},
					},
				},
				[]any{
					alSym("portable"),
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("ts"), alSym("ptr"), []any{alSym("alloca"), 16}},
							[]any{
								alSym("_rc"),
								alSym("i64"),
								[]any{alSym("sys"), alSym("clock_gettime"), 1, []any{alSym("ptr->i64"), alSym("ts")}},
							},
						},
						[]any{
							alSym("ret"),
							[]any{
								alSym("+"),
								[]any{alSym("*"), []any{alSym("load"), alSym("i64"), alSym("ts"), 0}, 1000000000},
								[]any{alSym("load"), alSym("i64"), alSym("ts"), 8},
							},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_pal_nanosleep",
			[]any{[]any{alSym("ns"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("if"), []any{alSym("<="), alSym("ns"), 0}, []any{alSym("ret"), 0}},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("ts_i"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 16}}},
					[]any{alSym("ts"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("ts_i")}},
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
					[]any{alSym("srem"), alSym("ns"), 1000000000},
				},
				[]any{
					alSym("impl"),
					[]any{
						alSym("apple"),
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("rc"),
									alSym("i64"),
									[]any{
										alSym("sext"),
										alSym("i64"),
										[]any{
											alSym("trunc"),
											alSym("i32"),
											[]any{alSym("call-ext-raw"), "nanosleep", 0, alSym("ts_i"), 0},
										},
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("<"), alSym("rc"), 0},
								[]any{alSym("tailcall"), "rt_pal_neg_errno"},
							},
							[]any{alSym("ret"), 0},
						},
					},
					[]any{
						alSym("portable"),
						[]any{alSym("ret"), []any{alSym("sys"), alSym("nanosleep"), alSym("ts_i"), 0}},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_pal_getrandom",
			[]any{[]any{alSym("buf"), alSym("i64")}, []any{alSym("n"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("impl"),
				[]any{
					alSym("apple"),
					[]any{alSym("call-ext-raw-void"), "arc4random_buf", 0, alSym("buf"), alSym("n")},
					[]any{alSym("ret"), alSym("n")},
				},
				[]any{
					alSym("portable"),
					[]any{alSym("ret"), []any{alSym("sys"), alSym("getrandom"), alSym("buf"), alSym("n"), 0}},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_pal_exit",
			[]any{[]any{alSym("code"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("impl"),
				[]any{alSym("apple"), []any{alSym("call-ext-raw-void"), "_exit", 0, alSym("code")}},
				[]any{alSym("portable"), []any{alSym("sys-void"), alSym("exit_group"), alSym("code")}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_pal_pipe",
			[]any{[]any{alSym("fds_ptr"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("impl"),
				[]any{
					alSym("apple"),
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("rc"),
								alSym("i64"),
								[]any{
									alSym("sext"),
									alSym("i64"),
									[]any{alSym("trunc"), alSym("i32"), []any{alSym("call-ext-raw"), "pipe", 0, alSym("fds_ptr")}},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("<"), alSym("rc"), 0},
							[]any{alSym("tailcall"), "rt_pal_neg_errno"},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("rfd"),
									alSym("i64"),
									[]any{
										alSym("sext"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("fds_ptr")}, 0},
									},
								},
								[]any{
									alSym("wfd"),
									alSym("i64"),
									[]any{
										alSym("sext"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("fds_ptr")}, 4},
									},
								},
							},
							[]any{alSym("call-void"), "rt_pal_fcntl_cloexec", alSym("rfd")},
							[]any{alSym("call-void"), "rt_pal_fcntl_cloexec", alSym("wfd")},
							[]any{alSym("ret"), 0},
						},
					},
				},
				[]any{
					alSym("portable"),
					[]any{alSym("ret"), []any{alSym("sys"), alSym("pipe2"), alSym("fds_ptr"), 524288}},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_pal_self_exe",
			[]any{[]any{alSym("buf"), alSym("i64")}, []any{alSym("buflen"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("impl"),
				[]any{
					alSym("darwin"),
					[]any{
						alSym("let"),
						[]any{[]any{alSym("sz_i"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 8}}}},
						[]any{
							alSym("store"),
							alSym("i32"),
							[]any{alSym("i64->ptr"), alSym("sz_i")},
							0,
							[]any{alSym("trunc"), alSym("i32"), alSym("buflen")},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("rc"),
									alSym("i64"),
									[]any{
										alSym("sext"),
										alSym("i64"),
										[]any{
											alSym("trunc"),
											alSym("i32"),
											[]any{alSym("call-ext-raw"), "_NSGetExecutablePath", 0, alSym("buf"), alSym("sz_i")},
										},
									},
								},
							},
							[]any{alSym("if"), []any{alSym("!="), alSym("rc"), 0}, []any{alSym("ret"), -34}},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("n"), alSym("i64"), 0}},
								[]any{
									alSym("while"),
									[]any{
										alSym("and"),
										[]any{alSym("<"), alSym("n"), alSym("buflen")},
										[]any{
											alSym("!="),
											[]any{
												alSym("zext"),
												alSym("i64"),
												[]any{
													alSym("load"),
													alSym("i8"),
													[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("buf"), alSym("n")}},
													0,
												},
											},
											0,
										},
									},
									[]any{alSym("set!"), alSym("n"), []any{alSym("+"), alSym("n"), 1}},
								},
								[]any{alSym("ret"), alSym("n")},
							},
						},
					},
				},
				[]any{alSym("ios"), []any{alSym("ret"), -38}},
				[]any{alSym("ios-sim"), []any{alSym("ret"), -38}},
				[]any{alSym("portable"), []any{alSym("ret"), -38}},
			},
		},
	}
}

// Enumerate directory entries through the native filesystem ABI.
// local
func xaAirRtPalFsDirectoryList() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_pal_dir_list",
			[]any{[]any{alSym("path_cstr"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("impl"),
				[]any{
					alSym("apple"),
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("dirp"),
								alSym("i64"),
								[]any{alSym("call-ext-raw"), "opendir", 0, alSym("path_cstr")},
							},
						},
						[]any{alSym("if"), []any{alSym("=="), alSym("dirp"), 0}, []any{alSym("ret"), []any{nil}}},
						[]any{
							alSym("let"),
							[]any{
								[]any{alSym("buf"), alSym("i64"), []any{alSym("sys"), alSym("mmap"), 0, 65536, 3, 34, -1, 0}},
								[]any{alSym("cap"), alSym("i64"), 65536},
								[]any{alSym("used"), alSym("i64"), 0},
								[]any{alSym("oom"), alSym("i64"), 0},
							},
							[]any{
								alSym("if"),
								[]any{alSym("or"), []any{alSym("<="), alSym("buf"), 0}, []any{alSym("u>"), alSym("buf"), -4096}},
								[]any{
									alSym("progn"),
									[]any{alSym("call-ext-raw-void"), "closedir", 0, alSym("dirp")},
									[]any{alSym("call-void"), "rt_gc_oom"},
									[]any{alSym("ret"), []any{nil}},
								},
							},
							[]any{
								alSym("while"),
								[]any{alSym("=="), 1, 1},
								[]any{
									alSym("let"),
									[]any{[]any{alSym("ent"), alSym("i64"), []any{alSym("call-ext-raw"), "readdir", 0, alSym("dirp")}}},
									[]any{alSym("if"), []any{alSym("=="), alSym("ent"), 0}, []any{alSym("break")}},
									[]any{
										alSym("let*"),
										[]any{
											[]any{
												alSym("namlen"),
												alSym("i64"),
												[]any{
													alSym("zext"),
													alSym("i64"),
													[]any{alSym("load"), alSym("i16"), []any{alSym("i64->ptr"), alSym("ent")}, 18},
												},
											},
											[]any{alSym("name_p"), alSym("i64"), []any{alSym("+"), alSym("ent"), 21}},
											[]any{alSym("skip"), alSym("i64"), 0},
										},
										[]any{
											alSym("if"),
											[]any{alSym("=="), alSym("namlen"), 1},
											[]any{
												alSym("if"),
												[]any{
													alSym("=="),
													[]any{
														alSym("zext"),
														alSym("i64"),
														[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("name_p")}, 0},
													},
													46,
												},
												[]any{alSym("set!"), alSym("skip"), 1},
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym("=="), alSym("namlen"), 2},
											[]any{
												alSym("if"),
												[]any{
													alSym("and"),
													[]any{
														alSym("=="),
														[]any{
															alSym("zext"),
															alSym("i64"),
															[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("name_p")}, 0},
														},
														46,
													},
													[]any{
														alSym("=="),
														[]any{
															alSym("zext"),
															alSym("i64"),
															[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("name_p")}, 1},
														},
														46,
													},
												},
												[]any{alSym("set!"), alSym("skip"), 1},
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym("=="), alSym("skip"), 0},
											[]any{
												alSym("progn"),
												[]any{
													alSym("if"),
													[]any{
														alSym("u>"),
														[]any{alSym("+"), []any{alSym("+"), alSym("used"), alSym("namlen")}, 2},
														alSym("cap"),
													},
													[]any{
														alSym("let"),
														[]any{
															[]any{
																alSym("nb"),
																alSym("i64"),
																[]any{alSym("sys"), alSym("mmap"), 0, []any{alSym("shl"), alSym("cap"), 1}, 3, 34, -1, 0},
															},
														},
														[]any{
															alSym("if"),
															[]any{alSym("or"), []any{alSym("<="), alSym("nb"), 0}, []any{alSym("u>"), alSym("nb"), -4096}},
															[]any{alSym("progn"), []any{alSym("set!"), alSym("oom"), 1}, []any{alSym("break")}},
														},
														[]any{
															alSym("memcpy"),
															[]any{alSym("i64->ptr"), alSym("nb")},
															[]any{alSym("i64->ptr"), alSym("buf")},
															alSym("used"),
														},
														[]any{alSym("sys-void"), alSym("munmap"), alSym("buf"), alSym("cap")},
														[]any{alSym("set!"), alSym("buf"), alSym("nb")},
														[]any{alSym("set!"), alSym("cap"), []any{alSym("shl"), alSym("cap"), 1}},
													},
												},
												[]any{
													alSym("store"),
													alSym("i16"),
													[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("buf"), alSym("used")}},
													0,
													[]any{alSym("trunc"), alSym("i16"), alSym("namlen")},
												},
												[]any{
													alSym("if"),
													[]any{alSym(">"), alSym("namlen"), 0},
													[]any{
														alSym("memcpy"),
														[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("+"), alSym("buf"), alSym("used")}, 2}},
														[]any{alSym("i64->ptr"), alSym("name_p")},
														alSym("namlen"),
													},
												},
												[]any{
													alSym("set!"),
													alSym("used"),
													[]any{alSym("+"), []any{alSym("+"), alSym("used"), alSym("namlen")}, 2},
												},
											},
										},
									},
								},
							},
							[]any{alSym("call-ext-raw-void"), "closedir", 0, alSym("dirp")},
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("oom"), 0},
								[]any{
									alSym("progn"),
									[]any{alSym("sys-void"), alSym("munmap"), alSym("buf"), alSym("cap")},
									[]any{alSym("call-void"), "rt_gc_oom"},
									[]any{alSym("ret"), []any{nil}},
								},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{alSym("tc"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}},
									[]any{alSym("acc"), alSym("val"), []any{nil}},
									[]any{alSym("off"), alSym("i64"), 0},
								},
								[]any{
									alSym("store"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 88}},
									0,
									alSym("buf"),
								},
								[]any{
									alSym("store"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 312}},
									0,
									alSym("cap"),
								},
								[]any{
									alSym("while"),
									[]any{alSym("<"), alSym("off"), alSym("used")},
									[]any{
										alSym("let*"),
										[]any{
											[]any{
												alSym("nl"),
												alSym("i64"),
												[]any{
													alSym("zext"),
													alSym("i64"),
													[]any{
														alSym("load"),
														alSym("i16"),
														[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("buf"), alSym("off")}},
														0,
													},
												},
											},
											[]any{alSym("s"), alSym("val"), []any{alSym("call"), "rt_str_alloc", alSym("nl")}},
											[]any{
												alSym("dst"),
												alSym("i64"),
												[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("s")}, 2}, 16},
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym(">"), alSym("nl"), 0},
											[]any{
												alSym("memcpy"),
												[]any{alSym("i64->ptr"), alSym("dst")},
												[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("+"), alSym("buf"), alSym("off")}, 2}},
												alSym("nl"),
											},
										},
										[]any{alSym("set!"), alSym("acc"), []any{alSym("call"), "rt_b_cons", alSym("s"), alSym("acc")}},
										[]any{
											alSym("set!"),
											alSym("off"),
											[]any{alSym("+"), []any{alSym("+"), alSym("off"), alSym("nl")}, 2},
										},
									},
								},
								[]any{
									alSym("store"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 88}},
									0,
									0,
								},
								[]any{
									alSym("store"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 312}},
									0,
									0,
								},
								[]any{alSym("sys-void"), alSym("munmap"), alSym("buf"), alSym("cap")},
								[]any{alSym("ret"), alSym("acc")},
							},
						},
					},
				},
				[]any{alSym("portable"), []any{alSym("ret"), []any{nil}}},
			},
		},
	}
}

// Provide process spawning and PATH-based executable lookup.
// local
func xaAirRtPalFsSpawn() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_pal_posix_spawn",
			[]any{
				[]any{alSym("pid_out"), alSym("i64")},
				[]any{alSym("path"), alSym("i64")},
				[]any{alSym("file_actions"), alSym("i64")},
				[]any{alSym("attrp"), alSym("i64")},
				[]any{alSym("argv"), alSym("i64")},
				[]any{alSym("envp"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("impl"),
				[]any{
					alSym("darwin"),
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("rc"),
								alSym("i64"),
								[]any{
									alSym("sext"),
									alSym("i64"),
									[]any{
										alSym("trunc"),
										alSym("i32"),
										[]any{
											alSym("call-ext-raw"),
											"posix_spawn",
											0,
											alSym("pid_out"),
											alSym("path"),
											alSym("file_actions"),
											alSym("attrp"),
											alSym("argv"),
											alSym("envp"),
										},
									},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("rc"), 0},
							[]any{
								alSym("ret"),
								[]any{alSym("-"), 0, []any{alSym("call"), "rt_pal_map_os_errno", alSym("rc")}},
							},
						},
						[]any{alSym("ret"), 0},
					},
				},
				[]any{alSym("ios"), []any{alSym("ret"), -38}},
				[]any{alSym("ios-sim"), []any{alSym("ret"), -38}},
				[]any{alSym("portable"), []any{alSym("ret"), -38}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_pal_spawn_exec",
			[]any{
				[]any{alSym("path"), alSym("i64")},
				[]any{alSym("argv"), alSym("i64")},
				[]any{alSym("envp"), alSym("i64")},
				[]any{alSym("in_fd"), alSym("i64")},
				[]any{alSym("out_fd"), alSym("i64")},
				[]any{alSym("err_fd"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("impl"),
				[]any{
					alSym("darwin"),
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("attr_i"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 8}}},
							[]any{alSym("fa_i"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 8}}},
							[]any{alSym("sigset_i"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 8}}},
							[]any{alSym("pid_i"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 8}}},
							[]any{
								alSym("rc1"),
								alSym("i64"),
								[]any{
									alSym("sext"),
									alSym("i64"),
									[]any{
										alSym("trunc"),
										alSym("i32"),
										[]any{alSym("call-ext-raw"), "posix_spawnattr_init", 0, alSym("attr_i")},
									},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("rc1"), 0},
							[]any{
								alSym("ret"),
								[]any{alSym("-"), 0, []any{alSym("call"), "rt_pal_map_os_errno", alSym("rc1")}},
							},
						},
						[]any{alSym("call-ext-raw-void"), "posix_spawnattr_setflags", 0, alSym("attr_i"), 16388},
						[]any{
							alSym("store"),
							alSym("i32"),
							[]any{alSym("i64->ptr"), alSym("sigset_i")},
							0,
							[]any{alSym("trunc"), alSym("i32"), 16781312},
						},
						[]any{
							alSym("call-ext-raw-void"),
							"posix_spawnattr_setsigdefault",
							0,
							alSym("attr_i"),
							alSym("sigset_i"),
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("rc2"),
									alSym("i64"),
									[]any{
										alSym("sext"),
										alSym("i64"),
										[]any{
											alSym("trunc"),
											alSym("i32"),
											[]any{alSym("call-ext-raw"), "posix_spawn_file_actions_init", 0, alSym("fa_i")},
										},
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("rc2"), 0},
								[]any{
									alSym("progn"),
									[]any{alSym("call-ext-raw-void"), "posix_spawnattr_destroy", 0, alSym("attr_i")},
									[]any{
										alSym("ret"),
										[]any{alSym("-"), 0, []any{alSym("call"), "rt_pal_map_os_errno", alSym("rc2")}},
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym(">="), alSym("in_fd"), 0},
									[]any{alSym("!="), alSym("in_fd"), 0},
								},
								[]any{
									alSym("call-ext-raw-void"),
									"posix_spawn_file_actions_adddup2",
									0,
									alSym("fa_i"),
									alSym("in_fd"),
									0,
								},
								[]any{alSym("call-ext-raw-void"), "posix_spawn_file_actions_addinherit_np", 0, alSym("fa_i"), 0},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym(">="), alSym("out_fd"), 0},
									[]any{alSym("!="), alSym("out_fd"), 1},
								},
								[]any{
									alSym("call-ext-raw-void"),
									"posix_spawn_file_actions_adddup2",
									0,
									alSym("fa_i"),
									alSym("out_fd"),
									1,
								},
								[]any{alSym("call-ext-raw-void"), "posix_spawn_file_actions_addinherit_np", 0, alSym("fa_i"), 1},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym(">="), alSym("err_fd"), 0},
									[]any{alSym("!="), alSym("err_fd"), 2},
								},
								[]any{
									alSym("call-ext-raw-void"),
									"posix_spawn_file_actions_adddup2",
									0,
									alSym("fa_i"),
									alSym("err_fd"),
									2,
								},
								[]any{alSym("call-ext-raw-void"), "posix_spawn_file_actions_addinherit_np", 0, alSym("fa_i"), 2},
							},
							[]any{
								alSym("store"),
								alSym("i32"),
								[]any{alSym("i64->ptr"), alSym("pid_i")},
								0,
								[]any{alSym("trunc"), alSym("i32"), 0},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("rc3"),
										alSym("i64"),
										[]any{
											alSym("sext"),
											alSym("i64"),
											[]any{
												alSym("trunc"),
												alSym("i32"),
												[]any{
													alSym("call-ext-raw"),
													"posix_spawn",
													0,
													alSym("pid_i"),
													alSym("path"),
													alSym("fa_i"),
													alSym("attr_i"),
													alSym("argv"),
													[]any{
														alSym("if"),
														[]any{alSym("!="), alSym("envp"), 0},
														alSym("envp"),
														[]any{
															alSym("load"),
															alSym("i64"),
															[]any{alSym("i64->ptr"), []any{alSym("call-ext-raw"), "_NSGetEnviron", 0}},
															0,
														},
													},
												},
											},
										},
									},
								},
								[]any{alSym("call-ext-raw-void"), "posix_spawn_file_actions_destroy", 0, alSym("fa_i")},
								[]any{alSym("call-ext-raw-void"), "posix_spawnattr_destroy", 0, alSym("attr_i")},
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("rc3"), 0},
									[]any{
										alSym("ret"),
										[]any{alSym("-"), 0, []any{alSym("call"), "rt_pal_map_os_errno", alSym("rc3")}},
									},
								},
								[]any{
									alSym("ret"),
									[]any{
										alSym("sext"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("pid_i")}, 0},
									},
								},
							},
						},
					},
				},
				[]any{alSym("ios"), []any{alSym("ret"), -38}},
				[]any{alSym("ios-sim"), []any{alSym("ret"), -38}},
				[]any{alSym("portable"), []any{alSym("ret"), -38}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_pal_spawn_exec_search",
			[]any{
				[]any{alSym("cmd"), alSym("i64")},
				[]any{alSym("argv"), alSym("i64")},
				[]any{alSym("envp"), alSym("i64")},
				[]any{alSym("in_fd"), alSym("i64")},
				[]any{alSym("out_fd"), alSym("i64")},
				[]any{alSym("err_fd"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("impl"),
				[]any{
					alSym("darwin"),
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("clen"), alSym("i64"), 0},
							[]any{alSym("has_slash"), alSym("i64"), 0},
							[]any{alSym("pid"), alSym("i64"), -2},
							[]any{alSym("k"), alSym("i64"), 0},
							[]any{alSym("pbuf"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 512}}},
							[]any{alSym("st_buf"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 160}}},
						},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("clen"), 4096},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("c"),
										alSym("i64"),
										[]any{
											alSym("zext"),
											alSym("i64"),
											[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("cmd")}, alSym("clen")},
										},
									},
								},
								[]any{alSym("if"), []any{alSym("=="), alSym("c"), 0}, []any{alSym("break")}},
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("c"), 47},
									[]any{alSym("set!"), alSym("has_slash"), 1},
								},
							},
							[]any{alSym("set!"), alSym("clen"), []any{alSym("+"), alSym("clen"), 1}},
						},
						[]any{alSym("if"), []any{alSym("=="), alSym("clen"), 0}, []any{alSym("ret"), -2}},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("has_slash"), 0},
							[]any{
								alSym("tailcall"),
								"rt_pal_spawn_exec",
								alSym("cmd"),
								alSym("argv"),
								alSym("envp"),
								alSym("in_fd"),
								alSym("out_fd"),
								alSym("err_fd"),
							},
						},
						[]any{alSym("if"), []any{alSym(">="), alSym("clen"), 480}, []any{alSym("ret"), -36}},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("k"), 3},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("pv"),
										alSym("val"),
										[]any{
											alSym("if"),
											[]any{alSym("=="), alSym("k"), 0},
											[]any{alSym("data"), "rt_d_w1s_usrbin"},
											[]any{
												alSym("if"),
												[]any{alSym("=="), alSym("k"), 1},
												[]any{alSym("data"), "rt_d_w1s_bin"},
												[]any{alSym("data"), "rt_d_w1s_usrlocbin"},
											},
										},
									},
									[]any{alSym("po"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("pv")}, 2}},
									[]any{
										alSym("pl"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("po")}, 8},
									},
								},
								[]any{
									alSym("memcpy"),
									[]any{alSym("i64->ptr"), alSym("pbuf")},
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("po"), 16}},
									alSym("pl"),
								},
								[]any{
									alSym("memcpy"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("pbuf"), alSym("pl")}},
									[]any{alSym("i64->ptr"), alSym("cmd")},
									[]any{alSym("+"), alSym("clen"), 1},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("=="),
										[]any{
											alSym("sext"),
											alSym("i64"),
											[]any{
												alSym("trunc"),
												alSym("i32"),
												[]any{alSym("call-ext-raw"), "stat", 0, alSym("pbuf"), alSym("st_buf")},
											},
										},
										0,
									},
									[]any{
										alSym("progn"),
										[]any{
											alSym("set!"),
											alSym("pid"),
											[]any{
												alSym("call"),
												"rt_pal_spawn_exec",
												alSym("pbuf"),
												alSym("argv"),
												alSym("envp"),
												alSym("in_fd"),
												alSym("out_fd"),
												alSym("err_fd"),
											},
										},
										[]any{alSym("break")},
									},
								},
							},
							[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
						},
						[]any{alSym("ret"), alSym("pid")},
					},
				},
				[]any{alSym("portable"), []any{alSym("ret"), -38}},
			},
		},
	}
}

// Return PAL file, filesystem, time, RNG, and process routines.
func xaAirRtPalFsRoutines() any {
	__th_1 := xaAirRtPalFsSpawn()
	__th_2 := xaAppendFast(xaAirRtPalFsDirectoryList(), __th_1)
	__th_3 := xaAppendFast(xaAirRtPalFsProcessBasics(), __th_2)
	__th_4 := xaAppendFast(xaAirRtPalFsPathsAndFlags(), __th_3)
	return xaAppendFast(xaAirRtPalFsFileIo(), __th_4)
}

