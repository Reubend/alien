// [Alien pure view (go) | 28 fns, 0 structs | 0 effectful]
package alien

// Alien semantics helpers used below
type AlSym string

func alSym(s string) AlSym { return AlSym(s) }

// Part 1 of the lock and wire-codec routine bundle assembled by xa-air-rt-w2p-lock-codec-routines: rt_spin_lock .. rt_w2p_tc_lock_clr (4 routines).
// local
func xaAirRtW2pLockPart01() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_spin_lock",
			[]any{[]any{alSym("lock_ptr"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("lp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("lock_ptr")}}},
				[]any{
					alSym("if"),
					[]any{alSym("=="), []any{alSym("xchg"), alSym("i64"), alSym("lp"), 0, 1}, 0},
					[]any{alSym("ret")},
				},
				[]any{
					alSym("while"),
					[]any{alSym("=="), 1, 1},
					[]any{
						alSym("while"),
						[]any{alSym("!="), []any{alSym("load-acq"), alSym("i64"), alSym("lp"), 0}, 0},
						[]any{alSym("spin-hint")},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), []any{alSym("xchg"), alSym("i64"), alSym("lp"), 0, 1}, 0},
						[]any{alSym("ret")},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_spin_unlock",
			[]any{[]any{alSym("lock_ptr"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("lock_ptr")}, 0, 0},
		},
		[]any{
			alSym("routine"),
			"rt_w2p_tc_lock_set",
			[]any{[]any{alSym("bit"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("lp"),
						alSym("ptr"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("tc-load"), alSym("base")}, 432}},
					},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					alSym("lp"),
					0,
					[]any{alSym("or"), []any{alSym("load"), alSym("i64"), alSym("lp"), 0}, alSym("bit")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w2p_tc_lock_clr",
			[]any{[]any{alSym("bit"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("lp"),
						alSym("ptr"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("tc-load"), alSym("base")}, 432}},
					},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					alSym("lp"),
					0,
					[]any{
						alSym("and"),
						[]any{alSym("load"), alSym("i64"), alSym("lp"), 0},
						[]any{alSym("xor"), -1, alSym("bit")},
					},
				},
			},
		},
	}
}

// Part 2 of the lock and wire-codec routine bundle assembled by xa-air-rt-w2p-lock-codec-routines: rt_perm_alloc_try .. rt_perm_alloc (2 routines).
// local
func xaAirRtW2pLockPart02() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_perm_alloc_try",
			[]any{[]any{alSym("nbytes"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("if"), []any{alSym("u>"), alSym("nbytes"), 536870912}, []any{alSym("ret"), 0}},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("sz"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{alSym("<="), alSym("nbytes"), 0},
							8,
							[]any{alSym("and"), []any{alSym("+"), alSym("nbytes"), 7}, -8},
						},
					},
					[]any{alSym("tc"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}},
					[]any{
						alSym("sb"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 320}},
							0,
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("and"), []any{alSym("!="), alSym("sb"), 2}, []any{alSym("u<="), alSym("sz"), 4096}},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("tp"),
								alSym("i64"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69936}},
									0,
								},
							},
							[]any{
								alSym("te"),
								alSym("i64"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69944}},
									0,
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("u<="), alSym("tp"), alSym("te")},
								[]any{alSym("u<="), alSym("sz"), []any{alSym("-"), alSym("te"), alSym("tp")}},
							},
							[]any{
								alSym("progn"),
								[]any{
									alSym("store"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69936}},
									0,
									[]any{alSym("+"), alSym("tp"), alSym("sz")},
								},
								[]any{alSym("ret"), alSym("tp")},
							},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{alSym("laddr"), alSym("i64"), []any{alSym("sym-addr"), "rt_perm_lock"}},
								[]any{alSym("lp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("laddr")}},
								[]any{alSym("tlp"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 432}}},
							},
							[]any{
								alSym("if"),
								[]any{alSym("!="), []any{alSym("xchg"), alSym("i64"), alSym("lp"), 0, 1}, 0},
								[]any{alSym("call-void"), "rt_spin_lock", alSym("laddr")},
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								alSym("tlp"),
								0,
								[]any{alSym("or"), []any{alSym("load"), alSym("i64"), alSym("tlp"), 0}, 1},
							},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("pp_addr"),
										alSym("ptr"),
										[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_perm_ptr"}},
									},
									[]any{
										alSym("pe_addr"),
										alSym("ptr"),
										[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_perm_end"}},
									},
									[]any{alSym("p"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("pp_addr"), 0}},
									[]any{alSym("pend"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("pe_addr"), 0}},
								},
								[]any{
									alSym("if"),
									[]any{alSym("u>"), []any{alSym("+"), alSym("p"), 32768}, alSym("pend")},
									[]any{
										alSym("let"),
										[]any{[]any{alSym("m"), alSym("i64"), []any{alSym("sys"), alSym("mmap"), 0, 8388608, 3, 34, -1, 0}}},
										[]any{
											alSym("if"),
											[]any{alSym("or"), []any{alSym("<="), alSym("m"), 0}, []any{alSym("u>"), alSym("m"), -4096}},
											[]any{
												alSym("progn"),
												[]any{
													alSym("store"),
													alSym("i64"),
													alSym("tlp"),
													0,
													[]any{alSym("and"), []any{alSym("load"), alSym("i64"), alSym("tlp"), 0}, -2},
												},
												[]any{alSym("store-rel"), alSym("i64"), alSym("lp"), 0, 0},
												[]any{alSym("ret"), 0},
											},
										},
										[]any{
											alSym("impl"),
											[]any{
												alSym("static"),
												[]any{alSym("set!"), alSym("p"), alSym("m")},
												[]any{alSym("set!"), alSym("pend"), []any{alSym("+"), alSym("m"), 8388608}},
												[]any{alSym("store"), alSym("i64"), alSym("pe_addr"), 0, alSym("pend")},
											},
											[]any{
												alSym("portable"),
												[]any{
													alSym("let"),
													[]any{
														[]any{
															alSym("hp_addr"),
															alSym("ptr"),
															[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_perm_chunk_head"}},
														},
													},
													[]any{
														alSym("store"),
														alSym("i64"),
														[]any{alSym("i64->ptr"), alSym("m")},
														0,
														[]any{alSym("load"), alSym("i64"), alSym("hp_addr"), 0},
													},
													[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("m")}, 8, 8388608},
													[]any{alSym("store"), alSym("i64"), alSym("hp_addr"), 0, alSym("m")},
												},
												[]any{alSym("set!"), alSym("p"), []any{alSym("+"), alSym("m"), 16}},
												[]any{alSym("set!"), alSym("pend"), []any{alSym("+"), alSym("m"), 8388608}},
												[]any{alSym("store"), alSym("i64"), alSym("pe_addr"), 0, alSym("pend")},
											},
										},
									},
								},
								[]any{alSym("store"), alSym("i64"), alSym("pp_addr"), 0, []any{alSym("+"), alSym("p"), 32768}},
								[]any{
									alSym("store"),
									alSym("i64"),
									alSym("tlp"),
									0,
									[]any{alSym("and"), []any{alSym("load"), alSym("i64"), alSym("tlp"), 0}, -2},
								},
								[]any{alSym("store-rel"), alSym("i64"), alSym("lp"), 0, 0},
								[]any{
									alSym("store"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69936}},
									0,
									[]any{alSym("+"), alSym("p"), alSym("sz")},
								},
								[]any{
									alSym("store"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69944}},
									0,
									[]any{alSym("+"), alSym("p"), 32768},
								},
								[]any{alSym("ret"), alSym("p")},
							},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("sb"), 2},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("cur_hp"), alSym("i64"), []any{alSym("hp-get")}},
							[]any{
								alSym("sbhp"),
								alSym("i64"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 408}},
									0,
								},
							},
							[]any{
								alSym("used"),
								alSym("i64"),
								[]any{
									alSym("if"),
									[]any{alSym("u>"), alSym("cur_hp"), alSym("sbhp")},
									[]any{alSym("-"), alSym("cur_hp"), alSym("sbhp")},
									0,
								},
							},
							[]any{
								alSym("mlft"),
								alSym("i64"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 336}},
									0,
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("or"),
								[]any{alSym("u>"), alSym("used"), alSym("mlft")},
								[]any{alSym("u>"), alSym("sz"), []any{alSym("-"), alSym("mlft"), alSym("used")}},
							},
							[]any{alSym("progn"), []any{alSym("call-void"), "rt_sandbox_mem_err"}, []any{alSym("ret"), 0}},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("nrem"),
									alSym("i64"),
									[]any{alSym("-"), []any{alSym("-"), alSym("mlft"), alSym("used")}, alSym("sz")},
								},
								[]any{
									alSym("orig_hl"),
									alSym("i64"),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 368}},
										0,
									},
								},
								[]any{
									alSym("avail"),
									alSym("i64"),
									[]any{
										alSym("if"),
										[]any{alSym("u>="), alSym("orig_hl"), alSym("cur_hp")},
										[]any{alSym("-"), alSym("orig_hl"), alSym("cur_hp")},
										0,
									},
								},
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 336}},
								0,
								alSym("nrem"),
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 408}},
								0,
								alSym("cur_hp"),
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 416}},
								0,
								alSym("cur_hp"),
							},
							[]any{
								alSym("hl-set"),
								[]any{
									alSym("if"),
									[]any{alSym("u<"), alSym("nrem"), alSym("avail")},
									[]any{alSym("+"), alSym("cur_hp"), alSym("nrem")},
									alSym("orig_hl"),
								},
							},
						},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("laddr"), alSym("i64"), []any{alSym("sym-addr"), "rt_perm_lock"}},
						[]any{alSym("lp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("laddr")}},
						[]any{alSym("tlp"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 432}}},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), []any{alSym("xchg"), alSym("i64"), alSym("lp"), 0, 1}, 0},
						[]any{alSym("call-void"), "rt_spin_lock", alSym("laddr")},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						alSym("tlp"),
						0,
						[]any{alSym("or"), []any{alSym("load"), alSym("i64"), alSym("tlp"), 0}, 1},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("pp_addr"),
								alSym("ptr"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_perm_ptr"}},
							},
							[]any{
								alSym("pe_addr"),
								alSym("ptr"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_perm_end"}},
							},
							[]any{alSym("p"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("pp_addr"), 0}},
							[]any{alSym("pend"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("pe_addr"), 0}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("u>"), []any{alSym("+"), alSym("p"), alSym("sz")}, alSym("pend")},
							[]any{
								alSym("let*"),
								[]any{
									[]any{alSym("need"), alSym("i64"), []any{alSym("+"), alSym("sz"), 16}},
									[]any{
										alSym("chunk"),
										alSym("i64"),
										[]any{
											alSym("if"),
											[]any{alSym("u<"), alSym("need"), 8388608},
											8388608,
											[]any{alSym("and"), []any{alSym("+"), alSym("need"), 4095}, -4096},
										},
									},
									[]any{
										alSym("m"),
										alSym("i64"),
										[]any{alSym("sys"), alSym("mmap"), 0, alSym("chunk"), 3, 34, -1, 0},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("or"), []any{alSym("<="), alSym("m"), 0}, []any{alSym("u>"), alSym("m"), -4096}},
									[]any{
										alSym("progn"),
										[]any{
											alSym("store"),
											alSym("i64"),
											alSym("tlp"),
											0,
											[]any{alSym("and"), []any{alSym("load"), alSym("i64"), alSym("tlp"), 0}, -2},
										},
										[]any{alSym("store-rel"), alSym("i64"), alSym("lp"), 0, 0},
										[]any{alSym("ret"), 0},
									},
								},
								[]any{
									alSym("impl"),
									[]any{
										alSym("static"),
										[]any{alSym("set!"), alSym("p"), alSym("m")},
										[]any{alSym("set!"), alSym("pend"), []any{alSym("+"), alSym("m"), alSym("chunk")}},
										[]any{alSym("store"), alSym("i64"), alSym("pe_addr"), 0, alSym("pend")},
									},
									[]any{
										alSym("portable"),
										[]any{
											alSym("let"),
											[]any{
												[]any{
													alSym("hp_addr"),
													alSym("ptr"),
													[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_perm_chunk_head"}},
												},
											},
											[]any{
												alSym("store"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), alSym("m")},
												0,
												[]any{alSym("load"), alSym("i64"), alSym("hp_addr"), 0},
											},
											[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("m")}, 8, alSym("chunk")},
											[]any{alSym("store"), alSym("i64"), alSym("hp_addr"), 0, alSym("m")},
										},
										[]any{alSym("set!"), alSym("p"), []any{alSym("+"), alSym("m"), 16}},
										[]any{alSym("set!"), alSym("pend"), []any{alSym("+"), alSym("m"), alSym("chunk")}},
										[]any{alSym("store"), alSym("i64"), alSym("pe_addr"), 0, alSym("pend")},
									},
								},
							},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							alSym("pp_addr"),
							0,
							[]any{alSym("+"), alSym("p"), alSym("sz")},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							alSym("tlp"),
							0,
							[]any{alSym("and"), []any{alSym("load"), alSym("i64"), alSym("tlp"), 0}, -2},
						},
						[]any{alSym("store-rel"), alSym("i64"), alSym("lp"), 0, 0},
						[]any{alSym("ret"), alSym("p")},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_perm_alloc",
			[]any{[]any{alSym("nbytes"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("u>"), alSym("nbytes"), 536870912},
				[]any{alSym("progn"), []any{alSym("call-void"), "rt_prim_oob"}, []any{alSym("ret"), 0}},
			},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("p"), alSym("i64"), []any{alSym("call"), "rt_perm_alloc_try", alSym("nbytes")}}},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("p"), 0},
					[]any{alSym("progn"), []any{alSym("call-void"), "rt_gc_oom"}, []any{alSym("ret"), 0}},
				},
				[]any{alSym("ret"), alSym("p")},
			},
		},
	}
}

// Part 3 of the lock and wire-codec routine bundle assembled by xa-air-rt-w2p-lock-codec-routines: rt_w2p_alloc_local_id .. rt_w2p_perm_alloc_sym (8 routines).
// local
func xaAirRtW2pLockPart03() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w2p_alloc_local_id",
			nil,
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("ap"),
						alSym("ptr"),
						[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_next_local_id"}},
					},
				},
				[]any{
					alSym("while"),
					[]any{alSym("=="), 1, 1},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("cur"), alSym("i64"), []any{alSym("load-acq"), alSym("i64"), alSym("ap"), 0}},
							[]any{
								alSym("base"),
								alSym("i64"),
								[]any{alSym("if"), []any{alSym("<"), alSym("cur"), 2}, 2, alSym("cur")},
							},
							[]any{alSym("nxt"), alSym("i64"), []any{alSym("+"), alSym("base"), 1}},
						},
						[]any{
							alSym("let-mv"),
							[]any{[]any{alSym("old"), alSym("i64")}, []any{alSym("ok"), alSym("b1")}},
							[]any{alSym("cas"), alSym("i64"), alSym("ap"), 0, alSym("cur"), alSym("nxt")},
							[]any{alSym("if"), alSym("ok"), []any{alSym("ret"), alSym("base")}},
						},
					},
				},
				[]any{alSym("ret"), 0},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w2p_semi_sz",
			nil,
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("s"),
						alSym("i64"),
						[]any{
							alSym("load-acq"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_semi_size"}},
							0,
						},
					},
				},
				[]any{alSym("ret"), []any{alSym("if"), []any{alSym("<="), alSym("s"), 0}, 33554432, alSym("s")}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w2p_sym_find_range",
			[]any{
				[]any{alSym("cur_in"), alSym("i64")},
				[]any{alSym("stop"), alSym("i64")},
				[]any{alSym("src_bytes"), alSym("i64")},
				[]any{alSym("slen"), alSym("i64")},
				[]any{alSym("h"), alSym("i64")},
				[]any{alSym("downcase_src"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("m80"), alSym("i64"), -9187201950435737472},
					[]any{alSym("c3f"), alSym("i64"), 4557430888798830399},
					[]any{alSym("c25"), alSym("i64"), 2676586395008836901},
					[]any{alSym("cur"), alSym("i64"), alSym("cur_in")},
				},
				[]any{
					alSym("while"),
					[]any{
						alSym("and"),
						[]any{alSym("!="), alSym("cur"), 0},
						[]any{alSym("!="), alSym("cur"), alSym("stop")},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("=="),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 16},
							alSym("h"),
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("nv"),
									alSym("val"),
									[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("cur")}, 8},
								},
								[]any{alSym("no"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("nv")}, 2}},
								[]any{
									alSym("nl"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("no")}, 8},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("nl"), alSym("slen")},
								[]any{
									alSym("let"),
									[]any{
										[]any{alSym("sb"), alSym("i64"), []any{alSym("+"), alSym("no"), 16}},
										[]any{alSym("k"), alSym("i64"), 0},
										[]any{alSym("ok"), alSym("i64"), 1},
									},
									[]any{
										alSym("while"),
										[]any{alSym("<="), []any{alSym("+"), alSym("k"), 8}, alSym("slen")},
										[]any{
											alSym("let"),
											[]any{
												[]any{
													alSym("q1"),
													alSym("i64"),
													[]any{
														alSym("load"),
														alSym("i64"),
														[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("src_bytes"), alSym("k")}},
														0,
													},
												},
												[]any{
													alSym("q2"),
													alSym("i64"),
													[]any{
														alSym("load"),
														alSym("i64"),
														[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("sb"), alSym("k")}},
														0,
													},
												},
											},
											[]any{
												alSym("if"),
												[]any{alSym("!="), alSym("q1"), alSym("q2")},
												[]any{
													alSym("if"),
													[]any{
														alSym("and"),
														[]any{alSym("!="), alSym("downcase_src"), 0},
														[]any{alSym("=="), []any{alSym("and"), alSym("q1"), alSym("m80")}, 0},
													},
													[]any{
														alSym("let"),
														[]any{
															[]any{
																alSym("up"),
																alSym("i64"),
																[]any{
																	alSym("and"),
																	[]any{
																		alSym("xor"),
																		[]any{alSym("+"), alSym("q1"), alSym("c3f")},
																		[]any{alSym("+"), alSym("q1"), alSym("c25")},
																	},
																	alSym("m80"),
																},
															},
														},
														[]any{
															alSym("if"),
															[]any{
																alSym("!="),
																[]any{alSym("or"), alSym("q1"), []any{alSym("shr"), alSym("up"), 2}},
																alSym("q2"),
															},
															[]any{alSym("progn"), []any{alSym("set!"), alSym("ok"), 0}, []any{alSym("break")}},
														},
													},
													[]any{
														alSym("if"),
														[]any{alSym("=="), alSym("downcase_src"), 0},
														[]any{alSym("progn"), []any{alSym("set!"), alSym("ok"), 0}, []any{alSym("break")}},
														[]any{alSym("break")},
													},
												},
											},
										},
										[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 8}},
									},
									[]any{
										alSym("if"),
										[]any{alSym("!="), alSym("ok"), 0},
										[]any{
											alSym("while"),
											[]any{alSym("<"), alSym("k"), alSym("slen")},
											[]any{
												alSym("let"),
												[]any{
													[]any{
														alSym("c1"),
														alSym("i64"),
														[]any{
															alSym("zext"),
															alSym("i64"),
															[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("src_bytes")}, alSym("k")},
														},
													},
													[]any{
														alSym("c2"),
														alSym("i64"),
														[]any{
															alSym("zext"),
															alSym("i64"),
															[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("sb")}, alSym("k")},
														},
													},
												},
												[]any{
													alSym("if"),
													[]any{alSym("!="), alSym("c1"), alSym("c2")},
													[]any{
														alSym("if"),
														[]any{
															alSym("or"),
															[]any{alSym("=="), alSym("downcase_src"), 0},
															[]any{alSym("u>="), []any{alSym("-"), alSym("c1"), 65}, 26},
															[]any{alSym("!="), []any{alSym("+"), alSym("c1"), 32}, alSym("c2")},
														},
														[]any{alSym("progn"), []any{alSym("set!"), alSym("ok"), 0}, []any{alSym("break")}},
													},
												},
												[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
											},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("!="), alSym("ok"), 0},
										[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("cur"), 3}}},
									},
								},
							},
						},
					},
					[]any{
						alSym("set!"),
						alSym("cur"),
						[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 24},
					},
				},
				[]any{alSym("ret"), []any{nil}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w2p_sym_find_bucket",
			[]any{
				[]any{alSym("bkt"), alSym("i64")},
				[]any{alSym("src_bytes"), alSym("i64")},
				[]any{alSym("slen"), alSym("i64")},
				[]any{alSym("h"), alSym("i64")},
				[]any{alSym("downcase_src"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("bkts"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_sym_buckets"}},
							0,
						},
					},
					[]any{
						alSym("cur"),
						alSym("i64"),
						[]any{
							alSym("load-acq"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("bkts"), []any{alSym("shl"), alSym("bkt"), 3}}},
							0,
						},
					},
				},
				[]any{
					alSym("tailcall"),
					"rt_w2p_sym_find_range",
					alSym("cur"),
					0,
					alSym("src_bytes"),
					alSym("slen"),
					alSym("h"),
					alSym("downcase_src"),
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w2p_copy_lower",
			[]any{
				[]any{alSym("dst"), alSym("i64")},
				[]any{alSym("buf"), alSym("i64")},
				[]any{alSym("slen"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("m80"), alSym("i64"), -9187201950435737472},
					[]any{alSym("c3f"), alSym("i64"), 4557430888798830399},
					[]any{alSym("c25"), alSym("i64"), 2676586395008836901},
					[]any{alSym("j"), alSym("i64"), 0},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<="), []any{alSym("+"), alSym("j"), 8}, alSym("slen")},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("w"),
								alSym("i64"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("buf"), alSym("j")}},
									0,
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), []any{alSym("and"), alSym("w"), alSym("m80")}, 0},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("up"),
										alSym("i64"),
										[]any{
											alSym("and"),
											[]any{
												alSym("xor"),
												[]any{alSym("+"), alSym("w"), alSym("c3f")},
												[]any{alSym("+"), alSym("w"), alSym("c25")},
											},
											alSym("m80"),
										},
									},
								},
								[]any{
									alSym("store"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("dst"), alSym("j")}},
									0,
									[]any{alSym("or"), alSym("w"), []any{alSym("shr"), alSym("up"), 2}},
								},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{alSym("e8"), alSym("i64"), []any{alSym("+"), alSym("j"), 8}},
									[]any{alSym("k"), alSym("i64"), alSym("j")},
								},
								[]any{
									alSym("while"),
									[]any{alSym("<"), alSym("k"), alSym("e8")},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("c"),
												alSym("i64"),
												[]any{
													alSym("zext"),
													alSym("i64"),
													[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("buf")}, alSym("k")},
												},
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym("u<"), []any{alSym("-"), alSym("c"), 65}, 26},
											[]any{alSym("set!"), alSym("c"), []any{alSym("+"), alSym("c"), 32}},
										},
										[]any{
											alSym("store"),
											alSym("i8"),
											[]any{alSym("i64->ptr"), alSym("dst")},
											alSym("k"),
											[]any{alSym("trunc"), alSym("i8"), alSym("c")},
										},
										[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
									},
								},
							},
						},
					},
					[]any{alSym("set!"), alSym("j"), []any{alSym("+"), alSym("j"), 8}},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("j"), alSym("slen")},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("c"),
								alSym("i64"),
								[]any{
									alSym("zext"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("buf")}, alSym("j")},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("u<"), []any{alSym("-"), alSym("c"), 65}, 26},
							[]any{alSym("set!"), alSym("c"), []any{alSym("+"), alSym("c"), 32}},
						},
						[]any{
							alSym("store"),
							alSym("i8"),
							[]any{alSym("i64->ptr"), alSym("dst")},
							alSym("j"),
							[]any{alSym("trunc"), alSym("i8"), alSym("c")},
						},
						[]any{alSym("set!"), alSym("j"), []any{alSym("+"), alSym("j"), 1}},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w2p_perm_sym_str_ptr",
			[]any{[]any{alSym("buf"), alSym("i64")}, []any{alSym("slen"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("stot"),
						alSym("i64"),
						[]any{alSym("and"), []any{alSym("+"), []any{alSym("+"), 16, alSym("slen")}, 8}, -8},
					},
					[]any{alSym("sp"), alSym("i64"), []any{alSym("call"), "rt_perm_alloc", alSym("stot")}},
					[]any{alSym("spp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("sp")}},
				},
				[]any{alSym("if"), []any{alSym("=="), alSym("sp"), 0}, []any{alSym("ret"), 0}},
				[]any{
					alSym("store"),
					alSym("i64"),
					alSym("spp"),
					0,
					[]any{alSym("or"), []any{alSym("shl"), alSym("stot"), 8}, 16},
				},
				[]any{alSym("store"), alSym("i64"), alSym("spp"), 8, alSym("slen")},
				[]any{
					alSym("call-void"),
					"rt_w2p_copy_lower",
					[]any{alSym("+"), alSym("sp"), 16},
					alSym("buf"),
					alSym("slen"),
				},
				[]any{
					alSym("store"),
					alSym("i8"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("sp"), 16}},
					alSym("slen"),
					[]any{alSym("trunc"), alSym("i8"), 0},
				},
				[]any{alSym("ret"), alSym("sp")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w2p_perm_sym_str",
			[]any{[]any{alSym("s"), alSym("val")}, []any{alSym("slen"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("os3"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("s")}, 2}}},
				[]any{
					alSym("tailcall"),
					"rt_w2p_perm_sym_str_ptr",
					[]any{alSym("+"), alSym("os3"), 16},
					alSym("slen"),
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w2p_perm_alloc_sym",
			[]any{[]any{alSym("tot"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("u<="), alSym("tot"), 64},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("tc"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}},
						[]any{
							alSym("sb"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 320}},
								0,
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("sb"), 2},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("tp"),
									alSym("i64"),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69936}},
										0,
									},
								},
								[]any{
									alSym("te"),
									alSym("i64"),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69944}},
										0,
									},
								},
								[]any{alSym("ap"), alSym("i64"), []any{alSym("and"), []any{alSym("+"), alSym("tp"), 63}, -64}},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym("u>="), alSym("ap"), alSym("tp")},
									[]any{alSym("u<="), []any{alSym("+"), alSym("ap"), 64}, alSym("te")},
								},
								[]any{
									alSym("progn"),
									[]any{
										alSym("store"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69936}},
										0,
										[]any{alSym("+"), alSym("ap"), 64},
									},
									[]any{alSym("ret"), alSym("ap")},
								},
							},
						},
					},
				},
			},
			[]any{alSym("tailcall"), "rt_perm_alloc", alSym("tot")},
		},
	}
}

// Part 4 of the lock and wire-codec routine bundle assembled by xa-air-rt-w2p-lock-codec-routines: rt_intern_buf_miss (1 routine).
// local
func xaAirRtW2pLockPart04() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_intern_buf_miss",
			[]any{
				[]any{alSym("buf"), alSym("i64")},
				[]any{alSym("n"), alSym("i64")},
				[]any{alSym("bkt"), alSym("i64")},
				[]any{alSym("h"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("if"),
				[]any{
					alSym("!="),
					[]any{
						alSym("load-acq"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_multicore_active"}},
						0,
					},
					0,
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("bkts"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_sym_buckets"}},
								0,
							},
						},
						[]any{
							alSym("slot_a"),
							alSym("i64"),
							[]any{alSym("+"), alSym("bkts"), []any{alSym("shl"), alSym("bkt"), 3}},
						},
						[]any{
							alSym("head0"),
							alSym("i64"),
							[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("slot_a")}, 0},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("head0"), 0},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("found"),
									alSym("val"),
									[]any{
										alSym("call"),
										"rt_w2p_sym_find_range",
										alSym("head0"),
										0,
										alSym("buf"),
										alSym("n"),
										alSym("h"),
										1,
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("!="), []any{alSym("val->i64"), alSym("found")}, 7},
								[]any{alSym("ret"), alSym("found")},
							},
						},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("stot"),
								alSym("i64"),
								[]any{alSym("and"), []any{alSym("+"), []any{alSym("+"), 16, alSym("n")}, 8}, -8},
							},
							[]any{
								alSym("np"),
								alSym("i64"),
								[]any{alSym("call"), "rt_w2p_perm_alloc_sym", []any{alSym("+"), 32, alSym("stot")}},
							},
						},
						[]any{alSym("if"), []any{alSym("=="), alSym("np"), 0}, []any{alSym("ret"), []any{nil}}},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("sp"), alSym("i64"), []any{alSym("+"), alSym("np"), 32}}},
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), alSym("sp")},
								0,
								[]any{alSym("or"), []any{alSym("shl"), alSym("stot"), 8}, 16},
							},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sp")}, 8, alSym("n")},
							[]any{
								alSym("call-void"),
								"rt_w2p_copy_lower",
								[]any{alSym("+"), alSym("sp"), 16},
								alSym("buf"),
								alSym("n"),
							},
							[]any{
								alSym("store"),
								alSym("i8"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("sp"), 16}},
								alSym("n"),
								[]any{alSym("trunc"), alSym("i8"), 0},
							},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("np")}, 0, 8216},
							[]any{
								alSym("store"),
								alSym("val"),
								[]any{alSym("i64->ptr"), alSym("np")},
								8,
								[]any{alSym("i64->val"), []any{alSym("or"), alSym("sp"), 2}},
							},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("np")}, 16, alSym("h")},
							[]any{
								alSym("let"),
								[]any{
									[]any{alSym("head"), alSym("i64"), alSym("head0")},
									[]any{alSym("checked"), alSym("i64"), alSym("head0")},
								},
								[]any{
									alSym("while"),
									[]any{alSym("=="), 1, 1},
									[]any{
										alSym("if"),
										[]any{alSym("!="), alSym("head"), alSym("checked")},
										[]any{
											alSym("let"),
											[]any{
												[]any{
													alSym("f2"),
													alSym("val"),
													[]any{
														alSym("call"),
														"rt_w2p_sym_find_range",
														alSym("head"),
														alSym("checked"),
														alSym("buf"),
														alSym("n"),
														alSym("h"),
														1,
													},
												},
											},
											[]any{
												alSym("if"),
												[]any{alSym("!="), []any{alSym("val->i64"), alSym("f2")}, 7},
												[]any{alSym("ret"), alSym("f2")},
											},
											[]any{alSym("set!"), alSym("checked"), alSym("head")},
										},
									},
									[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("np")}, 24, alSym("head")},
									[]any{
										alSym("let-mv"),
										[]any{[]any{alSym("old"), alSym("i64")}, []any{alSym("ok"), alSym("b1")}},
										[]any{
											alSym("cas"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), alSym("slot_a")},
											0,
											alSym("head"),
											alSym("np"),
										},
										[]any{
											alSym("if"),
											alSym("ok"),
											[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("np"), 3}}},
										},
										[]any{alSym("set!"), alSym("head"), alSym("old")},
									},
								},
							},
							[]any{alSym("ret"), []any{nil}},
						},
					},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym(">"), []any{alSym("tc-load"), alSym("arena-depth")}, 0},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("stot"),
							alSym("i64"),
							[]any{alSym("and"), []any{alSym("+"), []any{alSym("+"), 16, alSym("n")}, 8}, -8},
						},
						[]any{
							alSym("np"),
							alSym("i64"),
							[]any{alSym("call"), "rt_w2p_perm_alloc_sym", []any{alSym("+"), 32, alSym("stot")}},
						},
					},
					[]any{alSym("if"), []any{alSym("=="), alSym("np"), 0}, []any{alSym("ret"), []any{nil}}},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("sp"), alSym("i64"), []any{alSym("+"), alSym("np"), 32}},
							[]any{alSym("spp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("sp")}},
							[]any{alSym("npp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("np")}},
							[]any{
								alSym("bkts"),
								alSym("i64"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_sym_buckets"}},
									0,
								},
							},
							[]any{
								alSym("slot_a"),
								alSym("i64"),
								[]any{alSym("+"), alSym("bkts"), []any{alSym("shl"), alSym("bkt"), 3}},
							},
							[]any{
								alSym("head"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("slot_a")}, 0},
							},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							alSym("spp"),
							0,
							[]any{alSym("or"), []any{alSym("shl"), alSym("stot"), 8}, 16},
						},
						[]any{alSym("store"), alSym("i64"), alSym("spp"), 8, alSym("n")},
						[]any{
							alSym("call-void"),
							"rt_w2p_copy_lower",
							[]any{alSym("+"), alSym("sp"), 16},
							alSym("buf"),
							alSym("n"),
						},
						[]any{
							alSym("store"),
							alSym("i8"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("sp"), 16}},
							alSym("n"),
							[]any{alSym("trunc"), alSym("i8"), 0},
						},
						[]any{alSym("store"), alSym("i64"), alSym("npp"), 0, 8216},
						[]any{
							alSym("store"),
							alSym("val"),
							alSym("npp"),
							8,
							[]any{alSym("i64->val"), []any{alSym("or"), alSym("sp"), 2}},
						},
						[]any{alSym("store"), alSym("i64"), alSym("npp"), 16, alSym("h")},
						[]any{alSym("store"), alSym("i64"), alSym("npp"), 24, alSym("head")},
						[]any{
							alSym("store-rel"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), alSym("slot_a")},
							0,
							alSym("np"),
						},
						[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("np"), 3}}},
					},
				},
			},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("nm"), alSym("val"), []any{alSym("data"), "rt_d_empty"}}},
				[]any{
					alSym("if"),
					[]any{alSym(">"), alSym("n"), 0},
					[]any{
						alSym("if"),
						[]any{alSym("<="), alSym("n"), 512},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("tmp_i"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 512}}}},
							[]any{alSym("call-void"), "rt_w2p_copy_lower", alSym("tmp_i"), alSym("buf"), alSym("n")},
							[]any{alSym("set!"), alSym("nm"), []any{alSym("call"), "rt_str_alloc", alSym("n")}},
							[]any{
								alSym("memcpy"),
								[]any{
									alSym("i64->ptr"),
									[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("nm")}, 2}, 16},
								},
								[]any{alSym("i64->ptr"), alSym("tmp_i")},
								alSym("n"),
							},
						},
						[]any{
							alSym("progn"),
							[]any{
								alSym("let"),
								[]any{
									[]any{alSym("ns"), alSym("i64"), []any{alSym("tc-load"), alSym("nursery-start")}},
									[]any{alSym("ne"), alSym("i64"), []any{alSym("tc-load"), alSym("nursery-end")}},
									[]any{alSym("os"), alSym("i64"), []any{alSym("tc-load"), alSym("old-start")}},
									[]any{alSym("oe"), alSym("i64"), []any{alSym("tc-load"), alSym("old-end")}},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("or"),
										[]any{
											alSym("and"),
											[]any{alSym("!="), alSym("ns"), 0},
											[]any{alSym("u>="), alSym("buf"), alSym("ns")},
											[]any{alSym("u<"), alSym("buf"), alSym("ne")},
										},
										[]any{
											alSym("and"),
											[]any{alSym("!="), alSym("os"), 0},
											[]any{alSym("u>="), alSym("buf"), alSym("os")},
											[]any{alSym("u<"), alSym("buf"), alSym("oe")},
										},
									},
									[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_w2p_msg_intern_heap"}},
								},
							},
							[]any{alSym("set!"), alSym("nm"), []any{alSym("call"), "rt_str_alloc", alSym("n")}},
							[]any{
								alSym("call-void"),
								"rt_w2p_copy_lower",
								[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("nm")}, 2}, 16},
								alSym("buf"),
								alSym("n"),
							},
						},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("p"), alSym("i64"), []any{alSym("call"), "rt_alloc", 32}},
						[]any{alSym("pp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("p")}},
						[]any{
							alSym("slot_a"),
							alSym("i64"),
							[]any{
								alSym("+"),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_sym_buckets"}},
									0,
								},
								[]any{alSym("shl"), alSym("bkt"), 3},
							},
						},
						[]any{
							alSym("head"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("slot_a")}, 0},
						},
					},
					[]any{alSym("store"), alSym("i64"), alSym("pp"), 0, 8216},
					[]any{alSym("store"), alSym("val"), alSym("pp"), 8, alSym("nm")},
					[]any{alSym("store"), alSym("i64"), alSym("pp"), 16, alSym("h")},
					[]any{alSym("store"), alSym("i64"), alSym("pp"), 24, alSym("head")},
					[]any{
						alSym("call-void"),
						"rt_rem_slot",
						[]any{alSym("+"), alSym("p"), 8},
						[]any{alSym("val->i64"), alSym("nm")},
					},
					[]any{
						alSym("store-rel"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), alSym("slot_a")},
						0,
						alSym("p"),
					},
					[]any{alSym("call-void"), "rt_w2p_sym_young", alSym("bkt")},
					[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("p"), 3}}},
				},
			},
		},
	}
}

// Part 5 of the lock and wire-codec routine bundle assembled by xa-air-rt-w2p-lock-codec-routines: rt_w2p_enter_multicore (1 routine).
// local
func xaAirRtW2pLockPart05() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w2p_enter_multicore",
			nil,
			alSym("->"),
			nil,
			[]any{
				alSym("if"),
				[]any{
					alSym("!="),
					[]any{
						alSym("load-acq"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_multicore_active"}},
						0,
					},
					0,
				},
				[]any{alSym("ret")},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("slk"), alSym("i64"), []any{alSym("sym-addr"), "rt_sym_lock"}},
					[]any{alSym("sb_mc"), alSym("i64"), []any{alSym("call"), "rt_w2s_freeze_enter"}},
				},
				[]any{alSym("call-void"), "rt_spin_lock", alSym("slk")},
				[]any{alSym("call-void"), "rt_w2p_tc_lock_set", 2},
				[]any{
					alSym("if"),
					[]any{
						alSym("!="),
						[]any{
							alSym("load-acq"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_multicore_active"}},
							0,
						},
						0,
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_w2p_tc_lock_clr", 2},
						[]any{alSym("call-void"), "rt_spin_unlock", alSym("slk")},
						[]any{alSym("tailcall"), "rt_w2s_freeze_leave", alSym("sb_mc"), 0},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("=="), []any{alSym("tc-load"), alSym("weak-sym-dirty")}, 0},
						[]any{alSym("=="), []any{alSym("tc-load"), alSym("weak-sym-head")}, 0},
					},
					[]any{
						alSym("progn"),
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("bkts0"),
									alSym("i64"),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_sym_buckets"}},
										0,
									},
								},
								[]any{alSym("poff"), alSym("i64"), 0},
							},
							[]any{
								alSym("while"),
								[]any{alSym("<"), alSym("poff"), 131072},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("p"),
											alSym("ptr"),
											[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("bkts0"), alSym("poff")}},
										},
									},
									[]any{
										alSym("store"),
										alSym("i64"),
										alSym("p"),
										0,
										[]any{alSym("load"), alSym("i64"), alSym("p"), 0},
									},
								},
								[]any{alSym("set!"), alSym("poff"), []any{alSym("+"), alSym("poff"), 4096}},
							},
						},
						[]any{
							alSym("store-rel"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_multicore_active"}},
							0,
							1,
						},
						[]any{alSym("call-void"), "rt_w2p_tc_lock_clr", 2},
						[]any{alSym("call-void"), "rt_spin_unlock", alSym("slk")},
						[]any{
							alSym("tailcall"),
							"rt_w2s_freeze_leave",
							alSym("sb_mc"),
							[]any{alSym("call"), "rt_w2s_freeze_chain_gc"},
						},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("bkts"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_sym_buckets"}},
								0,
							},
						},
						[]any{alSym("ns"), alSym("i64"), []any{alSym("tc-load"), alSym("nursery-start")}},
						[]any{alSym("ne"), alSym("i64"), []any{alSym("tc-load"), alSym("nursery-end")}},
						[]any{alSym("os"), alSym("i64"), []any{alSym("tc-load"), alSym("old-start")}},
						[]any{alSym("oe"), alSym("i64"), []any{alSym("tc-load"), alSym("old-end")}},
						[]any{alSym("need_gc"), alSym("i64"), 0},
						[]any{alSym("bkt"), alSym("i64"), 0},
					},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("bkt"), 16384},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("pa"),
									alSym("i64"),
									[]any{alSym("+"), alSym("bkts"), []any{alSym("shl"), alSym("bkt"), 3}},
								},
								[]any{
									alSym("cur"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pa")}, 0},
								},
							},
							[]any{
								alSym("while"),
								[]any{alSym("!="), alSym("cur"), 0},
								[]any{
									alSym("let*"),
									[]any{
										[]any{
											alSym("nxt"),
											alSym("i64"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 24},
										},
										[]any{
											alSym("h"),
											alSym("i64"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 16},
										},
										[]any{
											alSym("in_n"),
											alSym("b1"),
											[]any{
												alSym("and"),
												[]any{alSym("!="), alSym("ns"), 0},
												[]any{alSym("u>="), alSym("cur"), alSym("ns")},
												[]any{alSym("u<"), alSym("cur"), alSym("ne")},
											},
										},
										[]any{
											alSym("in_o"),
											alSym("b1"),
											[]any{
												alSym("and"),
												[]any{alSym("!="), alSym("os"), 0},
												[]any{alSym("u>="), alSym("cur"), alSym("os")},
												[]any{alSym("u<"), alSym("cur"), alSym("oe")},
											},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("or"), alSym("in_n"), alSym("in_o")},
										[]any{
											alSym("let*"),
											[]any{
												[]any{
													alSym("nv"),
													alSym("i64"),
													[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 8},
												},
												[]any{alSym("fnv"), alSym("i64"), []any{alSym("call"), "rt_w1s_freeze_val", alSym("nv")}},
												[]any{alSym("np"), alSym("i64"), []any{alSym("call"), "rt_perm_alloc", 32}},
												[]any{alSym("npp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("np")}},
											},
											[]any{
												alSym("if"),
												[]any{alSym("!="), alSym("np"), 0},
												[]any{
													alSym("progn"),
													[]any{alSym("store"), alSym("i64"), alSym("npp"), 0, 8216},
													[]any{alSym("store"), alSym("i64"), alSym("npp"), 8, alSym("fnv")},
													[]any{alSym("store"), alSym("i64"), alSym("npp"), 16, alSym("h")},
													[]any{alSym("store"), alSym("i64"), alSym("npp"), 24, alSym("nxt")},
													[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pa")}, 0, alSym("np")},
													[]any{
														alSym("store"),
														alSym("i64"),
														[]any{alSym("i64->ptr"), alSym("cur")},
														0,
														[]any{alSym("or"), alSym("np"), 1},
													},
													[]any{alSym("set!"), alSym("pa"), []any{alSym("+"), alSym("np"), 24}},
													[]any{alSym("set!"), alSym("need_gc"), 1},
												},
												[]any{alSym("set!"), alSym("pa"), []any{alSym("+"), alSym("cur"), 24}},
											},
										},
										[]any{
											alSym("let*"),
											[]any{
												[]any{
													alSym("nv"),
													alSym("i64"),
													[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 8},
												},
												[]any{alSym("fnv"), alSym("i64"), []any{alSym("call"), "rt_w1s_freeze_val", alSym("nv")}},
											},
											[]any{
												alSym("if"),
												[]any{alSym("!="), alSym("fnv"), alSym("nv")},
												[]any{
													alSym("progn"),
													[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 8, alSym("fnv")},
													[]any{alSym("set!"), alSym("need_gc"), 1},
												},
											},
											[]any{alSym("set!"), alSym("pa"), []any{alSym("+"), alSym("cur"), 24}},
										},
									},
									[]any{alSym("set!"), alSym("cur"), alSym("nxt")},
								},
							},
						},
						[]any{alSym("set!"), alSym("bkt"), []any{alSym("+"), alSym("bkt"), 1}},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("wcur"), alSym("i64"), []any{alSym("tc-load"), alSym("weak-sym-head")}}},
						[]any{
							alSym("while"),
							[]any{alSym("!="), alSym("wcur"), 0},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("nxt"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wcur")}, 24},
									},
									[]any{
										alSym("h"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wcur")}, 16},
									},
									[]any{alSym("wbkt"), alSym("i64"), []any{alSym("and"), alSym("h"), 16383}},
									[]any{
										alSym("in_n"),
										alSym("b1"),
										[]any{
											alSym("and"),
											[]any{alSym("!="), alSym("ns"), 0},
											[]any{alSym("u>="), alSym("wcur"), alSym("ns")},
											[]any{alSym("u<"), alSym("wcur"), alSym("ne")},
										},
									},
									[]any{
										alSym("in_o"),
										alSym("b1"),
										[]any{
											alSym("and"),
											[]any{alSym("!="), alSym("os"), 0},
											[]any{alSym("u>="), alSym("wcur"), alSym("os")},
											[]any{alSym("u<"), alSym("wcur"), alSym("oe")},
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("or"), alSym("in_n"), alSym("in_o")},
									[]any{
										alSym("let*"),
										[]any{
											[]any{
												alSym("nv"),
												alSym("i64"),
												[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wcur")}, 8},
											},
											[]any{alSym("fnv"), alSym("i64"), []any{alSym("call"), "rt_w1s_freeze_val", alSym("nv")}},
											[]any{alSym("np"), alSym("i64"), []any{alSym("call"), "rt_perm_alloc", 32}},
											[]any{alSym("npp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("np")}},
											[]any{
												alSym("head"),
												alSym("i64"),
												[]any{
													alSym("loadx"),
													alSym("i64"),
													[]any{alSym("i64->ptr"), alSym("bkts")},
													alSym("wbkt"),
													8,
													0,
												},
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym("!="), alSym("np"), 0},
											[]any{
												alSym("progn"),
												[]any{alSym("store"), alSym("i64"), alSym("npp"), 0, 8216},
												[]any{alSym("store"), alSym("i64"), alSym("npp"), 8, alSym("fnv")},
												[]any{alSym("store"), alSym("i64"), alSym("npp"), 16, alSym("h")},
												[]any{alSym("store"), alSym("i64"), alSym("npp"), 24, alSym("head")},
												[]any{
													alSym("storex"),
													alSym("i64"),
													[]any{alSym("i64->ptr"), alSym("bkts")},
													alSym("wbkt"),
													8,
													0,
													alSym("np"),
												},
												[]any{
													alSym("store"),
													alSym("i64"),
													[]any{alSym("i64->ptr"), alSym("wcur")},
													0,
													[]any{alSym("or"), alSym("np"), 1},
												},
												[]any{alSym("set!"), alSym("need_gc"), 1},
											},
										},
									},
									[]any{
										alSym("let*"),
										[]any{
											[]any{
												alSym("nv"),
												alSym("i64"),
												[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wcur")}, 8},
											},
											[]any{alSym("fnv"), alSym("i64"), []any{alSym("call"), "rt_w1s_freeze_val", alSym("nv")}},
											[]any{
												alSym("head"),
												alSym("i64"),
												[]any{
													alSym("loadx"),
													alSym("i64"),
													[]any{alSym("i64->ptr"), alSym("bkts")},
													alSym("wbkt"),
													8,
													0,
												},
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym("!="), alSym("fnv"), alSym("nv")},
											[]any{alSym("set!"), alSym("need_gc"), 1},
										},
										[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wcur")}, 8, alSym("fnv")},
										[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("wcur")}, 24, alSym("head")},
										[]any{
											alSym("storex"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), alSym("bkts")},
											alSym("wbkt"),
											8,
											0,
											alSym("wcur"),
										},
									},
								},
								[]any{alSym("set!"), alSym("wcur"), alSym("nxt")},
							},
						},
						[]any{alSym("tc-store"), alSym("weak-sym-head"), 0},
						[]any{alSym("call-void"), "rt_w2p_sym_young_clear"},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("poff"), alSym("i64"), 0}},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("poff"), 131072},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("p"),
										alSym("ptr"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("bkts"), alSym("poff")}},
									},
								},
								[]any{
									alSym("store"),
									alSym("i64"),
									alSym("p"),
									0,
									[]any{alSym("load"), alSym("i64"), alSym("p"), 0},
								},
							},
							[]any{alSym("set!"), alSym("poff"), []any{alSym("+"), alSym("poff"), 4096}},
						},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("tc_mc"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}}},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc_mc"), 73712}},
							0,
							-1,
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc_mc"), 73720}},
							0,
							-1,
						},
					},
					[]any{
						alSym("store-rel"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_multicore_active"}},
						0,
						1,
					},
					[]any{alSym("call-void"), "rt_w2p_tc_lock_clr", 2},
					[]any{alSym("call-void"), "rt_spin_unlock", alSym("slk")},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("gc_mc"),
								alSym("i64"),
								[]any{alSym("or"), []any{alSym("call"), "rt_w2s_freeze_chain_roots"}, alSym("need_gc")},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("gc_mc"), 0},
							[]any{
								alSym("progn"),
								[]any{alSym("tc-store"), alSym("is-major"), 1},
								[]any{alSym("call-void"), "rt_gc_entry"},
							},
						},
						[]any{alSym("tailcall"), "rt_w2s_freeze_leave", alSym("sb_mc"), alSym("gc_mc")},
					},
				},
			},
		},
	}
}

// Part 6 of the lock and wire-codec routine bundle assembled by xa-air-rt-w2p-lock-codec-routines: rt_w2p_alloc_thread_tc .. rt_w2p_dead_push (2 routines).
// local
func xaAirRtW2pLockPart06() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w2p_alloc_thread_tc",
			[]any{
				[]any{alSym("local_id"), alSym("i64")},
				[]any{alSym("kind"), alSym("i64")},
				[]any{alSym("nursery_sz"), alSym("i64")},
				[]any{alSym("stack_guard"), alSym("i64")},
				[]any{alSym("cap_base"), alSym("i64")},
				[]any{alSym("cap_bump"), alSym("i64")},
				[]any{alSym("cap_end"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("tc"), alSym("i64"), []any{alSym("sys"), alSym("mmap"), 0, 131072, 3, 34, -1, 0}}},
				[]any{
					alSym("if"),
					[]any{alSym("or"), []any{alSym("<="), alSym("tc"), 0}, []any{alSym("u>"), alSym("tc"), -4096}},
					[]any{alSym("ret"), 0},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("ns"), alSym("i64"), 0},
						[]any{alSym("ne"), alSym("i64"), 0},
						[]any{alSym("os"), alSym("i64"), alSym("cap_base")},
						[]any{alSym("oe"), alSym("i64"), alSym("cap_end")},
						[]any{alSym("ob"), alSym("i64"), alSym("cap_bump")},
						[]any{alSym("rb"), alSym("i64"), 0},
						[]any{alSym("rcap"), alSym("i64"), 0},
					},
					[]any{
						alSym("if"),
						[]any{alSym(">"), alSym("nursery_sz"), 0},
						[]any{
							alSym("progn"),
							[]any{
								alSym("set!"),
								alSym("ns"),
								[]any{alSym("sys"), alSym("mmap"), 0, alSym("nursery_sz"), 3, 34, -1, 0},
							},
							[]any{
								alSym("if"),
								[]any{alSym("or"), []any{alSym("<="), alSym("ns"), 0}, []any{alSym("u>"), alSym("ns"), -4096}},
								[]any{
									alSym("progn"),
									[]any{alSym("sys-void"), alSym("munmap"), alSym("tc"), 131072},
									[]any{alSym("ret"), 0},
								},
							},
							[]any{alSym("set!"), alSym("ne"), []any{alSym("+"), alSym("ns"), alSym("nursery_sz")}},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("rbytes"),
										alSym("i64"),
										[]any{alSym("if"), []any{alSym("=="), alSym("kind"), 2}, 16384, 4096},
									},
								},
								[]any{alSym("set!"), alSym("rcap"), []any{alSym("shr"), alSym("rbytes"), 3}},
								[]any{
									alSym("set!"),
									alSym("rb"),
									[]any{alSym("sys"), alSym("mmap"), 0, alSym("rbytes"), 3, 34, -1, 0},
								},
								[]any{
									alSym("if"),
									[]any{alSym("or"), []any{alSym("<="), alSym("rb"), 0}, []any{alSym("u>"), alSym("rb"), -4096}},
									[]any{
										alSym("progn"),
										[]any{alSym("sys-void"), alSym("munmap"), alSym("ns"), alSym("nursery_sz")},
										[]any{alSym("sys-void"), alSym("munmap"), alSym("tc"), 131072},
										[]any{alSym("ret"), 0},
									},
								},
							},
						},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("tp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("tc")}},
							[]any{
								alSym("nid"),
								alSym("i64"),
								[]any{
									alSym("load-acq"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_node_id"}},
									0,
								},
							},
						},
						[]any{alSym("store"), alSym("i64"), alSym("tp"), 0, alSym("tc")},
						[]any{
							alSym("store"),
							alSym("i64"),
							alSym("tp"),
							8,
							[]any{
								alSym("or"),
								[]any{alSym("shl"), alSym("nid"), 32},
								[]any{alSym("and"), alSym("local_id"), 4294967295},
							},
						},
						[]any{alSym("store"), alSym("i64"), alSym("tp"), 16, alSym("ns")},
						[]any{alSym("store"), alSym("i64"), alSym("tp"), 24, alSym("ne")},
						[]any{alSym("store"), alSym("i64"), alSym("tp"), 32, alSym("nursery_sz")},
						[]any{alSym("store"), alSym("i64"), alSym("tp"), 40, alSym("os")},
						[]any{alSym("store"), alSym("i64"), alSym("tp"), 48, alSym("oe")},
						[]any{alSym("store"), alSym("i64"), alSym("tp"), 56, alSym("ob")},
						[]any{alSym("store"), alSym("i64"), alSym("tp"), 64, 0},
						[]any{alSym("store"), alSym("i64"), alSym("tp"), 72, 0},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("fb_nsz"), alSym("i64"), alSym("nursery_sz")}},
							[]any{
								alSym("if"),
								[]any{alSym("<="), alSym("fb_nsz"), 0},
								[]any{
									alSym("let"),
									[]any{[]any{alSym("s"), alSym("i64"), []any{alSym("call"), "rt_w2p_semi_sz"}}},
									[]any{
										alSym("set!"),
										alSym("fb_nsz"),
										[]any{alSym("if"), []any{alSym("u>"), alSym("s"), 2097152}, 2097152, alSym("s")},
									},
								},
							},
							[]any{alSym("store"), alSym("i64"), alSym("tp"), 80, alSym("fb_nsz")},
						},
						[]any{alSym("store"), alSym("i64"), alSym("tp"), 120, alSym("rb")},
						[]any{alSym("store"), alSym("i64"), alSym("tp"), 136, alSym("rcap")},
						[]any{alSym("store"), alSym("val"), alSym("tp"), 232, []any{nil}},
						[]any{alSym("store"), alSym("val"), alSym("tp"), 240, []any{nil}},
						[]any{alSym("store"), alSym("val"), alSym("tp"), 248, []any{nil}},
						[]any{alSym("store"), alSym("val"), alSym("tp"), 256, []any{nil}},
						[]any{alSym("store"), alSym("i64"), alSym("tp"), 272, alSym("kind")},
						[]any{alSym("store"), alSym("i64"), alSym("tp"), 504, alSym("stack_guard")},
						[]any{alSym("store"), alSym("val"), alSym("tp"), 65480, []any{nil}},
						[]any{alSym("store"), alSym("i64"), alSym("tp"), 69648, 0},
						[]any{alSym("ret"), alSym("tc")},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w2p_dead_push",
			[]any{
				[]any{alSym("sbase"), alSym("i64")},
				[]any{alSym("ssz"), alSym("i64")},
				[]any{alSym("tc"), alSym("i64")},
				[]any{alSym("tid"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("node"), alSym("i64"), []any{alSym("call"), "rt_perm_alloc_try", 40}}},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("node"), 0},
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("np"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("node")}},
							[]any{alSym("lk"), alSym("i64"), []any{alSym("sym-addr"), "rt_dead_thr_lock"}},
							[]any{
								alSym("hd_addr"),
								alSym("ptr"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_dead_thr_head"}},
							},
						},
						[]any{alSym("store"), alSym("i64"), alSym("np"), 0, alSym("sbase")},
						[]any{alSym("store"), alSym("i64"), alSym("np"), 8, alSym("ssz")},
						[]any{alSym("store"), alSym("i64"), alSym("np"), 16, alSym("tc")},
						[]any{alSym("store"), alSym("i64"), alSym("np"), 24, alSym("tid")},
						[]any{alSym("call-void"), "rt_spin_lock", alSym("lk")},
						[]any{
							alSym("store"),
							alSym("i64"),
							alSym("np"),
							32,
							[]any{alSym("load"), alSym("i64"), alSym("hd_addr"), 0},
						},
						[]any{alSym("store"), alSym("i64"), alSym("hd_addr"), 0, alSym("node")},
						[]any{alSym("call-void"), "rt_spin_unlock", alSym("lk")},
					},
				},
			},
			[]any{
				alSym("impl"),
				[]any{alSym("static"), []any{alSym("ret")}},
				[]any{
					alSym("linux"),
					[]any{
						alSym("xadd"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_lib_thr_live"}},
						0,
						-1,
					},
					[]any{alSym("ret")},
				},
				[]any{
					alSym("apple"),
					[]any{
						alSym("if"),
						[]any{alSym("<"), alSym("tid"), 0},
						[]any{
							alSym("xadd"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_lib_thr_live"}},
							0,
							-1,
						},
					},
					[]any{alSym("ret")},
				},
				[]any{
					alSym("android"),
					[]any{
						alSym("if"),
						[]any{alSym("<"), alSym("tid"), 0},
						[]any{
							alSym("xadd"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_lib_thr_live"}},
							0,
							-1,
						},
					},
					[]any{alSym("ret")},
				},
				[]any{alSym("portable"), []any{alSym("ret")}},
			},
		},
	}
}

// Part 7 of the lock and wire-codec routine bundle assembled by xa-air-rt-w2p-lock-codec-routines: rt_w2p_tid_dead_p .. rt_w2p_reap_dead_threads (2 routines).
// local
func xaAirRtW2pLockPart07() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w2p_tid_dead_p",
			[]any{[]any{alSym("tid"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("if"), []any{alSym("=="), alSym("tid"), 0}, []any{alSym("ret"), 0}},
			[]any{
				alSym("impl"),
				[]any{alSym("static"), []any{alSym("progn")}},
				[]any{
					alSym("linux"),
					[]any{alSym("ret"), []any{alSym("call"), "rt_pal_thread_tryjoin", alSym("tid")}},
				},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("pbuf"), alSym("ptr"), []any{alSym("alloca"), 64}},
					[]any{
						alSym("pfx"),
						alSym("ptr"),
						[]any{alSym("i64->ptr"), []any{alSym("val->i64"), []any{alSym("data"), "rt_d_w2p_proc_task"}}},
					},
				},
				[]any{alSym("memcpy"), alSym("pbuf"), alSym("pfx"), 16},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("tmp"), alSym("ptr"), []any{alSym("alloca"), 32}},
						[]any{alSym("u"), alSym("i64"), alSym("tid")},
						[]any{alSym("len_d"), alSym("i64"), 0},
					},
					[]any{
						alSym("while"),
						[]any{alSym(">"), alSym("u"), 0},
						[]any{
							alSym("store"),
							alSym("i8"),
							alSym("tmp"),
							alSym("len_d"),
							[]any{alSym("trunc"), alSym("i8"), []any{alSym("+"), []any{alSym("urem"), alSym("u"), 10}, 48}},
						},
						[]any{alSym("set!"), alSym("u"), []any{alSym("udiv"), alSym("u"), 10}},
						[]any{alSym("set!"), alSym("len_d"), []any{alSym("+"), alSym("len_d"), 1}},
					},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("i"), alSym("i64"), 0}},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("i"), alSym("len_d")},
							[]any{
								alSym("store"),
								alSym("i8"),
								alSym("pbuf"),
								[]any{alSym("+"), 16, alSym("i")},
								[]any{
									alSym("load"),
									alSym("i8"),
									alSym("tmp"),
									[]any{alSym("-"), []any{alSym("-"), alSym("len_d"), 1}, alSym("i")},
								},
							},
							[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
						},
					},
					[]any{
						alSym("store"),
						alSym("i8"),
						alSym("pbuf"),
						[]any{alSym("+"), 16, alSym("len_d")},
						[]any{alSym("trunc"), alSym("i8"), 0},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("fd"),
								alSym("i64"),
								[]any{alSym("sys"), alSym("openat"), -100, []any{alSym("ptr->i64"), alSym("pbuf")}, 0, 0},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym(">="), alSym("fd"), 0},
							[]any{
								alSym("progn"),
								[]any{alSym("sys-void"), alSym("close"), alSym("fd")},
								[]any{alSym("ret"), 0},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("fd"), -2},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("dfd"),
										alSym("i64"),
										[]any{
											alSym("sys"),
											alSym("openat"),
											-100,
											[]any{alSym("val->i64"), []any{alSym("data"), "rt_d_w2p_proc_task"}},
											0,
											0,
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym(">="), alSym("dfd"), 0},
									[]any{
										alSym("progn"),
										[]any{alSym("sys-void"), alSym("close"), alSym("dfd")},
										[]any{alSym("ret"), 1},
									},
								},
							},
						},
						[]any{alSym("ret"), 0},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w2p_reap_dead_threads",
			nil,
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("impl"),
				[]any{alSym("static"), []any{alSym("progn")}},
				[]any{alSym("portable"), []any{alSym("call-void"), "rt_lib_drain_orphans"}},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("lk"), alSym("i64"), []any{alSym("sym-addr"), "rt_dead_thr_lock"}},
					[]any{
						alSym("hd_addr"),
						alSym("ptr"),
						[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_dead_thr_head"}},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), []any{alSym("load-acq"), alSym("i64"), alSym("hd_addr"), 0}, 0},
					[]any{alSym("ret")},
				},
				[]any{alSym("call-void"), "rt_spin_lock", alSym("lk")},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("list"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("hd_addr"), 0}}},
					[]any{alSym("store"), alSym("i64"), alSym("hd_addr"), 0, 0},
					[]any{alSym("call-void"), "rt_spin_unlock", alSym("lk")},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("keep"), alSym("i64"), 0}, []any{alSym("cur"), alSym("i64"), alSym("list")}},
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
										alSym("tid"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 24},
									},
								},
								[]any{
									alSym("impl"),
									[]any{
										alSym("apple"),
										[]any{
											alSym("if"),
											[]any{
												alSym("!="),
												[]any{
													alSym("load-acq"),
													alSym("i64"),
													[]any{
														alSym("i64->ptr"),
														[]any{
															alSym("+"),
															[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 16},
															192,
														},
													},
													0,
												},
												0,
											},
											[]any{
												alSym("let"),
												[]any{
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
												},
												[]any{alSym("call-void"), "rt_pal_thread_join", alSym("tid")},
												[]any{
													alSym("if"),
													[]any{alSym("and"), []any{alSym("!="), alSym("sb"), 0}, []any{alSym(">"), alSym("ssz"), 0}},
													[]any{alSym("sys-void"), alSym("munmap"), alSym("sb"), alSym("ssz")},
												},
												[]any{
													alSym("if"),
													[]any{alSym("!="), alSym("tc"), 0},
													[]any{alSym("sys-void"), alSym("munmap"), alSym("tc"), 131072},
												},
											},
											[]any{
												alSym("progn"),
												[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 32, alSym("keep")},
												[]any{alSym("set!"), alSym("keep"), alSym("cur")},
											},
										},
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
													[]any{
														alSym("i64->ptr"),
														[]any{
															alSym("+"),
															[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 16},
															192,
														},
													},
													0,
												},
												0,
											},
											[]any{
												alSym("let"),
												[]any{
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
												},
												[]any{
													alSym("if"),
													[]any{alSym("<"), alSym("tid"), 0},
													[]any{alSym("call-void"), "rt_pal_thread_join", alSym("tid")},
												},
												[]any{
													alSym("if"),
													[]any{alSym("and"), []any{alSym("!="), alSym("sb"), 0}, []any{alSym(">"), alSym("ssz"), 0}},
													[]any{alSym("sys-void"), alSym("munmap"), alSym("sb"), alSym("ssz")},
												},
												[]any{
													alSym("if"),
													[]any{alSym("!="), alSym("tc"), 0},
													[]any{alSym("sys-void"), alSym("munmap"), alSym("tc"), 131072},
												},
											},
											[]any{
												alSym("progn"),
												[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 32, alSym("keep")},
												[]any{alSym("set!"), alSym("keep"), alSym("cur")},
											},
										},
									},
									[]any{
										alSym("portable"),
										[]any{
											alSym("if"),
											[]any{alSym("!="), []any{alSym("call"), "rt_w2p_tid_dead_p", alSym("tid")}, 0},
											[]any{
												alSym("let"),
												[]any{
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
												},
												[]any{
													alSym("if"),
													[]any{alSym("and"), []any{alSym("!="), alSym("sb"), 0}, []any{alSym(">"), alSym("ssz"), 0}},
													[]any{alSym("sys-void"), alSym("munmap"), alSym("sb"), alSym("ssz")},
												},
												[]any{
													alSym("if"),
													[]any{alSym("!="), alSym("tc"), 0},
													[]any{alSym("sys-void"), alSym("munmap"), alSym("tc"), 131072},
												},
											},
											[]any{
												alSym("progn"),
												[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 32, alSym("keep")},
												[]any{alSym("set!"), alSym("keep"), alSym("cur")},
											},
										},
									},
								},
								[]any{alSym("set!"), alSym("cur"), alSym("nxt")},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("keep"), 0},
							[]any{
								alSym("progn"),
								[]any{alSym("call-void"), "rt_spin_lock", alSym("lk")},
								[]any{
									alSym("let"),
									[]any{[]any{alSym("tail"), alSym("i64"), alSym("keep")}},
									[]any{
										alSym("while"),
										[]any{
											alSym("!="),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tail")}, 32},
											0,
										},
										[]any{
											alSym("set!"),
											alSym("tail"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tail")}, 32},
										},
									},
									[]any{
										alSym("store"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), alSym("tail")},
										32,
										[]any{alSym("load"), alSym("i64"), alSym("hd_addr"), 0},
									},
									[]any{alSym("store"), alSym("i64"), alSym("hd_addr"), 0, alSym("keep")},
								},
								[]any{alSym("call-void"), "rt_spin_unlock", alSym("lk")},
							},
						},
					},
				},
			},
		},
	}
}

// Part 8 of the lock and wire-codec routine bundle assembled by xa-air-rt-w2p-lock-codec-routines: rt_w2p_msg_alloc (1 routine).
// local
func xaAirRtW2pLockPart08() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w2p_msg_alloc",
			[]any{[]any{alSym("cap_hint"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{alSym("u>"), alSym("cap_hint"), 67108864},
				[]any{alSym("progn"), []any{alSym("call-void"), "rt_prim_oob"}, []any{alSym("ret"), 0}},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("need"),
						alSym("i64"),
						[]any{alSym("and"), []any{alSym("+"), []any{alSym("+"), alSym("cap_hint"), 24}, 4095}, -4096},
					},
					[]any{
						alSym("nsz"),
						alSym("i64"),
						[]any{alSym("if"), []any{alSym("=="), []any{alSym("arch-id")}, 1}, 16384, 4096},
					},
					[]any{
						alSym("nsh"),
						alSym("i64"),
						[]any{alSym("if"), []any{alSym("=="), []any{alSym("arch-id")}, 1}, 14, 12},
					},
					[]any{
						alSym("ncap"),
						alSym("i64"),
						[]any{alSym("if"), []any{alSym("=="), []any{alSym("arch-id")}, 1}, 64, 256},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("<="), alSym("need"), alSym("nsz")},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("lk"), alSym("i64"), []any{alSym("sym-addr"), "rt_msg_slab_lock"}},
							[]any{alSym("lkp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("lk")}},
							[]any{
								alSym("hd_a"),
								alSym("ptr"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_msg_slab_head"}},
							},
							[]any{
								alSym("cnt_a"),
								alSym("ptr"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_msg_slab_cnt"}},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("xchg"), alSym("i64"), alSym("lkp"), 0, 1}, 0},
							[]any{alSym("call-void"), "rt_spin_lock", alSym("lk")},
						},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("n"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("hd_a"), 0}}},
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("n"), 0},
								[]any{
									alSym("progn"),
									[]any{
										alSym("store"),
										alSym("i64"),
										alSym("hd_a"),
										0,
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("n")}, 0},
									},
									[]any{
										alSym("store"),
										alSym("i64"),
										alSym("cnt_a"),
										0,
										[]any{alSym("-"), []any{alSym("load"), alSym("i64"), alSym("cnt_a"), 0}, 1},
									},
									[]any{alSym("store-rel"), alSym("i64"), alSym("lkp"), 0, 0},
									[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("n")}, 0, 0},
									[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("n")}, 8, alSym("nsz")},
									[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("n")}, 16, 0},
									[]any{alSym("ret"), alSym("n")},
								},
							},
						},
						[]any{alSym("store-rel"), alSym("i64"), alSym("lkp"), 0, 0},
						[]any{
							alSym("let"),
							[]any{
								[]any{alSym("bm"), alSym("i64"), []any{alSym("sys"), alSym("mmap"), 0, 65536, 3, 34, -1, 0}},
								[]any{alSym("nper"), alSym("i64"), []any{alSym("shr"), 65536, alSym("nsh")}},
							},
							[]any{
								alSym("if"),
								[]any{alSym("and"), []any{alSym(">"), alSym("bm"), 0}, []any{alSym("u<="), alSym("bm"), -4096}},
								[]any{
									alSym("progn"),
									[]any{
										alSym("let"),
										[]any{[]any{alSym("k"), alSym("i64"), 1}},
										[]any{
											alSym("while"),
											[]any{alSym("<"), alSym("k"), []any{alSym("-"), alSym("nper"), 1}},
											[]any{
												alSym("store"),
												alSym("i64"),
												[]any{
													alSym("i64->ptr"),
													[]any{alSym("+"), alSym("bm"), []any{alSym("shl"), alSym("k"), alSym("nsh")}},
												},
												0,
												[]any{
													alSym("+"),
													alSym("bm"),
													[]any{alSym("shl"), []any{alSym("+"), alSym("k"), 1}, alSym("nsh")},
												},
											},
											[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("!="), []any{alSym("xchg"), alSym("i64"), alSym("lkp"), 0, 1}, 0},
										[]any{alSym("call-void"), "rt_spin_lock", alSym("lk")},
									},
									[]any{
										alSym("let"),
										[]any{[]any{alSym("cnt"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("cnt_a"), 0}}},
										[]any{
											alSym("if"),
											[]any{
												alSym("<"),
												[]any{alSym("+"), alSym("cnt"), []any{alSym("-"), alSym("nper"), 1}},
												alSym("ncap"),
											},
											[]any{
												alSym("progn"),
												[]any{
													alSym("store"),
													alSym("i64"),
													[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("bm"), []any{alSym("-"), 65536, alSym("nsz")}}},
													0,
													[]any{alSym("load"), alSym("i64"), alSym("hd_a"), 0},
												},
												[]any{
													alSym("store"),
													alSym("i64"),
													alSym("hd_a"),
													0,
													[]any{alSym("+"), alSym("bm"), alSym("nsz")},
												},
												[]any{
													alSym("store"),
													alSym("i64"),
													alSym("cnt_a"),
													0,
													[]any{alSym("+"), alSym("cnt"), []any{alSym("-"), alSym("nper"), 1}},
												},
												[]any{alSym("store-rel"), alSym("i64"), alSym("lkp"), 0, 0},
											},
											[]any{
												alSym("progn"),
												[]any{alSym("store-rel"), alSym("i64"), alSym("lkp"), 0, 0},
												[]any{
													alSym("sys-void"),
													alSym("munmap"),
													[]any{alSym("+"), alSym("bm"), alSym("nsz")},
													[]any{alSym("-"), 65536, alSym("nsz")},
												},
											},
										},
									},
									[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("bm")}, 0, 0},
									[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("bm")}, 8, alSym("nsz")},
									[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("bm")}, 16, 0},
									[]any{alSym("ret"), alSym("bm")},
								},
							},
						},
						[]any{alSym("set!"), alSym("need"), alSym("nsz")},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("m"),
							alSym("i64"),
							[]any{alSym("sys"), alSym("mmap"), 0, alSym("need"), 3, 34, -1, 0},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("or"), []any{alSym("<="), alSym("m"), 0}, []any{alSym("u>"), alSym("m"), -4096}},
						[]any{alSym("ret"), 0},
					},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("m")}, 0, 0},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("m")}, 8, alSym("need")},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("m")}, 16, 0},
					[]any{alSym("ret"), alSym("m")},
				},
			},
		},
	}
}

// Part 9 of the lock and wire-codec routine bundle assembled by xa-air-rt-w2p-lock-codec-routines: rt_w2p_msg_free_sbins (1 routine).
// local
func xaAirRtW2pLockPart09() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w2p_msg_free_sbins",
			[]any{
				[]any{alSym("cur_in"), alSym("i64")},
				[]any{alSym("end"), alSym("i64")},
				[]any{alSym("depth"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{
					alSym("or"),
					[]any{alSym(">="), alSym("depth"), 260},
					[]any{alSym("u>="), alSym("cur_in"), alSym("end")},
				},
				[]any{alSym("ret"), 0},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("op"),
						alSym("i64"),
						[]any{
							alSym("zext"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("cur_in")}, 0},
						},
					},
					[]any{alSym("cur"), alSym("i64"), []any{alSym("+"), alSym("cur_in"), 1}},
				},
				[]any{alSym("if"), []any{alSym("=="), alSym("op"), 0}, []any{alSym("ret"), alSym("cur")}},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("=="), alSym("op"), 1},
						[]any{alSym("=="), alSym("op"), 8},
						[]any{alSym("=="), alSym("op"), 11},
					},
					[]any{
						alSym("ret"),
						[]any{
							alSym("if"),
							[]any{alSym("u>"), []any{alSym("+"), alSym("cur"), 8}, alSym("end")},
							0,
							[]any{alSym("+"), alSym("cur"), 8},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("op"), 10},
					[]any{
						alSym("progn"),
						[]any{
							alSym("if"),
							[]any{alSym("u>"), []any{alSym("+"), alSym("cur"), 8}, alSym("end")},
							[]any{alSym("ret"), 0},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("sv"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 0},
								},
								[]any{alSym("m"), alSym("i64"), []any{alSym("-"), []any{alSym("-"), alSym("sv"), 2}, 16}},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("=="),
									[]any{alSym("xadd"), alSym("i64"), []any{alSym("i64->ptr"), alSym("m")}, 8, -1},
									1,
								},
								[]any{
									alSym("sys-void"),
									alSym("munmap"),
									alSym("m"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("m")}, 0},
								},
							},
						},
						[]any{alSym("ret"), []any{alSym("+"), alSym("cur"), 8}},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("=="), alSym("op"), 3},
						[]any{alSym("=="), alSym("op"), 4},
						[]any{alSym("=="), alSym("op"), 15},
					},
					[]any{
						alSym("progn"),
						[]any{
							alSym("if"),
							[]any{alSym("u>"), []any{alSym("+"), alSym("cur"), 4}, alSym("end")},
							[]any{alSym("ret"), 0},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("n"),
									alSym("i64"),
									[]any{
										alSym("zext"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("cur")}, 0},
									},
								},
								[]any{alSym("p0"), alSym("i64"), []any{alSym("+"), alSym("cur"), 4}},
							},
							[]any{
								alSym("ret"),
								[]any{
									alSym("if"),
									[]any{alSym("u>"), alSym("n"), []any{alSym("-"), alSym("end"), alSym("p0")}},
									0,
									[]any{alSym("+"), alSym("p0"), alSym("n")},
								},
							},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("op"), 2},
					[]any{
						alSym("progn"),
						[]any{
							alSym("if"),
							[]any{alSym("u>"), []any{alSym("+"), alSym("cur"), 12}, alSym("end")},
							[]any{alSym("ret"), 0},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("nl"),
									alSym("i64"),
									[]any{
										alSym("zext"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("cur")}, 8},
									},
								},
								[]any{alSym("p0"), alSym("i64"), []any{alSym("+"), alSym("cur"), 12}},
								[]any{alSym("lb"), alSym("i64"), []any{alSym("shl"), alSym("nl"), 2}},
							},
							[]any{
								alSym("ret"),
								[]any{
									alSym("if"),
									[]any{alSym("u>"), alSym("lb"), []any{alSym("-"), alSym("end"), alSym("p0")}},
									0,
									[]any{alSym("+"), alSym("p0"), alSym("lb")},
								},
							},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("op"), 5},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("c"), alSym("i64"), alSym("cur")}},
						[]any{
							alSym("while"),
							[]any{alSym("=="), 1, 1},
							[]any{
								alSym("set!"),
								alSym("c"),
								[]any{
									alSym("call"),
									"rt_w2p_msg_free_sbins",
									alSym("c"),
									alSym("end"),
									[]any{alSym("+"), alSym("depth"), 1},
								},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("or"),
									[]any{alSym("=="), alSym("c"), 0},
									[]any{alSym("u>="), alSym("c"), alSym("end")},
								},
								[]any{alSym("ret"), 0},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("=="),
									[]any{
										alSym("zext"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("c")}, 0},
									},
									5,
								},
								[]any{alSym("set!"), alSym("c"), []any{alSym("+"), alSym("c"), 1}},
								[]any{
									alSym("ret"),
									[]any{
										alSym("call"),
										"rt_w2p_msg_free_sbins",
										alSym("c"),
										alSym("end"),
										[]any{alSym("+"), alSym("depth"), 1},
									},
								},
							},
						},
						[]any{alSym("ret"), 0},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("or"), []any{alSym("=="), alSym("op"), 6}, []any{alSym("=="), alSym("op"), 7}},
					[]any{
						alSym("progn"),
						[]any{
							alSym("if"),
							[]any{alSym("u>"), []any{alSym("+"), alSym("cur"), 4}, alSym("end")},
							[]any{alSym("ret"), 0},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("cnt"),
									alSym("i64"),
									[]any{
										alSym("zext"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("cur")}, 0},
									},
								},
								[]any{alSym("c"), alSym("i64"), []any{alSym("+"), alSym("cur"), 4}},
								[]any{alSym("i"), alSym("i64"), 0},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("op"), 7},
								[]any{alSym("set!"), alSym("cnt"), []any{alSym("shl"), alSym("cnt"), 1}},
							},
							[]any{
								alSym("while"),
								[]any{alSym("<"), alSym("i"), alSym("cnt")},
								[]any{
									alSym("set!"),
									alSym("c"),
									[]any{
										alSym("call"),
										"rt_w2p_msg_free_sbins",
										alSym("c"),
										alSym("end"),
										[]any{alSym("+"), alSym("depth"), 1},
									},
								},
								[]any{alSym("if"), []any{alSym("=="), alSym("c"), 0}, []any{alSym("ret"), 0}},
								[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
							},
							[]any{alSym("ret"), alSym("c")},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("=="), alSym("op"), 12},
						[]any{alSym("=="), alSym("op"), 21},
						[]any{alSym("=="), alSym("op"), 16},
						[]any{alSym("=="), alSym("op"), 17},
						[]any{alSym("=="), alSym("op"), 18},
					},
					[]any{
						alSym("progn"),
						[]any{
							alSym("if"),
							[]any{alSym("u>"), []any{alSym("+"), alSym("cur"), 4}, alSym("end")},
							[]any{alSym("ret"), 0},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("cnt"),
									alSym("i64"),
									[]any{
										alSym("zext"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("cur")}, 0},
									},
								},
								[]any{alSym("p0"), alSym("i64"), []any{alSym("+"), alSym("cur"), 4}},
								[]any{
									alSym("eb"),
									alSym("i64"),
									[]any{
										alSym("if"),
										[]any{alSym("or"), []any{alSym("=="), alSym("op"), 12}, []any{alSym("=="), alSym("op"), 21}},
										8,
										[]any{
											alSym("if"),
											[]any{alSym("or"), []any{alSym("=="), alSym("op"), 16}, []any{alSym("=="), alSym("op"), 17}},
											4,
											1,
										},
									},
								},
								[]any{alSym("db"), alSym("i64"), []any{alSym("*"), alSym("cnt"), alSym("eb")}},
							},
							[]any{
								alSym("ret"),
								[]any{
									alSym("if"),
									[]any{alSym("u>"), alSym("db"), []any{alSym("-"), alSym("end"), alSym("p0")}},
									0,
									[]any{alSym("+"), alSym("p0"), alSym("db")},
								},
							},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("or"), []any{alSym("=="), alSym("op"), 13}, []any{alSym("=="), alSym("op"), 14}},
					[]any{
						alSym("progn"),
						[]any{
							alSym("if"),
							[]any{alSym("u>"), []any{alSym("+"), alSym("cur"), 4}, alSym("end")},
							[]any{alSym("ret"), 0},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("nf"),
									alSym("i64"),
									[]any{
										alSym("zext"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("cur")}, 0},
									},
								},
								[]any{
									alSym("c"),
									alSym("i64"),
									[]any{
										alSym("call"),
										"rt_w2p_msg_free_sbins",
										[]any{alSym("+"), alSym("cur"), 4},
										alSym("end"),
										[]any{alSym("+"), alSym("depth"), 1},
									},
								},
								[]any{alSym("db"), alSym("i64"), []any{alSym("shl"), alSym("nf"), 3}},
							},
							[]any{
								alSym("ret"),
								[]any{
									alSym("if"),
									[]any{
										alSym("or"),
										[]any{alSym("=="), alSym("c"), 0},
										[]any{alSym("u>"), alSym("db"), []any{alSym("-"), alSym("end"), alSym("c")}},
									},
									0,
									[]any{alSym("+"), alSym("c"), alSym("db")},
								},
							},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("op"), 19},
					[]any{
						alSym("progn"),
						[]any{
							alSym("if"),
							[]any{alSym("u>"), []any{alSym("+"), alSym("cur"), 8}, alSym("end")},
							[]any{alSym("ret"), 0},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("pend"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 0},
								},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym("!="), alSym("pend"), 0},
									[]any{alSym("!="), alSym("pend"), 1},
									[]any{alSym("!="), alSym("pend"), 2},
								},
								[]any{alSym("call-void"), "rt_w2p_fut_release_blk", alSym("pend")},
							},
						},
						[]any{
							alSym("ret"),
							[]any{
								alSym("call"),
								"rt_w2p_msg_free_sbins",
								[]any{alSym("+"), alSym("cur"), 8},
								alSym("end"),
								[]any{alSym("+"), alSym("depth"), 1},
							},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("op"), 20},
					[]any{
						alSym("progn"),
						[]any{
							alSym("if"),
							[]any{alSym("u>"), []any{alSym("+"), alSym("cur"), 20}, alSym("end")},
							[]any{alSym("ret"), 0},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("cnt"),
									alSym("i64"),
									[]any{
										alSym("+"),
										[]any{
											alSym("zext"),
											alSym("i64"),
											[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("cur")}, 16},
										},
										1,
									},
								},
								[]any{alSym("c"), alSym("i64"), []any{alSym("+"), alSym("cur"), 20}},
								[]any{alSym("i"), alSym("i64"), 0},
							},
							[]any{
								alSym("while"),
								[]any{alSym("<"), alSym("i"), alSym("cnt")},
								[]any{
									alSym("set!"),
									alSym("c"),
									[]any{
										alSym("call"),
										"rt_w2p_msg_free_sbins",
										alSym("c"),
										alSym("end"),
										[]any{alSym("+"), alSym("depth"), 1},
									},
								},
								[]any{alSym("if"), []any{alSym("=="), alSym("c"), 0}, []any{alSym("ret"), 0}},
								[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
							},
							[]any{alSym("ret"), alSym("c")},
						},
					},
				},
				[]any{alSym("ret"), 0},
			},
		},
	}
}

// Part 10 of the lock and wire-codec routine bundle assembled by xa-air-rt-w2p-lock-codec-routines: rt_w2p_msg_free .. rt_w2p_sbin_register (4 routines).
// local
func xaAirRtW2pLockPart10() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w2p_msg_free",
			[]any{[]any{alSym("msg"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("if"), []any{alSym("=="), alSym("msg"), 0}, []any{alSym("ret")}},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("mp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("msg")}},
					[]any{alSym("fl"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("mp"), 16}},
					[]any{alSym("ab"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("mp"), 8}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), []any{alSym("and"), alSym("fl"), 3746994889972252672}, 0},
					[]any{
						alSym("progn"),
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("and"), []any{alSym("shr"), alSym("fl"), 58}, 1}, 0},
							[]any{
								alSym("call-void"),
								"rt_w2p_xf_release_refs",
								[]any{
									alSym("+"),
									[]any{alSym("+"), alSym("msg"), 48},
									[]any{alSym("load"), alSym("i64"), alSym("mp"), 32},
								},
								[]any{alSym("load"), alSym("i64"), alSym("mp"), 40},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("=="), []any{alSym("and"), []any{alSym("shr"), alSym("fl"), 62}, 1}, 0},
								[]any{alSym("!="), []any{alSym("and"), []any{alSym("shr"), alSym("fl"), 60}, 1}, 0},
							},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("plen"), alSym("i64"), []any{alSym("and"), alSym("fl"), 4294967295}}},
								[]any{
									alSym("if"),
									[]any{alSym(">"), alSym("plen"), 0},
									[]any{
										alSym("call"),
										"rt_w2p_msg_free_sbins",
										[]any{alSym("+"), alSym("msg"), 24},
										[]any{alSym("+"), []any{alSym("+"), alSym("msg"), 24}, alSym("plen")},
										0,
									},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("and"), []any{alSym("shr"), alSym("fl"), 61}, 1}, 0},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("tok"),
										alSym("i64"),
										[]any{alSym("and"), []any{alSym("shr"), alSym("fl"), 32}, 2097151},
									},
									[]any{alSym("gen"), alSym("i64"), 0},
									[]any{alSym("idx"), alSym("i64"), 0},
								},
								[]any{
									alSym("xadd"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_remote_pend"}},
									0,
									[]any{alSym("-"), 0, alSym("ab")},
								},
								[]any{alSym("set!"), alSym("gen"), []any{alSym("shr"), alSym("tok"), 8}},
								[]any{alSym("set!"), alSym("idx"), []any{alSym("and"), alSym("tok"), 255}},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("slot_p"),
											alSym("ptr"),
											[]any{
												alSym("i64->ptr"),
												[]any{
													alSym("+"),
													[]any{alSym("sym-addr"), "rt_conn_pend"},
													[]any{alSym("shl"), alSym("idx"), 3},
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
												[]any{alSym("cur"), alSym("i64"), []any{alSym("load-acq"), alSym("i64"), alSym("slot_p"), 0}},
												[]any{
													alSym("cgen"),
													alSym("i64"),
													[]any{alSym("and"), []any{alSym("shr"), alSym("cur"), 48}, 8191},
												},
												[]any{alSym("cnt"), alSym("i64"), []any{alSym("and"), alSym("cur"), 1099511627775}},
											},
											[]any{
												alSym("if"),
												[]any{
													alSym("or"),
													[]any{alSym("!="), alSym("cgen"), alSym("gen")},
													[]any{alSym("u<"), alSym("cnt"), alSym("ab")},
												},
												[]any{alSym("break")},
											},
											[]any{
												alSym("let-mv"),
												[]any{[]any{alSym("old"), alSym("i64")}, []any{alSym("ok"), alSym("b1")}},
												[]any{
													alSym("cas"),
													alSym("i64"),
													alSym("slot_p"),
													0,
													alSym("cur"),
													[]any{alSym("-"), alSym("cur"), alSym("ab")},
												},
												[]any{alSym("if"), alSym("ok"), []any{alSym("break")}},
											},
										},
									},
								},
							},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("ab"), 1},
					[]any{alSym("tailcall"), "rt_w2p_poa_unref", []any{alSym("load"), alSym("i64"), alSym("mp"), 0}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("ab"), 256},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("sc"),
								alSym("i64"),
								[]any{
									alSym("load-acq"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_pool_l0_scratch"}},
									0,
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("sc"), 0},
							[]any{
								alSym("let*"),
								[]any{
									[]any{alSym("slk"), alSym("i64"), []any{alSym("+"), alSym("sc"), 2128}},
									[]any{alSym("slkp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("slk")}},
									[]any{
										alSym("shd_a"),
										alSym("ptr"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("sc"), 2136}},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("!="), []any{alSym("xchg"), alSym("i64"), alSym("slkp"), 0, 1}, 0},
									[]any{alSym("call-void"), "rt_spin_lock", alSym("slk")},
								},
								[]any{
									alSym("store"),
									alSym("i64"),
									alSym("mp"),
									0,
									[]any{alSym("load"), alSym("i64"), alSym("shd_a"), 0},
								},
								[]any{alSym("store"), alSym("i64"), alSym("shd_a"), 0, alSym("msg")},
								[]any{alSym("store-rel"), alSym("i64"), alSym("slkp"), 0, 0},
								[]any{alSym("ret")},
							},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("=="),
						alSym("ab"),
						[]any{alSym("if"), []any{alSym("=="), []any{alSym("arch-id")}, 1}, 16384, 4096},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("lk"), alSym("i64"), []any{alSym("sym-addr"), "rt_msg_slab_lock"}},
							[]any{alSym("lkp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("lk")}},
							[]any{
								alSym("hd_a"),
								alSym("ptr"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_msg_slab_head"}},
							},
							[]any{
								alSym("cnt_a"),
								alSym("ptr"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_msg_slab_cnt"}},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("xchg"), alSym("i64"), alSym("lkp"), 0, 1}, 0},
							[]any{alSym("call-void"), "rt_spin_lock", alSym("lk")},
						},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("cnt"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("cnt_a"), 0}}},
							[]any{
								alSym("if"),
								[]any{
									alSym("<"),
									alSym("cnt"),
									[]any{alSym("if"), []any{alSym("=="), []any{alSym("arch-id")}, 1}, 64, 256},
								},
								[]any{
									alSym("progn"),
									[]any{
										alSym("store"),
										alSym("i64"),
										alSym("mp"),
										0,
										[]any{alSym("load"), alSym("i64"), alSym("hd_a"), 0},
									},
									[]any{alSym("store"), alSym("i64"), alSym("hd_a"), 0, alSym("msg")},
									[]any{alSym("store"), alSym("i64"), alSym("cnt_a"), 0, []any{alSym("+"), alSym("cnt"), 1}},
									[]any{alSym("store-rel"), alSym("i64"), alSym("lkp"), 0, 0},
									[]any{alSym("ret")},
								},
							},
						},
						[]any{alSym("store-rel"), alSym("i64"), alSym("lkp"), 0, 0},
					},
				},
				[]any{alSym("tailcall"), "rt_w2p_xf_blk_release", alSym("msg"), alSym("ab")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w2p_fut_drain_dead",
			[]any{[]any{alSym("tc"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("tab"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69720}},
							0,
						},
					},
				},
				[]any{alSym("if"), []any{alSym("=="), alSym("tab"), 0}, []any{alSym("ret")}},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("cur"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tab")}, 16},
						},
					},
					[]any{alSym("if"), []any{alSym("=="), alSym("cur"), 0}, []any{alSym("ret")}},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tab")}, 16, 0},
					[]any{
						alSym("while"),
						[]any{alSym("!="), alSym("cur"), 0},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("nxt"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 0},
								},
								[]any{
									alSym("enc"),
									alSym("i64"),
									[]any{
										alSym("load-acq"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("cur"), 40}},
										0,
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym("!="), []any{alSym("and"), alSym("enc"), 7}, 0},
									[]any{alSym("!="), alSym("enc"), 7},
								},
								[]any{alSym("call-void"), "rt_w2p_msg_free", []any{alSym("and"), alSym("enc"), -8}},
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), alSym("cur")},
								8,
								[]any{alSym("if"), []any{alSym("=="), []any{alSym("arch-id")}, 1}, 16384, 4096},
							},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 16, 0},
							[]any{alSym("call-void"), "rt_w2p_msg_free", alSym("cur")},
							[]any{alSym("set!"), alSym("cur"), alSym("nxt")},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w2p_sbin_drop",
			[]any{[]any{alSym("m"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("tailcall"),
				"rt_w1s_slab_drop_tc",
				[]any{alSym("tc-load"), alSym("base")},
				alSym("m"),
			},
		},
	}
}

// Grow the shared slab table without mutating the original on mapping failure.
// local
func xaAirRtW2pSbinRegisterRoutines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w2p_sbin_grow",
			[]any{[]any{alSym("tc"), alSym("i64")}, []any{alSym("tab"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("cap"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("tab"), 0},
							0,
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tab")}, 0},
						},
					},
					[]any{
						alSym("len"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("tab"), 0},
							0,
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tab")}, 8},
						},
					},
					[]any{
						alSym("ncap"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("cap"), 0},
							128,
							[]any{alSym("shl"), alSym("cap"), 1},
						},
					},
					[]any{alSym("sz"), alSym("i64"), []any{alSym("call"), "rt_w1s_sbin_bytes", alSym("ncap")}},
					[]any{
						alSym("ntab"),
						alSym("i64"),
						[]any{alSym("sys"), alSym("mmap"), 0, alSym("sz"), 3, 34, -1, 0},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("<="), alSym("ntab"), 0},
						[]any{alSym("u>"), alSym("ntab"), -4096},
					},
					[]any{alSym("ret"), 0},
				},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ntab")}, 0, alSym("ncap")},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ntab")}, 8, alSym("len")},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("tab"), 0},
					[]any{
						alSym("progn"),
						[]any{
							alSym("memcpy"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("ntab"), 16}},
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tab"), 16}},
							[]any{alSym("shl"), alSym("len"), 3},
						},
						[]any{alSym("call-void"), "rt_w1s_sbin_reindex", alSym("ntab"), alSym("len")},
						[]any{
							alSym("sys-void"),
							alSym("munmap"),
							alSym("tab"),
							[]any{alSym("call"), "rt_w1s_sbin_bytes", alSym("cap")},
						},
					},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69648}},
					0,
					alSym("ntab"),
				},
				[]any{alSym("ret"), alSym("ntab")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w2p_sbin_register_tc",
			[]any{[]any{alSym("tc"), alSym("i64")}, []any{alSym("m"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("tab"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69648}},
							0,
						},
					},
					[]any{alSym("slot"), alSym("i64"), 0},
					[]any{alSym("len"), alSym("i64"), 0},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("tab"), 0},
					[]any{
						alSym("progn"),
						[]any{
							alSym("set!"),
							alSym("slot"),
							[]any{alSym("call"), "rt_w1s_sbin_slot", alSym("tab"), alSym("m")},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("!="),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("slot")}, 0},
								0,
							},
							[]any{alSym("ret"), 1},
						},
						[]any{
							alSym("set!"),
							alSym("len"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tab")}, 8},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("=="), alSym("tab"), 0},
						[]any{
							alSym(">="),
							alSym("len"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tab")}, 0},
						},
					},
					[]any{
						alSym("progn"),
						[]any{
							alSym("set!"),
							alSym("tab"),
							[]any{alSym("call"), "rt_w2p_sbin_grow", alSym("tc"), alSym("tab")},
						},
						[]any{alSym("if"), []any{alSym("=="), alSym("tab"), 0}, []any{alSym("ret"), 0}},
						[]any{
							alSym("set!"),
							alSym("slot"),
							[]any{alSym("call"), "rt_w1s_sbin_slot", alSym("tab"), alSym("m")},
						},
					},
				},
				[]any{
					alSym("storex"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tab"), 16}},
					alSym("len"),
					8,
					0,
					alSym("m"),
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), alSym("slot")},
					0,
					[]any{alSym("+"), alSym("len"), 1},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), alSym("tab")},
					8,
					[]any{alSym("+"), alSym("len"), 1},
				},
				[]any{alSym("xadd"), alSym("i64"), []any{alSym("i64->ptr"), alSym("m")}, 8, 1},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69704}},
					0,
					[]any{
						alSym("+"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69704}},
							0,
						},
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("m")}, 0},
					},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69712}},
					0,
					[]any{
						alSym("+"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69712}},
							0,
						},
						1,
					},
				},
				[]any{alSym("ret"), 1},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w2p_sbin_register",
			[]any{[]any{alSym("m"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("tailcall"),
				"rt_w2p_sbin_register_tc",
				[]any{alSym("tc-load"), alSym("base")},
				alSym("m"),
			},
		},
	}
}

// Part 11 of the lock and wire-codec routine bundle assembled by xa-air-rt-w2p-lock-codec-routines: rt_w2p_sbin_release_all_tc .. rt_w2p_enc_u64 (7 routines).
// local
func xaAirRtW2pLockPart11() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w2p_sbin_release_all_tc",
			[]any{[]any{alSym("tc"), alSym("i64")}, []any{alSym("unmap_tab"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("store"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69704}},
				0,
				0,
			},
			[]any{
				alSym("store"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69712}},
				0,
				0,
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("tab"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69648}},
							0,
						},
					},
				},
				[]any{alSym("if"), []any{alSym("=="), alSym("tab"), 0}, []any{alSym("ret")}},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("len"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tab")}, 8},
						},
						[]any{
							alSym("cap"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tab")}, 0},
						},
						[]any{alSym("ep"), alSym("i64"), []any{alSym("+"), alSym("tab"), 16}},
						[]any{
							alSym("direct"),
							alSym("b1"),
							[]any{
								alSym("or"),
								[]any{alSym("!="), alSym("unmap_tab"), 0},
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
						},
						[]any{alSym("i"), alSym("i64"), 0},
					},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("i"), alSym("len")},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("m"),
									alSym("i64"),
									[]any{
										alSym("and"),
										[]any{alSym("loadx"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ep")}, alSym("i"), 8, 0},
										-2,
									},
								},
							},
							[]any{
								alSym("if"),
								alSym("direct"),
								[]any{alSym("call-void"), "rt_w1s_los_drop", alSym("m")},
								[]any{alSym("call-void"), "rt_w1s_slab_drop_tc", alSym("tc"), alSym("m")},
							},
						},
						[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
					},
					[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tab")}, 8, 0},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("unmap_tab"), 0},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("bytes"), alSym("i64"), []any{alSym("call"), "rt_w1s_sbin_bytes", alSym("cap")}}},
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 69648}},
								0,
								0,
							},
							[]any{
								alSym("impl"),
								[]any{
									alSym("apple"),
									[]any{alSym("call-void"), "rt_pal_munmap_raw", alSym("tab"), alSym("bytes")},
								},
								[]any{
									alSym("portable"),
									[]any{alSym("sys-void"), alSym("munmap"), alSym("tab"), alSym("bytes")},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("len"), 0},
							[]any{alSym("call-void"), "rt_w1s_sbin_reindex", alSym("tab"), 0},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w2p_sbin_release_all",
			[]any{[]any{alSym("unmap_tab"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("tailcall"),
				"rt_w2p_sbin_release_all_tc",
				[]any{alSym("tc-load"), alSym("base")},
				alSym("unmap_tab"),
			},
		},
		[]any{
			alSym("routine"),
			"rt_w2p_enc_abort",
			[]any{[]any{alSym("est"), alSym("i64")}, []any{alSym("err_kind"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("ep"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("est")}},
					[]any{alSym("m"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("ep"), 0}},
					[]any{alSym("used"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("ep"), 8}},
					[]any{alSym("no_throw"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("ep"), 32}},
				},
				[]any{alSym("store"), alSym("i64"), alSym("ep"), 40, alSym("err_kind")},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("m"), 0},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("old_fl"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("m")}, 16},
							},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), alSym("m")},
							16,
							[]any{
								alSym("or"),
								[]any{alSym("and"), alSym("old_fl"), []any{alSym("shl"), 1, 60}},
								alSym("used"),
							},
						},
						[]any{alSym("store"), alSym("i64"), alSym("ep"), 0, 0},
						[]any{alSym("call-void"), "rt_w2p_msg_free", alSym("m")},
					},
				},
				[]any{alSym("if"), []any{alSym("!="), alSym("no_throw"), 0}, []any{alSym("ret")}},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("err_kind"), 1},
					[]any{alSym("call-void"), "rt_prim_oob"},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("err_kind"), 2},
						[]any{alSym("call-void"), "rt_gc_oom"},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("err_kind"), 3},
							[]any{alSym("call-void"), "rt_sb_stack_err"},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("err_kind"), 4},
								[]any{alSym("call-void"), "rt_sandbox_fuel_err"},
								[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_w2p_msg_unser"}},
							},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w2p_enc_reserve",
			[]any{[]any{alSym("est"), alSym("i64")}, []any{alSym("need"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("ep"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("est")}},
					[]any{alSym("old_msg"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("ep"), 0}},
				},
				[]any{alSym("if"), []any{alSym("=="), alSym("old_msg"), 0}, []any{alSym("ret")}},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("used"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("ep"), 8}},
						[]any{alSym("cap"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("ep"), 16}},
						[]any{alSym("rem"), alSym("i64"), []any{alSym("-"), alSym("cap"), alSym("used")}},
					},
					[]any{alSym("if"), []any{alSym("u>="), alSym("rem"), alSym("need")}, []any{alSym("ret")}},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("is_rem"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("ep"), 24}},
							[]any{
								alSym("lim"),
								alSym("i64"),
								[]any{alSym("if"), []any{alSym("=="), alSym("is_rem"), 1}, 16781312, 67108864},
							},
							[]any{
								alSym("old_ab"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("old_msg")}, 8},
							},
							[]any{
								alSym("req"),
								alSym("i64"),
								[]any{alSym("+"), []any{alSym("+"), 24, alSym("used")}, alSym("need")},
							},
							[]any{alSym("new_ab"), alSym("i64"), []any{alSym("shl"), alSym("old_ab"), 1}},
						},
						[]any{
							alSym("while"),
							[]any{alSym("u<"), alSym("new_ab"), alSym("req")},
							[]any{alSym("set!"), alSym("new_ab"), []any{alSym("shl"), alSym("new_ab"), 1}},
						},
						[]any{
							alSym("set!"),
							alSym("new_ab"),
							[]any{alSym("and"), []any{alSym("+"), alSym("new_ab"), 4095}, -4096},
						},
						[]any{
							alSym("if"),
							[]any{alSym("u>"), alSym("new_ab"), alSym("lim")},
							[]any{
								alSym("progn"),
								[]any{alSym("call-void"), "rt_w2p_enc_abort", alSym("est"), 0},
								[]any{alSym("ret")},
							},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("nm"),
									alSym("i64"),
									[]any{alSym("call"), "rt_w2p_msg_alloc", []any{alSym("-"), alSym("new_ab"), 24}},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("nm"), 0},
								[]any{
									alSym("progn"),
									[]any{alSym("call-void"), "rt_w2p_enc_abort", alSym("est"), 2},
									[]any{alSym("ret")},
								},
							},
							[]any{
								alSym("memcpy"),
								[]any{alSym("i64->ptr"), alSym("nm")},
								[]any{alSym("i64->ptr"), alSym("old_msg")},
								[]any{alSym("+"), 24, alSym("used")},
							},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("nm")}, 8, alSym("new_ab")},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("old_msg")}, 16, 0},
							[]any{alSym("call-void"), "rt_w2p_msg_free", alSym("old_msg")},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("ep2"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("est")}}},
								[]any{alSym("store"), alSym("i64"), alSym("ep2"), 0, alSym("nm")},
								[]any{alSym("store"), alSym("i64"), alSym("ep2"), 16, []any{alSym("-"), alSym("new_ab"), 24}},
							},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w2p_enc_u8",
			[]any{[]any{alSym("est"), alSym("i64")}, []any{alSym("b"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("m"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("est")}, 0},
					},
					[]any{
						alSym("u"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("est")}, 8},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("=="), alSym("m"), 0},
						[]any{
							alSym("u>="),
							alSym("u"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("est")}, 16},
						},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_w2p_enc_reserve", alSym("est"), 1},
						[]any{
							alSym("set!"),
							alSym("m"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("est")}, 0},
						},
						[]any{alSym("if"), []any{alSym("=="), alSym("m"), 0}, []any{alSym("ret")}},
					},
				},
				[]any{
					alSym("store"),
					alSym("i8"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("m"), 24}},
					alSym("u"),
					[]any{alSym("trunc"), alSym("i8"), alSym("b")},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), alSym("est")},
					8,
					[]any{alSym("+"), alSym("u"), 1},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w2p_enc_u32",
			[]any{[]any{alSym("est"), alSym("i64")}, []any{alSym("v"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("m"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("est")}, 0},
					},
					[]any{
						alSym("u"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("est")}, 8},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("=="), alSym("m"), 0},
						[]any{
							alSym("u>"),
							[]any{alSym("+"), alSym("u"), 4},
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("est")}, 16},
						},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_w2p_enc_reserve", alSym("est"), 4},
						[]any{
							alSym("set!"),
							alSym("m"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("est")}, 0},
						},
						[]any{alSym("if"), []any{alSym("=="), alSym("m"), 0}, []any{alSym("ret")}},
					},
				},
				[]any{
					alSym("store"),
					alSym("i32"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("m"), 24}},
					alSym("u"),
					[]any{alSym("trunc"), alSym("i32"), alSym("v")},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), alSym("est")},
					8,
					[]any{alSym("+"), alSym("u"), 4},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w2p_enc_u64",
			[]any{[]any{alSym("est"), alSym("i64")}, []any{alSym("v"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("m"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("est")}, 0},
					},
					[]any{
						alSym("u"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("est")}, 8},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("=="), alSym("m"), 0},
						[]any{
							alSym("u>"),
							[]any{alSym("+"), alSym("u"), 8},
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("est")}, 16},
						},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_w2p_enc_reserve", alSym("est"), 8},
						[]any{
							alSym("set!"),
							alSym("m"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("est")}, 0},
						},
						[]any{alSym("if"), []any{alSym("=="), alSym("m"), 0}, []any{alSym("ret")}},
					},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("m"), 24}},
					alSym("u"),
					alSym("v"),
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), alSym("est")},
					8,
					[]any{alSym("+"), alSym("u"), 8},
				},
			},
		},
	}
}

// Part 12 of the lock and wire-codec routine bundle assembled by xa-air-rt-w2p-lock-codec-routines: rt_w2p_enc_bytes .. rt_w2p_enc_str (2 routines).
// local
func xaAirRtW2pLockPart12() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w2p_enc_bytes",
			[]any{
				[]any{alSym("est"), alSym("i64")},
				[]any{alSym("src"), alSym("i64")},
				[]any{alSym("n"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("if"), []any{alSym("<="), alSym("n"), 0}, []any{alSym("ret")}},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("ep"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("est")}},
					[]any{alSym("m"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("ep"), 0}},
					[]any{alSym("u"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("ep"), 8}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("=="), alSym("m"), 0},
						[]any{
							alSym("u>"),
							[]any{alSym("+"), alSym("u"), alSym("n")},
							[]any{alSym("load"), alSym("i64"), alSym("ep"), 16},
						},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_w2p_enc_reserve", alSym("est"), alSym("n")},
						[]any{
							alSym("set!"),
							alSym("m"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("est")}, 0},
						},
						[]any{alSym("if"), []any{alSym("=="), alSym("m"), 0}, []any{alSym("ret")}},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("dst"),
							alSym("i64"),
							[]any{alSym("+"), []any{alSym("+"), alSym("m"), 24}, alSym("u")},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("<"), alSym("n"), 64},
						[]any{
							alSym("let"),
							[]any{
								[]any{alSym("dp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("dst")}},
								[]any{alSym("sp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("src")}},
								[]any{alSym("k"), alSym("i64"), 0},
							},
							[]any{
								alSym("while"),
								[]any{alSym("<="), []any{alSym("+"), alSym("k"), 8}, alSym("n")},
								[]any{
									alSym("store"),
									alSym("i64"),
									alSym("dp"),
									alSym("k"),
									[]any{alSym("load"), alSym("i64"), alSym("sp"), alSym("k")},
								},
								[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 8}},
							},
							[]any{
								alSym("while"),
								[]any{alSym("<"), alSym("k"), alSym("n")},
								[]any{
									alSym("store"),
									alSym("i8"),
									alSym("dp"),
									alSym("k"),
									[]any{alSym("load"), alSym("i8"), alSym("sp"), alSym("k")},
								},
								[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
							},
						},
						[]any{
							alSym("memcpy"),
							[]any{alSym("i64->ptr"), alSym("dst")},
							[]any{alSym("i64->ptr"), alSym("src")},
							alSym("n"),
						},
					},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), alSym("est")},
					8,
					[]any{alSym("+"), alSym("u"), alSym("n")},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w2p_enc_str",
			[]any{[]any{alSym("est"), alSym("i64")}, []any{alSym("s"), alSym("val")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("s")}},
					[]any{alSym("obj"), alSym("i64"), []any{alSym("-"), alSym("w"), 2}},
					[]any{
						alSym("hdr"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("obj")}, 0},
					},
					[]any{
						alSym("slen"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("obj")}, 8},
					},
					[]any{
						alSym("is_rem"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("est")}, 24},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("=="), alSym("is_rem"), 0},
						[]any{alSym("u>="), alSym("slen"), 4096},
					},
					[]any{
						alSym("progn"),
						[]any{
							alSym("if"),
							[]any{alSym("=="), []any{alSym("and"), alSym("hdr"), 248}, 144},
							[]any{
								alSym("progn"),
								[]any{alSym("call-void"), "rt_w2p_enc_reserve", alSym("est"), 9},
								[]any{
									alSym("if"),
									[]any{
										alSym("=="),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("est")}, 0},
										0,
									},
									[]any{alSym("ret")},
								},
								[]any{
									alSym("xadd"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("obj"), 16}},
									8,
									1,
								},
								[]any{alSym("call-void"), "rt_w2p_enc_u8", alSym("est"), 10},
								[]any{alSym("call-void"), "rt_w2p_enc_u64", alSym("est"), alSym("w")},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("m_cur"),
											alSym("i64"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("est")}, 0},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("!="), alSym("m_cur"), 0},
										[]any{
											alSym("store"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), alSym("m_cur")},
											16,
											[]any{
												alSym("or"),
												[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("m_cur")}, 16},
												[]any{alSym("shl"), 1, 60},
											},
										},
									},
								},
								[]any{alSym("ret")},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("u>"), alSym("slen"), 67108864},
							[]any{
								alSym("progn"),
								[]any{alSym("call-void"), "rt_w2p_enc_abort", alSym("est"), 1},
								[]any{alSym("ret")},
							},
						},
						[]any{alSym("call-void"), "rt_w2p_enc_reserve", alSym("est"), 9},
						[]any{
							alSym("if"),
							[]any{
								alSym("=="),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("est")}, 0},
								0,
							},
							[]any{alSym("ret")},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("mbytes"),
									alSym("i64"),
									[]any{alSym("and"), []any{alSym("+"), alSym("slen"), 4128}, -4096},
								},
								[]any{
									alSym("m"),
									alSym("i64"),
									[]any{alSym("sys"), alSym("mmap"), 0, alSym("mbytes"), 3, 34, -1, 0},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("or"), []any{alSym("<="), alSym("m"), 0}, []any{alSym("u>"), alSym("m"), -4096}},
								[]any{
									alSym("progn"),
									[]any{alSym("call-void"), "rt_w2p_enc_abort", alSym("est"), 2},
									[]any{alSym("ret")},
								},
							},
							[]any{
								alSym("let*"),
								[]any{
									[]any{alSym("mp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("m")}},
									[]any{
										alSym("atotb"),
										alSym("i64"),
										[]any{alSym("and"), []any{alSym("+"), alSym("slen"), 24}, -8},
									},
									[]any{
										alSym("shdr"),
										alSym("i64"),
										[]any{alSym("or"), []any{alSym("shl"), alSym("atotb"), 8}, 144},
									},
									[]any{alSym("obj2"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("s")}, 2}},
								},
								[]any{alSym("store"), alSym("i64"), alSym("mp"), 0, alSym("mbytes")},
								[]any{alSym("store"), alSym("i64"), alSym("mp"), 8, 1},
								[]any{alSym("store"), alSym("i64"), alSym("mp"), 16, alSym("shdr")},
								[]any{alSym("store"), alSym("i64"), alSym("mp"), 24, alSym("slen")},
								[]any{
									alSym("memcpy"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("m"), 32}},
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("obj2"), 16}},
									alSym("slen"),
								},
								[]any{
									alSym("store"),
									alSym("i8"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("m"), 32}},
									alSym("slen"),
									[]any{alSym("trunc"), alSym("i8"), 0},
								},
								[]any{alSym("call-void"), "rt_w2p_enc_u8", alSym("est"), 10},
								[]any{
									alSym("call-void"),
									"rt_w2p_enc_u64",
									alSym("est"),
									[]any{alSym("or"), []any{alSym("+"), alSym("m"), 16}, 2},
								},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("m_cur"),
											alSym("i64"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("est")}, 0},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("!="), alSym("m_cur"), 0},
										[]any{
											alSym("store"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), alSym("m_cur")},
											16,
											[]any{
												alSym("or"),
												[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("m_cur")}, 16},
												[]any{alSym("shl"), 1, 60},
											},
										},
									},
								},
								[]any{alSym("ret")},
							},
						},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("ep"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("est")}},
						[]any{alSym("m"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("ep"), 0}},
						[]any{alSym("u"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("ep"), 8}},
						[]any{alSym("need"), alSym("i64"), []any{alSym("+"), 5, alSym("slen")}},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("=="), alSym("m"), 0},
							[]any{
								alSym("u>"),
								[]any{alSym("+"), alSym("u"), alSym("need")},
								[]any{alSym("load"), alSym("i64"), alSym("ep"), 16},
							},
						},
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_w2p_enc_reserve", alSym("est"), alSym("need")},
							[]any{
								alSym("set!"),
								alSym("m"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("est")}, 0},
							},
							[]any{alSym("if"), []any{alSym("=="), alSym("m"), 0}, []any{alSym("ret")}},
						},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("bp"),
								alSym("i64"),
								[]any{alSym("+"), []any{alSym("+"), alSym("m"), 24}, alSym("u")},
							},
							[]any{
								alSym("src"),
								alSym("i64"),
								[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("s")}, 2}, 16},
							},
						},
						[]any{
							alSym("store"),
							alSym("i8"),
							[]any{alSym("i64->ptr"), alSym("bp")},
							0,
							[]any{alSym("trunc"), alSym("i8"), 3},
						},
						[]any{
							alSym("store"),
							alSym("i32"),
							[]any{alSym("i64->ptr"), alSym("bp")},
							1,
							[]any{alSym("trunc"), alSym("i32"), alSym("slen")},
						},
						[]any{
							alSym("if"),
							[]any{alSym("<"), alSym("slen"), 64},
							[]any{
								alSym("let"),
								[]any{
									[]any{alSym("dp"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("+"), alSym("bp"), 5}}},
									[]any{alSym("sp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("src")}},
									[]any{alSym("k"), alSym("i64"), 0},
								},
								[]any{
									alSym("while"),
									[]any{alSym("<="), []any{alSym("+"), alSym("k"), 8}, alSym("slen")},
									[]any{
										alSym("store"),
										alSym("i64"),
										alSym("dp"),
										alSym("k"),
										[]any{alSym("load"), alSym("i64"), alSym("sp"), alSym("k")},
									},
									[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 8}},
								},
								[]any{
									alSym("while"),
									[]any{alSym("<"), alSym("k"), alSym("slen")},
									[]any{
										alSym("store"),
										alSym("i8"),
										alSym("dp"),
										alSym("k"),
										[]any{alSym("load"), alSym("i8"), alSym("sp"), alSym("k")},
									},
									[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 1}},
								},
							},
							[]any{
								alSym("memcpy"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("bp"), 5}},
								[]any{alSym("i64->ptr"), alSym("src")},
								alSym("slen"),
							},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), alSym("est")},
							8,
							[]any{alSym("+"), alSym("u"), alSym("need")},
						},
					},
				},
			},
		},
	}
}

// Part 13 of the lock and wire-codec routine bundle assembled by xa-air-rt-w2p-lock-codec-routines: rt_w2p_enc_hnode (1 routine).
// local
func xaAirRtW2pLockPart13() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w2p_enc_hnode",
			[]any{
				[]any{alSym("est"), alSym("i64")},
				[]any{alSym("hn"), alSym("val")},
				[]any{alSym("depth"), alSym("i64")},
			},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("hn")}}},
				[]any{alSym("if"), []any{alSym("=="), alSym("w"), 7}, []any{alSym("ret")}},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("tg"), alSym("i64"), []any{alSym("and"), alSym("w"), 7}},
						[]any{
							alSym("sb_fast"),
							alSym("b1"),
							[]any{
								alSym("and"),
								[]any{alSym("!="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
								[]any{alSym("<="), alSym("depth"), 256},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("tg"), 1},
						[]any{
							alSym("let*"),
							[]any{
								[]any{alSym("pp"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("-"), alSym("w"), 1}}},
								[]any{alSym("pk"), alSym("val"), []any{alSym("load"), alSym("val"), alSym("pp"), 8}},
								[]any{alSym("pv"), alSym("val"), []any{alSym("load"), alSym("val"), alSym("pp"), 16}},
							},
							[]any{alSym("call-void"), "rt_w2p_enc_val", alSym("est"), alSym("pk"), alSym("depth")},
							[]any{
								alSym("if"),
								[]any{
									alSym("=="),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("est")}, 0},
									0,
								},
								[]any{alSym("ret")},
							},
							[]any{alSym("call-void"), "rt_w2p_enc_val", alSym("est"), alSym("pv"), alSym("depth")},
							[]any{alSym("ret")},
						},
					},
					[]any{alSym("if"), []any{alSym("!="), alSym("tg"), 5}, []any{alSym("ret")}},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("totb"),
								alSym("i64"),
								[]any{
									alSym("shr"),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("w"), 5}},
										0,
									},
									8,
								},
							},
							[]any{alSym("off"), alSym("i64"), 16},
						},
						[]any{
							alSym("while"),
							[]any{alSym("u<"), alSym("off"), alSym("totb")},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("el"),
										alSym("val"),
										[]any{
											alSym("load"),
											alSym("val"),
											[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("hn")}, 5}},
											alSym("off"),
										},
									},
									[]any{alSym("ew"), alSym("i64"), []any{alSym("val->i64"), alSym("el")}},
								},
								[]any{
									alSym("if"),
									[]any{alSym("=="), []any{alSym("and"), alSym("ew"), 7}, 1},
									[]any{
										alSym("let*"),
										[]any{
											[]any{alSym("pp"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("-"), alSym("ew"), 1}}},
											[]any{alSym("pk"), alSym("val"), []any{alSym("load"), alSym("val"), alSym("pp"), 8}},
											[]any{alSym("pv"), alSym("val"), []any{alSym("load"), alSym("val"), alSym("pp"), 16}},
											[]any{alSym("pkw"), alSym("i64"), []any{alSym("val->i64"), alSym("pk")}},
											[]any{alSym("kdone"), alSym("i64"), 0},
										},
										[]any{
											alSym("if"),
											alSym("sb_fast"),
											[]any{
												alSym("let*"),
												[]any{
													[]any{alSym("ep"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("est")}},
													[]any{alSym("m"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("ep"), 0}},
													[]any{alSym("u"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("ep"), 8}},
													[]any{alSym("cap"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("ep"), 16}},
												},
												[]any{alSym("if"), []any{alSym("=="), alSym("m"), 0}, []any{alSym("ret")}},
												[]any{
													alSym("if"),
													[]any{alSym("=="), []any{alSym("and"), alSym("pkw"), 7}, 3},
													[]any{
														alSym("let*"),
														[]any{
															[]any{
																alSym("ns"),
																alSym("val"),
																[]any{
																	alSym("load"),
																	alSym("val"),
																	[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("pkw"), 3}},
																	8,
																},
															},
															[]any{alSym("no"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("ns")}, 2}},
															[]any{
																alSym("nl"),
																alSym("i64"),
																[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("no")}, 8},
															},
														},
														[]any{
															alSym("if"),
															[]any{
																alSym("and"),
																[]any{alSym("u<="), alSym("nl"), 56},
																[]any{
																	alSym("u<="),
																	[]any{alSym("+"), []any{alSym("+"), alSym("u"), 13}, alSym("nl")},
																	alSym("cap"),
																},
															},
															[]any{
																alSym("let"),
																[]any{
																	[]any{
																		alSym("bp"),
																		alSym("i64"),
																		[]any{alSym("+"), []any{alSym("+"), alSym("m"), 24}, alSym("u")},
																	},
																},
																[]any{
																	alSym("store"),
																	alSym("i8"),
																	[]any{alSym("i64->ptr"), alSym("bp")},
																	0,
																	[]any{alSym("trunc"), alSym("i8"), 4},
																},
																[]any{
																	alSym("store"),
																	alSym("i32"),
																	[]any{alSym("i64->ptr"), alSym("bp")},
																	1,
																	[]any{alSym("trunc"), alSym("i32"), alSym("nl")},
																},
																[]any{
																	alSym("let"),
																	[]any{
																		[]any{alSym("dp"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("+"), alSym("bp"), 5}}},
																		[]any{alSym("sp"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("+"), alSym("no"), 16}}},
																		[]any{alSym("k"), alSym("i64"), 0},
																	},
																	[]any{
																		alSym("while"),
																		[]any{alSym("<"), alSym("k"), alSym("nl")},
																		[]any{
																			alSym("store"),
																			alSym("i64"),
																			alSym("dp"),
																			alSym("k"),
																			[]any{alSym("load"), alSym("i64"), alSym("sp"), alSym("k")},
																		},
																		[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 8}},
																	},
																},
																[]any{
																	alSym("store"),
																	alSym("i64"),
																	alSym("ep"),
																	8,
																	[]any{alSym("+"), []any{alSym("+"), alSym("u"), 5}, alSym("nl")},
																},
																[]any{alSym("set!"), alSym("kdone"), 1},
															},
														},
													},
													[]any{
														alSym("if"),
														[]any{
															alSym("and"),
															[]any{alSym("=="), []any{alSym("and"), alSym("pkw"), 7}, 0},
															[]any{alSym("u<="), []any{alSym("+"), alSym("u"), 9}, alSym("cap")},
														},
														[]any{
															alSym("let"),
															[]any{
																[]any{
																	alSym("bp"),
																	alSym("ptr"),
																	[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("+"), alSym("m"), 24}, alSym("u")}},
																},
															},
															[]any{alSym("store"), alSym("i8"), alSym("bp"), 0, []any{alSym("trunc"), alSym("i8"), 1}},
															[]any{alSym("store"), alSym("i64"), alSym("bp"), 1, []any{alSym("sar"), alSym("pkw"), 3}},
															[]any{alSym("store"), alSym("i64"), alSym("ep"), 8, []any{alSym("+"), alSym("u"), 9}},
															[]any{alSym("set!"), alSym("kdone"), 1},
														},
													},
												},
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym("=="), alSym("kdone"), 0},
											[]any{alSym("call-void"), "rt_w2p_enc_val", alSym("est"), alSym("pk"), alSym("depth")},
										},
										[]any{
											alSym("let*"),
											[]any{
												[]any{alSym("ep"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("est")}},
												[]any{alSym("m"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("ep"), 0}},
												[]any{alSym("vdone"), alSym("i64"), 0},
											},
											[]any{alSym("if"), []any{alSym("=="), alSym("m"), 0}, []any{alSym("ret")}},
											[]any{
												alSym("if"),
												alSym("sb_fast"),
												[]any{
													alSym("let"),
													[]any{
														[]any{alSym("pvw"), alSym("i64"), []any{alSym("val->i64"), alSym("pv")}},
														[]any{alSym("u"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("ep"), 8}},
														[]any{alSym("cap"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("ep"), 16}},
													},
													[]any{
														alSym("if"),
														[]any{
															alSym("and"),
															[]any{alSym("=="), []any{alSym("and"), alSym("pvw"), 7}, 0},
															[]any{alSym("u<="), []any{alSym("+"), alSym("u"), 9}, alSym("cap")},
														},
														[]any{
															alSym("let"),
															[]any{
																[]any{
																	alSym("bp"),
																	alSym("ptr"),
																	[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("+"), alSym("m"), 24}, alSym("u")}},
																},
															},
															[]any{alSym("store"), alSym("i8"), alSym("bp"), 0, []any{alSym("trunc"), alSym("i8"), 1}},
															[]any{alSym("store"), alSym("i64"), alSym("bp"), 1, []any{alSym("sar"), alSym("pvw"), 3}},
															[]any{alSym("store"), alSym("i64"), alSym("ep"), 8, []any{alSym("+"), alSym("u"), 9}},
															[]any{alSym("set!"), alSym("vdone"), 1},
														},
														[]any{
															alSym("if"),
															[]any{
																alSym("and"),
																[]any{alSym("=="), alSym("pvw"), 7},
																[]any{alSym("u<"), alSym("u"), alSym("cap")},
															},
															[]any{
																alSym("progn"),
																[]any{
																	alSym("store"),
																	alSym("i8"),
																	[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("m"), 24}},
																	alSym("u"),
																	[]any{alSym("trunc"), alSym("i8"), 0},
																},
																[]any{alSym("store"), alSym("i64"), alSym("ep"), 8, []any{alSym("+"), alSym("u"), 1}},
																[]any{alSym("set!"), alSym("vdone"), 1},
															},
															[]any{
																alSym("if"),
																[]any{alSym("=="), []any{alSym("and"), alSym("pvw"), 7}, 2},
																[]any{
																	alSym("let*"),
																	[]any{
																		[]any{alSym("so"), alSym("i64"), []any{alSym("-"), alSym("pvw"), 2}},
																		[]any{
																			alSym("sl"),
																			alSym("i64"),
																			[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("so")}, 8},
																		},
																	},
																	[]any{
																		alSym("if"),
																		[]any{
																			alSym("and"),
																			[]any{alSym("u<="), alSym("sl"), 56},
																			[]any{
																				alSym("u<="),
																				[]any{alSym("+"), []any{alSym("+"), alSym("u"), 13}, alSym("sl")},
																				alSym("cap"),
																			},
																		},
																		[]any{
																			alSym("let"),
																			[]any{
																				[]any{
																					alSym("bp"),
																					alSym("i64"),
																					[]any{alSym("+"), []any{alSym("+"), alSym("m"), 24}, alSym("u")},
																				},
																			},
																			[]any{
																				alSym("store"),
																				alSym("i8"),
																				[]any{alSym("i64->ptr"), alSym("bp")},
																				0,
																				[]any{alSym("trunc"), alSym("i8"), 3},
																			},
																			[]any{
																				alSym("store"),
																				alSym("i32"),
																				[]any{alSym("i64->ptr"), alSym("bp")},
																				1,
																				[]any{alSym("trunc"), alSym("i32"), alSym("sl")},
																			},
																			[]any{
																				alSym("let"),
																				[]any{
																					[]any{alSym("dp"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("+"), alSym("bp"), 5}}},
																					[]any{alSym("sp"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("+"), alSym("so"), 16}}},
																					[]any{alSym("k"), alSym("i64"), 0},
																				},
																				[]any{
																					alSym("while"),
																					[]any{alSym("<"), alSym("k"), alSym("sl")},
																					[]any{
																						alSym("store"),
																						alSym("i64"),
																						alSym("dp"),
																						alSym("k"),
																						[]any{alSym("load"), alSym("i64"), alSym("sp"), alSym("k")},
																					},
																					[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 8}},
																				},
																			},
																			[]any{
																				alSym("store"),
																				alSym("i64"),
																				alSym("ep"),
																				8,
																				[]any{alSym("+"), []any{alSym("+"), alSym("u"), 5}, alSym("sl")},
																			},
																			[]any{alSym("set!"), alSym("vdone"), 1},
																		},
																	},
																},
																[]any{
																	alSym("if"),
																	[]any{alSym("=="), []any{alSym("and"), alSym("pvw"), 7}, 3},
																	[]any{
																		alSym("let*"),
																		[]any{
																			[]any{
																				alSym("ns"),
																				alSym("val"),
																				[]any{
																					alSym("load"),
																					alSym("val"),
																					[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("pvw"), 3}},
																					8,
																				},
																			},
																			[]any{alSym("no"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("ns")}, 2}},
																			[]any{
																				alSym("nl"),
																				alSym("i64"),
																				[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("no")}, 8},
																			},
																		},
																		[]any{
																			alSym("if"),
																			[]any{
																				alSym("and"),
																				[]any{alSym("u<="), alSym("nl"), 56},
																				[]any{
																					alSym("u<="),
																					[]any{alSym("+"), []any{alSym("+"), alSym("u"), 13}, alSym("nl")},
																					alSym("cap"),
																				},
																			},
																			[]any{
																				alSym("let"),
																				[]any{
																					[]any{
																						alSym("bp"),
																						alSym("i64"),
																						[]any{alSym("+"), []any{alSym("+"), alSym("m"), 24}, alSym("u")},
																					},
																				},
																				[]any{
																					alSym("store"),
																					alSym("i8"),
																					[]any{alSym("i64->ptr"), alSym("bp")},
																					0,
																					[]any{alSym("trunc"), alSym("i8"), 4},
																				},
																				[]any{
																					alSym("store"),
																					alSym("i32"),
																					[]any{alSym("i64->ptr"), alSym("bp")},
																					1,
																					[]any{alSym("trunc"), alSym("i32"), alSym("nl")},
																				},
																				[]any{
																					alSym("let"),
																					[]any{
																						[]any{alSym("dp"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("+"), alSym("bp"), 5}}},
																						[]any{alSym("sp"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("+"), alSym("no"), 16}}},
																						[]any{alSym("k"), alSym("i64"), 0},
																					},
																					[]any{
																						alSym("while"),
																						[]any{alSym("<"), alSym("k"), alSym("nl")},
																						[]any{
																							alSym("store"),
																							alSym("i64"),
																							alSym("dp"),
																							alSym("k"),
																							[]any{alSym("load"), alSym("i64"), alSym("sp"), alSym("k")},
																						},
																						[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 8}},
																					},
																				},
																				[]any{
																					alSym("store"),
																					alSym("i64"),
																					alSym("ep"),
																					8,
																					[]any{alSym("+"), []any{alSym("+"), alSym("u"), 5}, alSym("nl")},
																				},
																				[]any{alSym("set!"), alSym("vdone"), 1},
																			},
																		},
																	},
																},
															},
														},
													},
												},
											},
											[]any{
												alSym("if"),
												[]any{alSym("=="), alSym("vdone"), 0},
												[]any{
													alSym("progn"),
													[]any{alSym("call-void"), "rt_w2p_enc_val", alSym("est"), alSym("pv"), alSym("depth")},
													[]any{
														alSym("if"),
														[]any{
															alSym("=="),
															[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("est")}, 0},
															0,
														},
														[]any{alSym("ret")},
													},
												},
											},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("=="), []any{alSym("and"), alSym("ew"), 7}, 5},
										[]any{
											alSym("progn"),
											[]any{alSym("call-void"), "rt_w2p_enc_hnode", alSym("est"), alSym("el"), alSym("depth")},
											[]any{
												alSym("if"),
												[]any{
													alSym("=="),
													[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("est")}, 0},
													0,
												},
												[]any{alSym("ret")},
											},
										},
									},
								},
							},
							[]any{alSym("set!"), alSym("off"), []any{alSym("+"), alSym("off"), 8}},
						},
					},
				},
			},
		},
	}
}

// Piece 1 of rt_w2p_enc_val: outer let* head, fixnum/nil/t/cons/sym/str branches.
// local
func xaAirRtW2pEncValPiece1() any {
	return []any{
		alSym("let*"),
		[]any{
			[]any{alSym("w"), alSym("i64"), []any{alSym("val->i64"), alSym("v")}},
			[]any{alSym("tg"), alSym("i64"), []any{alSym("and"), alSym("w"), 7}},
		},
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("tg"), 0},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("ep"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("est")}},
					[]any{alSym("m"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("ep"), 0}},
					[]any{alSym("u"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("ep"), 8}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("u<="),
						[]any{alSym("+"), alSym("u"), 9},
						[]any{alSym("load"), alSym("i64"), alSym("ep"), 16},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("bp"),
								alSym("ptr"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("+"), alSym("m"), 24}, alSym("u")}},
							},
						},
						[]any{alSym("store"), alSym("i8"), alSym("bp"), 0, []any{alSym("trunc"), alSym("i8"), 1}},
						[]any{alSym("store"), alSym("i64"), alSym("bp"), 1, []any{alSym("sar"), alSym("w"), 3}},
						[]any{alSym("store"), alSym("i64"), alSym("ep"), 8, []any{alSym("+"), alSym("u"), 9}},
						[]any{alSym("ret")},
					},
				},
				[]any{alSym("call-void"), "rt_w2p_enc_u8", alSym("est"), 1},
				[]any{alSym("call-void"), "rt_w2p_enc_u64", alSym("est"), []any{alSym("sar"), alSym("w"), 3}},
				[]any{alSym("ret")},
			},
		},
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("w"), 7},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("ep"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("est")}},
					[]any{alSym("m"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("ep"), 0}},
					[]any{alSym("u"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("ep"), 8}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("u<"), alSym("u"), []any{alSym("load"), alSym("i64"), alSym("ep"), 16}},
					[]any{
						alSym("progn"),
						[]any{
							alSym("store"),
							alSym("i8"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("m"), 24}},
							alSym("u"),
							[]any{alSym("trunc"), alSym("i8"), 0},
						},
						[]any{alSym("store"), alSym("i64"), alSym("ep"), 8, []any{alSym("+"), alSym("u"), 1}},
						[]any{alSym("ret")},
					},
				},
				[]any{alSym("call-void"), "rt_w2p_enc_u8", alSym("est"), 0},
				[]any{alSym("ret")},
			},
		},
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("tg"), 1},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("cur"), alSym("val"), alSym("v")},
					[]any{
						alSym("sb_fast"),
						alSym("b1"),
						[]any{
							alSym("and"),
							[]any{alSym("!="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
							[]any{alSym("<"), alSym("depth"), 256},
						},
					},
				},
				[]any{
					alSym("while"),
					[]any{alSym("=="), []any{alSym("and"), []any{alSym("val->i64"), alSym("cur")}, 7}, 1},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("cp"),
								alSym("ptr"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("cur")}, 1}},
							},
							[]any{alSym("hd"), alSym("val"), []any{alSym("load"), alSym("val"), alSym("cp"), 8}},
							[]any{alSym("tl"), alSym("val"), []any{alSym("load"), alSym("val"), alSym("cp"), 16}},
							[]any{alSym("hw"), alSym("i64"), []any{alSym("val->i64"), alSym("hd")}},
							[]any{alSym("htg"), alSym("i64"), []any{alSym("and"), alSym("hw"), 7}},
							[]any{alSym("ep"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("est")}},
							[]any{alSym("m"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("ep"), 0}},
							[]any{alSym("u"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("ep"), 8}},
							[]any{alSym("cap"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("ep"), 16}},
							[]any{alSym("done"), alSym("i64"), 0},
						},
						[]any{alSym("if"), []any{alSym("=="), alSym("m"), 0}, []any{alSym("ret")}},
						[]any{
							alSym("if"),
							alSym("sb_fast"),
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym("=="), alSym("htg"), 0},
									[]any{alSym("u<="), []any{alSym("+"), alSym("u"), 10}, alSym("cap")},
								},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("bp"),
											alSym("ptr"),
											[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("+"), alSym("m"), 24}, alSym("u")}},
										},
									},
									[]any{alSym("store"), alSym("i8"), alSym("bp"), 0, []any{alSym("trunc"), alSym("i8"), 5}},
									[]any{alSym("store"), alSym("i8"), alSym("bp"), 1, []any{alSym("trunc"), alSym("i8"), 1}},
									[]any{alSym("store"), alSym("i64"), alSym("bp"), 2, []any{alSym("sar"), alSym("hw"), 3}},
									[]any{alSym("store"), alSym("i64"), alSym("ep"), 8, []any{alSym("+"), alSym("u"), 10}},
									[]any{alSym("set!"), alSym("done"), 1},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{alSym("=="), alSym("hw"), 7},
										[]any{alSym("u<="), []any{alSym("+"), alSym("u"), 2}, alSym("cap")},
									},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("bp"),
												alSym("ptr"),
												[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("+"), alSym("m"), 24}, alSym("u")}},
											},
										},
										[]any{alSym("store"), alSym("i8"), alSym("bp"), 0, []any{alSym("trunc"), alSym("i8"), 5}},
										[]any{alSym("store"), alSym("i8"), alSym("bp"), 1, []any{alSym("trunc"), alSym("i8"), 0}},
										[]any{alSym("store"), alSym("i64"), alSym("ep"), 8, []any{alSym("+"), alSym("u"), 2}},
										[]any{alSym("set!"), alSym("done"), 1},
									},
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("htg"), 3},
										[]any{
											alSym("let*"),
											[]any{
												[]any{
													alSym("ns"),
													alSym("val"),
													[]any{
														alSym("load"),
														alSym("val"),
														[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("hw"), 3}},
														8,
													},
												},
												[]any{alSym("no"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("ns")}, 2}},
												[]any{
													alSym("nl"),
													alSym("i64"),
													[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("no")}, 8},
												},
											},
											[]any{
												alSym("if"),
												[]any{
													alSym("and"),
													[]any{alSym("u<="), alSym("nl"), 56},
													[]any{
														alSym("u<="),
														[]any{alSym("+"), []any{alSym("+"), alSym("u"), 14}, alSym("nl")},
														alSym("cap"),
													},
												},
												[]any{
													alSym("let"),
													[]any{
														[]any{
															alSym("bp"),
															alSym("i64"),
															[]any{alSym("+"), []any{alSym("+"), alSym("m"), 24}, alSym("u")},
														},
													},
													[]any{
														alSym("store"),
														alSym("i8"),
														[]any{alSym("i64->ptr"), alSym("bp")},
														0,
														[]any{alSym("trunc"), alSym("i8"), 5},
													},
													[]any{
														alSym("store"),
														alSym("i8"),
														[]any{alSym("i64->ptr"), alSym("bp")},
														1,
														[]any{alSym("trunc"), alSym("i8"), 4},
													},
													[]any{
														alSym("store"),
														alSym("i32"),
														[]any{alSym("i64->ptr"), alSym("bp")},
														2,
														[]any{alSym("trunc"), alSym("i32"), alSym("nl")},
													},
													[]any{
														alSym("let"),
														[]any{
															[]any{alSym("dp"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("+"), alSym("bp"), 6}}},
															[]any{alSym("sp"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("+"), alSym("no"), 16}}},
															[]any{alSym("k"), alSym("i64"), 0},
														},
														[]any{
															alSym("while"),
															[]any{alSym("<"), alSym("k"), alSym("nl")},
															[]any{
																alSym("store"),
																alSym("i64"),
																alSym("dp"),
																alSym("k"),
																[]any{alSym("load"), alSym("i64"), alSym("sp"), alSym("k")},
															},
															[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 8}},
														},
													},
													[]any{
														alSym("store"),
														alSym("i64"),
														alSym("ep"),
														8,
														[]any{alSym("+"), []any{alSym("+"), alSym("u"), 6}, alSym("nl")},
													},
													[]any{alSym("set!"), alSym("done"), 1},
												},
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym("=="), alSym("htg"), 2},
											[]any{
												alSym("let*"),
												[]any{
													[]any{alSym("so"), alSym("i64"), []any{alSym("-"), alSym("hw"), 2}},
													[]any{
														alSym("sl"),
														alSym("i64"),
														[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("so")}, 8},
													},
												},
												[]any{
													alSym("if"),
													[]any{
														alSym("and"),
														[]any{alSym("u<="), alSym("sl"), 56},
														[]any{
															alSym("u<="),
															[]any{alSym("+"), []any{alSym("+"), alSym("u"), 14}, alSym("sl")},
															alSym("cap"),
														},
													},
													[]any{
														alSym("let"),
														[]any{
															[]any{
																alSym("bp"),
																alSym("i64"),
																[]any{alSym("+"), []any{alSym("+"), alSym("m"), 24}, alSym("u")},
															},
														},
														[]any{
															alSym("store"),
															alSym("i8"),
															[]any{alSym("i64->ptr"), alSym("bp")},
															0,
															[]any{alSym("trunc"), alSym("i8"), 5},
														},
														[]any{
															alSym("store"),
															alSym("i8"),
															[]any{alSym("i64->ptr"), alSym("bp")},
															1,
															[]any{alSym("trunc"), alSym("i8"), 3},
														},
														[]any{
															alSym("store"),
															alSym("i32"),
															[]any{alSym("i64->ptr"), alSym("bp")},
															2,
															[]any{alSym("trunc"), alSym("i32"), alSym("sl")},
														},
														[]any{
															alSym("let"),
															[]any{
																[]any{alSym("dp"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("+"), alSym("bp"), 6}}},
																[]any{alSym("sp"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("+"), alSym("so"), 16}}},
																[]any{alSym("k"), alSym("i64"), 0},
															},
															[]any{
																alSym("while"),
																[]any{alSym("<"), alSym("k"), alSym("sl")},
																[]any{
																	alSym("store"),
																	alSym("i64"),
																	alSym("dp"),
																	alSym("k"),
																	[]any{alSym("load"), alSym("i64"), alSym("sp"), alSym("k")},
																},
																[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 8}},
															},
														},
														[]any{
															alSym("store"),
															alSym("i64"),
															alSym("ep"),
															8,
															[]any{alSym("+"), []any{alSym("+"), alSym("u"), 6}, alSym("sl")},
														},
														[]any{alSym("set!"), alSym("done"), 1},
													},
												},
											},
										},
									},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("done"), 0},
							[]any{
								alSym("progn"),
								[]any{
									alSym("if"),
									[]any{alSym("u<"), alSym("u"), alSym("cap")},
									[]any{
										alSym("progn"),
										[]any{
											alSym("store"),
											alSym("i8"),
											[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("m"), 24}},
											alSym("u"),
											[]any{alSym("trunc"), alSym("i8"), 5},
										},
										[]any{alSym("store"), alSym("i64"), alSym("ep"), 8, []any{alSym("+"), alSym("u"), 1}},
									},
									[]any{
										alSym("progn"),
										[]any{alSym("call-void"), "rt_w2p_enc_u8", alSym("est"), 5},
										[]any{
											alSym("if"),
											[]any{
												alSym("=="),
												[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("est")}, 0},
												0,
											},
											[]any{alSym("ret")},
										},
									},
								},
								[]any{
									alSym("call-void"),
									"rt_w2p_enc_val",
									alSym("est"),
									alSym("hd"),
									[]any{alSym("+"), alSym("depth"), 1},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("=="),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("est")}, 0},
										0,
									},
									[]any{alSym("ret")},
								},
							},
						},
						[]any{alSym("set!"), alSym("cur"), alSym("tl")},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("cw"), alSym("i64"), []any{alSym("val->i64"), alSym("cur")}},
						[]any{alSym("ep"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("est")}},
						[]any{alSym("m"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("ep"), 0}},
						[]any{alSym("u"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("ep"), 8}},
					},
					[]any{alSym("if"), []any{alSym("=="), alSym("m"), 0}, []any{alSym("ret")}},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							alSym("sb_fast"),
							[]any{alSym("=="), alSym("cw"), 7},
							[]any{alSym("u<"), alSym("u"), []any{alSym("load"), alSym("i64"), alSym("ep"), 16}},
						},
						[]any{
							alSym("progn"),
							[]any{
								alSym("store"),
								alSym("i8"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("m"), 24}},
								alSym("u"),
								[]any{alSym("trunc"), alSym("i8"), 0},
							},
							[]any{alSym("store"), alSym("i64"), alSym("ep"), 8, []any{alSym("+"), alSym("u"), 1}},
							[]any{alSym("ret")},
						},
					},
				},
				[]any{
					alSym("call-void"),
					"rt_w2p_enc_val",
					alSym("est"),
					alSym("cur"),
					[]any{alSym("+"), alSym("depth"), 1},
				},
				[]any{alSym("ret")},
			},
		},
	}
}

// Piece 2 of rt_w2p_enc_val: f64 and keyword/special immediate branches.
// local
func xaAirRtW2pEncValPiece2() any {
	return []any{
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("tg"), 3},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("ns"),
						alSym("val"),
						[]any{
							alSym("load"),
							alSym("val"),
							[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("w"), 3}},
							8,
						},
					},
					[]any{alSym("no"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("ns")}, 2}},
					[]any{
						alSym("nl"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("no")}, 8},
					},
					[]any{alSym("ep"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("est")}},
					[]any{alSym("m"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("ep"), 0}},
					[]any{alSym("u"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("ep"), 8}},
					[]any{alSym("need"), alSym("i64"), []any{alSym("+"), 5, alSym("nl")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("=="), alSym("m"), 0},
						[]any{
							alSym("u>"),
							[]any{alSym("+"), alSym("u"), alSym("need")},
							[]any{alSym("load"), alSym("i64"), alSym("ep"), 16},
						},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_w2p_enc_reserve", alSym("est"), alSym("need")},
						[]any{
							alSym("set!"),
							alSym("m"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("est")}, 0},
						},
						[]any{alSym("if"), []any{alSym("=="), alSym("m"), 0}, []any{alSym("ret")}},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("bp"),
							alSym("i64"),
							[]any{alSym("+"), []any{alSym("+"), alSym("m"), 24}, alSym("u")},
						},
						[]any{
							alSym("cap2"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("est")}, 16},
						},
					},
					[]any{
						alSym("store"),
						alSym("i8"),
						[]any{alSym("i64->ptr"), alSym("bp")},
						0,
						[]any{alSym("trunc"), alSym("i8"), 4},
					},
					[]any{
						alSym("store"),
						alSym("i32"),
						[]any{alSym("i64->ptr"), alSym("bp")},
						1,
						[]any{alSym("trunc"), alSym("i32"), alSym("nl")},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym("<"), alSym("nl"), 64},
							[]any{
								alSym("u<="),
								[]any{alSym("+"), []any{alSym("+"), alSym("u"), alSym("need")}, 8},
								alSym("cap2"),
							},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{alSym("dp"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("+"), alSym("bp"), 5}}},
								[]any{alSym("sp"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("+"), alSym("no"), 16}}},
								[]any{alSym("k"), alSym("i64"), 0},
							},
							[]any{
								alSym("while"),
								[]any{alSym("<"), alSym("k"), alSym("nl")},
								[]any{
									alSym("store"),
									alSym("i64"),
									alSym("dp"),
									alSym("k"),
									[]any{alSym("load"), alSym("i64"), alSym("sp"), alSym("k")},
								},
								[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 8}},
							},
						},
						[]any{
							alSym("memcpy"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("bp"), 5}},
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("no"), 16}},
							alSym("nl"),
						},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), alSym("est")},
						8,
						[]any{alSym("+"), alSym("u"), alSym("need")},
					},
					[]any{alSym("ret")},
				},
			},
		},
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("tg"), 2},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("obj"), alSym("i64"), []any{alSym("-"), alSym("w"), 2}},
					[]any{
						alSym("slen"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("obj")}, 8},
					},
					[]any{alSym("ep"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("est")}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("=="), []any{alSym("load"), alSym("i64"), alSym("ep"), 24}, 0},
						[]any{alSym("u>="), alSym("slen"), 4096},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_w2p_enc_str", alSym("est"), alSym("v")},
						[]any{alSym("ret")},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("m"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("ep"), 0}},
						[]any{alSym("u"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("ep"), 8}},
						[]any{alSym("need"), alSym("i64"), []any{alSym("+"), 5, alSym("slen")}},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("=="), alSym("m"), 0},
							[]any{
								alSym("u>"),
								[]any{alSym("+"), alSym("u"), alSym("need")},
								[]any{alSym("load"), alSym("i64"), alSym("ep"), 16},
							},
						},
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_w2p_enc_reserve", alSym("est"), alSym("need")},
							[]any{
								alSym("set!"),
								alSym("m"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("est")}, 0},
							},
							[]any{alSym("if"), []any{alSym("=="), alSym("m"), 0}, []any{alSym("ret")}},
						},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("bp"),
								alSym("i64"),
								[]any{alSym("+"), []any{alSym("+"), alSym("m"), 24}, alSym("u")},
							},
							[]any{
								alSym("src"),
								alSym("i64"),
								[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("v")}, 2}, 16},
							},
							[]any{
								alSym("cap2"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("est")}, 16},
							},
						},
						[]any{
							alSym("store"),
							alSym("i8"),
							[]any{alSym("i64->ptr"), alSym("bp")},
							0,
							[]any{alSym("trunc"), alSym("i8"), 3},
						},
						[]any{
							alSym("store"),
							alSym("i32"),
							[]any{alSym("i64->ptr"), alSym("bp")},
							1,
							[]any{alSym("trunc"), alSym("i32"), alSym("slen")},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("<"), alSym("slen"), 64},
								[]any{
									alSym("u<="),
									[]any{alSym("+"), []any{alSym("+"), alSym("u"), alSym("need")}, 8},
									alSym("cap2"),
								},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{alSym("dp"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("+"), alSym("bp"), 5}}},
									[]any{alSym("sp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("src")}},
									[]any{alSym("k"), alSym("i64"), 0},
								},
								[]any{
									alSym("while"),
									[]any{alSym("<"), alSym("k"), alSym("slen")},
									[]any{
										alSym("store"),
										alSym("i64"),
										alSym("dp"),
										alSym("k"),
										[]any{alSym("load"), alSym("i64"), alSym("sp"), alSym("k")},
									},
									[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 8}},
								},
							},
							[]any{
								alSym("memcpy"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("bp"), 5}},
								[]any{alSym("i64->ptr"), alSym("src")},
								alSym("slen"),
							},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), alSym("est")},
							8,
							[]any{alSym("+"), alSym("u"), alSym("need")},
						},
						[]any{alSym("ret")},
					},
				},
			},
		},
	}
}

// Piece 3 of rt_w2p_enc_val: heap tag-5 subtag dispatch (first half).
// local
func xaAirRtW2pEncValPiece3() any {
	return []any{
		alSym("let*"),
		[]any{
			[]any{
				alSym("hdr"),
				alSym("i64"),
				[]any{
					alSym("load"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("w"), 5}},
					0,
				},
			},
			[]any{alSym("sub"), alSym("i64"), []any{alSym("and"), alSym("hdr"), 248}},
		},
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("sub"), 104},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("n"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("w"), 5}},
							8,
						},
					},
					[]any{alSym("ep"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("est")}},
					[]any{alSym("m"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("ep"), 0}},
					[]any{alSym("u"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("ep"), 8}},
					[]any{
						alSym("sb_fast"),
						alSym("b1"),
						[]any{
							alSym("and"),
							[]any{alSym("!="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
							[]any{alSym("<"), alSym("depth"), 256},
						},
					},
					[]any{alSym("i"), alSym("i64"), 0},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("u<="),
						[]any{alSym("+"), alSym("u"), 5},
						[]any{alSym("load"), alSym("i64"), alSym("ep"), 16},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("bp"),
								alSym("ptr"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("+"), alSym("m"), 24}, alSym("u")}},
							},
						},
						[]any{alSym("store"), alSym("i8"), alSym("bp"), 0, []any{alSym("trunc"), alSym("i8"), 6}},
						[]any{
							alSym("store"),
							alSym("i32"),
							alSym("bp"),
							1,
							[]any{alSym("trunc"), alSym("i32"), alSym("n")},
						},
						[]any{alSym("store"), alSym("i64"), alSym("ep"), 8, []any{alSym("+"), alSym("u"), 5}},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_w2p_enc_u8", alSym("est"), 6},
						[]any{alSym("call-void"), "rt_w2p_enc_u32", alSym("est"), alSym("n")},
						[]any{
							alSym("if"),
							[]any{
								alSym("=="),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("est")}, 0},
								0,
							},
							[]any{alSym("ret")},
						},
					},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("i"), alSym("n")},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("el"),
								alSym("val"),
								[]any{
									alSym("loadx"),
									alSym("val"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("v")}, 5}},
									alSym("i"),
									8,
									16,
								},
							},
							[]any{alSym("ew"), alSym("i64"), []any{alSym("val->i64"), alSym("el")}},
							[]any{alSym("etg"), alSym("i64"), []any{alSym("and"), alSym("ew"), 7}},
							[]any{alSym("ep2"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("est")}},
							[]any{alSym("m2"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("ep2"), 0}},
							[]any{alSym("u2"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("ep2"), 8}},
							[]any{alSym("cap2"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("ep2"), 16}},
							[]any{alSym("done"), alSym("i64"), 0},
						},
						[]any{alSym("if"), []any{alSym("=="), alSym("m2"), 0}, []any{alSym("ret")}},
						[]any{
							alSym("if"),
							alSym("sb_fast"),
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym("=="), alSym("etg"), 0},
									[]any{alSym("u<="), []any{alSym("+"), alSym("u2"), 9}, alSym("cap2")},
								},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("bp2"),
											alSym("ptr"),
											[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("+"), alSym("m2"), 24}, alSym("u2")}},
										},
									},
									[]any{alSym("store"), alSym("i8"), alSym("bp2"), 0, []any{alSym("trunc"), alSym("i8"), 1}},
									[]any{alSym("store"), alSym("i64"), alSym("bp2"), 1, []any{alSym("sar"), alSym("ew"), 3}},
									[]any{alSym("store"), alSym("i64"), alSym("ep2"), 8, []any{alSym("+"), alSym("u2"), 9}},
									[]any{alSym("set!"), alSym("done"), 1},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{alSym("=="), alSym("ew"), 7},
										[]any{alSym("u<"), alSym("u2"), alSym("cap2")},
									},
									[]any{
										alSym("progn"),
										[]any{
											alSym("store"),
											alSym("i8"),
											[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("m2"), 24}},
											alSym("u2"),
											[]any{alSym("trunc"), alSym("i8"), 0},
										},
										[]any{alSym("store"), alSym("i64"), alSym("ep2"), 8, []any{alSym("+"), alSym("u2"), 1}},
										[]any{alSym("set!"), alSym("done"), 1},
									},
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("etg"), 3},
										[]any{
											alSym("let*"),
											[]any{
												[]any{
													alSym("ns"),
													alSym("val"),
													[]any{
														alSym("load"),
														alSym("val"),
														[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("ew"), 3}},
														8,
													},
												},
												[]any{alSym("no"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("ns")}, 2}},
												[]any{
													alSym("nl"),
													alSym("i64"),
													[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("no")}, 8},
												},
											},
											[]any{
												alSym("if"),
												[]any{
													alSym("and"),
													[]any{alSym("u<="), alSym("nl"), 56},
													[]any{
														alSym("u<="),
														[]any{alSym("+"), []any{alSym("+"), alSym("u2"), 13}, alSym("nl")},
														alSym("cap2"),
													},
												},
												[]any{
													alSym("let"),
													[]any{
														[]any{
															alSym("bp2"),
															alSym("i64"),
															[]any{alSym("+"), []any{alSym("+"), alSym("m2"), 24}, alSym("u2")},
														},
													},
													[]any{
														alSym("store"),
														alSym("i8"),
														[]any{alSym("i64->ptr"), alSym("bp2")},
														0,
														[]any{alSym("trunc"), alSym("i8"), 4},
													},
													[]any{
														alSym("store"),
														alSym("i32"),
														[]any{alSym("i64->ptr"), alSym("bp2")},
														1,
														[]any{alSym("trunc"), alSym("i32"), alSym("nl")},
													},
													[]any{
														alSym("let"),
														[]any{
															[]any{alSym("dp"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("+"), alSym("bp2"), 5}}},
															[]any{alSym("sp"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("+"), alSym("no"), 16}}},
															[]any{alSym("k"), alSym("i64"), 0},
														},
														[]any{
															alSym("while"),
															[]any{alSym("<"), alSym("k"), alSym("nl")},
															[]any{
																alSym("store"),
																alSym("i64"),
																alSym("dp"),
																alSym("k"),
																[]any{alSym("load"), alSym("i64"), alSym("sp"), alSym("k")},
															},
															[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 8}},
														},
													},
													[]any{
														alSym("store"),
														alSym("i64"),
														alSym("ep2"),
														8,
														[]any{alSym("+"), []any{alSym("+"), alSym("u2"), 5}, alSym("nl")},
													},
													[]any{alSym("set!"), alSym("done"), 1},
												},
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym("=="), alSym("etg"), 2},
											[]any{
												alSym("let*"),
												[]any{
													[]any{alSym("so"), alSym("i64"), []any{alSym("-"), alSym("ew"), 2}},
													[]any{
														alSym("sl"),
														alSym("i64"),
														[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("so")}, 8},
													},
												},
												[]any{
													alSym("if"),
													[]any{
														alSym("and"),
														[]any{alSym("u<="), alSym("sl"), 56},
														[]any{
															alSym("u<="),
															[]any{alSym("+"), []any{alSym("+"), alSym("u2"), 13}, alSym("sl")},
															alSym("cap2"),
														},
													},
													[]any{
														alSym("let"),
														[]any{
															[]any{
																alSym("bp2"),
																alSym("i64"),
																[]any{alSym("+"), []any{alSym("+"), alSym("m2"), 24}, alSym("u2")},
															},
														},
														[]any{
															alSym("store"),
															alSym("i8"),
															[]any{alSym("i64->ptr"), alSym("bp2")},
															0,
															[]any{alSym("trunc"), alSym("i8"), 3},
														},
														[]any{
															alSym("store"),
															alSym("i32"),
															[]any{alSym("i64->ptr"), alSym("bp2")},
															1,
															[]any{alSym("trunc"), alSym("i32"), alSym("sl")},
														},
														[]any{
															alSym("let"),
															[]any{
																[]any{alSym("dp"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("+"), alSym("bp2"), 5}}},
																[]any{alSym("sp"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("+"), alSym("so"), 16}}},
																[]any{alSym("k"), alSym("i64"), 0},
															},
															[]any{
																alSym("while"),
																[]any{alSym("<"), alSym("k"), alSym("sl")},
																[]any{
																	alSym("store"),
																	alSym("i64"),
																	alSym("dp"),
																	alSym("k"),
																	[]any{alSym("load"), alSym("i64"), alSym("sp"), alSym("k")},
																},
																[]any{alSym("set!"), alSym("k"), []any{alSym("+"), alSym("k"), 8}},
															},
														},
														[]any{
															alSym("store"),
															alSym("i64"),
															alSym("ep2"),
															8,
															[]any{alSym("+"), []any{alSym("+"), alSym("u2"), 5}, alSym("sl")},
														},
														[]any{alSym("set!"), alSym("done"), 1},
													},
												},
											},
										},
									},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("done"), 0},
							[]any{
								alSym("progn"),
								[]any{
									alSym("call-void"),
									"rt_w2p_enc_val",
									alSym("est"),
									alSym("el"),
									[]any{alSym("+"), alSym("depth"), 1},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("=="),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("est")}, 0},
										0,
									},
									[]any{alSym("ret")},
								},
							},
						},
					},
					[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
				},
				[]any{alSym("ret")},
			},
		},
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("sub"), 168},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("cnt"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("w"), 5}},
							8,
						},
					},
					[]any{
						alSym("root"),
						alSym("val"),
						[]any{
							alSym("load"),
							alSym("val"),
							[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("w"), 5}},
							16,
						},
					},
					[]any{alSym("ep"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("est")}},
					[]any{alSym("m"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("ep"), 0}},
					[]any{alSym("u"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("ep"), 8}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("u<="),
						[]any{alSym("+"), alSym("u"), 5},
						[]any{alSym("load"), alSym("i64"), alSym("ep"), 16},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("bp"),
								alSym("ptr"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("+"), alSym("m"), 24}, alSym("u")}},
							},
						},
						[]any{alSym("store"), alSym("i8"), alSym("bp"), 0, []any{alSym("trunc"), alSym("i8"), 7}},
						[]any{
							alSym("store"),
							alSym("i32"),
							alSym("bp"),
							1,
							[]any{alSym("trunc"), alSym("i32"), alSym("cnt")},
						},
						[]any{alSym("store"), alSym("i64"), alSym("ep"), 8, []any{alSym("+"), alSym("u"), 5}},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_w2p_enc_u8", alSym("est"), 7},
						[]any{alSym("call-void"), "rt_w2p_enc_u32", alSym("est"), alSym("cnt")},
						[]any{
							alSym("if"),
							[]any{
								alSym("=="),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("est")}, 0},
								0,
							},
							[]any{alSym("ret")},
						},
					},
				},
				[]any{
					alSym("call-void"),
					"rt_w2p_enc_hnode",
					alSym("est"),
					alSym("root"),
					[]any{alSym("+"), alSym("depth"), 1},
				},
				[]any{alSym("ret")},
			},
		},
	}
}

// Piece 4 of rt_w2p_enc_val: heap tag-5 subtag dispatch (second half).
// local
func xaAirRtW2pEncValPiece4() any {
	return []any{
		[]any{
			alSym("if"),
			[]any{alSym("or"), []any{alSym("=="), alSym("sub"), 72}, []any{alSym("=="), alSym("sub"), 216}},
			[]any{
				alSym("let*"),
				[]any{
					[]any{
						alSym("raw0"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("w"), 5}},
							8,
						},
					},
					[]any{
						alSym("op"),
						alSym("i64"),
						[]any{alSym("if"), []any{alSym("=="), alSym("sub"), 72}, 8, 11},
					},
					[]any{alSym("ep"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("est")}},
					[]any{
						alSym("raw_v"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{
								alSym("and"),
								[]any{alSym("=="), alSym("sub"), 72},
								[]any{alSym("=="), []any{alSym("load"), alSym("i64"), alSym("ep"), 24}, 1},
								[]any{alSym("=="), []any{alSym("shr"), alSym("raw0"), 32}, 0},
							},
							[]any{
								alSym("or"),
								alSym("raw0"),
								[]any{
									alSym("shl"),
									[]any{
										alSym("load-acq"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_node_id"}},
										0,
									},
									32,
								},
							},
							alSym("raw0"),
						},
					},
					[]any{alSym("m"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("ep"), 0}},
					[]any{alSym("u"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("ep"), 8}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("u<="),
						[]any{alSym("+"), alSym("u"), 9},
						[]any{alSym("load"), alSym("i64"), alSym("ep"), 16},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("bp"),
								alSym("ptr"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("+"), alSym("m"), 24}, alSym("u")}},
							},
						},
						[]any{
							alSym("store"),
							alSym("i8"),
							alSym("bp"),
							0,
							[]any{alSym("trunc"), alSym("i8"), alSym("op")},
						},
						[]any{alSym("store"), alSym("i64"), alSym("bp"), 1, alSym("raw_v")},
						[]any{alSym("store"), alSym("i64"), alSym("ep"), 8, []any{alSym("+"), alSym("u"), 9}},
						[]any{alSym("ret")},
					},
				},
				[]any{alSym("call-void"), "rt_w2p_enc_u8", alSym("est"), alSym("op")},
				[]any{alSym("call-void"), "rt_w2p_enc_u64", alSym("est"), alSym("raw_v")},
				[]any{alSym("ret")},
			},
		},
		[]any{
			alSym("if"),
			[]any{alSym("or"), []any{alSym("=="), alSym("sub"), 136}, []any{alSym("=="), alSym("sub"), 56}},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("n"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("w"), 5}},
							8,
						},
					},
				},
				[]any{
					alSym("call-void"),
					"rt_w2p_enc_u8",
					alSym("est"),
					[]any{alSym("if"), []any{alSym("=="), alSym("sub"), 136}, 12, 21},
				},
				[]any{alSym("call-void"), "rt_w2p_enc_u32", alSym("est"), alSym("n")},
				[]any{
					alSym("call-void"),
					"rt_w2p_enc_bytes",
					alSym("est"),
					[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("v")}, 5}, 16},
					[]any{alSym("shl"), alSym("n"), 3},
				},
				[]any{alSym("ret")},
			},
		},
		[]any{
			alSym("if"),
			[]any{alSym("or"), []any{alSym("=="), alSym("sub"), 88}, []any{alSym("=="), alSym("sub"), 184}},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("n"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("w"), 5}},
							8,
						},
					},
				},
				[]any{
					alSym("call-void"),
					"rt_w2p_enc_u8",
					alSym("est"),
					[]any{alSym("if"), []any{alSym("=="), alSym("sub"), 88}, 16, 17},
				},
				[]any{alSym("call-void"), "rt_w2p_enc_u32", alSym("est"), alSym("n")},
				[]any{
					alSym("call-void"),
					"rt_w2p_enc_bytes",
					alSym("est"),
					[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("v")}, 5}, 16},
					[]any{alSym("shl"), alSym("n"), 2},
				},
				[]any{alSym("ret")},
			},
		},
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("sub"), 248},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("n"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("w"), 5}},
							8,
						},
					},
				},
				[]any{alSym("call-void"), "rt_w2p_enc_u8", alSym("est"), 18},
				[]any{alSym("call-void"), "rt_w2p_enc_u32", alSym("est"), alSym("n")},
				[]any{
					alSym("call-void"),
					"rt_w2p_enc_bytes",
					alSym("est"),
					[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("v")}, 5}, 16},
					alSym("n"),
				},
				[]any{alSym("ret")},
			},
		},
		[]any{
			alSym("if"),
			[]any{alSym("or"), []any{alSym("=="), alSym("sub"), 120}, []any{alSym("=="), alSym("sub"), 152}},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("nf"),
						alSym("i64"),
						[]any{alSym("shr"), []any{alSym("-"), []any{alSym("shr"), alSym("hdr"), 8}, 16}, 3},
					},
					[]any{
						alSym("tval"),
						alSym("val"),
						[]any{
							alSym("load"),
							alSym("val"),
							[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("w"), 5}},
							8,
						},
					},
				},
				[]any{
					alSym("call-void"),
					"rt_w2p_enc_u8",
					alSym("est"),
					[]any{alSym("if"), []any{alSym("=="), alSym("sub"), 120}, 13, 14},
				},
				[]any{alSym("call-void"), "rt_w2p_enc_u32", alSym("est"), alSym("nf")},
				[]any{
					alSym("if"),
					[]any{
						alSym("=="),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("est")}, 0},
						0,
					},
					[]any{alSym("ret")},
				},
				[]any{
					alSym("call-void"),
					"rt_w2p_enc_val",
					alSym("est"),
					alSym("tval"),
					[]any{alSym("+"), alSym("depth"), 1},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("=="),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("est")}, 0},
						0,
					},
					[]any{alSym("ret")},
				},
				[]any{
					alSym("call-void"),
					"rt_w2p_enc_bytes",
					alSym("est"),
					[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("v")}, 5}, 16},
					[]any{alSym("shl"), alSym("nf"), 3},
				},
				[]any{alSym("ret")},
			},
		},
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("sub"), 64},
			[]any{
				alSym("progn"),
				[]any{alSym("call-void"), "rt_w2p_enc_abort", alSym("est"), 0},
				[]any{alSym("ret")},
			},
		},
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("sub"), 200},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("op2"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("-"), alSym("w"), 5}}},
					[]any{alSym("bstr"), alSym("val"), []any{alSym("load"), alSym("val"), alSym("op2"), 8}},
					[]any{alSym("off"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("op2"), 16}},
					[]any{alSym("slen"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("op2"), 24}},
				},
				[]any{alSym("call-void"), "rt_w2p_enc_u8", alSym("est"), 15},
				[]any{alSym("call-void"), "rt_w2p_enc_u32", alSym("est"), alSym("slen")},
				[]any{
					alSym("call-void"),
					"rt_w2p_enc_bytes",
					alSym("est"),
					[]any{
						alSym("+"),
						[]any{alSym("+"), []any{alSym("-"), []any{alSym("val->i64"), alSym("bstr")}, 2}, 16},
						alSym("off"),
					},
					alSym("slen"),
				},
				[]any{alSym("ret")},
			},
		},
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("sub"), 176},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("is_rem"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("est")}, 24},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("is_rem"), 1},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_w2p_enc_abort", alSym("est"), 0},
						[]any{alSym("ret")},
					},
				},
				[]any{alSym("call-void"), "rt_w2p_enc_reserve", alSym("est"), 9},
				[]any{
					alSym("if"),
					[]any{
						alSym("=="),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("est")}, 0},
						0,
					},
					[]any{alSym("ret")},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("pend"),
							alSym("i64"),
							[]any{
								alSym("load-acq"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("w"), 5}},
								16,
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym("!="), alSym("pend"), 0},
							[]any{alSym("!="), alSym("pend"), 1},
							[]any{alSym("!="), alSym("pend"), 2},
						},
						[]any{
							alSym("progn"),
							[]any{
								alSym("store-rel"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("pend"), 64}},
								0,
								1,
							},
							[]any{
								alSym("xadd"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("pend"), 56}},
								0,
								1,
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("m_cur"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("est")}, 0},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("m_cur"), 0},
									[]any{
										alSym("store"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), alSym("m_cur")},
										16,
										[]any{
											alSym("or"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("m_cur")}, 16},
											[]any{alSym("shl"), 1, 60},
										},
									},
								},
							},
						},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("fslot"),
								alSym("val"),
								[]any{
									alSym("load"),
									alSym("val"),
									[]any{alSym("i64->ptr"), []any{alSym("-"), alSym("w"), 5}},
									8,
								},
							},
						},
						[]any{alSym("call-void"), "rt_w2p_enc_u8", alSym("est"), 19},
						[]any{alSym("call-void"), "rt_w2p_enc_u64", alSym("est"), alSym("pend")},
						[]any{
							alSym("if"),
							[]any{
								alSym("=="),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("est")}, 0},
								0,
							},
							[]any{alSym("ret")},
						},
						[]any{
							alSym("call-void"),
							"rt_w2p_enc_val",
							alSym("est"),
							alSym("fslot"),
							[]any{alSym("+"), alSym("depth"), 1},
						},
						[]any{alSym("ret")},
					},
				},
			},
		},
	}
}

// Piece 5 of rt_w2p_enc_val: remaining immediate tags and unserializable fallback.
// local
func xaAirRtW2pEncValPiece5() any {
	return []any{
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("tg"), 6},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("op"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("-"), alSym("w"), 6}}},
					[]any{alSym("sign"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("op"), 8}},
					[]any{alSym("nl"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("op"), 16}},
				},
				[]any{alSym("call-void"), "rt_w2p_enc_u8", alSym("est"), 2},
				[]any{alSym("call-void"), "rt_w2p_enc_u64", alSym("est"), alSym("sign")},
				[]any{alSym("call-void"), "rt_w2p_enc_u32", alSym("est"), alSym("nl")},
				[]any{
					alSym("call-void"),
					"rt_w2p_enc_bytes",
					alSym("est"),
					[]any{alSym("+"), []any{alSym("-"), alSym("w"), 6}, 24},
					[]any{alSym("shl"), alSym("nl"), 2},
				},
				[]any{alSym("ret")},
			},
		},
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("tg"), 4},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("is_rem"),
						alSym("i64"),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("est")}, 24},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("=="), alSym("is_rem"), 1},
						[]any{
							alSym("!="),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("est")}, 48},
							0,
						},
					},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_w2p_enc_abort", alSym("est"), 0},
						[]any{alSym("ret")},
					},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("cp"), alSym("ptr"), []any{alSym("i64->ptr"), []any{alSym("-"), alSym("w"), 4}}},
						[]any{alSym("fn_p"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("cp"), 8}},
						[]any{alSym("ar"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("cp"), 16}},
						[]any{alSym("nenv"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("cp"), 24}},
						[]any{alSym("sv"), alSym("val"), []any{alSym("load"), alSym("val"), alSym("cp"), 32}},
						[]any{alSym("i"), alSym("i64"), 0},
					},
					[]any{alSym("call-void"), "rt_w2p_enc_u8", alSym("est"), 20},
					[]any{alSym("call-void"), "rt_w2p_enc_u64", alSym("est"), alSym("fn_p")},
					[]any{alSym("call-void"), "rt_w2p_enc_u64", alSym("est"), alSym("ar")},
					[]any{alSym("call-void"), "rt_w2p_enc_u32", alSym("est"), alSym("nenv")},
					[]any{
						alSym("if"),
						[]any{
							alSym("=="),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("est")}, 0},
							0,
						},
						[]any{alSym("ret")},
					},
					[]any{
						alSym("call-void"),
						"rt_w2p_enc_val",
						alSym("est"),
						alSym("sv"),
						[]any{alSym("+"), alSym("depth"), 1},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("=="),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("est")}, 0},
							0,
						},
						[]any{alSym("ret")},
					},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("i"), alSym("nenv")},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("ev"),
									alSym("val"),
									[]any{
										alSym("loadx"),
										alSym("val"),
										[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("v")}, 4}},
										alSym("i"),
										8,
										40,
									},
								},
							},
							[]any{
								alSym("call-void"),
								"rt_w2p_enc_val",
								alSym("est"),
								alSym("ev"),
								[]any{alSym("+"), alSym("depth"), 1},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("=="),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("est")}, 0},
									0,
								},
								[]any{alSym("ret")},
							},
						},
						[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
					},
					[]any{alSym("ret")},
				},
			},
		},
		[]any{alSym("call-void"), "rt_w2p_enc_abort", alSym("est"), 0},
	}
}

// Rebuilds rt_w2p_enc_val from quoted pieces so every helper stays under the size cap.
// local
func xaAirRtW2pEncValForm() any {
	return xaAirRtW2pConcat(
		[]any{
			[]any{
				alSym("routine"),
				"rt_w2p_enc_val",
				[]any{
					[]any{alSym("est"), alSym("i64")},
					[]any{alSym("v"), alSym("val")},
					[]any{alSym("depth"), alSym("i64")},
				},
				alSym("->"),
				nil,
				[]any{alSym("attrs"), alSym("noguard")},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("tc"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}},
						[]any{alSym("slim"), alSym("i64"), []any{alSym("tc-load"), alSym("stack-limit")}},
					},
					[]any{
						alSym("if"),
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
							alSym("let"),
							[]any{
								[]any{
									alSym("f"),
									alSym("i64"),
									[]any{
										alSym("-"),
										[]any{
											alSym("load"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 328}},
											0,
										},
										1,
									},
								},
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 328}},
								0,
								alSym("f"),
							},
							[]any{
								alSym("if"),
								[]any{alSym("<"), alSym("f"), 0},
								[]any{
									alSym("progn"),
									[]any{alSym("call-void"), "rt_w2p_enc_abort", alSym("est"), 4},
									[]any{alSym("ret")},
								},
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym("!="), alSym("slim"), 0},
							[]any{alSym("u<="), []any{alSym("fp-get")}, alSym("slim")},
						},
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_w2p_enc_abort", alSym("est"), 3},
							[]any{alSym("ret")},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("=="),
						[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("est")}, 0},
						0,
					},
					[]any{alSym("ret")},
				},
				[]any{
					alSym("if"),
					[]any{alSym(">"), alSym("depth"), 256},
					[]any{
						alSym("progn"),
						[]any{alSym("call-void"), "rt_w2p_enc_abort", alSym("est"), 0},
						[]any{alSym("ret")},
					},
				},
			},
			[]any{
				xaAirRtW2pConcat(
					[]any{
						xaAirRtW2pEncValPiece1(),
						xaAirRtW2pEncValPiece2(),
						[]any{
							xaAirRtW2pConcat(
								[]any{
									[]any{alSym("if"), []any{alSym("=="), alSym("tg"), 5}},
									[]any{xaAirRtW2pConcat([]any{xaAirRtW2pEncValPiece3(), xaAirRtW2pEncValPiece4()})},
								},
							),
						},
						xaAirRtW2pEncValPiece5(),
					},
				),
			},
		},
	)
}

// Part 14 of the lock and wire-codec routine bundle assembled by xa-air-rt-w2p-lock-codec-routines: rt_w2p_encode_impl .. rt_w2p_dec_fail (4 routines).
// local
func xaAirRtW2pLockPart14() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w2p_encode_impl",
			[]any{[]any{alSym("v"), alSym("val")}, []any{alSym("is_remote"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64"), alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("if"),
				[]any{
					alSym("!="),
					[]any{alSym("call"), "rt_ext_bytes_prescan_no_host_chk", []any{alSym("val->i64"), alSym("v")}},
					0,
				},
				[]any{alSym("ret"), 0, 1},
			},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("msg"), alSym("i64"), []any{alSym("call"), "rt_w2p_msg_alloc", 0}}},
				[]any{alSym("if"), []any{alSym("=="), alSym("msg"), 0}, []any{alSym("ret"), 0, 2}},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("est"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 56}}},
						[]any{alSym("ep"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("est")}},
					},
					[]any{alSym("store"), alSym("i64"), alSym("ep"), 0, alSym("msg")},
					[]any{alSym("store"), alSym("i64"), alSym("ep"), 8, 0},
					[]any{
						alSym("store"),
						alSym("i64"),
						alSym("ep"),
						16,
						[]any{
							alSym("-"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("msg")}, 8},
							24,
						},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						alSym("ep"),
						24,
						[]any{alSym("and"), alSym("is_remote"), 255},
					},
					[]any{alSym("store"), alSym("i64"), alSym("ep"), 32, 1},
					[]any{alSym("store"), alSym("i64"), alSym("ep"), 40, 0},
					[]any{alSym("store"), alSym("i64"), alSym("ep"), 48, []any{alSym("shr"), alSym("is_remote"), 8}},
					[]any{alSym("call-void"), "rt_w2p_enc_val", alSym("est"), alSym("v"), 0},
					[]any{
						alSym("let*"),
						[]any{
							[]any{alSym("ep2"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("est")}},
							[]any{alSym("fmsg"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("ep2"), 0}},
							[]any{alSym("used"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("ep2"), 8}},
							[]any{alSym("ek"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("ep2"), 40}},
						},
						[]any{alSym("if"), []any{alSym("=="), alSym("fmsg"), 0}, []any{alSym("ret"), 0, alSym("ek")}},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("old_fl"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("fmsg")}, 16},
								},
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), alSym("fmsg")},
								16,
								[]any{
									alSym("or"),
									[]any{alSym("and"), alSym("old_fl"), []any{alSym("shl"), 1, 60}},
									alSym("used"),
								},
							},
							[]any{alSym("ret"), alSym("fmsg"), 0},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_wire_encode_status",
			[]any{[]any{alSym("v"), alSym("val")}, []any{alSym("is_remote"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64"), alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let-mv"),
				[]any{[]any{alSym("fmsg"), alSym("i64")}, []any{alSym("ek"), alSym("i64")}},
				[]any{alSym("call"), "rt_w2p_encode_impl", alSym("v"), alSym("is_remote")},
				[]any{
					alSym("ret"),
					alSym("fmsg"),
					[]any{alSym("if"), []any{alSym("!="), alSym("fmsg"), 0}, 1, 0},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_wire_encode",
			[]any{[]any{alSym("v"), alSym("val")}, []any{alSym("is_remote"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let-mv"),
				[]any{[]any{alSym("fmsg"), alSym("i64")}, []any{alSym("ek"), alSym("i64")}},
				[]any{alSym("call"), "rt_w2p_encode_impl", alSym("v"), alSym("is_remote")},
				[]any{alSym("if"), []any{alSym("!="), alSym("fmsg"), 0}, []any{alSym("ret"), alSym("fmsg")}},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("ek"), 1},
					[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_w2p_eb_escape"}},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("ek"), 2},
						[]any{alSym("call-void"), "rt_gc_oom"},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("ek"), 3},
							[]any{alSym("call-void"), "rt_sb_stack_err"},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("ek"), 4},
								[]any{alSym("call-void"), "rt_sandbox_fuel_err"},
								[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_w2p_msg_unser"}},
							},
						},
					},
				},
				[]any{alSym("ret"), 0},
			},
		},
		[]any{
			alSym("routine"),
			"rt_w2p_dec_fail",
			[]any{[]any{alSym("cst"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("cp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("cst")}}},
				[]any{alSym("store"), alSym("i64"), alSym("cp"), 16, 0},
				[]any{
					alSym("if"),
					[]any{alSym("=="), []any{alSym("load"), alSym("i64"), alSym("cp"), 24}, 0},
					[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_w2p_msg_msg_err"}},
				},
				[]any{alSym("ret"), []any{nil}},
			},
		},
	}
}

// Piece 1 of rt_w2p_dec_val: wire tag fetch and primitive/string/symbol decoders.
// local
func xaAirRtW2pDecValPiece1() any {
	return []any{
		alSym("let"),
		[]any{
			[]any{
				alSym("op"),
				alSym("i64"),
				[]any{
					alSym("zext"),
					alSym("i64"),
					[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("cur")}, 0},
				},
			},
		},
		[]any{alSym("set!"), alSym("cur"), []any{alSym("+"), alSym("cur"), 1}},
		[]any{alSym("store"), alSym("i64"), alSym("cp"), 0, alSym("cur")},
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("op"), 1},
			[]any{
				alSym("progn"),
				[]any{
					alSym("if"),
					[]any{alSym("u>"), []any{alSym("+"), alSym("cur"), 8}, alSym("end")},
					[]any{alSym("ret"), []any{alSym("call"), "rt_w2p_dec_fail", alSym("cst")}},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("xv"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 0},
						},
					},
					[]any{alSym("store"), alSym("i64"), alSym("cp"), 0, []any{alSym("+"), alSym("cur"), 8}},
					[]any{
						alSym("if"),
						[]any{alSym("!="), []any{alSym("sar"), []any{alSym("shl"), alSym("xv"), 3}, 3}, alSym("xv")},
						[]any{alSym("ret"), []any{alSym("call"), "rt_w2p_dec_fail", alSym("cst")}},
					},
					[]any{alSym("ret"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("xv"), 3}}},
				},
			},
		},
		[]any{alSym("if"), []any{alSym("=="), alSym("op"), 0}, []any{alSym("ret"), []any{nil}}},
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("op"), 5},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("rlst"), alSym("val"), []any{nil}},
					[]any{alSym("cont"), alSym("i64"), 1},
					[]any{
						alSym("sb_fast"),
						alSym("b1"),
						[]any{
							alSym("and"),
							[]any{alSym("!="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
							[]any{alSym("<"), alSym("depth"), 256},
						},
					},
				},
				[]any{
					alSym("while"),
					[]any{alSym("!="), alSym("cont"), 0},
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("el"), alSym("val"), []any{nil}},
							[]any{
								alSym("c0"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cst")}, 0},
							},
							[]any{
								alSym("e0"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cst")}, 8},
							},
							[]any{alSym("fast"), alSym("i64"), 0},
						},
						[]any{
							alSym("if"),
							[]any{alSym("and"), alSym("sb_fast"), []any{alSym("u<"), alSym("c0"), alSym("e0")}},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("eop"),
										alSym("i64"),
										[]any{
											alSym("zext"),
											alSym("i64"),
											[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("c0")}, 0},
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("eop"), 0},
									[]any{
										alSym("progn"),
										[]any{
											alSym("store"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), alSym("cst")},
											0,
											[]any{alSym("+"), alSym("c0"), 1},
										},
										[]any{alSym("set!"), alSym("fast"), 1},
									},
									[]any{
										alSym("if"),
										[]any{
											alSym("and"),
											[]any{alSym("=="), alSym("eop"), 1},
											[]any{alSym("u<="), []any{alSym("+"), alSym("c0"), 9}, alSym("e0")},
										},
										[]any{
											alSym("let"),
											[]any{
												[]any{
													alSym("xv"),
													alSym("i64"),
													[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("c0")}, 1},
												},
											},
											[]any{
												alSym("if"),
												[]any{alSym("=="), []any{alSym("sar"), []any{alSym("shl"), alSym("xv"), 3}, 3}, alSym("xv")},
												[]any{
													alSym("progn"),
													[]any{
														alSym("store"),
														alSym("i64"),
														[]any{alSym("i64->ptr"), alSym("cst")},
														0,
														[]any{alSym("+"), alSym("c0"), 9},
													},
													[]any{alSym("set!"), alSym("el"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("xv"), 3}}},
													[]any{alSym("set!"), alSym("fast"), 1},
												},
											},
										},
										[]any{
											alSym("if"),
											[]any{
												alSym("and"),
												[]any{alSym("=="), alSym("eop"), 4},
												[]any{alSym("u<="), []any{alSym("+"), alSym("c0"), 5}, alSym("e0")},
											},
											[]any{
												alSym("let"),
												[]any{
													[]any{
														alSym("slen"),
														alSym("i64"),
														[]any{
															alSym("zext"),
															alSym("i64"),
															[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("c0")}, 1},
														},
													},
													[]any{alSym("p0"), alSym("i64"), []any{alSym("+"), alSym("c0"), 5}},
												},
												[]any{
													alSym("if"),
													[]any{
														alSym("and"),
														[]any{alSym("u<="), alSym("slen"), 4096},
														[]any{alSym("u<="), []any{alSym("+"), alSym("p0"), alSym("slen")}, alSym("e0")},
													},
													[]any{
														alSym("progn"),
														[]any{
															alSym("store"),
															alSym("i64"),
															[]any{alSym("i64->ptr"), alSym("cst")},
															0,
															[]any{alSym("+"), alSym("p0"), alSym("slen")},
														},
														[]any{
															alSym("set!"),
															alSym("el"),
															[]any{alSym("call"), "rt_intern_buf_ptr", alSym("p0"), alSym("slen")},
														},
														[]any{alSym("set!"), alSym("fast"), 1},
													},
												},
											},
											[]any{
												alSym("if"),
												[]any{
													alSym("and"),
													[]any{alSym("=="), alSym("eop"), 3},
													[]any{alSym("u<="), []any{alSym("+"), alSym("c0"), 5}, alSym("e0")},
												},
												[]any{
													alSym("let"),
													[]any{
														[]any{
															alSym("slen"),
															alSym("i64"),
															[]any{
																alSym("zext"),
																alSym("i64"),
																[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("c0")}, 1},
															},
														},
														[]any{alSym("p0"), alSym("i64"), []any{alSym("+"), alSym("c0"), 5}},
													},
													[]any{
														alSym("if"),
														[]any{
															alSym("and"),
															[]any{alSym("u<="), alSym("slen"), 67108864},
															[]any{alSym("u<="), []any{alSym("+"), alSym("p0"), alSym("slen")}, alSym("e0")},
														},
														[]any{
															alSym("progn"),
															[]any{
																alSym("store"),
																alSym("i64"),
																[]any{alSym("i64->ptr"), alSym("cst")},
																0,
																[]any{alSym("+"), alSym("p0"), alSym("slen")},
															},
															[]any{
																alSym("set!"),
																alSym("el"),
																[]any{alSym("call"), "rt_w1s_str_from_buf", alSym("p0"), alSym("slen")},
															},
															[]any{alSym("set!"), alSym("fast"), 1},
														},
													},
												},
											},
										},
									},
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("fast"), 0},
							[]any{
								alSym("progn"),
								[]any{
									alSym("set!"),
									alSym("el"),
									[]any{alSym("call"), "rt_w2p_dec_val", alSym("cst"), []any{alSym("+"), alSym("depth"), 1}},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("=="),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cst")}, 16},
										0,
									},
									[]any{alSym("ret"), []any{nil}},
								},
							},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{alSym("hp0"), alSym("i64"), []any{alSym("hp-get")}},
								[]any{alSym("nxt"), alSym("i64"), []any{alSym("+"), alSym("hp0"), 24}},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym("u>="), alSym("nxt"), alSym("hp0")},
									[]any{alSym("u<="), alSym("nxt"), []any{alSym("hl-get")}},
								},
								[]any{
									alSym("let"),
									[]any{[]any{alSym("pp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("hp0")}}},
									[]any{alSym("hp-set"), alSym("nxt")},
									[]any{alSym("store"), alSym("i64"), alSym("pp"), 0, 6152},
									[]any{alSym("store"), alSym("val"), alSym("pp"), 8, alSym("el")},
									[]any{alSym("store"), alSym("val"), alSym("pp"), 16, alSym("rlst")},
									[]any{
										alSym("set!"),
										alSym("rlst"),
										[]any{alSym("i64->val"), []any{alSym("or"), alSym("hp0"), 1}},
									},
								},
								[]any{
									alSym("set!"),
									alSym("rlst"),
									[]any{alSym("call"), "rt_b_cons", alSym("el"), alSym("rlst")},
								},
							},
						},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("nc"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cst")}, 0},
							},
							[]any{
								alSym("ne"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cst")}, 8},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("u>="), alSym("nc"), alSym("ne")},
							[]any{alSym("ret"), []any{alSym("call"), "rt_w2p_dec_fail", alSym("cst")}},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("=="),
								[]any{
									alSym("zext"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("nc")}, 0},
								},
								5,
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), alSym("cst")},
								0,
								[]any{alSym("+"), alSym("nc"), 1},
							},
							[]any{alSym("set!"), alSym("cont"), 0},
						},
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("tl"), alSym("val"), []any{nil}},
						[]any{
							alSym("c1"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cst")}, 0},
						},
						[]any{
							alSym("e1"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cst")}, 8},
						},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							alSym("sb_fast"),
							[]any{alSym("u<"), alSym("c1"), alSym("e1")},
							[]any{
								alSym("=="),
								[]any{
									alSym("zext"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("c1")}, 0},
								},
								0,
							},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), alSym("cst")},
							0,
							[]any{alSym("+"), alSym("c1"), 1},
						},
						[]any{
							alSym("progn"),
							[]any{
								alSym("set!"),
								alSym("tl"),
								[]any{alSym("call"), "rt_w2p_dec_val", alSym("cst"), []any{alSym("+"), alSym("depth"), 1}},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("=="),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cst")}, 16},
									0,
								},
								[]any{alSym("ret"), []any{nil}},
							},
						},
					},
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("acc"), alSym("val"), alSym("tl")},
							[]any{alSym("rc"), alSym("val"), alSym("rlst")},
							[]any{alSym("ns"), alSym("i64"), []any{alSym("tc-load"), alSym("nursery-start")}},
							[]any{alSym("ne"), alSym("i64"), []any{alSym("tc-load"), alSym("nursery-end")}},
						},
						[]any{
							alSym("while"),
							[]any{alSym("=="), []any{alSym("and"), []any{alSym("val->i64"), alSym("rc")}, 7}, 1},
							[]any{
								alSym("let*"),
								[]any{
									[]any{alSym("obj"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("rc")}, 1}},
									[]any{
										alSym("nx"),
										alSym("val"),
										[]any{alSym("load"), alSym("val"), []any{alSym("i64->ptr"), alSym("obj")}, 16},
									},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("and"),
										[]any{alSym("u>="), alSym("obj"), alSym("ns")},
										[]any{alSym("u<"), alSym("obj"), alSym("ne")},
									},
									[]any{alSym("store"), alSym("val"), []any{alSym("i64->ptr"), alSym("obj")}, 16, alSym("acc")},
									[]any{
										alSym("call-void"),
										"rt_rem_slot",
										[]any{alSym("+"), alSym("obj"), 16},
										[]any{alSym("val->i64"), alSym("acc")},
									},
								},
								[]any{alSym("set!"), alSym("acc"), alSym("rc")},
								[]any{alSym("set!"), alSym("rc"), alSym("nx")},
							},
						},
						[]any{alSym("ret"), alSym("acc")},
					},
				},
			},
		},
	}
}

// Piece 2 of rt_w2p_dec_val: f64, pid, and cons/list decoders.
// local
func xaAirRtW2pDecValPiece2() any {
	return []any{
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("op"), 3},
			[]any{
				alSym("progn"),
				[]any{
					alSym("if"),
					[]any{alSym("u>"), []any{alSym("+"), alSym("cur"), 4}, alSym("end")},
					[]any{alSym("ret"), []any{alSym("call"), "rt_w2p_dec_fail", alSym("cst")}},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("slen"),
							alSym("i64"),
							[]any{
								alSym("zext"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("cur")}, 0},
							},
						},
						[]any{alSym("p0"), alSym("i64"), []any{alSym("+"), alSym("cur"), 4}},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("u>"), alSym("slen"), 67108864},
							[]any{alSym("u>"), []any{alSym("+"), alSym("p0"), alSym("slen")}, alSym("end")},
						},
						[]any{alSym("ret"), []any{alSym("call"), "rt_w2p_dec_fail", alSym("cst")}},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						alSym("cp"),
						0,
						[]any{alSym("+"), alSym("p0"), alSym("slen")},
					},
					[]any{alSym("ret"), []any{alSym("call"), "rt_w1s_str_from_buf", alSym("p0"), alSym("slen")}},
				},
			},
		},
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("op"), 4},
			[]any{
				alSym("progn"),
				[]any{
					alSym("if"),
					[]any{alSym("u>"), []any{alSym("+"), alSym("cur"), 4}, alSym("end")},
					[]any{alSym("ret"), []any{alSym("call"), "rt_w2p_dec_fail", alSym("cst")}},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("slen"),
							alSym("i64"),
							[]any{
								alSym("zext"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("cur")}, 0},
							},
						},
						[]any{alSym("p0"), alSym("i64"), []any{alSym("+"), alSym("cur"), 4}},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("u>"), alSym("slen"), 4096},
							[]any{alSym("u>"), []any{alSym("+"), alSym("p0"), alSym("slen")}, alSym("end")},
						},
						[]any{alSym("ret"), []any{alSym("call"), "rt_w2p_dec_fail", alSym("cst")}},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						alSym("cp"),
						0,
						[]any{alSym("+"), alSym("p0"), alSym("slen")},
					},
					[]any{alSym("ret"), []any{alSym("call"), "rt_intern_buf_ptr", alSym("p0"), alSym("slen")}},
				},
			},
		},
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("op"), 6},
			[]any{
				alSym("progn"),
				[]any{
					alSym("if"),
					[]any{alSym("u>"), []any{alSym("+"), alSym("cur"), 4}, alSym("end")},
					[]any{alSym("ret"), []any{alSym("call"), "rt_w2p_dec_fail", alSym("cst")}},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("cnt"),
							alSym("i64"),
							[]any{
								alSym("zext"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("cur")}, 0},
							},
						},
						[]any{alSym("p0"), alSym("i64"), []any{alSym("+"), alSym("cur"), 4}},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("u>"), alSym("cnt"), 33554432},
							[]any{alSym("u>"), alSym("cnt"), []any{alSym("-"), alSym("end"), alSym("p0")}},
						},
						[]any{alSym("ret"), []any{alSym("call"), "rt_w2p_dec_fail", alSym("cst")}},
					},
					[]any{alSym("store"), alSym("i64"), alSym("cp"), 0, alSym("p0")},
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("out"), alSym("val"), []any{alSym("call"), "rt_w2p_alloc_vec_nil", alSym("cnt")}},
							[]any{
								alSym("sb_fast"),
								alSym("b1"),
								[]any{
									alSym("and"),
									[]any{alSym("!="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
									[]any{alSym("<"), alSym("depth"), 256},
								},
							},
							[]any{alSym("i"), alSym("i64"), 0},
						},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("i"), alSym("cnt")},
							[]any{
								alSym("let"),
								[]any{
									[]any{alSym("el"), alSym("val"), []any{nil}},
									[]any{
										alSym("c0"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cst")}, 0},
									},
									[]any{
										alSym("e0"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cst")}, 8},
									},
									[]any{alSym("fast"), alSym("i64"), 0},
								},
								[]any{
									alSym("if"),
									[]any{alSym("and"), alSym("sb_fast"), []any{alSym("u<"), alSym("c0"), alSym("e0")}},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("eop"),
												alSym("i64"),
												[]any{
													alSym("zext"),
													alSym("i64"),
													[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("c0")}, 0},
												},
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym("=="), alSym("eop"), 0},
											[]any{
												alSym("progn"),
												[]any{
													alSym("store"),
													alSym("i64"),
													[]any{alSym("i64->ptr"), alSym("cst")},
													0,
													[]any{alSym("+"), alSym("c0"), 1},
												},
												[]any{alSym("set!"), alSym("fast"), 1},
											},
											[]any{
												alSym("if"),
												[]any{
													alSym("and"),
													[]any{alSym("=="), alSym("eop"), 1},
													[]any{alSym("u<="), []any{alSym("+"), alSym("c0"), 9}, alSym("e0")},
												},
												[]any{
													alSym("let"),
													[]any{
														[]any{
															alSym("xv"),
															alSym("i64"),
															[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("c0")}, 1},
														},
													},
													[]any{
														alSym("if"),
														[]any{alSym("=="), []any{alSym("sar"), []any{alSym("shl"), alSym("xv"), 3}, 3}, alSym("xv")},
														[]any{
															alSym("progn"),
															[]any{
																alSym("store"),
																alSym("i64"),
																[]any{alSym("i64->ptr"), alSym("cst")},
																0,
																[]any{alSym("+"), alSym("c0"), 9},
															},
															[]any{alSym("set!"), alSym("el"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("xv"), 3}}},
															[]any{alSym("set!"), alSym("fast"), 1},
														},
													},
												},
												[]any{
													alSym("if"),
													[]any{
														alSym("and"),
														[]any{alSym("=="), alSym("eop"), 4},
														[]any{alSym("u<="), []any{alSym("+"), alSym("c0"), 5}, alSym("e0")},
													},
													[]any{
														alSym("let"),
														[]any{
															[]any{
																alSym("slen"),
																alSym("i64"),
																[]any{
																	alSym("zext"),
																	alSym("i64"),
																	[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("c0")}, 1},
																},
															},
															[]any{alSym("sp0"), alSym("i64"), []any{alSym("+"), alSym("c0"), 5}},
														},
														[]any{
															alSym("if"),
															[]any{
																alSym("and"),
																[]any{alSym("u<="), alSym("slen"), 4096},
																[]any{alSym("u<="), []any{alSym("+"), alSym("sp0"), alSym("slen")}, alSym("e0")},
															},
															[]any{
																alSym("progn"),
																[]any{
																	alSym("store"),
																	alSym("i64"),
																	[]any{alSym("i64->ptr"), alSym("cst")},
																	0,
																	[]any{alSym("+"), alSym("sp0"), alSym("slen")},
																},
																[]any{
																	alSym("set!"),
																	alSym("el"),
																	[]any{alSym("call"), "rt_intern_buf_ptr", alSym("sp0"), alSym("slen")},
																},
																[]any{alSym("set!"), alSym("fast"), 2},
															},
														},
													},
													[]any{
														alSym("if"),
														[]any{
															alSym("and"),
															[]any{alSym("=="), alSym("eop"), 3},
															[]any{alSym("u<="), []any{alSym("+"), alSym("c0"), 5}, alSym("e0")},
														},
														[]any{
															alSym("let"),
															[]any{
																[]any{
																	alSym("slen"),
																	alSym("i64"),
																	[]any{
																		alSym("zext"),
																		alSym("i64"),
																		[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("c0")}, 1},
																	},
																},
																[]any{alSym("sp0"), alSym("i64"), []any{alSym("+"), alSym("c0"), 5}},
															},
															[]any{
																alSym("if"),
																[]any{
																	alSym("and"),
																	[]any{alSym("u<="), alSym("slen"), 67108864},
																	[]any{alSym("u<="), []any{alSym("+"), alSym("sp0"), alSym("slen")}, alSym("e0")},
																},
																[]any{
																	alSym("progn"),
																	[]any{
																		alSym("store"),
																		alSym("i64"),
																		[]any{alSym("i64->ptr"), alSym("cst")},
																		0,
																		[]any{alSym("+"), alSym("sp0"), alSym("slen")},
																	},
																	[]any{
																		alSym("set!"),
																		alSym("el"),
																		[]any{alSym("call"), "rt_w1s_str_from_buf", alSym("sp0"), alSym("slen")},
																	},
																	[]any{alSym("set!"), alSym("fast"), 2},
																},
															},
														},
													},
												},
											},
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("fast"), 1},
									[]any{
										alSym("storex"),
										alSym("val"),
										[]any{alSym("i64->ptr"), []any{alSym("-"), []any{alSym("val->i64"), alSym("out")}, 5}},
										alSym("i"),
										8,
										16,
										alSym("el"),
									},
									[]any{
										alSym("progn"),
										[]any{
											alSym("if"),
											[]any{alSym("=="), alSym("fast"), 0},
											[]any{
												alSym("progn"),
												[]any{
													alSym("set!"),
													alSym("el"),
													[]any{alSym("call"), "rt_w2p_dec_val", alSym("cst"), []any{alSym("+"), alSym("depth"), 1}},
												},
												[]any{
													alSym("if"),
													[]any{
														alSym("=="),
														[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cst")}, 16},
														0,
													},
													[]any{alSym("ret"), []any{nil}},
												},
											},
										},
										[]any{
											alSym("let"),
											[]any{
												[]any{alSym("vobj"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("out")}, 5}},
												[]any{alSym("ns"), alSym("i64"), []any{alSym("tc-load"), alSym("nursery-start")}},
												[]any{alSym("ne"), alSym("i64"), []any{alSym("tc-load"), alSym("nursery-end")}},
											},
											[]any{
												alSym("if"),
												[]any{
													alSym("and"),
													[]any{alSym("u>="), alSym("vobj"), alSym("ns")},
													[]any{alSym("u<"), alSym("vobj"), alSym("ne")},
												},
												[]any{
													alSym("storex"),
													alSym("val"),
													[]any{alSym("i64->ptr"), alSym("vobj")},
													alSym("i"),
													8,
													16,
													alSym("el"),
												},
												[]any{
													alSym("call-void"),
													"rt_rem_slot",
													[]any{alSym("+"), alSym("vobj"), []any{alSym("+"), 16, []any{alSym("shl"), alSym("i"), 3}}},
													[]any{alSym("val->i64"), alSym("el")},
												},
											},
										},
									},
								},
							},
							[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
						},
						[]any{alSym("ret"), alSym("out")},
					},
				},
			},
		},
	}
}

// Piece 3 of rt_w2p_dec_val: map, vector, and packed-vector decoders.
// local
func xaAirRtW2pDecValPiece3() any {
	return []any{
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("op"), 7},
			[]any{
				alSym("progn"),
				[]any{
					alSym("if"),
					[]any{alSym("u>"), []any{alSym("+"), alSym("cur"), 4}, alSym("end")},
					[]any{alSym("ret"), []any{alSym("call"), "rt_w2p_dec_fail", alSym("cst")}},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("cnt"),
							alSym("i64"),
							[]any{
								alSym("zext"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("cur")}, 0},
							},
						},
						[]any{alSym("p0"), alSym("i64"), []any{alSym("+"), alSym("cur"), 4}},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("u>"), alSym("cnt"), 16777216},
							[]any{
								alSym("u>"),
								[]any{alSym("shl"), alSym("cnt"), 1},
								[]any{alSym("-"), alSym("end"), alSym("p0")},
							},
						},
						[]any{alSym("ret"), []any{alSym("call"), "rt_w2p_dec_fail", alSym("cst")}},
					},
					[]any{alSym("store"), alSym("i64"), alSym("cp"), 0, alSym("p0")},
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("m"), alSym("val"), []any{alSym("call"), "rt_b_make_map"}},
							[]any{
								alSym("sb_fast"),
								alSym("b1"),
								[]any{
									alSym("and"),
									[]any{alSym("!="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
									[]any{alSym("<"), alSym("depth"), 256},
								},
							},
							[]any{alSym("i"), alSym("i64"), 0},
						},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("i"), alSym("cnt")},
							[]any{
								alSym("let"),
								[]any{
									[]any{alSym("mk"), alSym("val"), []any{nil}},
									[]any{
										alSym("c0"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cst")}, 0},
									},
									[]any{
										alSym("e0"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cst")}, 8},
									},
									[]any{alSym("kfast"), alSym("i64"), 0},
								},
								[]any{
									alSym("if"),
									[]any{alSym("and"), alSym("sb_fast"), []any{alSym("u<"), alSym("c0"), alSym("e0")}},
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("kop"),
												alSym("i64"),
												[]any{
													alSym("zext"),
													alSym("i64"),
													[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("c0")}, 0},
												},
											},
										},
										[]any{
											alSym("if"),
											[]any{
												alSym("and"),
												[]any{alSym("=="), alSym("kop"), 4},
												[]any{alSym("u<="), []any{alSym("+"), alSym("c0"), 5}, alSym("e0")},
											},
											[]any{
												alSym("let"),
												[]any{
													[]any{
														alSym("slen"),
														alSym("i64"),
														[]any{
															alSym("zext"),
															alSym("i64"),
															[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("c0")}, 1},
														},
													},
													[]any{alSym("kp0"), alSym("i64"), []any{alSym("+"), alSym("c0"), 5}},
												},
												[]any{
													alSym("if"),
													[]any{
														alSym("and"),
														[]any{alSym("u<="), alSym("slen"), 4096},
														[]any{alSym("u<="), []any{alSym("+"), alSym("kp0"), alSym("slen")}, alSym("e0")},
													},
													[]any{
														alSym("progn"),
														[]any{
															alSym("store"),
															alSym("i64"),
															[]any{alSym("i64->ptr"), alSym("cst")},
															0,
															[]any{alSym("+"), alSym("kp0"), alSym("slen")},
														},
														[]any{
															alSym("set!"),
															alSym("mk"),
															[]any{alSym("call"), "rt_intern_buf_ptr", alSym("kp0"), alSym("slen")},
														},
														[]any{alSym("set!"), alSym("kfast"), 1},
													},
												},
											},
											[]any{
												alSym("if"),
												[]any{
													alSym("and"),
													[]any{alSym("=="), alSym("kop"), 1},
													[]any{alSym("u<="), []any{alSym("+"), alSym("c0"), 9}, alSym("e0")},
												},
												[]any{
													alSym("let"),
													[]any{
														[]any{
															alSym("xv"),
															alSym("i64"),
															[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("c0")}, 1},
														},
													},
													[]any{
														alSym("if"),
														[]any{alSym("=="), []any{alSym("sar"), []any{alSym("shl"), alSym("xv"), 3}, 3}, alSym("xv")},
														[]any{
															alSym("progn"),
															[]any{
																alSym("store"),
																alSym("i64"),
																[]any{alSym("i64->ptr"), alSym("cst")},
																0,
																[]any{alSym("+"), alSym("c0"), 9},
															},
															[]any{alSym("set!"), alSym("mk"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("xv"), 3}}},
															[]any{alSym("set!"), alSym("kfast"), 1},
														},
													},
												},
											},
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("kfast"), 0},
									[]any{
										alSym("progn"),
										[]any{
											alSym("set!"),
											alSym("mk"),
											[]any{alSym("call"), "rt_w2p_dec_val", alSym("cst"), []any{alSym("+"), alSym("depth"), 1}},
										},
										[]any{
											alSym("if"),
											[]any{
												alSym("=="),
												[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cst")}, 16},
												0,
											},
											[]any{alSym("ret"), []any{nil}},
										},
									},
								},
								[]any{
									alSym("let"),
									[]any{
										[]any{alSym("mv"), alSym("val"), []any{nil}},
										[]any{
											alSym("c1"),
											alSym("i64"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cst")}, 0},
										},
										[]any{
											alSym("e1"),
											alSym("i64"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cst")}, 8},
										},
										[]any{alSym("vfast"), alSym("i64"), 0},
									},
									[]any{
										alSym("if"),
										[]any{alSym("and"), alSym("sb_fast"), []any{alSym("u<"), alSym("c1"), alSym("e1")}},
										[]any{
											alSym("let"),
											[]any{
												[]any{
													alSym("vop"),
													alSym("i64"),
													[]any{
														alSym("zext"),
														alSym("i64"),
														[]any{alSym("load"), alSym("i8"), []any{alSym("i64->ptr"), alSym("c1")}, 0},
													},
												},
											},
											[]any{
												alSym("if"),
												[]any{alSym("=="), alSym("vop"), 0},
												[]any{
													alSym("progn"),
													[]any{
														alSym("store"),
														alSym("i64"),
														[]any{alSym("i64->ptr"), alSym("cst")},
														0,
														[]any{alSym("+"), alSym("c1"), 1},
													},
													[]any{alSym("set!"), alSym("vfast"), 1},
												},
												[]any{
													alSym("if"),
													[]any{
														alSym("and"),
														[]any{alSym("=="), alSym("vop"), 1},
														[]any{alSym("u<="), []any{alSym("+"), alSym("c1"), 9}, alSym("e1")},
													},
													[]any{
														alSym("let"),
														[]any{
															[]any{
																alSym("xv"),
																alSym("i64"),
																[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("c1")}, 1},
															},
														},
														[]any{
															alSym("if"),
															[]any{alSym("=="), []any{alSym("sar"), []any{alSym("shl"), alSym("xv"), 3}, 3}, alSym("xv")},
															[]any{
																alSym("progn"),
																[]any{
																	alSym("store"),
																	alSym("i64"),
																	[]any{alSym("i64->ptr"), alSym("cst")},
																	0,
																	[]any{alSym("+"), alSym("c1"), 9},
																},
																[]any{alSym("set!"), alSym("mv"), []any{alSym("fix-word"), []any{alSym("shl"), alSym("xv"), 3}}},
																[]any{alSym("set!"), alSym("vfast"), 1},
															},
														},
													},
													[]any{
														alSym("if"),
														[]any{
															alSym("and"),
															[]any{alSym("=="), alSym("vop"), 3},
															[]any{alSym("u<="), []any{alSym("+"), alSym("c1"), 5}, alSym("e1")},
														},
														[]any{
															alSym("let"),
															[]any{
																[]any{
																	alSym("slen"),
																	alSym("i64"),
																	[]any{
																		alSym("zext"),
																		alSym("i64"),
																		[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("c1")}, 1},
																	},
																},
																[]any{alSym("vp0"), alSym("i64"), []any{alSym("+"), alSym("c1"), 5}},
															},
															[]any{
																alSym("if"),
																[]any{
																	alSym("and"),
																	[]any{alSym("u<="), alSym("slen"), 67108864},
																	[]any{alSym("u<="), []any{alSym("+"), alSym("vp0"), alSym("slen")}, alSym("e1")},
																},
																[]any{
																	alSym("progn"),
																	[]any{
																		alSym("store"),
																		alSym("i64"),
																		[]any{alSym("i64->ptr"), alSym("cst")},
																		0,
																		[]any{alSym("+"), alSym("vp0"), alSym("slen")},
																	},
																	[]any{
																		alSym("set!"),
																		alSym("mv"),
																		[]any{alSym("call"), "rt_w1s_str_from_buf", alSym("vp0"), alSym("slen")},
																	},
																	[]any{alSym("set!"), alSym("vfast"), 1},
																},
															},
														},
														[]any{
															alSym("if"),
															[]any{
																alSym("and"),
																[]any{alSym("=="), alSym("vop"), 4},
																[]any{alSym("u<="), []any{alSym("+"), alSym("c1"), 5}, alSym("e1")},
															},
															[]any{
																alSym("let"),
																[]any{
																	[]any{
																		alSym("slen"),
																		alSym("i64"),
																		[]any{
																			alSym("zext"),
																			alSym("i64"),
																			[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("c1")}, 1},
																		},
																	},
																	[]any{alSym("vp0"), alSym("i64"), []any{alSym("+"), alSym("c1"), 5}},
																},
																[]any{
																	alSym("if"),
																	[]any{
																		alSym("and"),
																		[]any{alSym("u<="), alSym("slen"), 4096},
																		[]any{alSym("u<="), []any{alSym("+"), alSym("vp0"), alSym("slen")}, alSym("e1")},
																	},
																	[]any{
																		alSym("progn"),
																		[]any{
																			alSym("store"),
																			alSym("i64"),
																			[]any{alSym("i64->ptr"), alSym("cst")},
																			0,
																			[]any{alSym("+"), alSym("vp0"), alSym("slen")},
																		},
																		[]any{
																			alSym("set!"),
																			alSym("mv"),
																			[]any{alSym("call"), "rt_intern_buf_ptr", alSym("vp0"), alSym("slen")},
																		},
																		[]any{alSym("set!"), alSym("vfast"), 1},
																	},
																},
															},
														},
													},
												},
											},
										},
									},
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("vfast"), 0},
										[]any{
											alSym("progn"),
											[]any{
												alSym("set!"),
												alSym("mv"),
												[]any{alSym("call"), "rt_w2p_dec_val", alSym("cst"), []any{alSym("+"), alSym("depth"), 1}},
											},
											[]any{
												alSym("if"),
												[]any{
													alSym("=="),
													[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cst")}, 16},
													0,
												},
												[]any{alSym("ret"), []any{nil}},
											},
										},
									},
									[]any{
										alSym("set!"),
										alSym("m"),
										[]any{alSym("call"), "rt_fbip_map_put", alSym("m"), alSym("mk"), alSym("mv")},
									},
								},
							},
							[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
						},
						[]any{alSym("ret"), alSym("m")},
					},
				},
			},
		},
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("op"), 10},
			[]any{
				alSym("progn"),
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), alSym("is_rem"), 0},
						[]any{alSym("u>"), []any{alSym("+"), alSym("cur"), 8}, alSym("end")},
					},
					[]any{alSym("ret"), []any{alSym("call"), "rt_w2p_dec_fail", alSym("cst")}},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("sv"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 0},
						},
						[]any{alSym("m"), alSym("i64"), []any{alSym("-"), []any{alSym("-"), alSym("sv"), 2}, 16}},
					},
					[]any{alSym("store"), alSym("i64"), alSym("cp"), 0, []any{alSym("+"), alSym("cur"), 8}},
					[]any{
						alSym("if"),
						[]any{alSym("=="), []any{alSym("call"), "rt_w2p_sbin_register", alSym("m")}, 0},
						[]any{alSym("ret"), []any{alSym("call"), "rt_w2p_dec_fail", alSym("cst")}},
					},
					[]any{
						alSym("ret"),
						[]any{alSym("i64->val"), []any{alSym("or"), []any{alSym("+"), alSym("m"), 16}, 2}},
					},
				},
			},
		},
		[]any{
			alSym("if"),
			[]any{alSym("or"), []any{alSym("=="), alSym("op"), 8}, []any{alSym("=="), alSym("op"), 11}},
			[]any{
				alSym("progn"),
				[]any{
					alSym("if"),
					[]any{alSym("u>"), []any{alSym("+"), alSym("cur"), 8}, alSym("end")},
					[]any{alSym("ret"), []any{alSym("call"), "rt_w2p_dec_fail", alSym("cst")}},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("raw0"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 0},
						},
						[]any{
							alSym("hdr"),
							alSym("i64"),
							[]any{alSym("if"), []any{alSym("=="), alSym("op"), 8}, 4168, 4312},
						},
						[]any{
							alSym("raw_v"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym("=="), alSym("op"), 8},
									[]any{alSym("!="), alSym("is_rem"), 0},
									[]any{alSym("=="), []any{alSym("shr"), alSym("raw0"), 32}, 0},
								},
								[]any{alSym("or"), alSym("raw0"), -4294967296},
								alSym("raw0"),
							},
						},
					},
					[]any{alSym("store"), alSym("i64"), alSym("cp"), 0, []any{alSym("+"), alSym("cur"), 8}},
					[]any{
						alSym("let"),
						[]any{[]any{alSym("p"), alSym("i64"), []any{alSym("call"), "rt_alloc", 16}}},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("p")}, 0, alSym("hdr")},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("p")}, 8, alSym("raw_v")},
						[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("p"), 5}}},
					},
				},
			},
		},
	}
}

// Piece 4 of rt_w2p_dec_val: remaining container, bigint, and fallback decoders.
// local
func xaAirRtW2pDecValPiece4() any {
	return []any{
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("op"), 2},
			[]any{
				alSym("progn"),
				[]any{
					alSym("if"),
					[]any{alSym("u>"), []any{alSym("+"), alSym("cur"), 12}, alSym("end")},
					[]any{alSym("ret"), []any{alSym("call"), "rt_w2p_dec_fail", alSym("cst")}},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("sign"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 0},
						},
						[]any{
							alSym("nl"),
							alSym("i64"),
							[]any{
								alSym("zext"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("cur")}, 8},
							},
						},
						[]any{alSym("p0"), alSym("i64"), []any{alSym("+"), alSym("cur"), 12}},
						[]any{alSym("lbytes"), alSym("i64"), []any{alSym("shl"), alSym("nl"), 2}},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("and"), []any{alSym("!="), alSym("sign"), 1}, []any{alSym("!="), alSym("sign"), -1}},
							[]any{alSym("=="), alSym("nl"), 0},
							[]any{alSym("u>"), alSym("nl"), 65536},
							[]any{alSym("u>"), []any{alSym("+"), alSym("p0"), alSym("lbytes")}, alSym("end")},
						},
						[]any{alSym("ret"), []any{alSym("call"), "rt_w2p_dec_fail", alSym("cst")}},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("=="),
							[]any{
								alSym("loadx"),
								alSym("i32"),
								[]any{alSym("i64->ptr"), alSym("p0")},
								[]any{alSym("-"), alSym("nl"), 1},
								4,
								0,
							},
							0,
						},
						[]any{alSym("ret"), []any{alSym("call"), "rt_w2p_dec_fail", alSym("cst")}},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						alSym("cp"),
						0,
						[]any{alSym("+"), alSym("p0"), alSym("lbytes")},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("totb"),
								alSym("i64"),
								[]any{alSym("and"), []any{alSym("+"), []any{alSym("+"), 24, alSym("lbytes")}, 7}, -8},
							},
							[]any{alSym("p"), alSym("i64"), []any{alSym("call"), "rt_alloc", alSym("totb")}},
							[]any{alSym("pp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("p")}},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							alSym("pp"),
							0,
							[]any{alSym("or"), []any{alSym("shl"), alSym("totb"), 8}, 48},
						},
						[]any{alSym("store"), alSym("i64"), alSym("pp"), 8, alSym("sign")},
						[]any{alSym("store"), alSym("i64"), alSym("pp"), 16, alSym("nl")},
						[]any{
							alSym("if"),
							[]any{alSym(">"), alSym("totb"), 24},
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("p"), alSym("totb")}},
								-8,
								0,
							},
						},
						[]any{
							alSym("memcpy"),
							[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("p"), 24}},
							[]any{alSym("i64->ptr"), alSym("p0")},
							alSym("lbytes"),
						},
						[]any{
							alSym("ret"),
							[]any{alSym("call"), "rt_big_norm", []any{alSym("i64->val"), []any{alSym("or"), alSym("p"), 6}}},
						},
					},
				},
			},
		},
		[]any{
			alSym("if"),
			[]any{
				alSym("or"),
				[]any{alSym("=="), alSym("op"), 12},
				[]any{alSym("=="), alSym("op"), 21},
				[]any{alSym("=="), alSym("op"), 16},
				[]any{alSym("=="), alSym("op"), 17},
				[]any{alSym("=="), alSym("op"), 18},
			},
			[]any{
				alSym("progn"),
				[]any{
					alSym("if"),
					[]any{alSym("u>"), []any{alSym("+"), alSym("cur"), 4}, alSym("end")},
					[]any{alSym("ret"), []any{alSym("call"), "rt_w2p_dec_fail", alSym("cst")}},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{
							alSym("cnt"),
							alSym("i64"),
							[]any{
								alSym("zext"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("cur")}, 0},
							},
						},
						[]any{alSym("p0"), alSym("i64"), []any{alSym("+"), alSym("cur"), 4}},
						[]any{
							alSym("eb"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{alSym("or"), []any{alSym("=="), alSym("op"), 12}, []any{alSym("=="), alSym("op"), 21}},
								8,
								[]any{alSym("if"), []any{alSym("=="), alSym("op"), 18}, 1, 4},
							},
						},
						[]any{
							alSym("maxc"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{alSym("or"), []any{alSym("=="), alSym("op"), 12}, []any{alSym("=="), alSym("op"), 21}},
								33554430,
								[]any{alSym("if"), []any{alSym("=="), alSym("op"), 18}, 268435456, 134217724},
							},
						},
						[]any{
							alSym("sub"),
							alSym("i64"),
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("op"), 12},
								136,
								[]any{
									alSym("if"),
									[]any{alSym("=="), alSym("op"), 21},
									56,
									[]any{
										alSym("if"),
										[]any{alSym("=="), alSym("op"), 16},
										88,
										[]any{alSym("if"), []any{alSym("=="), alSym("op"), 17}, 184, 248},
									},
								},
							},
						},
						[]any{alSym("dbytes"), alSym("i64"), []any{alSym("*"), alSym("cnt"), alSym("eb")}},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("u>"), alSym("cnt"), alSym("maxc")},
							[]any{alSym("u>"), []any{alSym("+"), alSym("p0"), alSym("dbytes")}, alSym("end")},
						},
						[]any{alSym("ret"), []any{alSym("call"), "rt_w2p_dec_fail", alSym("cst")}},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						alSym("cp"),
						0,
						[]any{alSym("+"), alSym("p0"), alSym("dbytes")},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("totb"),
								alSym("i64"),
								[]any{alSym("and"), []any{alSym("+"), []any{alSym("+"), 16, alSym("dbytes")}, 7}, -8},
							},
							[]any{alSym("p"), alSym("i64"), []any{alSym("call"), "rt_alloc", alSym("totb")}},
						},
						[]any{
							alSym("store"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), alSym("p")},
							0,
							[]any{alSym("or"), []any{alSym("shl"), alSym("totb"), 8}, alSym("sub")},
						},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("p")}, 8, alSym("cnt")},
						[]any{
							alSym("if"),
							[]any{alSym(">"), alSym("totb"), 16},
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("p"), alSym("totb")}},
								-8,
								0,
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym(">"), alSym("dbytes"), 0},
							[]any{
								alSym("memcpy"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("p"), 16}},
								[]any{alSym("i64->ptr"), alSym("p0")},
								alSym("dbytes"),
							},
						},
						[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("p"), 5}}},
					},
				},
			},
		},
		[]any{
			alSym("if"),
			[]any{alSym("or"), []any{alSym("=="), alSym("op"), 13}, []any{alSym("=="), alSym("op"), 14}},
			[]any{
				alSym("progn"),
				[]any{
					alSym("if"),
					[]any{alSym("u>"), []any{alSym("+"), alSym("cur"), 4}, alSym("end")},
					[]any{alSym("ret"), []any{alSym("call"), "rt_w2p_dec_fail", alSym("cst")}},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("nf"),
							alSym("i64"),
							[]any{
								alSym("zext"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("cur")}, 0},
							},
						},
						[]any{
							alSym("sub"),
							alSym("i64"),
							[]any{alSym("if"), []any{alSym("=="), alSym("op"), 13}, 120, 152},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("u>"), alSym("nf"), 33554432},
						[]any{alSym("ret"), []any{alSym("call"), "rt_w2p_dec_fail", alSym("cst")}},
					},
					[]any{alSym("store"), alSym("i64"), alSym("cp"), 0, []any{alSym("+"), alSym("cur"), 4}},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("tval"),
								alSym("val"),
								[]any{alSym("call"), "rt_w2p_dec_val", alSym("cst"), []any{alSym("+"), alSym("depth"), 1}},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("=="),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cst")}, 16},
								0,
							},
							[]any{alSym("ret"), []any{nil}},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), []any{alSym("and"), []any{alSym("val->i64"), alSym("tval")}, 7}, 3},
							[]any{alSym("ret"), []any{alSym("call"), "rt_w2p_dec_fail", alSym("cst")}},
						},
						[]any{
							alSym("let*"),
							[]any{
								[]any{
									alSym("c2"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cst")}, 0},
								},
								[]any{
									alSym("e2"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cst")}, 8},
								},
								[]any{alSym("dbytes"), alSym("i64"), []any{alSym("shl"), alSym("nf"), 3}},
							},
							[]any{
								alSym("if"),
								[]any{alSym("u>"), []any{alSym("+"), alSym("c2"), alSym("dbytes")}, alSym("e2")},
								[]any{alSym("ret"), []any{alSym("call"), "rt_w2p_dec_fail", alSym("cst")}},
							},
							[]any{
								alSym("store"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), alSym("cst")},
								0,
								[]any{alSym("+"), alSym("c2"), alSym("dbytes")},
							},
							[]any{
								alSym("let*"),
								[]any{
									[]any{alSym("totb"), alSym("i64"), []any{alSym("+"), 16, alSym("dbytes")}},
									[]any{alSym("p"), alSym("i64"), []any{alSym("call"), "rt_alloc", alSym("totb")}},
								},
								[]any{
									alSym("store"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), alSym("p")},
									0,
									[]any{alSym("or"), []any{alSym("shl"), alSym("totb"), 8}, alSym("sub")},
								},
								[]any{alSym("store"), alSym("val"), []any{alSym("i64->ptr"), alSym("p")}, 8, alSym("tval")},
								[]any{
									alSym("if"),
									[]any{alSym(">"), alSym("dbytes"), 0},
									[]any{
										alSym("memcpy"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("p"), 16}},
										[]any{alSym("i64->ptr"), alSym("c2")},
										alSym("dbytes"),
									},
								},
								[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("p"), 5}}},
							},
						},
					},
				},
			},
		},
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("op"), 15},
			[]any{
				alSym("progn"),
				[]any{
					alSym("if"),
					[]any{alSym("u>"), []any{alSym("+"), alSym("cur"), 4}, alSym("end")},
					[]any{alSym("ret"), []any{alSym("call"), "rt_w2p_dec_fail", alSym("cst")}},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("slen"),
							alSym("i64"),
							[]any{
								alSym("zext"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("cur")}, 0},
							},
						},
						[]any{alSym("p0"), alSym("i64"), []any{alSym("+"), alSym("cur"), 4}},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("u>"), alSym("slen"), 67108864},
							[]any{alSym("u>"), []any{alSym("+"), alSym("p0"), alSym("slen")}, alSym("end")},
						},
						[]any{alSym("ret"), []any{alSym("call"), "rt_w2p_dec_fail", alSym("cst")}},
					},
					[]any{
						alSym("store"),
						alSym("i64"),
						alSym("cp"),
						0,
						[]any{alSym("+"), alSym("p0"), alSym("slen")},
					},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("bstr"),
								alSym("val"),
								[]any{alSym("call"), "rt_w1s_str_from_buf", alSym("p0"), alSym("slen")},
							},
							[]any{alSym("sp"), alSym("i64"), []any{alSym("call"), "rt_alloc", 32}},
						},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sp")}, 0, 8392},
						[]any{alSym("store"), alSym("val"), []any{alSym("i64->ptr"), alSym("sp")}, 8, alSym("bstr")},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sp")}, 16, 0},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sp")}, 24, alSym("slen")},
						[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("sp"), 5}}},
					},
				},
			},
		},
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("op"), 19},
			[]any{
				alSym("progn"),
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), alSym("is_rem"), 0},
						[]any{alSym("u>"), []any{alSym("+"), alSym("cur"), 8}, alSym("end")},
					},
					[]any{alSym("ret"), []any{alSym("call"), "rt_w2p_dec_fail", alSym("cst")}},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("pend"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 0},
						},
					},
					[]any{alSym("store"), alSym("i64"), alSym("cp"), 0, []any{alSym("+"), alSym("cur"), 8}},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("fslot"),
								alSym("val"),
								[]any{alSym("call"), "rt_w2p_dec_val", alSym("cst"), []any{alSym("+"), alSym("depth"), 1}},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("=="),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cst")}, 16},
								0,
							},
							[]any{alSym("ret"), []any{nil}},
						},
						[]any{
							alSym("let"),
							[]any{[]any{alSym("fp"), alSym("i64"), []any{alSym("call"), "rt_alloc", 24}}},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("fp")}, 0, 6320},
							[]any{alSym("store"), alSym("val"), []any{alSym("i64->ptr"), alSym("fp")}, 8, alSym("fslot")},
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("fp")}, 16, alSym("pend")},
							[]any{
								alSym("if"),
								[]any{
									alSym("and"),
									[]any{alSym("!="), alSym("pend"), 0},
									[]any{alSym("!="), alSym("pend"), 1},
									[]any{alSym("!="), alSym("pend"), 2},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("=="),
										[]any{alSym("call"), "rt_w1s_fut_weak_reg", alSym("fp"), alSym("pend"), 0},
										0,
									},
									[]any{alSym("ret"), []any{alSym("call"), "rt_w2p_dec_fail", alSym("cst")}},
									[]any{
										alSym("xadd"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("pend"), 56}},
										0,
										1,
									},
								},
							},
							[]any{alSym("ret"), []any{alSym("i64->val"), []any{alSym("or"), alSym("fp"), 5}}},
						},
					},
				},
			},
		},
		[]any{
			alSym("if"),
			[]any{alSym("=="), alSym("op"), 20},
			[]any{
				alSym("progn"),
				[]any{
					alSym("if"),
					[]any{
						alSym("or"),
						[]any{alSym("!="), alSym("is_rem"), 0},
						[]any{alSym("u>"), []any{alSym("+"), alSym("cur"), 20}, alSym("end")},
					},
					[]any{alSym("ret"), []any{alSym("call"), "rt_w2p_dec_fail", alSym("cst")}},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("fn_p"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 0},
						},
						[]any{
							alSym("ar"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cur")}, 8},
						},
						[]any{
							alSym("nenv"),
							alSym("i64"),
							[]any{
								alSym("zext"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i32"), []any{alSym("i64->ptr"), alSym("cur")}, 16},
							},
						},
						[]any{alSym("p0"), alSym("i64"), []any{alSym("+"), alSym("cur"), 20}},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("or"),
							[]any{alSym("u>"), alSym("nenv"), 65536},
							[]any{alSym("u>"), alSym("nenv"), []any{alSym("-"), alSym("end"), alSym("p0")}},
						},
						[]any{alSym("ret"), []any{alSym("call"), "rt_w2p_dec_fail", alSym("cst")}},
					},
					[]any{alSym("store"), alSym("i64"), alSym("cp"), 0, alSym("p0")},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("sv"),
								alSym("val"),
								[]any{alSym("call"), "rt_w2p_dec_val", alSym("cst"), []any{alSym("+"), alSym("depth"), 1}},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("=="),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cst")}, 16},
								0,
							},
							[]any{alSym("ret"), []any{nil}},
						},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("clo"),
									alSym("val"),
									[]any{alSym("call"), "rt_alloc_clo", alSym("fn_p"), alSym("ar"), alSym("nenv"), alSym("sv")},
								},
								[]any{alSym("i"), alSym("i64"), 0},
							},
							[]any{
								alSym("while"),
								[]any{alSym("<"), alSym("i"), alSym("nenv")},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("ev"),
											alSym("val"),
											[]any{alSym("call"), "rt_w2p_dec_val", alSym("cst"), []any{alSym("+"), alSym("depth"), 1}},
										},
									},
									[]any{
										alSym("if"),
										[]any{
											alSym("=="),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cst")}, 16},
											0,
										},
										[]any{alSym("ret"), []any{nil}},
									},
									[]any{
										alSym("let"),
										[]any{
											[]any{alSym("cobj"), alSym("i64"), []any{alSym("-"), []any{alSym("val->i64"), alSym("clo")}, 4}},
											[]any{alSym("ns"), alSym("i64"), []any{alSym("tc-load"), alSym("nursery-start")}},
											[]any{alSym("ne"), alSym("i64"), []any{alSym("tc-load"), alSym("nursery-end")}},
										},
										[]any{
											alSym("if"),
											[]any{
												alSym("and"),
												[]any{alSym("u>="), alSym("cobj"), alSym("ns")},
												[]any{alSym("u<"), alSym("cobj"), alSym("ne")},
											},
											[]any{
												alSym("storex"),
												alSym("val"),
												[]any{alSym("i64->ptr"), alSym("cobj")},
												alSym("i"),
												8,
												40,
												alSym("ev"),
											},
											[]any{
												alSym("call-void"),
												"rt_rem_slot",
												[]any{alSym("+"), alSym("cobj"), []any{alSym("+"), 40, []any{alSym("shl"), alSym("i"), 3}}},
												[]any{alSym("val->i64"), alSym("ev")},
											},
										},
									},
								},
								[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
							},
							[]any{alSym("ret"), alSym("clo")},
						},
					},
				},
			},
		},
		[]any{alSym("ret"), []any{alSym("call"), "rt_w2p_dec_fail", alSym("cst")}},
	}
}

// Rebuilds rt_w2p_dec_val from quoted pieces so every helper stays under the size cap.
// local
func xaAirRtW2pDecValForm() any {
	return xaAirRtW2pConcat(
		[]any{
			[]any{
				alSym("routine"),
				"rt_w2p_dec_val",
				[]any{[]any{alSym("cst"), alSym("i64")}, []any{alSym("depth"), alSym("i64")}},
				alSym("->"),
				[]any{alSym("val")},
				[]any{
					alSym("if"),
					[]any{alSym(">"), alSym("depth"), 256},
					[]any{alSym("ret"), []any{alSym("call"), "rt_w2p_dec_fail", alSym("cst")}},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), []any{alSym("tc-load"), alSym("sandbox")}, 2},
					[]any{alSym("call-void"), "rt_w1s_sb_tick"},
				},
			},
			[]any{
				xaAirRtW2pConcat(
					[]any{
						[]any{
							alSym("let*"),
							[]any{
								[]any{alSym("cp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("cst")}},
								[]any{alSym("cur"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("cp"), 0}},
								[]any{alSym("end"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("cp"), 8}},
								[]any{alSym("is_rem"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("cp"), 24}},
							},
							[]any{
								alSym("if"),
								[]any{alSym("u>="), alSym("cur"), alSym("end")},
								[]any{alSym("ret"), []any{alSym("call"), "rt_w2p_dec_fail", alSym("cst")}},
							},
						},
						[]any{
							xaAirRtW2pConcat(
								[]any{
									xaAirRtW2pDecValPiece1(),
									xaAirRtW2pDecValPiece2(),
									xaAirRtW2pDecValPiece3(),
									xaAirRtW2pDecValPiece4(),
								},
							),
						},
					},
				),
			},
		},
	)
}

// Part 15 of the lock and wire-codec routine bundle assembled by xa-air-rt-w2p-lock-codec-routines: rt_wire_decode .. rt_xheap_copy (2 routines).
// local
func xaAirRtW2pLockPart15() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_wire_decode",
			[]any{[]any{alSym("msg"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("val"), alSym("i64")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("mp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("msg")}},
					[]any{alSym("fl"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("mp"), 16}},
					[]any{
						alSym("is_rem"),
						alSym("i64"),
						[]any{alSym("and"), []any{alSym("shr"), alSym("fl"), 62}, 1},
					},
					[]any{alSym("plen"), alSym("i64"), []any{alSym("and"), alSym("fl"), 4294967295}},
					[]any{alSym("beg"), alSym("i64"), []any{alSym("+"), alSym("msg"), 24}},
					[]any{alSym("end"), alSym("i64"), []any{alSym("+"), alSym("beg"), alSym("plen")}},
					[]any{alSym("cst"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 32}}},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("and"),
						[]any{alSym("=="), alSym("is_rem"), 0},
						[]any{alSym("!="), []any{alSym("and"), alSym("fl"), []any{alSym("shl"), 1, 60}}, 0},
					},
					[]any{alSym("call-void"), "rt_w2p_hold_gc_pressure"},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("cp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("cst")}}},
					[]any{alSym("store"), alSym("i64"), alSym("cp"), 0, alSym("beg")},
					[]any{alSym("store"), alSym("i64"), alSym("cp"), 8, alSym("end")},
					[]any{alSym("store"), alSym("i64"), alSym("cp"), 16, 1},
					[]any{alSym("store"), alSym("i64"), alSym("cp"), 24, alSym("is_rem")},
				},
				[]any{
					alSym("let*"),
					[]any{
						[]any{alSym("v"), alSym("val"), []any{alSym("call"), "rt_w2p_dec_val", alSym("cst"), 0}},
						[]any{alSym("cp2"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("cst")}},
						[]any{alSym("ok"), alSym("i64"), []any{alSym("load"), alSym("i64"), alSym("cp2"), 16}},
					},
					[]any{
						alSym("if"),
						[]any{
							alSym("and"),
							[]any{alSym("!="), alSym("ok"), 0},
							[]any{alSym("!="), alSym("is_rem"), 0},
							[]any{
								alSym("!="),
								[]any{alSym("load"), alSym("i64"), alSym("cp2"), 0},
								[]any{alSym("load"), alSym("i64"), alSym("cp2"), 8},
							},
						},
						[]any{alSym("set!"), alSym("ok"), 0},
					},
					[]any{
						alSym("ret"),
						[]any{alSym("if"), []any{alSym("!="), alSym("ok"), 0}, alSym("v"), []any{nil}},
						alSym("ok"),
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_xheap_copy",
			[]any{[]any{alSym("v"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("msg"), alSym("i64"), []any{alSym("call"), "rt_wire_encode", alSym("v"), 0}},
					[]any{alSym("one"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 8}}},
					[]any{alSym("tcr"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), alSym("one")},
					0,
					[]any{alSym("or"), alSym("msg"), 1},
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tcr"), 69656}},
					0,
					0,
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tcr"), 69664}},
					0,
					0,
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tcr"), 69672}},
					0,
					alSym("one"),
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tcr"), 69680}},
					0,
					1,
				},
				[]any{
					alSym("store"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tcr"), 69688}},
					0,
					0,
				},
				[]any{
					alSym("let-mv"),
					[]any{[]any{alSym("out"), alSym("val")}, []any{alSym("ok"), alSym("i64")}},
					[]any{alSym("call"), "rt_wire_decode", alSym("msg")},
					[]any{alSym("call"), "rt_w2p_pool_rec_clear"},
					[]any{alSym("call-void"), "rt_w2p_msg_free", alSym("msg")},
					[]any{
						alSym("if"),
						[]any{alSym("=="), alSym("ok"), 0},
						[]any{alSym("call-void"), "rt_fatal_str", []any{alSym("data"), "rt_d_w2p_msg_msg_err"}},
					},
					[]any{alSym("ret"), alSym("out")},
				},
			},
		},
	}
}

// Returns Wave 2 Parallel spinlocks, perm allocator, thread TC, msg/sbin, and wire codec routines.
func xaAirRtW2pLockCodecRoutines() any {
	return xaAirRtW2pConcat(
		[]any{
			xaAirRtW2pLockPart01(),
			xaAirRtW2pLockPart02(),
			xaAirRtW2pLockPart03(),
			xaAirRtW2pLockPart04(),
			xaAirRtW2pLockPart05(),
			xaAirRtW2pLockPart06(),
			xaAirRtW2pLockPart07(),
			xaAirRtW2pLockPart08(),
			xaAirRtW2pLockPart09(),
			xaAirRtW2pLockPart10(),
			xaAirRtW2pSbinRegisterRoutines(),
			xaAirRtW2pLockPart11(),
			xaAirRtW2pLockPart12(),
			xaAirRtW2pLockPart13(),
			[]any{xaAirRtW2pEncValForm()},
			xaAirRtW2pLockPart14(),
			[]any{xaAirRtW2pDecValForm()},
			xaAirRtW2pLockPart15(),
		},
	)
}

